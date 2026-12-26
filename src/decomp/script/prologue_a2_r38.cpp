// script / PROLOGUE mission section, agent 2 round 38: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_prologue_EndOn_QueueNotify_script_origin (0041ABA0): calls the script interface's Scr_EndOn, the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_LinkTo, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill, the script interface's GScr_Vehicle_ClearTurretTarget, Scr_Wait, the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0x24F76131, 0x3DCCCCCD); in an SEH frame, its script strings released
void BroLvl_prologue_EndOn_QueueNotify_script_origin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041ABA0 push 0xFFFFFFFF
    Push(c, 0x33B088u);  // 0041ABA2 push 0x33B088
    c.eax = R32(c.fs_base);  // 0041ABA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041ABAD push eax
    W32(c.fs_base, c.esp);  // 0041ABAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 0041ABB5 sub esp, 0x64
    Push(c, c.esi);  // 0041ABB8 push esi
    c.esi = R32(c.esp + 0x78u);  // 0041ABB9 mov esi, [esp+0x78]
    Push(c, c.edi);  // 0041ABBD push edi
    Push(c, 0x6730AE8u);  // 0041ABBE push 0x6730AE8
    Push(c, c.esi);  // 0041ABC3 push esi
    CallAt(c, R32(0x922188u), 0x0041ABCA);  // 0041ABC4 call [0x00922188]
    Push(c, 0x24F76131u);  // 0041ABCA push 0x24F76131
    Push(c, c.esi);  // 0041ABCF push esi
    CallAt(c, R32(0x9221A4u), 0x0041ABD6);  // 0041ABD0 call [0x009221A4]
    c.eax = c.esp + 0x64u;  // 0041ABD6 lea eax, [esp+0x64]
    Push(c, c.esi);  // 0041ABDA push esi
    Push(c, c.eax);  // 0041ABDB push eax
    CallAt(c, R32(0x922BA0u), 0x0041ABE2);  // 0041ABDC call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0041ABE2 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0041ABE4 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x3Cu, c.ecx);  // 0041ABEC mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0041ABF0 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0041ABF3 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0041ABF7 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 0041ABFA lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0041ABFE push ecx
    c.edx = c.esp + 0x28u;  // 0041ABFF lea edx, [esp+0x28]
    Push(c, c.edx);  // 0041AC03 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0041AC04 mov [esp+0x4C], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0041AC08 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0041AC0E movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0041AC14 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922290u), 0x0041AC20);  // 0041AC1A call [0x00922290]
    c.edx = R32(c.esp + 0x34u);  // 0041AC20 mov edx, [esp+0x34]
    LoadSS(c, 0, R32(0x83EBECu));  // 0041AC24 movss xmm0, dword ptr [0x0083EBEC]
    c.ecx = R32(c.esp + 0x30u);  // 0041AC2C mov ecx, [esp+0x30]
    c.eax = R32(c.esp + 0x2Cu);  // 0041AC30 mov eax, [esp+0x2C]
    W32(c.esp + 0x40u, c.edx);  // 0041AC34 mov [esp+0x40], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0041AC38 movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0041AC3E mulss xmm1, xmm0
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 0041AC42 movss [esp+0x9C], xmm1
    W32(c.esp + 0x3Cu, c.ecx);  // 0041AC4B mov [esp+0x3C], ecx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 0041AC4F movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0041AC55 mulss xmm1, xmm0
    W32(c.esp + 0x38u, c.eax);  // 0041AC59 mov [esp+0x38], eax
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0041AC5D movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0041AC63 movss xmm1, dword ptr [esp+0x38]
    c.eax = c.esp + 0x80u;  // 0041AC69 lea eax, [esp+0x80]
    Push(c, c.esi);  // 0041AC70 push esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0041AC71 mulss xmm1, xmm0
    Push(c, c.eax);  // 0041AC75 push eax
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 0041AC76 movss [esp+0x70], xmm1
    CallAt(c, R32(0x922B20u), 0x0041AC82);  // 0041AC7C call [0x00922B20]
    c.ecx = R32(c.eax);  // 0041AC82 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0041AC84 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0041AC87 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.ecx);  // 0041AC8A mov [esp+0x40], ecx
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 0041AC8E movss xmm2, dword ptr [esp+0x40]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x70u));  // 0041AC94 addss xmm2, [esp+0x70]
    W32(c.esp + 0x48u, c.eax);  // 0041AC9A mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0041AC9E movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xA4u));  // 0041ACA4 addss xmm0, [esp+0xA4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F058u));  // 0041ACAD addss xmm0, [0x0083F058]
    W32(c.esp + 0x44u, c.edx);  // 0041ACB5 mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 0041ACB9 movss xmm1, dword ptr [esp+0x44]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x30u));  // 0041ACBF addss xmm1, [esp+0x30]
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0041ACC5 movss [esp+0x40], xmm2
    c.ecx = R32(c.esp + 0x40u);  // 0041ACCB mov ecx, [esp+0x40]
    c.esp = c.esp + 0x28u;  // 0041ACCF add esp, 0x28
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0041ACD2 movss [esp+0x1C], xmm1
    c.edx = R32(c.esp + 0x1Cu);  // 0041ACD8 mov edx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0041ACDC movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 0041ACE2 mov eax, [esp+0x20]
    W32(c.esp + 0x30u, c.ecx);  // 0041ACE6 mov [esp+0x30], ecx
    Push(c, 0x83AB88u);  // 0041ACEA push 0x83AB88
    c.ecx = c.esp + 0x80u;  // 0041ACEF lea ecx, [esp+0x80]
    W32(c.esp + 0x38u, c.edx);  // 0041ACF6 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 0041ACFA mov [esp+0x3C], eax
    CallAt(c, 0x0011EB50, 0x0041AD03);  // 0041ACFE call 0x0011EB50
    Push(c, 0x0u);  // 0041AD03 push 0x00
    c.ecx = c.esp + 0x34u;  // 0041AD05 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0041AD09 push ecx
    c.edx = c.esp + 0x84u;  // 0041AD0A lea edx, [esp+0x84]
    W32(c.esp + 0x7Cu, 0x0u);  // 0041AD11 mov dword ptr [esp+0x7C], 0x00
    Push(c, c.edx);  // 0041AD19 push edx
    CallAt(c, R32(0x9222F0u), 0x0041AD20);  // 0041AD1A call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0041AD20 add esp, 0x0C
    c.ecx = c.esp + 0x7Cu;  // 0041AD23 lea ecx, [esp+0x7C]
    c.edi = c.eax;  // 0041AD27 mov edi, eax
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0041AD29 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041AD36);  // 0041AD31 call 0x0011D640
    Push(c, c.esi);  // 0041AD36 push esi
    Push(c, c.edi);  // 0041AD37 push edi
    CallAt(c, R32(0x9224FCu), 0x0041AD3E);  // 0041AD38 call [0x009224FC]
    c.xmm[0] = X86Xmm{};  // 0041AD3E xorps xmm0, xmm0
    c.eax = c.esp + 0x44u;  // 0041AD41 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0041AD45 push eax
    Push(c, c.edi);  // 0041AD46 push edi
    Push(c, c.esi);  // 0041AD47 push esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0041AD48 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0041AD4E movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0041AD54 movss [esp+0x58], xmm0
    CallAt(c, R32(0x9228CCu), 0x0041AD60);  // 0041AD5A call [0x009228CC]
    c.esp = c.esp + 0x14u;  // 0041AD60 add esp, 0x14
    c.eax = 0x3D70A110u;  // 0041AD63 mov eax, 0x3D70A110
    Push(c, c.eax);  // 0041AD68 push eax
    Push(c, c.ecx);  // 0041AD69 push ecx
    c.eax = c.esp;  // 0041AD6A mov eax, esp
    W32(c.esp + 0x84u, c.esp);  // 0041AD6C mov [esp+0x84], esp
    W32(c.eax, c.esi);  // 0041AD73 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0041AD7A);  // 0041AD75 call 0x0011E570
    Push(c, c.esi);  // 0041AD7A push esi
    CallAt(c, R32(0x9228D0u), 0x0041AD81);  // 0041AD7B call [0x009228D0]
    Push(c, 0x3DCCCCCDu);  // 0041AD81 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0041AD8B);  // 0041AD86 call 0x0011E4F0
    Push(c, c.edi);  // 0041AD8B push edi
    CallAt(c, R32(0x922540u), 0x0041AD92);  // 0041AD8C call [0x00922540]
    c.ecx = R32(c.esp + 0x80u);  // 0041AD92 mov ecx, [esp+0x80]
    c.esp = c.esp + 0x14u;  // 0041AD99 add esp, 0x14
    c.edi = Pop(c);  // 0041AD9C pop edi
    W32(c.fs_base, c.ecx);  // 0041AD9D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041ADA4 pop esi
    c.esp = c.esp + 0x70u;  // 0041ADA5 add esp, 0x70
    return Ret(c);  // 0041ADA8 ret
}

// BroLvl_prologue_EndOn_QueueNotify_map_guy1 (0041CF80): calls the script interface's Scr_EndOn, the script interface's Scr_QueueNotify, ScrCall_ScrEnt_GetTargetname, ScrCall_ScrEnt_GetTargetname ("map_guy1"), the script interface's GScr_ClearAnim ("map_guy2"), the script interface's GScr_SetGoalPosFromNode, ScrField_hasweapon, BroScr_PutGunInHand, the script interface's Scr_RandomInt, the script interface's ScrSentient_SetFloat_18, Scr_WaitTill, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage (notify hashes 0xFFFFFFFF, 0xAE700724); in an SEH frame, its script strings released
void BroLvl_prologue_EndOn_QueueNotify_map_guy1(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0041CF80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0041CF86 push 0xFFFFFFFF
    Push(c, 0x33B246u);  // 0041CF88 push 0x33B246
    Push(c, c.eax);  // 0041CF8D push eax
    W32(c.fs_base, c.esp);  // 0041CF8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0041CF95 sub esp, 0x1C
    Push(c, c.ebx);  // 0041CF98 push ebx
    Push(c, c.esi);  // 0041CF99 push esi
    c.esi = R32(c.esp + 0x34u);  // 0041CF9A mov esi, [esp+0x34]
    Push(c, 0x6730AE8u);  // 0041CF9E push 0x6730AE8
    Push(c, c.esi);  // 0041CFA3 push esi
    CallAt(c, R32(0x922188u), 0x0041CFAA);  // 0041CFA4 call [0x00922188]
    c.eax = R32(0x921CBCu);  // 0041CFAA mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0041CFAF add esp, 0x08
    if (c.eax != 0) {  // 0041CFB4 jz 0x0041CFBB
        c.eax = c.eax + 0x4u;  // 0041CFB6 add eax, 0x04
        goto loc_0041CFBD;  // 0041CFB9 jmp 0x0041CFBD
    }
    c.eax = 0u;  // 0041CFBB xor eax, eax
loc_0041CFBD:
    c.eax = R32(c.eax);  // 0041CFBD mov eax, [eax]
    Push(c, 0xAE700724u);  // 0041CFBF push 0xAE700724
    Push(c, c.eax);  // 0041CFC4 push eax
    CallAt(c, R32(0x9221A4u), 0x0041CFCB);  // 0041CFC5 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0041CFCB add esp, 0x08
    c.eax = c.esp + 0x8u;  // 0041CFCE lea eax, [esp+0x08]
    Push(c, c.eax);  // 0041CFD2 push eax
    c.ecx = c.esp + 0x38u;  // 0041CFD3 lea ecx, [esp+0x38]
    CallAt(c, 0x00119EF0, 0x0041CFDC);  // 0041CFD7 call 0x00119EF0
    Push(c, 0x7F4E94u);  // 0041CFDC push 0x7F4E94
    Push(c, c.eax);  // 0041CFE1 push eax
    W32(c.esp + 0x34u, 0x0u);  // 0041CFE2 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D7C0, 0x0041CFEF);  // 0041CFEA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0041CFEF add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0041CFF2 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0041CFF6 mov bl, al
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0041CFF8 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041D005);  // 0041D000 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0041D007 jz 0x0041D014
        c.ecx = R32(0x8C5A04u);  // 0041D009 mov ecx, [0x008C5A04]
        Push(c, 0x0u);  // 0041D00F push 0x00
        Push(c, c.ecx);  // 0041D011 push ecx
        goto loc_0041D057;  // 0041D012 jmp 0x0041D057
    }
    c.edx = c.esp + 0x8u;  // 0041D014 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0041D018 push edx
    c.ecx = c.esp + 0x38u;  // 0041D019 lea ecx, [esp+0x38]
    CallAt(c, 0x00119EF0, 0x0041D022);  // 0041D01D call 0x00119EF0
    Push(c, 0x7F4E88u);  // 0041D022 push 0x7F4E88
    Push(c, c.eax);  // 0041D027 push eax
    W32(c.esp + 0x34u, 0x1u);  // 0041D028 mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D7C0, 0x0041D035);  // 0041D030 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0041D035 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0041D038 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0041D03C mov bl, al
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0041D03E mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041D04B);  // 0041D046 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0041D061;  // 0041D04D jz 0x0041D061
    c.eax = R32(0x8C5A10u);  // 0041D04F mov eax, [0x008C5A10]
    Push(c, 0x0u);  // 0041D054 push 0x00
    Push(c, c.eax);  // 0041D056 push eax
loc_0041D057:
    Push(c, c.esi);  // 0041D057 push esi
    CallAt(c, R32(0x9225D4u), 0x0041D05E);  // 0041D058 call [0x009225D4]
    c.esp = c.esp + 0xCu;  // 0041D05E add esp, 0x0C
loc_0041D061:
    c.ecx = c.esp + 0x38u;  // 0041D061 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0041D065 push ecx
    Push(c, c.esi);  // 0041D066 push esi
    CallAt(c, R32(0x922688u), 0x0041D06D);  // 0041D067 call [0x00922688]
    c.esp = c.esp + 0x4u;  // 0041D06D add esp, 0x04
    c.eax = c.esp;  // 0041D070 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0041D072 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0041D076 mov [eax], esi
    CallAt(c, 0x001951F0, 0x0041D07D);  // 0041D078 call 0x001951F0
    W32(c.eax, 0x1u);  // 0041D07D mov dword ptr [eax], 0x01
    c.esp = c.esp + 0x4u;  // 0041D083 add esp, 0x04
    c.eax = 0x7151174u;  // 0041D086 mov eax, 0x7151174
    Push(c, c.eax);  // 0041D08B push eax
    Push(c, c.ecx);  // 0041D08C push ecx
    c.eax = c.esp;  // 0041D08D mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0041D08F mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0041D093 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x0041D09A);  // 0041D095 call 0x001AD3F0
    Push(c, 0x400u);  // 0041D09A push 0x400
    CallAt(c, R32(0x92222Cu), 0x0041D0A5);  // 0041D09F call [0x0092222C]
    c.eax = c.eax + 0x20u;  // 0041D0A5 add eax, 0x20
    W32(c.esp + 0x40u, c.eax);  // 0041D0A8 mov [esp+0x40], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0041D0AC fild [esp+0x40]
    FstpF(c, c.esp + 0x40u);  // 0041D0B0 fstp [esp+0x40]
    c.edx = R32(c.esp + 0x40u);  // 0041D0B4 mov edx, [esp+0x40]
    Push(c, c.edx);  // 0041D0B8 push edx
    Push(c, c.esi);  // 0041D0B9 push esi
    CallAt(c, R32(0x922DF4u), 0x0041D0C0);  // 0041D0BA call [0x00922DF4]
    c.esp = c.esp + 0x14u;  // 0041D0C0 add esp, 0x14
    c.eax = 0x32304Cu;  // 0041D0C3 mov eax, 0x32304C
    Push(c, c.eax);  // 0041D0C8 push eax
    Push(c, c.ecx);  // 0041D0C9 push ecx
    c.eax = c.esp;  // 0041D0CA mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0041D0CC mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0041D0D0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0041D0D7);  // 0041D0D2 call 0x0011E570
    c.eax = c.esp + 0x20u;  // 0041D0D7 lea eax, [esp+0x20]
    Push(c, c.esi);  // 0041D0DB push esi
    Push(c, c.eax);  // 0041D0DC push eax
    CallAt(c, R32(0x922B20u), 0x0041D0E3);  // 0041D0DD call [0x00922B20]
    c.ecx = R32(c.eax);  // 0041D0E3 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0041D0E5 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0041D0E9 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0041D0EC mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0041D0F0 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0041D0F3 push esi
    W32(c.esp + 0x28u, c.eax);  // 0041D0F4 mov [esp+0x28], eax
    CallAt(c, R32(0x922B90u), 0x0041D0FE);  // 0041D0F8 call [0x00922B90]
    c.esp = c.esp + 0x14u;  // 0041D0FE add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0041D101 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0041D105 push ecx
    c.eax = c.eax + 0x32u;  // 0041D106 add eax, 0x32
    Push(c, c.ecx);  // 0041D109 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0041D10A cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0041D10E movss [esp], xmm0
    Push(c, c.esi);  // 0041D113 push esi
    CallAt(c, R32(0x922558u), 0x0041D11A);  // 0041D114 call [0x00922558]
    c.ecx = R32(c.esp + 0x30u);  // 0041D11A mov ecx, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 0041D11E add esp, 0x0C
    c.esi = Pop(c);  // 0041D121 pop esi
    W32(c.fs_base, c.ecx);  // 0041D122 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0041D129 pop ebx
    c.esp = c.esp + 0x28u;  // 0041D12A add esp, 0x28
    return Ret(c);  // 0041D12D ret
}

// BroLvl_prologue_EndOn_Wait (00423F80): calls the script interface's Scr_EndOn, Scr_Wait, Scr_WaitTill, the script interface's GScr_GetTime, the script interface's Scr_RandomInt, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_SetFlaggedAnimKnobAll, BroScr_HandleNoteTracks, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetTime
void BroLvl_prologue_EndOn_Wait(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00423F80 sub esp, 0x0C
    Push(c, c.ebx);  // 00423F83 push ebx
    Push(c, c.ebp);  // 00423F84 push ebp
    Push(c, c.esi);  // 00423F85 push esi
    Push(c, c.edi);  // 00423F86 push edi
    c.edi = R32(c.esp + 0x20u);  // 00423F87 mov edi, [esp+0x20]
    Push(c, 0x6730AE8u);  // 00423F8B push 0x6730AE8
    Push(c, c.edi);  // 00423F90 push edi
    CallAt(c, R32(0x922188u), 0x00423F97);  // 00423F91 call [0x00922188]
    Push(c, 0x40400000u);  // 00423F97 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00423FA1);  // 00423F9C call 0x0011E4F0
    c.ebx = R32(0x8C5AC4u);  // 00423FA1 mov ebx, [0x008C5AC4]
    c.esp = c.esp + 0xCu;  // 00423FA7 add esp, 0x0C
    c.esi = 0u;  // 00423FAA xor esi, esi
    c.ebp = 0x3DBF66F5u;  // 00423FAC mov ebp, 0x3DBF66F5
loc_00423FB1:
    c.eax = R32(0x921CBCu);  // 00423FB1 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00423FB8 jz 0x00423FBF
        c.ecx = c.eax + 0x4u;  // 00423FBA lea ecx, [eax+0x04]
        goto loc_00423FC1;  // 00423FBD jmp 0x00423FC1
    }
    c.ecx = 0u;  // 00423FBF xor ecx, ecx
loc_00423FC1:
    Push(c, c.ebp);  // 00423FC1 push ebp
    Push(c, c.ecx);  // 00423FC2 push ecx
    c.ecx = R32(c.ecx);  // 00423FC3 mov ecx, [ecx]
    c.eax = c.esp;  // 00423FC5 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00423FC7 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00423FCB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00423FD2);  // 00423FCD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00423FD2 add esp, 0x08
    CallAt(c, R32(0x9223C4u), 0x00423FDB);  // 00423FD5 call [0x009223C4]
    c.edx = 0u;  // 00423FDB xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 00423FDF setl dl
    c.eax = c.edx;  // 00423FE2 mov eax, edx
    if (c.eax != 0) goto loc_00423FB1;  // 00423FE6 jnz 0x00423FB1
    Push(c, 0x64u);  // 00423FE8 push 0x64
    CallAt(c, R32(0x92222Cu), 0x00423FF0);  // 00423FEA call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 00423FF0 add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x32u)) goto loc_00423FB1;  // 00423FF6 jnl 0x00423FB1
    Push(c, c.edi);  // 00423FF8 push edi
    CallAt(c, 0x0011DB20, 0x00423FFE);  // 00423FF9 call 0x0011DB20
    c.esi = c.eax;  // 00423FFE mov esi, eax
    c.esp = c.esp + 0x4u;  // 00424000 add esp, 0x04
    if (c.esi == 0) {  // 00424005 jnz 0x0042400C
        c.esi = 0x922E94u;  // 00424007 mov esi, 0x922E94
    }
    Push(c, 0xAFF1238u);  // 0042400C push 0xAFF1238
    c.ecx = c.esi;  // 00424011 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00424018);  // 00424013 call 0x0011DB70
    if (c.eax == 0) {  // 0042401A jnz 0x00424036
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0042401C mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.eax & 0xFF)));  // 00424021 mov byte ptr [esp+0x20], al
        c.ecx = R32(c.esp + 0x20u);  // 00424025 mov ecx, [esp+0x20]
        Push(c, c.ecx);  // 00424029 push ecx
        Push(c, 0xAFF1238u);  // 0042402A push 0xAFF1238
        c.ecx = c.esi;  // 0042402F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00424036);  // 00424031 call 0x0011EA10
    }
    Push(c, 0x1u);  // 00424036 push 0x01
    Push(c, 0x3F800000u);  // 00424038 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 0042403D push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00424042 push 0x3F800000
    W8(c.eax, uint8_t(0x1u));  // 00424047 mov byte ptr [eax], 0x01
    c.edx = R32(0x8C5B3Cu);  // 0042404A mov edx, [0x008C5B3C]
    Push(c, c.edx);  // 00424050 push edx
    Push(c, c.ebx);  // 00424051 push ebx
    Push(c, 0x4FCDC42Eu);  // 00424052 push 0x4FCDC42E
    Push(c, c.edi);  // 00424057 push edi
    CallAt(c, R32(0x9225E4u), 0x0042405E);  // 00424058 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 0042405E add esp, 0x1C
    c.ecx = c.esp;  // 00424061 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00424063 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 00424067 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00424071);  // 0042406C call 0x0011D5E0
    Push(c, 0x0u);  // 00424071 push 0x00
    c.eax = 0x4FCDC42Eu;  // 00424073 mov eax, 0x4FCDC42E
    Push(c, c.eax);  // 00424078 push eax
    Push(c, c.ecx);  // 00424079 push ecx
    c.eax = c.esp;  // 0042407A mov eax, esp
    W32(c.eax, c.edi);  // 0042407C mov [eax], edi
    c.eax = c.esp + 0x20u;  // 0042407E lea eax, [esp+0x20]
    W32(c.esp + 0x28u, c.esp);  // 00424082 mov [esp+0x28], esp
    Push(c, c.eax);  // 00424086 push eax
    CallAt(c, 0x001ADA20, 0x0042408C);  // 00424087 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 0042408C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0042408F lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00424098);  // 00424093 call 0x0011D640
    Push(c, c.edi);  // 00424098 push edi
    CallAt(c, 0x0011DB20, 0x0042409E);  // 00424099 call 0x0011DB20
    c.esi = c.eax;  // 0042409E mov esi, eax
    c.esp = c.esp + 0x4u;  // 004240A0 add esp, 0x04
    if (c.esi == 0) {  // 004240A5 jnz 0x004240AC
        c.esi = 0x922E94u;  // 004240A7 mov esi, 0x922E94
    }
    Push(c, 0xAFF1238u);  // 004240AC push 0xAFF1238
    c.ecx = c.esi;  // 004240B1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004240B8);  // 004240B3 call 0x0011DB70
    if (c.eax == 0) {  // 004240BA jnz 0x004240D7
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004240BC mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.ecx & 0xFF)));  // 004240C2 mov byte ptr [esp+0x14], cl
        c.edx = R32(c.esp + 0x14u);  // 004240C6 mov edx, [esp+0x14]
        Push(c, c.edx);  // 004240CA push edx
        Push(c, 0xAFF1238u);  // 004240CB push 0xAFF1238
        c.ecx = c.esi;  // 004240D0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004240D7);  // 004240D2 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 004240D7 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x9223C4u), 0x004240E0);  // 004240DA call [0x009223C4]
    c.esi = c.eax + 0x1388u;  // 004240E0 lea esi, [eax+0x1388]
    goto loc_00423FB1;  // 004240E6 jmp 0x00423FB1
}

// BroLvl_prologue_EndOnString_GetAngles_death (00424FC0): calls Scr_EndOnString ("death"), the script interface's ScrEnt_GetAngles, the script interface's Scr_RandomFloat (3 times), BroLvl_prologue_UpdatePitchField, ScrField_pitch, the script interface's GScr_RotateTo, ScrWait_NotifyName ("rotatedone"), BroLvl_prologue_UpdatePitchField, the script interface's GScr_RotateTo, ScrWait_NotifyName ("rotatedone")
void BroLvl_prologue_EndOnString_GetAngles_death(X86Context& c) {
    c.esp = c.esp - 0x34u;  // 00424FC0 sub esp, 0x34
    Push(c, c.ebx);  // 00424FC3 push ebx
    Push(c, c.ebp);  // 00424FC4 push ebp
    Push(c, c.esi);  // 00424FC5 push esi
    c.esi = R32(c.esp + 0x44u);  // 00424FC6 mov esi, [esp+0x44]
    Push(c, c.edi);  // 00424FCA push edi
    Push(c, 0x831F60u);  // 00424FCB push 0x831F60
    Push(c, c.ecx);  // 00424FD0 push ecx
    c.eax = c.esp;  // 00424FD1 mov eax, esp
    W32(c.eax, c.esi);  // 00424FD3 mov [eax], esi
    CallAt(c, 0x0011D930, 0x00424FDA);  // 00424FD5 call 0x0011D930
    c.eax = c.esp + 0x40u;  // 00424FDA lea eax, [esp+0x40]
    Push(c, c.esi);  // 00424FDE push esi
    Push(c, c.eax);  // 00424FDF push eax
    CallAt(c, R32(0x922BA0u), 0x00424FE6);  // 00424FE0 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00424FE6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00424FE8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00424FEB mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x922EB8u));  // 00424FEE movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x10u;  // 00424FF6 add esp, 0x10
    W32(c.esp + 0x2Cu, c.ecx);  // 00424FF9 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 00424FFD mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 00425001 mov [esp+0x34], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00425005 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0042500B movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00425011 movss [esp+0x28], xmm0
    goto loc_00425020;  // 00425017 jmp 0x00425020
loc_00425020:
    Push(c, 0x41A00000u);  // 00425020 push 0x41A00000
    CallAt(c, R32(0x922230u), 0x0042502B);  // 00425025 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0042502B fadd [0x0083EB98]
    Push(c, 0x40400000u);  // 00425031 push 0x40400000
    FstpF(c, c.esp + 0x50u);  // 00425036 fstp [esp+0x50]
    CallAt(c, R32(0x922230u), 0x00425040);  // 0042503A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x7BD0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00425040 fadd [0x007BD0C8]
    Push(c, 0x3F000000u);  // 00425046 push 0x3F000000
    FstpF(c, c.esp + 0x24u);  // 0042504B fstp [esp+0x24]
    CallAt(c, R32(0x922230u), 0x00425055);  // 0042504F call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00425055 fadd [0x0083EB24]
    c.esp = c.esp + 0xCu;  // 0042505B add esp, 0x0C
    FstpF(c, c.esp + 0x10u);  // 0042505E fstp [esp+0x10]
    c.edi = R32(c.esp + 0x10u);  // 00425062 mov edi, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 00425066 mov [esp+0x14], edi
    x87_push(c, double(F(c.esp + 0x14u)));  // 0042506A fld [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0042506E fmul [0x0083EB24]
    Push(c, c.edi);  // 00425074 push edi
    Push(c, c.ecx);  // 00425075 push ecx
    c.eax = c.esp;  // 00425076 mov eax, esp
    FstpF(c, c.esp + 0x24u);  // 00425078 fstp [esp+0x24]
    W32(c.eax, c.esi);  // 0042507C mov [eax], esi
    CallAt(c, 0x0041EAC0, 0x00425083);  // 0042507E call 0x0041EAC0
    c.esp = c.esp + 0x4u;  // 00425083 add esp, 0x04
    c.eax = c.esp;  // 00425086 mov eax, esp
    W32(c.eax, c.esi);  // 00425088 mov [eax], esi
    CallAt(c, 0x0012BB80, 0x0042508F);  // 0042508A call 0x0012BB80
    LoadSS(c, 0, R32(c.eax));  // 0042508F movss xmm0, dword ptr [eax]
    c.ebx = R32(c.esp + 0x20u);  // 00425093 mov ebx, [esp+0x20]
    c.ebp = R32(c.esp + 0x1Cu);  // 00425097 mov ebp, [esp+0x1C]
    LoadSS(c, 1, R32(0x83EC5Cu));  // 0042509B movss xmm1, dword ptr [0x0083EC5C]
    c.ecx = R32(c.esp + 0x4Cu);  // 004250A3 mov ecx, [esp+0x4C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004250A7 movss [esp+0x24], xmm0
    Push(c, c.ebx);  // 004250AD push ebx
    Push(c, c.ebx);  // 004250AE push ebx
    W32(c.esp + 0x20u, c.ebp);  // 004250AF mov [esp+0x20], ebp
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 004250B3 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 004250B9 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 004250BD addss xmm0, [esp+0x3C]
    Push(c, c.edi);  // 004250C3 push edi
    c.edx = c.esp + 0x30u;  // 004250C4 lea edx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004250C8 movss [esp+0x34], xmm0
    W32(c.esp + 0x24u, c.ecx);  // 004250CE mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 004250D2 movss xmm0, dword ptr [esp+0x24]
    Push(c, c.edx);  // 004250D8 push edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 004250D9 mulss xmm0, xmm1
    Push(c, c.esi);  // 004250DD push esi
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004250DE movss [esp+0x40], xmm0
    CallAt(c, R32(0x9227A8u), 0x004250EA);  // 004250E4 call [0x009227A8]
    c.esp = c.esp + 0x18u;  // 004250EA add esp, 0x18
    Push(c, 0x83ABC8u);  // 004250ED push 0x83ABC8
    Push(c, c.ecx);  // 004250F2 push ecx
    c.eax = c.esp;  // 004250F3 mov eax, esp
    W32(c.eax, c.esi);  // 004250F5 mov [eax], esi
    CallAt(c, 0x0011E750, 0x004250FC);  // 004250F7 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004250FC add esp, 0x08
    Push(c, c.edi);  // 004250FF push edi
    Push(c, c.ecx);  // 00425100 push ecx
    c.eax = c.esp;  // 00425101 mov eax, esp
    W32(c.eax, c.esi);  // 00425103 mov [eax], esi
    CallAt(c, 0x0041EAC0, 0x0042510A);  // 00425105 call 0x0041EAC0
    LoadSS(c, 1, R32(0x83EBA8u));  // 0042510A movss xmm1, dword ptr [0x0083EBA8]
    c.eax = R32(c.esp + 0x50u);  // 00425112 mov eax, [esp+0x50]
    W32(c.esp + 0x1Cu, c.ebp);  // 00425116 mov [esp+0x1C], ebp
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0042511A movss xmm0, dword ptr [esp+0x1C]
    Push(c, c.ebx);  // 00425120 push ebx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00425121 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 00425125 addss xmm0, [esp+0x3C]
    Push(c, c.ebx);  // 0042512B push ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042512C movss [esp+0x34], xmm0
    W32(c.esp + 0x24u, c.eax);  // 00425132 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00425136 movss xmm0, dword ptr [esp+0x24]
    Push(c, c.edi);  // 0042513C push edi
    c.ecx = c.esp + 0x34u;  // 0042513D lea ecx, [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00425141 mulss xmm0, xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00425145 movss [esp+0x3C], xmm0
    Push(c, c.ecx);  // 0042514B push ecx
    Push(c, c.esi);  // 0042514C push esi
    CallAt(c, R32(0x9227A8u), 0x00425153);  // 0042514D call [0x009227A8]
    c.esp = c.esp + 0x1Cu;  // 00425153 add esp, 0x1C
    Push(c, 0x83ABC8u);  // 00425156 push 0x83ABC8
    Push(c, c.ecx);  // 0042515B push ecx
    c.eax = c.esp;  // 0042515C mov eax, esp
    W32(c.eax, c.esi);  // 0042515E mov [eax], esi
    CallAt(c, 0x0011E750, 0x00425165);  // 00425160 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00425165 add esp, 0x08
    goto loc_00425020;  // 00425168 jmp 0x00425020
}

// BroLvl_prologue_SetOrigin_SetFlaggedAnimKnobAll_deathplant (0042886A): calls the script interface's ScrEnt_SetOrigin, the script interface's GScr_SetFlaggedAnimKnobAll, Scr_WaitTillArgs, DynArray_Resize4_PROLOGUE ("deathplant"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScripted, Mission_WaitForMessage, the script interface's GScr_SetCvar ("do_test"), the script interface's GScr_GetCvarInt ("do_test"), Scr_Wait, the script interface's GScr_GetCvarInt ("do_test"), a tail jump to 0x428840
void BroLvl_prologue_SetOrigin_SetFlaggedAnimKnobAll_deathplant(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_0042886A;
loc_00428840:
    c.eax = R32(c.esp + 0x70u);  // 00428840 mov eax, [esp+0x70]
    c.ecx = R32(c.esp + 0x74u);  // 00428844 mov ecx, [esp+0x74]
    c.esp = c.esp - 0xCu;  // 00428848 sub esp, 0x0C
    c.edx = c.esp;  // 0042884B mov edx, esp
    W32(c.edx, c.eax);  // 0042884D mov [edx], eax
    c.eax = R32(c.esp + 0x84u);  // 0042884F mov eax, [esp+0x84]
    W32(c.edx + 0x4u, c.ecx);  // 00428856 mov [edx+0x04], ecx
    Push(c, c.esi);  // 00428859 push esi
    W32(c.edx + 0x8u, c.eax);  // 0042885A mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x00428863);  // 0042885D call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00428863 add esp, 0x10
    c.edi = 0u;  // 00428866 xor edi, edi
    goto loc_00428870;  // 00428868 jmp 0x00428870
loc_0042886A:
    c.ebx = c.ebx;  // 0042886A lea ebx, [ebx]
loc_00428870:
    c.ecx = R32(0x8C58B4u);  // 00428870 mov ecx, [0x008C58B4]
    c.edx = R32(c.esp + 0x14u);  // 00428876 mov edx, [esp+0x14]
    Push(c, 0x1u);  // 0042887A push 0x01
    Push(c, 0x3F800000u);  // 0042887C push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00428881 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00428886 push 0x3F800000
    Push(c, c.ecx);  // 0042888B push ecx
    Push(c, c.edx);  // 0042888C push edx
    Push(c, 0x4FCDC42Eu);  // 0042888D push 0x4FCDC42E
    Push(c, c.esi);  // 00428892 push esi
    CallAt(c, R32(0x9225E4u), 0x00428899);  // 00428893 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 00428899 add esp, 0x1C
    c.eax = c.esp;  // 0042889C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0042889E mov [esp+0x20], esp
    Push(c, c.ecx);  // 004288A2 push ecx
    W32(c.eax, 0x0u);  // 004288A3 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004288A9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004288AB mov [esp+0x24], esp
    Push(c, c.ebp);  // 004288AF push ebp
    Push(c, c.ebx);  // 004288B0 push ebx
    Push(c, c.ecx);  // 004288B1 push ecx
    W32(c.eax, 0x0u);  // 004288B2 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004288B8 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004288BA mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 004288BE mov [eax], esi
    CallAt(c, 0x0011E650, 0x004288C5);  // 004288C0 call 0x0011E650
    c.esp = c.esp + 0x14u;  // 004288C5 add esp, 0x14
    c.edi = c.edi + 1u;  // 004288C8 inc edi
    c.eax = 0u;  // 004288C9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x3u)) ? 1u : 0u);  // 004288CE setl al
    if (c.eax != 0) goto loc_00428870;  // 004288D3 jnz 0x00428870
    Push(c, 0x83AE54u);  // 004288D5 push 0x83AE54
    c.ecx = c.esp + 0x14u;  // 004288DA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004288E3);  // 004288DE call 0x0011EB50
    c.edi = R32(c.esp + 0x6Cu);  // 004288E3 mov edi, [esp+0x6C]
    ua = c.edi; ub = R32(c.esp + 0x28u);
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 004288EB mov byte ptr [esp+0x64], 0x02
    if (ua < ub) {  // 004288F0 jnb 0x004288FF
        c.eax = R32(c.esp + 0x20u);  // 004288F2 mov eax, [esp+0x20]
        c.ecx = c.eax + c.edi * 4;  // 004288F6 lea ecx, [eax+edi*4]
        W32(c.esp + 0x6Cu, c.ecx);  // 004288F9 mov [esp+0x6C], ecx
        goto loc_0042891B;  // 004288FD jmp 0x0042891B
    }
    c.edx = c.edi + 0x4u;  // 004288FF lea edx, [edi+0x04]
    Push(c, c.edx);  // 00428902 push edx
    c.eax = c.edi + 0x1u;  // 00428903 lea eax, [edi+0x01]
    Push(c, c.eax);  // 00428906 push eax
    c.ecx = c.esp + 0x28u;  // 00428907 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CAD0, 0x00428910);  // 0042890B call 0x0045CAD0
    c.ecx = R32(c.esp + 0x20u);  // 00428910 mov ecx, [esp+0x20]
    c.edx = c.ecx + c.edi * 4;  // 00428914 lea edx, [ecx+edi*4]
    W32(c.esp + 0x6Cu, c.edx);  // 00428917 mov [esp+0x6C], edx
loc_0042891B:
    c.eax = c.esp + 0x44u;  // 0042891B lea eax, [esp+0x44]
    Push(c, c.esi);  // 0042891F push esi
    Push(c, c.eax);  // 00428920 push eax
    CallAt(c, R32(0x922BA0u), 0x00428927);  // 00428921 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00428927 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00428929 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0042892D mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00428930 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00428934 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x58u;  // 00428937 lea ecx, [esp+0x58]
    Push(c, c.esi);  // 0042893B push esi
    Push(c, c.ecx);  // 0042893C push ecx
    W32(c.esp + 0x44u, c.eax);  // 0042893D mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x00428947);  // 00428941 call [0x00922B20]
    c.edx = R32(c.eax);  // 00428947 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 00428949 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0042894D mov ecx, [eax+0x04]
    Push(c, 0x1u);  // 00428950 push 0x01
    W32(c.esp + 0x50u, c.ecx);  // 00428952 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 00428956 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x80u);  // 00428959 mov eax, [esp+0x80]
    Push(c, 0x0u);  // 00428960 push 0x00
    W32(c.esp + 0x58u, c.edx);  // 00428962 mov [esp+0x58], edx
    c.eax = R32(c.eax);  // 00428966 mov eax, [eax]
    c.ecx = c.esp + 0x28u;  // 00428968 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0042896C push ecx
    Push(c, c.eax);  // 0042896D push eax
    c.edx = c.esp + 0x4Cu;  // 0042896E lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00428972 push edx
    c.eax = c.esp + 0x5Cu;  // 00428973 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00428977 push eax
    Push(c, 0x632EF00u);  // 00428978 push 0x632EF00
    Push(c, c.esi);  // 0042897D push esi
    CallAt(c, R32(0x9224C4u), 0x00428984);  // 0042897E call [0x009224C4]
    c.esp = c.esp + 0x30u;  // 00428984 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 00428987 lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 0042898B mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x00428995);  // 00428990 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00428995 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00428999 push ecx
    c.eax = 0x632EF00u;  // 0042899A mov eax, 0x632EF00
    Push(c, c.eax);  // 0042899F push eax
    Push(c, c.ecx);  // 004289A0 push ecx
    c.eax = c.esp;  // 004289A1 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 004289A3 mov [esp+0x78], esp
    W32(c.eax, c.esi);  // 004289A7 mov [eax], esi
    CallAt(c, 0x00135630, 0x004289AE);  // 004289A9 call 0x00135630
    Push(c, 0x82E098u);  // 004289AE push 0x82E098
    Push(c, 0x7F5FA0u);  // 004289B3 push 0x7F5FA0
    CallAt(c, R32(0x9222E4u), 0x004289BE);  // 004289B8 call [0x009222E4]
    Push(c, 0x7F5FA0u);  // 004289BE push 0x7F5FA0
    CallAt(c, R32(0x9222DCu), 0x004289C9);  // 004289C3 call [0x009222DC]
    c.esp = c.esp + 0x18u;  // 004289C9 add esp, 0x18
    if (int32_t(c.eax) >= int32_t(0x1u)) goto loc_004289EE;  // 004289CF jnl 0x004289EE
loc_004289D1:
    Push(c, 0x3F000000u);  // 004289D1 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004289DB);  // 004289D6 call 0x0011E4F0
    Push(c, 0x7F5FA0u);  // 004289DB push 0x7F5FA0
    CallAt(c, R32(0x9222DCu), 0x004289E6);  // 004289E0 call [0x009222DC]
    c.esp = c.esp + 0x8u;  // 004289E6 add esp, 0x08
    if (int32_t(c.eax) < int32_t(0x1u)) goto loc_004289D1;  // 004289EC jl 0x004289D1
loc_004289EE:
    c.edi = c.edi + 1u;  // 004289EE inc edi
    ua = c.edi; ub = 0x5u;
    W32(c.esp + 0x6Cu, c.edi);  // 004289F2 mov [esp+0x6C], edi
    if (int32_t(ua) <= int32_t(ub)) goto loc_00428840;  // 004289F6 jle 0x00428840
    W32(c.esp + 0x6Cu, 0x0u);  // 004289FC mov dword ptr [esp+0x6C], 0x00
    goto loc_00428840;  // 00428A04 jmp 0x00428840
}

// BroLvl_prologue_Event1Mortar2 (00433750): calls the script interface's GScr_GetEntArray ("event1_mortar2_trigger"), Scr_WaitTill, the script interface's GScr_GetTime (2 times), the script interface's Scr_RandomInt, DynArray_Resize, 0x427BD0, Scr_Wait (2 times), the script interface's GScr_IsTouching, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, Mission_Call15C390Then16FA40; in an SEH frame, its script strings released
void BroLvl_prologue_Event1Mortar2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00433750 push 0xFFFFFFFF
    Push(c, 0x33C3B0u);  // 00433752 push 0x33C3B0
    c.eax = R32(c.fs_base);  // 00433757 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043375D push eax
    W32(c.fs_base, c.esp);  // 0043375E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00433765 sub esp, 0x30
    Push(c, c.ebx);  // 00433768 push ebx
    Push(c, c.ebp);  // 00433769 push ebp
    Push(c, c.esi);  // 0043376A push esi
    Push(c, c.edi);  // 0043376B push edi
    Push(c, 0x7F66A4u);  // 0043376C push 0x7F66A4
    c.ecx = c.esp + 0x14u;  // 00433771 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0043377A);  // 00433775 call 0x0011EB50
    c.ebx = 0u;  // 0043377A xor ebx, ebx
    Push(c, c.ebx);  // 0043377C push ebx
    Push(c, c.ebx);  // 0043377D push ebx
    Push(c, c.ebx);  // 0043377E push ebx
    c.eax = c.esp + 0x1Cu;  // 0043377F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00433783 push 0xD786B4C
    Push(c, c.eax);  // 00433788 push eax
    W32(c.esp + 0x5Cu, c.ebx);  // 00433789 mov [esp+0x5C], ebx
    CallAt(c, R32(0x9221C4u), 0x00433793);  // 0043378D call [0x009221C4]
    c.edi = c.eax;  // 00433793 mov edi, eax
    c.esp = c.esp + 0x14u;  // 00433795 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00433798 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.edi);  // 0043379C mov [esp+0x18], edi
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 004337A0 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004337AD);  // 004337A8 call 0x0011D640
    c.ecx = c.ecx;  // 004337AD lea ecx, [ecx]
loc_004337B0:
    c.eax = 0xE2A210CFu;  // 004337B0 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004337B5 push eax
    Push(c, c.ecx);  // 004337B6 push ecx
    c.eax = c.esp;  // 004337B7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004337B9 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004337BD mov [eax], edi
    CallAt(c, 0x0011E570, 0x004337C4);  // 004337BF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004337C4 add esp, 0x08
    CallAt(c, R32(0x9223C4u), 0x004337CD);  // 004337C7 call [0x009223C4]
    c.ecx = 0u;  // 004337CD xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004337D1 setnle cl
    c.eax = c.ecx;  // 004337D4 mov eax, ecx
    if (c.eax != 0) {  // 004337D8 jz 0x00433856
        CallAt(c, R32(0x9223C4u), 0x004337E0);  // 004337DA call [0x009223C4]
        c.edx = R32(0x921CBCu);  // 004337E0 mov edx, [0x00921CBC]
        c.ebx = R32(0x922EBCu);  // 004337E6 mov ebx, [0x00922EBC]
        c.eax = c.eax + 0x1B58u;  // 004337EC add eax, 0x1B58
        W32(c.esp + 0x10u, c.eax);  // 004337F1 mov [esp+0x10], eax
        c.eax = R32(c.edx + 0x888u);  // 004337F5 mov eax, [edx+0x888]
        Push(c, c.eax);  // 004337FB push eax
        c.ebp = 0xF90D48F4u;  // 004337FC mov ebp, 0xF90D48F4
        CallAt(c, R32(0x92222Cu), 0x00433807);  // 00433801 call [0x0092222C]
        c.edi = R32(0x921CBCu);  // 00433807 mov edi, [0x00921CBC]
        c.edi = c.edi + 0x880u;  // 0043380D add edi, 0x880
        c.esi = c.eax;  // 00433813 mov esi, eax
        c.eax = R32(c.edi + 0x8u);  // 00433815 mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 00433818 add esp, 0x04
        if (c.esi >= c.eax) {  // 0043381D jb 0x0043382E
            c.ecx = c.esi + 0x4u;  // 0043381F lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 00433822 push ecx
            c.edx = c.esi + 0x1u;  // 00433823 lea edx, [esi+0x01]
            Push(c, c.edx);  // 00433826 push edx
            c.ecx = c.edi;  // 00433827 mov ecx, edi
            CallAt(c, 0x00015A90, 0x0043382E);  // 00433829 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 0043382E mov eax, [edi]
        Push(c, c.ebx);  // 00433830 push ebx
        Push(c, c.ebp);  // 00433831 push ebp
        c.eax = c.eax + c.esi * 4;  // 00433832 lea eax, [eax+esi*4]
        c.eax = R32(c.eax);  // 00433835 mov eax, [eax]
        Push(c, c.ecx);  // 00433837 push ecx
        c.ecx = c.esp;  // 00433838 mov ecx, esp
        W32(c.ecx, c.eax);  // 0043383A mov [ecx], eax
        CallAt(c, 0x00427BD0, 0x00433841);  // 0043383C call 0x00427BD0
        Push(c, 0x40000000u);  // 00433841 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0043384B);  // 00433846 call 0x0011E4F0
        c.ebx = R32(c.esp + 0x20u);  // 0043384B mov ebx, [esp+0x20]
        c.edi = R32(c.esp + 0x28u);  // 0043384F mov edi, [esp+0x28]
        c.esp = c.esp + 0x10u;  // 00433853 add esp, 0x10
    }
    Push(c, 0x40000000u);  // 00433856 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00433860);  // 0043385B call 0x0011E4F0
    c.ecx = R32(0x921CD0u);  // 00433860 mov ecx, [0x00921CD0]
    Push(c, c.edi);  // 00433866 push edi
    Push(c, c.ecx);  // 00433867 push ecx
    CallAt(c, R32(0x922530u), 0x0043386E);  // 00433868 call [0x00922530]
    c.esp = c.esp + 0xCu;  // 0043386E add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_004337B0;  // 00433873 jz 0x004337B0
    Push(c, 0x83AB88u);  // 00433879 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0043387E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00433887);  // 00433882 call 0x0011EB50
    c.edx = R32(0x921CBCu);  // 00433887 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x7F8u);  // 0043388D mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00433893 push eax
    c.ecx = c.esp + 0x38u;  // 00433894 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00433898 push ecx
    W32(c.esp + 0x50u, 0x1u);  // 00433899 mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x922B20u), 0x004338A7);  // 004338A1 call [0x00922B20]
    c.edx = R32(c.eax);  // 004338A7 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 004338A9 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 004338AD mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 004338B0 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 004338B4 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 004338B7 push 0x00
    c.eax = c.esp + 0x34u;  // 004338B9 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004338BD push eax
    c.ecx = c.esp + 0x24u;  // 004338BE lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004338C2 push ecx
    W32(c.esp + 0x44u, c.edx);  // 004338C3 mov [esp+0x44], edx
    CallAt(c, R32(0x9222F0u), 0x004338CD);  // 004338C7 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004338CD add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004338D0 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004338D4 mov esi, eax
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 004338D6 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004338E3);  // 004338DE call 0x0011D640
    LoadSS(c, 0, R32(0x83EC28u));  // 004338E3 movss xmm0, dword ptr [0x0083EC28]
    c.eax = 0xD4F7F8B4u;  // 004338EB mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 004338F0 push eax
    c.eax = R32(0x922EA4u);  // 004338F1 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 004338F6 push eax
    Push(c, c.eax);  // 004338F7 push eax
    Push(c, c.eax);  // 004338F8 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004338F9 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83F010u));  // 004338FF movss xmm0, dword ptr [0x0083F010]
    c.edx = R32(c.esp + 0x2Cu);  // 00433907 mov edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0043390B movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EB9Cu));  // 00433911 movss xmm0, dword ptr [0x0083EB9C]
    c.eax = R32(c.esp + 0x30u);  // 00433919 mov eax, [esp+0x30]
    Push(c, c.edx);  // 0043391D push edx
    Push(c, c.eax);  // 0043391E push eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0043391F movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 00433925 mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00433929 push ecx
    Push(c, c.ecx);  // 0043392A push ecx
    c.eax = c.esp;  // 0043392B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0043392D mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 00433931 mov [eax], esi
    CallAt(c, 0x001705A0, 0x00433938);  // 00433933 call 0x001705A0
    c.esp = c.esp + 0x20u;  // 00433938 add esp, 0x20
    goto loc_004337B0;  // 0043393B jmp 0x004337B0
}

// BroLvl_prologue_GetEntArray_DynArray_Resize_event2_wounded (00433940): calls Scr_GetEntArray ("event2_wounded"), DynArray_Resize, ScrField_hce29c482, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_Free; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_GetEntArray_DynArray_Resize_event2_wounded(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00433940 push 0xFFFFFFFF
    Push(c, 0x33C3CAu);  // 00433942 push 0x33C3CA
    c.eax = R32(c.fs_base);  // 00433947 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043394D push eax
    W32(c.fs_base, c.esp);  // 0043394E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00433955 sub esp, 0x10
    Push(c, c.ebx);  // 00433958 push ebx
    Push(c, c.ebp);  // 00433959 push ebp
    c.ebp = 0u;  // 0043395A xor ebp, ebp
    Push(c, c.esi);  // 0043395C push esi
    Push(c, c.edi);  // 0043395D push edi
    W32(c.esp + 0x14u, c.ebp);  // 0043395E mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 00433962 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00433966 mov [esp+0x1C], ebp
    Push(c, 0x7F66BCu);  // 0043396A push 0x7F66BC
    c.ecx = c.esp + 0x14u;  // 0043396F lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 00433973 mov [esp+0x2C], ebp
    CallAt(c, 0x0011EB50, 0x0043397C);  // 00433977 call 0x0011EB50
    Push(c, c.ebp);  // 0043397C push ebp
    c.ecx = c.esp + 0x18u;  // 0043397D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00433981 push ecx
    c.eax = 0xD786B4Cu;  // 00433982 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00433987 push eax
    c.edx = c.esp + 0x1Cu;  // 00433988 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0043398C push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0043398D mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x00433997);  // 00433992 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00433997 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0043399A lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0043399E mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x004339A8);  // 004339A3 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 004339A8 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 004339AC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 004339B0 setnle al
    if (c.eax == c.ebp) goto loc_00433A81;  // 004339B5 jz 0x00433A81
    c.esi = 0x1u;  // 004339BB mov esi, 0x01
loc_004339C0:
    c.edi = c.esi - 0x1u;  // 004339C0 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 004339C5 jnb 0x004339CF
        c.eax = R32(c.esp + 0x14u);  // 004339C7 mov eax, [esp+0x14]
        c.eax = c.eax + c.ebp;  // 004339CB add eax, ebp
        goto loc_004339E4;  // 004339CD jmp 0x004339E4
    }
    c.ecx = c.esi + 0x3u;  // 004339CF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004339D2 push ecx
    Push(c, c.esi);  // 004339D3 push esi
    c.ecx = c.esp + 0x1Cu;  // 004339D4 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x004339DD);  // 004339D8 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 004339DD mov edx, [esp+0x14]
    c.eax = c.edx + c.ebp * 1;  // 004339E1 lea eax, [edx+ebp*1]
loc_004339E4:
    c.eax = R32(c.eax);  // 004339E4 mov eax, [eax]
    Push(c, c.ecx);  // 004339E6 push ecx
    c.ecx = c.esp;  // 004339E7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004339E9 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 004339ED mov [ecx], eax
    CallAt(c, 0x0018F890, 0x004339F4);  // 004339EF call 0x0018F890
    c.ebx = c.eax;  // 004339F4 mov ebx, eax
    c.eax = R32(c.esp + 0x20u);  // 004339F6 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 004339FA add esp, 0x04
    if (c.edi < c.eax) {  // 004339FF jnb 0x00433A0A
        c.ecx = R32(c.esp + 0x14u);  // 00433A01 mov ecx, [esp+0x14]
        c.eax = c.ecx + c.ebp * 1;  // 00433A05 lea eax, [ecx+ebp*1]
        goto loc_00433A1E;  // 00433A08 jmp 0x00433A1E
    }
    c.edx = c.esi + 0x3u;  // 00433A0A lea edx, [esi+0x03]
    Push(c, c.edx);  // 00433A0D push edx
    Push(c, c.esi);  // 00433A0E push esi
    c.ecx = c.esp + 0x1Cu;  // 00433A0F lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00433A18);  // 00433A13 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00433A18 mov eax, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 00433A1C add eax, ebp
loc_00433A1E:
    c.edi = R32(c.eax);  // 00433A1E mov edi, [eax]
    Push(c, 0x10u);  // 00433A20 push 0x10
    CallAt(c, R32(0x922928u), 0x00433A28);  // 00433A22 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00433A28 add esp, 0x04
    if (c.eax != 0) {  // 00433A2D jz 0x00433A46
        W32(c.eax, 0x7F4A1Cu);  // 00433A2F mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x42A4D0u);  // 00433A35 mov dword ptr [eax+0x04], 0x42A4D0
        W32(c.eax + 0x8u, c.edi);  // 00433A3C mov [eax+0x08], edi
        c.ecx = R32(c.ebx);  // 00433A3F mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 00433A41 mov [eax+0x0C], ecx
        goto loc_00433A48;  // 00433A44 jmp 0x00433A48
    }
    c.eax = 0u;  // 00433A46 xor eax, eax
loc_00433A48:
    Push(c, 0x0u);  // 00433A48 push 0x00
    Push(c, c.eax);  // 00433A4A push eax
    Push(c, c.edi);  // 00433A4B push edi
    Push(c, 0x0u);  // 00433A4C push 0x00
    Push(c, 0x0u);  // 00433A4E push 0x00
    Push(c, 0x0u);  // 00433A50 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00433A58);  // 00433A52 call [0x0092216C]
    Push(c, 0x3F000000u);  // 00433A58 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00433A62);  // 00433A5D call 0x0011E4F0
    c.ecx = R32(c.esp + 0x38u);  // 00433A62 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x1Cu;  // 00433A66 add esp, 0x1C
    c.esi = c.esi + 1u;  // 00433A69 inc esi
    c.eax = 0u;  // 00433A6A xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00433A6C add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 00433A6F lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00433A74 setl al
    if (c.eax != 0) goto loc_004339C0;  // 00433A79 jnz 0x004339C0
    c.ebp = 0u;  // 00433A7F xor ebp, ebp
loc_00433A81:
    c.eax = R32(c.esp + 0x14u);  // 00433A81 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00433A87 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 00433A8F jz 0x00433A9A
        Push(c, c.eax);  // 00433A91 push eax
        CallAt(c, 0x002F5E10, 0x00433A97);  // 00433A92 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00433A97 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 00433A9A mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00433A9E pop edi
    c.esi = Pop(c);  // 00433A9F pop esi
    c.ebp = Pop(c);  // 00433AA0 pop ebp
    W32(c.fs_base, c.ecx);  // 00433AA1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00433AA8 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00433AA9 add esp, 0x1C
    return Ret(c);  // 00433AAC ret
}

// BroLvl_prologue_EndOn_GetEntArray_grenade (0043D0E0): calls the script interface's Scr_EndOn, Scr_GetEntArray ("grenade"), Scr_Wait, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, 0x431E90, the script interface's Scr_RandomFloat, Scr_Wait; sets to 1 the byte +0x6C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_EndOn_GetEntArray_grenade(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 0043D0E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0043D0E6 push 0xFFFFFFFF
    Push(c, 0x33C8E3u);  // 0043D0E8 push 0x33C8E3
    Push(c, c.eax);  // 0043D0ED push eax
    c.eax = R32(0x921CBCu);  // 0043D0EE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 0043D0F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 0043D0FA sub esp, 0x44
    Push(c, c.ebx);  // 0043D0FD push ebx
    Push(c, c.ebp);  // 0043D0FE push ebp
    c.ebx = 0u;  // 0043D0FF xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0043D103 push esi
    Push(c, c.edi);  // 0043D104 push edi
    if (ua != ub) {  // 0043D105 jz 0x0043D10C
        c.eax = c.eax + 0x4u;  // 0043D107 add eax, 0x04
        goto loc_0043D10E;  // 0043D10A jmp 0x0043D10E
    }
    c.eax = 0u;  // 0043D10C xor eax, eax
loc_0043D10E:
    c.eax = R32(c.eax);  // 0043D10E mov eax, [eax]
    Push(c, 0xC10B325Cu);  // 0043D110 push 0xC10B325C
    Push(c, c.eax);  // 0043D115 push eax
    CallAt(c, R32(0x922188u), 0x0043D11C);  // 0043D116 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0043D11C add esp, 0x08
    W32(c.esp + 0x18u, c.ebx);  // 0043D11F mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0043D123 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0043D127 mov [esp+0x20], ebx
    LoadSS(c, 0, R32(0x7F71FCu));  // 0043D12B movss xmm0, dword ptr [0x007F71FC]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0043D133 movss [esp+0x10], xmm0
    c.ebp = R32(c.esp + 0x10u);  // 0043D139 mov ebp, [esp+0x10]
    W32(c.esp + 0x5Cu, c.ebx);  // 0043D13D mov [esp+0x5C], ebx
    c.edi = 0xA106E9BDu;  // 0043D141 mov edi, 0xA106E9BD
    goto loc_0043D150;  // 0043D146 jmp 0x0043D150
loc_0043D150:
    Push(c, 0x82B690u);  // 0043D150 push 0x82B690
    c.ecx = c.esp + 0x14u;  // 0043D155 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0043D15E);  // 0043D159 call 0x0011EB50
    Push(c, c.ebx);  // 0043D15E push ebx
    c.eax = c.esp + 0x1Cu;  // 0043D15F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0043D163 push eax
    c.ecx = c.esp + 0x18u;  // 0043D164 lea ecx, [esp+0x18]
    Push(c, c.edi);  // 0043D168 push edi
    Push(c, c.ecx);  // 0043D169 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 0043D16A mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011F5D0, 0x0043D174);  // 0043D16F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0043D174 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0043D177 lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0043D17B mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0043D184);  // 0043D17F call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 0043D184 mov eax, [esp+0x20]
    if (c.eax == c.ebx) {  // 0043D18A jnz 0x0043D19B
        Push(c, 0x3F000000u);  // 0043D18C push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x0043D196);  // 0043D191 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0043D196 add esp, 0x04
        goto loc_0043D150;  // 0043D199 jmp 0x0043D150
    }
    c.edx = 0u;  // 0043D19B xor edx, edx
    c.esi = 0u;  // 0043D19D xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0043D1A1 setnle dl
    c.eax = c.edx;  // 0043D1A4 mov eax, edx
    if (c.eax == c.ebx) goto loc_0043D295;  // 0043D1A8 jz 0x0043D295
    W32(c.esp + 0x14u, c.ebp);  // 0043D1AE mov [esp+0x14], ebp
loc_0043D1B2:
    c.eax = R32(0x921CD0u);  // 0043D1B2 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 0043D1B7 push eax
    c.ecx = c.esp + 0x40u;  // 0043D1B8 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0043D1BC push ecx
    CallAt(c, R32(0x922B20u), 0x0043D1C3);  // 0043D1BD call [0x00922B20]
    c.edx = R32(c.eax);  // 0043D1C3 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0043D1C5 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0043D1C9 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0043D1CC mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0043D1D0 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x28u);  // 0043D1D3 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0043D1D7 add esp, 0x08
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x2Cu, c.edx);  // 0043D1DC mov [esp+0x2C], edx
    if (ua < ub) {  // 0043D1E0 jnb 0x0043D1EB
        c.eax = R32(c.esp + 0x18u);  // 0043D1E2 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 0043D1E6 lea eax, [eax+esi*4]
        goto loc_0043D203;  // 0043D1E9 jmp 0x0043D203
    }
    c.eax = c.esi + 0x1u;  // 0043D1EB lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0043D1EE lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0043D1F1 push ecx
    Push(c, c.eax);  // 0043D1F2 push eax
    c.ecx = c.esp + 0x20u;  // 0043D1F3 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0043D1FC);  // 0043D1F7 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0043D1FC mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 0043D200 lea eax, [edx+esi*4]
loc_0043D203:
    c.eax = R32(c.eax);  // 0043D203 mov eax, [eax]
    Push(c, c.eax);  // 0043D205 push eax
    c.ecx = c.esp + 0x4Cu;  // 0043D206 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0043D20A push ecx
    CallAt(c, R32(0x922B20u), 0x0043D211);  // 0043D20B call [0x00922B20]
    c.edx = R32(c.eax);  // 0043D211 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0043D213 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0043D217 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0043D21A mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0043D21E mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 0043D221 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0043D225 push eax
    c.ecx = c.esp + 0x3Cu;  // 0043D226 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0043D22A push ecx
    W32(c.esp + 0x48u, c.edx);  // 0043D22B mov [esp+0x48], edx
    CallAt(c, R32(0x92226Cu), 0x0043D235);  // 0043D22F call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x24u)));  // 0043D235 fld [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0043D239 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0043D23C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0043D23E fstp st0
    if (da > db) {  // 0043D240 jbe 0x0043D249
        c.eax = 0x1u;  // 0043D242 mov eax, 0x01
        goto loc_0043D24B;  // 0043D247 jmp 0x0043D24B
    }
    c.eax = 0u;  // 0043D249 xor eax, eax
loc_0043D24B:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0043D24B cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0043D256 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0043D288;  // 0043D25A jnp 0x0043D288
    c.eax = R32(0x921CBCu);  // 0043D25C mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 0043D263 jz 0x0043D26A
        c.eax = c.eax + 0x4u;  // 0043D265 add eax, 0x04
        goto loc_0043D26C;  // 0043D268 jmp 0x0043D26C
    }
    c.eax = 0u;  // 0043D26A xor eax, eax
loc_0043D26C:
    c.edx = R32(0x922EBCu);  // 0043D26C mov edx, [0x00922EBC]
    c.eax = R32(c.eax);  // 0043D272 mov eax, [eax]
    c.ecx = 0x226688FCu;  // 0043D274 mov ecx, 0x226688FC
    Push(c, c.edx);  // 0043D279 push edx
    Push(c, c.ecx);  // 0043D27A push ecx
    Push(c, c.ecx);  // 0043D27B push ecx
    c.ecx = c.esp;  // 0043D27C mov ecx, esp
    W32(c.ecx, c.eax);  // 0043D27E mov [ecx], eax
    CallAt(c, 0x00431E90, 0x0043D285);  // 0043D280 call 0x00431E90
    c.esp = c.esp + 0xCu;  // 0043D285 add esp, 0x0C
loc_0043D288:
    c.eax = R32(c.esp + 0x20u);  // 0043D288 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 0043D28C inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0043D1B2;  // 0043D28F jl 0x0043D1B2
loc_0043D295:
    Push(c, 0x40400000u);  // 0043D295 push 0x40400000
    CallAt(c, R32(0x922230u), 0x0043D2A0);  // 0043D29A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0043D2A0 fadd [0x0083EC9C]
    FstpF(c, c.esp);  // 0043D2A6 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0043D2AE);  // 0043D2A9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0043D2AE add esp, 0x04
    goto loc_0043D150;  // 0043D2B1 jmp 0x0043D150
}

// BroLvl_prologue_WaitTill_Wait_ARPL_StukaBy_New_2 (00450A00): calls Scr_WaitTill, Scr_Wait, BroLvl_prologue_SpawnVehicleDrone ("ARPL_StukaBy_New_2", "event1_stuka0_path"), Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x04 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_WaitTill_Wait_ARPL_StukaBy_New_2(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00450A00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00450A06 push 0xFFFFFFFF
    Push(c, 0x33D62Eu);  // 00450A08 push 0x33D62E
    Push(c, c.eax);  // 00450A0D push eax
    c.eax = R32(0x921CBCu);  // 00450A0E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00450A13 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00450A1A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 00450A1F push esi
    if (ua != 0) {  // 00450A20 jz 0x00450A27
        c.ecx = c.eax + 0x4u;  // 00450A22 lea ecx, [eax+0x04]
        goto loc_00450A29;  // 00450A25 jmp 0x00450A29
    }
    c.ecx = 0u;  // 00450A27 xor ecx, ecx
loc_00450A29:
    c.eax = 0xCC232F0Fu;  // 00450A29 mov eax, 0xCC232F0F
    Push(c, c.eax);  // 00450A2E push eax
    Push(c, c.ecx);  // 00450A2F push ecx
    c.ecx = R32(c.ecx);  // 00450A30 mov ecx, [ecx]
    c.eax = c.esp;  // 00450A32 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00450A34 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00450A38 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00450A3F);  // 00450A3A call 0x0011E570
    Push(c, 0x3F000000u);  // 00450A3F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00450A49);  // 00450A44 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00450A49 mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 00450A4E add esp, 0x0C
    if (c.eax != 0) {  // 00450A53 jz 0x00450A5A
        c.esi = c.eax + 0x4u;  // 00450A55 lea esi, [eax+0x04]
        goto loc_00450A5C;  // 00450A58 jmp 0x00450A5C
    }
    c.esi = 0u;  // 00450A5A xor esi, esi
loc_00450A5C:
    LoadSS(c, 0, R32(0x83EBF8u));  // 00450A5C movss xmm0, dword ptr [0x0083EBF8]
    W8(c.esp + 0x4u, uint8_t(0x1u));  // 00450A64 mov byte ptr [esp+0x04], 0x01
    c.edx = R32(c.esp + 0x4u);  // 00450A69 mov edx, [esp+0x04]
    Push(c, c.edx);  // 00450A6D push edx
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 00450A6E mov byte ptr [esp+0x08], 0x00
    c.eax = R32(c.esp + 0x8u);  // 00450A73 mov eax, [esp+0x08]
    Push(c, c.eax);  // 00450A77 push eax
    Push(c, c.ecx);  // 00450A78 push ecx
    W32(c.esp + 0x18u, c.esp);  // 00450A79 mov [esp+0x18], esp
    c.eax = c.esp;  // 00450A7D mov eax, esp
    Push(c, c.ecx);  // 00450A7F push ecx
    c.ecx = c.esp;  // 00450A80 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00450A82 mov [esp+0x1C], esp
    Push(c, 0x7F8618u);  // 00450A86 push 0x7F8618
    W32(c.eax, c.xmm[0].u[0]);  // 00450A8B movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00450A94);  // 00450A8F call 0x0011EB50
    Push(c, c.ecx);  // 00450A94 push ecx
    c.eax = c.esp;  // 00450A95 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00450A97 mov [esp+0x1C], esp
    W32(c.eax, 0x2710u);  // 00450A9B mov dword ptr [eax], 0x2710
    c.ecx = R32(0x922EA4u);  // 00450AA1 mov ecx, [0x00922EA4]
    Push(c, c.ecx);  // 00450AA7 push ecx
    Push(c, c.ecx);  // 00450AA8 push ecx
    c.ecx = c.esp;  // 00450AA9 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00450AAB mov [esp+0x24], esp
    Push(c, 0x7F8604u);  // 00450AAF push 0x7F8604
    W32(c.esp + 0x38u, 0x0u);  // 00450AB4 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011EB50, 0x00450AC1);  // 00450ABC call 0x0011EB50
    c.edx = R32(c.esi);  // 00450AC1 mov edx, [esi]
    c.eax = 0x229C91ACu;  // 00450AC3 mov eax, 0x229C91AC
    Push(c, c.eax);  // 00450AC8 push eax
    Push(c, c.ecx);  // 00450AC9 push ecx
    c.eax = c.esp;  // 00450ACA mov eax, esp
    W32(c.eax, c.edx);  // 00450ACC mov [eax], edx
    c.eax = c.esp + 0x28u;  // 00450ACE lea eax, [esp+0x28]
    W32(c.esp + 0x30u, c.esp);  // 00450AD2 mov [esp+0x30], esp
    Push(c, c.eax);  // 00450AD6 push eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00450AD7 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0044E120, 0x00450AE4);  // 00450ADF call 0x0044E120
    Push(c, 0x3F800000u);  // 00450AE4 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00450AEE);  // 00450AE9 call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 00450AEE xorps xmm0, xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00450AF1 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00450AF7 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, 0x18u);  // 00450AFF push 0x18
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00450B01 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922928u), 0x00450B0D);  // 00450B07 call [0x00922928]
    c.ecx = R32(c.esp + 0x54u);  // 00450B0D mov ecx, [esp+0x54]
    c.esi = R32(c.esp + 0x34u);  // 00450B11 mov esi, [esp+0x34]
    c.esp = c.esp + 0x30u;  // 00450B15 add esp, 0x30
    if (c.eax != 0) {  // 00450B1A jz 0x00450B3F
        c.edx = R32(c.esp + 0x8u);  // 00450B1C mov edx, [esp+0x08]
        W32(c.eax, 0x7F4A4Cu);  // 00450B20 mov dword ptr [eax], 0x7F4A4C
        W32(c.eax + 0x4u, 0x425ED0u);  // 00450B26 mov dword ptr [eax+0x04], 0x425ED0
        W32(c.eax + 0x8u, c.ecx);  // 00450B2D mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.esi);  // 00450B30 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.edx);  // 00450B33 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0xCu);  // 00450B36 mov edx, [esp+0x0C]
        W32(c.eax + 0x14u, c.edx);  // 00450B3A mov [eax+0x14], edx
        goto loc_00450B41;  // 00450B3D jmp 0x00450B41
    }
    c.eax = 0u;  // 00450B3F xor eax, eax
loc_00450B41:
    Push(c, 0x0u);  // 00450B41 push 0x00
    Push(c, c.eax);  // 00450B43 push eax
    Push(c, c.ecx);  // 00450B44 push ecx
    Push(c, 0x0u);  // 00450B45 push 0x00
    Push(c, 0x0u);  // 00450B47 push 0x00
    Push(c, 0x0u);  // 00450B49 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00450B51);  // 00450B4B call [0x0092216C]
    Push(c, 0x40000000u);  // 00450B51 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00450B5B);  // 00450B56 call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 00450B5B xorps xmm0, xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00450B5E movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00450B64 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x18u);  // 00450B6C push 0x18
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00450B6E movss [esp+0x44], xmm0
    CallAt(c, R32(0x922928u), 0x00450B7A);  // 00450B74 call [0x00922928]
    c.ecx = R32(c.esp + 0x48u);  // 00450B7A mov ecx, [esp+0x48]
    c.esp = c.esp + 0x20u;  // 00450B7E add esp, 0x20
    if (c.eax != 0) {  // 00450B83 jz 0x00450BA8
        c.edx = R32(c.esp + 0x24u);  // 00450B85 mov edx, [esp+0x24]
        W32(c.eax, 0x7F4A4Cu);  // 00450B89 mov dword ptr [eax], 0x7F4A4C
        W32(c.eax + 0x4u, 0x425ED0u);  // 00450B8F mov dword ptr [eax+0x04], 0x425ED0
        W32(c.eax + 0x8u, c.ecx);  // 00450B96 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.esi);  // 00450B99 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.edx);  // 00450B9C mov [eax+0x10], edx
        c.edx = R32(c.esp + 0xCu);  // 00450B9F mov edx, [esp+0x0C]
        W32(c.eax + 0x14u, c.edx);  // 00450BA3 mov [eax+0x14], edx
        goto loc_00450BAA;  // 00450BA6 jmp 0x00450BAA
    }
    c.eax = 0u;  // 00450BA8 xor eax, eax
loc_00450BAA:
    Push(c, 0x0u);  // 00450BAA push 0x00
    Push(c, c.eax);  // 00450BAC push eax
    Push(c, c.ecx);  // 00450BAD push ecx
    Push(c, 0x0u);  // 00450BAE push 0x00
    Push(c, 0x0u);  // 00450BB0 push 0x00
    Push(c, 0x0u);  // 00450BB2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00450BBA);  // 00450BB4 call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 00450BBA mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00450BBE add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00450BC1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00450BC8 pop esi
    c.esp = c.esp + 0x18u;  // 00450BC9 add esp, 0x18
    return Ret(c);  // 00450BCC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041ABA0) { decomp::BroLvl_prologue_EndOn_QueueNotify_script_origin(ctx); }
DECOMP_FUNC(0041CF80) { decomp::BroLvl_prologue_EndOn_QueueNotify_map_guy1(ctx); }
DECOMP_FUNC(00423F80) { decomp::BroLvl_prologue_EndOn_Wait(ctx); }
DECOMP_FUNC(00424FC0) { decomp::BroLvl_prologue_EndOnString_GetAngles_death(ctx); }
DECOMP_FUNC(0042886A) { decomp::BroLvl_prologue_SetOrigin_SetFlaggedAnimKnobAll_deathplant(ctx); }
DECOMP_FUNC(00433750) { decomp::BroLvl_prologue_Event1Mortar2(ctx); }
DECOMP_FUNC(00433940) { decomp::BroLvl_prologue_GetEntArray_DynArray_Resize_event2_wounded(ctx); }
DECOMP_FUNC(0043D0E0) { decomp::BroLvl_prologue_EndOn_GetEntArray_grenade(ctx); }
DECOMP_FUNC(00450A00) { decomp::BroLvl_prologue_WaitTill_Wait_ARPL_StukaBy_New_2(ctx); }
