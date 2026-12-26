// script / KASSPASS mission section, agent 2 round 36: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kasspass_GetCurrentZoneId_ScrHudElem_Set_04_plant_bomb (004EE480): calls the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_Set_14, the script interface's ScrHudElem_Set_18, the script interface's GScr_PlaySound ("plant_bomb"), the script interface's HudElem_SetShaderTimer8 ("Stopwatch"), Scr_Wait, the script interface's GScr_HudDestroy, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x42700000, 0x88CA23D0); in an SEH frame, its script strings released
void BroLvl_kasspass_GetCurrentZoneId_ScrHudElem_Set_04_plant_bomb(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EE480 push 0xFFFFFFFF
    Push(c, 0x345FFCu);  // 004EE482 push 0x345FFC
    c.eax = R32(c.fs_base);  // 004EE487 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EE48D push eax
    W32(c.fs_base, c.esp);  // 004EE48E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004EE495 sub esp, 0x0C
    c.eax = c.esp + 0x4u;  // 004EE498 lea eax, [esp+0x04]
    Push(c, c.esi);  // 004EE49C push esi
    Push(c, c.eax);  // 004EE49D push eax
    CallAt(c, R32(0x92248Cu), 0x004EE4A4);  // 004EE49E call [0x0092248C]
    c.eax = R32(c.eax);  // 004EE4A4 mov eax, [eax]
    Push(c, 0x32u);  // 004EE4A6 push 0x32
    Push(c, c.eax);  // 004EE4A8 push eax
    W32(c.esp + 0x10u, c.eax);  // 004EE4A9 mov [esp+0x10], eax
    CallAt(c, R32(0x922A48u), 0x004EE4B3);  // 004EE4AD call [0x00922A48]
    c.ecx = R32(c.esp + 0x10u);  // 004EE4B3 mov ecx, [esp+0x10]
    Push(c, 0xF0u);  // 004EE4B7 push 0xF0
    Push(c, c.ecx);  // 004EE4BC push ecx
    CallAt(c, R32(0x922A50u), 0x004EE4C3);  // 004EE4BD call [0x00922A50]
    c.edx = R32(c.esp + 0x18u);  // 004EE4C3 mov edx, [esp+0x18]
    Push(c, 0x1u);  // 004EE4C7 push 0x01
    Push(c, c.edx);  // 004EE4C9 push edx
    CallAt(c, R32(0x922A58u), 0x004EE4D0);  // 004EE4CA call [0x00922A58]
    c.eax = R32(c.esp + 0x20u);  // 004EE4D0 mov eax, [esp+0x20]
    Push(c, 0x1u);  // 004EE4D4 push 0x01
    Push(c, c.eax);  // 004EE4D6 push eax
    CallAt(c, R32(0x922A60u), 0x004EE4DD);  // 004EE4D7 call [0x00922A60]
    c.esp = c.esp + 0x24u;  // 004EE4DD add esp, 0x24
    Push(c, 0x7FFCB4u);  // 004EE4E0 push 0x7FFCB4
    c.ecx = c.esp + 0xCu;  // 004EE4E5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EE4EE);  // 004EE4E9 call 0x0011EB50
    c.edx = R32(c.esp + 0x28u);  // 004EE4EE mov edx, [esp+0x28]
    Push(c, 0x0u);  // 004EE4F2 push 0x00
    Push(c, 0x0u);  // 004EE4F4 push 0x00
    Push(c, 0x0u);  // 004EE4F6 push 0x00
    c.ecx = c.esp + 0x14u;  // 004EE4F8 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004EE4FC push ecx
    Push(c, c.edx);  // 004EE4FD push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 004EE4FE mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221DCu), 0x004EE50C);  // 004EE506 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004EE50C add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004EE50F lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004EE513 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EE520);  // 004EE51B call 0x0011D640
    Push(c, 0x7FFCA8u);  // 004EE520 push 0x7FFCA8
    c.ecx = c.esp + 0x10u;  // 004EE525 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004EE52E);  // 004EE529 call 0x0011EB50
    c.esi = R32(c.esp + 0x24u);  // 004EE52E mov esi, [esp+0x24]
    Push(c, 0x40u);  // 004EE532 push 0x40
    Push(c, 0x40u);  // 004EE534 push 0x40
    c.eax = c.esp + 0x14u;  // 004EE536 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004EE53A push eax
    Push(c, 0x42700000u);  // 004EE53B push 0x42700000
    c.ecx = c.esp + 0x14u;  // 004EE540 lea ecx, [esp+0x14]
    Push(c, c.esi);  // 004EE544 push esi
    Push(c, c.ecx);  // 004EE545 push ecx
    W32(c.esp + 0x30u, 0x1u);  // 004EE546 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x922900u), 0x004EE554);  // 004EE54E call [0x00922900]
    c.esp = c.esp + 0x18u;  // 004EE554 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 004EE557 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004EE55B mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EE568);  // 004EE563 call 0x0011D640
    Push(c, c.esi);  // 004EE568 push esi
    CallAt(c, 0x0011E4F0, 0x004EE56E);  // 004EE569 call 0x0011E4F0
    c.edx = c.esp + 0x8u;  // 004EE56E lea edx, [esp+0x08]
    Push(c, c.edx);  // 004EE572 push edx
    CallAt(c, R32(0x92291Cu), 0x004EE579);  // 004EE573 call [0x0092291C]
    c.eax = R32(c.esp + 0x28u);  // 004EE579 mov eax, [esp+0x28]
    Push(c, 0x88CA23D0u);  // 004EE57D push 0x88CA23D0
    Push(c, c.eax);  // 004EE582 push eax
    CallAt(c, R32(0x9221A4u), 0x004EE589);  // 004EE583 call [0x009221A4]
    c.ecx = R32(c.esp + 0x20u);  // 004EE589 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 004EE58D add esp, 0x10
    c.esi = Pop(c);  // 004EE590 pop esi
    W32(c.fs_base, c.ecx);  // 004EE591 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004EE598 add esp, 0x18
    return Ret(c);  // 004EE59B ret
}

// BroLvl_kasserine_pass_ActivateDestroyTanksObjective (004EE9D0): calls the script interface's GScr_Spawn ("script_origin"), the script interface's ScrEnt_SetTargetname ("player_tank"), Scr_HashName ("activate destroy tanks objective"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_Delete (notify hash 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_ActivateDestroyTanksObjective(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EE9D0 push 0xFFFFFFFF
    Push(c, 0x3460A6u);  // 004EE9D2 push 0x3460A6
    c.eax = R32(c.fs_base);  // 004EE9D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EE9DD push eax
    W32(c.fs_base, c.esp);  // 004EE9DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004EE9E5 sub esp, 0x18
    Push(c, c.esi);  // 004EE9E8 push esi
    Push(c, c.edi);  // 004EE9E9 push edi
    Push(c, 0x83AB88u);  // 004EE9EA push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 004EE9EF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EE9F8);  // 004EE9F3 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 004EE9F8 xorps xmm0, xmm0
    Push(c, 0x0u);  // 004EE9FB push 0x00
    c.eax = c.esp + 0x18u;  // 004EE9FD lea eax, [esp+0x18]
    Push(c, c.eax);  // 004EEA01 push eax
    c.ecx = c.esp + 0x10u;  // 004EEA02 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004EEA06 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 004EEA07 mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EEA0F movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004EEA15 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004EEA1B movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222F0u), 0x004EEA27);  // 004EEA21 call [0x009222F0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004EEA27 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 004EEA2A add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004EEA2D lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004EEA31 mov esi, eax
    W32(c.esp + 0x28u, c.edi);  // 004EEA33 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004EEA3C);  // 004EEA37 call 0x0011D640
    Push(c, 0x82DD9Cu);  // 004EEA3C push 0x82DD9C
    c.ecx = c.esp + 0xCu;  // 004EEA41 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EEA4A);  // 004EEA45 call 0x0011EB50
    Push(c, c.ecx);  // 004EEA4A push ecx
    c.edx = c.esp + 0xCu;  // 004EEA4B lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 004EEA4F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004EEA51 mov [esp+0x10], esp
    Push(c, c.edx);  // 004EEA55 push edx
    W32(c.esp + 0x30u, 0x1u);  // 004EEA56 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D5E0, 0x004EEA63);  // 004EEA5E call 0x0011D5E0
    Push(c, c.esi);  // 004EEA63 push esi
    CallAt(c, R32(0x922B54u), 0x004EEA6A);  // 004EEA64 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004EEA6A add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004EEA6D lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.edi);  // 004EEA71 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004EEA7A);  // 004EEA75 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004EEA7A mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004EEA81 jz 0x004EEA88
        c.edi = c.eax + 0x4u;  // 004EEA83 lea edi, [eax+0x04]
        goto loc_004EEA8A;  // 004EEA86 jmp 0x004EEA8A
    }
    c.edi = 0u;  // 004EEA88 xor edi, edi
loc_004EEA8A:
    c.eax = c.esp + 0x10u;  // 004EEA8A lea eax, [esp+0x10]
    Push(c, 0x7FF8CCu);  // 004EEA8E push 0x7FF8CC
    Push(c, c.eax);  // 004EEA93 push eax
    CallAt(c, 0x0011D890, 0x004EEA99);  // 004EEA94 call 0x0011D890
    c.ecx = R32(c.eax);  // 004EEA99 mov ecx, [eax]
    c.edx = R32(c.edi);  // 004EEA9B mov edx, [edi]
    Push(c, c.ecx);  // 004EEA9D push ecx
    Push(c, c.edx);  // 004EEA9E push edx
    CallAt(c, R32(0x9221A4u), 0x004EEAA5);  // 004EEA9F call [0x009221A4]
    Push(c, 0x0u);  // 004EEAA5 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EEAAC);  // 004EEAA7 call 0x0011E4F0
    Push(c, c.esi);  // 004EEAAC push esi
    CallAt(c, R32(0x922540u), 0x004EEAB3);  // 004EEAAD call [0x00922540]
    c.ecx = R32(c.esp + 0x38u);  // 004EEAB3 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 004EEAB7 add esp, 0x18
    c.edi = Pop(c);  // 004EEABA pop edi
    W32(c.fs_base, c.ecx);  // 004EEABB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EEAC2 pop esi
    c.esp = c.esp + 0x24u;  // 004EEAC3 add esp, 0x24
    return Ret(c);  // 004EEAC6 ret
}

// BroLvl_kasspass_EndOn_GetAngles (004EF6A0): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetAngles (3 times), the script interface's Client_GetVelocity, the script interface's Player_Call24EBF0, Scr_WaitFrames
void BroLvl_kasspass_EndOn_GetAngles(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921DBCu);  // 004EF6A0 mov eax, [0x00921DBC]
    c.esp = c.esp - 0x54u;  // 004EF6A5 sub esp, 0x54
    ua = c.eax;
    Push(c, c.esi);  // 004EF6AA push esi
    if (ua != 0) {  // 004EF6AB jz 0x004EF6B2
        c.eax = c.eax + 0x4u;  // 004EF6AD add eax, 0x04
        goto loc_004EF6B4;  // 004EF6B0 jmp 0x004EF6B4
    }
    c.eax = 0u;  // 004EF6B2 xor eax, eax
loc_004EF6B4:
    c.eax = R32(c.eax);  // 004EF6B4 mov eax, [eax]
    Push(c, 0x3D4E1EEDu);  // 004EF6B6 push 0x3D4E1EED
    Push(c, c.eax);  // 004EF6BB push eax
    CallAt(c, R32(0x922188u), 0x004EF6C2);  // 004EF6BC call [0x00922188]
    c.esi = R32(c.esp + 0x64u);  // 004EF6C2 mov esi, [esp+0x64]
    c.eax = c.esp + 0x30u;  // 004EF6C6 lea eax, [esp+0x30]
    Push(c, c.esi);  // 004EF6CA push esi
    Push(c, c.eax);  // 004EF6CB push eax
    CallAt(c, R32(0x922BA0u), 0x004EF6D2);  // 004EF6CC call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 004EF6D2 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 004EF6D5 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 004EF6D7 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.edx);  // 004EF6DA mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 004EF6DE movss xmm0, dword ptr [esp+0x30]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004EF6E4 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004EF6EA movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x10u;  // 004EF6F2 add esp, 0x10
    W32(c.esp + 0x1Cu, c.ecx);  // 004EF6F5 mov [esp+0x1C], ecx
    W32(c.esp + 0x24u, c.eax);  // 004EF6F9 mov [esp+0x24], eax
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004EF6FD movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004EF703 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004EF709 movss [esp+0x18], xmm0
loc_004EF710:
    c.ecx = c.esp + 0x34u;  // 004EF710 lea ecx, [esp+0x34]
    Push(c, c.esi);  // 004EF714 push esi
    Push(c, c.ecx);  // 004EF715 push ecx
    CallAt(c, R32(0x922BA0u), 0x004EF71C);  // 004EF716 call [0x00922BA0]
    c.edx = R32(c.eax);  // 004EF71C mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004EF71E mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 004EF721 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 004EF725 mov edx, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 004EF728 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 004EF72C movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 004EF732 subss xmm0, [esp+0x0C]
    c.eax = c.esp + 0x48u;  // 004EF738 lea eax, [esp+0x48]
    Push(c, c.esi);  // 004EF73C push esi
    Push(c, c.eax);  // 004EF73D push eax
    W32(c.esp + 0x34u, c.edx);  // 004EF73E mov [esp+0x34], edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004EF742 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922BA0u), 0x004EF74E);  // 004EF748 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004EF74E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004EF750 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004EF753 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 004EF756 mov [esp+0x38], ecx
    c.ecx = R32(0x921DD0u);  // 004EF75A mov ecx, [0x00921DD0]
    W32(c.esp + 0x3Cu, c.edx);  // 004EF760 mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 004EF764 movss xmm0, dword ptr [esp+0x3C]
    Push(c, c.ecx);  // 004EF76A push ecx
    c.edx = c.esp + 0x60u;  // 004EF76B lea edx, [esp+0x60]
    Push(c, c.edx);  // 004EF76F push edx
    W32(c.esp + 0x48u, c.eax);  // 004EF770 mov [esp+0x48], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004EF774 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922800u), 0x004EF780);  // 004EF77A call [0x00922800]
    c.ecx = R32(c.eax);  // 004EF780 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 004EF782 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 004EF786 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x20u);  // 004EF789 mov ecx, [esp+0x20]
    W32(c.esp + 0x2Cu, c.edx);  // 004EF78D mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 004EF791 mov eax, [eax+0x08]
    c.edx = c.esp + 0x28u;  // 004EF794 lea edx, [esp+0x28]
    W32(c.esp + 0x30u, c.eax);  // 004EF798 mov [esp+0x30], eax
    c.eax = R32(0x921DD0u);  // 004EF79C mov eax, [0x00921DD0]
    W32(c.esp + 0x24u, c.ecx);  // 004EF7A1 mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 004EF7A5 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 004EF7AB addss xmm0, [esp+0x2C]
    Push(c, c.edx);  // 004EF7B1 push edx
    Push(c, c.eax);  // 004EF7B2 push eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004EF7B3 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9227FCu), 0x004EF7BF);  // 004EF7B9 call [0x009227FC]
    Push(c, 0x0u);  // 004EF7BF push 0x00
    CallAt(c, 0x0011E540, 0x004EF7C6);  // 004EF7C1 call 0x0011E540
    c.esp = c.esp + 0x24u;  // 004EF7C6 add esp, 0x24
    goto loc_004EF710;  // 004EF7C9 jmp 0x004EF710
}

// BroLvl_kasspass_GetEntArray_TriggerOn_e4_backgate_warn (004F0AC0): calls 0x4EFF10, the script interface's GScr_GetEntArray ("e4_backgate_warn"), BroScr_TriggerOn, the script interface's GScr_GetEntArray ("e4_backgate"), BroScr_TriggerOn; in an SEH frame, its script strings released
void BroLvl_kasspass_GetEntArray_TriggerOn_e4_backgate_warn(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004F0AC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F0AC6 push 0xFFFFFFFF
    Push(c, 0x3462ACu);  // 004F0AC8 push 0x3462AC
    Push(c, c.eax);  // 004F0ACD push eax
    c.eax = R32(0x921DBCu);  // 004F0ACE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 004F0AD3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004F0ADA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 004F0ADF push esi
    if (ua != 0) {  // 004F0AE0 jz 0x004F0AE7
        c.ecx = c.eax + 0x4u;  // 004F0AE2 lea ecx, [eax+0x04]
        goto loc_004F0AE9;  // 004F0AE5 jmp 0x004F0AE9
    }
    c.ecx = 0u;  // 004F0AE7 xor ecx, ecx
loc_004F0AE9:
    Push(c, c.ecx);  // 004F0AE9 push ecx
    c.ecx = R32(c.ecx);  // 004F0AEA mov ecx, [ecx]
    c.eax = c.esp;  // 004F0AEC mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F0AEE mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 004F0AF2 mov [eax], ecx
    CallAt(c, 0x004EFF10, 0x004F0AF9);  // 004F0AF4 call 0x004EFF10
    c.esp = c.esp + 0x4u;  // 004F0AF9 add esp, 0x04
    Push(c, 0x7FFEACu);  // 004F0AFC push 0x7FFEAC
    c.ecx = c.esp + 0x8u;  // 004F0B01 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F0B0A);  // 004F0B05 call 0x0011EB50
    Push(c, 0x0u);  // 004F0B0A push 0x00
    Push(c, 0x0u);  // 004F0B0C push 0x00
    Push(c, 0x0u);  // 004F0B0E push 0x00
    c.edx = c.esp + 0x10u;  // 004F0B10 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004F0B14 push 0xD786B4C
    Push(c, c.edx);  // 004F0B19 push edx
    W32(c.esp + 0x28u, 0x0u);  // 004F0B1A mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F0B28);  // 004F0B22 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F0B28 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004F0B2B lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004F0B2F mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F0B31 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F0B3E);  // 004F0B39 call 0x0011D640
    Push(c, c.ecx);  // 004F0B3E push ecx
    c.eax = c.esp;  // 004F0B3F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F0B41 mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004F0B45 mov [eax], esi
    CallAt(c, 0x0019B940, 0x004F0B4C);  // 004F0B47 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 004F0B4C add esp, 0x04
    Push(c, 0x7FFEA0u);  // 004F0B4F push 0x7FFEA0
    c.ecx = c.esp + 0xCu;  // 004F0B54 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F0B5D);  // 004F0B58 call 0x0011EB50
    Push(c, 0x0u);  // 004F0B5D push 0x00
    Push(c, 0x0u);  // 004F0B5F push 0x00
    Push(c, 0x0u);  // 004F0B61 push 0x00
    c.eax = c.esp + 0x14u;  // 004F0B63 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004F0B67 push 0xD786B4C
    Push(c, c.eax);  // 004F0B6C push eax
    W32(c.esp + 0x28u, 0x1u);  // 004F0B6D mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x004F0B7B);  // 004F0B75 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F0B7B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004F0B7E lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004F0B82 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F0B84 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F0B91);  // 004F0B8C call 0x0011D640
    Push(c, c.ecx);  // 004F0B91 push ecx
    c.eax = c.esp;  // 004F0B92 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F0B94 mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004F0B98 mov [eax], esi
    CallAt(c, 0x0019B940, 0x004F0B9F);  // 004F0B9A call 0x0019B940
    c.ecx = R32(c.esp + 0x10u);  // 004F0B9F mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004F0BA3 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 004F0BA6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F0BAD pop esi
    c.esp = c.esp + 0x14u;  // 004F0BAE add esp, 0x14
    return Ret(c);  // 004F0BB1 ret
}

// BroLvl_kasspass_GetAngles_GetOrigin (004F0BC0): calls the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_Wait, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_kasspass_GetAngles_GetOrigin(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 004F0BC0 sub esp, 0x30
    Push(c, c.ebx);  // 004F0BC3 push ebx
    c.ebx = R32(0x8C8618u);  // 004F0BC4 mov ebx, [0x008C8618]
    Push(c, c.esi);  // 004F0BCA push esi
    c.esi = R32(c.esp + 0x3Cu);  // 004F0BCB mov esi, [esp+0x3C]
    Push(c, c.edi);  // 004F0BCF push edi
    c.edi = R32(0x8C8624u);  // 004F0BD0 mov edi, [0x008C8624]
    c.eax = c.esp + 0x24u;  // 004F0BD6 lea eax, [esp+0x24]
    Push(c, c.esi);  // 004F0BDA push esi
    Push(c, c.eax);  // 004F0BDB push eax
    CallAt(c, R32(0x922BA0u), 0x004F0BE2);  // 004F0BDC call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004F0BE2 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 004F0BE4 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F0BE8 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 004F0BEB mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 004F0BEF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 004F0BF2 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 004F0BF6 push esi
    Push(c, c.ecx);  // 004F0BF7 push ecx
    W32(c.esp + 0x24u, c.eax);  // 004F0BF8 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x004F0C02);  // 004F0BFC call [0x00922B20]
    c.edx = R32(c.eax);  // 004F0C02 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 004F0C04 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F0C08 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 004F0C0B mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F0C0F mov edx, [eax+0x08]
    Push(c, c.edi);  // 004F0C12 push edi
    c.eax = c.esp + 0x20u;  // 004F0C13 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004F0C17 push eax
    c.ecx = c.esp + 0x30u;  // 004F0C18 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004F0C1C push ecx
    Push(c, 0x54E3B2B6u);  // 004F0C1D push 0x54E3B2B6
    Push(c, c.esi);  // 004F0C22 push esi
    W32(c.esp + 0x44u, c.edx);  // 004F0C23 mov [esp+0x44], edx
    CallAt(c, R32(0x9224C0u), 0x004F0C2D);  // 004F0C27 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 004F0C2D add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 004F0C30 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004F0C35 push eax
    Push(c, c.ecx);  // 004F0C36 push ecx
    c.eax = c.esp;  // 004F0C37 mov eax, esp
    W32(c.eax, c.esi);  // 004F0C39 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F0C40);  // 004F0C3B call 0x0011E570
    Push(c, 0x3F000000u);  // 004F0C40 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004F0C4A);  // 004F0C45 call 0x0011E4F0
    c.edx = c.esp + 0x3Cu;  // 004F0C4A lea edx, [esp+0x3C]
    Push(c, c.esi);  // 004F0C4E push esi
    Push(c, c.edx);  // 004F0C4F push edx
    CallAt(c, R32(0x922BA0u), 0x004F0C56);  // 004F0C50 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004F0C56 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004F0C58 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F0C5C mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 004F0C5F mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004F0C63 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 004F0C66 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 004F0C6A push esi
    Push(c, c.ecx);  // 004F0C6B push ecx
    W32(c.esp + 0x3Cu, c.eax);  // 004F0C6C mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x004F0C76);  // 004F0C70 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F0C76 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 004F0C78 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F0C7C mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 004F0C7F mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F0C83 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 004F0C86 push ebx
    c.eax = c.esp + 0x38u;  // 004F0C87 lea eax, [esp+0x38]
    Push(c, c.eax);  // 004F0C8B push eax
    c.ecx = c.esp + 0x30u;  // 004F0C8C lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004F0C90 push ecx
    Push(c, 0x54E3B2B6u);  // 004F0C91 push 0x54E3B2B6
    Push(c, c.esi);  // 004F0C96 push esi
    W32(c.esp + 0x44u, c.edx);  // 004F0C97 mov [esp+0x44], edx
    CallAt(c, R32(0x9224C0u), 0x004F0CA1);  // 004F0C9B call [0x009224C0]
    c.esp = c.esp + 0x30u;  // 004F0CA1 add esp, 0x30
    c.eax = 0x54E3B2B6u;  // 004F0CA4 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004F0CA9 push eax
    Push(c, c.ecx);  // 004F0CAA push ecx
    c.eax = c.esp;  // 004F0CAB mov eax, esp
    W32(c.eax, c.esi);  // 004F0CAD mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F0CB4);  // 004F0CAF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F0CB4 add esp, 0x08
    c.edi = Pop(c);  // 004F0CB7 pop edi
    c.esi = Pop(c);  // 004F0CB8 pop esi
    c.ebx = Pop(c);  // 004F0CB9 pop ebx
    c.esp = c.esp + 0x30u;  // 004F0CBA add esp, 0x30
    return Ret(c);  // 004F0CBD ret
}

// BroLvl_kasspass_EndOnString_IsSentient_death (004F4250): calls Scr_EndOnString ("death"), the script interface's GScr_IsSentient, the script interface's GScr_IsAlive, ScrField_C8CE86D6_KASSPASS (2 times), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Ent_Set29C, the script interface's ScrEnt_GetHealth, ScrCall_ScrEnt_GetOrigin, the script interface's GScr_DoDamage
void BroLvl_kasspass_EndOnString_IsSentient_death(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 004F4250 sub esp, 0x10
    Push(c, c.esi);  // 004F4253 push esi
    c.esi = R32(c.esp + 0x18u);  // 004F4254 mov esi, [esp+0x18]
    Push(c, c.edi);  // 004F4258 push edi
    Push(c, 0x831F60u);  // 004F4259 push 0x831F60
    Push(c, c.ecx);  // 004F425E push ecx
    c.eax = c.esp;  // 004F425F mov eax, esp
    W32(c.eax, c.esi);  // 004F4261 mov [eax], esi
    CallAt(c, 0x0011D930, 0x004F4268);  // 004F4263 call 0x0011D930
    Push(c, c.esi);  // 004F4268 push esi
    CallAt(c, R32(0x922220u), 0x004F426F);  // 004F4269 call [0x00922220]
    c.esp = c.esp + 0xCu;  // 004F426F add esp, 0x0C
    if (c.eax == 0) goto loc_004F4327;  // 004F4274 jz 0x004F4327
    Push(c, c.esi);  // 004F427A push esi
    CallAt(c, R32(0x922210u), 0x004F4281);  // 004F427B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004F4281 add esp, 0x04
    if (c.eax == 0) goto loc_004F4327;  // 004F4286 jz 0x004F4327
    Push(c, c.ecx);  // 004F428C push ecx
    c.eax = c.esp;  // 004F428D mov eax, esp
    W32(c.eax, c.esi);  // 004F428F mov [eax], esi
    CallAt(c, 0x004F2E90, 0x004F4296);  // 004F4291 call 0x004F2E90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004F4296 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004F4298 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_004F4327;  // 004F429D jnz 0x004F4327
    Push(c, c.ecx);  // 004F42A3 push ecx
    c.eax = c.esp;  // 004F42A4 mov eax, esp
    W32(c.eax, c.esi);  // 004F42A6 mov [eax], esi
    CallAt(c, 0x004F2E90, 0x004F42AD);  // 004F42A8 call 0x004F2E90
    c.ecx = R32(c.esp + 0x28u);  // 004F42AD mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 004F42B1 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 004F42B4 mov byte ptr [eax], 0x01
    W32(c.esp + 0x8u, c.ecx);  // 004F42B7 mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 004F42BB movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 004F42C8 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004F42CC jnp 0x004F42E0
        Push(c, c.ecx);  // 004F42CE push ecx
        CallAt(c, R32(0x922230u), 0x004F42D5);  // 004F42CF call [0x00922230]
        FstpF(c, c.esp);  // 004F42D5 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x004F42DD);  // 004F42D8 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004F42DD add esp, 0x04
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 004F42E0 mov al, byte ptr [esp+0x20]
    if ((c.eax & 0xFF) == uint32_t(R8(0x922ED0u))) goto loc_004F4327;  // 004F42EA jz 0x004F4327
    Push(c, 0x1u);  // 004F42EC push 0x01
    Push(c, c.esi);  // 004F42EE push esi
    CallAt(c, R32(0x92255Cu), 0x004F42F5);  // 004F42EF call [0x0092255C]
    Push(c, c.esi);  // 004F42F5 push esi
    CallAt(c, R32(0x922B90u), 0x004F42FC);  // 004F42F6 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 004F42FC add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004F42FF lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004F4303 push ecx
    c.ecx = c.esp + 0x20u;  // 004F4304 lea ecx, [esp+0x20]
    c.edi = c.eax;  // 004F4308 mov edi, eax
    CallAt(c, 0x00119DA0, 0x004F430F);  // 004F430A call 0x00119DA0
    Push(c, c.eax);  // 004F430F push eax
    Push(c, c.ecx);  // 004F4310 push ecx
    c.edi = c.edi + 0x32u;  // 004F4311 add edi, 0x32
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 004F4314 cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 004F4318 movss [esp], xmm0
    Push(c, c.esi);  // 004F431D push esi
    CallAt(c, R32(0x922558u), 0x004F4324);  // 004F431E call [0x00922558]
    c.esp = c.esp + 0xCu;  // 004F4324 add esp, 0x0C
loc_004F4327:
    c.edi = Pop(c);  // 004F4327 pop edi
    c.esi = Pop(c);  // 004F4328 pop esi
    c.esp = c.esp + 0x10u;  // 004F4329 add esp, 0x10
    return Ret(c);  // 004F432C ret
}

// BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find (004F4330): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_SetFlaggedAnimKnobAll, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set
void BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find(X86Context& c) {
    Push(c, c.esi);  // 004F4330 push esi
    Push(c, c.edi);  // 004F4331 push edi
    c.edi = R32(c.esp + 0xCu);  // 004F4332 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 004F4336 push edi
    CallAt(c, 0x0011DB20, 0x004F433C);  // 004F4337 call 0x0011DB20
    c.esi = c.eax;  // 004F433C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F433E add esp, 0x04
    if (c.esi == 0) {  // 004F4343 jnz 0x004F434A
        c.esi = 0x922E94u;  // 004F4345 mov esi, 0x922E94
    }
    Push(c, 0x801B0287u);  // 004F434A push 0x801B0287
    c.ecx = c.esi;  // 004F434F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F4356);  // 004F4351 call 0x0011DB70
    if (c.eax == 0) {  // 004F4358 jnz 0x004F4374
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F435A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 004F435F mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 004F4363 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004F4367 push ecx
        Push(c, 0x801B0287u);  // 004F4368 push 0x801B0287
        c.ecx = c.esi;  // 004F436D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F4374);  // 004F436F call 0x0011EA10
    }
    Push(c, 0x1u);  // 004F4374 push 0x01
    Push(c, 0x3F800000u);  // 004F4376 push 0x3F800000
    W8(c.eax, uint8_t(0x1u));  // 004F437B mov byte ptr [eax], 0x01
    c.edx = R32(0x921DBCu);  // 004F437E mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 004F4384 mov eax, [edx+0x898]
    c.ecx = R32(0x8C8774u);  // 004F438A mov ecx, [0x008C8774]
    c.edx = R32(0x8C878Cu);  // 004F4390 mov edx, [0x008C878C]
    Push(c, 0x3E4CCCCDu);  // 004F4396 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 004F439B push 0x3F800000
    Push(c, c.ecx);  // 004F43A0 push ecx
    Push(c, c.edx);  // 004F43A1 push edx
    Push(c, 0x1AD8332Fu);  // 004F43A2 push 0x1AD8332F
    Push(c, c.eax);  // 004F43A7 push eax
    CallAt(c, R32(0x9225E4u), 0x004F43AE);  // 004F43A8 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 004F43AE add esp, 0x20
    c.eax = 0x1AD8332Fu;  // 004F43B1 mov eax, 0x1AD8332F
    Push(c, c.eax);  // 004F43B6 push eax
    Push(c, c.ecx);  // 004F43B7 push ecx
    c.ecx = R32(0x921DBCu);  // 004F43B8 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x898u);  // 004F43BE mov edx, [ecx+0x898]
    c.eax = c.esp;  // 004F43C4 mov eax, esp
    W32(c.eax, c.edx);  // 004F43C6 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F43CD);  // 004F43C8 call 0x0011E570
    Push(c, c.edi);  // 004F43CD push edi
    CallAt(c, 0x0011DB20, 0x004F43D3);  // 004F43CE call 0x0011DB20
    c.esi = c.eax;  // 004F43D3 mov esi, eax
    c.esp = c.esp + 0xCu;  // 004F43D5 add esp, 0x0C
    if (c.esi == 0) {  // 004F43DA jnz 0x004F43E1
        c.esi = 0x922E94u;  // 004F43DC mov esi, 0x922E94
    }
    Push(c, 0x801B0287u);  // 004F43E1 push 0x801B0287
    c.ecx = c.esi;  // 004F43E6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F43ED);  // 004F43E8 call 0x0011DB70
    if (c.eax == 0) {  // 004F43EF jnz 0x004F440B
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F43F1 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 004F43F6 mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 004F43FA mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004F43FE push ecx
        Push(c, 0x801B0287u);  // 004F43FF push 0x801B0287
        c.ecx = c.esi;  // 004F4404 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F440B);  // 004F4406 call 0x0011EA10
    }
    c.edi = Pop(c);  // 004F440B pop edi
    W8(c.eax, uint8_t(0x0u));  // 004F440C mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 004F440F pop esi
    return Ret(c);  // 004F4410 ret
}

// BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_4F4420 (004F4420): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_SetFlaggedAnimKnobAll, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set (the same code as BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find, 0x004F4330, of KASSPASS)
void BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_4F4420(X86Context& c) {
    Push(c, c.esi);  // 004F4420 push esi
    Push(c, c.edi);  // 004F4421 push edi
    c.edi = R32(c.esp + 0xCu);  // 004F4422 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 004F4426 push edi
    CallAt(c, 0x0011DB20, 0x004F442C);  // 004F4427 call 0x0011DB20
    c.esi = c.eax;  // 004F442C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F442E add esp, 0x04
    if (c.esi == 0) {  // 004F4433 jnz 0x004F443A
        c.esi = 0x922E94u;  // 004F4435 mov esi, 0x922E94
    }
    Push(c, 0x801B0287u);  // 004F443A push 0x801B0287
    c.ecx = c.esi;  // 004F443F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F4446);  // 004F4441 call 0x0011DB70
    if (c.eax == 0) {  // 004F4448 jnz 0x004F4464
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F444A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 004F444F mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 004F4453 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004F4457 push ecx
        Push(c, 0x801B0287u);  // 004F4458 push 0x801B0287
        c.ecx = c.esi;  // 004F445D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F4464);  // 004F445F call 0x0011EA10
    }
    Push(c, 0x1u);  // 004F4464 push 0x01
    Push(c, 0x3F800000u);  // 004F4466 push 0x3F800000
    W8(c.eax, uint8_t(0x1u));  // 004F446B mov byte ptr [eax], 0x01
    c.edx = R32(0x921DBCu);  // 004F446E mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 004F4474 mov eax, [edx+0x898]
    c.ecx = R32(0x8C8774u);  // 004F447A mov ecx, [0x008C8774]
    c.edx = R32(0x8C878Cu);  // 004F4480 mov edx, [0x008C878C]
    Push(c, 0x3E4CCCCDu);  // 004F4486 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 004F448B push 0x3F800000
    Push(c, c.ecx);  // 004F4490 push ecx
    Push(c, c.edx);  // 004F4491 push edx
    Push(c, 0x1AD8332Fu);  // 004F4492 push 0x1AD8332F
    Push(c, c.eax);  // 004F4497 push eax
    CallAt(c, R32(0x9225E4u), 0x004F449E);  // 004F4498 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 004F449E add esp, 0x20
    c.eax = 0x1AD8332Fu;  // 004F44A1 mov eax, 0x1AD8332F
    Push(c, c.eax);  // 004F44A6 push eax
    Push(c, c.ecx);  // 004F44A7 push ecx
    c.ecx = R32(0x921DBCu);  // 004F44A8 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x898u);  // 004F44AE mov edx, [ecx+0x898]
    c.eax = c.esp;  // 004F44B4 mov eax, esp
    W32(c.eax, c.edx);  // 004F44B6 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F44BD);  // 004F44B8 call 0x0011E570
    Push(c, c.edi);  // 004F44BD push edi
    CallAt(c, 0x0011DB20, 0x004F44C3);  // 004F44BE call 0x0011DB20
    c.esi = c.eax;  // 004F44C3 mov esi, eax
    c.esp = c.esp + 0xCu;  // 004F44C5 add esp, 0x0C
    if (c.esi == 0) {  // 004F44CA jnz 0x004F44D1
        c.esi = 0x922E94u;  // 004F44CC mov esi, 0x922E94
    }
    Push(c, 0x801B0287u);  // 004F44D1 push 0x801B0287
    c.ecx = c.esi;  // 004F44D6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F44DD);  // 004F44D8 call 0x0011DB70
    if (c.eax == 0) {  // 004F44DF jnz 0x004F44FB
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F44E1 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 004F44E6 mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 004F44EA mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004F44EE push ecx
        Push(c, 0x801B0287u);  // 004F44EF push 0x801B0287
        c.ecx = c.esi;  // 004F44F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F44FB);  // 004F44F6 call 0x0011EA10
    }
    c.edi = Pop(c);  // 004F44FB pop edi
    W8(c.eax, uint8_t(0x0u));  // 004F44FC mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 004F44FF pop esi
    return Ret(c);  // 004F4500 ret
}

// BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_4F4510 (004F4510): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_SetFlaggedAnimKnobAll, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set (the same code as BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find, 0x004F4330, of KASSPASS)
void BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_4F4510(X86Context& c) {
    Push(c, c.esi);  // 004F4510 push esi
    Push(c, c.edi);  // 004F4511 push edi
    c.edi = R32(c.esp + 0xCu);  // 004F4512 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 004F4516 push edi
    CallAt(c, 0x0011DB20, 0x004F451C);  // 004F4517 call 0x0011DB20
    c.esi = c.eax;  // 004F451C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F451E add esp, 0x04
    if (c.esi == 0) {  // 004F4523 jnz 0x004F452A
        c.esi = 0x922E94u;  // 004F4525 mov esi, 0x922E94
    }
    Push(c, 0x801B0287u);  // 004F452A push 0x801B0287
    c.ecx = c.esi;  // 004F452F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F4536);  // 004F4531 call 0x0011DB70
    if (c.eax == 0) {  // 004F4538 jnz 0x004F4554
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F453A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 004F453F mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 004F4543 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004F4547 push ecx
        Push(c, 0x801B0287u);  // 004F4548 push 0x801B0287
        c.ecx = c.esi;  // 004F454D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F4554);  // 004F454F call 0x0011EA10
    }
    Push(c, 0x1u);  // 004F4554 push 0x01
    Push(c, 0x3F800000u);  // 004F4556 push 0x3F800000
    W8(c.eax, uint8_t(0x1u));  // 004F455B mov byte ptr [eax], 0x01
    c.edx = R32(0x921DBCu);  // 004F455E mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 004F4564 mov eax, [edx+0x898]
    c.ecx = R32(0x8C8774u);  // 004F456A mov ecx, [0x008C8774]
    c.edx = R32(0x8C8798u);  // 004F4570 mov edx, [0x008C8798]
    Push(c, 0x3E4CCCCDu);  // 004F4576 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 004F457B push 0x3F800000
    Push(c, c.ecx);  // 004F4580 push ecx
    Push(c, c.edx);  // 004F4581 push edx
    Push(c, 0x1AD8332Fu);  // 004F4582 push 0x1AD8332F
    Push(c, c.eax);  // 004F4587 push eax
    CallAt(c, R32(0x9225E4u), 0x004F458E);  // 004F4588 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 004F458E add esp, 0x20
    c.eax = 0x1AD8332Fu;  // 004F4591 mov eax, 0x1AD8332F
    Push(c, c.eax);  // 004F4596 push eax
    Push(c, c.ecx);  // 004F4597 push ecx
    c.ecx = R32(0x921DBCu);  // 004F4598 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x898u);  // 004F459E mov edx, [ecx+0x898]
    c.eax = c.esp;  // 004F45A4 mov eax, esp
    W32(c.eax, c.edx);  // 004F45A6 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F45AD);  // 004F45A8 call 0x0011E570
    Push(c, c.edi);  // 004F45AD push edi
    CallAt(c, 0x0011DB20, 0x004F45B3);  // 004F45AE call 0x0011DB20
    c.esi = c.eax;  // 004F45B3 mov esi, eax
    c.esp = c.esp + 0xCu;  // 004F45B5 add esp, 0x0C
    if (c.esi == 0) {  // 004F45BA jnz 0x004F45C1
        c.esi = 0x922E94u;  // 004F45BC mov esi, 0x922E94
    }
    Push(c, 0x801B0287u);  // 004F45C1 push 0x801B0287
    c.ecx = c.esi;  // 004F45C6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F45CD);  // 004F45C8 call 0x0011DB70
    if (c.eax == 0) {  // 004F45CF jnz 0x004F45EB
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F45D1 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 004F45D6 mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 004F45DA mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004F45DE push ecx
        Push(c, 0x801B0287u);  // 004F45DF push 0x801B0287
        c.ecx = c.esi;  // 004F45E4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F45EB);  // 004F45E6 call 0x0011EA10
    }
    c.edi = Pop(c);  // 004F45EB pop edi
    W8(c.eax, uint8_t(0x0u));  // 004F45EC mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 004F45EF pop esi
    return Ret(c);  // 004F45F0 ret
}

// BroLvl_kasspass_EndOn_WaitTill_KPA_ADDL22_HAS_Holdemback (004F6780): calls the script interface's Scr_EndOn, Scr_WaitTill, Scr_Wait, BroLvl_kasserine_pass_PlayDialogWithNotify ("KPA_ADDL22_HAS_Holdemback"), Scr_WaitTill, Scr_Wait, BroLvl_kasserine_pass_PlayDialogWithNotify ("KPA_ADDL23_HAS_DammitKeep")
void BroLvl_kasspass_EndOn_WaitTill_KPA_ADDL22_HAS_Holdemback(X86Context& c) {
    Push(c, c.ecx);  // 004F6780 push ecx
    c.eax = R32(0x921DBCu);  // 004F6781 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F6788 jz 0x004F678F
        c.eax = c.eax + 0x4u;  // 004F678A add eax, 0x04
        goto loc_004F6791;  // 004F678D jmp 0x004F6791
    }
    c.eax = 0u;  // 004F678F xor eax, eax
loc_004F6791:
    c.eax = R32(c.eax);  // 004F6791 mov eax, [eax]
    Push(c, 0x9B55953Au);  // 004F6793 push 0x9B55953A
    Push(c, c.eax);  // 004F6798 push eax
    CallAt(c, R32(0x922188u), 0x004F679F);  // 004F6799 call [0x00922188]
    c.eax = R32(0x921DBCu);  // 004F679F mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F67A4 add esp, 0x08
    if (c.eax != 0) {  // 004F67A9 jz 0x004F67B0
        c.ecx = c.eax + 0x4u;  // 004F67AB lea ecx, [eax+0x04]
        goto loc_004F67B2;  // 004F67AE jmp 0x004F67B2
    }
    c.ecx = 0u;  // 004F67B0 xor ecx, ecx
loc_004F67B2:
    c.eax = 0x72F5FEECu;  // 004F67B2 mov eax, 0x72F5FEEC
    Push(c, c.eax);  // 004F67B7 push eax
    Push(c, c.ecx);  // 004F67B8 push ecx
    c.ecx = R32(c.ecx);  // 004F67B9 mov ecx, [ecx]
    c.eax = c.esp;  // 004F67BB mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F67BD mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 004F67C1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F67C8);  // 004F67C3 call 0x0011E570
    Push(c, 0x3F800000u);  // 004F67C8 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004F67D2);  // 004F67CD call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004F67D2 add esp, 0x08
    W32(c.esp + 0x4u, c.esp);  // 004F67D5 mov [esp+0x04], esp
    c.eax = c.esp;  // 004F67D9 mov eax, esp
    Push(c, c.ecx);  // 004F67DB push ecx
    c.ecx = c.esp;  // 004F67DC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F67DE mov [esp+0x08], esp
    Push(c, 0x8004C0u);  // 004F67E2 push 0x8004C0
    W8(c.eax, uint8_t(0x0u));  // 004F67E7 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004F67EF);  // 004F67EA call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F67EF mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 004F67F5 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 004F67F6 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 004F67FC mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F67FE mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004F6802 mov [eax], ecx
    CallAt(c, 0x004F4900, 0x004F6809);  // 004F6804 call 0x004F4900
    c.eax = R32(0x921DBCu);  // 004F6809 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004F680E add esp, 0x0C
    if (c.eax != 0) {  // 004F6813 jz 0x004F681A
        c.ecx = c.eax + 0x4u;  // 004F6815 lea ecx, [eax+0x04]
        goto loc_004F681C;  // 004F6818 jmp 0x004F681C
    }
    c.ecx = 0u;  // 004F681A xor ecx, ecx
loc_004F681C:
    c.edx = R32(c.ecx);  // 004F681C mov edx, [ecx]
    c.eax = 0x72F5FEECu;  // 004F681E mov eax, 0x72F5FEEC
    Push(c, c.eax);  // 004F6823 push eax
    Push(c, c.ecx);  // 004F6824 push ecx
    c.eax = c.esp;  // 004F6825 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F6827 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 004F682B mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F6832);  // 004F682D call 0x0011E570
    Push(c, 0x3F800000u);  // 004F6832 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004F683C);  // 004F6837 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004F683C add esp, 0x08
    W32(c.esp + 0x4u, c.esp);  // 004F683F mov [esp+0x04], esp
    c.eax = c.esp;  // 004F6843 mov eax, esp
    Push(c, c.ecx);  // 004F6845 push ecx
    c.ecx = c.esp;  // 004F6846 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F6848 mov [esp+0x08], esp
    Push(c, 0x8004A4u);  // 004F684C push 0x8004A4
    W8(c.eax, uint8_t(0x0u));  // 004F6851 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004F6859);  // 004F6854 call 0x0011EB50
    Push(c, c.ecx);  // 004F6859 push ecx
    c.ecx = R32(0x921DBCu);  // 004F685A mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x848u);  // 004F6860 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 004F6866 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F6868 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004F686C mov [eax], edx
    CallAt(c, 0x004F4900, 0x004F6873);  // 004F686E call 0x004F4900
    c.esp = c.esp + 0x10u;  // 004F6873 add esp, 0x10
    return Ret(c);  // 004F6876 ret
}

// BroLvl_kasserine_pass_CrateAttachDetach (004FF000): calls Scr_WaitTillOutputStr_ORAN ("p_lvl_crate_small", "tag_weapon_right"), the script interface's GScr_Attach ("detach"), the script interface's GScr_DetachEx ("attach"); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_CrateAttachDetach(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FF000 push 0xFFFFFFFF
    Push(c, 0x346FD6u);  // 004FF002 push 0x346FD6
    c.eax = R32(c.fs_base);  // 004FF007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FF00D push eax
    W32(c.fs_base, c.esp);  // 004FF00E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004FF015 sub esp, 0x0C
    Push(c, c.ebx);  // 004FF018 push ebx
    Push(c, c.ebp);  // 004FF019 push ebp
    Push(c, c.esi);  // 004FF01A push esi
    Push(c, c.edi);  // 004FF01B push edi
    c.edi = 0u;  // 004FF01C xor edi, edi
    Push(c, c.edi);  // 004FF01E push edi
    c.ecx = c.esp + 0x14u;  // 004FF01F lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x004FF028);  // 004FF023 call 0x0011D5D0
    c.esi = R32(c.esp + 0x2Cu);  // 004FF028 mov esi, [esp+0x2C]
    W32(c.esp + 0x24u, c.edi);  // 004FF02C mov [esp+0x24], edi
    c.ebp = 0x54E3B2B6u;  // 004FF030 mov ebp, 0x54E3B2B6
    c.ebx = 0x1u;  // 004FF035 mov ebx, 0x01
    c.ebx = c.ebx;  // 004FF03A lea ebx, [ebx]
loc_004FF040:
    Push(c, 0x800B24u);  // 004FF040 push 0x800B24
    c.ecx = c.esp + 0x18u;  // 004FF045 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004FF04E);  // 004FF049 call 0x0011EB50
    Push(c, 0x831E14u);  // 004FF04E push 0x831E14
    c.ecx = c.esp + 0x30u;  // 004FF053 lea ecx, [esp+0x30]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 004FF057 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011EB50, 0x004FF060);  // 004FF05B call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004FF060 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004FF064 push eax
    Push(c, c.ebp);  // 004FF065 push ebp
    Push(c, c.ecx);  // 004FF066 push ecx
    c.eax = c.esp;  // 004FF067 mov eax, esp
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 004FF069 mov byte ptr [esp+0x30], 0x02
    W32(c.esp + 0x24u, c.esp);  // 004FF06E mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004FF072 mov [eax], esi
    CallAt(c, 0x004B14F0, 0x004FF079);  // 004FF074 call 0x004B14F0
    c.eax = R32(c.esp + 0x1Cu);  // 004FF079 mov eax, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 004FF07D add esp, 0x0C
    if (c.eax == 0) goto loc_004FF0ED;  // 004FF082 jz 0x004FF0ED
    c.ecx = c.esp + 0x10u;  // 004FF084 lea ecx, [esp+0x10]
    Push(c, 0x800B1Cu);  // 004FF088 push 0x800B1C
    Push(c, c.ecx);  // 004FF08D push ecx
    CallAt(c, 0x0011D7C0, 0x004FF093);  // 004FF08E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004FF093 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004FF0B4;  // 004FF098 jz 0x004FF0B4
    if (c.edi != c.ebx) goto loc_004FF0B4;  // 004FF09C jnz 0x004FF0B4
    c.edx = c.esp + 0x2Cu;  // 004FF09E lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004FF0A2 push edx
    c.eax = c.esp + 0x18u;  // 004FF0A3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004FF0A7 push eax
    Push(c, c.esi);  // 004FF0A8 push esi
    CallAt(c, R32(0x9224D8u), 0x004FF0AF);  // 004FF0A9 call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 004FF0AF add esp, 0x0C
    c.edi = 0u;  // 004FF0B2 xor edi, edi
loc_004FF0B4:
    c.eax = R32(c.esp + 0x10u);  // 004FF0B4 mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_004FF0ED;  // 004FF0BA jz 0x004FF0ED
    c.ecx = c.esp + 0x10u;  // 004FF0BC lea ecx, [esp+0x10]
    Push(c, 0x800B14u);  // 004FF0C0 push 0x800B14
    Push(c, c.ecx);  // 004FF0C5 push ecx
    CallAt(c, 0x0011D7C0, 0x004FF0CB);  // 004FF0C6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004FF0CB add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004FF0ED;  // 004FF0D0 jz 0x004FF0ED
    if (c.edi != 0) goto loc_004FF0ED;  // 004FF0D4 jnz 0x004FF0ED
    Push(c, c.edi);  // 004FF0D6 push edi
    c.edx = c.esp + 0x30u;  // 004FF0D7 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004FF0DB push edx
    c.eax = c.esp + 0x1Cu;  // 004FF0DC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004FF0E0 push eax
    Push(c, c.esi);  // 004FF0E1 push esi
    CallAt(c, R32(0x9224D0u), 0x004FF0E8);  // 004FF0E2 call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 004FF0E8 add esp, 0x10
    c.edi = c.ebx;  // 004FF0EB mov edi, ebx
loc_004FF0ED:
    c.ecx = c.esp + 0x2Cu;  // 004FF0ED lea ecx, [esp+0x2C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 004FF0F1 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x004FF0FA);  // 004FF0F5 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FF0FA lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004FF0FE mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004FF108);  // 004FF103 call 0x0011D640
    goto loc_004FF040;  // 004FF108 jmp 0x004FF040
}

// BroLvl_kasserine_pass_SpawnKelly (00504270): calls the script interface's GScr_GetEntArray ("kelly"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Ent_Set29C, Scr_HashName ("done_spawning_kelly"), the script interface's Scr_QueueNotify (notify hash 0xFFFFFFFF); threads of BroScr_MagicBulletShieldDefault; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_SpawnKelly(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00504270 push 0xFFFFFFFF
    Push(c, 0x3474A0u);  // 00504272 push 0x3474A0
    c.eax = R32(c.fs_base);  // 00504277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050427D push eax
    W32(c.fs_base, c.esp);  // 0050427E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00504285 sub esp, 0x08
    Push(c, c.esi);  // 00504288 push esi
    Push(c, 0x7F6024u);  // 00504289 push 0x7F6024
    c.ecx = c.esp + 0x8u;  // 0050428E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00504297);  // 00504292 call 0x0011EB50
    Push(c, 0x0u);  // 00504297 push 0x00
    Push(c, 0x0u);  // 00504299 push 0x00
    Push(c, 0x0u);  // 0050429B push 0x00
    c.eax = c.esp + 0x10u;  // 0050429D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005042A1 push 0xD786B4C
    Push(c, c.eax);  // 005042A6 push eax
    W32(c.esp + 0x28u, 0x0u);  // 005042A7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x005042B5);  // 005042AF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005042B5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005042B8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005042BC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005042BE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005042CB);  // 005042C6 call 0x0011D640
    Push(c, 0x0u);  // 005042CB push 0x00
    Push(c, c.esi);  // 005042CD push esi
    CallAt(c, R32(0x922520u), 0x005042D4);  // 005042CE call [0x00922520]
    c.ecx = R32(0x921DBCu);  // 005042D4 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 005042DA add esp, 0x08
    W32(c.ecx + 0x840u, c.eax);  // 005042DD mov [ecx+0x840], eax
    c.edx = R32(0x921DBCu);  // 005042E3 mov edx, [0x00921DBC]
    Push(c, 0x7F6000u);  // 005042E9 push 0x7F6000
    Push(c, c.ecx);  // 005042EE push ecx
    c.ecx = R32(c.edx + 0x840u);  // 005042EF mov ecx, [edx+0x840]
    c.eax = c.esp;  // 005042F5 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005042F7 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 005042FB mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00504302);  // 005042FD call 0x0011E750
    c.edx = R32(0x921DBCu);  // 00504302 mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x840u);  // 00504308 mov esi, [edx+0x840]
    Push(c, 0xCu);  // 0050430E push 0x0C
    CallAt(c, R32(0x922928u), 0x00504316);  // 00504310 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00504316 add esp, 0x0C
    if (c.eax != 0) {  // 0050431B jz 0x0050432F
        W32(c.eax, 0x7F5BA0u);  // 0050431D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 00504323 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 0050432A mov [eax+0x08], esi
        goto loc_00504331;  // 0050432D jmp 0x00504331
    }
    c.eax = 0u;  // 0050432F xor eax, eax
loc_00504331:
    Push(c, 0x0u);  // 00504331 push 0x00
    Push(c, c.eax);  // 00504333 push eax
    Push(c, c.esi);  // 00504334 push esi
    Push(c, 0x0u);  // 00504335 push 0x00
    Push(c, 0x0u);  // 00504337 push 0x00
    Push(c, 0x0u);  // 00504339 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00504341);  // 0050433B call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00504341 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x840u);  // 00504346 mov ecx, [eax+0x840]
    Push(c, 0x0u);  // 0050434C push 0x00
    Push(c, c.ecx);  // 0050434E push ecx
    CallAt(c, R32(0x92255Cu), 0x00504355);  // 0050434F call [0x0092255C]
    c.eax = R32(0x921DBCu);  // 00504355 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 0050435A add esp, 0x20
    if (c.eax != 0) {  // 0050435F jz 0x00504366
        c.esi = c.eax + 0x4u;  // 00504361 lea esi, [eax+0x04]
        goto loc_00504368;  // 00504364 jmp 0x00504368
    }
    c.esi = 0u;  // 00504366 xor esi, esi
loc_00504368:
    c.edx = c.esp + 0x8u;  // 00504368 lea edx, [esp+0x08]
    Push(c, 0x801034u);  // 0050436C push 0x801034
    Push(c, c.edx);  // 00504371 push edx
    CallAt(c, 0x0011D890, 0x00504377);  // 00504372 call 0x0011D890
    c.eax = R32(c.eax);  // 00504377 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00504379 mov ecx, [esi]
    Push(c, c.eax);  // 0050437B push eax
    Push(c, c.ecx);  // 0050437C push ecx
    CallAt(c, R32(0x9221A4u), 0x00504383);  // 0050437D call [0x009221A4]
    c.ecx = R32(c.esp + 0x1Cu);  // 00504383 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 00504387 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 0050438A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00504391 pop esi
    c.esp = c.esp + 0x14u;  // 00504392 add esp, 0x14
    return Ret(c);  // 00504395 ret
}

// BroLvl_kasspass_GetZoneAtPoint_WaitOnObject_gate_to_the_death_bowl (005044D0): calls the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, Scr_GetEntArray ("gate_to_the_death_bowl"), DynArray_Resize, the script interface's GScr_Delete, Scr_Free; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_GetZoneAtPoint_WaitOnObject_gate_to_the_death_bowl(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005044D0 push 0xFFFFFFFF
    Push(c, 0x3474CCu);  // 005044D2 push 0x3474CC
    c.eax = R32(c.fs_base);  // 005044D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005044DD push eax
    W32(c.fs_base, c.esp);  // 005044DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005044E5 sub esp, 0x10
    Push(c, c.ebx);  // 005044E8 push ebx
    Push(c, c.esi);  // 005044E9 push esi
    c.ebx = 0u;  // 005044EA xor ebx, ebx
    Push(c, c.ebx);  // 005044EC push ebx
    Push(c, 0x462AA000u);  // 005044ED push 0x462AA000
    Push(c, 0x45BA4000u);  // 005044F2 push 0x45BA4000
    CallAt(c, R32(0x92249Cu), 0x005044FD);  // 005044F7 call [0x0092249C]
    Push(c, c.eax);  // 005044FD push eax
    CallAt(c, 0x0011E780, 0x00504503);  // 005044FE call 0x0011E780
    c.esp = c.esp + 0x10u;  // 00504503 add esp, 0x10
    W32(c.esp + 0xCu, c.ebx);  // 00504506 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0050450A mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0050450E mov [esp+0x14], ebx
    Push(c, 0x801068u);  // 00504512 push 0x801068
    c.ecx = c.esp + 0xCu;  // 00504517 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 0050451B mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x00504524);  // 0050451F call 0x0011EB50
    Push(c, c.ebx);  // 00504524 push ebx
    c.ecx = c.esp + 0x10u;  // 00504525 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00504529 push ecx
    c.eax = 0xD786B4Cu;  // 0050452A mov eax, 0xD786B4C
    Push(c, c.eax);  // 0050452F push eax
    c.edx = c.esp + 0x14u;  // 00504530 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00504534 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00504535 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x0050453F);  // 0050453A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0050453F add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00504542 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00504546 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0050454F);  // 0050454A call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0050454F mov ecx, [esp+0x14]
    c.eax = 0u;  // 00504553 xor eax, eax
    c.esi = 0u;  // 00504555 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00504559 setnle al
    if (c.eax == c.ebx) goto loc_005045A1;  // 0050455E jz 0x005045A1
loc_00504560:
    if (c.esi < c.ecx) {  // 00504562 jnb 0x0050456D
        c.eax = R32(c.esp + 0xCu);  // 00504564 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 00504568 lea eax, [eax+esi*4]
        goto loc_00504585;  // 0050456B jmp 0x00504585
    }
    c.eax = c.esi + 0x1u;  // 0050456D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00504570 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00504573 push ecx
    Push(c, c.eax);  // 00504574 push eax
    c.ecx = c.esp + 0x14u;  // 00504575 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x0050457E);  // 00504579 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 0050457E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 00504582 lea eax, [edx+esi*4]
loc_00504585:
    c.eax = R32(c.eax);  // 00504585 mov eax, [eax]
    Push(c, c.eax);  // 00504587 push eax
    CallAt(c, R32(0x922540u), 0x0050458E);  // 00504588 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 0050458E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00504592 add esp, 0x04
    c.esi = c.esi + 1u;  // 00504595 inc esi
    c.eax = 0u;  // 00504596 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0050459A setl al
    if (c.eax != c.ebx) goto loc_00504560;  // 0050459F jnz 0x00504560
loc_005045A1:
    c.eax = R32(c.esp + 0xCu);  // 005045A1 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 005045A5 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005045A8 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 005045B0 pop ebx
    if (ua != ub) {  // 005045B1 jz 0x005045BC
        Push(c, c.eax);  // 005045B3 push eax
        CallAt(c, 0x002F5E10, 0x005045B9);  // 005045B4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005045B9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 005045BC mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005045C0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 005045C7 add esp, 0x1C
    return Ret(c);  // 005045CA ret
}

// BroLvl_kasspass_DynArray_AssignString_KASSPASS_HashMap_CopyCtor_KASSPASS (00516300): calls DynArray_AssignString_KASSPASS, HashMap_CopyCtor_KASSPASS, BroLvl_kasserine_pass_SpawnConvoyGroup, HashMap_Dtor_KASSPASS, Scr_Free; sets to 1 the byte +0x1C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_DynArray_AssignString_KASSPASS_HashMap_CopyCtor_KASSPASS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00516300 push 0xFFFFFFFF
    Push(c, 0x3483C2u);  // 00516302 push 0x3483C2
    c.eax = R32(c.fs_base);  // 00516307 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051630D push eax
    W32(c.fs_base, c.esp);  // 0051630E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00516315 sub esp, 0x08
    Push(c, c.ebx);  // 00516318 push ebx
    Push(c, c.esi);  // 00516319 push esi
    Push(c, c.edi);  // 0051631A push edi
    Push(c, c.ecx);  // 0051631B push ecx
    c.eax = c.esp;  // 0051631C mov eax, esp
    c.ebx = 0u;  // 0051631E xor ebx, ebx
    W32(c.esp + 0x10u, c.esp);  // 00516320 mov [esp+0x10], esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00516324 mov byte ptr [eax], bl
    c.eax = R32(c.esp + 0x64u);  // 00516326 mov eax, [esp+0x64]
    Push(c, c.eax);  // 0051632A push eax
    Push(c, c.ecx);  // 0051632B push ecx
    c.edx = c.esp + 0x68u;  // 0051632C lea edx, [esp+0x68]
    c.ecx = c.esp;  // 00516330 mov ecx, esp
    W32(c.esp + 0x6Cu, c.esp);  // 00516332 mov [esp+0x6C], esp
    Push(c, c.edx);  // 00516336 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 00516337 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D5E0, 0x00516344);  // 0051633F call 0x0011D5E0
    c.esp = c.esp - 0xCu;  // 00516344 sub esp, 0x0C
    c.ecx = c.esp;  // 00516347 mov ecx, esp
    c.eax = c.esp + 0x68u;  // 00516349 lea eax, [esp+0x68]
    W32(c.esp + 0x24u, c.esp);  // 0051634D mov [esp+0x24], esp
    Push(c, c.eax);  // 00516351 push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00516352 mov byte ptr [esp+0x38], 0x03
    W32(c.ecx, c.ebx);  // 00516357 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00516359 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0051635C mov [ecx+0x08], ebx
    CallAt(c, 0x0052D4A0, 0x00516364);  // 0051635F call 0x0052D4A0
    c.esp = c.esp - 0x28u;  // 00516364 sub esp, 0x28
    c.edx = c.esp + 0x68u;  // 00516367 lea edx, [esp+0x68]
    W32(c.esp + 0x50u, c.esp);  // 0051636B mov [esp+0x50], esp
    c.ecx = c.esp;  // 0051636F mov ecx, esp
    Push(c, c.edx);  // 00516371 push edx
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 00516372 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0052EED0, 0x0051637C);  // 00516377 call 0x0052EED0
    Push(c, c.ecx);  // 0051637C push ecx
    c.ecx = R32(c.esp + 0x68u);  // 0051637D mov ecx, [esp+0x68]
    c.eax = c.esp;  // 00516381 mov eax, esp
    W32(c.esp + 0xA4u, c.esp);  // 00516383 mov [esp+0xA4], esp
    W32(c.eax, c.ecx);  // 0051638A mov [eax], ecx
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0051638C mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x00514FB0, 0x00516396);  // 00516391 call 0x00514FB0
    c.esp = c.esp + 0x44u;  // 00516396 add esp, 0x44
    c.ecx = c.esp + 0x28u;  // 00516399 lea ecx, [esp+0x28]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0051639D mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0052DFD0, 0x005163A7);  // 005163A2 call 0x0052DFD0
    c.edi = R32(c.esp + 0x50u);  // 005163A7 mov edi, [esp+0x50]
    ua = c.edi; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 005163AD mov byte ptr [esp+0x1C], bl
    if (ua == ub) goto loc_005163D7;  // 005163B1 jz 0x005163D7
    c.edx = R32(c.esp + 0x58u);  // 005163B3 mov edx, [esp+0x58]
    c.ebx = c.edi + c.edx * 4;  // 005163B7 lea ebx, [edi+edx*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 005163BC mov esi, edi
    if (ua == ub) goto loc_005163CE;  // 005163BE jz 0x005163CE
loc_005163C0:
    c.ecx = c.esi;  // 005163C0 mov ecx, esi
    CallAt(c, 0x0011D640, 0x005163C7);  // 005163C2 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 005163C7 add esi, 0x04
    if (c.esi != c.ebx) goto loc_005163C0;  // 005163CC jnz 0x005163C0
loc_005163CE:
    Push(c, c.edi);  // 005163CE push edi
    CallAt(c, 0x002F5E10, 0x005163D4);  // 005163CF call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005163D4 add esp, 0x04
loc_005163D7:
    c.ecx = c.esp + 0x5Cu;  // 005163D7 lea ecx, [esp+0x5C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005163DB mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005163E8);  // 005163E3 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005163E8 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 005163EC pop edi
    c.esi = Pop(c);  // 005163ED pop esi
    W32(c.fs_base, c.ecx);  // 005163EE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005163F5 pop ebx
    c.esp = c.esp + 0x14u;  // 005163F6 add esp, 0x14
    return Ret(c);  // 005163F9 ret
}

// BroLvl_kasspass_Start_pass_SpawnDestroyMeVehicles_Etc (005277E0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasserine_pass_Event1Jeep, BroLvl_kasspass_DuststormFx, BroLvl_kasserine_pass_SpawnEvent2Panzer, BroLvl_kasserine_pass_AttachDriverPassenger_2 ("drivein_skipto"), a tail jump to BroLvl_kasspass_ThreadImport527230; sets to 1 the byte +0x10 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_SpawnDestroyMeVehicles, BroScr_LetterboxFadeOn
void BroLvl_kasspass_Start_pass_SpawnDestroyMeVehicles_Etc(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 005277E0 push ecx
    c.eax = R32(0x921DBCu);  // 005277E1 mov eax, [0x00921DBC]
    ua = c.eax;
    Push(c, c.esi);  // 005277E8 push esi
    if (ua != 0) {  // 005277E9 jz 0x005277F0
        c.eax = c.eax + 0x4u;  // 005277EB add eax, 0x04
        goto loc_005277F2;  // 005277EE jmp 0x005277F2
    }
    c.eax = 0u;  // 005277F0 xor eax, eax
loc_005277F2:
    c.esi = R32(c.eax);  // 005277F2 mov esi, [eax]
    Push(c, 0xCu);  // 005277F4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005277FC);  // 005277F6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005277FC add esp, 0x04
    if (c.eax != 0) {  // 00527801 jz 0x00527815
        W32(c.eax, 0x7F5BA0u);  // 00527803 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F3EB0u);  // 00527809 mov dword ptr [eax+0x04], 0x4F3EB0
        W32(c.eax + 0x8u, c.esi);  // 00527810 mov [eax+0x08], esi
        goto loc_00527817;  // 00527813 jmp 0x00527817
    }
    c.eax = 0u;  // 00527815 xor eax, eax
loc_00527817:
    Push(c, 0x0u);  // 00527817 push 0x00
    Push(c, c.eax);  // 00527819 push eax
    Push(c, c.esi);  // 0052781A push esi
    Push(c, 0x0u);  // 0052781B push 0x00
    Push(c, 0x0u);  // 0052781D push 0x00
    Push(c, 0x0u);  // 0052781F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527827);  // 00527821 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00527827 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052782C add esp, 0x18
    if (c.eax != 0) {  // 00527831 jz 0x00527838
        c.eax = c.eax + 0x4u;  // 00527833 add eax, 0x04
        goto loc_0052783A;  // 00527836 jmp 0x0052783A
    }
    c.eax = 0u;  // 00527838 xor eax, eax
loc_0052783A:
    c.xmm[0] = X86Xmm{};  // 0052783A xorps xmm0, xmm0
    c.esi = R32(c.eax);  // 0052783D mov esi, [eax]
    Push(c, 0x14u);  // 0052783F push 0x14
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00527841 movss [esp+0x08], xmm0
    CallAt(c, R32(0x922928u), 0x0052784D);  // 00527847 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052784D add esp, 0x04
    if (c.eax != 0) {  // 00527852 jz 0x00527871
        c.ecx = R32(c.esp + 0x4u);  // 00527854 mov ecx, [esp+0x04]
        W32(c.eax, 0x7F4BE4u);  // 00527858 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 0052785E mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00527865 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00527868 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 0052786B mov byte ptr [eax+0x10], 0x01
        goto loc_00527873;  // 0052786F jmp 0x00527873
    }
    c.eax = 0u;  // 00527871 xor eax, eax
loc_00527873:
    Push(c, 0x0u);  // 00527873 push 0x00
    Push(c, c.eax);  // 00527875 push eax
    Push(c, c.esi);  // 00527876 push esi
    Push(c, 0x0u);  // 00527877 push 0x00
    Push(c, 0x0u);  // 00527879 push 0x00
    Push(c, 0x0u);  // 0052787B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527883);  // 0052787D call [0x0092216C]
    CallAt(c, 0x00506A90, 0x00527888);  // 00527883 call 0x00506A90
    c.esi = R32(c.esp + 0x24u);  // 00527888 mov esi, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 0052788C add esp, 0x14
    c.eax = c.esp;  // 0052788F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00527891 mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 00527895 mov [eax], esi
    CallAt(c, 0x004EDD90, 0x0052789C);  // 00527897 call 0x004EDD90
    c.eax = c.esp;  // 0052789C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0052789E mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 005278A2 mov [eax], esi
    CallAt(c, 0x004FF1D0, 0x005278A9);  // 005278A4 call 0x004FF1D0
    c.ecx = c.esp;  // 005278A9 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005278AB mov [esp+0x10], esp
    Push(c, 0x802188u);  // 005278AF push 0x802188
    CallAt(c, 0x0011EB50, 0x005278B9);  // 005278B4 call 0x0011EB50
    CallAt(c, 0x00524CD0, 0x005278BE);  // 005278B9 call 0x00524CD0
    c.esp = c.esp + 0x4u;  // 005278BE add esp, 0x04
    c.esi = Pop(c);  // 005278C1 pop esi
    c.esp = c.esp + 0x4u;  // 005278C2 add esp, 0x04
    return Jump(c, 0x00527230);  // 005278C5 jmp 0x00527230
}

// BroLvl_kasspass_Start_pass_SpawnDestroyMeVehicles (005278D0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasserine_pass_SetCharacterModelsLod1, BroLvl_kasserine_pass_Event1Jeep, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasserine_pass_AttachDriverPassenger_2 ("event1_jeep_path1_start"), BroScr_PutGunInHand, BroLvl_kasspass_SetZfarThread, a tail jump to BroLvl_kasspass_ThreadImport527230; threads of BroLvl_kasserine_pass_SpawnDestroyMeVehicles
void BroLvl_kasspass_Start_pass_SpawnDestroyMeVehicles(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 005278D0 push ecx
    c.eax = R32(0x921DBCu);  // 005278D1 mov eax, [0x00921DBC]
    ua = c.eax;
    Push(c, c.esi);  // 005278D8 push esi
    if (ua != 0) {  // 005278D9 jz 0x005278E0
        c.eax = c.eax + 0x4u;  // 005278DB add eax, 0x04
        goto loc_005278E2;  // 005278DE jmp 0x005278E2
    }
    c.eax = 0u;  // 005278E0 xor eax, eax
loc_005278E2:
    c.esi = R32(c.eax);  // 005278E2 mov esi, [eax]
    Push(c, 0xCu);  // 005278E4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005278EC);  // 005278E6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005278EC add esp, 0x04
    if (c.eax != 0) {  // 005278F1 jz 0x00527905
        W32(c.eax, 0x7F5BA0u);  // 005278F3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EF1E0u);  // 005278F9 mov dword ptr [eax+0x04], 0x4EF1E0
        W32(c.eax + 0x8u, c.esi);  // 00527900 mov [eax+0x08], esi
        goto loc_00527907;  // 00527903 jmp 0x00527907
    }
    c.eax = 0u;  // 00527905 xor eax, eax
loc_00527907:
    Push(c, 0x0u);  // 00527907 push 0x00
    Push(c, c.eax);  // 00527909 push eax
    Push(c, c.esi);  // 0052790A push esi
    Push(c, 0x0u);  // 0052790B push 0x00
    Push(c, 0x0u);  // 0052790D push 0x00
    Push(c, 0x0u);  // 0052790F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527917);  // 00527911 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00527917 add esp, 0x18
    CallAt(c, 0x004EE6A0, 0x0052791F);  // 0052791A call 0x004EE6A0
    CallAt(c, 0x00506A90, 0x00527924);  // 0052791F call 0x00506A90
    c.eax = R32(0x921DBCu);  // 00527924 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 0052792B jz 0x00527932
        c.eax = c.eax + 0x4u;  // 0052792D add eax, 0x04
        goto loc_00527934;  // 00527930 jmp 0x00527934
    }
    c.eax = 0u;  // 00527932 xor eax, eax
loc_00527934:
    c.esi = R32(c.eax);  // 00527934 mov esi, [eax]
    Push(c, 0xCu);  // 00527936 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052793E);  // 00527938 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052793E add esp, 0x04
    if (c.eax != 0) {  // 00527943 jz 0x00527957
        W32(c.eax, 0x7F5BA0u);  // 00527945 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F3EB0u);  // 0052794B mov dword ptr [eax+0x04], 0x4F3EB0
        W32(c.eax + 0x8u, c.esi);  // 00527952 mov [eax+0x08], esi
        goto loc_00527959;  // 00527955 jmp 0x00527959
    }
    c.eax = 0u;  // 00527957 xor eax, eax
loc_00527959:
    Push(c, 0x0u);  // 00527959 push 0x00
    Push(c, c.eax);  // 0052795B push eax
    Push(c, c.esi);  // 0052795C push esi
    Push(c, 0x0u);  // 0052795D push 0x00
    Push(c, 0x0u);  // 0052795F push 0x00
    Push(c, 0x0u);  // 00527961 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527969);  // 00527963 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00527969 add esp, 0x14
    c.ecx = c.esp;  // 0052796C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0052796E mov [esp+0x08], esp
    Push(c, 0x8012D8u);  // 00527972 push 0x8012D8
    CallAt(c, 0x0011EB50, 0x0052797C);  // 00527977 call 0x0011EB50
    CallAt(c, 0x00524CD0, 0x00527981);  // 0052797C call 0x00524CD0
    c.esp = c.esp + 0x4u;  // 00527981 add esp, 0x04
    c.eax = 0x36B1A5u;  // 00527984 mov eax, 0x36B1A5
    Push(c, c.eax);  // 00527989 push eax
    Push(c, c.ecx);  // 0052798A push ecx
    c.ecx = R32(0x921DBCu);  // 0052798B mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 00527991 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 00527997 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00527999 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0052799D mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x005279A4);  // 0052799F call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 005279A4 add esp, 0x08
    CallAt(c, 0x00520E40, 0x005279AC);  // 005279A7 call 0x00520E40
    c.esi = Pop(c);  // 005279AC pop esi
    c.esp = c.esp + 0x4u;  // 005279AD add esp, 0x04
    return Jump(c, 0x00527230);  // 005279B0 jmp 0x00527230
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EE480) { decomp::BroLvl_kasspass_GetCurrentZoneId_ScrHudElem_Set_04_plant_bomb(ctx); }
DECOMP_FUNC(004EE9D0) { decomp::BroLvl_kasserine_pass_ActivateDestroyTanksObjective(ctx); }
DECOMP_FUNC(004EF6A0) { decomp::BroLvl_kasspass_EndOn_GetAngles(ctx); }
DECOMP_FUNC(004F0AC0) { decomp::BroLvl_kasspass_GetEntArray_TriggerOn_e4_backgate_warn(ctx); }
DECOMP_FUNC(004F0BC0) { decomp::BroLvl_kasspass_GetAngles_GetOrigin(ctx); }
DECOMP_FUNC(004F4250) { decomp::BroLvl_kasspass_EndOnString_IsSentient_death(ctx); }
DECOMP_FUNC(004F4330) { decomp::BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find(ctx); }
DECOMP_FUNC(004F4420) { decomp::BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_4F4420(ctx); }
DECOMP_FUNC(004F4510) { decomp::BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_4F4510(ctx); }
DECOMP_FUNC(004F6780) { decomp::BroLvl_kasspass_EndOn_WaitTill_KPA_ADDL22_HAS_Holdemback(ctx); }
DECOMP_FUNC(004FF000) { decomp::BroLvl_kasserine_pass_CrateAttachDetach(ctx); }
DECOMP_FUNC(00504270) { decomp::BroLvl_kasserine_pass_SpawnKelly(ctx); }
DECOMP_FUNC(005044D0) { decomp::BroLvl_kasspass_GetZoneAtPoint_WaitOnObject_gate_to_the_death_bowl(ctx); }
DECOMP_FUNC(00516300) { decomp::BroLvl_kasspass_DynArray_AssignString_KASSPASS_HashMap_CopyCtor_KASSPASS(ctx); }
DECOMP_FUNC(005277E0) { decomp::BroLvl_kasspass_Start_pass_SpawnDestroyMeVehicles_Etc(ctx); }
DECOMP_FUNC(005278D0) { decomp::BroLvl_kasspass_Start_pass_SpawnDestroyMeVehicles(ctx); }
