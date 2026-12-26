// script / KASSPASS mission section, agent 2 round 40: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kasspass_EndOn_GetTagOrigin (004F0540): calls the script interface's Scr_EndOn, the script interface's GScr_GetTagOrigin, the script interface's GScr_GetTagAngles, the script interface's GScr_ActorTryTeleport, the script interface's Ent_AttachToTagChecked, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill (notify hashes 0xFFFFFFFF, 0x786D8B9E, 0x54E3B2B6, 0xC5D59AC5); in an SEH frame, its script strings released
void BroLvl_kasspass_EndOn_GetTagOrigin(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004F0540 push 0xFFFFFFFF
    Push(c, 0x346270u);  // 004F0542 push 0x346270
    c.eax = R32(c.fs_base);  // 004F0547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F054D push eax
    W32(c.fs_base, c.esp);  // 004F054E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 004F0555 sub esp, 0x48
    Push(c, c.esi);  // 004F0558 push esi
    Push(c, c.edi);  // 004F0559 push edi
    c.eax = R32(0x921DBCu);  // 004F055A mov eax, [0x00921DBC]
    ua = c.eax;
    W32(c.esp + 0x58u, 0x0u);  // 004F0561 mov dword ptr [esp+0x58], 0x00
    if (ua != 0) {  // 004F0569 jz 0x004F0570
        c.eax = c.eax + 0x4u;  // 004F056B add eax, 0x04
        goto loc_004F0572;  // 004F056E jmp 0x004F0572
    }
    c.eax = 0u;  // 004F0570 xor eax, eax
loc_004F0572:
    c.eax = R32(c.eax);  // 004F0572 mov eax, [eax]
    Push(c, 0x786D8B9Eu);  // 004F0574 push 0x786D8B9E
    Push(c, c.eax);  // 004F0579 push eax
    CallAt(c, R32(0x922188u), 0x004F0580);  // 004F057A call [0x00922188]
    c.eax = R32(0x921DBCu);  // 004F0580 mov eax, [0x00921DBC]
    LoadSS(c, 0, R32(0x922EB8u));  // 004F0585 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x92Cu);  // 004F058D mov eax, [eax+0x92C]
    c.ecx = c.esp + 0x6Cu;  // 004F0593 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 004F0597 push ecx
    c.edx = c.esp + 0x14u;  // 004F0598 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004F059C push edx
    Push(c, c.eax);  // 004F059D push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004F059E movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004F05A4 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004F05AA movss [esp+0x24], xmm0
    CallAt(c, R32(0x92261Cu), 0x004F05B6);  // 004F05B0 call [0x0092261C]
    c.ecx = R32(c.esp + 0x20u);  // 004F05B6 mov ecx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 004F05BA mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x24u);  // 004F05BE mov edx, [esp+0x24]
    LoadSS(c, 0, R32(0x922EB8u));  // 004F05C2 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x38u, c.ecx);  // 004F05CA mov [esp+0x38], ecx
    W32(c.esp + 0x34u, c.eax);  // 004F05CE mov [esp+0x34], eax
    c.eax = R32(0x921DBCu);  // 004F05D2 mov eax, [0x00921DBC]
    W32(c.esp + 0x3Cu, c.edx);  // 004F05D7 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x92Cu);  // 004F05DB mov eax, [eax+0x92C]
    c.ecx = c.esp + 0x78u;  // 004F05E1 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 004F05E5 push ecx
    c.edx = c.esp + 0x20u;  // 004F05E6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004F05EA push edx
    Push(c, c.eax);  // 004F05EB push eax
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004F05EC movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F05F2 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F05F8 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922620u), 0x004F0604);  // 004F05FE call [0x00922620]
    c.eax = R32(c.esp + 0x28u);  // 004F0604 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 004F0608 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 004F060C mov edx, [esp+0x30]
    c.esi = R32(c.esp + 0x80u);  // 004F0610 mov esi, [esp+0x80]
    W32(c.esp + 0x34u, c.eax);  // 004F0617 mov [esp+0x34], eax
    Push(c, 0x1u);  // 004F061B push 0x01
    c.eax = c.esp + 0x38u;  // 004F061D lea eax, [esp+0x38]
    W32(c.esp + 0x3Cu, c.ecx);  // 004F0621 mov [esp+0x3C], ecx
    Push(c, c.eax);  // 004F0625 push eax
    c.ecx = c.esp + 0x48u;  // 004F0626 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004F062A push ecx
    Push(c, c.esi);  // 004F062B push esi
    W32(c.esp + 0x4Cu, c.edx);  // 004F062C mov [esp+0x4C], edx
    CallAt(c, R32(0x9226F8u), 0x004F0636);  // 004F0630 call [0x009226F8]
    c.edx = R32(0x921DBCu);  // 004F0636 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x92Cu);  // 004F063C mov eax, [edx+0x92C]
    c.ecx = c.esp + 0x94u;  // 004F0642 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 004F0649 push ecx
    Push(c, c.eax);  // 004F064A push eax
    Push(c, c.esi);  // 004F064B push esi
    CallAt(c, R32(0x9224F8u), 0x004F0652);  // 004F064C call [0x009224F8]
    c.edx = c.esp + 0x74u;  // 004F0652 lea edx, [esp+0x74]
    Push(c, c.esi);  // 004F0656 push esi
    Push(c, c.edx);  // 004F0657 push edx
    CallAt(c, R32(0x922BA0u), 0x004F065E);  // 004F0658 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004F065E mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 004F0660 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F0664 mov edx, [eax+0x04]
    c.esp = c.esp + 0x44u;  // 004F0667 add esp, 0x44
    W32(c.esp + 0xCu, c.edx);  // 004F066A mov [esp+0x0C], edx
    c.eax = R32(c.eax + 0x8u);  // 004F066E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 004F0671 lea ecx, [esp+0x44]
    Push(c, c.esi);  // 004F0675 push esi
    Push(c, c.ecx);  // 004F0676 push ecx
    W32(c.esp + 0x18u, c.eax);  // 004F0677 mov [esp+0x18], eax
    CallAt(c, R32(0x922B20u), 0x004F0681);  // 004F067B call [0x00922B20]
    c.edx = R32(c.eax);  // 004F0681 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F0683 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F0687 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 004F068A mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F068E mov edx, [eax+0x08]
    c.eax = R32(0x8C863Cu);  // 004F0691 mov eax, [0x008C863C]
    Push(c, c.eax);  // 004F0696 push eax
    c.ecx = c.esp + 0x14u;  // 004F0697 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.edx);  // 004F069B mov [esp+0x40], edx
    Push(c, c.ecx);  // 004F069F push ecx
    c.edx = c.esp + 0x3Cu;  // 004F06A0 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004F06A4 push edx
    Push(c, 0x54E3B2B6u);  // 004F06A5 push 0x54E3B2B6
    Push(c, c.esi);  // 004F06AA push esi
    CallAt(c, R32(0x9224C0u), 0x004F06B1);  // 004F06AB call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 004F06B1 add esp, 0x1C
    c.eax = 0x54E3B2B6u;  // 004F06B4 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004F06B9 push eax
    Push(c, c.ecx);  // 004F06BA push ecx
    c.eax = c.esp;  // 004F06BB mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 004F06BD mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 004F06C1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F06C8);  // 004F06C3 call 0x0011E570
    c.eax = c.esp + 0x4Cu;  // 004F06C8 lea eax, [esp+0x4C]
    Push(c, c.esi);  // 004F06CC push esi
    Push(c, c.eax);  // 004F06CD push eax
    CallAt(c, R32(0x922BA0u), 0x004F06D4);  // 004F06CE call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004F06D4 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 004F06D6 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F06DA mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 004F06DD mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 004F06E1 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 004F06E4 lea ecx, [esp+0x48]
    Push(c, c.esi);  // 004F06E8 push esi
    Push(c, c.ecx);  // 004F06E9 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 004F06EA mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x004F06F4);  // 004F06EE call [0x00922B20]
    c.edx = R32(c.eax);  // 004F06F4 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 004F06F6 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F06FA mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 004F06FD mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F0701 mov edx, [eax+0x08]
    c.eax = R32(0x8C8630u);  // 004F0704 mov eax, [0x008C8630]
    Push(c, c.eax);  // 004F0709 push eax
    c.ecx = c.esp + 0x48u;  // 004F070A lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004F070E push ecx
    W32(c.esp + 0x30u, c.edx);  // 004F070F mov [esp+0x30], edx
    c.edx = c.esp + 0x28u;  // 004F0713 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004F0717 push edx
    Push(c, 0x54E3B2B6u);  // 004F0718 push 0x54E3B2B6
    Push(c, c.esi);  // 004F071D push esi
    CallAt(c, R32(0x9224C0u), 0x004F0724);  // 004F071E call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 004F0724 add esp, 0x2C
    c.eax = 0x54E3B2B6u;  // 004F0727 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004F072C push eax
    Push(c, c.ecx);  // 004F072D push ecx
    c.eax = c.esp;  // 004F072E mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 004F0730 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 004F0734 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F073B);  // 004F0736 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F073B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F0740 add esp, 0x08
    if (c.eax != 0) {  // 004F0745 jz 0x004F074C
        c.eax = c.eax + 0x4u;  // 004F0747 add eax, 0x04
        goto loc_004F074E;  // 004F074A jmp 0x004F074E
    }
    c.eax = 0u;  // 004F074C xor eax, eax
loc_004F074E:
    c.eax = R32(c.eax);  // 004F074E mov eax, [eax]
    Push(c, 0xC5D59AC5u);  // 004F0750 push 0xC5D59AC5
    Push(c, c.eax);  // 004F0755 push eax
    CallAt(c, R32(0x9221A4u), 0x004F075C);  // 004F0756 call [0x009221A4]
    c.edi = 0x54E3B2B6u;  // 004F075C mov edi, 0x54E3B2B6
loc_004F0761:
    c.esp = c.esp + 0x8u;  // 004F0761 add esp, 0x08
    c.eax = c.esp + 0x44u;  // 004F0764 lea eax, [esp+0x44]
    Push(c, c.esi);  // 004F0768 push esi
    Push(c, c.eax);  // 004F0769 push eax
    CallAt(c, R32(0x922BA0u), 0x004F0770);  // 004F076A call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004F0770 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 004F0772 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F0776 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 004F0779 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 004F077D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 004F0780 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 004F0784 push esi
    Push(c, c.ecx);  // 004F0785 push ecx
    W32(c.esp + 0x44u, c.eax);  // 004F0786 mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x004F0790);  // 004F078A call [0x00922B20]
    c.edx = R32(c.eax);  // 004F0790 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 004F0792 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F0796 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 004F0799 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F079D mov edx, [eax+0x08]
    c.eax = R32(0x8C8528u);  // 004F07A0 mov eax, [0x008C8528]
    Push(c, c.eax);  // 004F07A5 push eax
    c.ecx = c.esp + 0x40u;  // 004F07A6 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004F07AA push ecx
    W32(c.esp + 0x28u, c.edx);  // 004F07AB mov [esp+0x28], edx
    c.edx = c.esp + 0x20u;  // 004F07AF lea edx, [esp+0x20]
    Push(c, c.edx);  // 004F07B3 push edx
    Push(c, 0x54E3B2B6u);  // 004F07B4 push 0x54E3B2B6
    Push(c, c.esi);  // 004F07B9 push esi
    CallAt(c, R32(0x9224C0u), 0x004F07C0);  // 004F07BA call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 004F07C0 add esp, 0x24
    Push(c, c.edi);  // 004F07C3 push edi
    Push(c, c.ecx);  // 004F07C4 push ecx
    c.eax = c.esp;  // 004F07C5 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 004F07C7 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 004F07CB mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F07D2);  // 004F07CD call 0x0011E570
    goto loc_004F0761;  // 004F07D2 jmp 0x004F0761
}

// BroLvl_kasspass_Wait_pass_PlayDialogWithNotify_WaitTill_4F4900_KPA_E02L02_HAW_KeepFiring (004F56D0): calls Scr_Wait, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900 ("KPA_E02L02_HAW_KeepFiring"), Scr_Wait, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900 ("KPA_ADDL02_HAW_Theresanot"), Scr_Wait, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900 ("KPA_ADDL04_HAW_MorePanzer"), Scr_Wait, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900 ("KPA_ADDL03_DEN_Giveittoem"), Scr_Wait, the script interface's Scr_RandomFloat, Scr_Wait, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900 ("KPA_E02L02a_DEN_Wevegotem")
void BroLvl_kasspass_Wait_pass_PlayDialogWithNotify_WaitTill_4F4900_KPA_E02L02_HAW_KeepFiring(X86Context& c) {
    Push(c, c.ecx);  // 004F56D0 push ecx
    c.eax = R32(0x921DBCu);  // 004F56D1 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x930u);  // 004F56D6 mov eax, [eax+0x930]
    c.ecx = 0u;  // 004F56DC xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x4u)) ? 1u : 0u);  // 004F56E1 setnle cl
    c.eax = c.ecx;  // 004F56E4 mov eax, ecx
    if (c.eax == 0) goto loc_004F5717;  // 004F56E8 jz 0x004F5717
    c.ebx = c.ebx;  // 004F56EA lea ebx, [ebx]
loc_004F56F0:
    Push(c, 0x3F800000u);  // 004F56F0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004F56FA);  // 004F56F5 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 004F56FA mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 004F5700 mov eax, [edx+0x930]
    c.ecx = 0u;  // 004F5706 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004F5708 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x4u)) ? 1u : 0u);  // 004F570E setnle cl
    c.eax = c.ecx;  // 004F5711 mov eax, ecx
    if (c.eax != 0) goto loc_004F56F0;  // 004F5715 jnz 0x004F56F0
loc_004F5717:
    Push(c, c.ecx);  // 004F5717 push ecx
    W32(c.esp + 0x4u, c.esp);  // 004F5718 mov [esp+0x04], esp
    c.eax = c.esp;  // 004F571C mov eax, esp
    Push(c, c.ecx);  // 004F571E push ecx
    c.ecx = c.esp;  // 004F571F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F5721 mov [esp+0x08], esp
    Push(c, 0x800394u);  // 004F5725 push 0x800394
    W8(c.eax, uint8_t(0x0u));  // 004F572A mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004F5732);  // 004F572D call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F5732 mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 004F5738 push ecx
    c.ecx = R32(c.edx + 0x880u);  // 004F5739 mov ecx, [edx+0x880]
    c.eax = c.esp;  // 004F573F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F5741 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004F5745 mov [eax], ecx
    CallAt(c, 0x004F4900, 0x004F574C);  // 004F5747 call 0x004F4900
    c.edx = R32(0x921DBCu);  // 004F574C mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 004F5752 mov eax, [edx+0x930]
    c.ecx = 0u;  // 004F5758 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 004F575A add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x3u)) ? 1u : 0u);  // 004F5760 setnle cl
    c.eax = c.ecx;  // 004F5763 mov eax, ecx
    if (c.eax == 0) goto loc_004F5797;  // 004F5767 jz 0x004F5797
    c.esp = c.esp;  // 004F5769 lea esp, [esp]
loc_004F5770:
    Push(c, 0x3F800000u);  // 004F5770 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004F577A);  // 004F5775 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 004F577A mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 004F5780 mov eax, [edx+0x930]
    c.ecx = 0u;  // 004F5786 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004F5788 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x3u)) ? 1u : 0u);  // 004F578E setnle cl
    c.eax = c.ecx;  // 004F5791 mov eax, ecx
    if (c.eax != 0) goto loc_004F5770;  // 004F5795 jnz 0x004F5770
loc_004F5797:
    Push(c, c.ecx);  // 004F5797 push ecx
    W32(c.esp + 0x4u, c.esp);  // 004F5798 mov [esp+0x04], esp
    c.eax = c.esp;  // 004F579C mov eax, esp
    Push(c, c.ecx);  // 004F579E push ecx
    c.ecx = c.esp;  // 004F579F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F57A1 mov [esp+0x08], esp
    Push(c, 0x800378u);  // 004F57A5 push 0x800378
    W8(c.eax, uint8_t(0x0u));  // 004F57AA mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004F57B2);  // 004F57AD call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F57B2 mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 004F57B8 push ecx
    c.ecx = R32(c.edx + 0x880u);  // 004F57B9 mov ecx, [edx+0x880]
    c.eax = c.esp;  // 004F57BF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F57C1 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004F57C5 mov [eax], ecx
    CallAt(c, 0x004F4900, 0x004F57CC);  // 004F57C7 call 0x004F4900
    c.edx = R32(0x921DBCu);  // 004F57CC mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 004F57D2 mov eax, [edx+0x930]
    c.ecx = 0u;  // 004F57D8 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 004F57DA add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x2u)) ? 1u : 0u);  // 004F57E0 setnle cl
    c.eax = c.ecx;  // 004F57E3 mov eax, ecx
    if (c.eax == 0) goto loc_004F5817;  // 004F57E7 jz 0x004F5817
    c.esp = c.esp;  // 004F57E9 lea esp, [esp]
loc_004F57F0:
    Push(c, 0x3F800000u);  // 004F57F0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004F57FA);  // 004F57F5 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 004F57FA mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 004F5800 mov eax, [edx+0x930]
    c.ecx = 0u;  // 004F5806 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004F5808 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x2u)) ? 1u : 0u);  // 004F580E setnle cl
    c.eax = c.ecx;  // 004F5811 mov eax, ecx
    if (c.eax != 0) goto loc_004F57F0;  // 004F5815 jnz 0x004F57F0
loc_004F5817:
    Push(c, c.ecx);  // 004F5817 push ecx
    W32(c.esp + 0x4u, c.esp);  // 004F5818 mov [esp+0x04], esp
    c.eax = c.esp;  // 004F581C mov eax, esp
    Push(c, c.ecx);  // 004F581E push ecx
    c.ecx = c.esp;  // 004F581F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F5821 mov [esp+0x08], esp
    Push(c, 0x80035Cu);  // 004F5825 push 0x80035C
    W8(c.eax, uint8_t(0x0u));  // 004F582A mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004F5832);  // 004F582D call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F5832 mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 004F5838 push ecx
    c.ecx = R32(c.edx + 0x880u);  // 004F5839 mov ecx, [edx+0x880]
    c.eax = c.esp;  // 004F583F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F5841 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004F5845 mov [eax], ecx
    CallAt(c, 0x004F4900, 0x004F584C);  // 004F5847 call 0x004F4900
    c.edx = R32(0x921DBCu);  // 004F584C mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 004F5852 mov eax, [edx+0x930]
    c.ecx = 0u;  // 004F5858 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 004F585A add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 004F5860 setnle cl
    c.eax = c.ecx;  // 004F5863 mov eax, ecx
    if (c.eax == 0) goto loc_004F5897;  // 004F5867 jz 0x004F5897
    c.esp = c.esp;  // 004F5869 lea esp, [esp]
loc_004F5870:
    Push(c, 0x3F800000u);  // 004F5870 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004F587A);  // 004F5875 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 004F587A mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 004F5880 mov eax, [edx+0x930]
    c.ecx = 0u;  // 004F5886 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004F5888 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 004F588E setnle cl
    c.eax = c.ecx;  // 004F5891 mov eax, ecx
    if (c.eax != 0) goto loc_004F5870;  // 004F5895 jnz 0x004F5870
loc_004F5897:
    Push(c, c.ecx);  // 004F5897 push ecx
    W32(c.esp + 0x4u, c.esp);  // 004F5898 mov [esp+0x04], esp
    c.eax = c.esp;  // 004F589C mov eax, esp
    Push(c, c.ecx);  // 004F589E push ecx
    c.ecx = c.esp;  // 004F589F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F58A1 mov [esp+0x08], esp
    Push(c, 0x800340u);  // 004F58A5 push 0x800340
    W8(c.eax, uint8_t(0x0u));  // 004F58AA mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004F58B2);  // 004F58AD call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F58B2 mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 004F58B8 push ecx
    c.ecx = R32(c.edx + 0x974u);  // 004F58B9 mov ecx, [edx+0x974]
    c.eax = c.esp;  // 004F58BF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F58C1 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004F58C5 mov [eax], ecx
    CallAt(c, 0x004F4900, 0x004F58CC);  // 004F58C7 call 0x004F4900
    c.edx = R32(0x921DBCu);  // 004F58CC mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 004F58D2 mov eax, [edx+0x930]
    c.ecx = 0u;  // 004F58D8 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 004F58DA add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004F58DF setnle cl
    c.eax = c.ecx;  // 004F58E2 mov eax, ecx
    if (c.eax == 0) goto loc_004F5916;  // 004F58E6 jz 0x004F5916
    goto loc_004F58F0;  // 004F58E8 jmp 0x004F58F0
loc_004F58F0:
    Push(c, 0x3F800000u);  // 004F58F0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004F58FA);  // 004F58F5 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 004F58FA mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 004F5900 mov eax, [edx+0x930]
    c.ecx = 0u;  // 004F5906 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004F5908 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004F590D setnle cl
    c.eax = c.ecx;  // 004F5910 mov eax, ecx
    if (c.eax != 0) goto loc_004F58F0;  // 004F5914 jnz 0x004F58F0
loc_004F5916:
    Push(c, 0x40400000u);  // 004F5916 push 0x40400000
    CallAt(c, R32(0x922230u), 0x004F5921);  // 004F591B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F5921 fadd [0x0083EB20]
    FstpF(c, c.esp);  // 004F5927 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004F592F);  // 004F592A call 0x0011E4F0
    W32(c.esp + 0x4u, c.esp);  // 004F592F mov [esp+0x04], esp
    c.eax = c.esp;  // 004F5933 mov eax, esp
    Push(c, c.ecx);  // 004F5935 push ecx
    c.ecx = c.esp;  // 004F5936 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F5938 mov [esp+0x08], esp
    Push(c, 0x800324u);  // 004F593C push 0x800324
    W8(c.eax, uint8_t(0x0u));  // 004F5941 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004F5949);  // 004F5944 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F5949 mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 004F594F push ecx
    c.ecx = R32(c.edx + 0x974u);  // 004F5950 mov ecx, [edx+0x974]
    c.eax = c.esp;  // 004F5956 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F5958 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004F595C mov [eax], ecx
    CallAt(c, 0x004F4900, 0x004F5963);  // 004F595E call 0x004F4900
    c.esp = c.esp + 0x10u;  // 004F5963 add esp, 0x10
    return Ret(c);  // 004F5966 ret
}

// BroLvl_kasserine_pass_RestoreRedshirts (004FE060): calls Scr_GetEntArray ("redshirts_", "event8and9redshirts"), Scr_HashScriptString ("0_health"), the script interface's Checkpoint_GetInt, ScrString_CopyAppendInt, Scr_HashScriptString ("_origin"), the script interface's Checkpoint_GetVec, ScrString_CopyAppendInt, Scr_HashScriptString ("_angles"), the script interface's Checkpoint_GetVec, DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrEnt_SetHealth, the script interface's GScr_ActorTryTeleport, the script interface's GScr_SetGoalEntity, ScrString_CopyAppendInt, Scr_HashScriptString ("_health"), the script interface's Checkpoint_GetInt, Scr_Free; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_RestoreRedshirts(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004FE060 push 0xFFFFFFFF
    Push(c, 0x346EA2u);  // 004FE062 push 0x346EA2
    c.eax = R32(c.fs_base);  // 004FE067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FE06D push eax
    W32(c.fs_base, c.esp);  // 004FE06E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 004FE075 sub esp, 0x68
    Push(c, c.ebx);  // 004FE078 push ebx
    Push(c, c.ebp);  // 004FE079 push ebp
    Push(c, c.esi);  // 004FE07A push esi
    c.esi = 0u;  // 004FE07B xor esi, esi
    Push(c, c.edi);  // 004FE07D push edi
    W32(c.esp + 0x3Cu, c.esi);  // 004FE07E mov [esp+0x3C], esi
    W32(c.esp + 0x40u, c.esi);  // 004FE082 mov [esp+0x40], esi
    W32(c.esp + 0x44u, c.esi);  // 004FE086 mov [esp+0x44], esi
    Push(c, 0x8009F4u);  // 004FE08A push 0x8009F4
    c.ecx = c.esp + 0x14u;  // 004FE08F lea ecx, [esp+0x14]
    W32(c.esp + 0x84u, c.esi);  // 004FE093 mov [esp+0x84], esi
    CallAt(c, 0x0011EB50, 0x004FE09F);  // 004FE09A call 0x0011EB50
    c.ebx = 0x1u;  // 004FE09F mov ebx, 0x01
    Push(c, 0x8009E0u);  // 004FE0A4 push 0x8009E0
    c.ecx = c.esp + 0x18u;  // 004FE0A9 lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 004FE0AD mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011EB50, 0x004FE0B9);  // 004FE0B4 call 0x0011EB50
    Push(c, c.esi);  // 004FE0B9 push esi
    c.ecx = c.esp + 0x40u;  // 004FE0BA lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004FE0BE push ecx
    c.eax = 0x2D36ED4Eu;  // 004FE0BF mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004FE0C4 push eax
    c.edx = c.esp + 0x20u;  // 004FE0C5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004FE0C9 push edx
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 004FE0CA mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011F5D0, 0x004FE0D7);  // 004FE0D2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004FE0D7 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004FE0DA lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FE0DE mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FE0EA);  // 004FE0E5 call 0x0011D640
    Push(c, 0x800A00u);  // 004FE0EA push 0x800A00
    c.eax = c.esp + 0x14u;  // 004FE0EF lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FE0F3 push eax
    c.ecx = c.esp + 0x1Cu;  // 004FE0F4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004FE0F8 push ecx
    CallAt(c, 0x0011EEC0, 0x004FE0FE);  // 004FE0F9 call 0x0011EEC0
    Push(c, c.eax);  // 004FE0FE push eax
    c.edx = c.esp + 0x38u;  // 004FE0FF lea edx, [esp+0x38]
    Push(c, c.edx);  // 004FE103 push edx
    W8(c.esp + 0x94u, uint8_t(0x3u));  // 004FE104 mov byte ptr [esp+0x94], 0x03
    CallAt(c, 0x0011D8B0, 0x004FE111);  // 004FE10C call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FE111 mov eax, [eax]
    Push(c, c.eax);  // 004FE113 push eax
    CallAt(c, R32(0x92232Cu), 0x004FE11A);  // 004FE114 call [0x0092232C]
    c.esp = c.esp + 0x18u;  // 004FE11A add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004FE11D lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 004FE121 mov ebp, eax
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FE123 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FE12F);  // 004FE12A call 0x0011D640
    c.eax = 0u;  // 004FE12F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.esi)) ? 1u : 0u);  // 004FE133 setnle al
    if (c.eax == c.esi) goto loc_004FE33A;  // 004FE138 jz 0x004FE33A
    c.edi = c.edi;  // 004FE13E mov edi, edi
loc_004FE140:
    Push(c, c.esi);  // 004FE140 push esi
    c.eax = c.esp + 0x14u;  // 004FE141 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FE145 push eax
    c.ecx = c.esp + 0x20u;  // 004FE146 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004FE14A push ecx
    CallAt(c, 0x0011B1C0, 0x004FE150);  // 004FE14B call 0x0011B1C0
    Push(c, 0x8009C4u);  // 004FE150 push 0x8009C4
    Push(c, c.eax);  // 004FE155 push eax
    c.edx = c.esp + 0x28u;  // 004FE156 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004FE15A push edx
    W8(c.esp + 0x98u, uint8_t(0x4u));  // 004FE15B mov byte ptr [esp+0x98], 0x04
    CallAt(c, 0x0011EEC0, 0x004FE168);  // 004FE163 call 0x0011EEC0
    Push(c, c.eax);  // 004FE168 push eax
    c.eax = c.esp + 0x48u;  // 004FE169 lea eax, [esp+0x48]
    Push(c, c.eax);  // 004FE16D push eax
    W8(c.esp + 0xA0u, uint8_t(0x5u));  // 004FE16E mov byte ptr [esp+0xA0], 0x05
    CallAt(c, 0x0011D8B0, 0x004FE17B);  // 004FE176 call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FE17B mov eax, [eax]
    Push(c, c.eax);  // 004FE17D push eax
    c.ecx = c.esp + 0x84u;  // 004FE17E lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 004FE185 push ecx
    CallAt(c, R32(0x922328u), 0x004FE18C);  // 004FE186 call [0x00922328]
    c.edx = R32(c.eax);  // 004FE18C mov edx, [eax]
    W32(c.esp + 0x7Cu, c.edx);  // 004FE18E mov [esp+0x7C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FE192 mov ecx, [eax+0x04]
    W32(c.esp + 0x80u, c.ecx);  // 004FE195 mov [esp+0x80], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FE19C mov edx, [eax+0x08]
    c.esp = c.esp + 0x28u;  // 004FE19F add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 004FE1A2 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.edx);  // 004FE1A6 mov [esp+0x5C], edx
    W8(c.esp + 0x80u, uint8_t(0x4u));  // 004FE1AA mov byte ptr [esp+0x80], 0x04
    CallAt(c, 0x0011D640, 0x004FE1B7);  // 004FE1B2 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004FE1B7 lea ecx, [esp+0x18]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FE1BB mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FE1C7);  // 004FE1C2 call 0x0011D640
    Push(c, c.esi);  // 004FE1C7 push esi
    c.eax = c.esp + 0x14u;  // 004FE1C8 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004FE1CC push eax
    c.ecx = c.esp + 0x28u;  // 004FE1CD lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004FE1D1 push ecx
    CallAt(c, 0x0011B1C0, 0x004FE1D7);  // 004FE1D2 call 0x0011B1C0
    Push(c, 0x8009BCu);  // 004FE1D7 push 0x8009BC
    Push(c, c.eax);  // 004FE1DC push eax
    c.edx = c.esp + 0x30u;  // 004FE1DD lea edx, [esp+0x30]
    Push(c, c.edx);  // 004FE1E1 push edx
    W8(c.esp + 0x98u, uint8_t(0x6u));  // 004FE1E2 mov byte ptr [esp+0x98], 0x06
    CallAt(c, 0x0011EEC0, 0x004FE1EF);  // 004FE1EA call 0x0011EEC0
    Push(c, c.eax);  // 004FE1EF push eax
    c.eax = c.esp + 0x4Cu;  // 004FE1F0 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004FE1F4 push eax
    W8(c.esp + 0xA0u, uint8_t(0x7u));  // 004FE1F5 mov byte ptr [esp+0xA0], 0x07
    CallAt(c, 0x0011D8B0, 0x004FE202);  // 004FE1FD call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FE202 mov eax, [eax]
    Push(c, c.eax);  // 004FE204 push eax
    c.ecx = c.esp + 0x90u;  // 004FE205 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 004FE20C push ecx
    CallAt(c, R32(0x922328u), 0x004FE213);  // 004FE20D call [0x00922328]
    c.edx = R32(c.eax);  // 004FE213 mov edx, [eax]
    W32(c.esp + 0x70u, c.edx);  // 004FE215 mov [esp+0x70], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FE219 mov ecx, [eax+0x04]
    W32(c.esp + 0x74u, c.ecx);  // 004FE21C mov [esp+0x74], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FE220 mov edx, [eax+0x08]
    c.esp = c.esp + 0x28u;  // 004FE223 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 004FE226 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.edx);  // 004FE22A mov [esp+0x50], edx
    W8(c.esp + 0x80u, uint8_t(0x6u));  // 004FE22E mov byte ptr [esp+0x80], 0x06
    CallAt(c, 0x0011D640, 0x004FE23B);  // 004FE236 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004FE23B lea ecx, [esp+0x20]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FE23F mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FE24B);  // 004FE246 call 0x0011D640
    if (c.esi < R32(c.esp + 0x44u)) {  // 004FE24F jnb 0x004FE25A
        c.eax = R32(c.esp + 0x3Cu);  // 004FE251 mov eax, [esp+0x3C]
        c.eax = c.eax + c.esi * 4;  // 004FE255 lea eax, [eax+esi*4]
        goto loc_004FE272;  // 004FE258 jmp 0x004FE272
    }
    c.eax = c.esi + 0x1u;  // 004FE25A lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004FE25D lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004FE260 push ecx
    Push(c, c.eax);  // 004FE261 push eax
    c.ecx = c.esp + 0x44u;  // 004FE262 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x004FE26B);  // 004FE266 call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 004FE26B mov edx, [esp+0x3C]
    c.eax = c.edx + c.esi * 4;  // 004FE26F lea eax, [edx+esi*4]
loc_004FE272:
    c.eax = R32(c.eax);  // 004FE272 mov eax, [eax]
    Push(c, 0x0u);  // 004FE274 push 0x00
    Push(c, c.eax);  // 004FE276 push eax
    CallAt(c, R32(0x922520u), 0x004FE27D);  // 004FE277 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 004FE27D add esp, 0x08
    Push(c, 0x7F6000u);  // 004FE280 push 0x7F6000
    Push(c, c.ecx);  // 004FE285 push ecx
    c.edi = c.eax;  // 004FE286 mov edi, eax
    c.eax = c.esp;  // 004FE288 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004FE28A mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 004FE28E mov [eax], edi
    CallAt(c, 0x0011E750, 0x004FE295);  // 004FE290 call 0x0011E750
    Push(c, c.ebp);  // 004FE295 push ebp
    Push(c, c.edi);  // 004FE296 push edi
    CallAt(c, R32(0x922B94u), 0x004FE29D);  // 004FE297 call [0x00922B94]
    Push(c, c.ebx);  // 004FE29D push ebx
    c.eax = c.esp + 0x5Cu;  // 004FE29E lea eax, [esp+0x5C]
    Push(c, c.eax);  // 004FE2A2 push eax
    c.ecx = c.esp + 0x6Cu;  // 004FE2A3 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 004FE2A7 push ecx
    Push(c, c.edi);  // 004FE2A8 push edi
    CallAt(c, R32(0x9226F8u), 0x004FE2AF);  // 004FE2A9 call [0x009226F8]
    c.edx = R32(0x921DD0u);  // 004FE2AF mov edx, [0x00921DD0]
    Push(c, c.edx);  // 004FE2B5 push edx
    Push(c, c.edi);  // 004FE2B6 push edi
    CallAt(c, R32(0x92268Cu), 0x004FE2BD);  // 004FE2B7 call [0x0092268C]
    c.esi = c.esi + 1u;  // 004FE2BD inc esi
    Push(c, c.esi);  // 004FE2BE push esi
    c.eax = c.esp + 0x3Cu;  // 004FE2BF lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004FE2C3 push eax
    c.ecx = c.esp + 0x58u;  // 004FE2C4 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 004FE2C8 push ecx
    CallAt(c, 0x0011B1C0, 0x004FE2CE);  // 004FE2C9 call 0x0011B1C0
    Push(c, 0x8009CCu);  // 004FE2CE push 0x8009CC
    Push(c, c.eax);  // 004FE2D3 push eax
    c.edx = c.esp + 0x60u;  // 004FE2D4 lea edx, [esp+0x60]
    Push(c, c.edx);  // 004FE2D8 push edx
    W8(c.esp + 0xC0u, uint8_t(0x8u));  // 004FE2D9 mov byte ptr [esp+0xC0], 0x08
    CallAt(c, 0x0011EEC0, 0x004FE2E6);  // 004FE2E1 call 0x0011EEC0
    c.esp = c.esp + 0x40u;  // 004FE2E6 add esp, 0x40
    Push(c, c.eax);  // 004FE2E9 push eax
    c.eax = c.esp + 0x3Cu;  // 004FE2EA lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004FE2EE push eax
    W8(c.esp + 0x88u, uint8_t(0x9u));  // 004FE2EF mov byte ptr [esp+0x88], 0x09
    CallAt(c, 0x0011D8B0, 0x004FE2FC);  // 004FE2F7 call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FE2FC mov eax, [eax]
    Push(c, c.eax);  // 004FE2FE push eax
    CallAt(c, R32(0x92232Cu), 0x004FE305);  // 004FE2FF call [0x0092232C]
    c.esp = c.esp + 0xCu;  // 004FE305 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 004FE308 lea ecx, [esp+0x24]
    c.ebp = c.eax;  // 004FE30C mov ebp, eax
    W8(c.esp + 0x80u, uint8_t(0x8u));  // 004FE30E mov byte ptr [esp+0x80], 0x08
    CallAt(c, 0x0011D640, 0x004FE31B);  // 004FE316 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 004FE31B lea ecx, [esp+0x28]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FE31F mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FE32B);  // 004FE326 call 0x0011D640
    c.eax = 0u;  // 004FE32B xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 004FE32F setnle al
    if (c.eax != 0) goto loc_004FE140;  // 004FE334 jnz 0x004FE140
loc_004FE33A:
    c.ecx = c.esp + 0x10u;  // 004FE33A lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 004FE33E mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x004FE34B);  // 004FE346 call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 004FE34B mov eax, [esp+0x3C]
    ua = c.eax;
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 004FE351 mov dword ptr [esp+0x80], 0xFFFFFFFF
    if (ua != 0) {  // 004FE35C jz 0x004FE367
        Push(c, c.eax);  // 004FE35E push eax
        CallAt(c, 0x002F5E10, 0x004FE364);  // 004FE35F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FE364 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x78u);  // 004FE367 mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 004FE36B pop edi
    c.esi = Pop(c);  // 004FE36C pop esi
    c.ebp = Pop(c);  // 004FE36D pop ebp
    W32(c.fs_base, c.ecx);  // 004FE36E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FE375 pop ebx
    c.esp = c.esp + 0x74u;  // 004FE376 add esp, 0x74
    return Ret(c);  // 004FE379 ret
}

// BroLvl_kasspass_DynArray_ReserveIntNeg1_PROLOGUE_ScrVehNode_GetAngles_p38 (004FED35): calls DynArray_ReserveIntNeg1_PROLOGUE ("p38", "v_p-38", "e1_p38_"), the script interface's ScrVehNode_GetAngles, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, Scr_Wait, the script interface's ScrEnt_SetScriptNoteworthy ("noturrets"), BroScr_PlaneSpawnWingTurrets_50cal, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_AttachPath, Scr_Wait, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize4_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_Free (2 times); sets to 1 the bytes +0x78, +0x78 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_DynArray_ReserveIntNeg1_PROLOGUE_ScrVehNode_GetAngles_p38(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 004FED35 lea esp, [esp]
    c.esp = c.esp;  // 004FED3C lea esp, [esp]
loc_004FED40:
    Push(c, 0x800B00u);  // 004FED40 push 0x800B00
    c.ecx = c.esp + 0x14u;  // 004FED45 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004FED4E);  // 004FED49 call 0x0011EB50
    Push(c, 0x800AF8u);  // 004FED4E push 0x800AF8
    c.ecx = c.esp + 0x18u;  // 004FED53 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 004FED57 mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011EB50, 0x004FED61);  // 004FED5C call 0x0011EB50
    Push(c, c.esi);  // 004FED61 push esi
    c.eax = c.esp + 0x20u;  // 004FED62 lea eax, [esp+0x20]
    Push(c, 0x800AF0u);  // 004FED66 push 0x800AF0
    Push(c, c.eax);  // 004FED6B push eax
    W8(c.esp + 0x84u, uint8_t(0x5u));  // 004FED6C mov byte ptr [esp+0x84], 0x05
    CallAt(c, 0x0011A7D0, 0x004FED79);  // 004FED74 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004FED79 add esp, 0x0C
    c.edi = c.eax;  // 004FED7C mov edi, eax
    ua = c.esi; ub = R32(c.esp + 0x30u);
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 004FED82 mov byte ptr [esp+0x78], 0x06
    if (ua >= ub) {  // 004FED87 jb 0x004FED9A
        c.edx = c.esi + 0x4u;  // 004FED89 lea edx, [esi+0x04]
        Push(c, c.edx);  // 004FED8C push edx
        c.eax = c.esi + 0x1u;  // 004FED8D lea eax, [esi+0x01]
        Push(c, c.eax);  // 004FED90 push eax
        c.ecx = c.esp + 0x30u;  // 004FED91 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C4A0, 0x004FED9A);  // 004FED95 call 0x0045C4A0
    }
    c.ecx = R32(c.esp + 0x28u);  // 004FED9A mov ecx, [esp+0x28]
    c.edx = R32(c.ecx + c.esi * 4);  // 004FED9E mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 004FEDA1 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 004FEDA4 push edx
    c.eax = c.esp + 0x5Cu;  // 004FEDA5 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 004FEDA9 push eax
    CallAt(c, R32(0x922AF8u), 0x004FEDB0);  // 004FEDAA call [0x00922AF8]
    c.ecx = R32(c.eax);  // 004FEDB0 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 004FEDB2 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FEDB6 mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 004FEDB9 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 004FEDBD mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.eax);  // 004FEDC0 mov [esp+0x50], eax
    c.eax = R32(c.esp + 0x38u);  // 004FEDC4 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 004FEDC8 add esp, 0x08
    if (c.esi >= c.eax) {  // 004FEDCD jb 0x004FEDE0
        c.edx = c.esi + 0x4u;  // 004FEDCF lea edx, [esi+0x04]
        Push(c, c.edx);  // 004FEDD2 push edx
        c.eax = c.esi + 0x1u;  // 004FEDD3 lea eax, [esi+0x01]
        Push(c, c.eax);  // 004FEDD6 push eax
        c.ecx = c.esp + 0x30u;  // 004FEDD7 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C4A0, 0x004FEDE0);  // 004FEDDB call 0x0045C4A0
    }
    c.ecx = R32(c.esp + 0x28u);  // 004FEDE0 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx + c.esi * 4);  // 004FEDE4 mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 004FEDE7 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 004FEDEA push edx
    c.eax = c.esp + 0x68u;  // 004FEDEB lea eax, [esp+0x68]
    Push(c, c.eax);  // 004FEDEF push eax
    CallAt(c, R32(0x922AF0u), 0x004FEDF6);  // 004FEDF0 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004FEDF6 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 004FEDF8 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FEDFC mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 004FEDFF mov ecx, [0x00921DBC]
    W32(c.esp + 0x58u, c.edx);  // 004FEE05 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 004FEE09 mov eax, [eax+0x08]
    W32(c.esp + 0x5Cu, c.eax);  // 004FEE0C mov [esp+0x5C], eax
    c.eax = R32(c.ecx + 0x844u);  // 004FEE10 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 004FEE16 push eax
    c.edx = c.esp + 0x4Cu;  // 004FEE17 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004FEE1B push edx
    c.eax = c.esp + 0x5Cu;  // 004FEE1C lea eax, [esp+0x5C]
    Push(c, c.eax);  // 004FEE20 push eax
    c.ecx = c.esp + 0x24u;  // 004FEE21 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004FEE25 push ecx
    c.edx = c.esp + 0x2Cu;  // 004FEE26 lea edx, [esp+0x2C]
    Push(c, c.edi);  // 004FEE2A push edi
    Push(c, c.edx);  // 004FEE2B push edx
    CallAt(c, R32(0x9222FCu), 0x004FEE32);  // 004FEE2C call [0x009222FC]
    c.esp = c.esp + 0x20u;  // 004FEE32 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 004FEE35 lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 004FEE39 mov edi, eax
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 004FEE3B mov byte ptr [esp+0x78], 0x05
    CallAt(c, 0x0011D640, 0x004FEE45);  // 004FEE40 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FEE45 lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 004FEE49 mov byte ptr [esp+0x78], 0x04
    CallAt(c, 0x0011D640, 0x004FEE53);  // 004FEE4E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004FEE53 lea ecx, [esp+0x10]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 004FEE57 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x004FEE61);  // 004FEE5C call 0x0011D640
    Push(c, c.ebp);  // 004FEE61 push ebp
    CallAt(c, 0x0011E4F0, 0x004FEE67);  // 004FEE62 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004FEE67 add esp, 0x04
    Push(c, 0x7F60B4u);  // 004FEE6A push 0x7F60B4
    c.ecx = c.esp + 0x1Cu;  // 004FEE6F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004FEE78);  // 004FEE73 call 0x0011EB50
    Push(c, c.ecx);  // 004FEE78 push ecx
    c.eax = c.esp + 0x1Cu;  // 004FEE79 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 004FEE7D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004FEE7F mov [esp+0x28], esp
    Push(c, c.eax);  // 004FEE83 push eax
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FEE84 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D5E0, 0x004FEE90);  // 004FEE8B call 0x0011D5E0
    Push(c, c.edi);  // 004FEE90 push edi
    CallAt(c, R32(0x922C2Cu), 0x004FEE97);  // 004FEE91 call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 004FEE97 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004FEE9A lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 004FEE9E mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x004FEEA8);  // 004FEEA3 call 0x0011D640
    Push(c, c.ecx);  // 004FEEA8 push ecx
    c.eax = c.esp;  // 004FEEA9 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004FEEAB mov [esp+0x28], esp
    Push(c, c.ecx);  // 004FEEAF push ecx
    W32(c.eax, c.ebp);  // 004FEEB0 mov [eax], ebp
    c.eax = c.esp;  // 004FEEB2 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004FEEB4 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 004FEEB8 mov [eax], edi
    CallAt(c, 0x00155610, 0x004FEEBF);  // 004FEEBA call 0x00155610
    c.eax = R32(c.esp + 0x38u);  // 004FEEBF mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 004FEEC3 add esp, 0x08
    if (c.esi >= c.eax) {  // 004FEEC8 jb 0x004FEEDB
        c.edx = c.esi + 0x4u;  // 004FEECA lea edx, [esi+0x04]
        Push(c, c.edx);  // 004FEECD push edx
        c.eax = c.esi + 0x1u;  // 004FEECE lea eax, [esi+0x01]
        Push(c, c.eax);  // 004FEED1 push eax
        c.ecx = c.esp + 0x30u;  // 004FEED2 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C4A0, 0x004FEEDB);  // 004FEED6 call 0x0045C4A0
    }
    c.ecx = R32(c.esp + 0x28u);  // 004FEEDB mov ecx, [esp+0x28]
    c.eax = c.ecx + c.esi * 4;  // 004FEEDF lea eax, [ecx+esi*4]
    Push(c, c.eax);  // 004FEEE2 push eax
    Push(c, c.edi);  // 004FEEE3 push edi
    CallAt(c, R32(0x92287Cu), 0x004FEEEA);  // 004FEEE4 call [0x0092287C]
    Push(c, 0x3DCCCCCDu);  // 004FEEEA push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004FEEF4);  // 004FEEEF call 0x0011E4F0
    Push(c, c.edi);  // 004FEEF4 push edi
    CallAt(c, R32(0x922880u), 0x004FEEFB);  // 004FEEF5 call [0x00922880]
    Push(c, 0xCu);  // 004FEEFB push 0x0C
    CallAt(c, R32(0x922928u), 0x004FEF03);  // 004FEEFD call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004FEF03 add esp, 0x14
    if (c.eax != c.ebp) {  // 004FEF08 jz 0x004FEF1C
        W32(c.eax, 0x7F5BA0u);  // 004FEF0A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDE80u);  // 004FEF10 mov dword ptr [eax+0x04], 0x4EDE80
        W32(c.eax + 0x8u, c.edi);  // 004FEF17 mov [eax+0x08], edi
        goto loc_004FEF1E;  // 004FEF1A jmp 0x004FEF1E
    }
    c.eax = 0u;  // 004FEF1C xor eax, eax
loc_004FEF1E:
    Push(c, c.ebp);  // 004FEF1E push ebp
    Push(c, c.eax);  // 004FEF1F push eax
    Push(c, c.edi);  // 004FEF20 push edi
    Push(c, c.ebp);  // 004FEF21 push ebp
    Push(c, c.ebp);  // 004FEF22 push ebp
    Push(c, c.ebp);  // 004FEF23 push ebp
    CallAt(c, R32(0x92216Cu), 0x004FEF2A);  // 004FEF24 call [0x0092216C]
    c.eax = R32(c.esp + 0x54u);  // 004FEF2A mov eax, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 004FEF2E add esp, 0x18
    if (c.esi >= c.eax) {  // 004FEF33 jb 0x004FEF46
        c.eax = c.esi + 0x4u;  // 004FEF35 lea eax, [esi+0x04]
        Push(c, c.eax);  // 004FEF38 push eax
        c.ecx = c.esi + 0x1u;  // 004FEF39 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004FEF3C push ecx
        c.ecx = c.esp + 0x3Cu;  // 004FEF3D lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CAD0, 0x004FEF46);  // 004FEF41 call 0x0045CAD0
    }
    c.edx = R32(c.esp + 0x34u);  // 004FEF46 mov edx, [esp+0x34]
    LoadSS(c, 0, R32(c.edx + c.esi * 4));  // 004FEF4A movss xmm0, dword ptr [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 004FEF4F lea eax, [edx+esi*4]
    Push(c, 0x10u);  // 004FEF52 push 0x10
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004FEF54 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x004FEF60);  // 004FEF5A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004FEF60 add esp, 0x04
    if (c.eax != c.ebp) {  // 004FEF65 jz 0x004FEF80
        c.ecx = R32(c.esp + 0x20u);  // 004FEF67 mov ecx, [esp+0x20]
        W32(c.eax, 0x7F4A70u);  // 004FEF6B mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x4EFA40u);  // 004FEF71 mov dword ptr [eax+0x04], 0x4EFA40
        W32(c.eax + 0x8u, c.edi);  // 004FEF78 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 004FEF7B mov [eax+0x0C], ecx
        goto loc_004FEF82;  // 004FEF7E jmp 0x004FEF82
    }
    c.eax = 0u;  // 004FEF80 xor eax, eax
loc_004FEF82:
    Push(c, c.ebp);  // 004FEF82 push ebp
    Push(c, c.eax);  // 004FEF83 push eax
    Push(c, c.edi);  // 004FEF84 push edi
    Push(c, c.ebp);  // 004FEF85 push ebp
    Push(c, c.ebp);  // 004FEF86 push ebp
    Push(c, c.ebp);  // 004FEF87 push ebp
    CallAt(c, R32(0x92216Cu), 0x004FEF8E);  // 004FEF88 call [0x0092216C]
    Push(c, 0x40A00000u);  // 004FEF8E push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004FEF98);  // 004FEF93 call 0x0011E4F0
    c.edx = R32(c.esp + 0x4Cu);  // 004FEF98 mov edx, [esp+0x4C]
    c.esp = c.esp + 0x1Cu;  // 004FEF9C add esp, 0x1C
    c.esi = c.esi + 1u;  // 004FEF9F inc esi
    c.eax = 0u;  // 004FEFA0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 004FEFA4 setl al
    if (c.eax != c.ebp) goto loc_004FED40;  // 004FEFA9 jnz 0x004FED40
    c.edi = R32(c.esp + 0x34u);  // 004FEFAF mov edi, [esp+0x34]
    ua = c.edi; ub = c.ebp;
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 004FEFB5 mov byte ptr [esp+0x78], 0x00
    if (ua != ub) {  // 004FEFBA jz 0x004FEFC5
        Push(c, c.edi);  // 004FEFBC push edi
        CallAt(c, 0x002F5E10, 0x004FEFC2);  // 004FEFBD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FEFC2 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 004FEFC5 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 004FEFCB mov dword ptr [esp+0x78], 0xFFFFFFFF
    if (ua != ub) {  // 004FEFD3 jz 0x004FEFDE
        Push(c, c.eax);  // 004FEFD5 push eax
        CallAt(c, 0x002F5E10, 0x004FEFDB);  // 004FEFD6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FEFDB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x70u);  // 004FEFDE mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 004FEFE2 pop edi
    c.esi = Pop(c);  // 004FEFE3 pop esi
    c.ebp = Pop(c);  // 004FEFE4 pop ebp
    W32(c.fs_base, c.ecx);  // 004FEFE5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FEFEC pop ebx
    c.esp = c.esp + 0x6Cu;  // 004FEFED add esp, 0x6C
    return Ret(c);  // 004FEFF0 ret
}

// Bro_kasserine_pass_ev7__DenleyFlankCall (00503FE0): calls Scr_GetEntArray ("e7_flank_triggers"), DynArray_Resize, Scr_HashName ("kasserine_pass_ev7::DenleyFlankCall"), the script interface's GScr_GetEntVar, ScrCall_ScrEnt_GetScriptNoteworthy, ScrCall_ScrEnt_GetScriptNoteworthy ("right", "SQD_DEN_ENE_10_RightFlank"), BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900 ("left", "SQD_DEN_ENE_09_LeftFlank"), the script interface's Scr_RandomIntRange, Scr_Wait, DynArray_Resize, Scr_HashName ("kasserine_pass_ev7::DenleyFlankCall"), the script interface's GScr_SetEntVar, Scr_Free; sets to 1 the bytes +0x9A0, +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void Bro_kasserine_pass_ev7__DenleyFlankCall(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00503FE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00503FE6 push 0xFFFFFFFF
    Push(c, 0x34748Eu);  // 00503FE8 push 0x34748E
    Push(c, c.eax);  // 00503FED push eax
    c.eax = R32(0x921DBCu);  // 00503FEE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 00503FF3 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9A0u)));  // 00503FFA mov cl, byte ptr [eax+0x9A0]
    c.esp = c.esp - 0x10u;  // 00504000 sub esp, 0x10
    ua = (c.ecx & 0xFF);
    Push(c, c.ebx);  // 00504005 push ebx
    Push(c, c.ebp);  // 00504006 push ebp
    Push(c, c.esi);  // 00504007 push esi
    Push(c, c.edi);  // 00504008 push edi
    if (ua != 0) goto loc_0050424E;  // 00504009 jnz 0x0050424E
    c.ebp = 0u;  // 0050400F xor ebp, ebp
    W8(c.eax + 0x9A0u, uint8_t(0x1u));  // 00504011 mov byte ptr [eax+0x9A0], 0x01
    W32(c.esp + 0x14u, c.ebp);  // 00504018 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 0050401C mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00504020 mov [esp+0x1C], ebp
    Push(c, 0x801020u);  // 00504024 push 0x801020
    c.ecx = c.esp + 0x14u;  // 00504029 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 0050402D mov [esp+0x2C], ebp
    CallAt(c, 0x0011EB50, 0x00504036);  // 00504031 call 0x0011EB50
    Push(c, c.ebp);  // 00504036 push ebp
    c.ecx = c.esp + 0x18u;  // 00504037 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0050403B push ecx
    c.eax = 0xD786B4Cu;  // 0050403C mov eax, 0xD786B4C
    Push(c, c.eax);  // 00504041 push eax
    c.edx = c.esp + 0x1Cu;  // 00504042 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00504046 push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00504047 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x00504051);  // 0050404C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00504051 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00504054 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00504058 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x00504062);  // 0050405D call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 00504062 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 00504066 xor eax, eax
    c.esi = 0u;  // 00504068 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0050406C setnle al
    if (c.eax == c.ebp) goto loc_005040CB;  // 00504071 jz 0x005040CB
loc_00504073:
    if (c.esi < c.ecx) {  // 00504075 jnb 0x00504080
        c.eax = R32(c.esp + 0x14u);  // 00504077 mov eax, [esp+0x14]
        c.edi = c.eax + c.esi * 4;  // 0050407B lea edi, [eax+esi*4]
        goto loc_00504098;  // 0050407E jmp 0x00504098
    }
    c.eax = c.esi + 0x1u;  // 00504080 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00504083 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00504086 push ecx
    Push(c, c.eax);  // 00504087 push eax
    c.ecx = c.esp + 0x1Cu;  // 00504088 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00504091);  // 0050408C call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00504091 mov edx, [esp+0x14]
    c.edi = c.edx + c.esi * 4;  // 00504095 lea edi, [edx+esi*4]
loc_00504098:
    c.eax = c.esp + 0x10u;  // 00504098 lea eax, [esp+0x10]
    Push(c, 0x800FFCu);  // 0050409C push 0x800FFC
    Push(c, c.eax);  // 005040A1 push eax
    CallAt(c, 0x0011D890, 0x005040A7);  // 005040A2 call 0x0011D890
    c.eax = R32(c.eax);  // 005040A7 mov eax, [eax]
    c.ecx = R32(c.edi);  // 005040A9 mov ecx, [edi]
    Push(c, c.eax);  // 005040AB push eax
    Push(c, 0xE2A210CFu);  // 005040AC push 0xE2A210CF
    Push(c, c.ecx);  // 005040B1 push ecx
    CallAt(c, R32(0x9221C0u), 0x005040B8);  // 005040B2 call [0x009221C0]
    c.ecx = R32(c.esp + 0x30u);  // 005040B8 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 005040BC add esp, 0x14
    c.esi = c.esi + 1u;  // 005040BF inc esi
    c.eax = 0u;  // 005040C0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005040C4 setl al
    if (c.eax != c.ebp) goto loc_00504073;  // 005040C9 jnz 0x00504073
loc_005040CB:
    c.ecx = c.esp + 0x10u;  // 005040CB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005040CF push ecx
    c.ecx = c.esp + 0x34u;  // 005040D0 lea ecx, [esp+0x34]
    CallAt(c, 0x0011A0D0, 0x005040D9);  // 005040D4 call 0x0011A0D0
    Push(c, 0x83B7B4u);  // 005040D9 push 0x83B7B4
    Push(c, c.eax);  // 005040DE push eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 005040DF mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D7C0, 0x005040E9);  // 005040E4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005040E9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005040EC lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005040F0 mov bl, al
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 005040F2 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x005040FC);  // 005040F7 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005040FE jz 0x0050412E
        Push(c, c.ecx);  // 00504100 push ecx
        W32(c.esp + 0x14u, c.esp);  // 00504101 mov [esp+0x14], esp
        c.eax = c.esp;  // 00504105 mov eax, esp
        Push(c, c.ecx);  // 00504107 push ecx
        c.ecx = c.esp;  // 00504108 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0050410A mov [esp+0x18], esp
        Push(c, 0x800FE0u);  // 0050410E push 0x800FE0
        W8(c.eax, uint8_t(0x1u));  // 00504113 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x0050411B);  // 00504116 call 0x0011EB50
        c.edx = R32(0x921DBCu);  // 0050411B mov edx, [0x00921DBC]
        Push(c, c.ecx);  // 00504121 push ecx
        c.ecx = R32(c.edx + 0x974u);  // 00504122 mov ecx, [edx+0x974]
        c.eax = c.esp;  // 00504128 mov eax, esp
        W32(c.eax, c.ecx);  // 0050412A mov [eax], ecx
        goto loc_0050418F;  // 0050412C jmp 0x0050418F
    }
    c.edx = c.esp + 0x10u;  // 0050412E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00504132 push edx
    c.ecx = c.esp + 0x34u;  // 00504133 lea ecx, [esp+0x34]
    CallAt(c, 0x0011A0D0, 0x0050413C);  // 00504137 call 0x0011A0D0
    Push(c, 0x83B7C4u);  // 0050413C push 0x83B7C4
    Push(c, c.eax);  // 00504141 push eax
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 00504142 mov byte ptr [esp+0x30], 0x03
    CallAt(c, 0x0011D7C0, 0x0050414C);  // 00504147 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0050414C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0050414F lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00504153 mov bl, al
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00504155 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x0050415F);  // 0050415A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0050419B;  // 00504161 jz 0x0050419B
    Push(c, c.ecx);  // 00504163 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00504164 mov [esp+0x14], esp
    c.eax = c.esp;  // 00504168 mov eax, esp
    Push(c, c.ecx);  // 0050416A push ecx
    c.ecx = c.esp;  // 0050416B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0050416D mov [esp+0x18], esp
    Push(c, 0x800FC4u);  // 00504171 push 0x800FC4
    W8(c.eax, uint8_t(0x1u));  // 00504176 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0050417E);  // 00504179 call 0x0011EB50
    Push(c, c.ecx);  // 0050417E push ecx
    c.ecx = R32(0x921DBCu);  // 0050417F mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 00504185 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 0050418B mov eax, esp
    W32(c.eax, c.edx);  // 0050418D mov [eax], edx
loc_0050418F:
    W32(c.esp + 0x1Cu, c.esp);  // 0050418F mov [esp+0x1C], esp
    CallAt(c, 0x004F4900, 0x00504198);  // 00504193 call 0x004F4900
    c.esp = c.esp + 0xCu;  // 00504198 add esp, 0x0C
loc_0050419B:
    Push(c, 0x10u);  // 0050419B push 0x10
    Push(c, 0x6u);  // 0050419D push 0x06
    CallAt(c, R32(0x922234u), 0x005041A5);  // 0050419F call [0x00922234]
    c.esp = c.esp + 0x4u;  // 005041A5 add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005041A8 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 005041AC movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x005041B6);  // 005041B1 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x20u);  // 005041B6 mov ecx, [esp+0x20]
    c.eax = 0u;  // 005041BA xor eax, eax
    c.esp = c.esp + 0x4u;  // 005041BC add esp, 0x04
    c.esi = 0u;  // 005041BF xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005041C3 setnle al
    if (c.eax == c.ebp) goto loc_00504228;  // 005041C8 jz 0x00504228
    c.ebx = c.ebx;  // 005041CA lea ebx, [ebx]
loc_005041D0:
    if (c.esi < c.ecx) {  // 005041D2 jnb 0x005041DD
        c.eax = R32(c.esp + 0x14u);  // 005041D4 mov eax, [esp+0x14]
        c.edi = c.eax + c.esi * 4;  // 005041D8 lea edi, [eax+esi*4]
        goto loc_005041F5;  // 005041DB jmp 0x005041F5
    }
    c.eax = c.esi + 0x1u;  // 005041DD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005041E0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005041E3 push ecx
    Push(c, c.eax);  // 005041E4 push eax
    c.ecx = c.esp + 0x1Cu;  // 005041E5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005041EE);  // 005041E9 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005041EE mov edx, [esp+0x14]
    c.edi = c.edx + c.esi * 4;  // 005041F2 lea edi, [edx+esi*4]
loc_005041F5:
    c.eax = c.esp + 0x10u;  // 005041F5 lea eax, [esp+0x10]
    Push(c, 0x800FFCu);  // 005041F9 push 0x800FFC
    Push(c, c.eax);  // 005041FE push eax
    CallAt(c, 0x0011D890, 0x00504204);  // 005041FF call 0x0011D890
    c.eax = R32(c.eax);  // 00504204 mov eax, [eax]
    c.ecx = R32(c.edi);  // 00504206 mov ecx, [edi]
    Push(c, c.eax);  // 00504208 push eax
    Push(c, 0xE2A210CFu);  // 00504209 push 0xE2A210CF
    Push(c, c.ecx);  // 0050420E push ecx
    CallAt(c, R32(0x9221BCu), 0x00504215);  // 0050420F call [0x009221BC]
    c.ecx = R32(c.esp + 0x30u);  // 00504215 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 00504219 add esp, 0x14
    c.esi = c.esi + 1u;  // 0050421C inc esi
    c.eax = 0u;  // 0050421D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00504221 setl al
    if (c.eax != c.ebp) goto loc_005041D0;  // 00504226 jnz 0x005041D0
loc_00504228:
    c.ecx = R32(0x921DBCu);  // 00504228 mov ecx, [0x00921DBC]
    W8(c.ecx + 0x9A0u, uint8_t(0x0u));  // 0050422E mov byte ptr [ecx+0x9A0], 0x00
    c.eax = R32(c.esp + 0x14u);  // 00504235 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0050423B mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua == ub) goto loc_0050424E;  // 00504243 jz 0x0050424E
    Push(c, c.eax);  // 00504245 push eax
    CallAt(c, 0x002F5E10, 0x0050424B);  // 00504246 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0050424B add esp, 0x04
loc_0050424E:
    c.ecx = R32(c.esp + 0x20u);  // 0050424E mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00504252 pop edi
    c.esi = Pop(c);  // 00504253 pop esi
    c.ebp = Pop(c);  // 00504254 pop ebp
    W32(c.fs_base, c.ecx);  // 00504255 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050425C pop ebx
    c.esp = c.esp + 0x1Cu;  // 0050425D add esp, 0x1C
    return Ret(c);  // 00504260 ret
}

// BroLvl_kasspass_EndOn_SetGoalPosFromNode_targetname (00507C40): calls the script interface's Scr_EndOn, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrPathNode_GetOrigin, the script interface's Objective_SetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetOrigin, the script interface's ScrPathNode_GetOrigin, the script interface's Scr_DistanceSquared, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's ScrPathNode_GetOrigin, the script interface's Scr_DistanceSquared, the script interface's Scr_QueueNotify, Scr_Wait, ScrCall_ScrPathNode_GetTarget, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x5CAAE04A, 0x3DCCCCCD, 0xEDC6DDD3, 0xDA611AE2); sets to 1 the byte +0x78 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_EndOn_SetGoalPosFromNode_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 00507C40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00507C46 push 0xFFFFFFFF
    Push(c, 0x34783Du);  // 00507C48 push 0x34783D
    Push(c, c.eax);  // 00507C4D push eax
    c.eax = R32(0x921DBCu);  // 00507C4E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 00507C53 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 00507C5A sub esp, 0x54
    ua = c.eax;
    Push(c, c.ebx);  // 00507C5F push ebx
    Push(c, c.ebp);  // 00507C60 push ebp
    Push(c, c.esi);  // 00507C61 push esi
    if (ua != 0) {  // 00507C62 jz 0x00507C69
        c.eax = c.eax + 0x4u;  // 00507C64 add eax, 0x04
        goto loc_00507C6B;  // 00507C67 jmp 0x00507C6B
    }
    c.eax = 0u;  // 00507C69 xor eax, eax
loc_00507C6B:
    c.eax = R32(c.eax);  // 00507C6B mov eax, [eax]
    Push(c, 0x5CAAE04Au);  // 00507C6D push 0x5CAAE04A
    Push(c, c.eax);  // 00507C72 push eax
    CallAt(c, R32(0x922188u), 0x00507C79);  // 00507C73 call [0x00922188]
    c.ebp = R32(0x8C8660u);  // 00507C79 mov ebp, [0x008C8660]
    c.eax = R32(c.esp + 0x7Cu);  // 00507C7F mov eax, [esp+0x7C]
    c.esi = R32(c.esp + 0x78u);  // 00507C83 mov esi, [esp+0x78]
    c.esp = c.esp + 0x8u;  // 00507C87 add esp, 0x08
loc_00507C8A:
    W32(c.esp + 0xCu, c.eax);  // 00507C8A mov [esp+0x0C], eax
    c.edi = c.edi;  // 00507C8E mov edi, edi
loc_00507C90:
    if (c.eax == 0) goto loc_00507EC5;  // 00507C92 jz 0x00507EC5
    if (c.eax == 0xFFFFFFFFu) goto loc_00507EC5;  // 00507C9B jz 0x00507EC5
    c.eax = c.esp + 0xCu;  // 00507CA1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00507CA5 push eax
    Push(c, c.esi);  // 00507CA6 push esi
    CallAt(c, R32(0x922688u), 0x00507CAD);  // 00507CA7 call [0x00922688]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x80u)));  // 00507CAD mov al, byte ptr [esp+0x80]
    c.esp = c.esp + 0x8u;  // 00507CB4 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00507CB9 jz 0x00507CFA
        c.ecx = R32(c.esp + 0xCu);  // 00507CBB mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00507CBF push ecx
        c.edx = c.esp + 0x58u;  // 00507CC0 lea edx, [esp+0x58]
        Push(c, c.edx);  // 00507CC4 push edx
        CallAt(c, R32(0x922AB8u), 0x00507CCB);  // 00507CC5 call [0x00922AB8]
        c.ecx = R32(c.eax);  // 00507CCB mov ecx, [eax]
        W32(c.esp + 0x38u, c.ecx);  // 00507CCD mov [esp+0x38], ecx
        c.edx = R32(c.eax + 0x4u);  // 00507CD1 mov edx, [eax+0x04]
        c.ecx = R32(0x921DBCu);  // 00507CD4 mov ecx, [0x00921DBC]
        W32(c.esp + 0x3Cu, c.edx);  // 00507CDA mov [esp+0x3C], edx
        c.eax = R32(c.eax + 0x8u);  // 00507CDE mov eax, [eax+0x08]
        c.edx = c.esp + 0x38u;  // 00507CE1 lea edx, [esp+0x38]
        W32(c.esp + 0x40u, c.eax);  // 00507CE5 mov [esp+0x40], eax
        c.eax = R32(c.ecx + 0x9E4u);  // 00507CE9 mov eax, [ecx+0x9E4]
        Push(c, c.edx);  // 00507CEF push edx
        Push(c, c.eax);  // 00507CF0 push eax
        CallAt(c, R32(0x9222CCu), 0x00507CF7);  // 00507CF1 call [0x009222CC]
        c.esp = c.esp + 0x10u;  // 00507CF7 add esp, 0x10
    }
    Push(c, 0x10u);  // 00507CFA push 0x10
    CallAt(c, R32(0x922928u), 0x00507D02);  // 00507CFC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00507D02 add esp, 0x04
    if (c.eax != 0) {  // 00507D07 jz 0x00507D1E
        W32(c.eax, 0x7FFB54u);  // 00507D09 mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x4u, 0x4FB800u);  // 00507D0F mov dword ptr [eax+0x04], 0x4FB800
        W32(c.eax + 0x8u, c.esi);  // 00507D16 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 00507D19 mov [eax+0x0C], ebp
        goto loc_00507D20;  // 00507D1C jmp 0x00507D20
    }
    c.eax = 0u;  // 00507D1E xor eax, eax
loc_00507D20:
    Push(c, 0x0u);  // 00507D20 push 0x00
    Push(c, c.eax);  // 00507D22 push eax
    Push(c, c.esi);  // 00507D23 push esi
    Push(c, 0x0u);  // 00507D24 push 0x00
    Push(c, 0x0u);  // 00507D26 push 0x00
    Push(c, 0x0u);  // 00507D28 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00507D30);  // 00507D2A call [0x0092216C]
    c.eax = R32(0x921DD0u);  // 00507D30 mov eax, [0x00921DD0]
    Push(c, c.eax);  // 00507D35 push eax
    c.ecx = c.esp + 0x58u;  // 00507D36 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00507D3A push ecx
    CallAt(c, R32(0x922B20u), 0x00507D41);  // 00507D3B call [0x00922B20]
    c.edx = R32(c.eax);  // 00507D41 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00507D43 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00507D47 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00507D4A mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00507D4E mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 00507D51 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 00507D55 push eax
    c.ecx = c.esp + 0x6Cu;  // 00507D56 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00507D5A push ecx
    W32(c.esp + 0x48u, c.edx);  // 00507D5B mov [esp+0x48], edx
    CallAt(c, R32(0x922AB8u), 0x00507D65);  // 00507D5F call [0x00922AB8]
    c.edx = R32(c.eax);  // 00507D65 mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 00507D67 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00507D6B mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 00507D6E mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 00507D72 mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 00507D75 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00507D79 push eax
    c.ecx = c.esp + 0x50u;  // 00507D7A lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00507D7E push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 00507D7F mov [esp+0x5C], edx
    CallAt(c, R32(0x92226Cu), 0x00507D89);  // 00507D83 call [0x0092226C]
    x87_push(c, double(F(0x7F51CCu)));  // 00507D89 fld [0x007F51CC]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00507D8F fxch st1
    c.esp = c.esp + 0x30u;  // 00507D91 add esp, 0x30
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00507D94 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00507D96 fstp st0
    if (!(da > db)) goto loc_00507E15;  // 00507D98 jbe 0x00507E15
    c.ebx = c.ebx;  // 00507D9A lea ebx, [ebx]
loc_00507DA0:
    Push(c, 0x3DCCCCCDu);  // 00507DA0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00507DAA);  // 00507DA5 call 0x0011E4F0
    c.edx = R32(0x921DD0u);  // 00507DAA mov edx, [0x00921DD0]
    Push(c, c.edx);  // 00507DB0 push edx
    c.eax = c.esp + 0x44u;  // 00507DB1 lea eax, [esp+0x44]
    Push(c, c.eax);  // 00507DB5 push eax
    CallAt(c, R32(0x922B20u), 0x00507DBC);  // 00507DB6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00507DBC mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00507DBE mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00507DC2 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 00507DC5 mov ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edx);  // 00507DC9 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00507DCD mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00507DD0 push ecx
    c.edx = c.esp + 0x58u;  // 00507DD1 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00507DD5 push edx
    W32(c.esp + 0x34u, c.eax);  // 00507DD6 mov [esp+0x34], eax
    CallAt(c, R32(0x922AB8u), 0x00507DE0);  // 00507DDA call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00507DE0 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00507DE2 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00507DE6 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00507DE9 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00507DED mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 00507DF0 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00507DF4 push ecx
    c.edx = c.esp + 0x3Cu;  // 00507DF5 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00507DF9 push edx
    W32(c.esp + 0x48u, c.eax);  // 00507DFA mov [esp+0x48], eax
    CallAt(c, R32(0x92226Cu), 0x00507E04);  // 00507DFE call [0x0092226C]
    x87_push(c, double(F(0x7F51CCu)));  // 00507E04 fld [0x007F51CC]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00507E0A fxch st1
    c.esp = c.esp + 0x1Cu;  // 00507E0C add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00507E0F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00507E11 fstp st0
    if (da > db) goto loc_00507DA0;  // 00507E13 jnbe 0x00507DA0
loc_00507E15:
    Push(c, 0xEDC6DDD3u);  // 00507E15 push 0xEDC6DDD3
    Push(c, c.esi);  // 00507E1A push esi
    CallAt(c, R32(0x9221A4u), 0x00507E21);  // 00507E1B call [0x009221A4]
    Push(c, 0x0u);  // 00507E21 push 0x00
    CallAt(c, 0x0011E4F0, 0x00507E28);  // 00507E23 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00507E28 add esp, 0x0C
    c.eax = c.esp + 0x10u;  // 00507E2B lea eax, [esp+0x10]
    Push(c, c.eax);  // 00507E2F push eax
    c.ecx = c.esp + 0x10u;  // 00507E30 lea ecx, [esp+0x10]
    CallAt(c, 0x00119A80, 0x00507E39);  // 00507E34 call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 00507E3C lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00507E40 setnz bl
    CallAt(c, 0x0011D640, 0x00507E48);  // 00507E43 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00507E4A jz 0x00507EBB
        Push(c, 0x82DDA8u);  // 00507E4C push 0x82DDA8
        c.ecx = c.esp + 0x78u;  // 00507E51 lea ecx, [esp+0x78]
        CallAt(c, 0x0011EB50, 0x00507E5A);  // 00507E55 call 0x0011EB50
        c.ecx = c.esp + 0x14u;  // 00507E5A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00507E5E push ecx
        c.ecx = c.esp + 0x10u;  // 00507E5F lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0x0u);  // 00507E63 mov dword ptr [esp+0x6C], 0x00
        CallAt(c, 0x00119A80, 0x00507E70);  // 00507E6B call 0x00119A80
        Push(c, 0x0u);  // 00507E70 push 0x00
        Push(c, 0x0u);  // 00507E72 push 0x00
        c.edx = c.esp + 0x7Cu;  // 00507E74 lea edx, [esp+0x7C]
        Push(c, c.edx);  // 00507E78 push edx
        Push(c, c.eax);  // 00507E79 push eax
        W8(c.esp + 0x78u, uint8_t(0x1u));  // 00507E7A mov byte ptr [esp+0x78], 0x01
        CallAt(c, R32(0x9221CCu), 0x00507E85);  // 00507E7F call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 00507E85 add esp, 0x10
        if (c.eax == 0xFFFFFFFFu) {  // 00507E8B jnz 0x00507E8F
            c.eax = 0u;  // 00507E8D xor eax, eax
        }
        c.ecx = c.esp + 0x14u;  // 00507E8F lea ecx, [esp+0x14]
        W32(c.esp + 0xCu, c.eax);  // 00507E93 mov [esp+0x0C], eax
        W8(c.esp + 0x68u, uint8_t(0x0u));  // 00507E97 mov byte ptr [esp+0x68], 0x00
        CallAt(c, 0x0011D640, 0x00507EA1);  // 00507E9C call 0x0011D640
        c.ecx = c.esp + 0x74u;  // 00507EA1 lea ecx, [esp+0x74]
        W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 00507EA5 mov dword ptr [esp+0x68], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00507EB2);  // 00507EAD call 0x0011D640
        c.eax = R32(c.esp + 0xCu);  // 00507EB2 mov eax, [esp+0x0C]
        goto loc_00507C90;  // 00507EB6 jmp 0x00507C90
    }
    c.eax = R32(0x922EA0u);  // 00507EBB mov eax, [0x00922EA0]
    goto loc_00507C8A;  // 00507EC0 jmp 0x00507C8A
loc_00507EC5:
    c.eax = R32(0x921DBCu);  // 00507EC5 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00507ECC jz 0x00507ED3
        c.eax = c.eax + 0x4u;  // 00507ECE add eax, 0x04
        goto loc_00507ED5;  // 00507ED1 jmp 0x00507ED5
    }
    c.eax = 0u;  // 00507ED3 xor eax, eax
loc_00507ED5:
    c.eax = R32(c.eax);  // 00507ED5 mov eax, [eax]
    Push(c, 0xDA611AE2u);  // 00507ED7 push 0xDA611AE2
    Push(c, c.eax);  // 00507EDC push eax
    CallAt(c, R32(0x9221A4u), 0x00507EE3);  // 00507EDD call [0x009221A4]
    c.ecx = R32(c.esp + 0x68u);  // 00507EE3 mov ecx, [esp+0x68]
    c.esp = c.esp + 0x8u;  // 00507EE7 add esp, 0x08
    c.esi = Pop(c);  // 00507EEA pop esi
    c.ebp = Pop(c);  // 00507EEB pop ebp
    W32(c.fs_base, c.ecx);  // 00507EEC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00507EF3 pop ebx
    c.esp = c.esp + 0x60u;  // 00507EF4 add esp, 0x60
    return Ret(c);  // 00507EF7 ret
}

// BroLvl_kasserine_pass_Event5Fences_2 (00508310): calls BroLvl_kasserine_pass_SpawnEvent5Panzers, BroLvl_kasserine_pass_SpawnSniperJeep, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroLvl_kasserine_pass_RestoreEngineers, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("e5_fence_left", "fence_left"), the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("e5_fence_right", "fence_right"), the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_Event4SpawnEngineers, BroLvl_kasserine_pass_JeepSniped; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event5Fences_2(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00508310 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00508316 push 0xFFFFFFFF
    Push(c, 0x3478B3u);  // 00508318 push 0x3478B3
    Push(c, c.eax);  // 0050831D push eax
    W32(c.fs_base, c.esp);  // 0050831E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00508325 sub esp, 0x10
    Push(c, c.esi);  // 00508328 push esi
    Push(c, c.edi);  // 00508329 push edi
    CallAt(c, 0x004FCAD0, 0x0050832F);  // 0050832A call 0x004FCAD0
    CallAt(c, 0x004FD090, 0x00508334);  // 0050832F call 0x004FD090
    c.eax = R32(0x921DBCu);  // 00508334 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 0050833B jz 0x00508342
        c.eax = c.eax + 0x4u;  // 0050833D add eax, 0x04
        goto loc_00508344;  // 00508340 jmp 0x00508344
    }
    c.eax = 0u;  // 00508342 xor eax, eax
loc_00508344:
    c.esi = R32(c.eax);  // 00508344 mov esi, [eax]
    Push(c, 0xCu);  // 00508346 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050834E);  // 00508348 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050834E add esp, 0x04
    if (c.eax != 0) {  // 00508353 jz 0x00508367
        W32(c.eax, 0x7F5BA0u);  // 00508355 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x501DD0u);  // 0050835B mov dword ptr [eax+0x04], 0x501DD0
        W32(c.eax + 0x8u, c.esi);  // 00508362 mov [eax+0x08], esi
        goto loc_00508369;  // 00508365 jmp 0x00508369
    }
    c.eax = 0u;  // 00508367 xor eax, eax
loc_00508369:
    Push(c, 0x0u);  // 00508369 push 0x00
    Push(c, c.eax);  // 0050836B push eax
    Push(c, c.esi);  // 0050836C push esi
    Push(c, 0x0u);  // 0050836D push 0x00
    Push(c, 0x0u);  // 0050836F push 0x00
    Push(c, 0x0u);  // 00508371 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00508379);  // 00508373 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00508379 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050837E add esp, 0x18
    if (c.eax != 0) {  // 00508383 jz 0x0050838A
        c.ecx = c.eax + 0x4u;  // 00508385 lea ecx, [eax+0x04]
        goto loc_0050838C;  // 00508388 jmp 0x0050838C
    }
    c.ecx = 0u;  // 0050838A xor ecx, ecx
loc_0050838C:
    c.eax = 0x404E5193u;  // 0050838C mov eax, 0x404E5193
    Push(c, c.eax);  // 00508391 push eax
    Push(c, c.ecx);  // 00508392 push ecx
    c.ecx = R32(c.ecx);  // 00508393 mov ecx, [ecx]
    c.eax = c.esp;  // 00508395 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00508397 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0050839B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005083A2);  // 0050839D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005083A2 add esp, 0x08
    CallAt(c, 0x004FD770, 0x005083AA);  // 005083A5 call 0x004FD770
    c.eax = R32(0x921DBCu);  // 005083AA mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005083B1 jz 0x005083B8
        c.eax = c.eax + 0x4u;  // 005083B3 add eax, 0x04
        goto loc_005083BA;  // 005083B6 jmp 0x005083BA
    }
    c.eax = 0u;  // 005083B8 xor eax, eax
loc_005083BA:
    c.esi = R32(c.eax);  // 005083BA mov esi, [eax]
    Push(c, 0x10u);  // 005083BC push 0x10
    CallAt(c, R32(0x922928u), 0x005083C4);  // 005083BE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005083C4 add esp, 0x04
    if (c.eax != 0) {  // 005083C9 jz 0x005083E4
        W32(c.eax, 0x7F4A28u);  // 005083CB mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F6620u);  // 005083D1 mov dword ptr [eax+0x04], 0x4F6620
        W32(c.eax + 0x8u, c.esi);  // 005083D8 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x0u);  // 005083DB mov dword ptr [eax+0x0C], 0x00
        goto loc_005083E6;  // 005083E2 jmp 0x005083E6
    }
    c.eax = 0u;  // 005083E4 xor eax, eax
loc_005083E6:
    Push(c, 0x0u);  // 005083E6 push 0x00
    Push(c, c.eax);  // 005083E8 push eax
    Push(c, c.esi);  // 005083E9 push esi
    Push(c, 0x0u);  // 005083EA push 0x00
    Push(c, 0x0u);  // 005083EC push 0x00
    Push(c, 0x0u);  // 005083EE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005083F6);  // 005083F0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005083F6 add esp, 0x18
    Push(c, 0x7FFFE0u);  // 005083F9 push 0x7FFFE0
    c.ecx = c.esp + 0x10u;  // 005083FE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00508407);  // 00508402 call 0x0011EB50
    Push(c, 0x800458u);  // 00508407 push 0x800458
    c.ecx = c.esp + 0xCu;  // 0050840C lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0x0u);  // 00508410 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0050841D);  // 00508418 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB34u));  // 0050841D movss xmm0, dword ptr [0x0083EB34]
    Push(c, 0x0u);  // 00508425 push 0x00
    Push(c, 0x0u);  // 00508427 push 0x00
    Push(c, 0x0u);  // 00508429 push 0x00
    c.edx = c.esp + 0x18u;  // 0050842B lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0050842F push 0xD786B4C
    Push(c, c.edx);  // 00508434 push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00508435 mov byte ptr [esp+0x34], 0x01
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0050843A movss [esp+0x28], xmm0
    CallAt(c, R32(0x9221C4u), 0x00508446);  // 00508440 call [0x009221C4]
    Push(c, 0x0u);  // 00508446 push 0x00
    Push(c, 0x0u);  // 00508448 push 0x00
    Push(c, 0x0u);  // 0050844A push 0x00
    c.edi = c.eax;  // 0050844C mov edi, eax
    c.eax = c.esp + 0x28u;  // 0050844E lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00508452 push 0xD786B4C
    Push(c, c.eax);  // 00508457 push eax
    CallAt(c, R32(0x9221C4u), 0x0050845E);  // 00508458 call [0x009221C4]
    Push(c, 0x14u);  // 0050845E push 0x14
    c.esi = c.eax;  // 00508460 mov esi, eax
    CallAt(c, R32(0x922928u), 0x00508468);  // 00508462 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 00508468 add esp, 0x2C
    if (c.eax != 0) {  // 0050846D jz 0x0050848B
        c.ecx = R32(c.esp + 0x14u);  // 0050846F mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4BCCu);  // 00508473 mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x4F1340u);  // 00508479 mov dword ptr [eax+0x04], 0x4F1340
        W32(c.eax + 0x8u, c.esi);  // 00508480 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00508483 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ecx);  // 00508486 mov [eax+0x10], ecx
        goto loc_0050848D;  // 00508489 jmp 0x0050848D
    }
    c.eax = 0u;  // 0050848B xor eax, eax
loc_0050848D:
    Push(c, 0x0u);  // 0050848D push 0x00
    Push(c, c.eax);  // 0050848F push eax
    Push(c, c.esi);  // 00508490 push esi
    Push(c, 0x0u);  // 00508491 push 0x00
    Push(c, 0x0u);  // 00508493 push 0x00
    Push(c, 0x0u);  // 00508495 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050849D);  // 00508497 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0050849D add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 005084A0 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 005084A4 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x005084AE);  // 005084A9 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005084AE lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005084B2 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005084BF);  // 005084BA call 0x0011D640
    Push(c, 0x7FFFD0u);  // 005084BF push 0x7FFFD0
    c.ecx = c.esp + 0x18u;  // 005084C4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005084CD);  // 005084C8 call 0x0011EB50
    Push(c, 0x80044Cu);  // 005084CD push 0x80044C
    c.ecx = c.esp + 0x14u;  // 005084D2 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x2u);  // 005084D6 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011EB50, 0x005084E3);  // 005084DE call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 005084E3 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 005084EB push 0x00
    Push(c, 0x0u);  // 005084ED push 0x00
    Push(c, 0x0u);  // 005084EF push 0x00
    c.edx = c.esp + 0x20u;  // 005084F1 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005084F5 push 0xD786B4C
    Push(c, c.edx);  // 005084FA push edx
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 005084FB mov byte ptr [esp+0x34], 0x03
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00508500 movss [esp+0x20], xmm0
    CallAt(c, R32(0x9221C4u), 0x0050850C);  // 00508506 call [0x009221C4]
    Push(c, 0x0u);  // 0050850C push 0x00
    Push(c, 0x0u);  // 0050850E push 0x00
    Push(c, 0x0u);  // 00508510 push 0x00
    c.edi = c.eax;  // 00508512 mov edi, eax
    c.eax = c.esp + 0x30u;  // 00508514 lea eax, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 00508518 push 0xD786B4C
    Push(c, c.eax);  // 0050851D push eax
    CallAt(c, R32(0x9221C4u), 0x00508524);  // 0050851E call [0x009221C4]
    Push(c, 0x14u);  // 00508524 push 0x14
    c.esi = c.eax;  // 00508526 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0050852E);  // 00508528 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 0050852E add esp, 0x2C
    if (c.eax != 0) {  // 00508533 jz 0x00508551
        c.ecx = R32(c.esp + 0xCu);  // 00508535 mov ecx, [esp+0x0C]
        W32(c.eax, 0x7F4BCCu);  // 00508539 mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x4F1340u);  // 0050853F mov dword ptr [eax+0x04], 0x4F1340
        W32(c.eax + 0x8u, c.esi);  // 00508546 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00508549 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ecx);  // 0050854C mov [eax+0x10], ecx
        goto loc_00508553;  // 0050854F jmp 0x00508553
    }
    c.eax = 0u;  // 00508551 xor eax, eax
loc_00508553:
    Push(c, 0x0u);  // 00508553 push 0x00
    Push(c, c.eax);  // 00508555 push eax
    Push(c, c.esi);  // 00508556 push esi
    Push(c, 0x0u);  // 00508557 push 0x00
    Push(c, 0x0u);  // 00508559 push 0x00
    Push(c, 0x0u);  // 0050855B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00508563);  // 0050855D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00508563 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00508566 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 0050856A mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x00508574);  // 0050856F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00508574 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00508578 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00508585);  // 00508580 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00508585 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00508589 pop edi
    W32(c.fs_base, c.ecx);  // 0050858A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00508591 pop esi
    c.esp = c.esp + 0x1Cu;  // 00508592 add esp, 0x1C
    return Ret(c);  // 00508595 ret
}

// BroLvl_kasserine_pass_Event3RuinsExplode (0050CCF0): calls the script interface's GScr_GetEntArray ("e3_ruins_aslode_trigger"), BroScr_TriggerOn, ScrWait_NotifyName ("trigger"), DynArray_Resize (2 times), the script interface's ScrEnt_GetHealth, DynArray_Resize, 0x4F95E0, the script interface's GScr_PlaySound ("artillery_generic"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event3RuinsExplode(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0050CCF0 push 0xFFFFFFFF
    Push(c, 0x347BEDu);  // 0050CCF2 push 0x347BED
    c.eax = R32(c.fs_base);  // 0050CCF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050CCFD push eax
    W32(c.fs_base, c.esp);  // 0050CCFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0050CD05 sub esp, 0x2C
    Push(c, c.ebx);  // 0050CD08 push ebx
    Push(c, c.ebp);  // 0050CD09 push ebp
    Push(c, c.esi);  // 0050CD0A push esi
    Push(c, c.edi);  // 0050CD0B push edi
    Push(c, 0x8015E8u);  // 0050CD0C push 0x8015E8
    c.ecx = c.esp + 0x14u;  // 0050CD11 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0050CD1A);  // 0050CD15 call 0x0011EB50
    c.edi = 0u;  // 0050CD1A xor edi, edi
    Push(c, c.edi);  // 0050CD1C push edi
    Push(c, c.edi);  // 0050CD1D push edi
    Push(c, c.edi);  // 0050CD1E push edi
    c.eax = c.esp + 0x1Cu;  // 0050CD1F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0050CD23 push 0xD786B4C
    Push(c, c.eax);  // 0050CD28 push eax
    W32(c.esp + 0x58u, c.edi);  // 0050CD29 mov [esp+0x58], edi
    CallAt(c, R32(0x9221C4u), 0x0050CD33);  // 0050CD2D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0050CD33 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0050CD36 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0050CD3A mov esi, eax
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0050CD3C mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050CD49);  // 0050CD44 call 0x0011D640
    Push(c, c.ecx);  // 0050CD49 push ecx
    c.eax = c.esp;  // 0050CD4A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0050CD4C mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0050CD50 mov [eax], esi
    CallAt(c, 0x0019B940, 0x0050CD57);  // 0050CD52 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 0050CD57 add esp, 0x04
    Push(c, 0x83AA58u);  // 0050CD5A push 0x83AA58
    Push(c, c.ecx);  // 0050CD5F push ecx
    c.eax = c.esp;  // 0050CD60 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0050CD62 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0050CD66 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0050CD6D);  // 0050CD68 call 0x0011E750
    c.eax = R32(0x921DBCu);  // 0050CD6D mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x890u);  // 0050CD72 mov ecx, [eax+0x890]
    c.edx = 0u;  // 0050CD78 xor edx, edx
    c.esp = c.esp + 0x8u;  // 0050CD7A add esp, 0x08
    c.esi = 0u;  // 0050CD7D xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0050CD81 setnle dl
    W32(c.esp + 0x10u, c.edi);  // 0050CD84 mov [esp+0x10], edi
    c.ecx = c.edx;  // 0050CD88 mov ecx, edx
    if (c.ecx == c.edi) goto loc_0050CE62;  // 0050CD8C jz 0x0050CE62
    c.ebx = 0x1u;  // 0050CD92 mov ebx, 0x01
    goto loc_0050CDA0;  // 0050CD97 jmp 0x0050CDA0
loc_0050CDA0:
    c.ebp = c.eax + 0x888u;  // 0050CDA0 lea ebp, [eax+0x888]
    if (c.esi >= R32(c.ebp + 0x8u)) {  // 0050CDA9 jb 0x0050CDB7
        c.eax = c.ebx + 0x3u;  // 0050CDAB lea eax, [ebx+0x03]
        Push(c, c.eax);  // 0050CDAE push eax
        Push(c, c.ebx);  // 0050CDAF push ebx
        c.ecx = c.ebp;  // 0050CDB0 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0050CDB7);  // 0050CDB2 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0050CDB7 mov eax, [ebp]
    c.edi = c.esi * 4;  // 0050CDBA lea edi, [esi*4]
    c.ecx = R32(c.eax + c.edi * 1);  // 0050CDC1 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0050CDC4 add eax, edi
    Push(c, c.ecx);  // 0050CDC6 push ecx
    CallAt(c, R32(0x922214u), 0x0050CDCD);  // 0050CDC7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0050CDCD add esp, 0x04
    if (c.eax != 0) {  // 0050CDD2 jz 0x0050CE14
        c.ebp = R32(0x921DBCu);  // 0050CDD4 mov ebp, [0x00921DBC]
        c.eax = R32(c.ebp + 0x890u);  // 0050CDDA mov eax, [ebp+0x890]
        c.ebp = c.ebp + 0x888u;  // 0050CDE0 add ebp, 0x888
        if (c.esi >= c.eax) {  // 0050CDE8 jb 0x0050CDF6
            c.edx = c.ebx + 0x3u;  // 0050CDEA lea edx, [ebx+0x03]
            Push(c, c.edx);  // 0050CDED push edx
            Push(c, c.ebx);  // 0050CDEE push ebx
            c.ecx = c.ebp;  // 0050CDEF mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0050CDF6);  // 0050CDF1 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 0050CDF6 mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 0050CDF9 add eax, edi
        c.eax = R32(c.eax);  // 0050CDFB mov eax, [eax]
        Push(c, c.eax);  // 0050CDFD push eax
        CallAt(c, R32(0x922B90u), 0x0050CE04);  // 0050CDFE call [0x00922B90]
        c.ecx = 0u;  // 0050CE04 xor ecx, ecx
        c.esp = c.esp + 0x4u;  // 0050CE06 add esp, 0x04
        SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0050CE0B setnle cl
        c.eax = c.ecx;  // 0050CE0E mov eax, ecx
        if (c.eax != 0) goto loc_0050CE32;  // 0050CE12 jnz 0x0050CE32
    }
    c.eax = R32(0x921DBCu);  // 0050CE14 mov eax, [0x00921DBC]
    c.edi = R32(c.eax + 0x890u);  // 0050CE19 mov edi, [eax+0x890]
    c.esi = c.esi + 1u;  // 0050CE1F inc esi
    c.ecx = 0u;  // 0050CE20 xor ecx, ecx
    c.ebx = c.ebx + 1u;  // 0050CE22 inc ebx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 0050CE25 setl cl
    if (c.ecx != 0) goto loc_0050CDA0;  // 0050CE2A jnz 0x0050CDA0
    goto loc_0050CE62;  // 0050CE30 jmp 0x0050CE62
loc_0050CE32:
    c.edi = R32(0x921DBCu);  // 0050CE32 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x890u);  // 0050CE38 mov eax, [edi+0x890]
    c.edi = c.edi + 0x888u;  // 0050CE3E add edi, 0x888
    if (c.esi >= c.eax) {  // 0050CE46 jb 0x0050CE57
        c.eax = c.esi + 0x4u;  // 0050CE48 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0050CE4B push eax
        c.ecx = c.esi + 0x1u;  // 0050CE4C lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0050CE4F push ecx
        c.ecx = c.edi;  // 0050CE50 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0050CE57);  // 0050CE52 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 0050CE57 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0050CE59 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0050CE5C mov eax, [eax]
    W32(c.esp + 0x10u, c.eax);  // 0050CE5E mov [esp+0x10], eax
loc_0050CE62:
    c.esi = R32(c.esp + 0x10u);  // 0050CE62 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0050CE66 push esi
    CallAt(c, R32(0x922214u), 0x0050CE6D);  // 0050CE67 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0050CE6D add esp, 0x04
    if (c.eax != 0) {  // 0050CE72 jz 0x0050CED7
        c.ecx = R32(0x921DBCu);  // 0050CE74 mov ecx, [0x00921DBC]
        c.eax = R32(c.ecx + 0x8A8u);  // 0050CE7A mov eax, [ecx+0x8A8]
        Push(c, c.ecx);  // 0050CE80 push ecx
        c.ecx = c.esp;  // 0050CE81 mov ecx, esp
        Push(c, c.ecx);  // 0050CE83 push ecx
        W32(c.ecx, 0x1u);  // 0050CE84 mov dword ptr [ecx], 0x01
        c.ecx = c.esp;  // 0050CE8A mov ecx, esp
        W8(c.ecx, uint8_t(0x0u));  // 0050CE8C mov byte ptr [ecx], 0x00
        LoadSS(c, 0, R32(0x922EACu));  // 0050CE8F movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0050CE97 movss [esp+0x18], xmm0
        c.edx = R32(c.esp + 0x18u);  // 0050CE9D mov edx, [esp+0x18]
        Push(c, c.edx);  // 0050CEA1 push edx
        Push(c, c.ecx);  // 0050CEA2 push ecx
        c.ecx = c.esp;  // 0050CEA3 mov ecx, esp
        W8(c.ecx, uint8_t(0x0u));  // 0050CEA5 mov byte ptr [ecx], 0x00
        W8(c.esp + 0x24u, uint8_t(0x1u));  // 0050CEA8 mov byte ptr [esp+0x24], 0x01
        c.ecx = R32(c.esp + 0x24u);  // 0050CEAD mov ecx, [esp+0x24]
        Push(c, c.ecx);  // 0050CEB1 push ecx
        Push(c, c.ecx);  // 0050CEB2 push ecx
        c.ecx = c.esp;  // 0050CEB3 mov ecx, esp
        W32(c.ecx, c.eax);  // 0050CEB5 mov [ecx], eax
        Push(c, c.ecx);  // 0050CEB7 push ecx
        c.eax = c.esp;  // 0050CEB8 mov eax, esp
        W32(c.eax, c.esi);  // 0050CEBA mov [eax], esi
        CallAt(c, 0x004F95E0, 0x0050CEC1);  // 0050CEBC call 0x004F95E0
        c.esp = c.esp + 0x1Cu;  // 0050CEC1 add esp, 0x1C
        c.ecx = R32(c.esp + 0x3Cu);  // 0050CEC4 mov ecx, [esp+0x3C]
        W32(c.fs_base, c.ecx);  // 0050CEC8 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0050CECF pop edi
        c.esi = Pop(c);  // 0050CED0 pop esi
        c.ebp = Pop(c);  // 0050CED1 pop ebp
        c.ebx = Pop(c);  // 0050CED2 pop ebx
        c.esp = c.esp + 0x38u;  // 0050CED3 add esp, 0x38
        return Ret(c);  // 0050CED6 ret
    }
    Push(c, 0x7F50F0u);  // 0050CED7 push 0x7F50F0
    c.ecx = c.esp + 0x14u;  // 0050CEDC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0050CEE5);  // 0050CEE0 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 0050CEE5 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x8A8u);  // 0050CEEB mov eax, [edx+0x8A8]
    Push(c, 0x0u);  // 0050CEF1 push 0x00
    Push(c, 0x0u);  // 0050CEF3 push 0x00
    Push(c, 0x0u);  // 0050CEF5 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0050CEF7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0050CEFB push ecx
    Push(c, c.eax);  // 0050CEFC push eax
    W32(c.esp + 0x58u, 0x1u);  // 0050CEFD mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221DCu), 0x0050CF0B);  // 0050CF05 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0050CF0B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0050CF0E lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0050CF12 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050CF1F);  // 0050CF1A call 0x0011D640
    c.edx = R32(0x921DBCu);  // 0050CF1F mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x8A8u);  // 0050CF25 mov eax, [edx+0x8A8]
    Push(c, c.eax);  // 0050CF2B push eax
    c.ecx = c.esp + 0x34u;  // 0050CF2C lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0050CF30 push ecx
    CallAt(c, R32(0x922B20u), 0x0050CF37);  // 0050CF31 call [0x00922B20]
    c.edx = R32(c.eax);  // 0050CF37 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0050CF39 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0050CF3C mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 0050CF40 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0050CF43 movss xmm0, dword ptr [esp+0x20]
    Push(c, 0x43FA8000u);  // 0050CF49 push 0x43FA8000
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0050CF4E movss [esp+0x30], xmm0
    W32(c.esp + 0x28u, c.ecx);  // 0050CF54 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0050CF58 movss xmm0, dword ptr [esp+0x28]
    Push(c, 0x43FA8000u);  // 0050CF5E push 0x43FA8000
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0050CF63 movss [esp+0x38], xmm0
    W32(c.esp + 0x30u, c.edx);  // 0050CF69 mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0050CF6D movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB98u));  // 0050CF73 addss xmm0, [0x0083EB98]
    c.eax = c.esp + 0x34u;  // 0050CF7B lea eax, [esp+0x34]
    Push(c, 0x43FA0000u);  // 0050CF7F push 0x43FA0000
    Push(c, c.eax);  // 0050CF84 push eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0050CF85 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922428u), 0x0050CF91);  // 0050CF8B call [0x00922428]
    c.ecx = R32(c.esp + 0x54u);  // 0050CF91 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 0050CF95 add esp, 0x18
    c.edi = Pop(c);  // 0050CF98 pop edi
    c.esi = Pop(c);  // 0050CF99 pop esi
    c.ebp = Pop(c);  // 0050CF9A pop ebp
    W32(c.fs_base, c.ecx);  // 0050CF9B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050CFA2 pop ebx
    c.esp = c.esp + 0x38u;  // 0050CFA3 add esp, 0x38
    return Ret(c);  // 0050CFA6 ret
}

// BroLvl_kasspass_GetEntArray_EntArrayByNameCopy_convoy_group (0050FCE0): calls Scr_GetEntArray ("_convoy_group"), BroLvl_kasspass_EntArrayByNameCopy, Scr_WaitTill, DynArray_Resize (2 times), the script interface's GScr_DisconnectPaths, DynArray_Resize, ScrField_IsSet_2F68C7A5, DynArray_Resize, ScrField_mgturret, the script interface's GScr_Delete, DynArray_Resize, the script interface's GScr_Delete, the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0x423C7949); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_GetEntArray_EntArrayByNameCopy_convoy_group(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0050FCE0 push 0xFFFFFFFF
    Push(c, 0x347F02u);  // 0050FCE2 push 0x347F02
    c.eax = R32(c.fs_base);  // 0050FCE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050FCED push eax
    W32(c.fs_base, c.esp);  // 0050FCEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0050FCF5 sub esp, 0x14
    Push(c, c.ebx);  // 0050FCF8 push ebx
    Push(c, c.ebp);  // 0050FCF9 push ebp
    Push(c, c.esi);  // 0050FCFA push esi
    Push(c, c.edi);  // 0050FCFB push edi
    Push(c, 0x80179Cu);  // 0050FCFC push 0x80179C
    c.eax = c.esp + 0x3Cu;  // 0050FD01 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0050FD05 push eax
    c.ecx = c.esp + 0x18u;  // 0050FD06 lea ecx, [esp+0x18]
    c.ebx = 0u;  // 0050FD0A xor ebx, ebx
    Push(c, c.ecx);  // 0050FD0C push ecx
    W32(c.esp + 0x38u, c.ebx);  // 0050FD0D mov [esp+0x38], ebx
    CallAt(c, 0x0011EEC0, 0x0050FD16);  // 0050FD11 call 0x0011EEC0
    W32(c.esp + 0x24u, c.ebx);  // 0050FD16 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0050FD1A mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0050FD1E mov [esp+0x2C], ebx
    Push(c, c.ebx);  // 0050FD22 push ebx
    c.edx = c.esp + 0x28u;  // 0050FD23 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0050FD27 push edx
    c.eax = 0x2D36ED4Eu;  // 0050FD28 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0050FD2D push eax
    c.eax = c.esp + 0x28u;  // 0050FD2E lea eax, [esp+0x28]
    Push(c, c.eax);  // 0050FD32 push eax
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0050FD33 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011F5D0, 0x0050FD3D);  // 0050FD38 call 0x0011F5D0
    c.esp = c.esp + 0x18u;  // 0050FD3D add esp, 0x18
    c.edx = c.esp + 0x14u;  // 0050FD40 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0050FD44 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0050FD46 mov [esp+0x18], esp
    Push(c, c.edx);  // 0050FD4A push edx
    CallAt(c, 0x0011D5E0, 0x0050FD50);  // 0050FD4B call 0x0011D5E0
    c.esi = R32(c.esp + 0x38u);  // 0050FD50 mov esi, [esp+0x38]
    Push(c, c.ecx);  // 0050FD54 push ecx
    c.eax = c.esp;  // 0050FD55 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0050FD57 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0050FD5B mov [eax], esi
    CallAt(c, 0x0050EFC0, 0x0050FD62);  // 0050FD5D call 0x0050EFC0
    c.esp = c.esp + 0x8u;  // 0050FD62 add esp, 0x08
    c.eax = 0x4DEC9803u;  // 0050FD65 mov eax, 0x4DEC9803
    Push(c, c.eax);  // 0050FD6A push eax
    Push(c, c.ecx);  // 0050FD6B push ecx
    c.eax = c.esp;  // 0050FD6C mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0050FD6E mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0050FD72 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0050FD79);  // 0050FD74 call 0x0011E570
    c.eax = R32(c.esp + 0x28u);  // 0050FD79 mov eax, [esp+0x28]
    c.ecx = 0u;  // 0050FD7D xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 0050FD7F add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0050FD84 setnle cl
    if (c.ecx == c.ebx) goto loc_0050FECA;  // 0050FD89 jz 0x0050FECA
    c.edi = 0u;  // 0050FD8F xor edi, edi
    c.esi = 0x1u;  // 0050FD91 mov esi, 0x01
loc_0050FD96:
    c.ebp = c.esi - 0x1u;  // 0050FD96 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 0050FD9B jnb 0x0050FDA5
        c.eax = R32(c.esp + 0x18u);  // 0050FD9D mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 0050FDA1 add eax, edi
        goto loc_0050FDBA;  // 0050FDA3 jmp 0x0050FDBA
    }
    c.ecx = c.esi + 0x3u;  // 0050FDA5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0050FDA8 push ecx
    Push(c, c.esi);  // 0050FDA9 push esi
    c.ecx = c.esp + 0x20u;  // 0050FDAA lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0050FDB3);  // 0050FDAE call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0050FDB3 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 0050FDB7 lea eax, [edi+edx*1]
loc_0050FDBA:
    c.eax = R32(c.eax);  // 0050FDBA mov eax, [eax]
    Push(c, c.eax);  // 0050FDBC push eax
    CallAt(c, R32(0x922214u), 0x0050FDC3);  // 0050FDBD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0050FDC3 add esp, 0x04
    if (c.eax == 0) goto loc_0050FEAE;  // 0050FDC8 jz 0x0050FEAE
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0050FDD2 jnb 0x0050FDDD
        c.ecx = R32(c.esp + 0x18u);  // 0050FDD4 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0050FDD8 lea eax, [edi+ecx*1]
        goto loc_0050FDF1;  // 0050FDDB jmp 0x0050FDF1
    }
    c.edx = c.esi + 0x3u;  // 0050FDDD lea edx, [esi+0x03]
    Push(c, c.edx);  // 0050FDE0 push edx
    Push(c, c.esi);  // 0050FDE1 push esi
    c.ecx = c.esp + 0x20u;  // 0050FDE2 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0050FDEB);  // 0050FDE6 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0050FDEB mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0050FDEF add eax, edi
loc_0050FDF1:
    c.eax = R32(c.eax);  // 0050FDF1 mov eax, [eax]
    Push(c, c.eax);  // 0050FDF3 push eax
    CallAt(c, R32(0x922570u), 0x0050FDFA);  // 0050FDF4 call [0x00922570]
    c.eax = R32(c.esp + 0x24u);  // 0050FDFA mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0050FDFE add esp, 0x04
    if (c.ebp < c.eax) {  // 0050FE03 jnb 0x0050FE0E
        c.ecx = R32(c.esp + 0x18u);  // 0050FE05 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0050FE09 lea eax, [edi+ecx*1]
        goto loc_0050FE22;  // 0050FE0C jmp 0x0050FE22
    }
    c.edx = c.esi + 0x3u;  // 0050FE0E lea edx, [esi+0x03]
    Push(c, c.edx);  // 0050FE11 push edx
    Push(c, c.esi);  // 0050FE12 push esi
    c.ecx = c.esp + 0x20u;  // 0050FE13 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0050FE1C);  // 0050FE17 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0050FE1C mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0050FE20 add eax, edi
loc_0050FE22:
    c.edx = R32(c.eax);  // 0050FE22 mov edx, [eax]
    Push(c, c.ecx);  // 0050FE24 push ecx
    c.ecx = c.esp;  // 0050FE25 mov ecx, esp
    c.eax = c.esp + 0x38u;  // 0050FE27 lea eax, [esp+0x38]
    W32(c.esp + 0x18u, c.esp);  // 0050FE2B mov [esp+0x18], esp
    Push(c, c.eax);  // 0050FE2F push eax
    W32(c.ecx, c.edx);  // 0050FE30 mov [ecx], edx
    CallAt(c, 0x0012D900, 0x0050FE37);  // 0050FE32 call 0x0012D900
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0050FE37 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0050FE39 add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_0050FE7F;  // 0050FE3E jz 0x0050FE7F
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0050FE44 jnb 0x0050FE4F
        c.ecx = R32(c.esp + 0x18u);  // 0050FE46 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0050FE4A lea eax, [edi+ecx*1]
        goto loc_0050FE63;  // 0050FE4D jmp 0x0050FE63
    }
    c.edx = c.esi + 0x3u;  // 0050FE4F lea edx, [esi+0x03]
    Push(c, c.edx);  // 0050FE52 push edx
    Push(c, c.esi);  // 0050FE53 push esi
    c.ecx = c.esp + 0x20u;  // 0050FE54 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0050FE5D);  // 0050FE58 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0050FE5D mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0050FE61 add eax, edi
loc_0050FE63:
    c.edx = R32(c.eax);  // 0050FE63 mov edx, [eax]
    Push(c, c.ecx);  // 0050FE65 push ecx
    c.ecx = c.esp;  // 0050FE66 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0050FE68 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0050FE6C mov [ecx], edx
    CallAt(c, 0x0012D8B0, 0x0050FE73);  // 0050FE6E call 0x0012D8B0
    c.eax = R32(c.eax);  // 0050FE73 mov eax, [eax]
    Push(c, c.eax);  // 0050FE75 push eax
    CallAt(c, R32(0x922540u), 0x0050FE7C);  // 0050FE76 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0050FE7C add esp, 0x08
loc_0050FE7F:
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0050FE83 jnb 0x0050FE8D
        c.eax = R32(c.esp + 0x18u);  // 0050FE85 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 0050FE89 add eax, edi
        goto loc_0050FEA2;  // 0050FE8B jmp 0x0050FEA2
    }
    c.ecx = c.esi + 0x3u;  // 0050FE8D lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0050FE90 push ecx
    Push(c, c.esi);  // 0050FE91 push esi
    c.ecx = c.esp + 0x20u;  // 0050FE92 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0050FE9B);  // 0050FE96 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0050FE9B mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 0050FE9F lea eax, [edi+edx*1]
loc_0050FEA2:
    c.eax = R32(c.eax);  // 0050FEA2 mov eax, [eax]
    Push(c, c.eax);  // 0050FEA4 push eax
    CallAt(c, R32(0x922540u), 0x0050FEAB);  // 0050FEA5 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0050FEAB add esp, 0x04
loc_0050FEAE:
    c.eax = R32(c.esp + 0x20u);  // 0050FEAE mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 0050FEB2 inc esi
    c.edx = 0u;  // 0050FEB3 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0050FEB5 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0050FEB8 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0050FEBD setl dl
    c.ecx = c.edx;  // 0050FEC0 mov ecx, edx
    if (c.ecx != c.ebx) goto loc_0050FD96;  // 0050FEC4 jnz 0x0050FD96
loc_0050FECA:
    c.eax = R32(0x921DBCu);  // 0050FECA mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 0050FED1 jz 0x0050FED8
        c.eax = c.eax + 0x4u;  // 0050FED3 add eax, 0x04
        goto loc_0050FEDA;  // 0050FED6 jmp 0x0050FEDA
    }
    c.eax = 0u;  // 0050FED8 xor eax, eax
loc_0050FEDA:
    c.eax = R32(c.eax);  // 0050FEDA mov eax, [eax]
    Push(c, 0x423C7949u);  // 0050FEDC push 0x423C7949
    Push(c, c.eax);  // 0050FEE1 push eax
    CallAt(c, R32(0x9221A4u), 0x0050FEE8);  // 0050FEE2 call [0x009221A4]
    c.eax = R32(c.esp + 0x20u);  // 0050FEE8 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0050FEEC add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0050FEF1 mov byte ptr [esp+0x2C], 0x01
    if (ua != ub) {  // 0050FEF6 jz 0x0050FF01
        Push(c, c.eax);  // 0050FEF8 push eax
        CallAt(c, 0x002F5E10, 0x0050FEFE);  // 0050FEF9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050FEFE add esp, 0x04
    }
    c.ecx = c.esp + 0x10u;  // 0050FF01 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0050FF05 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0050FF0E);  // 0050FF09 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 0050FF0E lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0050FF12 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050FF1F);  // 0050FF1A call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0050FF1F mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0050FF23 pop edi
    c.esi = Pop(c);  // 0050FF24 pop esi
    c.ebp = Pop(c);  // 0050FF25 pop ebp
    W32(c.fs_base, c.ecx);  // 0050FF26 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050FF2D pop ebx
    c.esp = c.esp + 0x20u;  // 0050FF2E add esp, 0x20
    return Ret(c);  // 0050FF31 ret
}

// BroLvl_kasserine_pass_Event4CampBattle (00515DE0): calls the script interface's Scr_QueueNotify, Scr_GetEntArray ("e4_camp_battle_guys"), DynArray_Resize, the script interface's GScr_IsAI, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize ("e4_camp_germans"), the script interface's ScrEnt_SetTargetname, BroLvl_kasserine_pass_RunOn_5158C0 ("e4_camp_germans"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (notify hashes 0xFFFFFFFF, 0x9A88F337); sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event4CampBattle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00515DE0 push 0xFFFFFFFF
    Push(c, 0x348376u);  // 00515DE2 push 0x348376
    c.eax = R32(c.fs_base);  // 00515DE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00515DED push eax
    W32(c.fs_base, c.esp);  // 00515DEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00515DF5 sub esp, 0x14
    Push(c, c.ebx);  // 00515DF8 push ebx
    Push(c, c.ebp);  // 00515DF9 push ebp
    c.ebx = 0u;  // 00515DFA xor ebx, ebx
    Push(c, c.esi);  // 00515DFC push esi
    Push(c, c.edi);  // 00515DFD push edi
    W32(c.esp + 0x18u, c.ebx);  // 00515DFE mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00515E02 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00515E06 mov [esp+0x20], ebx
    c.eax = R32(0x921DBCu);  // 00515E0A mov eax, [0x00921DBC]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, c.ebx);  // 00515E11 mov [esp+0x2C], ebx
    if (ua != ub) {  // 00515E15 jz 0x00515E1C
        c.eax = c.eax + 0x4u;  // 00515E17 add eax, 0x04
        goto loc_00515E1E;  // 00515E1A jmp 0x00515E1E
    }
    c.eax = 0u;  // 00515E1C xor eax, eax
loc_00515E1E:
    c.eax = R32(c.eax);  // 00515E1E mov eax, [eax]
    Push(c, 0x9A88F337u);  // 00515E20 push 0x9A88F337
    Push(c, c.eax);  // 00515E25 push eax
    CallAt(c, R32(0x9221A4u), 0x00515E2C);  // 00515E26 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00515E2C add esp, 0x08
    Push(c, 0x8019F4u);  // 00515E2F push 0x8019F4
    c.ecx = c.esp + 0x14u;  // 00515E34 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00515E3D);  // 00515E38 call 0x0011EB50
    Push(c, c.ebx);  // 00515E3D push ebx
    c.ecx = c.esp + 0x1Cu;  // 00515E3E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00515E42 push ecx
    c.eax = 0x2D36ED4Eu;  // 00515E43 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00515E48 push eax
    c.edx = c.esp + 0x1Cu;  // 00515E49 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00515E4D push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00515E4E mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x00515E58);  // 00515E53 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00515E58 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00515E5B lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00515E5F mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00515E68);  // 00515E63 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 00515E68 mov eax, [esp+0x20]
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_00515FB1;  // 00515E6E jle 0x00515FB1
    c.ecx = 0u;  // 00515E74 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00515E78 setnle cl
    if (c.ecx == c.ebx) goto loc_00515F77;  // 00515E7D jz 0x00515F77
    c.edi = 0u;  // 00515E83 xor edi, edi
    c.esi = 0x1u;  // 00515E85 mov esi, 0x01
    c.ebx = c.ebx;  // 00515E8A lea ebx, [ebx]
loc_00515E90:
    c.ebp = c.esi - 0x1u;  // 00515E90 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 00515E95 jnb 0x00515E9F
        c.eax = R32(c.esp + 0x18u);  // 00515E97 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00515E9B add eax, edi
        goto loc_00515EB4;  // 00515E9D jmp 0x00515EB4
    }
    c.ecx = c.esi + 0x3u;  // 00515E9F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00515EA2 push ecx
    Push(c, c.esi);  // 00515EA3 push esi
    c.ecx = c.esp + 0x20u;  // 00515EA4 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00515EAD);  // 00515EA8 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00515EAD mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00515EB1 lea eax, [edi+edx*1]
loc_00515EB4:
    c.eax = R32(c.eax);  // 00515EB4 mov eax, [eax]
    Push(c, c.eax);  // 00515EB6 push eax
    CallAt(c, R32(0x92221Cu), 0x00515EBD);  // 00515EB7 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 00515EBD add esp, 0x04
    if (c.eax == 0) goto loc_00515F5D;  // 00515EC2 jz 0x00515F5D
    if (c.ebp < R32(c.esp + 0x20u)) {  // 00515ECC jnb 0x00515ED6
        c.eax = R32(c.esp + 0x18u);  // 00515ECE mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00515ED2 add eax, edi
        goto loc_00515EEB;  // 00515ED4 jmp 0x00515EEB
    }
    c.ecx = c.esi + 0x3u;  // 00515ED6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00515ED9 push ecx
    Push(c, c.esi);  // 00515EDA push esi
    c.ecx = c.esp + 0x20u;  // 00515EDB lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00515EE4);  // 00515EDF call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00515EE4 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00515EE8 lea eax, [edi+edx*1]
loc_00515EEB:
    c.eax = R32(c.eax);  // 00515EEB mov eax, [eax]
    Push(c, c.eax);  // 00515EED push eax
    CallAt(c, R32(0x922210u), 0x00515EF4);  // 00515EEE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00515EF4 add esp, 0x04
    if (c.eax == 0) goto loc_00515F5D;  // 00515EF9 jz 0x00515F5D
    Push(c, 0x8019E4u);  // 00515EFB push 0x8019E4
    c.ecx = c.esp + 0x14u;  // 00515F00 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00515F09);  // 00515F04 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00515F0D mov byte ptr [esp+0x2C], 0x02
    if (ua < ub) {  // 00515F12 jnb 0x00515F1D
        c.eax = R32(c.esp + 0x18u);  // 00515F14 mov eax, [esp+0x18]
        c.ebp = c.edi + c.eax * 1;  // 00515F18 lea ebp, [edi+eax*1]
        goto loc_00515F32;  // 00515F1B jmp 0x00515F32
    }
    c.ecx = c.esi + 0x3u;  // 00515F1D lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00515F20 push ecx
    Push(c, c.esi);  // 00515F21 push esi
    c.ecx = c.esp + 0x20u;  // 00515F22 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00515F2B);  // 00515F26 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00515F2B mov edx, [esp+0x18]
    c.ebp = c.edi + c.edx * 1;  // 00515F2F lea ebp, [edi+edx*1]
loc_00515F32:
    Push(c, c.ecx);  // 00515F32 push ecx
    c.eax = c.esp + 0x14u;  // 00515F33 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00515F37 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00515F39 mov [esp+0x18], esp
    Push(c, c.eax);  // 00515F3D push eax
    CallAt(c, 0x0011D5E0, 0x00515F43);  // 00515F3E call 0x0011D5E0
    c.ecx = R32(c.ebp);  // 00515F43 mov ecx, [ebp]
    Push(c, c.ecx);  // 00515F46 push ecx
    CallAt(c, R32(0x922B54u), 0x00515F4D);  // 00515F47 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00515F4D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00515F50 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00515F54 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00515F5D);  // 00515F58 call 0x0011D640
loc_00515F5D:
    c.eax = R32(c.esp + 0x20u);  // 00515F5D mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 00515F61 inc esi
    c.ecx = 0u;  // 00515F62 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 00515F64 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00515F67 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 00515F6C setl cl
    if (c.ecx != c.ebx) goto loc_00515E90;  // 00515F71 jnz 0x00515E90
loc_00515F77:
    c.eax = R32(0x921DBCu);  // 00515F77 mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 00515F7E jz 0x00515F85
        c.esi = c.eax + 0x4u;  // 00515F80 lea esi, [eax+0x04]
        goto loc_00515F87;  // 00515F83 jmp 0x00515F87
    }
    c.esi = 0u;  // 00515F85 xor esi, esi
loc_00515F87:
    c.eax = R32(0x922EC0u);  // 00515F87 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 00515F8C push eax
    Push(c, c.ecx);  // 00515F8D push ecx
    c.ecx = c.esp;  // 00515F8E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00515F90 mov [esp+0x1C], esp
    Push(c, 0x8019E4u);  // 00515F94 push 0x8019E4
    CallAt(c, 0x0011EB50, 0x00515F9E);  // 00515F99 call 0x0011EB50
    Push(c, c.ecx);  // 00515F9E push ecx
    c.ecx = R32(c.esi);  // 00515F9F mov ecx, [esi]
    c.eax = c.esp;  // 00515FA1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00515FA3 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00515FA7 mov [eax], ecx
    CallAt(c, 0x005158C0, 0x00515FAE);  // 00515FA9 call 0x005158C0
    c.esp = c.esp + 0xCu;  // 00515FAE add esp, 0x0C
loc_00515FB1:
    c.eax = R32(0x921DBCu);  // 00515FB1 mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 00515FB8 jz 0x00515FBF
        c.eax = c.eax + 0x4u;  // 00515FBA add eax, 0x04
        goto loc_00515FC1;  // 00515FBD jmp 0x00515FC1
    }
    c.eax = 0u;  // 00515FBF xor eax, eax
loc_00515FC1:
    c.esi = R32(c.eax);  // 00515FC1 mov esi, [eax]
    Push(c, 0xCu);  // 00515FC3 push 0x0C
    CallAt(c, R32(0x922928u), 0x00515FCB);  // 00515FC5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00515FCB add esp, 0x04
    if (c.eax != c.ebx) {  // 00515FD0 jz 0x00515FE4
        W32(c.eax, 0x7F5BA0u);  // 00515FD2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5029F0u);  // 00515FD8 mov dword ptr [eax+0x04], 0x5029F0
        W32(c.eax + 0x8u, c.esi);  // 00515FDF mov [eax+0x08], esi
        goto loc_00515FE6;  // 00515FE2 jmp 0x00515FE6
    }
    c.eax = 0u;  // 00515FE4 xor eax, eax
loc_00515FE6:
    Push(c, c.ebx);  // 00515FE6 push ebx
    Push(c, c.eax);  // 00515FE7 push eax
    Push(c, c.esi);  // 00515FE8 push esi
    Push(c, c.ebx);  // 00515FE9 push ebx
    Push(c, c.ebx);  // 00515FEA push ebx
    Push(c, c.ebx);  // 00515FEB push ebx
    CallAt(c, R32(0x92216Cu), 0x00515FF2);  // 00515FEC call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00515FF2 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00515FF7 add esp, 0x18
    if (c.eax != c.ebx) {  // 00515FFC jz 0x00516003
        c.eax = c.eax + 0x4u;  // 00515FFE add eax, 0x04
        goto loc_00516005;  // 00516001 jmp 0x00516005
    }
    c.eax = 0u;  // 00516003 xor eax, eax
loc_00516005:
    c.esi = R32(c.eax);  // 00516005 mov esi, [eax]
    Push(c, 0xCu);  // 00516007 push 0x0C
    CallAt(c, R32(0x922928u), 0x0051600F);  // 00516009 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051600F add esp, 0x04
    if (c.eax != c.ebx) {  // 00516014 jz 0x00516028
        W32(c.eax, 0x7F5BA0u);  // 00516016 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50E760u);  // 0051601C mov dword ptr [eax+0x04], 0x50E760
        W32(c.eax + 0x8u, c.esi);  // 00516023 mov [eax+0x08], esi
        goto loc_0051602A;  // 00516026 jmp 0x0051602A
    }
    c.eax = 0u;  // 00516028 xor eax, eax
loc_0051602A:
    Push(c, c.ebx);  // 0051602A push ebx
    Push(c, c.eax);  // 0051602B push eax
    Push(c, c.esi);  // 0051602C push esi
    Push(c, c.ebx);  // 0051602D push ebx
    Push(c, c.ebx);  // 0051602E push ebx
    Push(c, c.ebx);  // 0051602F push ebx
    CallAt(c, R32(0x92216Cu), 0x00516036);  // 00516030 call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 00516036 mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0051603A add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0051603F mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 00516047 jz 0x00516052
        Push(c, c.eax);  // 00516049 push eax
        CallAt(c, 0x002F5E10, 0x0051604F);  // 0051604A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0051604F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 00516052 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00516056 pop edi
    c.esi = Pop(c);  // 00516057 pop esi
    c.ebp = Pop(c);  // 00516058 pop ebp
    W32(c.fs_base, c.ecx);  // 00516059 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00516060 pop ebx
    c.esp = c.esp + 0x20u;  // 00516061 add esp, 0x20
    return Ret(c);  // 00516064 ret
}

// BroLvl_kasspass_GetEntArray_SetTargetname_m2a1 (005160A0): calls the script interface's GScr_GetEntArray ("m2a1_"), the script interface's ScrEnt_SetTargetname ("m2a1_spawner_"), BroScr_SpawnVehicleFromEnt ("m2a1_"), DynArray_PushBack, the script interface's ScrEnt_SetHealth, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, Scr_Wait, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3F000000, 0x4106DC9F); threads of BroLvl_kasserine_pass_SpawnTierGuys; in an SEH frame, its script strings released
void BroLvl_kasspass_GetEntArray_SetTargetname_m2a1(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005160A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005160A6 push 0xFFFFFFFF
    Push(c, 0x348390u);  // 005160A8 push 0x348390
    Push(c, c.eax);  // 005160AD push eax
    c.eax = R32(0x921DBCu);  // 005160AE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 005160B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005160BA sub esp, 0x10
    Push(c, c.ebp);  // 005160BD push ebp
    Push(c, c.esi);  // 005160BE push esi
    c.esi = 0u;  // 005160BF xor esi, esi
    Push(c, c.edi);  // 005160C1 push edi
    W32(c.eax + 0x9D0u, 0x3u);  // 005160C2 mov dword ptr [eax+0x9D0], 0x03
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005160CC or ebp, 0xFFFFFFFF
loc_005160D0:
    Push(c, c.esi);  // 005160D0 push esi
    c.ecx = c.esp + 0x14u;  // 005160D1 lea ecx, [esp+0x14]
    Push(c, 0x800630u);  // 005160D5 push 0x800630
    Push(c, c.ecx);  // 005160DA push ecx
    CallAt(c, 0x0011A7D0, 0x005160E0);  // 005160DB call 0x0011A7D0
    Push(c, 0x0u);  // 005160E0 push 0x00
    Push(c, 0x0u);  // 005160E2 push 0x00
    Push(c, 0x0u);  // 005160E4 push 0x00
    Push(c, 0xD786B4Cu);  // 005160E6 push 0xD786B4C
    Push(c, c.eax);  // 005160EB push eax
    W32(c.esp + 0x44u, 0x0u);  // 005160EC mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x005160FA);  // 005160F4 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 005160FA add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 005160FD lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00516101 mov edi, eax
    W32(c.esp + 0x24u, c.ebp);  // 00516103 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x0051610C);  // 00516107 call 0x0011D640
    Push(c, c.esi);  // 0051610C push esi
    c.edx = c.esp + 0x18u;  // 0051610D lea edx, [esp+0x18]
    Push(c, 0x801A08u);  // 00516111 push 0x801A08
    Push(c, c.edx);  // 00516116 push edx
    CallAt(c, 0x0011A7D0, 0x0051611C);  // 00516117 call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 0051611C add esp, 0x08
    c.ecx = c.esp;  // 0051611F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00516121 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00516125 push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 00516126 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D5E0, 0x00516133);  // 0051612E call 0x0011D5E0
    Push(c, c.edi);  // 00516133 push edi
    CallAt(c, R32(0x922B54u), 0x0051613A);  // 00516134 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0051613A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0051613D lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebp);  // 00516141 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x0051614A);  // 00516145 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 0051614A mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x844u);  // 0051614F mov ecx, [eax+0x844]
    Push(c, c.ecx);  // 00516155 push ecx
    Push(c, c.ecx);  // 00516156 push ecx
    c.edx = c.esp;  // 00516157 mov edx, esp
    W32(c.esp + 0x20u, c.esp);  // 00516159 mov [esp+0x20], esp
    Push(c, c.esi);  // 0051615D push esi
    Push(c, 0x800630u);  // 0051615E push 0x800630
    Push(c, c.edx);  // 00516163 push edx
    CallAt(c, 0x0011A7D0, 0x00516169);  // 00516164 call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 00516169 add esp, 0x08
    c.eax = c.esp;  // 0051616C mov eax, esp
    W32(c.eax, c.edi);  // 0051616E mov [eax], edi
    c.eax = c.esp + 0x18u;  // 00516170 lea eax, [esp+0x18]
    W32(c.esp + 0x24u, c.esp);  // 00516174 mov [esp+0x24], esp
    Push(c, c.eax);  // 00516178 push eax
    CallAt(c, 0x00133EB0, 0x0051617E);  // 00516179 call 0x00133EB0
    c.esp = c.esp + 0x10u;  // 0051617E add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00516181 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00516185 push ecx
    c.ecx = R32(0x921DBCu);  // 00516186 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x870u;  // 0051618C add ecx, 0x870
    CallAt(c, 0x00015B50, 0x00516197);  // 00516192 call 0x00015B50
    c.edx = R32(c.esp + 0xCu);  // 00516197 mov edx, [esp+0x0C]
    Push(c, 0x2710u);  // 0051619B push 0x2710
    Push(c, c.edx);  // 005161A0 push edx
    CallAt(c, R32(0x922B94u), 0x005161A7);  // 005161A1 call [0x00922B94]
    Push(c, 0x0u);  // 005161A7 push 0x00
    CallAt(c, 0x0011E4F0, 0x005161AE);  // 005161A9 call 0x0011E4F0
    c.edi = R32(c.esp + 0x18u);  // 005161AE mov edi, [esp+0x18]
    Push(c, 0x10u);  // 005161B2 push 0x10
    CallAt(c, R32(0x922928u), 0x005161BA);  // 005161B4 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 005161BA add esp, 0x10
    if (c.eax != 0) {  // 005161BF jz 0x005161D6
        W32(c.eax, 0x7F4A1Cu);  // 005161C1 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5149D0u);  // 005161C7 mov dword ptr [eax+0x04], 0x5149D0
        W32(c.eax + 0x8u, c.edi);  // 005161CE mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005161D1 mov [eax+0x0C], esi
        goto loc_005161D8;  // 005161D4 jmp 0x005161D8
    }
    c.eax = 0u;  // 005161D6 xor eax, eax
loc_005161D8:
    Push(c, 0x0u);  // 005161D8 push 0x00
    Push(c, c.eax);  // 005161DA push eax
    Push(c, c.edi);  // 005161DB push edi
    Push(c, 0x0u);  // 005161DC push 0x00
    Push(c, 0x0u);  // 005161DE push 0x00
    Push(c, 0x0u);  // 005161E0 push 0x00
    CallAt(c, R32(0x922168u), 0x005161E8);  // 005161E2 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005161E8 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005161F1);  // 005161EB call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005161F3 jz 0x005161FF
        Push(c, 0x0u);  // 005161F5 push 0x00
        CallAt(c, 0x0011E540, 0x005161FC);  // 005161F7 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005161FC add esp, 0x04
    }
    if (c.esi != 0) goto loc_0051622D;  // 00516201 jnz 0x0051622D
    Push(c, c.esi);  // 00516203 push esi
    CallAt(c, 0x0011E4F0, 0x00516209);  // 00516204 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00516209 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 0051620E add esp, 0x04
    if (c.eax != 0) {  // 00516213 jz 0x0051621A
        c.eax = c.eax + 0x4u;  // 00516215 add eax, 0x04
        goto loc_0051621C;  // 00516218 jmp 0x0051621C
    }
    c.eax = 0u;  // 0051621A xor eax, eax
loc_0051621C:
    c.eax = R32(c.eax);  // 0051621C mov eax, [eax]
    Push(c, 0x8DF674Fu);  // 0051621E push 0x8DF674F
    Push(c, c.eax);  // 00516223 push eax
    CallAt(c, R32(0x9221A4u), 0x0051622A);  // 00516224 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0051622A add esp, 0x08
loc_0051622D:
    c.edi = R32(c.esp + 0xCu);  // 0051622D mov edi, [esp+0x0C]
    Push(c, 0x10u);  // 00516231 push 0x10
    CallAt(c, R32(0x922928u), 0x00516239);  // 00516233 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00516239 add esp, 0x04
    if (c.eax != 0) {  // 0051623E jz 0x00516255
        W32(c.eax, 0x7F4A1Cu);  // 00516240 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x506140u);  // 00516246 mov dword ptr [eax+0x04], 0x506140
        W32(c.eax + 0x8u, c.edi);  // 0051624D mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00516250 mov [eax+0x0C], esi
        goto loc_00516257;  // 00516253 jmp 0x00516257
    }
    c.eax = 0u;  // 00516255 xor eax, eax
loc_00516257:
    Push(c, 0x0u);  // 00516257 push 0x00
    Push(c, c.eax);  // 00516259 push eax
    Push(c, c.edi);  // 0051625A push edi
    Push(c, 0x0u);  // 0051625B push 0x00
    Push(c, 0x0u);  // 0051625D push 0x00
    Push(c, 0x0u);  // 0051625F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00516267);  // 00516261 call [0x0092216C]
    c.edi = R32(c.esp + 0x24u);  // 00516267 mov edi, [esp+0x24]
    Push(c, 0xCu);  // 0051626B push 0x0C
    CallAt(c, R32(0x922928u), 0x00516273);  // 0051626D call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00516273 add esp, 0x1C
    if (c.eax != 0) {  // 00516278 jz 0x0051628C
        W32(c.eax, 0x7F5BA0u);  // 0051627A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F6D20u);  // 00516280 mov dword ptr [eax+0x04], 0x4F6D20
        W32(c.eax + 0x8u, c.edi);  // 00516287 mov [eax+0x08], edi
        goto loc_0051628E;  // 0051628A jmp 0x0051628E
    }
    c.eax = 0u;  // 0051628C xor eax, eax
loc_0051628E:
    Push(c, 0x0u);  // 0051628E push 0x00
    Push(c, c.eax);  // 00516290 push eax
    Push(c, c.edi);  // 00516291 push edi
    Push(c, 0x0u);  // 00516292 push 0x00
    Push(c, 0x0u);  // 00516294 push 0x00
    Push(c, 0x0u);  // 00516296 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051629E);  // 00516298 call [0x0092216C]
    Push(c, 0x3F000000u);  // 0051629E push 0x3F000000
    CallAt(c, R32(0x922230u), 0x005162A9);  // 005162A3 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005162A9 fadd [0x0083EB24]
    c.esp = c.esp + 0x18u;  // 005162AF add esp, 0x18
    FstpF(c, c.esp);  // 005162B2 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005162BA);  // 005162B5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005162BA add esp, 0x04
    c.esi = c.esi + 1u;  // 005162BD inc esi
    if (int32_t(c.esi) < int32_t(0x3u)) goto loc_005160D0;  // 005162C1 jl 0x005160D0
    c.eax = R32(0x921DBCu);  // 005162C7 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005162CE jz 0x005162D5
        c.eax = c.eax + 0x4u;  // 005162D0 add eax, 0x04
        goto loc_005162D7;  // 005162D3 jmp 0x005162D7
    }
    c.eax = 0u;  // 005162D5 xor eax, eax
loc_005162D7:
    c.ecx = R32(c.eax);  // 005162D7 mov ecx, [eax]
    Push(c, 0x4106DC9Fu);  // 005162D9 push 0x4106DC9F
    Push(c, c.ecx);  // 005162DE push ecx
    CallAt(c, R32(0x9221A4u), 0x005162E5);  // 005162DF call [0x009221A4]
    c.ecx = R32(c.esp + 0x24u);  // 005162E5 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005162E9 add esp, 0x08
    c.edi = Pop(c);  // 005162EC pop edi
    c.esi = Pop(c);  // 005162ED pop esi
    W32(c.fs_base, c.ecx);  // 005162EE mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005162F5 pop ebp
    c.esp = c.esp + 0x1Cu;  // 005162F6 add esp, 0x1C
    return Ret(c);  // 005162F9 ret
}

// BroLvl_kasserine_pass_AttachDriverPassenger_2 (00524CD0): calls the script interface's GScr_GetVehicleNode ("targetname"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_AttachPath, Scr_Wait, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_f_f_KASSPASS_52C9B0 ("tag_driver"), Scr_StartThread_ent_str_f_f_KASSPASS_52C9B0 ("tag_passenger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_JeepToEndNode; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_AttachDriverPassenger_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00524CD0 push 0xFFFFFFFF
    Push(c, 0x348C2Cu);  // 00524CD2 push 0x348C2C
    c.eax = R32(c.fs_base);  // 00524CD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00524CDD push eax
    W32(c.fs_base, c.esp);  // 00524CDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00524CE5 sub esp, 0x10
    Push(c, c.ebx);  // 00524CE8 push ebx
    Push(c, c.esi);  // 00524CE9 push esi
    c.ebx = 0u;  // 00524CEA xor ebx, ebx
    Push(c, 0x82DDA8u);  // 00524CEC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00524CF1 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebx);  // 00524CF5 mov [esp+0x24], ebx
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00524CF9 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011EB50, 0x00524D06);  // 00524D01 call 0x0011EB50
    Push(c, c.ebx);  // 00524D06 push ebx
    Push(c, c.ebx);  // 00524D07 push ebx
    c.eax = c.esp + 0x18u;  // 00524D08 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00524D0C push eax
    c.ecx = c.esp + 0x34u;  // 00524D0D lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00524D11 push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00524D12 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221D0u), 0x00524D1D);  // 00524D17 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00524D1D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00524D20 lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.eax);  // 00524D24 mov [esp+0x0C], eax
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00524D28 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00524D31);  // 00524D2C call 0x0011D640
    c.edx = R32(0x921DBCu);  // 00524D31 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 00524D37 mov eax, [edx+0x898]
    Push(c, c.eax);  // 00524D3D push eax
    CallAt(c, 0x0011DB20, 0x00524D43);  // 00524D3E call 0x0011DB20
    c.esi = c.eax;  // 00524D43 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00524D45 add esp, 0x04
    if (c.esi == c.ebx) {  // 00524D4A jnz 0x00524D51
        c.esi = 0x922E94u;  // 00524D4C mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00524D51 push 0xF895A04C
    c.ecx = c.esi;  // 00524D56 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00524D5D);  // 00524D58 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00524D5F jnz 0x00524D73
        c.eax = R32(0x922EB4u);  // 00524D61 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00524D66 push eax
        Push(c, 0xF895A04Cu);  // 00524D67 push 0xF895A04C
        c.ecx = c.esi;  // 00524D6C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00524D73);  // 00524D6E call 0x0011EA10
    }
    W32(c.eax, 0xE2AAA9BEu);  // 00524D73 mov dword ptr [eax], 0xE2AAA9BE
    c.eax = R32(0x921DBCu);  // 00524D79 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x898u);  // 00524D7E mov eax, [eax+0x898]
    Push(c, c.eax);  // 00524D84 push eax
    CallAt(c, 0x0011DB20, 0x00524D8A);  // 00524D85 call 0x0011DB20
    c.esi = c.eax;  // 00524D8A mov esi, eax
    c.esp = c.esp + 0x4u;  // 00524D8C add esp, 0x04
    if (c.esi == c.ebx) {  // 00524D91 jnz 0x00524D98
        c.esi = 0x922E94u;  // 00524D93 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00524D98 push 0xFD2768EA
    c.ecx = c.esi;  // 00524D9D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00524DA4);  // 00524D9F call 0x0011DB70
    if (c.eax == c.ebx) {  // 00524DA6 jnz 0x00524DB6
        Push(c, 0xFFFFFFFFu);  // 00524DA8 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 00524DAA push 0xFD2768EA
        c.ecx = c.esi;  // 00524DAF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00524DB6);  // 00524DB1 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0xCu);  // 00524DB6 mov ecx, [esp+0x0C]
    W32(c.eax, c.ecx);  // 00524DBA mov [eax], ecx
    c.edx = R32(0x921DBCu);  // 00524DBC mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x898u);  // 00524DC2 mov esi, [edx+0x898]
    Push(c, 0xCu);  // 00524DC8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00524DD0);  // 00524DCA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00524DD0 add esp, 0x04
    if (c.eax != c.ebx) {  // 00524DD5 jz 0x00524DE9
        W32(c.eax, 0x7F5BA0u);  // 00524DD7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5245C0u);  // 00524DDD mov dword ptr [eax+0x04], 0x5245C0
        W32(c.eax + 0x8u, c.esi);  // 00524DE4 mov [eax+0x08], esi
        goto loc_00524DEB;  // 00524DE7 jmp 0x00524DEB
    }
    c.eax = 0u;  // 00524DE9 xor eax, eax
loc_00524DEB:
    Push(c, c.ebx);  // 00524DEB push ebx
    Push(c, c.eax);  // 00524DEC push eax
    Push(c, c.esi);  // 00524DED push esi
    Push(c, c.ebx);  // 00524DEE push ebx
    Push(c, c.ebx);  // 00524DEF push ebx
    Push(c, c.ebx);  // 00524DF0 push ebx
    CallAt(c, R32(0x92216Cu), 0x00524DF7);  // 00524DF1 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00524DF7 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x898u);  // 00524DFC mov eax, [eax+0x898]
    c.ecx = c.esp + 0x24u;  // 00524E02 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00524E06 push ecx
    Push(c, c.eax);  // 00524E07 push eax
    CallAt(c, R32(0x92287Cu), 0x00524E0E);  // 00524E08 call [0x0092287C]
    Push(c, c.ebx);  // 00524E0E push ebx
    CallAt(c, 0x0011E4F0, 0x00524E14);  // 00524E0F call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 00524E14 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 00524E1A mov eax, [edx+0x898]
    Push(c, c.eax);  // 00524E20 push eax
    CallAt(c, R32(0x922880u), 0x00524E27);  // 00524E21 call [0x00922880]
    c.eax = R32(0x921DBCu);  // 00524E27 mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x898u);  // 00524E2C mov esi, [eax+0x898]
    Push(c, 0xCu);  // 00524E32 push 0x0C
    CallAt(c, R32(0x922928u), 0x00524E3A);  // 00524E34 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 00524E3A add esp, 0x2C
    if (c.eax != c.ebx) {  // 00524E3F jz 0x00524E53
        W32(c.eax, 0x7F5BA0u);  // 00524E41 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EF6A0u);  // 00524E47 mov dword ptr [eax+0x04], 0x4EF6A0
        W32(c.eax + 0x8u, c.esi);  // 00524E4E mov [eax+0x08], esi
        goto loc_00524E55;  // 00524E51 jmp 0x00524E55
    }
    c.eax = 0u;  // 00524E53 xor eax, eax
loc_00524E55:
    Push(c, c.ebx);  // 00524E55 push ebx
    Push(c, c.eax);  // 00524E56 push eax
    Push(c, c.esi);  // 00524E57 push esi
    Push(c, c.ebx);  // 00524E58 push ebx
    Push(c, c.ebx);  // 00524E59 push ebx
    Push(c, c.ebx);  // 00524E5A push ebx
    CallAt(c, R32(0x92216Cu), 0x00524E61);  // 00524E5B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00524E61 add esp, 0x18
    Push(c, 0x7F5C28u);  // 00524E64 push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 00524E69 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00524E72);  // 00524E6D call 0x0011EB50
    c.ecx = c.esp + 0xBu;  // 00524E72 lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 00524E76 push ecx
    Push(c, c.eax);  // 00524E77 push eax
    c.eax = R32(0x921DBCu);  // 00524E78 mov eax, [0x00921DBC]
    c.edx = c.eax + 0x898u;  // 00524E7D lea edx, [eax+0x898]
    c.eax = R32(c.eax + 0x880u);  // 00524E83 mov eax, [eax+0x880]
    Push(c, c.edx);  // 00524E89 push edx
    Push(c, c.ecx);  // 00524E8A push ecx
    c.ecx = c.esp;  // 00524E8B mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00524E8D mov [esp+0x24], esp
    Push(c, 0x51CD30u);  // 00524E91 push 0x51CD30
    Push(c, c.ebx);  // 00524E96 push ebx
    Push(c, c.ebx);  // 00524E97 push ebx
    Push(c, c.ebx);  // 00524E98 push ebx
    Push(c, c.ebx);  // 00524E99 push ebx
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00524E9A mov byte ptr [esp+0x44], 0x02
    W8(c.esp + 0x2Fu, uint8_t((c.ebx & 0xFF)));  // 00524E9F mov byte ptr [esp+0x2F], bl
    W32(c.ecx, c.eax);  // 00524EA3 mov [ecx], eax
    CallAt(c, 0x0052C9B0, 0x00524EAA);  // 00524EA5 call 0x0052C9B0
    c.esp = c.esp + 0x24u;  // 00524EAA add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00524EAD lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00524EB1 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00524EBA);  // 00524EB5 call 0x0011D640
    Push(c, 0x7F5C18u);  // 00524EBA push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 00524EBF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00524EC8);  // 00524EC3 call 0x0011EB50
    c.ecx = c.esp + 0xBu;  // 00524EC8 lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 00524ECC push ecx
    Push(c, c.eax);  // 00524ECD push eax
    c.eax = R32(0x921DBCu);  // 00524ECE mov eax, [0x00921DBC]
    c.edx = c.eax + 0x898u;  // 00524ED3 lea edx, [eax+0x898]
    c.eax = R32(c.eax + 0x974u);  // 00524ED9 mov eax, [eax+0x974]
    Push(c, c.edx);  // 00524EDF push edx
    Push(c, c.ecx);  // 00524EE0 push ecx
    c.ecx = c.esp;  // 00524EE1 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00524EE3 mov [esp+0x24], esp
    Push(c, 0x51CD30u);  // 00524EE7 push 0x51CD30
    Push(c, c.ebx);  // 00524EEC push ebx
    Push(c, c.ebx);  // 00524EED push ebx
    Push(c, c.ebx);  // 00524EEE push ebx
    Push(c, c.ebx);  // 00524EEF push ebx
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 00524EF0 mov byte ptr [esp+0x44], 0x03
    W8(c.esp + 0x2Fu, uint8_t((c.ebx & 0xFF)));  // 00524EF5 mov byte ptr [esp+0x2F], bl
    W32(c.ecx, c.eax);  // 00524EF9 mov [ecx], eax
    CallAt(c, 0x0052C9B0, 0x00524F00);  // 00524EFB call 0x0052C9B0
    c.esp = c.esp + 0x24u;  // 00524F00 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00524F03 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00524F07 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00524F10);  // 00524F0B call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 00524F10 mov ecx, [0x00921DBC]
    c.esi = R32(c.ecx + 0x898u);  // 00524F16 mov esi, [ecx+0x898]
    Push(c, 0x10u);  // 00524F1C push 0x10
    CallAt(c, R32(0x922928u), 0x00524F24);  // 00524F1E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00524F24 add esp, 0x04
    if (c.eax != c.ebx) {  // 00524F29 jz 0x00524F40
        W32(c.eax, 0x7F4ADCu);  // 00524F2B mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x4F7890u);  // 00524F31 mov dword ptr [eax+0x04], 0x4F7890
        W32(c.eax + 0x8u, c.esi);  // 00524F38 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00524F3B mov byte ptr [eax+0x0C], bl
        goto loc_00524F42;  // 00524F3E jmp 0x00524F42
    }
    c.eax = 0u;  // 00524F40 xor eax, eax
loc_00524F42:
    Push(c, c.ebx);  // 00524F42 push ebx
    Push(c, c.eax);  // 00524F43 push eax
    Push(c, c.esi);  // 00524F44 push esi
    Push(c, c.ebx);  // 00524F45 push ebx
    Push(c, c.ebx);  // 00524F46 push ebx
    Push(c, c.ebx);  // 00524F47 push ebx
    CallAt(c, R32(0x92216Cu), 0x00524F4E);  // 00524F48 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00524F4E add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 00524F51 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00524F55 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00524F62);  // 00524F5D call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00524F62 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 00524F66 pop esi
    W32(c.fs_base, c.ecx);  // 00524F67 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00524F6E pop ebx
    c.esp = c.esp + 0x1Cu;  // 00524F6F add esp, 0x1C
    return Ret(c);  // 00524F72 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004F0540) { decomp::BroLvl_kasspass_EndOn_GetTagOrigin(ctx); }
DECOMP_FUNC(004F56D0) { decomp::BroLvl_kasspass_Wait_pass_PlayDialogWithNotify_WaitTill_4F4900_KPA_E02L02_HAW_KeepFiring(ctx); }
DECOMP_FUNC(004FE060) { decomp::BroLvl_kasserine_pass_RestoreRedshirts(ctx); }
DECOMP_FUNC(004FED35) { decomp::BroLvl_kasspass_DynArray_ReserveIntNeg1_PROLOGUE_ScrVehNode_GetAngles_p38(ctx); }
DECOMP_FUNC(00503FE0) { decomp::Bro_kasserine_pass_ev7__DenleyFlankCall(ctx); }
DECOMP_FUNC(00507C40) { decomp::BroLvl_kasspass_EndOn_SetGoalPosFromNode_targetname(ctx); }
DECOMP_FUNC(00508310) { decomp::BroLvl_kasserine_pass_Event5Fences_2(ctx); }
DECOMP_FUNC(0050CCF0) { decomp::BroLvl_kasserine_pass_Event3RuinsExplode(ctx); }
DECOMP_FUNC(0050FCE0) { decomp::BroLvl_kasspass_GetEntArray_EntArrayByNameCopy_convoy_group(ctx); }
DECOMP_FUNC(00515DE0) { decomp::BroLvl_kasserine_pass_Event4CampBattle(ctx); }
DECOMP_FUNC(005160A0) { decomp::BroLvl_kasspass_GetEntArray_SetTargetname_m2a1(ctx); }
DECOMP_FUNC(00524CD0) { decomp::BroLvl_kasserine_pass_AttachDriverPassenger_2(ctx); }
