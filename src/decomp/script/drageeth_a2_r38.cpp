// script / DRAGEETH mission section, agent 2 round 38: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Bro_dragons_teeth_util__Switch_MusicDT (00791E80): calls Scr_HashName ("dragons_teeth_util::Switch_MusicDT"), the script interface's GScr_GetEntVar, ScrCall_ScrEnt_GetScriptNoteworthy (2 times), ScrCall_ScrEnt_GetScriptNoteworthy ("BG_Drag_Snow_int1"), Scr_HashScriptString ("BG_Drag_Snow_int2"), the script interface's Scr_PlayAmbient, the script interface's Sound_SetFadeTarget, Scr_Wait, Scr_HashName ("dragons_teeth_util::Switch_MusicDT"), the script interface's GScr_SetEntVar; sets to 1 the bytes +0xCC, +0x28 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void Bro_dragons_teeth_util__Switch_MusicDT(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00791E80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00791E86 push 0xFFFFFFFF
    Push(c, 0x369F1Bu);  // 00791E88 push 0x369F1B
    Push(c, c.eax);  // 00791E8D push eax
    c.eax = R32(0x9220D8u);  // 00791E8E mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 00791E93 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xCCu)));  // 00791E9A mov cl, byte ptr [eax+0xCC]
    c.esp = c.esp - 0x10u;  // 00791EA0 sub esp, 0x10
    if ((c.ecx & 0xFF) != 0) goto loc_0079205B;  // 00791EA5 jnz 0x0079205B
    Push(c, c.ebx);  // 00791EAB push ebx
    Push(c, c.esi);  // 00791EAC push esi
    W8(c.eax + 0xCCu, uint8_t(0x1u));  // 00791EAD mov byte ptr [eax+0xCC], 0x01
    c.eax = c.esp + 0xCu;  // 00791EB4 lea eax, [esp+0x0C]
    Push(c, 0x8224ACu);  // 00791EB8 push 0x8224AC
    Push(c, c.eax);  // 00791EBD push eax
    CallAt(c, 0x0011D890, 0x00791EC3);  // 00791EBE call 0x0011D890
    c.eax = R32(c.eax);  // 00791EC3 mov eax, [eax]
    c.esi = R32(c.esp + 0x30u);  // 00791EC5 mov esi, [esp+0x30]
    Push(c, c.eax);  // 00791EC9 push eax
    Push(c, 0xE2A210CFu);  // 00791ECA push 0xE2A210CF
    Push(c, c.esi);  // 00791ECF push esi
    CallAt(c, R32(0x9221C0u), 0x00791ED6);  // 00791ED0 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 00791ED6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00791ED9 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00791EDD push ecx
    c.ecx = c.esp + 0x2Cu;  // 00791EDE lea ecx, [esp+0x2C]
    CallAt(c, 0x0011A0D0, 0x00791EE7);  // 00791EE2 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x8u;  // 00791EEA lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00791EEE setnz bl
    CallAt(c, 0x0011D640, 0x00791EF6);  // 00791EF1 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00791FEA;  // 00791EF8 jz 0x00791FEA
    Push(c, 0x0u);  // 00791EFE push 0x00
    c.ecx = c.esp + 0xCu;  // 00791F00 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x00791F09);  // 00791F04 call 0x0011D5D0
    c.edx = c.esp + 0xCu;  // 00791F09 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00791F0D push edx
    c.ecx = c.esp + 0x2Cu;  // 00791F0E lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, 0x0u);  // 00791F12 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011A0D0, 0x00791F1F);  // 00791F1A call 0x0011A0D0
    Push(c, 0x0u);  // 00791F1F push 0x00
    Push(c, c.eax);  // 00791F21 push eax
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00791F22 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00119A20, 0x00791F2C);  // 00791F27 call 0x00119A20
    c.esp = c.esp + 0x8u;  // 00791F2C add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00791F2F lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00791F33 mov bl, al
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00791F35 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00791F3F);  // 00791F3A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00791F41 jz 0x00791F4A
        Push(c, 0x822498u);  // 00791F43 push 0x822498
        goto loc_00791F81;  // 00791F48 jmp 0x00791F81
    }
    c.eax = c.esp + 0xCu;  // 00791F4A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00791F4E push eax
    c.ecx = c.esp + 0x2Cu;  // 00791F4F lea ecx, [esp+0x2C]
    CallAt(c, 0x0011A0D0, 0x00791F58);  // 00791F53 call 0x0011A0D0
    Push(c, 0x1u);  // 00791F58 push 0x01
    Push(c, c.eax);  // 00791F5A push eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 00791F5B mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x00119A20, 0x00791F65);  // 00791F60 call 0x00119A20
    c.esp = c.esp + 0x8u;  // 00791F65 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00791F68 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00791F6C mov bl, al
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00791F6E mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00791F78);  // 00791F73 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00791F8A;  // 00791F7A jz 0x00791F8A
    Push(c, 0x822484u);  // 00791F7C push 0x822484
loc_00791F81:
    c.ecx = c.esp + 0xCu;  // 00791F81 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011DD20, 0x00791F8A);  // 00791F85 call 0x0011DD20
loc_00791F8A:
    c.ecx = c.esp + 0x8u;  // 00791F8A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00791F8E push ecx
    c.edx = c.esp + 0x14u;  // 00791F8F lea edx, [esp+0x14]
    Push(c, c.edx);  // 00791F93 push edx
    CallAt(c, 0x0011D8B0, 0x00791F99);  // 00791F94 call 0x0011D8B0
    c.eax = R32(0x9220D8u);  // 00791F99 mov eax, [0x009220D8]
    c.edx = R32(c.eax + 0x150u);  // 00791F9E mov edx, [eax+0x150]
    c.ecx = 0x78EB2C76u;  // 00791FA4 mov ecx, 0x78EB2C76
    c.esp = c.esp + 0x8u;  // 00791FA9 add esp, 0x08
    if (c.edx == c.ecx) goto loc_00791FD7;  // 00791FAE jz 0x00791FD7
    W32(c.eax + 0x150u, c.ecx);  // 00791FB0 mov [eax+0x150], ecx
    c.eax = R32(0x9220D8u);  // 00791FB6 mov eax, [0x009220D8]
    if (R32(c.eax + 0x8E0u) == 0x1u) goto loc_00791FD7;  // 00791FC2 jz 0x00791FD7
    c.ecx = c.esp + 0x8u;  // 00791FC4 lea ecx, [esp+0x08]
    Push(c, 0x3F800000u);  // 00791FC8 push 0x3F800000
    Push(c, c.ecx);  // 00791FCD push ecx
    CallAt(c, R32(0x922310u), 0x00791FD4);  // 00791FCE call [0x00922310]
    c.esp = c.esp + 0x8u;  // 00791FD4 add esp, 0x08
loc_00791FD7:
    c.ecx = c.esp + 0x8u;  // 00791FD7 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00791FDB mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00791FE8);  // 00791FE3 call 0x0011D640
    goto loc_00792021;  // 00791FE8 jmp 0x00792021
loc_00791FEA:
    c.eax = R32(0x9220D8u);  // 00791FEA mov eax, [0x009220D8]
    c.edx = R32(c.eax + 0x150u);  // 00791FEF mov edx, [eax+0x150]
    c.ecx = 0x2D7828FEu;  // 00791FF5 mov ecx, 0x2D7828FE
    if (c.edx == c.ecx) goto loc_00792021;  // 00791FFC jz 0x00792021
    W32(c.eax + 0x150u, c.ecx);  // 00791FFE mov [eax+0x150], ecx
    c.edx = R32(0x9220D8u);  // 00792004 mov edx, [0x009220D8]
    if (R32(c.edx + 0x8E0u) == 0x1u) goto loc_00792021;  // 00792011 jz 0x00792021
    Push(c, 0x3F800000u);  // 00792013 push 0x3F800000
    CallAt(c, R32(0x922314u), 0x0079201E);  // 00792018 call [0x00922314]
    c.esp = c.esp + 0x4u;  // 0079201E add esp, 0x04
loc_00792021:
    Push(c, 0x3E800000u);  // 00792021 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0079202B);  // 00792026 call 0x0011E4F0
    c.eax = c.esp + 0x18u;  // 0079202B lea eax, [esp+0x18]
    Push(c, 0x8224ACu);  // 0079202F push 0x8224AC
    Push(c, c.eax);  // 00792034 push eax
    CallAt(c, 0x0011D890, 0x0079203A);  // 00792035 call 0x0011D890
    c.eax = R32(c.eax);  // 0079203A mov eax, [eax]
    Push(c, c.eax);  // 0079203C push eax
    Push(c, 0xE2A210CFu);  // 0079203D push 0xE2A210CF
    Push(c, c.esi);  // 00792042 push esi
    CallAt(c, R32(0x9221BCu), 0x00792049);  // 00792043 call [0x009221BC]
    c.ecx = R32(0x9220D8u);  // 00792049 mov ecx, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079204F add esp, 0x18
    c.esi = Pop(c);  // 00792052 pop esi
    W8(c.ecx + 0xCCu, uint8_t(0x0u));  // 00792053 mov byte ptr [ecx+0xCC], 0x00
    c.ebx = Pop(c);  // 0079205A pop ebx
loc_0079205B:
    c.ecx = R32(c.esp + 0x10u);  // 0079205B mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0079205F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00792066 add esp, 0x1C
    return Ret(c);  // 00792069 ret
}

// BroLvl_drageeth_CopyEntArrayA_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS_Event15b_drones_start (007989F0): calls BroLvl_drageeth_CopyEntArrayA ("Event15b_drones_start", "event15_drones"), Scr_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS, Scr_WaitTill, BroScr_NotifyEntsByTargetname, Scr_Free; sets to 1 the bytes +0x4C, +0x40 of an object it holds (the level object for a notify); threads of BroScr_DronePathsStartAll; in an SEH frame, its script strings released
void BroLvl_drageeth_CopyEntArrayA_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS_Event15b_drones_start(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007989F0 push 0xFFFFFFFF
    Push(c, 0x36A629u);  // 007989F2 push 0x36A629
    c.eax = R32(c.fs_base);  // 007989F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007989FD push eax
    W32(c.fs_base, c.esp);  // 007989FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00798A05 sub esp, 0x30
    Push(c, c.ebx);  // 00798A08 push ebx
    Push(c, c.esi);  // 00798A09 push esi
    Push(c, 0x82286Cu);  // 00798A0A push 0x82286C
    c.ecx = c.esp + 0x10u;  // 00798A0F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00798A18);  // 00798A13 call 0x0011EB50
    c.ebx = 0u;  // 00798A18 xor ebx, ebx
    Push(c, 0x822844u);  // 00798A1A push 0x822844
    c.ecx = c.esp + 0x14u;  // 00798A1F lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 00798A23 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x00798A2C);  // 00798A27 call 0x0011EB50
    c.eax = 0xD786B4Cu;  // 00798A2C mov eax, 0xD786B4C
    Push(c, c.eax);  // 00798A31 push eax
    Push(c, c.ecx);  // 00798A32 push ecx
    c.eax = c.esp + 0x14u;  // 00798A33 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00798A37 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00798A39 mov [esp+0x2C], esp
    Push(c, c.eax);  // 00798A3D push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00798A3E mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D5E0, 0x00798A48);  // 00798A43 call 0x0011D5E0
    c.ecx = c.esp + 0x34u;  // 00798A48 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00798A4C push ecx
    CallAt(c, 0x00797DF0, 0x00798A52);  // 00798A4D call 0x00797DF0
    c.esp = c.esp + 0xCu;  // 00798A52 add esp, 0x0C
    c.eax = R32(0x9220D8u);  // 00798A55 mov eax, [0x009220D8]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00798A5C mov byte ptr [esp+0x40], 0x02
    if (ua != ub) {  // 00798A61 jz 0x00798A68
        c.ecx = c.eax + 0x4u;  // 00798A63 lea ecx, [eax+0x04]
        goto loc_00798A6A;  // 00798A66 jmp 0x00798A6A
    }
    c.ecx = 0u;  // 00798A68 xor ecx, ecx
loc_00798A6A:
    LoadSS(c, 0, R32(0x83EC84u));  // 00798A6A movss xmm0, dword ptr [0x0083EC84]
    c.edx = c.esp + 0xBu;  // 00798A72 lea edx, [esp+0x0B]
    Push(c, c.edx);  // 00798A76 push edx
    c.eax = c.esp + 0x18u;  // 00798A77 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00798A7B push eax
    c.edx = c.esp + 0x20u;  // 00798A7C lea edx, [esp+0x20]
    Push(c, c.edx);  // 00798A80 push edx
    c.eax = c.esp + 0x28u;  // 00798A81 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00798A85 push eax
    c.edx = c.esp + 0x30u;  // 00798A86 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00798A8A push edx
    c.eax = c.esp + 0x38u;  // 00798A8B lea eax, [esp+0x38]
    Push(c, c.eax);  // 00798A8F push eax
    c.edx = c.esp + 0x28u;  // 00798A90 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00798A94 push edx
    c.eax = c.esp + 0x48u;  // 00798A95 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00798A99 push eax
    Push(c, c.ecx);  // 00798A9A push ecx
    c.ecx = R32(c.ecx);  // 00798A9B mov ecx, [ecx]
    c.eax = c.esp;  // 00798A9D mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00798A9F mov [esp+0x4C], esp
    Push(c, 0x171F80u);  // 00798AA3 push 0x171F80
    Push(c, c.ebx);  // 00798AA8 push ebx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00798AA9 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 00798AAF movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ebx);  // 00798AB7 push ebx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00798AB8 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00798ABE movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00798AC4 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebx);  // 00798ACC push ebx
    Push(c, c.ebx);  // 00798ACD push ebx
    W8(c.esp + 0x43u, uint8_t((c.ebx & 0xFF)));  // 00798ACE mov byte ptr [esp+0x43], bl
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00798AD2 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.ebx);  // 00798AD8 mov [esp+0x5C], ebx
    W32(c.eax, c.ecx);  // 00798ADC mov [eax], ecx
    CallAt(c, 0x0052DCA0, 0x00798AE3);  // 00798ADE call 0x0052DCA0
    c.eax = R32(0x9220D8u);  // 00798AE3 mov eax, [0x009220D8]
    c.esp = c.esp + 0x38u;  // 00798AE8 add esp, 0x38
    if (c.eax != c.ebx) {  // 00798AED jz 0x00798AF4
        c.ecx = c.eax + 0x4u;  // 00798AEF lea ecx, [eax+0x04]
        goto loc_00798AF6;  // 00798AF2 jmp 0x00798AF6
    }
    c.ecx = 0u;  // 00798AF4 xor ecx, ecx
loc_00798AF6:
    c.edx = R32(c.ecx);  // 00798AF6 mov edx, [ecx]
    c.eax = 0xCEC43F41u;  // 00798AF8 mov eax, 0xCEC43F41
    Push(c, c.eax);  // 00798AFD push eax
    Push(c, c.ecx);  // 00798AFE push ecx
    c.eax = c.esp;  // 00798AFF mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00798B01 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 00798B05 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00798B0C);  // 00798B07 call 0x0011E570
    c.eax = R32(0x9220D8u);  // 00798B0C mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00798B11 add esp, 0x08
    if (c.eax != c.ebx) {  // 00798B16 jz 0x00798B1D
        c.esi = c.eax + 0x4u;  // 00798B18 lea esi, [eax+0x04]
        goto loc_00798B1F;  // 00798B1B jmp 0x00798B1F
    }
    c.esi = 0u;  // 00798B1D xor esi, esi
loc_00798B1F:
    Push(c, c.ecx);  // 00798B1F push ecx
    c.eax = c.esp + 0x10u;  // 00798B20 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 00798B24 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00798B26 mov [esp+0x2C], esp
    Push(c, c.eax);  // 00798B2A push eax
    CallAt(c, 0x0011D5E0, 0x00798B30);  // 00798B2B call 0x0011D5E0
    Push(c, c.ecx);  // 00798B30 push ecx
    c.ecx = R32(c.esi);  // 00798B31 mov ecx, [esi]
    c.eax = c.esp;  // 00798B33 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00798B35 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00798B39 mov [eax], ecx
    CallAt(c, 0x00135ED0, 0x00798B40);  // 00798B3B call 0x00135ED0
    c.eax = R32(c.esp + 0x34u);  // 00798B40 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00798B44 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00798B49 mov byte ptr [esp+0x40], 0x01
    if (ua != ub) {  // 00798B4E jz 0x00798B59
        Push(c, c.eax);  // 00798B50 push eax
        CallAt(c, 0x002F5E10, 0x00798B56);  // 00798B51 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00798B56 add esp, 0x04
    }
    c.ecx = c.esp + 0x10u;  // 00798B59 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00798B5D mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x00798B66);  // 00798B61 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00798B66 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00798B6A mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00798B77);  // 00798B72 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 00798B77 mov ecx, [esp+0x38]
    c.esi = Pop(c);  // 00798B7B pop esi
    W32(c.fs_base, c.ecx);  // 00798B7C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00798B83 pop ebx
    c.esp = c.esp + 0x3Cu;  // 00798B84 add esp, 0x3C
    return Ret(c);  // 00798B87 ret
}

// BroLvl_dragons_teeth_Flk88_01Drones (00798F50): calls Scr_GetEntArray ("flk88_01_drones_start", "event15_drones"), Scr_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS, Scr_Wait, BroScr_NotifyEntsByTargetname, BroLvl_drageeth_GetEntArrayFirst ("e17_Flk88_01"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the bytes +0x44, +0x40 of an object it holds (the level object for a notify); threads of BroScr_DronePathsStartAll, BroLvl_dragons_teeth_Flak88Death; in an SEH frame, its script strings released
void BroLvl_dragons_teeth_Flk88_01Drones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00798F50 push 0xFFFFFFFF
    Push(c, 0x36A687u);  // 00798F52 push 0x36A687
    c.eax = R32(c.fs_base);  // 00798F57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00798F5D push eax
    W32(c.fs_base, c.esp);  // 00798F5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00798F65 sub esp, 0x30
    Push(c, c.ebx);  // 00798F68 push ebx
    c.ebx = 0u;  // 00798F69 xor ebx, ebx
    Push(c, c.esi);  // 00798F6B push esi
    W32(c.esp + 0x2Cu, c.ebx);  // 00798F6C mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00798F70 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00798F74 mov [esp+0x34], ebx
    Push(c, 0x8228C4u);  // 00798F78 push 0x8228C4
    c.ecx = c.esp + 0x10u;  // 00798F7D lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 00798F81 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x00798F8A);  // 00798F85 call 0x0011EB50
    Push(c, 0x822844u);  // 00798F8A push 0x822844
    c.ecx = c.esp + 0x18u;  // 00798F8F lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00798F93 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x00798F9D);  // 00798F98 call 0x0011EB50
    Push(c, c.ebx);  // 00798F9D push ebx
    c.ecx = c.esp + 0x30u;  // 00798F9E lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00798FA2 push ecx
    c.eax = 0xD786B4Cu;  // 00798FA3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00798FA8 push eax
    c.edx = c.esp + 0x18u;  // 00798FA9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00798FAD push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00798FAE mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011F5D0, 0x00798FB8);  // 00798FB3 call 0x0011F5D0
    c.eax = R32(0x9220D8u);  // 00798FB8 mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 00798FBD add esp, 0x10
    if (c.eax != c.ebx) {  // 00798FC2 jz 0x00798FC9
        c.ecx = c.eax + 0x4u;  // 00798FC4 lea ecx, [eax+0x04]
        goto loc_00798FCB;  // 00798FC7 jmp 0x00798FCB
    }
    c.ecx = 0u;  // 00798FC9 xor ecx, ecx
loc_00798FCB:
    LoadSS(c, 0, R32(0x83EC84u));  // 00798FCB movss xmm0, dword ptr [0x0083EC84]
    c.eax = c.esp + 0xBu;  // 00798FD3 lea eax, [esp+0x0B]
    Push(c, c.eax);  // 00798FD7 push eax
    c.edx = c.esp + 0x14u;  // 00798FD8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00798FDC push edx
    c.eax = c.esp + 0x20u;  // 00798FDD lea eax, [esp+0x20]
    Push(c, c.eax);  // 00798FE1 push eax
    c.edx = c.esp + 0x28u;  // 00798FE2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00798FE6 push edx
    c.eax = c.esp + 0x30u;  // 00798FE7 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00798FEB push eax
    c.edx = c.esp + 0x38u;  // 00798FEC lea edx, [esp+0x38]
    Push(c, c.edx);  // 00798FF0 push edx
    c.eax = c.esp + 0x2Cu;  // 00798FF1 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00798FF5 push eax
    c.edx = c.esp + 0x48u;  // 00798FF6 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00798FFA push edx
    Push(c, c.ecx);  // 00798FFB push ecx
    c.ecx = R32(c.ecx);  // 00798FFC mov ecx, [ecx]
    c.eax = c.esp;  // 00798FFE mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00799000 mov [esp+0x4C], esp
    Push(c, 0x171F80u);  // 00799004 push 0x171F80
    Push(c, c.ebx);  // 00799009 push ebx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0079900A movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EB5Cu));  // 00799010 movss xmm0, dword ptr [0x0083EB5C]
    Push(c, c.ebx);  // 00799018 push ebx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00799019 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0079901F movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 00799025 movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ebx);  // 0079902D push ebx
    Push(c, c.ebx);  // 0079902E push ebx
    W8(c.esp + 0x43u, uint8_t((c.ebx & 0xFF)));  // 0079902F mov byte ptr [esp+0x43], bl
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00799033 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.ebx);  // 00799039 mov [esp+0x5C], ebx
    W32(c.eax, c.ecx);  // 0079903D mov [eax], ecx
    CallAt(c, 0x0052DCA0, 0x00799044);  // 0079903F call 0x0052DCA0
    Push(c, 0x41400000u);  // 00799044 push 0x41400000
    CallAt(c, 0x0011E4F0, 0x0079904E);  // 00799049 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 0079904E mov eax, [0x009220D8]
    c.esp = c.esp + 0x3Cu;  // 00799053 add esp, 0x3C
    if (c.eax != c.ebx) {  // 00799058 jz 0x0079905F
        c.esi = c.eax + 0x4u;  // 0079905A lea esi, [eax+0x04]
        goto loc_00799061;  // 0079905D jmp 0x00799061
    }
    c.esi = 0u;  // 0079905F xor esi, esi
loc_00799061:
    Push(c, c.ecx);  // 00799061 push ecx
    c.edx = c.esp + 0x10u;  // 00799062 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00799066 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00799068 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0079906C push edx
    CallAt(c, 0x0011D5E0, 0x00799072);  // 0079906D call 0x0011D5E0
    Push(c, c.ecx);  // 00799072 push ecx
    c.ecx = R32(c.esi);  // 00799073 mov ecx, [esi]
    c.eax = c.esp;  // 00799075 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00799077 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0079907B mov [eax], ecx
    CallAt(c, 0x00135ED0, 0x00799082);  // 0079907D call 0x00135ED0
    c.esp = c.esp + 0x4u;  // 00799082 add esp, 0x04
    c.ecx = c.esp;  // 00799085 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00799087 mov [esp+0x2C], esp
    Push(c, 0x8228B4u);  // 0079908B push 0x8228B4
    CallAt(c, 0x0011EB50, 0x00799095);  // 00799090 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00799095 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00799099 push edx
    CallAt(c, 0x007942F0, 0x0079909F);  // 0079909A call 0x007942F0
    Push(c, 0xCu);  // 0079909F push 0x0C
    CallAt(c, R32(0x922928u), 0x007990A7);  // 007990A1 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007990A7 add esp, 0x0C
    if (c.eax != c.ebx) {  // 007990AC jz 0x007990C4
        W32(c.eax, 0x7F5BA0u);  // 007990AE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x796730u);  // 007990B4 mov dword ptr [eax+0x04], 0x796730
        c.ecx = R32(c.esp + 0x10u);  // 007990BB mov ecx, [esp+0x10]
        W32(c.eax + 0x8u, c.ecx);  // 007990BF mov [eax+0x08], ecx
        goto loc_007990C6;  // 007990C2 jmp 0x007990C6
    }
    c.eax = 0u;  // 007990C4 xor eax, eax
loc_007990C6:
    c.edx = R32(c.esp + 0x10u);  // 007990C6 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 007990CA push ebx
    Push(c, c.eax);  // 007990CB push eax
    Push(c, c.edx);  // 007990CC push edx
    Push(c, c.ebx);  // 007990CD push ebx
    Push(c, c.ebx);  // 007990CE push ebx
    Push(c, c.ebx);  // 007990CF push ebx
    CallAt(c, R32(0x92216Cu), 0x007990D6);  // 007990D0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007990D6 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 007990D9 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 007990DD mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x007990E7);  // 007990E2 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 007990E7 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 007990EB mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x007990F4);  // 007990EF call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 007990F4 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 007990FA mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 00799102 jz 0x0079910D
        Push(c, c.eax);  // 00799104 push eax
        CallAt(c, 0x002F5E10, 0x0079910A);  // 00799105 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0079910A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 0079910D mov ecx, [esp+0x38]
    c.esi = Pop(c);  // 00799111 pop esi
    W32(c.fs_base, c.ecx);  // 00799112 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00799119 pop ebx
    c.esp = c.esp + 0x3Cu;  // 0079911A add esp, 0x3C
    return Ret(c);  // 0079911D ret
}

// BroLvl_dragons_teeth_Flk88_01Drones_DRAGEETH_799120 (00799120): calls Scr_GetEntArray ("flk88_02_drones_start", "event15_drones"), Scr_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS, Scr_Wait, BroScr_NotifyEntsByTargetname, BroLvl_drageeth_GetEntArrayFirst ("e17_Flk88_02"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the bytes +0x44, +0x40 of an object it holds (the level object for a notify); threads of BroScr_DronePathsStartAll, BroLvl_dragons_teeth_Flak88Death; in an SEH frame, its script strings released (the same code as BroLvl_dragons_teeth_Flk88_01Drones, 0x00798F50, of DRAGEETH)
void BroLvl_dragons_teeth_Flk88_01Drones_DRAGEETH_799120(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00799120 push 0xFFFFFFFF
    Push(c, 0x36A6A9u);  // 00799122 push 0x36A6A9
    c.eax = R32(c.fs_base);  // 00799127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079912D push eax
    W32(c.fs_base, c.esp);  // 0079912E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00799135 sub esp, 0x30
    Push(c, c.ebx);  // 00799138 push ebx
    c.ebx = 0u;  // 00799139 xor ebx, ebx
    Push(c, c.esi);  // 0079913B push esi
    W32(c.esp + 0x2Cu, c.ebx);  // 0079913C mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00799140 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00799144 mov [esp+0x34], ebx
    Push(c, 0x8228ECu);  // 00799148 push 0x8228EC
    c.ecx = c.esp + 0x10u;  // 0079914D lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 00799151 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x0079915A);  // 00799155 call 0x0011EB50
    Push(c, 0x822844u);  // 0079915A push 0x822844
    c.ecx = c.esp + 0x18u;  // 0079915F lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00799163 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x0079916D);  // 00799168 call 0x0011EB50
    Push(c, c.ebx);  // 0079916D push ebx
    c.ecx = c.esp + 0x30u;  // 0079916E lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00799172 push ecx
    c.eax = 0xD786B4Cu;  // 00799173 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00799178 push eax
    c.edx = c.esp + 0x18u;  // 00799179 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0079917D push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 0079917E mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011F5D0, 0x00799188);  // 00799183 call 0x0011F5D0
    c.eax = R32(0x9220D8u);  // 00799188 mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 0079918D add esp, 0x10
    if (c.eax != c.ebx) {  // 00799192 jz 0x00799199
        c.ecx = c.eax + 0x4u;  // 00799194 lea ecx, [eax+0x04]
        goto loc_0079919B;  // 00799197 jmp 0x0079919B
    }
    c.ecx = 0u;  // 00799199 xor ecx, ecx
loc_0079919B:
    LoadSS(c, 0, R32(0x83EC84u));  // 0079919B movss xmm0, dword ptr [0x0083EC84]
    c.eax = c.esp + 0xBu;  // 007991A3 lea eax, [esp+0x0B]
    Push(c, c.eax);  // 007991A7 push eax
    c.edx = c.esp + 0x14u;  // 007991A8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007991AC push edx
    c.eax = c.esp + 0x20u;  // 007991AD lea eax, [esp+0x20]
    Push(c, c.eax);  // 007991B1 push eax
    c.edx = c.esp + 0x28u;  // 007991B2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 007991B6 push edx
    c.eax = c.esp + 0x30u;  // 007991B7 lea eax, [esp+0x30]
    Push(c, c.eax);  // 007991BB push eax
    c.edx = c.esp + 0x38u;  // 007991BC lea edx, [esp+0x38]
    Push(c, c.edx);  // 007991C0 push edx
    c.eax = c.esp + 0x2Cu;  // 007991C1 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 007991C5 push eax
    c.edx = c.esp + 0x48u;  // 007991C6 lea edx, [esp+0x48]
    Push(c, c.edx);  // 007991CA push edx
    Push(c, c.ecx);  // 007991CB push ecx
    c.ecx = R32(c.ecx);  // 007991CC mov ecx, [ecx]
    c.eax = c.esp;  // 007991CE mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 007991D0 mov [esp+0x4C], esp
    Push(c, 0x171F80u);  // 007991D4 push 0x171F80
    Push(c, c.ebx);  // 007991D9 push ebx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007991DA movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EB5Cu));  // 007991E0 movss xmm0, dword ptr [0x0083EB5C]
    Push(c, c.ebx);  // 007991E8 push ebx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 007991E9 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 007991EF movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 007991F5 movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ebx);  // 007991FD push ebx
    Push(c, c.ebx);  // 007991FE push ebx
    W8(c.esp + 0x43u, uint8_t((c.ebx & 0xFF)));  // 007991FF mov byte ptr [esp+0x43], bl
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00799203 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.ebx);  // 00799209 mov [esp+0x5C], ebx
    W32(c.eax, c.ecx);  // 0079920D mov [eax], ecx
    CallAt(c, 0x0052DCA0, 0x00799214);  // 0079920F call 0x0052DCA0
    Push(c, 0x41400000u);  // 00799214 push 0x41400000
    CallAt(c, 0x0011E4F0, 0x0079921E);  // 00799219 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 0079921E mov eax, [0x009220D8]
    c.esp = c.esp + 0x3Cu;  // 00799223 add esp, 0x3C
    if (c.eax != c.ebx) {  // 00799228 jz 0x0079922F
        c.esi = c.eax + 0x4u;  // 0079922A lea esi, [eax+0x04]
        goto loc_00799231;  // 0079922D jmp 0x00799231
    }
    c.esi = 0u;  // 0079922F xor esi, esi
loc_00799231:
    Push(c, c.ecx);  // 00799231 push ecx
    c.edx = c.esp + 0x10u;  // 00799232 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00799236 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00799238 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0079923C push edx
    CallAt(c, 0x0011D5E0, 0x00799242);  // 0079923D call 0x0011D5E0
    Push(c, c.ecx);  // 00799242 push ecx
    c.ecx = R32(c.esi);  // 00799243 mov ecx, [esi]
    c.eax = c.esp;  // 00799245 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00799247 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0079924B mov [eax], ecx
    CallAt(c, 0x00135ED0, 0x00799252);  // 0079924D call 0x00135ED0
    c.esp = c.esp + 0x4u;  // 00799252 add esp, 0x04
    c.ecx = c.esp;  // 00799255 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00799257 mov [esp+0x2C], esp
    Push(c, 0x8228DCu);  // 0079925B push 0x8228DC
    CallAt(c, 0x0011EB50, 0x00799265);  // 00799260 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00799265 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00799269 push edx
    CallAt(c, 0x007942F0, 0x0079926F);  // 0079926A call 0x007942F0
    Push(c, 0xCu);  // 0079926F push 0x0C
    CallAt(c, R32(0x922928u), 0x00799277);  // 00799271 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00799277 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0079927C jz 0x00799294
        W32(c.eax, 0x7F5BA0u);  // 0079927E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x796730u);  // 00799284 mov dword ptr [eax+0x04], 0x796730
        c.ecx = R32(c.esp + 0x10u);  // 0079928B mov ecx, [esp+0x10]
        W32(c.eax + 0x8u, c.ecx);  // 0079928F mov [eax+0x08], ecx
        goto loc_00799296;  // 00799292 jmp 0x00799296
    }
    c.eax = 0u;  // 00799294 xor eax, eax
loc_00799296:
    c.edx = R32(c.esp + 0x10u);  // 00799296 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 0079929A push ebx
    Push(c, c.eax);  // 0079929B push eax
    Push(c, c.edx);  // 0079929C push edx
    Push(c, c.ebx);  // 0079929D push ebx
    Push(c, c.ebx);  // 0079929E push ebx
    Push(c, c.ebx);  // 0079929F push ebx
    CallAt(c, R32(0x92216Cu), 0x007992A6);  // 007992A0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007992A6 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 007992A9 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 007992AD mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x007992B7);  // 007992B2 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 007992B7 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 007992BB mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x007992C4);  // 007992BF call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 007992C4 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 007992CA mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 007992D2 jz 0x007992DD
        Push(c, c.eax);  // 007992D4 push eax
        CallAt(c, 0x002F5E10, 0x007992DA);  // 007992D5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007992DA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 007992DD mov ecx, [esp+0x38]
    c.esi = Pop(c);  // 007992E1 pop esi
    W32(c.fs_base, c.ecx);  // 007992E2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007992E9 pop ebx
    c.esp = c.esp + 0x3Cu;  // 007992EA add esp, 0x3C
    return Ret(c);  // 007992ED ret
}

// BroLvl_drageeth_CopyEntArrayByName_DynArray_Resize_bridge_chunks (0079CD80): calls BroLvl_drageeth_CopyEntArrayByName ("bridge_chunks"), DynArray_Resize ("dragons_teeth_building"), the script interface's GScr_UseAnimTree, DynArray_Resize, the script interface's GScr_SetEntFlag400, Scr_WaitTill, PtrVector_Assign_PROLOGUE_45C270, BroLvl_drageeth_ExploderGroup, Scr_Free; sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_drageeth_CopyEntArrayByName_DynArray_Resize_bridge_chunks(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0079CD80 push 0xFFFFFFFF
    Push(c, 0x36AA50u);  // 0079CD82 push 0x36AA50
    c.eax = R32(c.fs_base);  // 0079CD87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079CD8D push eax
    W32(c.fs_base, c.esp);  // 0079CD8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0079CD95 sub esp, 0x14
    Push(c, c.ebx);  // 0079CD98 push ebx
    Push(c, c.ebp);  // 0079CD99 push ebp
    Push(c, c.esi);  // 0079CD9A push esi
    Push(c, c.edi);  // 0079CD9B push edi
    Push(c, c.ecx);  // 0079CD9C push ecx
    c.ecx = c.esp;  // 0079CD9D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079CD9F mov [esp+0x18], esp
    Push(c, 0x822FF4u);  // 0079CDA3 push 0x822FF4
    CallAt(c, 0x0011EB50, 0x0079CDAD);  // 0079CDA8 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0079CDAD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0079CDB1 push eax
    CallAt(c, 0x0079C290, 0x0079CDB7);  // 0079CDB2 call 0x0079C290
    c.esp = c.esp + 0x8u;  // 0079CDB7 add esp, 0x08
    c.eax = R32(c.esp + 0x20u);  // 0079CDBA mov eax, [esp+0x20]
    c.edi = 0u;  // 0079CDBE xor edi, edi
    c.ecx = 0u;  // 0079CDC0 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 0079CDC4 setnle cl
    c.ebx = c.eax;  // 0079CDC7 mov ebx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 0079CDC9 mov [esp+0x2C], edi
    c.eax = c.ecx;  // 0079CDCD mov eax, ecx
    if (c.eax == c.edi) goto loc_0079CE84;  // 0079CDD1 jz 0x0079CE84
    c.esi = 0x1u;  // 0079CDD7 mov esi, 0x01
    c.esp = c.esp;  // 0079CDDC lea esp, [esp]
loc_0079CDE0:
    Push(c, 0x8221FCu);  // 0079CDE0 push 0x8221FC
    c.ecx = c.esp + 0x14u;  // 0079CDE5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079CDEE);  // 0079CDE9 call 0x0011EB50
    c.eax = R32(c.esp + 0x20u);  // 0079CDEE mov eax, [esp+0x20]
    c.ebp = c.esi - 0x1u;  // 0079CDF2 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.eax;
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0079CDF7 mov byte ptr [esp+0x2C], 0x01
    if (ua < ub) {  // 0079CDFC jnb 0x0079CE07
        c.edx = R32(c.esp + 0x18u);  // 0079CDFE mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 0079CE02 lea eax, [edi+edx*1]
        goto loc_0079CE1C;  // 0079CE05 jmp 0x0079CE1C
    }
    c.eax = c.esi + 0x3u;  // 0079CE07 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0079CE0A push eax
    Push(c, c.esi);  // 0079CE0B push esi
    c.ecx = c.esp + 0x20u;  // 0079CE0C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0079CE15);  // 0079CE10 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 0079CE15 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 0079CE19 lea eax, [edi+ecx*1]
loc_0079CE1C:
    c.eax = R32(c.eax);  // 0079CE1C mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 0079CE1E lea edx, [esp+0x10]
    Push(c, c.edx);  // 0079CE22 push edx
    Push(c, c.eax);  // 0079CE23 push eax
    CallAt(c, R32(0x9225F0u), 0x0079CE2A);  // 0079CE24 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0079CE2A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0079CE2D lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0079CE31 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0079CE3B);  // 0079CE36 call 0x0011D640
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0079CE3F jnb 0x0079CE49
        c.eax = R32(c.esp + 0x18u);  // 0079CE41 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 0079CE45 add eax, edi
        goto loc_0079CE5E;  // 0079CE47 jmp 0x0079CE5E
    }
    c.ecx = c.esi + 0x3u;  // 0079CE49 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0079CE4C push ecx
    Push(c, c.esi);  // 0079CE4D push esi
    c.ecx = c.esp + 0x20u;  // 0079CE4E lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0079CE57);  // 0079CE52 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0079CE57 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 0079CE5B lea eax, [edi+edx*1]
loc_0079CE5E:
    c.eax = R32(c.eax);  // 0079CE5E mov eax, [eax]
    Push(c, c.eax);  // 0079CE60 push eax
    CallAt(c, R32(0x922568u), 0x0079CE67);  // 0079CE61 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 0079CE67 add esp, 0x04
    c.esi = c.esi + 1u;  // 0079CE6A inc esi
    c.ecx = 0u;  // 0079CE6B xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0079CE6D lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0079CE70 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0079CE75 setl cl
    c.eax = c.ecx;  // 0079CE78 mov eax, ecx
    if (c.eax != 0) goto loc_0079CDE0;  // 0079CE7C jnz 0x0079CDE0
    c.edi = 0u;  // 0079CE82 xor edi, edi
loc_0079CE84:
    c.eax = R32(0x9220D8u);  // 0079CE84 mov eax, [0x009220D8]
    if (c.eax != c.edi) {  // 0079CE8B jz 0x0079CE92
        c.ecx = c.eax + 0x4u;  // 0079CE8D lea ecx, [eax+0x04]
        goto loc_0079CE94;  // 0079CE90 jmp 0x0079CE94
    }
    c.ecx = 0u;  // 0079CE92 xor ecx, ecx
loc_0079CE94:
    c.edx = R32(c.ecx);  // 0079CE94 mov edx, [ecx]
    c.eax = 0x290F02Au;  // 0079CE96 mov eax, 0x290F02A
    Push(c, c.eax);  // 0079CE9B push eax
    Push(c, c.ecx);  // 0079CE9C push ecx
    c.eax = c.esp;  // 0079CE9D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0079CE9F mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0079CEA3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0079CEAA);  // 0079CEA5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0079CEAA add esp, 0x08
    Push(c, c.ebx);  // 0079CEAD push ebx
    c.esp = c.esp - 0xCu;  // 0079CEAE sub esp, 0x0C
    c.ecx = c.esp;  // 0079CEB1 mov ecx, esp
    c.eax = c.esp + 0x28u;  // 0079CEB3 lea eax, [esp+0x28]
    W32(c.esp + 0x24u, c.esp);  // 0079CEB7 mov [esp+0x24], esp
    Push(c, c.eax);  // 0079CEBB push eax
    W32(c.ecx, c.edi);  // 0079CEBC mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 0079CEBE mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 0079CEC1 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x0079CEC9);  // 0079CEC4 call 0x0045C270
    CallAt(c, 0x00796D00, 0x0079CECE);  // 0079CEC9 call 0x00796D00
    c.eax = R32(c.esp + 0x28u);  // 0079CECE mov eax, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 0079CED2 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0079CED7 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 0079CEDF jz 0x0079CEEA
        Push(c, c.eax);  // 0079CEE1 push eax
        CallAt(c, 0x002F5E10, 0x0079CEE7);  // 0079CEE2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0079CEE7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 0079CEEA mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0079CEEE pop edi
    c.esi = Pop(c);  // 0079CEEF pop esi
    c.ebp = Pop(c);  // 0079CEF0 pop ebp
    W32(c.fs_base, c.ecx);  // 0079CEF1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0079CEF8 pop ebx
    c.esp = c.esp + 0x20u;  // 0079CEF9 add esp, 0x20
    return Ret(c);  // 0079CEFC ret
}

// BroLvl_drageeth_GetNodeByTargetname_ScrPathNode_GetOrigin_kelly_finalnode (0079D9A0): calls BroLvl_drageeth_GetNodeByTargetname ("kelly_finalnode"), BroLvl_drageeth_GetNodeByTargetname ("smith_finalnode"), BroLvl_drageeth_GetNodeByTargetname ("delaney_finalnode"), the script interface's ScrPathNode_GetOrigin, BroLvl_drageeth_WaitTill_7919B0, the script interface's ScrPathNode_GetOrigin, BroLvl_drageeth_WaitTill_7919B0, the script interface's ScrPathNode_GetOrigin, BroLvl_drageeth_WaitTill_7919B0, the script interface's GScr_SetGoalPosFromNode (3 times), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread
void BroLvl_drageeth_GetNodeByTargetname_ScrPathNode_GetOrigin_kelly_finalnode(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 0079D9A0 sub esp, 0x1C
    Push(c, c.esi);  // 0079D9A3 push esi
    Push(c, c.ecx);  // 0079D9A4 push ecx
    c.ecx = c.esp;  // 0079D9A5 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0079D9A7 mov [esp+0x10], esp
    Push(c, 0x822784u);  // 0079D9AB push 0x822784
    CallAt(c, 0x0011EB50, 0x0079D9B5);  // 0079D9B0 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0079D9B5 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079D9B9 push eax
    CallAt(c, 0x00794360, 0x0079D9BF);  // 0079D9BA call 0x00794360
    c.esp = c.esp + 0x4u;  // 0079D9BF add esp, 0x04
    c.ecx = c.esp;  // 0079D9C2 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079D9C4 mov [esp+0x14], esp
    Push(c, 0x822794u);  // 0079D9C8 push 0x822794
    CallAt(c, 0x0011EB50, 0x0079D9D2);  // 0079D9CD call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0079D9D2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0079D9D6 push ecx
    CallAt(c, 0x00794360, 0x0079D9DC);  // 0079D9D7 call 0x00794360
    c.esp = c.esp + 0x4u;  // 0079D9DC add esp, 0x04
    c.ecx = c.esp;  // 0079D9DF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079D9E1 mov [esp+0x14], esp
    Push(c, 0x822770u);  // 0079D9E5 push 0x822770
    CallAt(c, 0x0011EB50, 0x0079D9EF);  // 0079D9EA call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0079D9EF lea edx, [esp+0x10]
    Push(c, c.edx);  // 0079D9F3 push edx
    CallAt(c, 0x00794360, 0x0079D9F9);  // 0079D9F4 call 0x00794360
    c.eax = R32(c.esp + 0xCu);  // 0079D9F9 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0079D9FD push eax
    c.ecx = c.esp + 0x20u;  // 0079D9FE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0079DA02 push ecx
    CallAt(c, R32(0x922AB8u), 0x0079DA09);  // 0079DA03 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0079DA09 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0079DA0B add esp, 0x04
    c.edx = c.esp;  // 0079DA0E mov edx, esp
    W32(c.edx, c.ecx);  // 0079DA10 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0079DA12 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079DA15 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0079DA18 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0079DA1B push ecx
    c.ecx = R32(0x9220D8u);  // 0079DA1C mov ecx, [0x009220D8]
    W32(c.edx + 0x8u, c.eax);  // 0079DA22 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x840u);  // 0079DA25 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0079DA2B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0079DA2D mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0079DA31 mov [eax], edx
    CallAt(c, 0x007919B0, 0x0079DA38);  // 0079DA33 call 0x007919B0
    c.eax = R32(c.esp + 0x18u);  // 0079DA38 mov eax, [esp+0x18]
    Push(c, c.eax);  // 0079DA3C push eax
    c.ecx = c.esp + 0x28u;  // 0079DA3D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0079DA41 push ecx
    CallAt(c, R32(0x922AB8u), 0x0079DA48);  // 0079DA42 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0079DA48 mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 0079DA4A add esp, 0x0C
    c.edx = c.esp;  // 0079DA4D mov edx, esp
    W32(c.edx, c.ecx);  // 0079DA4F mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0079DA51 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079DA54 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0079DA57 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0079DA5A push ecx
    c.ecx = R32(0x9220D8u);  // 0079DA5B mov ecx, [0x009220D8]
    W32(c.edx + 0x8u, c.eax);  // 0079DA61 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x8D4u);  // 0079DA64 mov edx, [ecx+0x8D4]
    c.eax = c.esp;  // 0079DA6A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0079DA6C mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0079DA70 mov [eax], edx
    CallAt(c, 0x007919B0, 0x0079DA77);  // 0079DA72 call 0x007919B0
    c.eax = R32(c.esp + 0x1Cu);  // 0079DA77 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0079DA7B push eax
    c.ecx = c.esp + 0x28u;  // 0079DA7C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0079DA80 push ecx
    CallAt(c, R32(0x922AB8u), 0x0079DA87);  // 0079DA81 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0079DA87 mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 0079DA89 add esp, 0x0C
    c.edx = c.esp;  // 0079DA8C mov edx, esp
    W32(c.edx, c.ecx);  // 0079DA8E mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0079DA90 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079DA93 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0079DA96 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0079DA99 push ecx
    W32(c.edx + 0x8u, c.eax);  // 0079DA9A mov [edx+0x08], eax
    W32(c.esp + 0x20u, c.esp);  // 0079DA9D mov [esp+0x20], esp
    c.eax = c.esp;  // 0079DAA1 mov eax, esp
    c.ecx = R32(0x9220D8u);  // 0079DAA3 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 0079DAA9 mov edx, [ecx+0x914]
    W32(c.eax, c.edx);  // 0079DAAF mov [eax], edx
    CallAt(c, 0x007919B0, 0x0079DAB6);  // 0079DAB1 call 0x007919B0
    c.eax = R32(0x9220D8u);  // 0079DAB6 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x840u);  // 0079DABB mov eax, [eax+0x840]
    c.ecx = c.esp + 0x14u;  // 0079DAC1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0079DAC5 push ecx
    Push(c, c.eax);  // 0079DAC6 push eax
    CallAt(c, R32(0x922688u), 0x0079DACD);  // 0079DAC7 call [0x00922688]
    c.edx = R32(0x9220D8u);  // 0079DACD mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8D4u);  // 0079DAD3 mov eax, [edx+0x8D4]
    c.ecx = c.esp + 0x20u;  // 0079DAD9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0079DADD push ecx
    Push(c, c.eax);  // 0079DADE push eax
    CallAt(c, R32(0x922688u), 0x0079DAE5);  // 0079DADF call [0x00922688]
    c.edx = R32(0x9220D8u);  // 0079DAE5 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x914u);  // 0079DAEB mov eax, [edx+0x914]
    c.ecx = c.esp + 0x2Cu;  // 0079DAF1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0079DAF5 push ecx
    Push(c, c.eax);  // 0079DAF6 push eax
    CallAt(c, R32(0x922688u), 0x0079DAFD);  // 0079DAF7 call [0x00922688]
    c.edx = R32(0x9220D8u);  // 0079DAFD mov edx, [0x009220D8]
    c.esp = c.esp + 0x28u;  // 0079DB03 add esp, 0x28
    c.eax = 0x32304Cu;  // 0079DB06 mov eax, 0x32304C
    Push(c, c.eax);  // 0079DB0B push eax
    Push(c, c.ecx);  // 0079DB0C push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079DB0D mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079DB13 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079DB15 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0079DB19 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079DB20);  // 0079DB1B call 0x0011E570
    c.eax = R32(0x9220D8u);  // 0079DB20 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079DB25 add esp, 0x08
    if (c.eax != 0) {  // 0079DB2A jz 0x0079DB31
        c.eax = c.eax + 0x4u;  // 0079DB2C add eax, 0x04
        goto loc_0079DB33;  // 0079DB2F jmp 0x0079DB33
    }
    c.eax = 0u;  // 0079DB31 xor eax, eax
loc_0079DB33:
    c.esi = R32(c.eax);  // 0079DB33 mov esi, [eax]
    Push(c, 0xCu);  // 0079DB35 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079DB3D);  // 0079DB37 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079DB3D add esp, 0x04
    if (c.eax != 0) {  // 0079DB42 jz 0x0079DB56
        W32(c.eax, 0x7F5BA0u);  // 0079DB44 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79B0E0u);  // 0079DB4A mov dword ptr [eax+0x04], 0x79B0E0
        W32(c.eax + 0x8u, c.esi);  // 0079DB51 mov [eax+0x08], esi
        goto loc_0079DB58;  // 0079DB54 jmp 0x0079DB58
    }
    c.eax = 0u;  // 0079DB56 xor eax, eax
loc_0079DB58:
    Push(c, 0x0u);  // 0079DB58 push 0x00
    Push(c, c.eax);  // 0079DB5A push eax
    Push(c, c.esi);  // 0079DB5B push esi
    Push(c, 0x0u);  // 0079DB5C push 0x00
    Push(c, 0x0u);  // 0079DB5E push 0x00
    Push(c, 0x0u);  // 0079DB60 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079DB68);  // 0079DB62 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0079DB68 add esp, 0x18
    c.esi = Pop(c);  // 0079DB6B pop esi
    c.esp = c.esp + 0x1Cu;  // 0079DB6C add esp, 0x1C
    return Ret(c);  // 0079DB6F ret
}

// BroLvl_dragons_teeth_Event18V2BombTriggers (0079DE00): calls the script interface's GScr_FindZone ("dragons_teeth_zone5"), Scr_WaitOnObject, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_drageeth_GetEntArrayFirst ("event18_V2_1_bomb_trigger"), the script interface's Ent_SetTargetEnt, BroLvl_drageeth_GetEntArrayFirst ("event18_V2_2_bomb_trigger"), the script interface's Ent_SetTargetEnt, BroLvl_drageeth_GetEntArrayFirst ("p47_bridge"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_drageeth_StartThreads792D30; in an SEH frame, its script strings released
void BroLvl_dragons_teeth_Event18V2BombTriggers(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079DE00 push 0xFFFFFFFF
    Push(c, 0x36AAFCu);  // 0079DE02 push 0x36AAFC
    c.eax = R32(c.fs_base);  // 0079DE07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079DE0D push eax
    W32(c.fs_base, c.esp);  // 0079DE0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0079DE15 push ecx
    Push(c, c.esi);  // 0079DE16 push esi
    Push(c, 0x8226CCu);  // 0079DE17 push 0x8226CC
    c.ecx = c.esp + 0x8u;  // 0079DE1C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0079DE25);  // 0079DE20 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0079DE25 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0079DE29 push eax
    W32(c.esp + 0x14u, 0x0u);  // 0079DE2A mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922494u), 0x0079DE38);  // 0079DE32 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 0079DE38 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 0079DE3B lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0079DE3F mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0079DE41 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079DE4E);  // 0079DE49 call 0x0011D640
    Push(c, c.esi);  // 0079DE4E push esi
    CallAt(c, 0x0011E780, 0x0079DE54);  // 0079DE4F call 0x0011E780
    c.eax = R32(0x9220D8u);  // 0079DE54 mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079DE59 add esp, 0x04
    if (c.eax != 0) {  // 0079DE5E jz 0x0079DE65
        c.eax = c.eax + 0x4u;  // 0079DE60 add eax, 0x04
        goto loc_0079DE67;  // 0079DE63 jmp 0x0079DE67
    }
    c.eax = 0u;  // 0079DE65 xor eax, eax
loc_0079DE67:
    c.esi = R32(c.eax);  // 0079DE67 mov esi, [eax]
    Push(c, 0xCu);  // 0079DE69 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079DE71);  // 0079DE6B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079DE71 add esp, 0x04
    if (c.eax != 0) {  // 0079DE76 jz 0x0079DE8A
        W32(c.eax, 0x7F5BA0u);  // 0079DE78 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79CD80u);  // 0079DE7E mov dword ptr [eax+0x04], 0x79CD80
        W32(c.eax + 0x8u, c.esi);  // 0079DE85 mov [eax+0x08], esi
        goto loc_0079DE8C;  // 0079DE88 jmp 0x0079DE8C
    }
    c.eax = 0u;  // 0079DE8A xor eax, eax
loc_0079DE8C:
    Push(c, 0x0u);  // 0079DE8C push 0x00
    Push(c, c.eax);  // 0079DE8E push eax
    Push(c, c.esi);  // 0079DE8F push esi
    Push(c, 0x0u);  // 0079DE90 push 0x00
    Push(c, 0x0u);  // 0079DE92 push 0x00
    Push(c, 0x0u);  // 0079DE94 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079DE9C);  // 0079DE96 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0079DE9C add esp, 0x14
    c.ecx = c.esp;  // 0079DE9F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079DEA1 mov [esp+0x08], esp
    Push(c, 0x8230D8u);  // 0079DEA5 push 0x8230D8
    CallAt(c, 0x0011EB50, 0x0079DEAF);  // 0079DEAA call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0079DEAF lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079DEB3 push ecx
    CallAt(c, 0x007942F0, 0x0079DEB9);  // 0079DEB4 call 0x007942F0
    c.edx = R32(c.eax);  // 0079DEB9 mov edx, [eax]
    Push(c, 0x14EEAB23u);  // 0079DEBB push 0x14EEAB23
    Push(c, c.edx);  // 0079DEC0 push edx
    CallAt(c, R32(0x9225C0u), 0x0079DEC7);  // 0079DEC1 call [0x009225C0]
    c.esp = c.esp + 0xCu;  // 0079DEC7 add esp, 0x0C
    c.ecx = c.esp;  // 0079DECA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079DECC mov [esp+0x08], esp
    Push(c, 0x8230BCu);  // 0079DED0 push 0x8230BC
    CallAt(c, 0x0011EB50, 0x0079DEDA);  // 0079DED5 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0079DEDA lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079DEDE push eax
    CallAt(c, 0x007942F0, 0x0079DEE4);  // 0079DEDF call 0x007942F0
    c.ecx = R32(c.eax);  // 0079DEE4 mov ecx, [eax]
    Push(c, 0x14EEAB23u);  // 0079DEE6 push 0x14EEAB23
    Push(c, c.ecx);  // 0079DEEB push ecx
    CallAt(c, R32(0x9225C0u), 0x0079DEF2);  // 0079DEEC call [0x009225C0]
    c.edx = R32(0x9220D8u);  // 0079DEF2 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x938u);  // 0079DEF8 mov eax, [edx+0x938]
    c.esp = c.esp + 0x10u;  // 0079DEFE add esp, 0x10
    if (c.eax != 0x12u) goto loc_0079DF94;  // 0079DF04 jnz 0x0079DF94
    Push(c, c.ecx);  // 0079DF0A push ecx
    c.ecx = c.esp;  // 0079DF0B mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079DF0D mov [esp+0x08], esp
    Push(c, 0x8230B0u);  // 0079DF11 push 0x8230B0
    CallAt(c, 0x0011EB50, 0x0079DF1B);  // 0079DF16 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0079DF1B lea eax, [esp+0x08]
    Push(c, c.eax);  // 0079DF1F push eax
    CallAt(c, 0x007942F0, 0x0079DF25);  // 0079DF20 call 0x007942F0
    c.ecx = R32(c.eax);  // 0079DF25 mov ecx, [eax]
    c.edx = R32(0x9220D8u);  // 0079DF27 mov edx, [0x009220D8]
    W32(c.edx + 0x940u, c.ecx);  // 0079DF2D mov [edx+0x940], ecx
    c.eax = R32(0x9220D8u);  // 0079DF33 mov eax, [0x009220D8]
    c.esi = R32(c.eax + 0x4u);  // 0079DF38 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 0079DF3B push 0x0C
    CallAt(c, R32(0x922928u), 0x0079DF43);  // 0079DF3D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0079DF43 add esp, 0x0C
    if (c.eax != 0) {  // 0079DF48 jz 0x0079DF5C
        W32(c.eax, 0x7F5BA0u);  // 0079DF4A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x796AA0u);  // 0079DF50 mov dword ptr [eax+0x04], 0x796AA0
        W32(c.eax + 0x8u, c.esi);  // 0079DF57 mov [eax+0x08], esi
        goto loc_0079DF5E;  // 0079DF5A jmp 0x0079DF5E
    }
    c.eax = 0u;  // 0079DF5C xor eax, eax
loc_0079DF5E:
    Push(c, 0x0u);  // 0079DF5E push 0x00
    Push(c, c.eax);  // 0079DF60 push eax
    Push(c, c.esi);  // 0079DF61 push esi
    Push(c, 0x0u);  // 0079DF62 push 0x00
    Push(c, 0x0u);  // 0079DF64 push 0x00
    Push(c, 0x0u);  // 0079DF66 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079DF6E);  // 0079DF68 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079DF6E mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079DF73 add esp, 0x18
    if (c.eax != 0) {  // 0079DF78 jz 0x0079DF7F
        c.eax = c.eax + 0x4u;  // 0079DF7A add eax, 0x04
        goto loc_0079DF81;  // 0079DF7D jmp 0x0079DF81
    }
    c.eax = 0u;  // 0079DF7F xor eax, eax
loc_0079DF81:
    c.edx = R32(c.eax);  // 0079DF81 mov edx, [eax]
    Push(c, c.ecx);  // 0079DF83 push ecx
    c.ecx = c.esp;  // 0079DF84 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079DF86 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 0079DF8A mov [ecx], edx
    CallAt(c, 0x0079C9B0, 0x0079DF91);  // 0079DF8C call 0x0079C9B0
    c.esp = c.esp + 0x4u;  // 0079DF91 add esp, 0x04
loc_0079DF94:
    c.ecx = R32(c.esp + 0x8u);  // 0079DF94 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0079DF98 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0079DF9F pop esi
    c.esp = c.esp + 0x10u;  // 0079DFA0 add esp, 0x10
    return Ret(c);  // 0079DFA3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00791E80) { decomp::Bro_dragons_teeth_util__Switch_MusicDT(ctx); }
DECOMP_FUNC(007989F0) { decomp::BroLvl_drageeth_CopyEntArrayA_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS_Event15b_drones_start(ctx); }
DECOMP_FUNC(00798F50) { decomp::BroLvl_dragons_teeth_Flk88_01Drones(ctx); }
DECOMP_FUNC(00799120) { decomp::BroLvl_dragons_teeth_Flk88_01Drones_DRAGEETH_799120(ctx); }
DECOMP_FUNC(0079CD80) { decomp::BroLvl_drageeth_CopyEntArrayByName_DynArray_Resize_bridge_chunks(ctx); }
DECOMP_FUNC(0079D9A0) { decomp::BroLvl_drageeth_GetNodeByTargetname_ScrPathNode_GetOrigin_kelly_finalnode(ctx); }
DECOMP_FUNC(0079DE00) { decomp::BroLvl_dragons_teeth_Event18V2BombTriggers(ctx); }
