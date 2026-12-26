// script / DRAGEETH mission section, agent 2 round 37: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_drageeth_EndOn_QueueNotify_791850 (00791850): calls the script interface's Scr_EndOn, the script interface's Scr_QueueNotify, the script interface's Scr_EndOn, the script interface's GScr_GetTime (2 times), Scr_Wait (2 times) (notify hash 0xFFFFFFFF); in an SEH frame, its script strings released (the same code as BroLvl_buchholz_EndOn_QueueNotify, 0x00762E20, of BUCHHOLZ)
void BroLvl_drageeth_EndOn_QueueNotify_791850(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00791850 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00791856 push 0xFFFFFFFF
    Push(c, 0x369E69u);  // 00791858 push 0x369E69
    Push(c, c.eax);  // 0079185D push eax
    W32(c.fs_base, c.esp);  // 0079185E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00791865 push esi
    c.ecx = R32(c.esp + 0x38u);  // 00791866 mov ecx, [esp+0x38]
    ua = c.ecx; ub = R32(0x922EB4u);
    W32(c.esp + 0xCu, 0x0u);  // 00791870 mov dword ptr [esp+0x0C], 0x00
    if (ua == ub) goto loc_00791897;  // 00791878 jz 0x00791897
    c.eax = R32(0x9220D8u);  // 0079187A mov eax, [0x009220D8]
    if (c.eax != 0) {  // 00791881 jz 0x00791888
        c.eax = c.eax + 0x4u;  // 00791883 add eax, 0x04
        goto loc_0079188A;  // 00791886 jmp 0x0079188A
    }
    c.eax = 0u;  // 00791888 xor eax, eax
loc_0079188A:
    c.eax = R32(c.eax);  // 0079188A mov eax, [eax]
    Push(c, c.ecx);  // 0079188C push ecx
    Push(c, c.eax);  // 0079188D push eax
    CallAt(c, R32(0x922188u), 0x00791894);  // 0079188E call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00791894 add esp, 0x08
loc_00791897:
    c.esi = R32(c.esp + 0x34u);  // 00791897 mov esi, [esp+0x34]
    if (c.esi == R32(0x922EB4u)) goto loc_007918DD;  // 007918A1 jz 0x007918DD
    c.eax = R32(0x9220D8u);  // 007918A3 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007918AA jz 0x007918B1
        c.eax = c.eax + 0x4u;  // 007918AC add eax, 0x04
        goto loc_007918B3;  // 007918AF jmp 0x007918B3
    }
    c.eax = 0u;  // 007918B1 xor eax, eax
loc_007918B3:
    c.eax = R32(c.eax);  // 007918B3 mov eax, [eax]
    Push(c, c.esi);  // 007918B5 push esi
    Push(c, c.eax);  // 007918B6 push eax
    CallAt(c, R32(0x9221A4u), 0x007918BD);  // 007918B7 call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 007918BD mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007918C2 add esp, 0x08
    if (c.eax != 0) {  // 007918C7 jz 0x007918CE
        c.eax = c.eax + 0x4u;  // 007918C9 add eax, 0x04
        goto loc_007918D0;  // 007918CC jmp 0x007918D0
    }
    c.eax = 0u;  // 007918CE xor eax, eax
loc_007918D0:
    c.eax = R32(c.eax);  // 007918D0 mov eax, [eax]
    Push(c, c.esi);  // 007918D2 push esi
    Push(c, c.eax);  // 007918D3 push eax
    CallAt(c, R32(0x922188u), 0x007918DA);  // 007918D4 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 007918DA add esp, 0x08
loc_007918DD:
    c.ecx = R32(c.esp + 0x3Cu);  // 007918DD mov ecx, [esp+0x3C]
    W32(c.esp + 0x38u, c.ecx);  // 007918E1 mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 007918E5 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 007918F2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_007919A0;  // 007918F6 jnp 0x007919A0
    W32(c.esp + 0x38u, c.ecx);  // 007918FC mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00791900 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 00791906 mulss xmm0, [0x0083EB9C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0079190E movss [esp+0x38], xmm0
    CallAt(c, R32(0x9223C4u), 0x0079191A);  // 00791914 call [0x009223C4]
    c.ecx = R32(c.esp + 0x38u);  // 0079191A mov ecx, [esp+0x38]
    W32(c.esp + 0x38u, c.ecx);  // 0079191E mov [esp+0x38], ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00791922 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x38u));  // 00791926 addss xmm0, [esp+0x38]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0079192C movss [esp+0x38], xmm0
    c.edx = R32(c.esp + 0x38u);  // 00791932 mov edx, [esp+0x38]
    W32(c.esp + 0x38u, c.edx);  // 00791936 mov [esp+0x38], edx
    c.ebx = c.ebx;  // 0079193A lea ebx, [ebx]
loc_00791940:
    CallAt(c, R32(0x9223C4u), 0x00791946);  // 00791940 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 00791946 movss xmm1, dword ptr [esp+0x38]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0079194C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00791953 jbe 0x0079195C
        c.eax = 0x1u;  // 00791955 mov eax, 0x01
        goto loc_0079195E;  // 0079195A jmp 0x0079195E
    }
    c.eax = 0u;  // 0079195C xor eax, eax
loc_0079195E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0079195E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00791969 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0079196D jnp 0x0079197B
        Push(c, 0x0u);  // 0079196F push 0x00
        CallAt(c, 0x0011E4F0, 0x00791976);  // 00791971 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00791976 add esp, 0x04
        goto loc_00791940;  // 00791979 jmp 0x00791940
    }
    c.ecx = c.esp + 0x24u;  // 0079197B lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0079197F mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079198C);  // 00791987 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0079198C mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00791990 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00791997 pop esi
    c.esp = c.esp + 0xCu;  // 00791998 add esp, 0x0C
    return Ret(c);  // 0079199B ret
loc_007919A0:
    Push(c, 0x0u);  // 007919A0 push 0x00
    CallAt(c, 0x0011E4F0, 0x007919A7);  // 007919A2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007919A7 add esp, 0x04
    goto loc_007919A0;  // 007919AA jmp 0x007919A0
}

// BroLvl_dragons_teeth_SetCharacterModels (00791C10): calls the script interface's GScr_FindZone ("dragons_teeth_characters"), the script interface's GScr_SetModel ("c_delaneur2_lod2"), the script interface's GScr_SetModel ("c_schmiteur3_lod2"), the script interface's GScr_SetModel ("c_kellyeur2_lod2"), the script interface's GScr_SetModel ("c_brookeur2_lod2"), Scr_WaitFrames, the script interface's GScr_FindZone ("dragons_teeth_cutscene"), the script interface's GameApi_SetFloat34AndBump; in an SEH frame, its script strings released
void BroLvl_dragons_teeth_SetCharacterModels(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00791C10 push 0xFFFFFFFF
    Push(c, 0x369EE7u);  // 00791C12 push 0x369EE7
    c.eax = R32(c.fs_base);  // 00791C17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00791C1D push eax
    W32(c.fs_base, c.esp);  // 00791C1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00791C25 sub esp, 0x08
    Push(c, c.esi);  // 00791C28 push esi
    Push(c, c.edi);  // 00791C29 push edi
    Push(c, 0x822468u);  // 00791C2A push 0x822468
    c.ecx = c.esp + 0xCu;  // 00791C2F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00791C38);  // 00791C33 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00791C38 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00791C3C push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 00791C3D mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922494u), 0x00791C4B);  // 00791C45 call [0x00922494]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00791C4B or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00791C4E add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 00791C51 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00791C55 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 00791C57 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00791C60);  // 00791C5B call 0x0011D640
    Push(c, 0x820694u);  // 00791C60 push 0x820694
    c.ecx = c.esp + 0xCu;  // 00791C65 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00791C6E);  // 00791C69 call 0x0011EB50
    c.ecx = R32(0x9220D8u);  // 00791C6E mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x914u);  // 00791C74 mov eax, [ecx+0x914]
    Push(c, c.esi);  // 00791C7A push esi
    c.edx = c.esp + 0xCu;  // 00791C7B lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00791C7F push edx
    Push(c, c.eax);  // 00791C80 push eax
    W32(c.esp + 0x24u, 0x1u);  // 00791C81 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922548u), 0x00791C8F);  // 00791C89 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00791C8F add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00791C92 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00791C96 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00791C9F);  // 00791C9A call 0x0011D640
    Push(c, 0x820680u);  // 00791C9F push 0x820680
    c.ecx = c.esp + 0xCu;  // 00791CA4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00791CAD);  // 00791CA8 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 00791CAD mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x8D4u);  // 00791CB2 mov eax, [eax+0x8D4]
    Push(c, c.esi);  // 00791CB8 push esi
    c.ecx = c.esp + 0xCu;  // 00791CB9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00791CBD push ecx
    Push(c, c.eax);  // 00791CBE push eax
    W32(c.esp + 0x24u, 0x2u);  // 00791CBF mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922548u), 0x00791CCD);  // 00791CC7 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00791CCD add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00791CD0 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00791CD4 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00791CDD);  // 00791CD8 call 0x0011D640
    Push(c, 0x82066Cu);  // 00791CDD push 0x82066C
    c.ecx = c.esp + 0xCu;  // 00791CE2 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00791CEB);  // 00791CE6 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 00791CEB mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x840u);  // 00791CF1 mov eax, [edx+0x840]
    Push(c, c.esi);  // 00791CF7 push esi
    c.ecx = c.esp + 0xCu;  // 00791CF8 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00791CFC push ecx
    Push(c, c.eax);  // 00791CFD push eax
    W32(c.esp + 0x24u, 0x3u);  // 00791CFE mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x922548u), 0x00791D0C);  // 00791D06 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00791D0C add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00791D0F lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00791D13 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00791D1C);  // 00791D17 call 0x0011D640
    Push(c, 0x820658u);  // 00791D1C push 0x820658
    c.ecx = c.esp + 0xCu;  // 00791D21 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00791D2A);  // 00791D25 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 00791D2A mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x854u);  // 00791D30 mov eax, [edx+0x854]
    Push(c, c.esi);  // 00791D36 push esi
    c.ecx = c.esp + 0xCu;  // 00791D37 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00791D3B push ecx
    Push(c, c.eax);  // 00791D3C push eax
    W32(c.esp + 0x24u, 0x4u);  // 00791D3D mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x922548u), 0x00791D4B);  // 00791D45 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00791D4B add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00791D4E lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00791D52 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00791D5B);  // 00791D56 call 0x0011D640
    Push(c, 0x0u);  // 00791D5B push 0x00
    CallAt(c, 0x0011E540, 0x00791D62);  // 00791D5D call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00791D62 add esp, 0x04
    Push(c, 0x822450u);  // 00791D65 push 0x822450
    c.ecx = c.esp + 0x10u;  // 00791D6A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00791D73);  // 00791D6E call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 00791D73 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00791D77 push edx
    W32(c.esp + 0x1Cu, 0x5u);  // 00791D78 mov dword ptr [esp+0x1C], 0x05
    CallAt(c, R32(0x922494u), 0x00791D86);  // 00791D80 call [0x00922494]
    Push(c, 0xBF800000u);  // 00791D86 push 0xBF800000
    Push(c, c.eax);  // 00791D8B push eax
    CallAt(c, R32(0x9224A4u), 0x00791D92);  // 00791D8C call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 00791D92 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00791D95 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 00791D99 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00791DA2);  // 00791D9D call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00791DA2 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00791DA6 pop edi
    c.esi = Pop(c);  // 00791DA7 pop esi
    W32(c.fs_base, c.ecx);  // 00791DA8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00791DAF add esp, 0x14
    return Ret(c);  // 00791DB2 ret
}

// Bro_dragons_teeth_anim__MoveIntoDragonsTeeth (0079A9E0): calls Scr_HashName ("dragons_teeth_anim::MoveIntoDragonsTeeth"), the script interface's GScr_GetEntVar, BroLvl_drageeth_PrintScriptMessageB ("dialogue"), the script interface's GScr_PlaySoundWithNotify ("BUC_E14L06_DEL_KeepMoving"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_dragons_teeth_anim__MoveIntoDragonsTeeth(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079A9E0 push 0xFFFFFFFF
    Push(c, 0x36A81Fu);  // 0079A9E2 push 0x36A81F
    c.eax = R32(c.fs_base);  // 0079A9E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079A9ED push eax
    W32(c.fs_base, c.esp);  // 0079A9EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0079A9F5 sub esp, 0x08
    Push(c, c.esi);  // 0079A9F8 push esi
    c.eax = c.esp + 0x4u;  // 0079A9F9 lea eax, [esp+0x04]
    Push(c, 0x822B9Cu);  // 0079A9FD push 0x822B9C
    Push(c, c.eax);  // 0079AA02 push eax
    CallAt(c, 0x0011D890, 0x0079AA08);  // 0079AA03 call 0x0011D890
    c.eax = R32(c.eax);  // 0079AA08 mov eax, [eax]
    c.ecx = R32(c.esp + 0x24u);  // 0079AA0A mov ecx, [esp+0x24]
    Push(c, c.eax);  // 0079AA0E push eax
    Push(c, 0xE2A210CFu);  // 0079AA0F push 0xE2A210CF
    Push(c, c.ecx);  // 0079AA14 push ecx
    CallAt(c, R32(0x9221C0u), 0x0079AA1B);  // 0079AA15 call [0x009221C0]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0079AA1B movss xmm0, dword ptr [0x0083EBA8]
    c.esp = c.esp + 0x10u;  // 0079AA23 add esp, 0x10
    W32(c.esp + 0x8u, c.esp);  // 0079AA26 mov [esp+0x08], esp
    c.eax = c.esp;  // 0079AA2A mov eax, esp
    Push(c, c.ecx);  // 0079AA2C push ecx
    c.ecx = c.esp;  // 0079AA2D mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079AA2F mov [esp+0x0C], esp
    Push(c, 0x822B80u);  // 0079AA33 push 0x822B80
    W32(c.eax, c.xmm[0].u[0]);  // 0079AA38 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0079AA41);  // 0079AA3C call 0x0011EB50
    Push(c, c.ecx);  // 0079AA41 push ecx
    c.ecx = c.esp;  // 0079AA42 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079AA44 mov [esp+0x14], esp
    Push(c, 0x81093Cu);  // 0079AA48 push 0x81093C
    W32(c.esp + 0x24u, 0x0u);  // 0079AA4D mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0079AA5A);  // 0079AA55 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079AA5A mov edx, [0x009220D8]
    Push(c, c.ecx);  // 0079AA60 push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079AA61 mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079AA67 mov eax, esp
    c.esi = c.esi | 0xFFFFFFFFu;  // 0079AA69 or esi, 0xFFFFFFFF
    W32(c.esp + 0x18u, c.esp);  // 0079AA6C mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0079AA70 mov [eax], ecx
    W32(c.esp + 0x24u, c.esi);  // 0079AA72 mov [esp+0x24], esi
    CallAt(c, 0x00797F50, 0x0079AA7B);  // 0079AA76 call 0x00797F50
    c.esp = c.esp + 0x10u;  // 0079AA7B add esp, 0x10
    Push(c, 0x822B64u);  // 0079AA7E push 0x822B64
    c.ecx = c.esp + 0x8u;  // 0079AA83 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0079AA8C);  // 0079AA87 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079AA8C mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x914u);  // 0079AA92 mov eax, [edx+0x914]
    Push(c, 0x0u);  // 0079AA98 push 0x00
    Push(c, 0xC569A492u);  // 0079AA9A push 0xC569A492
    c.ecx = c.esp + 0xCu;  // 0079AA9F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0079AAA3 push ecx
    Push(c, c.eax);  // 0079AAA4 push eax
    W32(c.esp + 0x24u, 0x1u);  // 0079AAA5 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x0079AAB3);  // 0079AAAD call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0079AAB3 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0079AAB6 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0079AABA mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0079AAC3);  // 0079AABE call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079AAC3 mov edx, [0x009220D8]
    c.eax = 0xC569A492u;  // 0079AAC9 mov eax, 0xC569A492
    Push(c, c.eax);  // 0079AACE push eax
    Push(c, c.ecx);  // 0079AACF push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079AAD0 mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079AAD6 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0079AAD8 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0079AADC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079AAE3);  // 0079AADE call 0x0011E570
    c.eax = R32(0x9220D8u);  // 0079AAE3 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079AAE8 add esp, 0x08
    if (c.eax != 0) {  // 0079AAED jz 0x0079AAF4
        c.eax = c.eax + 0x4u;  // 0079AAEF add eax, 0x04
        goto loc_0079AAF6;  // 0079AAF2 jmp 0x0079AAF6
    }
    c.eax = 0u;  // 0079AAF4 xor eax, eax
loc_0079AAF6:
    c.esi = R32(c.eax);  // 0079AAF6 mov esi, [eax]
    Push(c, 0xCu);  // 0079AAF8 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079AB00);  // 0079AAFA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079AB00 add esp, 0x04
    if (c.eax != 0) {  // 0079AB05 jz 0x0079AB19
        W32(c.eax, 0x7F5BA0u);  // 0079AB07 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x798B90u);  // 0079AB0D mov dword ptr [eax+0x04], 0x798B90
        W32(c.eax + 0x8u, c.esi);  // 0079AB14 mov [eax+0x08], esi
        goto loc_0079AB1B;  // 0079AB17 jmp 0x0079AB1B
    }
    c.eax = 0u;  // 0079AB19 xor eax, eax
loc_0079AB1B:
    Push(c, 0x0u);  // 0079AB1B push 0x00
    Push(c, c.eax);  // 0079AB1D push eax
    Push(c, c.esi);  // 0079AB1E push esi
    Push(c, 0x0u);  // 0079AB1F push 0x00
    Push(c, 0x0u);  // 0079AB21 push 0x00
    Push(c, 0x0u);  // 0079AB23 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079AB2B);  // 0079AB25 call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 0079AB2B mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 0079AB2F add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0079AB32 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0079AB39 pop esi
    c.esp = c.esp + 0x14u;  // 0079AB3A add esp, 0x14
    return Ret(c);  // 0079AB3D ret
}

// BroLvl_dragons_teeth_BridgeLookAt (0079AD50): calls BroLvl_drageeth_GetEntArrayFirst ("BridgeLookAt"), BroScr_TriggerOff, Scr_WaitTill, BroScr_TriggerOn, Scr_WaitTill, BroLvl_drageeth_PrintScriptMessageB ("We can slow them down if we capture that bridge!", "dialogue"), the script interface's GScr_PlaySoundWithNotify ("BUC_E17L02_DEL_WeCanSlowT"), Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_dragons_teeth_BridgeLookAt(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079AD50 push 0xFFFFFFFF
    Push(c, 0x36A86Du);  // 0079AD52 push 0x36A86D
    c.eax = R32(c.fs_base);  // 0079AD57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079AD5D push eax
    W32(c.fs_base, c.esp);  // 0079AD5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0079AD65 sub esp, 0x0C
    Push(c, c.esi);  // 0079AD68 push esi
    Push(c, c.ecx);  // 0079AD69 push ecx
    c.ecx = c.esp;  // 0079AD6A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079AD6C mov [esp+0x0C], esp
    Push(c, 0x822C80u);  // 0079AD70 push 0x822C80
    CallAt(c, 0x0011EB50, 0x0079AD7A);  // 0079AD75 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0079AD7A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0079AD7E push eax
    CallAt(c, 0x007942F0, 0x0079AD84);  // 0079AD7F call 0x007942F0
    c.esi = R32(c.esp + 0x10u);  // 0079AD84 mov esi, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0079AD88 add esp, 0x04
    c.eax = c.esp;  // 0079AD8B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0079AD8D mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0079AD91 mov [eax], esi
    CallAt(c, 0x0019B830, 0x0079AD98);  // 0079AD93 call 0x0019B830
    c.eax = R32(0x9220D8u);  // 0079AD98 mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079AD9D add esp, 0x04
    if (c.eax != 0) {  // 0079ADA2 jz 0x0079ADA9
        c.ecx = c.eax + 0x4u;  // 0079ADA4 lea ecx, [eax+0x04]
        goto loc_0079ADAB;  // 0079ADA7 jmp 0x0079ADAB
    }
    c.ecx = 0u;  // 0079ADA9 xor ecx, ecx
loc_0079ADAB:
    c.eax = 0xB31CACB4u;  // 0079ADAB mov eax, 0xB31CACB4
    Push(c, c.eax);  // 0079ADB0 push eax
    Push(c, c.ecx);  // 0079ADB1 push ecx
    c.ecx = R32(c.ecx);  // 0079ADB2 mov ecx, [ecx]
    c.eax = c.esp;  // 0079ADB4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0079ADB6 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0079ADBA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079ADC1);  // 0079ADBC call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0079ADC1 add esp, 0x04
    c.eax = c.esp;  // 0079ADC4 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0079ADC6 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0079ADCA mov [eax], esi
    CallAt(c, 0x0019B940, 0x0079ADD1);  // 0079ADCC call 0x0019B940
    c.esp = c.esp + 0x4u;  // 0079ADD1 add esp, 0x04
    c.eax = 0xE2A210CFu;  // 0079ADD4 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0079ADD9 push eax
    Push(c, c.ecx);  // 0079ADDA push ecx
    c.eax = c.esp;  // 0079ADDB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0079ADDD mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0079ADE1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0079ADE8);  // 0079ADE3 call 0x0011E570
    LoadSS(c, 0, R32(0x83EBA8u));  // 0079ADE8 movss xmm0, dword ptr [0x0083EBA8]
    c.esp = c.esp + 0x4u;  // 0079ADF0 add esp, 0x04
    W32(c.esp + 0x10u, c.esp);  // 0079ADF3 mov [esp+0x10], esp
    c.eax = c.esp;  // 0079ADF7 mov eax, esp
    Push(c, c.ecx);  // 0079ADF9 push ecx
    c.ecx = c.esp;  // 0079ADFA mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079ADFC mov [esp+0x14], esp
    Push(c, 0x822C4Cu);  // 0079AE00 push 0x822C4C
    W32(c.eax, c.xmm[0].u[0]);  // 0079AE05 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0079AE0E);  // 0079AE09 call 0x0011EB50
    Push(c, c.ecx);  // 0079AE0E push ecx
    c.ecx = c.esp;  // 0079AE0F mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079AE11 mov [esp+0x14], esp
    Push(c, 0x81093Cu);  // 0079AE15 push 0x81093C
    W32(c.esp + 0x28u, 0x0u);  // 0079AE1A mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x0079AE27);  // 0079AE22 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079AE27 mov edx, [0x009220D8]
    Push(c, c.ecx);  // 0079AE2D push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079AE2E mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079AE34 mov eax, esp
    c.esi = c.esi | 0xFFFFFFFFu;  // 0079AE36 or esi, 0xFFFFFFFF
    W32(c.esp + 0x1Cu, c.esp);  // 0079AE39 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0079AE3D mov [eax], ecx
    W32(c.esp + 0x28u, c.esi);  // 0079AE3F mov [esp+0x28], esi
    CallAt(c, 0x00797F50, 0x0079AE48);  // 0079AE43 call 0x00797F50
    c.esp = c.esp + 0x10u;  // 0079AE48 add esp, 0x10
    Push(c, 0x822C30u);  // 0079AE4B push 0x822C30
    c.ecx = c.esp + 0x8u;  // 0079AE50 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0079AE59);  // 0079AE54 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079AE59 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x914u);  // 0079AE5F mov eax, [edx+0x914]
    Push(c, 0x0u);  // 0079AE65 push 0x00
    Push(c, 0xC569A492u);  // 0079AE67 push 0xC569A492
    c.ecx = c.esp + 0xCu;  // 0079AE6C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0079AE70 push ecx
    Push(c, c.eax);  // 0079AE71 push eax
    W32(c.esp + 0x28u, 0x1u);  // 0079AE72 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x0079AE80);  // 0079AE7A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0079AE80 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0079AE83 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 0079AE87 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0079AE90);  // 0079AE8B call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079AE90 mov edx, [0x009220D8]
    c.eax = 0xC569A492u;  // 0079AE96 mov eax, 0xC569A492
    Push(c, c.eax);  // 0079AE9B push eax
    Push(c, c.ecx);  // 0079AE9C push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079AE9D mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079AEA3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0079AEA5 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0079AEA9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079AEB0);  // 0079AEAB call 0x0011E570
    c.ecx = R32(c.esp + 0x18u);  // 0079AEB0 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 0079AEB4 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 0079AEB7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0079AEBE pop esi
    c.esp = c.esp + 0x18u;  // 0079AEBF add esp, 0x18
    return Ret(c);  // 0079AEC2 ret
}

// Bro_dragons_teeth_15__FirstPillboxDoor (0079C590): calls Scr_HashName ("dragons_teeth_15::FirstPillboxDoor"), the script interface's GScr_GetEntVar, BroLvl_drageeth_GetEntArrayFirst ("pillbox1_door"), the script interface's GScr_ConnectPaths, BroLvl_drageeth_GetEntArrayFirst_CallThread_ent_i_i_KASSPASS ("pillbox1_door"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_dragons_teeth_LineClearItOut
void Bro_dragons_teeth_15__FirstPillboxDoor(X86Context& c) {
    Push(c, c.ecx);  // 0079C590 push ecx
    Push(c, c.esi);  // 0079C591 push esi
    c.eax = c.esp + 0x4u;  // 0079C592 lea eax, [esp+0x04]
    Push(c, 0x822ECCu);  // 0079C596 push 0x822ECC
    Push(c, c.eax);  // 0079C59B push eax
    CallAt(c, 0x0011D890, 0x0079C5A1);  // 0079C59C call 0x0011D890
    c.eax = R32(c.eax);  // 0079C5A1 mov eax, [eax]
    c.ecx = R32(c.esp + 0x14u);  // 0079C5A3 mov ecx, [esp+0x14]
    Push(c, c.eax);  // 0079C5A7 push eax
    Push(c, 0xE2A210CFu);  // 0079C5A8 push 0xE2A210CF
    Push(c, c.ecx);  // 0079C5AD push ecx
    CallAt(c, R32(0x9221C0u), 0x0079C5B4);  // 0079C5AE call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 0079C5B4 add esp, 0x10
    c.ecx = c.esp;  // 0079C5B7 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079C5B9 mov [esp+0x08], esp
    Push(c, 0x822D88u);  // 0079C5BD push 0x822D88
    CallAt(c, 0x0011EB50, 0x0079C5C7);  // 0079C5C2 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0079C5C7 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0079C5CB push edx
    CallAt(c, 0x007942F0, 0x0079C5D1);  // 0079C5CC call 0x007942F0
    c.eax = R32(c.esp + 0xCu);  // 0079C5D1 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0079C5D5 push eax
    CallAt(c, R32(0x922574u), 0x0079C5DC);  // 0079C5D6 call [0x00922574]
    c.esp = c.esp + 0x8u;  // 0079C5DC add esp, 0x08
    W32(c.esp + 0x8u, c.esp);  // 0079C5DF mov [esp+0x08], esp
    c.eax = c.esp;  // 0079C5E3 mov eax, esp
    Push(c, c.ecx);  // 0079C5E5 push ecx
    c.ecx = c.esp;  // 0079C5E6 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079C5E8 mov [esp+0x0C], esp
    Push(c, 0x822D88u);  // 0079C5EC push 0x822D88
    W32(c.eax, 0x1u);  // 0079C5F1 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0079C5FC);  // 0079C5F7 call 0x0011EB50
    CallAt(c, 0x007950B0, 0x0079C601);  // 0079C5FC call 0x007950B0
    c.eax = R32(0x9220D8u);  // 0079C601 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079C606 add esp, 0x08
    if (c.eax != 0) {  // 0079C60B jz 0x0079C612
        c.eax = c.eax + 0x4u;  // 0079C60D add eax, 0x04
        goto loc_0079C614;  // 0079C610 jmp 0x0079C614
    }
    c.eax = 0u;  // 0079C612 xor eax, eax
loc_0079C614:
    c.esi = R32(c.eax);  // 0079C614 mov esi, [eax]
    Push(c, 0xCu);  // 0079C616 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079C61E);  // 0079C618 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079C61E add esp, 0x04
    if (c.eax != 0) {  // 0079C623 jz 0x0079C637
        W32(c.eax, 0x7F5BA0u);  // 0079C625 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x798720u);  // 0079C62B mov dword ptr [eax+0x04], 0x798720
        W32(c.eax + 0x8u, c.esi);  // 0079C632 mov [eax+0x08], esi
        goto loc_0079C639;  // 0079C635 jmp 0x0079C639
    }
    c.eax = 0u;  // 0079C637 xor eax, eax
loc_0079C639:
    Push(c, 0x0u);  // 0079C639 push 0x00
    Push(c, c.eax);  // 0079C63B push eax
    Push(c, c.esi);  // 0079C63C push esi
    Push(c, 0x0u);  // 0079C63D push 0x00
    Push(c, 0x0u);  // 0079C63F push 0x00
    Push(c, 0x0u);  // 0079C641 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079C649);  // 0079C643 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079C649 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079C64E add esp, 0x18
    if (c.eax != 0) {  // 0079C653 jz 0x0079C65A
        c.eax = c.eax + 0x4u;  // 0079C655 add eax, 0x04
        goto loc_0079C65C;  // 0079C658 jmp 0x0079C65C
    }
    c.eax = 0u;  // 0079C65A xor eax, eax
loc_0079C65C:
    c.esi = R32(c.eax);  // 0079C65C mov esi, [eax]
    Push(c, 0xCu);  // 0079C65E push 0x0C
    CallAt(c, R32(0x922928u), 0x0079C666);  // 0079C660 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079C666 add esp, 0x04
    if (c.eax != 0) {  // 0079C66B jz 0x0079C67F
        W32(c.eax, 0x7F5BA0u);  // 0079C66D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79A710u);  // 0079C673 mov dword ptr [eax+0x04], 0x79A710
        W32(c.eax + 0x8u, c.esi);  // 0079C67A mov [eax+0x08], esi
        goto loc_0079C681;  // 0079C67D jmp 0x0079C681
    }
    c.eax = 0u;  // 0079C67F xor eax, eax
loc_0079C681:
    Push(c, 0x0u);  // 0079C681 push 0x00
    Push(c, c.eax);  // 0079C683 push eax
    Push(c, c.esi);  // 0079C684 push esi
    Push(c, 0x0u);  // 0079C685 push 0x00
    Push(c, 0x0u);  // 0079C687 push 0x00
    Push(c, 0x0u);  // 0079C689 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079C691);  // 0079C68B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0079C691 add esp, 0x18
    c.esi = Pop(c);  // 0079C694 pop esi
    c.ecx = Pop(c);  // 0079C695 pop ecx
    return Ret(c);  // 0079C696 ret
}

// BroLvl_dragons_teeth_ObjectivesThrough15 (0079DC00): calls Scr_HashName ("objective_13_complete"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("objective_14_complete"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("objective_14a_complete"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("objective_15a_complete"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("objective_15_complete"), the script interface's Scr_QueueNotify, Scr_StartThreadFunctor1 (notify hash 0x3E800000); threads of BroLvl_dragons_teeth_PillboxDoorsAndChains_2
void BroLvl_dragons_teeth_ObjectivesThrough15(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0079DC00 push ecx
    c.eax = R32(0x9220D8u);  // 0079DC01 mov eax, [0x009220D8]
    ua = c.eax;
    Push(c, c.esi);  // 0079DC08 push esi
    if (ua != 0) {  // 0079DC09 jz 0x0079DC10
        c.esi = c.eax + 0x4u;  // 0079DC0B lea esi, [eax+0x04]
        goto loc_0079DC12;  // 0079DC0E jmp 0x0079DC12
    }
    c.esi = 0u;  // 0079DC10 xor esi, esi
loc_0079DC12:
    c.eax = c.esp + 0x4u;  // 0079DC12 lea eax, [esp+0x04]
    Push(c, 0x82281Cu);  // 0079DC16 push 0x82281C
    Push(c, c.eax);  // 0079DC1B push eax
    CallAt(c, 0x0011D890, 0x0079DC21);  // 0079DC1C call 0x0011D890
    c.ecx = R32(c.eax);  // 0079DC21 mov ecx, [eax]
    c.edx = R32(c.esi);  // 0079DC23 mov edx, [esi]
    Push(c, c.ecx);  // 0079DC25 push ecx
    Push(c, c.edx);  // 0079DC26 push edx
    CallAt(c, R32(0x9221A4u), 0x0079DC2D);  // 0079DC27 call [0x009221A4]
    Push(c, 0x3E800000u);  // 0079DC2D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0079DC37);  // 0079DC32 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 0079DC37 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079DC3C add esp, 0x14
    if (c.eax != 0) {  // 0079DC41 jz 0x0079DC48
        c.esi = c.eax + 0x4u;  // 0079DC43 lea esi, [eax+0x04]
        goto loc_0079DC4A;  // 0079DC46 jmp 0x0079DC4A
    }
    c.esi = 0u;  // 0079DC48 xor esi, esi
loc_0079DC4A:
    c.eax = c.esp + 0x4u;  // 0079DC4A lea eax, [esp+0x04]
    Push(c, 0x823090u);  // 0079DC4E push 0x823090
    Push(c, c.eax);  // 0079DC53 push eax
    CallAt(c, 0x0011D890, 0x0079DC59);  // 0079DC54 call 0x0011D890
    c.ecx = R32(c.eax);  // 0079DC59 mov ecx, [eax]
    c.edx = R32(c.esi);  // 0079DC5B mov edx, [esi]
    Push(c, c.ecx);  // 0079DC5D push ecx
    Push(c, c.edx);  // 0079DC5E push edx
    CallAt(c, R32(0x9221A4u), 0x0079DC65);  // 0079DC5F call [0x009221A4]
    Push(c, 0x3E800000u);  // 0079DC65 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0079DC6F);  // 0079DC6A call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 0079DC6F mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079DC74 add esp, 0x14
    if (c.eax != 0) {  // 0079DC79 jz 0x0079DC80
        c.esi = c.eax + 0x4u;  // 0079DC7B lea esi, [eax+0x04]
        goto loc_0079DC82;  // 0079DC7E jmp 0x0079DC82
    }
    c.esi = 0u;  // 0079DC80 xor esi, esi
loc_0079DC82:
    c.eax = c.esp + 0x4u;  // 0079DC82 lea eax, [esp+0x04]
    Push(c, 0x823078u);  // 0079DC86 push 0x823078
    Push(c, c.eax);  // 0079DC8B push eax
    CallAt(c, 0x0011D890, 0x0079DC91);  // 0079DC8C call 0x0011D890
    c.ecx = R32(c.eax);  // 0079DC91 mov ecx, [eax]
    c.edx = R32(c.esi);  // 0079DC93 mov edx, [esi]
    Push(c, c.ecx);  // 0079DC95 push ecx
    Push(c, c.edx);  // 0079DC96 push edx
    CallAt(c, R32(0x9221A4u), 0x0079DC9D);  // 0079DC97 call [0x009221A4]
    Push(c, 0x3E800000u);  // 0079DC9D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0079DCA7);  // 0079DCA2 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 0079DCA7 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079DCAC add esp, 0x14
    if (c.eax != 0) {  // 0079DCB1 jz 0x0079DCB8
        c.esi = c.eax + 0x4u;  // 0079DCB3 lea esi, [eax+0x04]
        goto loc_0079DCBA;  // 0079DCB6 jmp 0x0079DCBA
    }
    c.esi = 0u;  // 0079DCB8 xor esi, esi
loc_0079DCBA:
    c.eax = c.esp + 0x4u;  // 0079DCBA lea eax, [esp+0x04]
    Push(c, 0x822214u);  // 0079DCBE push 0x822214
    Push(c, c.eax);  // 0079DCC3 push eax
    CallAt(c, 0x0011D890, 0x0079DCC9);  // 0079DCC4 call 0x0011D890
    c.ecx = R32(c.eax);  // 0079DCC9 mov ecx, [eax]
    c.edx = R32(c.esi);  // 0079DCCB mov edx, [esi]
    Push(c, c.ecx);  // 0079DCCD push ecx
    Push(c, c.edx);  // 0079DCCE push edx
    CallAt(c, R32(0x9221A4u), 0x0079DCD5);  // 0079DCCF call [0x009221A4]
    Push(c, 0x3E800000u);  // 0079DCD5 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0079DCDF);  // 0079DCDA call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 0079DCDF mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079DCE4 add esp, 0x14
    if (c.eax != 0) {  // 0079DCE9 jz 0x0079DCF0
        c.esi = c.eax + 0x4u;  // 0079DCEB lea esi, [eax+0x04]
        goto loc_0079DCF2;  // 0079DCEE jmp 0x0079DCF2
    }
    c.esi = 0u;  // 0079DCF0 xor esi, esi
loc_0079DCF2:
    c.eax = c.esp + 0x4u;  // 0079DCF2 lea eax, [esp+0x04]
    Push(c, 0x82222Cu);  // 0079DCF6 push 0x82222C
    Push(c, c.eax);  // 0079DCFB push eax
    CallAt(c, 0x0011D890, 0x0079DD01);  // 0079DCFC call 0x0011D890
    c.ecx = R32(c.eax);  // 0079DD01 mov ecx, [eax]
    c.edx = R32(c.esi);  // 0079DD03 mov edx, [esi]
    Push(c, c.ecx);  // 0079DD05 push ecx
    Push(c, c.edx);  // 0079DD06 push edx
    CallAt(c, R32(0x9221A4u), 0x0079DD0D);  // 0079DD07 call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 0079DD0D mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 0079DD12 add esp, 0x10
    if (c.eax != 0) {  // 0079DD17 jz 0x0079DD1E
        c.eax = c.eax + 0x4u;  // 0079DD19 add eax, 0x04
        goto loc_0079DD20;  // 0079DD1C jmp 0x0079DD20
    }
    c.eax = 0u;  // 0079DD1E xor eax, eax
loc_0079DD20:
    c.eax = R32(c.eax);  // 0079DD20 mov eax, [eax]
    Push(c, c.ecx);  // 0079DD22 push ecx
    c.ecx = c.esp;  // 0079DD23 mov ecx, esp
    Push(c, 0x79B640u);  // 0079DD25 push 0x79B640
    Push(c, 0x0u);  // 0079DD2A push 0x00
    Push(c, 0x0u);  // 0079DD2C push 0x00
    Push(c, 0x0u);  // 0079DD2E push 0x00
    Push(c, 0x0u);  // 0079DD30 push 0x00
    W32(c.ecx, c.eax);  // 0079DD32 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0079DD39);  // 0079DD34 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0079DD39 add esp, 0x18
    c.esi = Pop(c);  // 0079DD3C pop esi
    c.ecx = Pop(c);  // 0079DD3D pop ecx
    return Ret(c);  // 0079DD3E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00791850) { decomp::BroLvl_drageeth_EndOn_QueueNotify_791850(ctx); }
DECOMP_FUNC(00791C10) { decomp::BroLvl_dragons_teeth_SetCharacterModels(ctx); }
DECOMP_FUNC(0079A9E0) { decomp::Bro_dragons_teeth_anim__MoveIntoDragonsTeeth(ctx); }
DECOMP_FUNC(0079AD50) { decomp::BroLvl_dragons_teeth_BridgeLookAt(ctx); }
DECOMP_FUNC(0079C590) { decomp::Bro_dragons_teeth_15__FirstPillboxDoor(ctx); }
DECOMP_FUNC(0079DC00) { decomp::BroLvl_dragons_teeth_ObjectivesThrough15(ctx); }
