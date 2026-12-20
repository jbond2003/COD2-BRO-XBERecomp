// script / OMAHEACH mission section, agent 1 round 75: omaheach level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_omaha_beach_WaitTill_692DC0 (00692DC0): the texts targetname; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x922DF4, 0x922D0C, 0x922D14, 0x922D24, 0x9221CC, 0x922688; an SEH frame
void BroLvl_omaha_beach_WaitTill_692DC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00692DC0 push 0xFFFFFFFF
    Push(c, 0x35B77Au);  // 00692DC2 push 0x35B77A
    c.eax = R32(c.fs_base);  // 00692DC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00692DCD push eax
    W32(c.fs_base, c.esp);  // 00692DCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00692DD5 push ecx
    Push(c, c.esi);  // 00692DD6 push esi
    c.esi = R32(c.esp + 0x18u);  // 00692DD7 mov esi, [esp+0x18]
    Push(c, 0x40800000u);  // 00692DDB push 0x40800000
    Push(c, c.esi);  // 00692DE0 push esi
    W32(c.esp + 0x18u, 0x0u);  // 00692DE1 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922DF4u), 0x00692DEF);  // 00692DE9 call [0x00922DF4]
    Push(c, 0x49742400u);  // 00692DEF push 0x49742400
    Push(c, c.esi);  // 00692DF4 push esi
    CallAt(c, R32(0x922D0Cu), 0x00692DFB);  // 00692DF5 call [0x00922D0C]
    Push(c, 0x1u);  // 00692DFB push 0x01
    Push(c, c.esi);  // 00692DFD push esi
    CallAt(c, R32(0x922D14u), 0x00692E04);  // 00692DFE call [0x00922D14]
    Push(c, 0x0u);  // 00692E04 push 0x00
    Push(c, c.esi);  // 00692E06 push esi
    CallAt(c, R32(0x922D24u), 0x00692E0D);  // 00692E07 call [0x00922D24]
    c.esp = c.esp + 0x20u;  // 00692E0D add esp, 0x20
    Push(c, 0x82DDA8u);  // 00692E10 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 00692E15 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00692E1E);  // 00692E19 call 0x0011EB50
    Push(c, 0x0u);  // 00692E1E push 0x00
    Push(c, 0x0u);  // 00692E20 push 0x00
    c.eax = c.esp + 0xCu;  // 00692E22 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00692E26 push eax
    c.ecx = c.esp + 0x28u;  // 00692E27 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00692E2B push ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00692E2C mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9221CCu), 0x00692E37);  // 00692E31 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00692E37 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 00692E3D mov [esp+0x18], eax
    if (ua == ub) {  // 00692E41 jnz 0x00692E4B
        W32(c.esp + 0x18u, 0x0u);  // 00692E43 mov dword ptr [esp+0x18], 0x00
    }
    c.edx = c.esp + 0x18u;  // 00692E4B lea edx, [esp+0x18]
    Push(c, c.edx);  // 00692E4F push edx
    Push(c, c.esi);  // 00692E50 push esi
    CallAt(c, R32(0x922688u), 0x00692E57);  // 00692E51 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00692E57 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00692E5A lea ecx, [esp+0x04]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00692E5E mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x00692E68);  // 00692E63 call 0x0011D640
    c.eax = 0x32304Cu;  // 00692E68 mov eax, 0x32304C
    Push(c, c.eax);  // 00692E6D push eax
    Push(c, c.ecx);  // 00692E6E push ecx
    c.eax = c.esp;  // 00692E6F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00692E71 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00692E75 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00692E7C);  // 00692E77 call 0x0011E570
    Push(c, 0x3F800000u);  // 00692E7C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00692E86);  // 00692E81 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00692E86 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00692E89 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00692E8D mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00692E9A);  // 00692E95 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00692E9A mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00692E9E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00692EA5 pop esi
    c.esp = c.esp + 0x10u;  // 00692EA6 add esp, 0x10
    return Ret(c);  // 00692EA9 ret
}

// BroLvl_omaha_beach_RunOnLoop_694C00 (00694C00): the texts omaha_wounded; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, BroScr_HandleNoteTracks; the script interface's 0x9225F0, 0x9225E4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_RunOnLoop_694C00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00694C00 push 0xFFFFFFFF
    Push(c, 0x35B8DEu);  // 00694C02 push 0x35B8DE
    c.eax = R32(c.fs_base);  // 00694C07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00694C0D push eax
    W32(c.fs_base, c.esp);  // 00694C0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00694C15 push ecx
    Push(c, c.ebx);  // 00694C16 push ebx
    Push(c, c.esi);  // 00694C17 push esi
    Push(c, c.edi);  // 00694C18 push edi
    c.edi = R32(0x8CAAFCu);  // 00694C19 mov edi, [0x008CAAFC]
    Push(c, 0x815ADCu);  // 00694C1F push 0x815ADC
    c.ecx = c.esp + 0x10u;  // 00694C24 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00694C2D);  // 00694C28 call 0x0011EB50
    c.esi = R32(c.esp + 0x20u);  // 00694C2D mov esi, [esp+0x20]
    c.eax = c.esp + 0xCu;  // 00694C31 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00694C35 push eax
    Push(c, c.esi);  // 00694C36 push esi
    W32(c.esp + 0x20u, 0x0u);  // 00694C37 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9225F0u), 0x00694C45);  // 00694C3F call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00694C45 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00694C48 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00694C4C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00694C59);  // 00694C54 call 0x0011D640
    c.ebx = 0x4FCDC42Eu;  // 00694C59 mov ebx, 0x4FCDC42E
    c.edi = c.edi;  // 00694C5E mov edi, edi
loc_00694C60:
    c.ecx = R32(0x8CAB14u);  // 00694C60 mov ecx, [0x008CAB14]
    Push(c, 0x1u);  // 00694C66 push 0x01
    Push(c, 0x3F800000u);  // 00694C68 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00694C6D push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00694C72 push 0x3F800000
    Push(c, c.ecx);  // 00694C77 push ecx
    Push(c, c.edi);  // 00694C78 push edi
    Push(c, 0x4FCDC42Eu);  // 00694C79 push 0x4FCDC42E
    Push(c, c.esi);  // 00694C7E push esi
    CallAt(c, R32(0x9225E4u), 0x00694C85);  // 00694C7F call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 00694C85 add esp, 0x1C
    c.ecx = c.esp;  // 00694C88 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00694C8A mov [esp+0x10], esp
    Push(c, 0x922E90u);  // 00694C8E push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00694C98);  // 00694C93 call 0x0011D5E0
    Push(c, 0x0u);  // 00694C98 push 0x00
    Push(c, c.ebx);  // 00694C9A push ebx
    Push(c, c.ecx);  // 00694C9B push ecx
    c.eax = c.esp;  // 00694C9C mov eax, esp
    c.edx = c.esp + 0x30u;  // 00694C9E lea edx, [esp+0x30]
    W32(c.esp + 0x1Cu, c.esp);  // 00694CA2 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00694CA6 push edx
    W32(c.eax, c.esi);  // 00694CA7 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x00694CAE);  // 00694CA9 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 00694CAE add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00694CB1 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x00694CBA);  // 00694CB5 call 0x0011D640
    goto loc_00694C60;  // 00694CBA jmp 0x00694C60
}

// BroLvl_omaha_beach_Wait_695090 (00695090): the texts artillery_dirt; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9221DC, 0x922B20, 0x922B90, 0x922558; an SEH frame
void BroLvl_omaha_beach_Wait_695090(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00695090 push 0xFFFFFFFF
    Push(c, 0x35B91Cu);  // 00695092 push 0x35B91C
    c.eax = R32(c.fs_base);  // 00695097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069509D push eax
    W32(c.fs_base, c.esp);  // 0069509E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006950A5 sub esp, 0x1C
    Push(c, 0x7F7C7Cu);  // 006950A8 push 0x7F7C7C
    c.ecx = c.esp + 0x4u;  // 006950AD lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006950B6);  // 006950B1 call 0x0011EB50
    c.ecx = R32(0x921FA8u);  // 006950B6 mov ecx, [0x00921FA8]
    Push(c, 0x0u);  // 006950BC push 0x00
    Push(c, 0x0u);  // 006950BE push 0x00
    Push(c, 0x0u);  // 006950C0 push 0x00
    c.eax = c.esp + 0xCu;  // 006950C2 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006950C6 push eax
    Push(c, c.ecx);  // 006950C7 push ecx
    W32(c.esp + 0x38u, 0x0u);  // 006950C8 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221DCu), 0x006950D6);  // 006950D0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006950D6 add esp, 0x14
    c.ecx = c.esp;  // 006950D9 lea ecx, [esp]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006950DC mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006950E9);  // 006950E4 call 0x0011D640
    Push(c, 0x3F000000u);  // 006950E9 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006950F3);  // 006950EE call 0x0011E4F0
    c.edx = R32(0x921FA8u);  // 006950F3 mov edx, [0x00921FA8]
    Push(c, c.edx);  // 006950F9 push edx
    c.eax = c.esp + 0x18u;  // 006950FA lea eax, [esp+0x18]
    Push(c, c.eax);  // 006950FE push eax
    CallAt(c, R32(0x922B20u), 0x00695105);  // 006950FF call [0x00922B20]
    c.ecx = R32(c.eax);  // 00695105 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00695107 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069510B mov edx, [eax+0x04]
    c.ecx = R32(0x921FA8u);  // 0069510E mov ecx, [0x00921FA8]
    W32(c.esp + 0x14u, c.edx);  // 00695114 mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 00695118 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0069511B push ecx
    W32(c.esp + 0x1Cu, c.eax);  // 0069511C mov [esp+0x1C], eax
    CallAt(c, R32(0x922B90u), 0x00695126);  // 00695120 call [0x00922B90]
    c.esp = c.esp + 0x10u;  // 00695126 add esp, 0x10
    c.edx = c.esp + 0x4u;  // 00695129 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0069512D push edx
    c.eax = c.eax + 0xAu;  // 0069512E add eax, 0x0A
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00695131 cvtsi2ss xmm0, eax
    c.eax = R32(0x921FA8u);  // 00695135 mov eax, [0x00921FA8]
    Push(c, c.ecx);  // 0069513A push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0069513B movss [esp], xmm0
    Push(c, c.eax);  // 00695140 push eax
    CallAt(c, R32(0x922558u), 0x00695147);  // 00695141 call [0x00922558]
    c.ecx = R32(c.esp + 0x28u);  // 00695147 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 0069514B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 00695152 add esp, 0x34
    return Ret(c);  // 00695155 ret
}

// BroLvl_omaha_beach_WaitNotify_6958D0 (006958D0): the texts death, player_fired; calls Scr_EndOnString, ScrWait_NotifyName, Scr_Wait; the script interface's 0x922E0C, 0x922D14, 0x922B94, 0x922C5C, 0x922DF4, 0x92268C
void BroLvl_omaha_beach_WaitNotify_6958D0(X86Context& c) {
    Push(c, c.esi);  // 006958D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 006958D1 mov esi, [esp+0x08]
    Push(c, 0x831F60u);  // 006958D5 push 0x831F60
    Push(c, c.ecx);  // 006958DA push ecx
    c.eax = c.esp;  // 006958DB mov eax, esp
    W32(c.eax, c.esi);  // 006958DD mov [eax], esi
    CallAt(c, 0x0011D930, 0x006958E4);  // 006958DF call 0x0011D930
    c.eax = R32(0x921F94u);  // 006958E4 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006958E9 add esp, 0x08
    if (c.eax != 0) {  // 006958EE jz 0x006958F5
        c.ecx = c.eax + 0x4u;  // 006958F0 lea ecx, [eax+0x04]
        goto loc_006958F7;  // 006958F3 jmp 0x006958F7
    }
    c.ecx = 0u;  // 006958F5 xor ecx, ecx
loc_006958F7:
    Push(c, 0x815E18u);  // 006958F7 push 0x815E18
    Push(c, c.ecx);  // 006958FC push ecx
    c.ecx = R32(c.ecx);  // 006958FD mov ecx, [ecx]
    c.eax = c.esp;  // 006958FF mov eax, esp
    W32(c.eax, c.ecx);  // 00695901 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00695908);  // 00695903 call 0x0011E750
    Push(c, 0x3F4CCCCDu);  // 00695908 push 0x3F4CCCCD
    CallAt(c, 0x0011E4F0, 0x00695912);  // 0069590D call 0x0011E4F0
    c.edx = R32(0x921F94u);  // 00695912 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 00695918 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 0069591E push 0x00
    Push(c, c.eax);  // 00695920 push eax
    CallAt(c, R32(0x922E0Cu), 0x00695927);  // 00695921 call [0x00922E0C]
    Push(c, 0x0u);  // 00695927 push 0x00
    Push(c, c.esi);  // 00695929 push esi
    CallAt(c, R32(0x922D14u), 0x00695930);  // 0069592A call [0x00922D14]
    Push(c, 0xC8u);  // 00695930 push 0xC8
    Push(c, c.esi);  // 00695935 push esi
    CallAt(c, R32(0x922B94u), 0x0069593C);  // 00695936 call [0x00922B94]
    Push(c, 0x3F666666u);  // 0069593C push 0x3F666666
    Push(c, c.esi);  // 00695941 push esi
    CallAt(c, R32(0x922C5Cu), 0x00695948);  // 00695942 call [0x00922C5C]
    Push(c, 0x43000000u);  // 00695948 push 0x43000000
    Push(c, c.esi);  // 0069594D push esi
    CallAt(c, R32(0x922DF4u), 0x00695954);  // 0069594E call [0x00922DF4]
    c.ecx = R32(0x921F94u);  // 00695954 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x7F8u);  // 0069595A mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 00695960 push edx
    Push(c, c.esi);  // 00695961 push esi
    CallAt(c, R32(0x92268Cu), 0x00695968);  // 00695962 call [0x0092268C]
    c.esp = c.esp + 0x3Cu;  // 00695968 add esp, 0x3C
    c.esi = Pop(c);  // 0069596B pop esi
    return Ret(c);  // 0069596C ret
}

// BroLvl_omaha_beach_WaitNotify_695A10 (00695A10): the texts death, trigger; calls Scr_EndOnString, ScrWait_NotifyName, ScriptString_Release; the script interface's 0x9221C4, 0x922E0C, 0x922D14, 0x922C5C, 0x922DF4, 0x92268C; an SEH frame
void BroLvl_omaha_beach_WaitNotify_695A10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00695A10 push 0xFFFFFFFF
    Push(c, 0x35B9A8u);  // 00695A12 push 0x35B9A8
    c.eax = R32(c.fs_base);  // 00695A17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00695A1D push eax
    W32(c.fs_base, c.esp);  // 00695A1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00695A25 push ecx
    Push(c, c.esi);  // 00695A26 push esi
    c.esi = R32(c.esp + 0x18u);  // 00695A27 mov esi, [esp+0x18]
    Push(c, 0x831F60u);  // 00695A2B push 0x831F60
    Push(c, c.ecx);  // 00695A30 push ecx
    c.eax = c.esp;  // 00695A31 mov eax, esp
    W32(c.esp + 0x18u, 0x0u);  // 00695A33 mov dword ptr [esp+0x18], 0x00
    W32(c.esp + 0xCu, c.esp);  // 00695A3B mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 00695A3F mov [eax], esi
    CallAt(c, 0x0011D930, 0x00695A46);  // 00695A41 call 0x0011D930
    Push(c, 0x0u);  // 00695A46 push 0x00
    Push(c, 0x0u);  // 00695A48 push 0x00
    Push(c, 0x0u);  // 00695A4A push 0x00
    c.eax = c.esp + 0x30u;  // 00695A4C lea eax, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 00695A50 push 0xD786B4C
    Push(c, c.eax);  // 00695A55 push eax
    CallAt(c, R32(0x9221C4u), 0x00695A5C);  // 00695A56 call [0x009221C4]
    c.esp = c.esp + 0x1Cu;  // 00695A5C add esp, 0x1C
    Push(c, 0x83AA58u);  // 00695A5F push 0x83AA58
    Push(c, c.ecx);  // 00695A64 push ecx
    c.ecx = c.esp;  // 00695A65 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00695A67 mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 00695A6B mov [ecx], eax
    CallAt(c, 0x0011E750, 0x00695A72);  // 00695A6D call 0x0011E750
    c.ecx = R32(0x921F94u);  // 00695A72 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x7F8u);  // 00695A78 mov edx, [ecx+0x7F8]
    Push(c, 0x0u);  // 00695A7E push 0x00
    Push(c, c.edx);  // 00695A80 push edx
    CallAt(c, R32(0x922E0Cu), 0x00695A87);  // 00695A81 call [0x00922E0C]
    Push(c, 0x0u);  // 00695A87 push 0x00
    Push(c, c.esi);  // 00695A89 push esi
    CallAt(c, R32(0x922D14u), 0x00695A90);  // 00695A8A call [0x00922D14]
    Push(c, 0x3F800000u);  // 00695A90 push 0x3F800000
    Push(c, c.esi);  // 00695A95 push esi
    CallAt(c, R32(0x922C5Cu), 0x00695A9C);  // 00695A96 call [0x00922C5C]
    Push(c, 0x43000000u);  // 00695A9C push 0x43000000
    Push(c, c.esi);  // 00695AA1 push esi
    CallAt(c, R32(0x922DF4u), 0x00695AA8);  // 00695AA2 call [0x00922DF4]
    c.eax = R32(0x921F94u);  // 00695AA8 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 00695AAD mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 00695AB3 push eax
    Push(c, c.esi);  // 00695AB4 push esi
    CallAt(c, R32(0x92268Cu), 0x00695ABB);  // 00695AB5 call [0x0092268C]
    c.esp = c.esp + 0x30u;  // 00695ABB add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 00695ABE lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00695AC2 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00695ACF);  // 00695ACA call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00695ACF mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00695AD3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00695ADA pop esi
    c.esp = c.esp + 0x10u;  // 00695ADB add esp, 0x10
    return Ret(c);  // 00695ADE ret
}

// BroLvl_omaha_beach_WaitTillLoop_697780 (00697780): a piece of FUN_00697700 (+0x80); the texts trigger_building_5, OMA_E07L04q_HAW_Thatsrein; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release; the script interface's 0x922188, 0x9221C4, 0x92220C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitTillLoop_697780(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00697780 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00697786 push 0xFFFFFFFF
    Push(c, 0x35BBE8u);  // 00697788 push 0x35BBE8
    Push(c, c.eax);  // 0069778D push eax
    c.eax = R32(0x921F94u);  // 0069778E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 00697793 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0069779A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.ebx);  // 0069779F push ebx
    Push(c, c.esi);  // 006977A0 push esi
    Push(c, c.edi);  // 006977A1 push edi
    if (ua != 0) {  // 006977A2 jz 0x006977A9
        c.eax = c.eax + 0x4u;  // 006977A4 add eax, 0x04
        goto loc_006977AB;  // 006977A7 jmp 0x006977AB
    }
    c.eax = 0u;  // 006977A9 xor eax, eax
loc_006977AB:
    c.eax = R32(c.eax);  // 006977AB mov eax, [eax]
    Push(c, 0xFB8308CAu);  // 006977AD push 0xFB8308CA
    Push(c, c.eax);  // 006977B2 push eax
    CallAt(c, R32(0x922188u), 0x006977B9);  // 006977B3 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006977B9 add esp, 0x08
    c.edi = 0xE2A210CFu;  // 006977BC mov edi, 0xE2A210CF
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006977C1 or ebx, 0xFFFFFFFF
    goto loc_006977D0;  // 006977C4 jmp 0x006977D0
loc_006977D0:
    Push(c, 0x815FF4u);  // 006977D0 push 0x815FF4
    c.ecx = c.esp + 0x10u;  // 006977D5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006977DE);  // 006977D9 call 0x0011EB50
    Push(c, c.edi);  // 006977DE push edi
    Push(c, c.ecx);  // 006977DF push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006977E0 mov [esp+0x1C], esp
    c.esi = c.esp;  // 006977E4 mov esi, esp
    Push(c, 0x0u);  // 006977E6 push 0x00
    Push(c, 0x0u);  // 006977E8 push 0x00
    Push(c, 0x0u);  // 006977EA push 0x00
    c.eax = c.esp + 0x20u;  // 006977EC lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006977F0 push 0xD786B4C
    Push(c, c.eax);  // 006977F5 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 006977F6 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00697804);  // 006977FE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00697804 add esp, 0x14
    W32(c.esi, c.eax);  // 00697807 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0069780E);  // 00697809 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0069780E add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00697811 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.ebx);  // 00697815 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x0069781E);  // 00697819 call 0x0011D640
    Push(c, 0x815FD8u);  // 0069781E push 0x815FD8
    c.ecx = c.esp + 0x14u;  // 00697823 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069782C);  // 00697827 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 0069782C mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8A0u);  // 00697832 mov eax, [ecx+0x8A0]
    Push(c, 0x0u);  // 00697838 push 0x00
    Push(c, 0x0u);  // 0069783A push 0x00
    c.edx = c.esp + 0x18u;  // 0069783C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00697840 push edx
    Push(c, c.eax);  // 00697841 push eax
    W32(c.esp + 0x30u, 0x1u);  // 00697842 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x92220Cu), 0x00697850);  // 0069784A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00697850 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00697853 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 00697857 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x00697860);  // 0069785B call 0x0011D640
    goto loc_006977D0;  // 00697860 jmp 0x006977D0
}

// BroLvl_omaha_beach_WaitTill_697870 (00697870): calls Scr_WaitTill; the script interface's 0x92255C, 0x922B20, 0x922B90, 0x922558
void BroLvl_omaha_beach_WaitTill_697870(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00697870 sub esp, 0x18
    Push(c, c.esi);  // 00697873 push esi
    c.esi = R32(c.esp + 0x20u);  // 00697874 mov esi, [esp+0x20]
    Push(c, 0x0u);  // 00697878 push 0x00
    Push(c, c.esi);  // 0069787A push esi
    CallAt(c, R32(0x92255Cu), 0x00697881);  // 0069787B call [0x0092255C]
    c.eax = R32(0x921F94u);  // 00697881 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 00697886 add esp, 0x08
    if (c.eax != 0) {  // 0069788B jz 0x00697892
        c.ecx = c.eax + 0x4u;  // 0069788D lea ecx, [eax+0x04]
        goto loc_00697894;  // 00697890 jmp 0x00697894
    }
    c.ecx = 0u;  // 00697892 xor ecx, ecx
loc_00697894:
    c.eax = 0x194DF63Du;  // 00697894 mov eax, 0x194DF63D
    Push(c, c.eax);  // 00697899 push eax
    Push(c, c.ecx);  // 0069789A push ecx
    c.ecx = R32(c.ecx);  // 0069789B mov ecx, [ecx]
    c.eax = c.esp;  // 0069789D mov eax, esp
    W32(c.eax, c.ecx);  // 0069789F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006978A6);  // 006978A1 call 0x0011E570
    Push(c, 0x1u);  // 006978A6 push 0x01
    Push(c, c.esi);  // 006978A8 push esi
    CallAt(c, R32(0x92255Cu), 0x006978AF);  // 006978A9 call [0x0092255C]
    c.edx = c.esp + 0x20u;  // 006978AF lea edx, [esp+0x20]
    Push(c, c.esi);  // 006978B3 push esi
    Push(c, c.edx);  // 006978B4 push edx
    CallAt(c, R32(0x922B20u), 0x006978BB);  // 006978B5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006978BB mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 006978BD mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006978C1 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 006978C4 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 006978C8 mov eax, [eax+0x08]
    Push(c, c.esi);  // 006978CB push esi
    W32(c.esp + 0x28u, c.eax);  // 006978CC mov [esp+0x28], eax
    CallAt(c, R32(0x922B90u), 0x006978D6);  // 006978D0 call [0x00922B90]
    c.esp = c.esp + 0x1Cu;  // 006978D6 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 006978D9 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 006978DD push ecx
    c.eax = c.eax + 0x64u;  // 006978DE add eax, 0x64
    Push(c, c.ecx);  // 006978E1 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006978E2 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 006978E6 movss [esp], xmm0
    Push(c, c.esi);  // 006978EB push esi
    CallAt(c, R32(0x922558u), 0x006978F2);  // 006978EC call [0x00922558]
    c.esp = c.esp + 0xCu;  // 006978F2 add esp, 0x0C
    c.esi = Pop(c);  // 006978F5 pop esi
    c.esp = c.esp + 0x18u;  // 006978F6 add esp, 0x18
    return Ret(c);  // 006978F9 ret
}

// BroLvl_omaha_beach_RunOn_699850 (00699850): calls ScriptString_FromRep, ScriptString_Copy, FUN_00692f50; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_RunOn_699850(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 00699850 push 0xFFFFFFFF
    Push(c, 0x35BE2Eu);  // 00699852 push 0x35BE2E
    c.eax = R32(c.fs_base);  // 00699857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069985D push eax
    W32(c.fs_base, c.esp);  // 0069985E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00699865 sub esp, 0x08
    Push(c, c.ecx);  // 00699868 push ecx
    c.ecx = c.esp;  // 00699869 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0069986B mov [esp+0x04], esp
    Push(c, 0x0u);  // 0069986F push 0x00
    W32(c.esp + 0x18u, 0x1u);  // 00699871 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5D0, 0x0069987E);  // 00699879 call 0x0011D5D0
    Push(c, c.ecx);  // 0069987E push ecx
    c.eax = c.esp + 0x40u;  // 0069987F lea eax, [esp+0x40]
    c.ecx = c.esp;  // 00699883 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00699885 mov [esp+0x0C], esp
    Push(c, c.eax);  // 00699889 push eax
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 0069988A mov byte ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011D5E0, 0x00699894);  // 0069988F call 0x0011D5E0
    c.edx = R32(c.esp + 0x34u);  // 00699894 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 00699898 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 0069989C sub esp, 0x0C
    c.ecx = c.esp;  // 0069989F mov ecx, esp
    W32(c.ecx, c.edx);  // 006998A1 mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 006998A3 mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 006998A7 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 006998AA push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006998AB mov [ecx+0x08], edx
    c.eax = c.esp + 0x40u;  // 006998AE lea eax, [esp+0x40]
    c.ecx = c.esp;  // 006998B2 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 006998B4 mov [esp+0x44], esp
    Push(c, c.eax);  // 006998B8 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 006998B9 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D5E0, 0x006998C3);  // 006998BE call 0x0011D5E0
    c.edx = R32(c.esp + 0x34u);  // 006998C3 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 006998C7 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 006998CB sub esp, 0x0C
    c.ecx = c.esp;  // 006998CE mov ecx, esp
    W32(c.ecx, c.edx);  // 006998D0 mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 006998D2 mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 006998D6 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 006998D9 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006998DA mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x40u);  // 006998DD mov ecx, [esp+0x40]
    c.eax = c.esp;  // 006998E1 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 006998E3 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 006998E7 mov [eax], ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006998E9 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x00692F50, 0x006998F3);  // 006998EE call 0x00692F50
    x86_trap(c, 0x6998F3, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 006998F3 int3
}

// BroLvl_omaha_beach_RunOn_699900 (00699900): calls ScriptString_FromRep, ScriptString_Copy, FUN_00692f50; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_RunOn_699900(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 00699900 push 0xFFFFFFFF
    Push(c, 0x35BE50u);  // 00699902 push 0x35BE50
    c.eax = R32(c.fs_base);  // 00699907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069990D push eax
    W32(c.fs_base, c.esp);  // 0069990E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00699915 sub esp, 0x08
    Push(c, c.ecx);  // 00699918 push ecx
    c.ecx = c.esp;  // 00699919 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0069991B mov [esp+0x04], esp
    Push(c, 0x0u);  // 0069991F push 0x00
    W32(c.esp + 0x18u, 0x0u);  // 00699921 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5D0, 0x0069992E);  // 00699929 call 0x0011D5D0
    Push(c, c.ecx);  // 0069992E push ecx
    c.ecx = c.esp;  // 0069992F mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00699931 mov [esp+0x0C], esp
    Push(c, 0x0u);  // 00699935 push 0x00
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00699937 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5D0, 0x00699941);  // 0069993C call 0x0011D5D0
    c.ecx = R32(c.esp + 0x34u);  // 00699941 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00699945 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00699949 sub esp, 0x0C
    c.eax = c.esp;  // 0069994C mov eax, esp
    W32(c.eax, c.ecx);  // 0069994E mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00699950 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00699954 mov [eax+0x04], edx
    Push(c, c.ecx);  // 00699957 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00699958 mov [eax+0x08], ecx
    c.edx = c.esp + 0x40u;  // 0069995B lea edx, [esp+0x40]
    c.ecx = c.esp;  // 0069995F mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00699961 mov [esp+0x44], esp
    Push(c, c.edx);  // 00699965 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00699966 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D5E0, 0x00699970);  // 0069996B call 0x0011D5E0
    c.ecx = R32(c.esp + 0x34u);  // 00699970 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00699974 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00699978 sub esp, 0x0C
    c.eax = c.esp;  // 0069997B mov eax, esp
    W32(c.eax, c.ecx);  // 0069997D mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 0069997F mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00699983 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00699986 mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 0069998A push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0069998B mov [eax+0x08], ecx
    c.eax = c.esp;  // 0069998E mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00699990 mov [esp+0x54], esp
    W32(c.eax, c.edx);  // 00699994 mov [eax], edx
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00699996 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x00692F50, 0x006999A0);  // 0069999B call 0x00692F50
    x86_trap(c, 0x6999A0, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 006999A0 int3
}

// BroLvl_omaha_beach_LciSink_WaitFramesLoop_6B7730 (006B7730): a piece of BroLvl_omaha_beach_LciSink (+0x6C0); calls Scr_AddThreadImport, Scr_WaitFrames; the script interface's 0x922188, 0x9228A8, 0x92281C, 0x9221A4; a loop; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_LciSink_WaitFramesLoop_6B7730(X86Context& c) {
    c.eax = R32(0x921F94u);  // 006B7730 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B7737 jz 0x006B773E
        c.eax = c.eax + 0x4u;  // 006B7739 add eax, 0x04
        goto loc_006B7740;  // 006B773C jmp 0x006B7740
    }
    c.eax = 0u;  // 006B773E xor eax, eax
loc_006B7740:
    c.eax = R32(c.eax);  // 006B7740 mov eax, [eax]
    Push(c, 0x2F45544Eu);  // 006B7742 push 0x2F45544E
    Push(c, c.eax);  // 006B7747 push eax
    CallAt(c, R32(0x922188u), 0x006B774E);  // 006B7748 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006B774E add esp, 0x08
loc_006B7751:
    c.eax = R32(0x921F94u);  // 006B7751 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x9B0u);  // 006B7756 mov eax, [eax+0x9B0]
    Push(c, c.eax);  // 006B775C push eax
    CallAt(c, R32(0x9228A8u), 0x006B7763);  // 006B775D call [0x009228A8]
    c.ecx = R32(0x921F94u);  // 006B7763 mov ecx, [0x00921F94]
    c.ecx = R32(c.ecx + 0x7F8u);  // 006B7769 mov ecx, [ecx+0x7F8]
    c.esp = c.esp + 0x4u;  // 006B776F add esp, 0x04
    if (c.eax != c.ecx) goto loc_006B77CF;  // 006B7774 jnz 0x006B77CF
    Push(c, 0x0u);  // 006B7776 push 0x00
    Push(c, c.ecx);  // 006B7778 push ecx
    CallAt(c, R32(0x92281Cu), 0x006B777F);  // 006B7779 call [0x0092281C]
    c.eax = R32(0x921F94u);  // 006B777F mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B7784 add esp, 0x08
    if (c.eax != 0) {  // 006B7789 jz 0x006B7790
        c.ecx = c.eax + 0x4u;  // 006B778B lea ecx, [eax+0x04]
        goto loc_006B7792;  // 006B778E jmp 0x006B7792
    }
    c.ecx = 0u;  // 006B7790 xor ecx, ecx
loc_006B7792:
    c.edx = R32(c.ecx);  // 006B7792 mov edx, [ecx]
    Push(c, c.ecx);  // 006B7794 push ecx
    c.eax = c.esp;  // 006B7795 mov eax, esp
    Push(c, 0x6B4810u);  // 006B7797 push 0x6B4810
    Push(c, 0x0u);  // 006B779C push 0x00
    Push(c, 0x0u);  // 006B779E push 0x00
    Push(c, 0x0u);  // 006B77A0 push 0x00
    Push(c, 0x0u);  // 006B77A2 push 0x00
    W32(c.eax, c.edx);  // 006B77A4 mov [eax], edx
    CallAt(c, 0x0011A910, 0x006B77AB);  // 006B77A6 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006B77AB mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B77B0 add esp, 0x18
    if (c.eax != 0) {  // 006B77B5 jz 0x006B77BC
        c.eax = c.eax + 0x4u;  // 006B77B7 add eax, 0x04
        goto loc_006B77BE;  // 006B77BA jmp 0x006B77BE
    }
    c.eax = 0u;  // 006B77BC xor eax, eax
loc_006B77BE:
    c.eax = R32(c.eax);  // 006B77BE mov eax, [eax]
    Push(c, 0x2F45544Eu);  // 006B77C0 push 0x2F45544E
    Push(c, c.eax);  // 006B77C5 push eax
    CallAt(c, R32(0x9221A4u), 0x006B77CC);  // 006B77C6 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006B77CC add esp, 0x08
loc_006B77CF:
    Push(c, 0x0u);  // 006B77CF push 0x00
    CallAt(c, 0x0011E540, 0x006B77D6);  // 006B77D1 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006B77D6 add esp, 0x04
    goto loc_006B7751;  // 006B77D9 jmp 0x006B7751
}

// BroLvl_omaha_beach_RunOn_6C56C0 (006C56C0): the texts 5000, r_zfar; calls Nop_0011FF70, ScrThread_StartFunctor168, Scr_AddThreadImport; the script interface's 0x9222E4
void BroLvl_omaha_beach_RunOn_6C56C0(X86Context& c) {
    Push(c, 0x81856Cu);  // 006C56C0 push 0x81856C
    Push(c, 0x83C34Cu);  // 006C56C5 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x006C56D0);  // 006C56CA call [0x009222E4]
    c.ecx = R32(0x921F94u);  // 006C56D0 mov ecx, [0x00921F94]
    c.eax = 0x2u;  // 006C56D6 mov eax, 0x02
    W32(c.ecx + 0x158u, c.eax);  // 006C56DB mov [ecx+0x158], eax
    c.edx = R32(0x921F94u);  // 006C56E1 mov edx, [0x00921F94]
    W32(c.edx + 0xF8u, c.eax);  // 006C56E7 mov [edx+0xF8], eax
    c.eax = R32(0x921F94u);  // 006C56ED mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006C56F2 add esp, 0x08
    W32(c.eax + 0xA30u, 0x0u);  // 006C56F5 mov dword ptr [eax+0xA30], 0x00
    CallAt(c, 0x0011FF70, 0x006C5704);  // 006C56FF call 0x0011FF70
    c.eax = R32(0x921F94u);  // 006C5704 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006C570B jz 0x006C5712
        c.ecx = c.eax + 0x4u;  // 006C570D lea ecx, [eax+0x04]
        goto loc_006C5714;  // 006C5710 jmp 0x006C5714
    }
    c.ecx = 0u;  // 006C5712 xor ecx, ecx
loc_006C5714:
    Push(c, c.ecx);  // 006C5714 push ecx
    c.ecx = R32(c.ecx);  // 006C5715 mov ecx, [ecx]
    c.eax = c.esp;  // 006C5717 mov eax, esp
    Push(c, 0x6AF560u);  // 006C5719 push 0x6AF560
    Push(c, 0x0u);  // 006C571E push 0x00
    Push(c, 0x0u);  // 006C5720 push 0x00
    Push(c, 0x0u);  // 006C5722 push 0x00
    Push(c, 0x0u);  // 006C5724 push 0x00
    W32(c.eax, c.ecx);  // 006C5726 mov [eax], ecx
    CallAt(c, 0x0011B4D0, 0x006C572D);  // 006C5728 call 0x0011B4D0
    c.eax = R32(0x921F94u);  // 006C572D mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006C5732 add esp, 0x18
    if (c.eax != 0) {  // 006C5737 jz 0x006C573E
        c.eax = c.eax + 0x4u;  // 006C5739 add eax, 0x04
        goto loc_006C5740;  // 006C573C jmp 0x006C5740
    }
    c.eax = 0u;  // 006C573E xor eax, eax
loc_006C5740:
    c.edx = R32(c.eax);  // 006C5740 mov edx, [eax]
    Push(c, c.ecx);  // 006C5742 push ecx
    c.ecx = c.esp;  // 006C5743 mov ecx, esp
    Push(c, 0x6C5350u);  // 006C5745 push 0x6C5350
    Push(c, 0x0u);  // 006C574A push 0x00
    Push(c, 0x0u);  // 006C574C push 0x00
    Push(c, 0x0u);  // 006C574E push 0x00
    Push(c, 0x0u);  // 006C5750 push 0x00
    W32(c.ecx, c.edx);  // 006C5752 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x006C5759);  // 006C5754 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006C5759 add esp, 0x18
    return Ret(c);  // 006C575C ret
}

// BroLvl_omaheach_RunOn_6B3100 (006B3100): calls ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_RunOn_430EE0, 0x00430EE0, of PROLOGUE)
void BroLvl_omaheach_RunOn_6B3100(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006B3100 push 0xFFFFFFFF
    Push(c, 0x35DC37u);  // 006B3102 push 0x35DC37
    c.eax = R32(c.fs_base);  // 006B3107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B310D push eax
    W32(c.fs_base, c.esp);  // 006B310E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006B3115 push ecx
    c.edx = R32(c.esp + 0x2Cu);  // 006B3116 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B311A push ecx
    c.ecx = R32(c.esp + 0x34u);  // 006B311B mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006B311F mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 006B3121 mov [esp+0x04], esp
    Push(c, c.edx);  // 006B3125 push edx
    Push(c, c.ecx);  // 006B3126 push ecx
    W32(c.eax, c.ecx);  // 006B3127 mov [eax], ecx
    c.eax = c.esp + 0x34u;  // 006B3129 lea eax, [esp+0x34]
    c.ecx = c.esp;  // 006B312D mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006B312F mov [esp+0x3C], esp
    Push(c, c.eax);  // 006B3133 push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 006B3134 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x006B3141);  // 006B313C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 006B3141 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 006B3145 push ecx
    c.esp = c.esp - 0xCu;  // 006B3146 sub esp, 0x0C
    c.ecx = c.esp;  // 006B3149 mov ecx, esp
    c.edx = c.esp + 0x34u;  // 006B314B lea edx, [esp+0x34]
    W32(c.esp + 0x48u, c.esp);  // 006B314F mov [esp+0x48], esp
    Push(c, c.edx);  // 006B3153 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 006B3154 mov byte ptr [esp+0x2C], 0x02
    W32(c.ecx, 0x0u);  // 006B3159 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 006B315F mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 006B3166 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x006B3172);  // 006B316D call 0x0045C270
    Push(c, c.ecx);  // 006B3172 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 006B3173 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006B3177 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 006B3179 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 006B317D mov [eax], ecx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006B317F mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0016CE40, 0x006B3189);  // 006B3184 call 0x0016CE40
    c.eax = R32(c.esp + 0x38u);  // 006B3189 mov eax, [esp+0x38]
    c.esp = c.esp + 0x20u;  // 006B318D add esp, 0x20
    ua = c.eax;
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 006B3192 mov byte ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006B3197 jz 0x006B31A2
        Push(c, c.eax);  // 006B3199 push eax
        CallAt(c, 0x002F5E10, 0x006B319F);  // 006B319A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B319F add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 006B31A2 lea ecx, [esp+0x28]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006B31A6 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B31B3);  // 006B31AE call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006B31B3 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006B31B7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006B31BE add esp, 0x10
    return Ret(c);  // 006B31C1 ret
}

// BroLvl_omaheach_RunOn_6B4090 (006B4090): calls ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_RunOn_430EE0, 0x00430EE0, of PROLOGUE)
void BroLvl_omaheach_RunOn_6B4090(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006B4090 push 0xFFFFFFFF
    Push(c, 0x35DD7Fu);  // 006B4092 push 0x35DD7F
    c.eax = R32(c.fs_base);  // 006B4097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B409D push eax
    W32(c.fs_base, c.esp);  // 006B409E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006B40A5 push ecx
    c.edx = R32(c.esp + 0x2Cu);  // 006B40A6 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006B40AA push ecx
    c.ecx = R32(c.esp + 0x34u);  // 006B40AB mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006B40AF mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 006B40B1 mov [esp+0x04], esp
    Push(c, c.edx);  // 006B40B5 push edx
    Push(c, c.ecx);  // 006B40B6 push ecx
    W32(c.eax, c.ecx);  // 006B40B7 mov [eax], ecx
    c.eax = c.esp + 0x34u;  // 006B40B9 lea eax, [esp+0x34]
    c.ecx = c.esp;  // 006B40BD mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006B40BF mov [esp+0x3C], esp
    Push(c, c.eax);  // 006B40C3 push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 006B40C4 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x006B40D1);  // 006B40CC call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 006B40D1 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 006B40D5 push ecx
    c.esp = c.esp - 0xCu;  // 006B40D6 sub esp, 0x0C
    c.ecx = c.esp;  // 006B40D9 mov ecx, esp
    c.edx = c.esp + 0x34u;  // 006B40DB lea edx, [esp+0x34]
    W32(c.esp + 0x48u, c.esp);  // 006B40DF mov [esp+0x48], esp
    Push(c, c.edx);  // 006B40E3 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 006B40E4 mov byte ptr [esp+0x2C], 0x02
    W32(c.ecx, 0x0u);  // 006B40E9 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 006B40EF mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 006B40F6 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x006B4102);  // 006B40FD call 0x0045C270
    Push(c, c.ecx);  // 006B4102 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 006B4103 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006B4107 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 006B4109 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 006B410D mov [eax], ecx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006B410F mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0016CE40, 0x006B4119);  // 006B4114 call 0x0016CE40
    c.eax = R32(c.esp + 0x38u);  // 006B4119 mov eax, [esp+0x38]
    c.esp = c.esp + 0x20u;  // 006B411D add esp, 0x20
    ua = c.eax;
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 006B4122 mov byte ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006B4127 jz 0x006B4132
        Push(c, c.eax);  // 006B4129 push eax
        CallAt(c, 0x002F5E10, 0x006B412F);  // 006B412A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B412F add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 006B4132 lea ecx, [esp+0x28]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006B4136 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B4143);  // 006B413E call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006B4143 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006B4147 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006B414E add esp, 0x10
    return Ret(c);  // 006B4151 ret
}

// BroLvl_omaheach_BroScr_AnimLoopAtNodeArrayCall_OMAHEACH_RunOn_6A4A40 (006A4A40): calls DynArray_Resize, ScriptString_Copy, Call178280_Args_179230, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_BroScr_AnimLoopAtNodeArrayCall_PROLOGUE_RunOn_430E20, 0x00430E20, of PROLOGUE)
void BroLvl_omaheach_BroScr_AnimLoopAtNodeArrayCall_OMAHEACH_RunOn_6A4A40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A4A40 push 0xFFFFFFFF
    Push(c, 0x35CB38u);  // 006A4A42 push 0x35CB38
    c.eax = R32(c.fs_base);  // 006A4A47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A4A4D push eax
    W32(c.fs_base, c.esp);  // 006A4A4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006A4A55 sub esp, 0x0C
    Push(c, c.ebx);  // 006A4A58 push ebx
    c.ebx = 0u;  // 006A4A59 xor ebx, ebx
    W32(c.esp + 0x18u, c.ebx);  // 006A4A5B mov [esp+0x18], ebx
    W32(c.esp + 0x4u, c.ebx);  // 006A4A5F mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 006A4A63 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006A4A67 mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 006A4A6B push 0x04
    Push(c, 0x1u);  // 006A4A6D push 0x01
    c.ecx = c.esp + 0xCu;  // 006A4A6F lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 006A4A73 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x006A4A7D);  // 006A4A78 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 006A4A7D mov ecx, [esp+0x24]
    c.eax = R32(c.esp + 0x4u);  // 006A4A81 mov eax, [esp+0x04]
    c.edx = R32(c.esp + 0x38u);  // 006A4A85 mov edx, [esp+0x38]
    Push(c, c.ecx);  // 006A4A89 push ecx
    W32(c.eax, c.ecx);  // 006A4A8A mov [eax], ecx
    c.ecx = R32(c.esp + 0x34u);  // 006A4A8C mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006A4A90 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006A4A92 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 006A4A96 mov [eax], edx
    c.eax = R32(c.esp + 0x38u);  // 006A4A98 mov eax, [esp+0x38]
    Push(c, c.eax);  // 006A4A9C push eax
    Push(c, c.ecx);  // 006A4A9D push ecx
    Push(c, c.ecx);  // 006A4A9E push ecx
    c.edx = c.esp + 0x3Cu;  // 006A4A9F lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 006A4AA3 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006A4AA5 mov [esp+0x34], esp
    Push(c, c.edx);  // 006A4AA9 push edx
    CallAt(c, 0x0011D5E0, 0x006A4AAF);  // 006A4AAA call 0x0011D5E0
    c.eax = R32(c.esp + 0x38u);  // 006A4AAF mov eax, [esp+0x38]
    Push(c, c.eax);  // 006A4AB3 push eax
    c.ecx = c.esp + 0x18u;  // 006A4AB4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006A4AB8 push ecx
    c.edx = c.esp + 0x38u;  // 006A4AB9 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006A4ABD push edx
    CallAt(c, 0x00179230, 0x006A4AC3);  // 006A4ABE call 0x00179230
    c.eax = R32(c.esp + 0x20u);  // 006A4AC3 mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 006A4AC7 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 006A4ACC mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 006A4AD0 jz 0x006A4ADB
        Push(c, c.eax);  // 006A4AD2 push eax
        CallAt(c, 0x002F5E10, 0x006A4AD8);  // 006A4AD3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A4AD8 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 006A4ADB lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006A4ADF mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A4AEC);  // 006A4AE7 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006A4AEC mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006A4AF0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A4AF7 pop ebx
    c.esp = c.esp + 0x18u;  // 006A4AF8 add esp, 0x18
    return Ret(c);  // 006A4AFB ret
}

// BroLvl_omaheach_BroScr_AnimLoopAtNodeArrayCall_OMAHEACH_RunOn_6A8EE0 (006A8EE0): calls DynArray_Resize, ScriptString_Copy, Call178280_Args_179230, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_BroScr_AnimLoopAtNodeArrayCall_PROLOGUE_RunOn_430E20, 0x00430E20, of PROLOGUE)
void BroLvl_omaheach_BroScr_AnimLoopAtNodeArrayCall_OMAHEACH_RunOn_6A8EE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A8EE0 push 0xFFFFFFFF
    Push(c, 0x35D0C0u);  // 006A8EE2 push 0x35D0C0
    c.eax = R32(c.fs_base);  // 006A8EE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A8EED push eax
    W32(c.fs_base, c.esp);  // 006A8EEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006A8EF5 sub esp, 0x0C
    Push(c, c.ebx);  // 006A8EF8 push ebx
    c.ebx = 0u;  // 006A8EF9 xor ebx, ebx
    W32(c.esp + 0x18u, c.ebx);  // 006A8EFB mov [esp+0x18], ebx
    W32(c.esp + 0x4u, c.ebx);  // 006A8EFF mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 006A8F03 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006A8F07 mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 006A8F0B push 0x04
    Push(c, 0x1u);  // 006A8F0D push 0x01
    c.ecx = c.esp + 0xCu;  // 006A8F0F lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 006A8F13 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x006A8F1D);  // 006A8F18 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 006A8F1D mov ecx, [esp+0x24]
    c.eax = R32(c.esp + 0x4u);  // 006A8F21 mov eax, [esp+0x04]
    c.edx = R32(c.esp + 0x38u);  // 006A8F25 mov edx, [esp+0x38]
    Push(c, c.ecx);  // 006A8F29 push ecx
    W32(c.eax, c.ecx);  // 006A8F2A mov [eax], ecx
    c.ecx = R32(c.esp + 0x34u);  // 006A8F2C mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006A8F30 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006A8F32 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 006A8F36 mov [eax], edx
    c.eax = R32(c.esp + 0x38u);  // 006A8F38 mov eax, [esp+0x38]
    Push(c, c.eax);  // 006A8F3C push eax
    Push(c, c.ecx);  // 006A8F3D push ecx
    Push(c, c.ecx);  // 006A8F3E push ecx
    c.edx = c.esp + 0x3Cu;  // 006A8F3F lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 006A8F43 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006A8F45 mov [esp+0x34], esp
    Push(c, c.edx);  // 006A8F49 push edx
    CallAt(c, 0x0011D5E0, 0x006A8F4F);  // 006A8F4A call 0x0011D5E0
    c.eax = R32(c.esp + 0x38u);  // 006A8F4F mov eax, [esp+0x38]
    Push(c, c.eax);  // 006A8F53 push eax
    c.ecx = c.esp + 0x18u;  // 006A8F54 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006A8F58 push ecx
    c.edx = c.esp + 0x38u;  // 006A8F59 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006A8F5D push edx
    CallAt(c, 0x00179230, 0x006A8F63);  // 006A8F5E call 0x00179230
    c.eax = R32(c.esp + 0x20u);  // 006A8F63 mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 006A8F67 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 006A8F6C mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 006A8F70 jz 0x006A8F7B
        Push(c, c.eax);  // 006A8F72 push eax
        CallAt(c, 0x002F5E10, 0x006A8F78);  // 006A8F73 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A8F78 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 006A8F7B lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006A8F7F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A8F8C);  // 006A8F87 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006A8F8C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006A8F90 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A8F97 pop ebx
    c.esp = c.esp + 0x18u;  // 006A8F98 add esp, 0x18
    return Ret(c);  // 006A8F9B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00692DC0) { decomp::BroLvl_omaha_beach_WaitTill_692DC0(ctx); }
DECOMP_FUNC(00694C00) { decomp::BroLvl_omaha_beach_RunOnLoop_694C00(ctx); }
DECOMP_FUNC(00695090) { decomp::BroLvl_omaha_beach_Wait_695090(ctx); }
DECOMP_FUNC(006958D0) { decomp::BroLvl_omaha_beach_WaitNotify_6958D0(ctx); }
DECOMP_FUNC(00695A10) { decomp::BroLvl_omaha_beach_WaitNotify_695A10(ctx); }
DECOMP_FUNC(00697780) { decomp::BroLvl_omaha_beach_WaitTillLoop_697780(ctx); }
DECOMP_FUNC(00697870) { decomp::BroLvl_omaha_beach_WaitTill_697870(ctx); }
DECOMP_FUNC(00699850) { decomp::BroLvl_omaha_beach_RunOn_699850(ctx); }
DECOMP_FUNC(00699900) { decomp::BroLvl_omaha_beach_RunOn_699900(ctx); }
DECOMP_FUNC(006B7730) { decomp::BroLvl_omaha_beach_LciSink_WaitFramesLoop_6B7730(ctx); }
DECOMP_FUNC(006C56C0) { decomp::BroLvl_omaha_beach_RunOn_6C56C0(ctx); }
DECOMP_FUNC(006B3100) { decomp::BroLvl_omaheach_RunOn_6B3100(ctx); }
DECOMP_FUNC(006B4090) { decomp::BroLvl_omaheach_RunOn_6B4090(ctx); }
DECOMP_FUNC(006A4A40) { decomp::BroLvl_omaheach_BroScr_AnimLoopAtNodeArrayCall_OMAHEACH_RunOn_6A4A40(ctx); }
DECOMP_FUNC(006A8EE0) { decomp::BroLvl_omaheach_BroScr_AnimLoopAtNodeArrayCall_OMAHEACH_RunOn_6A8EE0(ctx); }
