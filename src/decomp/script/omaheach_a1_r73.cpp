// script / OMAHEACH mission section, agent 1 round 73: omaheach level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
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

// BroLvl_omaha_beach_WaitNotify_6925F0 (006925F0): the texts finished spawning; calls ScrWait_NotifyName; the script interface's 0x922188, 0x922DF4, 0x922D0C
void BroLvl_omaha_beach_WaitNotify_6925F0(X86Context& c) {
    Push(c, c.esi);  // 006925F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 006925F1 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 006925F5 push 0x6730AE8
    Push(c, c.esi);  // 006925FA push esi
    CallAt(c, R32(0x922188u), 0x00692601);  // 006925FB call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00692601 add esp, 0x08
    Push(c, 0x7F6000u);  // 00692604 push 0x7F6000
    Push(c, c.ecx);  // 00692609 push ecx
    c.eax = c.esp;  // 0069260A mov eax, esp
    W32(c.eax, c.esi);  // 0069260C mov [eax], esi
    CallAt(c, 0x0011E750, 0x00692613);  // 0069260E call 0x0011E750
    Push(c, 0x40800000u);  // 00692613 push 0x40800000
    Push(c, c.esi);  // 00692618 push esi
    CallAt(c, R32(0x922DF4u), 0x0069261F);  // 00692619 call [0x00922DF4]
    Push(c, 0x49742400u);  // 0069261F push 0x49742400
    Push(c, c.esi);  // 00692624 push esi
    CallAt(c, R32(0x922D0Cu), 0x0069262B);  // 00692625 call [0x00922D0C]
    c.esp = c.esp + 0x18u;  // 0069262B add esp, 0x18
    c.esi = Pop(c);  // 0069262E pop esi
    return Ret(c);  // 0069262F ret
}

// BroLvl_omaha_beach_Wait_692630 (00692630): the texts oma_prime_mortar; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221DC; an SEH frame
void BroLvl_omaha_beach_Wait_692630(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 00692630 push 0xFFFFFFFF
    Push(c, 0x35B670u);  // 00692632 push 0x35B670
    c.eax = R32(c.fs_base);  // 00692637 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069263D push eax
    W32(c.fs_base, c.esp);  // 0069263E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00692645 push ecx
    Push(c, 0x3FC00000u);  // 00692646 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00692650);  // 0069264B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00692650 add esp, 0x04
    Push(c, 0x8159D8u);  // 00692653 push 0x8159D8
    c.ecx = c.esp + 0x4u;  // 00692658 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00692661);  // 0069265C call 0x0011EB50
    c.eax = R32(0x921F94u);  // 00692661 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x854u);  // 00692666 mov eax, [eax+0x854]
    Push(c, 0x0u);  // 0069266C push 0x00
    Push(c, 0x0u);  // 0069266E push 0x00
    Push(c, 0x0u);  // 00692670 push 0x00
    c.ecx = c.esp + 0xCu;  // 00692672 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00692676 push ecx
    Push(c, c.eax);  // 00692677 push eax
    W32(c.esp + 0x20u, 0x0u);  // 00692678 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221DCu), 0x00692686);  // 00692680 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00692686 add esp, 0x14
    c.ecx = c.esp;  // 00692689 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0069268C mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00692699);  // 00692694 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00692699 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0069269D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006926A4 add esp, 0x10
    return Ret(c);  // 006926A7 ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_omaha_beach_WaitNotify_695AE0 (00695AE0): a piece of FUN_00695a10 (+0xD0); the texts death, objective_complete_8; calls ScrWait_NotifyName, Scr_HashName; the script interface's 0x9221A4
void BroLvl_omaha_beach_WaitNotify_695AE0(X86Context& c) {
    Push(c, c.esi);  // 00695AE0 push esi
    Push(c, 0x831F60u);  // 00695AE1 push 0x831F60
    Push(c, c.ecx);  // 00695AE6 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00695AE7 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 00695AEB mov eax, esp
    W32(c.eax, c.ecx);  // 00695AED mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00695AF4);  // 00695AEF call 0x0011E750
    c.eax = R32(0x921F94u);  // 00695AF4 mov eax, [0x00921F94]
    c.edx = R32(c.eax + 0x9C4u);  // 00695AF9 mov edx, [eax+0x9C4]
    c.esp = c.esp + 0x8u;  // 00695AFF add esp, 0x08
    c.edx = c.edx - 1u;  // 00695B02 dec edx
    W32(c.eax + 0x9C4u, c.edx);  // 00695B03 mov [eax+0x9C4], edx
    c.eax = R32(0x921F94u);  // 00695B09 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x9C4u);  // 00695B0E mov ecx, [eax+0x9C4]
    if (int32_t(c.ecx) <= 0) {  // 00695B16 jnle 0x00695B39
        c.edx = c.esp + 0x8u;  // 00695B18 lea edx, [esp+0x08]
        Push(c, 0x815E28u);  // 00695B1C push 0x815E28
        Push(c, c.edx);  // 00695B21 push edx
        c.esi = c.eax + 0x4u;  // 00695B22 lea esi, [eax+0x04]
        CallAt(c, 0x0011D890, 0x00695B2A);  // 00695B25 call 0x0011D890
        c.eax = R32(c.eax);  // 00695B2A mov eax, [eax]
        c.ecx = R32(c.esi);  // 00695B2C mov ecx, [esi]
        Push(c, c.eax);  // 00695B2E push eax
        Push(c, c.ecx);  // 00695B2F push ecx
        CallAt(c, R32(0x9221A4u), 0x00695B36);  // 00695B30 call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 00695B36 add esp, 0x10
    }
    c.esi = Pop(c);  // 00695B39 pop esi
    return Ret(c);  // 00695B3A ret
}

// BroLvl_omaha_beach_WaitLoop_696965 (00696965): a piece of FUN_006964d0 (+0x495); the texts lci_front_gun; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9221DC, 0x922230; a loop; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitLoop_696965(X86Context& c) {
    c.esp = c.esp;  // 00696965 lea esp, [esp]
    c.esp = c.esp;  // 0069696C lea esp, [esp]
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

// BroLvl_omaha_beach_WaitLoop_698109 (00698109): a piece of FUN_006980f0 (+0x19); calls Scr_Wait; the script interface's 0x922558, 0x92222C; a loop; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitLoop_698109(X86Context& c) {
    c.esp = c.esp;  // 00698109 lea esp, [esp]
loc_00698110:
    LoadSS(c, 0, R32(0x922EB8u));  // 00698110 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x4u;  // 00698118 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0069811C push eax
    Push(c, 0x41200000u);  // 0069811D push 0x41200000
    Push(c, c.esi);  // 00698122 push esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00698123 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00698129 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0069812F movss [esp+0x18], xmm0
    CallAt(c, R32(0x922558u), 0x0069813B);  // 00698135 call [0x00922558]
    Push(c, 0x5u);  // 0069813B push 0x05
    CallAt(c, R32(0x92222Cu), 0x00698143);  // 0069813D call [0x0092222C]
    c.esp = c.esp + 0xCu;  // 00698143 add esp, 0x0C
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00698146 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0069814A movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00698154);  // 0069814F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00698154 add esp, 0x04
    goto loc_00698110;  // 00698157 jmp 0x00698110
}

// BroLvl_omaha_beach_WaitLoop_698DEA (00698DEA): a piece of FUN_00698db0 (+0x3A); the texts OMA_E07L04h_HAW_Foxonme; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92220C; a loop; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitLoop_698DEA(X86Context& c) {
    c.ebx = c.ebx;  // 00698DEA lea ebx, [ebx]
loc_00698DF0:
    c.esi = 0u;  // 00698DF0 xor esi, esi
loc_00698DF2:
    Push(c, 0x3F800000u);  // 00698DF2 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00698DFC);  // 00698DF7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00698DFC add esp, 0x04
    c.esi = c.esi + 1u;  // 00698DFF inc esi
    c.eax = 0u;  // 00698E00 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x8u)) ? 1u : 0u);  // 00698E05 setl al
    if (c.eax != 0) goto loc_00698DF2;  // 00698E0A jnz 0x00698DF2
    Push(c, 0x81620Cu);  // 00698E0C push 0x81620C
    c.ecx = c.esp + 0x8u;  // 00698E11 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00698E1A);  // 00698E15 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 00698E1A mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 00698E1F mov eax, [eax+0x8A0]
    Push(c, 0x0u);  // 00698E25 push 0x00
    Push(c, 0x0u);  // 00698E27 push 0x00
    c.ecx = c.esp + 0xCu;  // 00698E29 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00698E2D push ecx
    Push(c, c.eax);  // 00698E2E push eax
    W32(c.esp + 0x20u, 0x0u);  // 00698E2F mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x00698E3D);  // 00698E37 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00698E3D add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00698E40 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00698E44 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00698E51);  // 00698E4C call 0x0011D640
    goto loc_00698DF0;  // 00698E51 jmp 0x00698DF0
}

// BroLvl_omaha_beach_RunOnLoop_69A176 (0069A176): a piece of FUN_0069a110 (+0x66); calls Mission_WaitForMessage; the script interface's 0x9225E4; a loop; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_RunOnLoop_69A176(X86Context& c) {
    c.esp = c.esp;  // 0069A176 lea esp, [esp]
    c.ecx = c.ecx;  // 0069A17D lea ecx, [ecx]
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

// BroLvl_omaha_beach_Event12ChurchGun_WaitNotify_69C020 (0069C020): a piece of BroLvl_omaha_beach_Event12ChurchGun (+0x400); the texts reached_end_node; calls ScrWait_NotifyName, ScrField_fire_sound_IsDefined_OMAHEACH; the script interface's 0x922570, 0x92289C
void BroLvl_omaha_beach_Event12ChurchGun_WaitNotify_69C020(X86Context& c) {
    Push(c, c.ecx);  // 0069C020 push ecx
    Push(c, c.esi);  // 0069C021 push esi
    Push(c, c.edi);  // 0069C022 push edi
    c.edi = R32(c.esp + 0x10u);  // 0069C023 mov edi, [esp+0x10]
    Push(c, 0x83ABFCu);  // 0069C027 push 0x83ABFC
    Push(c, c.ecx);  // 0069C02C push ecx
    c.eax = c.esp;  // 0069C02D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0069C02F mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0069C033 mov [eax], edi
    CallAt(c, 0x0011E750, 0x0069C03A);  // 0069C035 call 0x0011E750
    Push(c, c.edi);  // 0069C03A push edi
    CallAt(c, R32(0x922570u), 0x0069C041);  // 0069C03B call [0x00922570]
    c.esp = c.esp + 0x8u;  // 0069C041 add esp, 0x08
    c.eax = c.esp;  // 0069C044 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069C046 mov [esp+0x14], esp
    c.esi = c.esp + 0x14u;  // 0069C04A lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 0069C04E mov [eax], edi
    CallAt(c, 0x00699BF0, 0x0069C055);  // 0069C050 call 0x00699BF0
    Push(c, c.edi);  // 0069C055 push edi
    CallAt(c, R32(0x92289Cu), 0x0069C05C);  // 0069C056 call [0x0092289C]
    c.esp = c.esp + 0x8u;  // 0069C05C add esp, 0x08
    c.edi = Pop(c);  // 0069C05F pop edi
    c.esi = Pop(c);  // 0069C060 pop esi
    c.ecx = Pop(c);  // 0069C061 pop ecx
    return Ret(c);  // 0069C062 ret
}

// BroLvl_omaha_beach_Event11RescueSquad_WaitNotify_6B2F50 (006B2F50): a piece of BroLvl_omaha_beach_Event11RescueSquad (+0x210); the texts objective_complete_12, ***EVENT 14 - ENTER THE VILLAGE***; calls ScrWait_NotifyName, ScrCall_SendGameMessageBoldCStr_GELA, Scr_AddThreadImport
void BroLvl_omaha_beach_Event11RescueSquad_WaitNotify_6B2F50(X86Context& c) {
    c.eax = R32(0x921F94u);  // 006B2F50 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B2F57 jz 0x006B2F5E
        c.ecx = c.eax + 0x4u;  // 006B2F59 lea ecx, [eax+0x04]
        goto loc_006B2F60;  // 006B2F5C jmp 0x006B2F60
    }
    c.ecx = 0u;  // 006B2F5E xor ecx, ecx
loc_006B2F60:
    Push(c, 0x8166D4u);  // 006B2F60 push 0x8166D4
    Push(c, c.ecx);  // 006B2F65 push ecx
    c.ecx = R32(c.ecx);  // 006B2F66 mov ecx, [ecx]
    c.eax = c.esp;  // 006B2F68 mov eax, esp
    W32(c.eax, c.ecx);  // 006B2F6A mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006B2F71);  // 006B2F6C call 0x0011E750
    Push(c, 0x818294u);  // 006B2F71 push 0x818294
    CallAt(c, 0x006025B0, 0x006B2F7B);  // 006B2F76 call 0x006025B0
    c.eax = R32(0x921F94u);  // 006B2F7B mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006B2F80 add esp, 0x0C
    if (c.eax != 0) {  // 006B2F85 jz 0x006B2F8C
        c.eax = c.eax + 0x4u;  // 006B2F87 add eax, 0x04
        goto loc_006B2F8E;  // 006B2F8A jmp 0x006B2F8E
    }
    c.eax = 0u;  // 006B2F8C xor eax, eax
loc_006B2F8E:
    c.edx = R32(c.eax);  // 006B2F8E mov edx, [eax]
    Push(c, c.ecx);  // 006B2F90 push ecx
    c.ecx = c.esp;  // 006B2F91 mov ecx, esp
    Push(c, 0x6A43F0u);  // 006B2F93 push 0x6A43F0
    Push(c, 0x0u);  // 006B2F98 push 0x00
    Push(c, 0x0u);  // 006B2F9A push 0x00
    Push(c, 0x0u);  // 006B2F9C push 0x00
    Push(c, 0x0u);  // 006B2F9E push 0x00
    W32(c.ecx, c.edx);  // 006B2FA0 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x006B2FA7);  // 006B2FA2 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006B2FA7 add esp, 0x18
    return Ret(c);  // 006B2FAA ret
}

// BroLvl_omaha_beach_WaitTillLoop_6B4046 (006B4046): a piece of FUN_006b3fb0 (+0x96); calls Scr_WaitTill; the script interface's 0x9225E4; a loop; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitTillLoop_6B4046(X86Context& c) {
    c.esp = c.esp;  // 006B4046 lea esp, [esp]
    c.ecx = c.ecx;  // 006B404D lea ecx, [ecx]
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

// BroLvl_omaheach_BroScr_SetWheelSmokeFxCall_OMAHEACH_2_RunOnLoop_6C04FD (006C04FD): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x23BD); the texts end; calls Scr_WaitTillOutputStr_ORAN, ScriptString_Equals, ScriptString_Release; the script interface's 0x9221A4; a loop (the same code as BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBDFD, 0x004DBDFD, of TUNISIA)
void BroLvl_omaheach_BroScr_SetWheelSmokeFxCall_OMAHEACH_2_RunOnLoop_6C04FD(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.ecx = c.ecx;  // 006C04FD lea ecx, [ecx]
loc_006C0500:
    c.edx = c.esp + 0xCu;  // 006C0500 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C0504 push edx
    Push(c, c.edi);  // 006C0505 push edi
    Push(c, c.ecx);  // 006C0506 push ecx
    c.eax = c.esp;  // 006C0507 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 006C0509 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 006C050D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x006C0514);  // 006C050F call 0x004B14F0
    c.eax = c.esp + 0x18u;  // 006C0514 lea eax, [esp+0x18]
    Push(c, 0x832B28u);  // 006C0518 push 0x832B28
    Push(c, c.eax);  // 006C051D push eax
    CallAt(c, 0x0011D7C0, 0x006C0523);  // 006C051E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 006C0523 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_006C0500;  // 006C0528 jz 0x006C0500
    Push(c, 0x6EE43305u);  // 006C052A push 0x6EE43305
    Push(c, c.ebx);  // 006C052F push ebx
    CallAt(c, R32(0x9221A4u), 0x006C0536);  // 006C0530 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006C0536 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006C0539 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 006C053D mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C054A);  // 006C0545 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 006C054A mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 006C054E pop edi
    c.esi = Pop(c);  // 006C054F pop esi
    W32(c.fs_base, c.ecx);  // 006C0550 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C0557 pop ebx
    c.esp = c.esp + 0x44u;  // 006C0558 add esp, 0x44
    return Ret(c);  // 006C055B ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006925F0) { decomp::BroLvl_omaha_beach_WaitNotify_6925F0(ctx); }
DECOMP_FUNC(00692630) { decomp::BroLvl_omaha_beach_Wait_692630(ctx); }
DECOMP_FUNC(00695AE0) { decomp::BroLvl_omaha_beach_WaitNotify_695AE0(ctx); }
DECOMP_FUNC(00696965) { decomp::BroLvl_omaha_beach_WaitLoop_696965(ctx); }
DECOMP_FUNC(00698109) { decomp::BroLvl_omaha_beach_WaitLoop_698109(ctx); }
DECOMP_FUNC(00698DEA) { decomp::BroLvl_omaha_beach_WaitLoop_698DEA(ctx); }
DECOMP_FUNC(0069A176) { decomp::BroLvl_omaha_beach_RunOnLoop_69A176(ctx); }
DECOMP_FUNC(0069C020) { decomp::BroLvl_omaha_beach_Event12ChurchGun_WaitNotify_69C020(ctx); }
DECOMP_FUNC(006B2F50) { decomp::BroLvl_omaha_beach_Event11RescueSquad_WaitNotify_6B2F50(ctx); }
DECOMP_FUNC(006B4046) { decomp::BroLvl_omaha_beach_WaitTillLoop_6B4046(ctx); }
DECOMP_FUNC(006C04FD) { decomp::BroLvl_omaheach_BroScr_SetWheelSmokeFxCall_OMAHEACH_2_RunOnLoop_6C04FD(ctx); }
