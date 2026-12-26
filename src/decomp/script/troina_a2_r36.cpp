// script / TROINA mission section, agent 2 round 36: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_troina_EndOn_GetOrigin (00663A60): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin, the script interface's Ent_GetCenter, the script interface's Scr_Distance, the script interface's Scr_QueueNotify, Scr_Wait (notify hashes 0x92B54205, 0x6CF3741D, 0x3F800000)
void BroLvl_troina_EndOn_GetOrigin(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.eax = R32(0x921F4Cu);  // 00663A60 mov eax, [0x00921F4C]
    c.esp = c.esp - 0x30u;  // 00663A65 sub esp, 0x30
    ua = c.eax;
    Push(c, c.esi);  // 00663A6A push esi
    if (ua != 0) {  // 00663A6B jz 0x00663A72
        c.eax = c.eax + 0x4u;  // 00663A6D add eax, 0x04
        goto loc_00663A74;  // 00663A70 jmp 0x00663A74
    }
    c.eax = 0u;  // 00663A72 xor eax, eax
loc_00663A74:
    c.eax = R32(c.eax);  // 00663A74 mov eax, [eax]
    Push(c, 0x92B54205u);  // 00663A76 push 0x92B54205
    Push(c, c.eax);  // 00663A7B push eax
    CallAt(c, R32(0x922188u), 0x00663A82);  // 00663A7C call [0x00922188]
    c.esi = R32(c.esp + 0x44u);  // 00663A82 mov esi, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 00663A86 add esp, 0x08
    c.esp = c.esp;  // 00663A89 lea esp, [esp]
loc_00663A90:
    c.eax = c.esp + 0x28u;  // 00663A90 lea eax, [esp+0x28]
    Push(c, c.esi);  // 00663A94 push esi
    Push(c, c.eax);  // 00663A95 push eax
    CallAt(c, R32(0x922B20u), 0x00663A9C);  // 00663A96 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00663A9C mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00663A9E movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x18u, c.ecx);  // 00663AA6 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00663AAA mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 00663AAD mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00663AB1 mov eax, [eax+0x08]
    c.edx = R32(0x921F4Cu);  // 00663AB4 mov edx, [0x00921F4C]
    c.ecx = c.esp + 0xCu;  // 00663ABA lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.eax);  // 00663ABE mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x7F8u);  // 00663AC2 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 00663AC8 push ecx
    Push(c, c.eax);  // 00663AC9 push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00663ACA movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00663AD0 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00663AD6 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922524u), 0x00663AE2);  // 00663ADC call [0x00922524]
    c.ecx = R32(c.esp + 0x14u);  // 00663AE2 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 00663AE6 mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x1Cu);  // 00663AEA mov eax, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00663AEE mov [esp+0x2C], ecx
    c.ecx = c.esp + 0x20u;  // 00663AF2 lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.edx);  // 00663AF6 mov [esp+0x30], edx
    Push(c, c.ecx);  // 00663AFA push ecx
    c.edx = c.esp + 0x30u;  // 00663AFB lea edx, [esp+0x30]
    Push(c, c.edx);  // 00663AFF push edx
    W32(c.esp + 0x3Cu, c.eax);  // 00663B00 mov [esp+0x3C], eax
    CallAt(c, R32(0x922268u), 0x00663B0A);  // 00663B04 call [0x00922268]
    x87_push(c, double(F(0x83ED9Cu)));  // 00663B0A fld [0x0083ED9C]
    c.esp = c.esp + 0x18u;  // 00663B10 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00663B13 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00663B15 fstp st0
    if (!(da > db)) goto loc_00663B3A;  // 00663B17 jbe 0x00663B3A
    c.eax = R32(0x921F4Cu);  // 00663B19 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00663B20 jz 0x00663B27
        c.eax = c.eax + 0x4u;  // 00663B22 add eax, 0x04
        goto loc_00663B29;  // 00663B25 jmp 0x00663B29
    }
    c.eax = 0u;  // 00663B27 xor eax, eax
loc_00663B29:
    c.eax = R32(c.eax);  // 00663B29 mov eax, [eax]
    Push(c, 0x6CF3741Du);  // 00663B2B push 0x6CF3741D
    Push(c, c.eax);  // 00663B30 push eax
    CallAt(c, R32(0x9221A4u), 0x00663B37);  // 00663B31 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00663B37 add esp, 0x08
loc_00663B3A:
    Push(c, 0x3F800000u);  // 00663B3A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00663B44);  // 00663B3F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00663B44 add esp, 0x04
    goto loc_00663A90;  // 00663B47 jmp 0x00663A90
}

// BroLvl_troina_EndOn_RandomFloatRange_663BB0 (00663BB0): calls the script interface's Scr_EndOn, the script interface's Scr_RandomFloatRange, BroScr_StartAnimFaceWait, Scr_WaitTill, Scr_Wait; in an SEH frame, its script strings released (the same code as BroLvl_gela_EndOn_RandomFloatRange, 0x005B81D0, of GELA)
void BroLvl_troina_EndOn_RandomFloatRange_663BB0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00663BB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00663BB6 push 0xFFFFFFFF
    Push(c, 0x358BCCu);  // 00663BB8 push 0x358BCC
    Push(c, c.eax);  // 00663BBD push eax
    c.eax = R32(0x921F4Cu);  // 00663BBE mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 00663BC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00663BCA sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 00663BCF push ebx
    Push(c, c.ebp);  // 00663BD0 push ebp
    Push(c, c.esi);  // 00663BD1 push esi
    Push(c, c.edi);  // 00663BD2 push edi
    if (ua != 0) {  // 00663BD3 jz 0x00663BDA
        c.eax = c.eax + 0x4u;  // 00663BD5 add eax, 0x04
        goto loc_00663BDC;  // 00663BD8 jmp 0x00663BDC
    }
    c.eax = 0u;  // 00663BDA xor eax, eax
loc_00663BDC:
    c.eax = R32(c.eax);  // 00663BDC mov eax, [eax]
    Push(c, 0xA2CE57Bu);  // 00663BDE push 0xA2CE57B
    Push(c, c.eax);  // 00663BE3 push eax
    CallAt(c, R32(0x922188u), 0x00663BEA);  // 00663BE4 call [0x00922188]
    c.edi = R32(0x8CA624u);  // 00663BEA mov edi, [0x008CA624]
    c.esi = R32(c.esp + 0x30u);  // 00663BF0 mov esi, [esp+0x30]
    c.ebx = 0x9C57F1F5u;  // 00663BF4 mov ebx, 0x9C57F1F5
    c.esp = c.esp + 0x8u;  // 00663BF9 add esp, 0x08
    c.ebp = c.ebx;  // 00663BFC mov ebp, ebx
    c.edi = c.edi;  // 00663BFE mov edi, edi
loc_00663C00:
    Push(c, 0x3F400000u);  // 00663C00 push 0x3F400000
    Push(c, 0x3E800000u);  // 00663C05 push 0x3E800000
    CallAt(c, R32(0x922238u), 0x00663C10);  // 00663C0A call [0x00922238]
    c.eax = R32(0x922EA4u);  // 00663C10 mov eax, [0x00922EA4]
    c.esp = c.esp + 0x8u;  // 00663C15 add esp, 0x08
    Push(c, c.eax);  // 00663C18 push eax
    Push(c, c.ecx);  // 00663C19 push ecx
    c.ecx = c.esp;  // 00663C1A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00663C1C mov [esp+0x18], esp
    FstpF(c, c.esp + 0x30u);  // 00663C20 fstp [esp+0x30]
    Push(c, 0x922E90u);  // 00663C24 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00663C2E);  // 00663C29 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EB20u));  // 00663C2E movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 00663C36 push ebx
    Push(c, c.ecx);  // 00663C37 push ecx
    W32(c.esp + 0x24u, c.esp);  // 00663C38 mov [esp+0x24], esp
    c.eax = c.esp;  // 00663C3C mov eax, esp
    Push(c, c.ecx);  // 00663C3E push ecx
    c.ecx = c.esp;  // 00663C3F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00663C41 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 00663C45 push 0x922E90
    W32(c.esp + 0x38u, 0x0u);  // 00663C4A mov dword ptr [esp+0x38], 0x00
    W32(c.eax, c.xmm[0].u[0]);  // 00663C52 movss [eax], xmm0
    CallAt(c, 0x0011D5E0, 0x00663C5B);  // 00663C56 call 0x0011D5E0
    Push(c, c.edi);  // 00663C5B push edi
    Push(c, c.ecx);  // 00663C5C push ecx
    c.eax = c.esp;  // 00663C5D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00663C5F mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 00663C63 mov [eax], esi
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00663C65 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x001C7600, 0x00663C72);  // 00663C6D call 0x001C7600
    c.esp = c.esp + 0x1Cu;  // 00663C72 add esp, 0x1C
    Push(c, c.ebp);  // 00663C75 push ebp
    Push(c, c.ecx);  // 00663C76 push ecx
    c.eax = c.esp;  // 00663C77 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00663C79 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00663C7D mov [eax], esi
    CallAt(c, 0x0011E570, 0x00663C84);  // 00663C7F call 0x0011E570
    c.ecx = R32(c.esp + 0x30u);  // 00663C84 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00663C88 push ecx
    CallAt(c, 0x0011E4F0, 0x00663C8E);  // 00663C89 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00663C8E add esp, 0x0C
    goto loc_00663C00;  // 00663C91 jmp 0x00663C00
}

// BroLvl_troina_GetNode_SetGoalPosFromNode_targetname (00665420): calls the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalPosFromNode; sets to 1 the bytes +0x14, +0x14 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_GetNode_SetGoalPosFromNode_targetname(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00665420 push 0xFFFFFFFF
    Push(c, 0x358DE2u);  // 00665422 push 0x358DE2
    c.eax = R32(c.fs_base);  // 00665427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066542D push eax
    W32(c.fs_base, c.esp);  // 0066542E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00665435 sub esp, 0x08
    Push(c, c.esi);  // 00665438 push esi
    Push(c, 0x82DDA8u);  // 00665439 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0066543E lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0x1u);  // 00665442 mov dword ptr [esp+0x18], 0x01
    W32(c.esp + 0x8u, 0x0u);  // 0066544A mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x0011EB50, 0x00665457);  // 00665452 call 0x0011EB50
    Push(c, 0x0u);  // 00665457 push 0x00
    Push(c, 0x0u);  // 00665459 push 0x00
    c.eax = c.esp + 0x10u;  // 0066545B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0066545F push eax
    c.ecx = c.esp + 0x2Cu;  // 00665460 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00665464 push ecx
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 00665465 mov byte ptr [esp+0x24], 0x02
    CallAt(c, R32(0x9221CCu), 0x00665470);  // 0066546A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00665470 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 00665476 jnz 0x0066547A
        c.eax = 0u;  // 00665478 xor eax, eax
    }
    c.ecx = c.esp + 0x8u;  // 0066547A lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, c.eax);  // 0066547E mov [esp+0x04], eax
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00665482 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D640, 0x0066548C);  // 00665487 call 0x0011D640
    c.esi = R32(c.esp + 0x1Cu);  // 0066548C mov esi, [esp+0x1C]
    c.edx = c.esp + 0x4u;  // 00665490 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00665494 push edx
    Push(c, c.esi);  // 00665495 push esi
    CallAt(c, R32(0x922688u), 0x0066549C);  // 00665496 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0066549C add esp, 0x08
    c.eax = 0x32304Cu;  // 0066549F mov eax, 0x32304C
    Push(c, c.eax);  // 006654A4 push eax
    Push(c, c.ecx);  // 006654A5 push ecx
    c.eax = c.esp;  // 006654A6 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006654A8 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006654AC mov [eax], esi
    CallAt(c, 0x0011E570, 0x006654B3);  // 006654AE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006654B3 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006654B6 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 006654BB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006654C4);  // 006654BF call 0x0011EB50
    Push(c, 0x0u);  // 006654C4 push 0x00
    Push(c, 0x0u);  // 006654C6 push 0x00
    c.eax = c.esp + 0x24u;  // 006654C8 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006654CC push eax
    c.ecx = c.esp + 0x30u;  // 006654CD lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006654D1 push ecx
    W8(c.esp + 0x24u, uint8_t(0x3u));  // 006654D2 mov byte ptr [esp+0x24], 0x03
    CallAt(c, R32(0x9221CCu), 0x006654DD);  // 006654D7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006654DD add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 006654E3 jnz 0x006654E7
        c.eax = 0u;  // 006654E5 xor eax, eax
    }
    c.ecx = c.esp + 0x1Cu;  // 006654E7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x4u, c.eax);  // 006654EB mov [esp+0x04], eax
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 006654EF mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D640, 0x006654F9);  // 006654F4 call 0x0011D640
    c.edx = c.esp + 0x4u;  // 006654F9 lea edx, [esp+0x04]
    Push(c, c.edx);  // 006654FD push edx
    Push(c, c.esi);  // 006654FE push esi
    CallAt(c, R32(0x922688u), 0x00665505);  // 006654FF call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00665505 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00665508 lea ecx, [esp+0x20]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0066550C mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00665516);  // 00665511 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00665516 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0066551A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00665527);  // 00665522 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00665527 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0066552B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00665532 pop esi
    c.esp = c.esp + 0x14u;  // 00665533 add esp, 0x14
    return Ret(c);  // 00665536 ret
}

// BroLvl_troina_FindZone_GameApi_SetFloat34AndBump_Troina_LOD0_Characters (006680E0): calls the script interface's GScr_FindZone ("Troina_LOD0_Characters"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_SetModel ("c_kellysic1_lod0"), the script interface's GScr_SetModel ("c_brooksic1_lod0"), the script interface's GScr_SetModel ("c_hawksic1_lod0"); in an SEH frame, its script strings released
void BroLvl_troina_FindZone_GameApi_SetFloat34AndBump_Troina_LOD0_Characters(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006680E0 push 0xFFFFFFFF
    Push(c, 0x35907Au);  // 006680E2 push 0x35907A
    c.eax = R32(c.fs_base);  // 006680E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006680ED push eax
    W32(c.fs_base, c.esp);  // 006680EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006680F5 sub esp, 0x08
    Push(c, c.esi);  // 006680F8 push esi
    Push(c, c.edi);  // 006680F9 push edi
    Push(c, 0x8138FCu);  // 006680FA push 0x8138FC
    c.ecx = c.esp + 0xCu;  // 006680FF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00668108);  // 00668103 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00668108 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0066810C push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 0066810D mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922494u), 0x0066811B);  // 00668115 call [0x00922494]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0066811B or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0066811E add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 00668121 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00668125 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 00668127 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00668130);  // 0066812B call 0x0011D640
    Push(c, 0x0u);  // 00668130 push 0x00
    Push(c, c.esi);  // 00668132 push esi
    CallAt(c, R32(0x9224A4u), 0x00668139);  // 00668133 call [0x009224A4]
    Push(c, c.esi);  // 00668139 push esi
    CallAt(c, 0x0011E780, 0x0066813F);  // 0066813A call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0066813F add esp, 0x0C
    Push(c, 0x8138E8u);  // 00668142 push 0x8138E8
    c.ecx = c.esp + 0xCu;  // 00668147 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00668150);  // 0066814B call 0x0011EB50
    c.ecx = R32(0x921F4Cu);  // 00668150 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x840u);  // 00668156 mov eax, [ecx+0x840]
    Push(c, c.esi);  // 0066815C push esi
    c.edx = c.esp + 0xCu;  // 0066815D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00668161 push edx
    Push(c, c.eax);  // 00668162 push eax
    W32(c.esp + 0x24u, 0x1u);  // 00668163 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922548u), 0x00668171);  // 0066816B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00668171 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00668174 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00668178 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00668181);  // 0066817C call 0x0011D640
    Push(c, 0x80F0FCu);  // 00668181 push 0x80F0FC
    c.ecx = c.esp + 0xCu;  // 00668186 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066818F);  // 0066818A call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0066818F mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x854u);  // 00668194 mov eax, [eax+0x854]
    Push(c, c.esi);  // 0066819A push esi
    c.ecx = c.esp + 0xCu;  // 0066819B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0066819F push ecx
    Push(c, c.eax);  // 006681A0 push eax
    W32(c.esp + 0x24u, 0x2u);  // 006681A1 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922548u), 0x006681AF);  // 006681A9 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006681AF add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006681B2 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 006681B6 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x006681BF);  // 006681BA call 0x0011D640
    Push(c, 0x80F110u);  // 006681BF push 0x80F110
    c.ecx = c.esp + 0x10u;  // 006681C4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006681CD);  // 006681C8 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 006681CD mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 006681D3 mov eax, [edx+0x8E8]
    Push(c, c.esi);  // 006681D9 push esi
    c.ecx = c.esp + 0x10u;  // 006681DA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006681DE push ecx
    Push(c, c.eax);  // 006681DF push eax
    W32(c.esp + 0x24u, 0x3u);  // 006681E0 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x922548u), 0x006681EE);  // 006681E8 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006681EE add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 006681F1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 006681F5 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x006681FE);  // 006681F9 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006681FE mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00668202 pop edi
    c.esi = Pop(c);  // 00668203 pop esi
    W32(c.fs_base, c.ecx);  // 00668204 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0066820B add esp, 0x14
    return Ret(c);  // 0066820E ret
}

// BroLvl_troina_BellRing (00668600): calls the script interface's GScr_GetNode ("targetname", "day_922"), the script interface's ScrPathNode_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_PlaySound ("bell_ring"), Scr_Wait, the script interface's GScr_Delete; sets to 1 the byte +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_BellRing(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00668600 push 0xFFFFFFFF
    Push(c, 0x3590A4u);  // 00668602 push 0x3590A4
    c.eax = R32(c.fs_base);  // 00668607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066860D push eax
    W32(c.fs_base, c.esp);  // 0066860E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00668615 sub esp, 0x24
    Push(c, c.esi);  // 00668618 push esi
    Push(c, 0x82DDA8u);  // 00668619 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0066861E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00668627);  // 00668622 call 0x0011EB50
    Push(c, 0x813CB0u);  // 00668627 push 0x813CB0
    c.ecx = c.esp + 0x8u;  // 0066862C lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, 0x0u);  // 00668630 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x0066863D);  // 00668638 call 0x0011EB50
    Push(c, 0x0u);  // 0066863D push 0x00
    Push(c, 0x0u);  // 0066863F push 0x00
    c.eax = c.esp + 0x10u;  // 00668641 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00668645 push eax
    c.ecx = c.esp + 0x10u;  // 00668646 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0066864A push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0066864B mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221CCu), 0x00668656);  // 00668650 call [0x009221CC]
    c.esi = c.eax;  // 00668656 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00668658 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0066865E jnz 0x00668662
        c.esi = 0u;  // 00668660 xor esi, esi
    }
    c.ecx = c.esp + 0x4u;  // 00668662 lea ecx, [esp+0x04]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00668666 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00668670);  // 0066866B call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00668670 lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00668674 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00668681);  // 0066867C call 0x0011D640
    Push(c, 0x83AB88u);  // 00668681 push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 00668686 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066868F);  // 0066868A call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 0066868F lea edx, [esp+0x1C]
    Push(c, c.esi);  // 00668693 push esi
    Push(c, c.edx);  // 00668694 push edx
    W32(c.esp + 0x38u, 0x2u);  // 00668695 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x922AB8u), 0x006686A3);  // 0066869D call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006686A3 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 006686A5 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 006686A9 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 006686AC mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 006686B0 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006686B3 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006686B5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006686B9 push ecx
    c.edx = c.esp + 0x18u;  // 006686BA lea edx, [esp+0x18]
    Push(c, c.edx);  // 006686BE push edx
    W32(c.esp + 0x2Cu, c.eax);  // 006686BF mov [esp+0x2C], eax
    CallAt(c, R32(0x9222F0u), 0x006686C9);  // 006686C3 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006686C9 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006686CC lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006686D0 mov esi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006686D2 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006686DF);  // 006686DA call 0x0011D640
    Push(c, 0x813CA4u);  // 006686DF push 0x813CA4
    c.ecx = c.esp + 0x10u;  // 006686E4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006686ED);  // 006686E8 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 006686ED mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x7F8u);  // 006686F2 mov eax, [eax+0x7F8]
    Push(c, 0x0u);  // 006686F8 push 0x00
    Push(c, 0x0u);  // 006686FA push 0x00
    Push(c, 0x0u);  // 006686FC push 0x00
    c.ecx = c.esp + 0x18u;  // 006686FE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00668702 push ecx
    Push(c, c.eax);  // 00668703 push eax
    W32(c.esp + 0x44u, 0x3u);  // 00668704 mov dword ptr [esp+0x44], 0x03
    CallAt(c, R32(0x9221DCu), 0x00668712);  // 0066870C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00668712 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00668715 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00668719 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00668726);  // 00668721 call 0x0011D640
    Push(c, 0x40400000u);  // 00668726 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00668730);  // 0066872B call 0x0011E4F0
    Push(c, c.esi);  // 00668730 push esi
    CallAt(c, R32(0x922540u), 0x00668737);  // 00668731 call [0x00922540]
    c.ecx = R32(c.esp + 0x30u);  // 00668737 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 0066873B add esp, 0x08
    c.esi = Pop(c);  // 0066873E pop esi
    W32(c.fs_base, c.ecx);  // 0066873F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 00668746 add esp, 0x30
    return Ret(c);  // 00668749 ret
}

// BroLvl_troina_KickChurchDoor (00668810): calls the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("Door_Kick_wood", "church_door"), the script interface's GScr_PlaySound, the script interface's Ent_RotateYaw, the script interface's GScr_ConnectPaths, ScrWait_NotifyName ("rotatedone") (notify hashes 0xFFFFFFFF, 0x31EEC940, 0x3E800000, 0x42B40000); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_KickChurchDoor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00668810 push 0xFFFFFFFF
    Push(c, 0x3590D0u);  // 00668812 push 0x3590D0
    c.eax = R32(c.fs_base);  // 00668817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066881D push eax
    W32(c.fs_base, c.esp);  // 0066881E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00668825 sub esp, 0x0C
    Push(c, c.esi);  // 00668828 push esi
    Push(c, 0x0u);  // 00668829 push 0x00
    c.ecx = c.esp + 0x8u;  // 0066882B lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x00668834);  // 0066882F call 0x0011D5D0
    c.eax = R32(0x921F4Cu);  // 00668834 mov eax, [0x00921F4C]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x0u);  // 0066883B mov dword ptr [esp+0x18], 0x00
    if (ua != 0) {  // 00668843 jz 0x0066884A
        c.eax = c.eax + 0x4u;  // 00668845 add eax, 0x04
        goto loc_0066884C;  // 00668848 jmp 0x0066884C
    }
    c.eax = 0u;  // 0066884A xor eax, eax
loc_0066884C:
    c.eax = R32(c.eax);  // 0066884C mov eax, [eax]
    Push(c, 0x31EEC940u);  // 0066884E push 0x31EEC940
    Push(c, c.eax);  // 00668853 push eax
    CallAt(c, R32(0x9221A4u), 0x0066885A);  // 00668854 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0066885A add esp, 0x08
    Push(c, 0x7F62BCu);  // 0066885D push 0x7F62BC
    c.ecx = c.esp + 0x8u;  // 00668862 lea ecx, [esp+0x08]
    CallAt(c, 0x0011DD20, 0x0066886B);  // 00668866 call 0x0011DD20
    Push(c, 0x813CB8u);  // 0066886B push 0x813CB8
    c.ecx = c.esp + 0xCu;  // 00668870 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00668879);  // 00668874 call 0x0011EB50
    Push(c, 0x0u);  // 00668879 push 0x00
    Push(c, 0x0u);  // 0066887B push 0x00
    Push(c, 0x0u);  // 0066887D push 0x00
    c.eax = c.esp + 0x14u;  // 0066887F lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00668883 push 0xD786B4C
    Push(c, c.eax);  // 00668888 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00668889 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00668894);  // 0066888E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00668894 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00668897 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0066889B mov esi, eax
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0066889D mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x006688A7);  // 006688A2 call 0x0011D640
    Push(c, 0x0u);  // 006688A7 push 0x00
    Push(c, 0x0u);  // 006688A9 push 0x00
    Push(c, 0x0u);  // 006688AB push 0x00
    c.ecx = c.esp + 0x10u;  // 006688AD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006688B1 push ecx
    Push(c, c.esi);  // 006688B2 push esi
    CallAt(c, R32(0x9221DCu), 0x006688B9);  // 006688B3 call [0x009221DC]
    Push(c, 0x0u);  // 006688B9 push 0x00
    Push(c, 0x0u);  // 006688BB push 0x00
    Push(c, 0x3E800000u);  // 006688BD push 0x3E800000
    Push(c, 0x42B40000u);  // 006688C2 push 0x42B40000
    Push(c, c.esi);  // 006688C7 push esi
    CallAt(c, R32(0x9227B0u), 0x006688CE);  // 006688C8 call [0x009227B0]
    Push(c, c.esi);  // 006688CE push esi
    CallAt(c, R32(0x922574u), 0x006688D5);  // 006688CF call [0x00922574]
    c.esp = c.esp + 0x2Cu;  // 006688D5 add esp, 0x2C
    Push(c, 0x83ABC8u);  // 006688D8 push 0x83ABC8
    Push(c, c.ecx);  // 006688DD push ecx
    c.eax = c.esp;  // 006688DE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006688E0 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 006688E4 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006688EB);  // 006688E6 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006688EB add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006688EE lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006688F2 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006688FF);  // 006688FA call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006688FF mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00668903 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0066890A pop esi
    c.esp = c.esp + 0x18u;  // 0066890B add esp, 0x18
    return Ret(c);  // 0066890E ret
}

// BroLvl_troina_EndOn_QueueNotify (00668F90): calls the script interface's Scr_EndOn, the script interface's Scr_QueueNotify, the script interface's Scr_EndOn, the script interface's GScr_GetTime (2 times), Scr_Wait (2 times) (notify hash 0x3D4CCCCD)
void BroLvl_troina_EndOn_QueueNotify(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00668F90 push esi
    c.esi = R32(c.esp + 0x8u);  // 00668F91 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00668F95 push edi
    Push(c, 0x6730AE8u);  // 00668F96 push 0x6730AE8
    Push(c, c.esi);  // 00668F9B push esi
    CallAt(c, R32(0x922188u), 0x00668FA2);  // 00668F9C call [0x00922188]
    c.edi = R32(c.esp + 0x30u);  // 00668FA2 mov edi, [esp+0x30]
    c.eax = R32(0x922EB4u);  // 00668FA6 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 00668FAB add esp, 0x08
    if (c.edi != c.eax) {  // 00668FB0 jz 0x00668FC5
        Push(c, c.edi);  // 00668FB2 push edi
        Push(c, c.esi);  // 00668FB3 push esi
        CallAt(c, R32(0x9221A4u), 0x00668FBA);  // 00668FB4 call [0x009221A4]
        Push(c, c.edi);  // 00668FBA push edi
        Push(c, c.esi);  // 00668FBB push esi
        CallAt(c, R32(0x922188u), 0x00668FC2);  // 00668FBC call [0x00922188]
        c.esp = c.esp + 0x10u;  // 00668FC2 add esp, 0x10
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 00668FC5 mov ecx, [esp+0x2C]
    LoadSS(c, 0, R32(0x922EACu));  // 00668FC9 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x28u, c.ecx);  // 00668FD1 mov [esp+0x28], ecx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00668FD5 movss xmm1, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00668FDE lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00668FE2 movss [esp+0x0C], xmm0
    if (EvenParity(ua & ub)) {  // 00668FE8 jnp 0x00669020
        W32(c.esp + 0x28u, c.ecx);  // 00668FEA mov [esp+0x28], ecx
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 00668FEE movss xmm0, dword ptr [esp+0x28]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 00668FF4 mulss xmm0, [0x0083EB9C]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00668FFC movss [esp+0x28], xmm0
        CallAt(c, R32(0x9223C4u), 0x00669008);  // 00669002 call [0x009223C4]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 00669008 cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 0066900C addss xmm0, [esp+0x28]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00669012 movss [esp+0x0C], xmm0
        LoadSS(c, 0, R32(0x922EACu));  // 00669018 movss xmm0, dword ptr [0x00922EAC]
    }
    c.ecx = R32(c.esp + 0xCu);  // 00669020 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 00669024 mov [esp+0x0C], ecx
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00669028 movss xmm1, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00669031 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00669080;  // 00669035 jnp 0x00669080
    W32(c.esp + 0xCu, c.ecx);  // 00669037 mov [esp+0x0C], ecx
    goto loc_00669040;  // 0066903B jmp 0x00669040
loc_00669040:
    CallAt(c, R32(0x9223C4u), 0x00669046);  // 00669040 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00669046 movss xmm1, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0066904C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00669053 jbe 0x0066905C
        c.eax = 0x1u;  // 00669055 mov eax, 0x01
        goto loc_0066905E;  // 0066905A jmp 0x0066905E
    }
    c.eax = 0u;  // 0066905C xor eax, eax
loc_0066905E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0066905E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00669069 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0066908F;  // 0066906D jnp 0x0066908F
    Push(c, 0x3D4CCCCDu);  // 0066906F push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00669079);  // 00669074 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00669079 add esp, 0x04
    goto loc_00669040;  // 0066907C jmp 0x00669040
loc_00669080:
    Push(c, 0x3D4CCCCDu);  // 00669080 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0066908A);  // 00669085 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0066908A add esp, 0x04
    goto loc_00669080;  // 0066908D jmp 0x00669080
loc_0066908F:
    c.edi = Pop(c);  // 0066908F pop edi
    c.esi = Pop(c);  // 00669090 pop esi
    return Ret(c);  // 00669091 ret
}

// BroLvl_troina_GetTagOrigin_PhysicsLaunch_Bip01_Neck (006694F0): calls the script interface's GScr_GetTagOrigin ("Bip01 Neck"), the script interface's GScr_PhysicsLaunch, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage; in an SEH frame, its script strings released
void BroLvl_troina_GetTagOrigin_PhysicsLaunch_Bip01_Neck(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006694F0 push 0xFFFFFFFF
    Push(c, 0x359180u);  // 006694F2 push 0x359180
    c.eax = R32(c.fs_base);  // 006694F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006694FD push eax
    W32(c.fs_base, c.esp);  // 006694FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00669505 sub esp, 0x34
    LoadSS(c, 0, R32(0x922EB8u));  // 00669508 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 00669510 push esi
    Push(c, 0x7F645Cu);  // 00669511 push 0x7F645C
    c.ecx = c.esp + 0x8u;  // 00669516 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0066951A movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00669520 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00669526 movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x00669531);  // 0066952C call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00669531 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x48u);  // 00669539 mov esi, [esp+0x48]
    Push(c, c.eax);  // 0066953D push eax
    c.eax = c.esp + 0xCu;  // 0066953E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00669542 push eax
    Push(c, c.esi);  // 00669543 push esi
    W32(c.esp + 0x4Cu, 0x0u);  // 00669544 mov dword ptr [esp+0x4C], 0x00
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0066954C movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00669552 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00669558 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00669564);  // 0066955E call [0x0092261C]
    c.ecx = R32(c.esp + 0x14u);  // 00669564 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 00669568 mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x1Cu);  // 0066956C mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.ecx);  // 00669570 mov [esp+0x20], ecx
    c.esp = c.esp + 0xCu;  // 00669574 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00669577 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0066957B mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 0066957F mov [esp+0x1C], eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00669583 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00669590);  // 0066958B call 0x0011D640
    c.ecx = R32(c.esp + 0x58u);  // 00669590 mov ecx, [esp+0x58]
    Push(c, 0x0u);  // 00669594 push 0x00
    Push(c, c.ecx);  // 00669596 push ecx
    c.edx = c.esp + 0x54u;  // 00669597 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0066959B push edx
    c.eax = c.esp + 0x20u;  // 0066959C lea eax, [esp+0x20]
    Push(c, c.eax);  // 006695A0 push eax
    Push(c, c.esi);  // 006695A1 push esi
    CallAt(c, R32(0x9228DCu), 0x006695A8);  // 006695A2 call [0x009228DC]
    Push(c, 0x3DCCCCCDu);  // 006695A8 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006695B2);  // 006695AD call 0x0011E4F0
    c.ecx = c.esp + 0x44u;  // 006695B2 lea ecx, [esp+0x44]
    Push(c, c.esi);  // 006695B6 push esi
    Push(c, c.ecx);  // 006695B7 push ecx
    CallAt(c, R32(0x922B20u), 0x006695BE);  // 006695B8 call [0x00922B20]
    c.edx = R32(c.eax);  // 006695BE mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 006695C0 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 006695C4 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 006695C7 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 006695CB mov edx, [eax+0x08]
    Push(c, c.esi);  // 006695CE push esi
    W32(c.esp + 0x4Cu, c.edx);  // 006695CF mov [esp+0x4C], edx
    CallAt(c, R32(0x922B90u), 0x006695D9);  // 006695D3 call [0x00922B90]
    c.esp = c.esp + 0x24u;  // 006695D9 add esp, 0x24
    c.ecx = c.esp + 0x20u;  // 006695DC lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006695E0 push ecx
    c.eax = c.eax + 0x32u;  // 006695E1 add eax, 0x32
    Push(c, c.ecx);  // 006695E4 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006695E5 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 006695E9 movss [esp], xmm0
    Push(c, c.esi);  // 006695EE push esi
    CallAt(c, R32(0x922558u), 0x006695F5);  // 006695EF call [0x00922558]
    c.ecx = R32(c.esp + 0x44u);  // 006695F5 mov ecx, [esp+0x44]
    c.esp = c.esp + 0xCu;  // 006695F9 add esp, 0x0C
    c.esi = Pop(c);  // 006695FC pop esi
    W32(c.fs_base, c.ecx);  // 006695FD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x40u;  // 00669604 add esp, 0x40
    return Ret(c);  // 00669607 ret
}

// BroLvl_troina_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_675180 (00675180): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free; sets to 1 the bytes +0x28, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270, 0x0062F710, of PIANLUPO)
void BroLvl_troina_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_675180(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00675180 push 0xFFFFFFFF
    Push(c, 0x359E56u);  // 00675182 push 0x359E56
    c.eax = R32(c.fs_base);  // 00675187 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067518D push eax
    W32(c.fs_base, c.esp);  // 0067518E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00675195 sub esp, 0x0C
    Push(c, c.ebx);  // 00675198 push ebx
    Push(c, c.esi);  // 00675199 push esi
    Push(c, c.edi);  // 0067519A push edi
    c.ebx = 0u;  // 0067519B xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 0067519D mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006751A1 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006751A5 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006751A9 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 006751AD push 0x04
    Push(c, 0x1u);  // 006751AF push 0x01
    c.ecx = c.esp + 0x14u;  // 006751B1 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 006751B5 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x006751BF);  // 006751BA call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 006751BF mov esi, [esp+0x28]
    c.edx = R32(c.esp + 0x34u);  // 006751C3 mov edx, [esp+0x34]
    c.edi = R32(c.esp + 0xCu);  // 006751C7 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 006751CB push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006751CC mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 006751D0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006751D2 mov [esp+0x2C], esp
    Push(c, c.edx);  // 006751D6 push edx
    Push(c, c.ecx);  // 006751D7 push ecx
    W32(c.edi, c.esi);  // 006751D8 mov [edi], esi
    W32(c.eax, c.ecx);  // 006751DA mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 006751DC lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006751E0 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006751E2 mov [esp+0x34], esp
    Push(c, c.eax);  // 006751E6 push eax
    CallAt(c, 0x0011D5E0, 0x006751EC);  // 006751E7 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006751EC mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006751F0 push ecx
    c.esp = c.esp - 0xCu;  // 006751F1 sub esp, 0x0C
    c.ecx = c.esp;  // 006751F4 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006751F6 lea edx, [esp+0x28]
    W32(c.esp + 0x54u, c.esp);  // 006751FA mov [esp+0x54], esp
    Push(c, c.edx);  // 006751FE push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006751FF mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 00675204 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00675206 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00675209 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00675211);  // 0067520C call 0x0045C270
    Push(c, c.ecx);  // 00675211 push ecx
    c.eax = c.esp;  // 00675212 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00675214 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00675218 mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0067521A mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CE40, 0x00675224);  // 0067521F call 0x0016CE40
    Push(c, c.edi);  // 00675224 push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00675225 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x0067522E);  // 00675229 call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 0067522E add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 00675231 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00675235 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00675242);  // 0067523D call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00675242 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00675246 pop edi
    c.esi = Pop(c);  // 00675247 pop esi
    W32(c.fs_base, c.ecx);  // 00675248 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067524F pop ebx
    c.esp = c.esp + 0x18u;  // 00675250 add esp, 0x18
    return Ret(c);  // 00675253 ret
}

// BroLvl_troina_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_675260 (00675260): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free; sets to 1 the bytes +0x28, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270, 0x004735D0, of ORAN)
void BroLvl_troina_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_675260(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00675260 push 0xFFFFFFFF
    Push(c, 0x359E78u);  // 00675262 push 0x359E78
    c.eax = R32(c.fs_base);  // 00675267 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067526D push eax
    W32(c.fs_base, c.esp);  // 0067526E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00675275 sub esp, 0x0C
    Push(c, c.ebx);  // 00675278 push ebx
    Push(c, c.esi);  // 00675279 push esi
    Push(c, c.edi);  // 0067527A push edi
    c.ebx = 0u;  // 0067527B xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 0067527D mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00675281 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00675285 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00675289 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 0067528D push 0x04
    Push(c, 0x1u);  // 0067528F push 0x01
    c.ecx = c.esp + 0x14u;  // 00675291 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00675295 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x0067529F);  // 0067529A call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 0067529F mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0xCu);  // 006752A3 mov edi, [esp+0x0C]
    c.edx = R32(c.esp + 0x34u);  // 006752A7 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 006752AB push ecx
    c.eax = c.esp;  // 006752AC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006752AE mov [esp+0x2C], esp
    W32(c.edi, c.esi);  // 006752B2 mov [edi], esi
    c.ecx = R32(0x922E84u);  // 006752B4 mov ecx, [0x00922E84]
    Push(c, c.edx);  // 006752BA push edx
    Push(c, c.ecx);  // 006752BB push ecx
    W32(c.eax, c.ecx);  // 006752BC mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 006752BE lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006752C2 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006752C4 mov [esp+0x34], esp
    Push(c, c.eax);  // 006752C8 push eax
    CallAt(c, 0x0011D5E0, 0x006752CE);  // 006752C9 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006752CE mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006752D2 push ecx
    c.esp = c.esp - 0xCu;  // 006752D3 sub esp, 0x0C
    c.ecx = c.esp;  // 006752D6 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006752D8 lea edx, [esp+0x28]
    W32(c.esp + 0x50u, c.esp);  // 006752DC mov [esp+0x50], esp
    Push(c, c.edx);  // 006752E0 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006752E1 mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 006752E6 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006752E8 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006752EB mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006752F3);  // 006752EE call 0x0045C270
    Push(c, c.ecx);  // 006752F3 push ecx
    c.eax = c.esp;  // 006752F4 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006752F6 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006752FA mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006752FC mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CE40, 0x00675306);  // 00675301 call 0x0016CE40
    Push(c, c.edi);  // 00675306 push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00675307 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x00675310);  // 0067530B call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 00675310 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 00675313 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00675317 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00675324);  // 0067531F call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00675324 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00675328 pop edi
    c.esi = Pop(c);  // 00675329 pop esi
    W32(c.fs_base, c.ecx);  // 0067532A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00675331 pop ebx
    c.esp = c.esp + 0x18u;  // 00675332 add esp, 0x18
    return Ret(c);  // 00675335 ret
}

// BroLvl_troina_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_675340 (00675340): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReachEnt, Scr_Free; sets to 1 the bytes +0x28, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_4736B0, 0x004736B0, of ORAN)
void BroLvl_troina_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_675340(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00675340 push 0xFFFFFFFF
    Push(c, 0x359E9Au);  // 00675342 push 0x359E9A
    c.eax = R32(c.fs_base);  // 00675347 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067534D push eax
    W32(c.fs_base, c.esp);  // 0067534E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00675355 sub esp, 0x0C
    Push(c, c.ebx);  // 00675358 push ebx
    Push(c, c.esi);  // 00675359 push esi
    Push(c, c.edi);  // 0067535A push edi
    c.ebx = 0u;  // 0067535B xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 0067535D mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00675361 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00675365 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00675369 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 0067536D push 0x04
    Push(c, 0x1u);  // 0067536F push 0x01
    c.ecx = c.esp + 0x14u;  // 00675371 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00675375 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x0067537F);  // 0067537A call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 0067537F mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0xCu);  // 00675383 mov edi, [esp+0x0C]
    c.edx = R32(c.esp + 0x34u);  // 00675387 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0067538B push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0067538C mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 00675390 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00675392 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00675396 push ecx
    W32(c.edi, c.esi);  // 00675397 mov [edi], esi
    W32(c.eax, c.ecx);  // 00675399 mov [eax], ecx
    c.eax = c.esp;  // 0067539B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067539D mov [esp+0x30], esp
    Push(c, c.ecx);  // 006753A1 push ecx
    W32(c.eax, c.edx);  // 006753A2 mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 006753A4 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006753A8 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006753AA mov [esp+0x34], esp
    Push(c, c.eax);  // 006753AE push eax
    CallAt(c, 0x0011D5E0, 0x006753B4);  // 006753AF call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006753B4 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006753B8 push ecx
    c.esp = c.esp - 0xCu;  // 006753B9 sub esp, 0x0C
    c.ecx = c.esp;  // 006753BC mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006753BE lea edx, [esp+0x28]
    W32(c.esp + 0x54u, c.esp);  // 006753C2 mov [esp+0x54], esp
    Push(c, c.edx);  // 006753C6 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006753C7 mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 006753CC mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006753CE mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006753D1 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006753D9);  // 006753D4 call 0x0045C270
    Push(c, c.ecx);  // 006753D9 push ecx
    c.eax = c.esp;  // 006753DA mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006753DC mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006753E0 mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006753E2 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CF80, 0x006753EC);  // 006753E7 call 0x0016CF80
    Push(c, c.edi);  // 006753EC push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006753ED mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x006753F6);  // 006753F1 call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 006753F6 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 006753F9 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006753FD mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067540A);  // 00675405 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0067540A mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0067540E pop edi
    c.esi = Pop(c);  // 0067540F pop esi
    W32(c.fs_base, c.ecx);  // 00675410 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00675417 pop ebx
    c.esp = c.esp + 0x18u;  // 00675418 add esp, 0x18
    return Ret(c);  // 0067541B ret
}

// BroLvl_troina_StartThreadFunctor1_Wait (00679940): calls Scr_StartThreadFunctor1, Scr_Wait, ScrField_5E241A2A_IsDefined_TROINA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, BroLvl_troina_SetupScriptedActor
void BroLvl_troina_StartThreadFunctor1_Wait(X86Context& c) {
    Push(c, c.ebx);  // 00679940 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00679941 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 00679945 push esi
    Push(c, c.edi);  // 00679946 push edi
    Push(c, c.ecx);  // 00679947 push ecx
    c.eax = c.esp;  // 00679948 mov eax, esp
    Push(c, 0x66DA60u);  // 0067994A push 0x66DA60
    Push(c, 0x0u);  // 0067994F push 0x00
    Push(c, 0x0u);  // 00679951 push 0x00
    Push(c, 0x0u);  // 00679953 push 0x00
    Push(c, 0x0u);  // 00679955 push 0x00
    W32(c.eax, c.ebx);  // 00679957 mov [eax], ebx
    CallAt(c, 0x0011A910, 0x0067995E);  // 00679959 call 0x0011A910
    Push(c, 0x3DCCCCCDu);  // 0067995E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00679968);  // 00679963 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 00679968 add esp, 0x18
    c.eax = c.esp;  // 0067996B mov eax, esp
    c.esi = c.esp + 0x14u;  // 0067996D lea esi, [esp+0x14]
    W32(c.eax, c.ebx);  // 00679971 mov [eax], ebx
    CallAt(c, 0x00675A80, 0x00679978);  // 00679973 call 0x00675A80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00679978 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0067997A add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_006799FC;  // 0067997F jz 0x006799FC
    c.esi = 0u;  // 00679981 xor esi, esi
loc_00679983:
    Push(c, c.ebx);  // 00679983 push ebx
    CallAt(c, 0x0011DB20, 0x00679989);  // 00679984 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00679989 add esp, 0x04
    if (c.eax == 0) {  // 0067998E jnz 0x00679995
        c.eax = 0x922E94u;  // 00679990 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 00679995 push 0x5E241A2A
    c.ecx = c.eax;  // 0067999A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006799A1);  // 0067999C call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 006799A1 mov eax, [eax+0x08]
    c.ecx = 0u;  // 006799A4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006799A8 setl cl
    c.eax = c.ecx;  // 006799AB mov eax, ecx
    if (c.eax == 0) goto loc_006799FC;  // 006799AF jz 0x006799FC
    Push(c, c.ebx);  // 006799B1 push ebx
    CallAt(c, 0x0011DB20, 0x006799B7);  // 006799B2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006799B7 add esp, 0x04
    if (c.eax == 0) {  // 006799BC jnz 0x006799C3
        c.eax = 0x922E94u;  // 006799BE mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006799C3 push 0x5E241A2A
    c.ecx = c.eax;  // 006799C8 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006799CF);  // 006799CA call 0x0045CD50
    c.edi = c.eax;  // 006799CF mov edi, eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 006799D4 jb 0x006799E5
        c.eax = c.esi + 0x1u;  // 006799D6 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006799D9 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006799DC push ecx
        Push(c, c.eax);  // 006799DD push eax
        c.ecx = c.edi;  // 006799DE mov ecx, edi
        CallAt(c, 0x00015A90, 0x006799E5);  // 006799E0 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 006799E5 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 006799E7 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 006799EA mov eax, [eax]
    Push(c, c.ecx);  // 006799EC push ecx
    c.ecx = c.esp;  // 006799ED mov ecx, esp
    W32(c.ecx, c.eax);  // 006799EF mov [ecx], eax
    CallAt(c, 0x0066D810, 0x006799F6);  // 006799F1 call 0x0066D810
    c.esp = c.esp + 0x4u;  // 006799F6 add esp, 0x04
    c.esi = c.esi + 1u;  // 006799F9 inc esi
    goto loc_00679983;  // 006799FA jmp 0x00679983
loc_006799FC:
    c.edi = Pop(c);  // 006799FC pop edi
    c.esi = Pop(c);  // 006799FD pop esi
    c.ebx = Pop(c);  // 006799FE pop ebx
    return Ret(c);  // 006799FF ret
}

// BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_67A670 (0067A670): calls Scr_GetEntArray, PtrVector_Assign_PROLOGUE_45C270, BroLvl_troina_CountAliveSentients, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0x3F800000); sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_67A670(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0067A670 push 0xFFFFFFFF
    Push(c, 0x35A39Bu);  // 0067A672 push 0x35A39B
    c.eax = R32(c.fs_base);  // 0067A677 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067A67D push eax
    W32(c.fs_base, c.esp);  // 0067A67E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0067A685 sub esp, 0x14
    Push(c, c.ebx);  // 0067A688 push ebx
    Push(c, c.esi);  // 0067A689 push esi
    c.ebx = 0u;  // 0067A68A xor ebx, ebx
    W32(c.esp + 0x24u, c.ebx);  // 0067A68C mov [esp+0x24], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0067A690 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0067A694 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0067A698 mov [esp+0x18], ebx
    Push(c, c.ebx);  // 0067A69C push ebx
    c.ecx = c.esp + 0x14u;  // 0067A69D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0067A6A1 push ecx
    c.eax = 0x2D36ED4Eu;  // 0067A6A2 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067A6A7 push eax
    c.edx = c.esp + 0x3Cu;  // 0067A6A8 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0067A6AC push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0067A6AD mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x0067A6B7);  // 0067A6B2 call 0x0011F5D0
    c.eax = R32(c.esp + 0x24u);  // 0067A6B7 mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0067A6BB add esp, 0x10
    if (c.eax == c.ebx) goto loc_0067A70C;  // 0067A6C0 jz 0x0067A70C
    c.esi = R32(c.esp + 0x34u);  // 0067A6C2 mov esi, [esp+0x34]
loc_0067A6C6:
    c.esp = c.esp - 0xCu;  // 0067A6C6 sub esp, 0x0C
    c.ecx = c.esp;  // 0067A6C9 mov ecx, esp
    c.eax = c.esp + 0x1Cu;  // 0067A6CB lea eax, [esp+0x1C]
    W32(c.esp + 0x14u, c.esp);  // 0067A6CF mov [esp+0x14], esp
    Push(c, c.eax);  // 0067A6D3 push eax
    W32(c.ecx, c.ebx);  // 0067A6D4 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0067A6D6 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0067A6D9 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0067A6E1);  // 0067A6DC call 0x0045C270
    c.ecx = c.esp + 0x18u;  // 0067A6E1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0067A6E5 push ecx
    CallAt(c, 0x00675620, 0x0067A6EB);  // 0067A6E6 call 0x00675620
    c.eax = R32(c.eax);  // 0067A6EB mov eax, [eax]
    c.edx = 0u;  // 0067A6ED xor edx, edx
    c.esp = c.esp + 0x10u;  // 0067A6EF add esp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 0067A6F4 setl dl
    c.eax = c.edx;  // 0067A6F7 mov eax, edx
    if (c.eax != c.ebx) goto loc_0067A70C;  // 0067A6FB jnz 0x0067A70C
    Push(c, 0x3F800000u);  // 0067A6FD push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0067A707);  // 0067A702 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0067A707 add esp, 0x04
    goto loc_0067A6C6;  // 0067A70A jmp 0x0067A6C6
loc_0067A70C:
    c.eax = R32(0x921F4Cu);  // 0067A70C mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 0067A713 jz 0x0067A71A
        c.eax = c.eax + 0x4u;  // 0067A715 add eax, 0x04
        goto loc_0067A71C;  // 0067A718 jmp 0x0067A71C
    }
    c.eax = 0u;  // 0067A71A xor eax, eax
loc_0067A71C:
    c.ecx = R32(c.esp + 0x38u);  // 0067A71C mov ecx, [esp+0x38]
    c.eax = R32(c.eax);  // 0067A720 mov eax, [eax]
    Push(c, c.ecx);  // 0067A722 push ecx
    Push(c, c.eax);  // 0067A723 push eax
    CallAt(c, R32(0x9221A4u), 0x0067A72A);  // 0067A724 call [0x009221A4]
    c.eax = R32(c.esp + 0x18u);  // 0067A72A mov eax, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 0067A72E add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0067A733 mov byte ptr [esp+0x24], bl
    if (ua != ub) {  // 0067A737 jz 0x0067A742
        Push(c, c.eax);  // 0067A739 push eax
        CallAt(c, 0x002F5E10, 0x0067A73F);  // 0067A73A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067A73F add esp, 0x04
    }
    c.ecx = c.esp + 0x30u;  // 0067A742 lea ecx, [esp+0x30]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0067A746 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067A753);  // 0067A74E call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0067A753 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 0067A757 pop esi
    W32(c.fs_base, c.ecx);  // 0067A758 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067A75F pop ebx
    c.esp = c.esp + 0x20u;  // 0067A760 add esp, 0x20
    return Ret(c);  // 0067A763 ret
}

// BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270 (0067A770): calls Scr_GetEntArray, PtrVector_Assign_PROLOGUE_45C270, BroLvl_troina_CountAliveSentients, Scr_Wait, Scr_Free; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0067A770 push 0xFFFFFFFF
    Push(c, 0x35A3B5u);  // 0067A772 push 0x35A3B5
    c.eax = R32(c.fs_base);  // 0067A777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067A77D push eax
    W32(c.fs_base, c.esp);  // 0067A77E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0067A785 sub esp, 0x14
    Push(c, c.ebx);  // 0067A788 push ebx
    Push(c, c.esi);  // 0067A789 push esi
    c.ebx = 0u;  // 0067A78A xor ebx, ebx
    W32(c.esp + 0x24u, c.ebx);  // 0067A78C mov [esp+0x24], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0067A790 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0067A794 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0067A798 mov [esp+0x18], ebx
    Push(c, c.ebx);  // 0067A79C push ebx
    c.ecx = c.esp + 0x14u;  // 0067A79D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0067A7A1 push ecx
    c.eax = 0x2D36ED4Eu;  // 0067A7A2 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067A7A7 push eax
    c.edx = c.esp + 0x3Cu;  // 0067A7A8 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0067A7AC push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0067A7AD mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x0067A7B7);  // 0067A7B2 call 0x0011F5D0
    c.eax = R32(c.esp + 0x24u);  // 0067A7B7 mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0067A7BB add esp, 0x10
    if (c.eax == c.ebx) goto loc_0067A80C;  // 0067A7C0 jz 0x0067A80C
    c.esi = R32(c.esp + 0x34u);  // 0067A7C2 mov esi, [esp+0x34]
loc_0067A7C6:
    c.esp = c.esp - 0xCu;  // 0067A7C6 sub esp, 0x0C
    c.ecx = c.esp;  // 0067A7C9 mov ecx, esp
    c.eax = c.esp + 0x1Cu;  // 0067A7CB lea eax, [esp+0x1C]
    W32(c.esp + 0x14u, c.esp);  // 0067A7CF mov [esp+0x14], esp
    Push(c, c.eax);  // 0067A7D3 push eax
    W32(c.ecx, c.ebx);  // 0067A7D4 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0067A7D6 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0067A7D9 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0067A7E1);  // 0067A7DC call 0x0045C270
    c.ecx = c.esp + 0x18u;  // 0067A7E1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0067A7E5 push ecx
    CallAt(c, 0x00675620, 0x0067A7EB);  // 0067A7E6 call 0x00675620
    c.eax = R32(c.eax);  // 0067A7EB mov eax, [eax]
    c.edx = 0u;  // 0067A7ED xor edx, edx
    c.esp = c.esp + 0x10u;  // 0067A7EF add esp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 0067A7F4 setl dl
    c.eax = c.edx;  // 0067A7F7 mov eax, edx
    if (c.eax != c.ebx) goto loc_0067A80C;  // 0067A7FB jnz 0x0067A80C
    Push(c, 0x3F800000u);  // 0067A7FD push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0067A807);  // 0067A802 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0067A807 add esp, 0x04
    goto loc_0067A7C6;  // 0067A80A jmp 0x0067A7C6
loc_0067A80C:
    c.eax = R32(c.esp + 0x10u);  // 0067A80C mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0067A812 mov byte ptr [esp+0x24], bl
    if (ua != ub) {  // 0067A816 jz 0x0067A821
        Push(c, c.eax);  // 0067A818 push eax
        CallAt(c, 0x002F5E10, 0x0067A81E);  // 0067A819 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067A81E add esp, 0x04
    }
    c.ecx = c.esp + 0x30u;  // 0067A821 lea ecx, [esp+0x30]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0067A825 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067A832);  // 0067A82D call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0067A832 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 0067A836 pop esi
    W32(c.fs_base, c.ecx);  // 0067A837 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067A83E pop ebx
    c.esp = c.esp + 0x20u;  // 0067A83F add esp, 0x20
    return Ret(c);  // 0067A842 ret
}

// BroLvl_troina_QueueNotify_Wait_CheckPoint_1 (0067A850): calls the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_Unlink, 0x6644D0, 0x676600, the script interface's GScr_SaveCheckpoint ("CheckPoint_1") (notify hashes 0xFFFFFFFF, 0xBD492B57, 0x3DCCCCCD); in an SEH frame, its script strings released
void BroLvl_troina_QueueNotify_Wait_CheckPoint_1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0067A850 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0067A856 push 0xFFFFFFFF
    Push(c, 0x35A3C7u);  // 0067A858 push 0x35A3C7
    Push(c, c.eax);  // 0067A85D push eax
    c.eax = R32(0x921F4Cu);  // 0067A85E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 0067A863 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0067A86A sub esp, 0x08
    if (c.eax != 0) {  // 0067A86F jz 0x0067A876
        c.eax = c.eax + 0x4u;  // 0067A871 add eax, 0x04
        goto loc_0067A878;  // 0067A874 jmp 0x0067A878
    }
    c.eax = 0u;  // 0067A876 xor eax, eax
loc_0067A878:
    c.eax = R32(c.eax);  // 0067A878 mov eax, [eax]
    Push(c, 0xBD492B57u);  // 0067A87A push 0xBD492B57
    Push(c, c.eax);  // 0067A87F push eax
    CallAt(c, R32(0x9221A4u), 0x0067A886);  // 0067A880 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 0067A886 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0067A890);  // 0067A88B call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067A890 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x7F8u);  // 0067A895 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 0067A89B push eax
    CallAt(c, R32(0x92250Cu), 0x0067A8A2);  // 0067A89C call [0x0092250C]
    c.eax = R32(0x921F4Cu);  // 0067A8A2 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067A8A7 add esp, 0x10
    if (c.eax != 0) {  // 0067A8AC jz 0x0067A8B3
        c.ecx = c.eax + 0x4u;  // 0067A8AE lea ecx, [eax+0x04]
        goto loc_0067A8B5;  // 0067A8B1 jmp 0x0067A8B5
    }
    c.ecx = 0u;  // 0067A8B3 xor ecx, ecx
loc_0067A8B5:
    Push(c, c.ecx);  // 0067A8B5 push ecx
    c.ecx = R32(c.ecx);  // 0067A8B6 mov ecx, [ecx]
    c.eax = c.esp;  // 0067A8B8 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0067A8BA mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0067A8BE mov [eax], ecx
    CallAt(c, 0x006644D0, 0x0067A8C5);  // 0067A8C0 call 0x006644D0
    c.eax = R32(0x921F4Cu);  // 0067A8C5 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067A8CA add esp, 0x04
    if (c.eax != 0) {  // 0067A8CF jz 0x0067A8D6
        c.ecx = c.eax + 0x4u;  // 0067A8D1 lea ecx, [eax+0x04]
        goto loc_0067A8D8;  // 0067A8D4 jmp 0x0067A8D8
    }
    c.ecx = 0u;  // 0067A8D6 xor ecx, ecx
loc_0067A8D8:
    c.edx = R32(c.ecx);  // 0067A8D8 mov edx, [ecx]
    Push(c, c.ecx);  // 0067A8DA push ecx
    c.eax = c.esp;  // 0067A8DB mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0067A8DD mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 0067A8E1 mov [eax], edx
    CallAt(c, 0x00676600, 0x0067A8E8);  // 0067A8E3 call 0x00676600
    c.esp = c.esp + 0x4u;  // 0067A8E8 add esp, 0x04
    Push(c, 0x814AE4u);  // 0067A8EB push 0x814AE4
    c.ecx = c.esp + 0x4u;  // 0067A8F0 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0067A8F9);  // 0067A8F4 call 0x0011EB50
    c.eax = R32(c.esp);  // 0067A8F9 mov eax, [esp]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 0067A8FE mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0067A906 jz 0x0067A90D
        c.eax = c.eax + 0x6u;  // 0067A908 add eax, 0x06
        goto loc_0067A90F;  // 0067A90B jmp 0x0067A90F
    }
    c.eax = 0u;  // 0067A90D xor eax, eax
loc_0067A90F:
    Push(c, c.eax);  // 0067A90F push eax
    CallAt(c, R32(0x922320u), 0x0067A916);  // 0067A910 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0067A916 add esp, 0x04
    c.ecx = c.esp;  // 0067A919 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0067A91C mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067A929);  // 0067A924 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0067A929 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0067A92D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0067A934 add esp, 0x14
    return Ret(c);  // 0067A937 ret
}

// BroLvl_troina_GetVehicleNode_Vehicle_AttachPath_targetname (0067CCA0): calls the script interface's GScr_GetVehicleNode ("targetname", "event1_shermans_path_c"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_Vehicle_SetSpeed, Scr_WaitTill, 0x67A850; sets to 1 the byte +0x28 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_GetVehicleNode_Vehicle_AttachPath_targetname(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0067CCA0 push 0xFFFFFFFF
    Push(c, 0x35A697u);  // 0067CCA2 push 0x35A697
    c.eax = R32(c.fs_base);  // 0067CCA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067CCAD push eax
    W32(c.fs_base, c.esp);  // 0067CCAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0067CCB5 sub esp, 0x0C
    Push(c, c.esi);  // 0067CCB8 push esi
    Push(c, 0x82DDA8u);  // 0067CCB9 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0067CCBE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0067CCC7);  // 0067CCC2 call 0x0011EB50
    Push(c, 0x814DC8u);  // 0067CCC7 push 0x814DC8
    c.ecx = c.esp + 0x8u;  // 0067CCCC lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0x0u);  // 0067CCD0 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x0067CCDD);  // 0067CCD8 call 0x0011EB50
    Push(c, 0x0u);  // 0067CCDD push 0x00
    Push(c, 0x0u);  // 0067CCDF push 0x00
    c.eax = c.esp + 0x10u;  // 0067CCE1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0067CCE5 push eax
    c.ecx = c.esp + 0x10u;  // 0067CCE6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0067CCEA push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0067CCEB mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221D0u), 0x0067CCF6);  // 0067CCF0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0067CCF6 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0067CCF9 lea ecx, [esp+0x04]
    W32(c.esp + 0xCu, c.eax);  // 0067CCFD mov [esp+0x0C], eax
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0067CD01 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0067CD0B);  // 0067CD06 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0067CD0B lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0067CD0F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067CD1C);  // 0067CD17 call 0x0011D640
    c.esi = R32(c.esp + 0x20u);  // 0067CD1C mov esi, [esp+0x20]
    c.edx = c.esp + 0xCu;  // 0067CD20 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0067CD24 push edx
    Push(c, c.esi);  // 0067CD25 push esi
    CallAt(c, R32(0x92287Cu), 0x0067CD2C);  // 0067CD26 call [0x0092287C]
    Push(c, c.esi);  // 0067CD2C push esi
    CallAt(c, R32(0x922880u), 0x0067CD33);  // 0067CD2D call [0x00922880]
    Push(c, 0x41F00000u);  // 0067CD33 push 0x41F00000
    Push(c, 0x40DB3333u);  // 0067CD38 push 0x40DB3333
    Push(c, c.esi);  // 0067CD3D push esi
    CallAt(c, R32(0x922890u), 0x0067CD44);  // 0067CD3E call [0x00922890]
    c.esp = c.esp + 0x18u;  // 0067CD44 add esp, 0x18
    c.eax = 0x485DE552u;  // 0067CD47 mov eax, 0x485DE552
    Push(c, c.eax);  // 0067CD4C push eax
    Push(c, c.ecx);  // 0067CD4D push ecx
    c.eax = c.esp;  // 0067CD4E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0067CD50 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0067CD54 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0067CD5B);  // 0067CD56 call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 0067CD5B mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067CD60 add esp, 0x08
    if (c.eax != 0) {  // 0067CD65 jz 0x0067CD6C
        c.eax = c.eax + 0x4u;  // 0067CD67 add eax, 0x04
        goto loc_0067CD6E;  // 0067CD6A jmp 0x0067CD6E
    }
    c.eax = 0u;  // 0067CD6C xor eax, eax
loc_0067CD6E:
    c.eax = R32(c.eax);  // 0067CD6E mov eax, [eax]
    Push(c, c.ecx);  // 0067CD70 push ecx
    c.ecx = c.esp;  // 0067CD71 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067CD73 mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 0067CD77 mov [ecx], eax
    CallAt(c, 0x0067A850, 0x0067CD7E);  // 0067CD79 call 0x0067A850
    c.ecx = R32(c.esp + 0x14u);  // 0067CD7E mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0067CD82 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 0067CD85 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0067CD8C pop esi
    c.esp = c.esp + 0x18u;  // 0067CD8D add esp, 0x18
    return Ret(c);  // 0067CD90 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00663A60) { decomp::BroLvl_troina_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(00663BB0) { decomp::BroLvl_troina_EndOn_RandomFloatRange_663BB0(ctx); }
DECOMP_FUNC(00665420) { decomp::BroLvl_troina_GetNode_SetGoalPosFromNode_targetname(ctx); }
DECOMP_FUNC(006680E0) { decomp::BroLvl_troina_FindZone_GameApi_SetFloat34AndBump_Troina_LOD0_Characters(ctx); }
DECOMP_FUNC(00668600) { decomp::BroLvl_troina_BellRing(ctx); }
DECOMP_FUNC(00668810) { decomp::BroLvl_troina_KickChurchDoor(ctx); }
DECOMP_FUNC(00668F90) { decomp::BroLvl_troina_EndOn_QueueNotify(ctx); }
DECOMP_FUNC(006694F0) { decomp::BroLvl_troina_GetTagOrigin_PhysicsLaunch_Bip01_Neck(ctx); }
DECOMP_FUNC(00675180) { decomp::BroLvl_troina_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_675180(ctx); }
DECOMP_FUNC(00675260) { decomp::BroLvl_troina_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_675260(ctx); }
DECOMP_FUNC(00675340) { decomp::BroLvl_troina_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_675340(ctx); }
DECOMP_FUNC(00679940) { decomp::BroLvl_troina_StartThreadFunctor1_Wait(ctx); }
DECOMP_FUNC(0067A670) { decomp::BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_67A670(ctx); }
DECOMP_FUNC(0067A770) { decomp::BroLvl_troina_GetEntArray_PtrVector_Assign_PROLOGUE_45C270(ctx); }
DECOMP_FUNC(0067A850) { decomp::BroLvl_troina_QueueNotify_Wait_CheckPoint_1(ctx); }
DECOMP_FUNC(0067CCA0) { decomp::BroLvl_troina_GetVehicleNode_Vehicle_AttachPath_targetname(ctx); }
