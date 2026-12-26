// script / MONS1 mission section, agent 2 round 35: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_mons1_EndOnString_Ent_PlaySoundWithNotify_death (006D2E80): calls Scr_EndOnString ("death"), Scr_EndOnString, the script interface's Ent_PlaySoundWithNotify, ScrWait_NotifyName ("sound_done"); in an SEH frame, its script strings released
void BroLvl_mons1_EndOnString_Ent_PlaySoundWithNotify_death(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D2E80 push 0xFFFFFFFF
    Push(c, 0x35F7A4u);  // 006D2E82 push 0x35F7A4
    c.eax = R32(c.fs_base);  // 006D2E87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D2E8D push eax
    W32(c.fs_base, c.esp);  // 006D2E8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006D2E95 sub esp, 0x10
    Push(c, c.esi);  // 006D2E98 push esi
    c.esi = R32(c.esp + 0x24u);  // 006D2E99 mov esi, [esp+0x24]
    Push(c, 0x831F60u);  // 006D2E9D push 0x831F60
    Push(c, c.ecx);  // 006D2EA2 push ecx
    c.eax = c.esp;  // 006D2EA3 mov eax, esp
    W32(c.esp + 0x24u, 0x1u);  // 006D2EA5 mov dword ptr [esp+0x24], 0x01
    W32(c.esp + 0xCu, c.esp);  // 006D2EAD mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006D2EB1 mov [eax], esi
    CallAt(c, 0x0011D930, 0x006D2EB8);  // 006D2EB3 call 0x0011D930
    c.ecx = R32(c.esp + 0x34u);  // 006D2EB8 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 006D2EBC add esp, 0x08
    if (c.ecx == 0) goto loc_006D2EF0;  // 006D2EC1 jz 0x006D2EF0
    c.eax = R32(0x921FDCu);  // 006D2EC3 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006D2ECA jz 0x006D2ED1
        c.eax = c.eax + 0x4u;  // 006D2ECC add eax, 0x04
        goto loc_006D2ED3;  // 006D2ECF jmp 0x006D2ED3
    }
    c.eax = 0u;  // 006D2ED1 xor eax, eax
loc_006D2ED3:
    c.eax = R32(c.eax);  // 006D2ED3 mov eax, [eax]
    c.ecx = c.ecx + 0x6u;  // 006D2ED5 add ecx, 0x06
    Push(c, c.ecx);  // 006D2ED8 push ecx
    Push(c, c.ecx);  // 006D2ED9 push ecx
    c.ecx = c.esp;  // 006D2EDA mov ecx, esp
    W32(c.ecx, c.eax);  // 006D2EDC mov [ecx], eax
    CallAt(c, 0x0011D930, 0x006D2EE3);  // 006D2EDE call 0x0011D930
loc_006D2EE3:
    c.esp = c.esp + 0x8u;  // 006D2EE3 add esp, 0x08
    goto loc_006D2EF0;  // 006D2EE6 jmp 0x006D2EF0
loc_006D2EF0:
    c.eax = R32(0x922EC4u);  // 006D2EF0 mov eax, [0x00922EC4]
    c.ecx = R32(0x922EC8u);  // 006D2EF5 mov ecx, [0x00922EC8]
    c.edx = R32(0x922ECCu);  // 006D2EFB mov edx, [0x00922ECC]
    Push(c, 0x0u);  // 006D2F01 push 0x00
    W32(c.esp + 0xCu, c.eax);  // 006D2F03 mov [esp+0x0C], eax
    Push(c, 0x4DCDBD16u);  // 006D2F07 push 0x4DCDBD16
    c.eax = c.esp + 0x10u;  // 006D2F0C lea eax, [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 006D2F10 mov [esp+0x14], ecx
    Push(c, c.eax);  // 006D2F14 push eax
    c.ecx = c.esp + 0x34u;  // 006D2F15 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006D2F19 push ecx
    Push(c, c.esi);  // 006D2F1A push esi
    W32(c.esp + 0x24u, c.edx);  // 006D2F1B mov [esp+0x24], edx
    CallAt(c, R32(0x9221E0u), 0x006D2F25);  // 006D2F1F call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 006D2F25 add esp, 0x14
    Push(c, 0x808CC0u);  // 006D2F28 push 0x808CC0
    Push(c, c.ecx);  // 006D2F2D push ecx
    c.eax = c.esp;  // 006D2F2E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D2F30 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 006D2F34 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006D2F3B);  // 006D2F36 call 0x0011E750
    goto loc_006D2EE3;  // 006D2F3B jmp 0x006D2EE3
}

// BroLvl_mons1_Event11Hilltop (006D57D0): calls the script interface's GScr_GetEntArray ("event11_reached_hilltop"), Scr_WaitTill, the script interface's Scr_QueueNotify, Mission_Call13BE00_Level ("event11_axis_hillGroup1"), Mission_Call13BE00_Level ("event11_axis_hillGroup2") (notify hashes 0xFFFFFFFF, 0x1C849BD6); in an SEH frame, its script strings released
void BroLvl_mons1_Event11Hilltop(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D57D0 push 0xFFFFFFFF
    Push(c, 0x35FAC9u);  // 006D57D2 push 0x35FAC9
    c.eax = R32(c.fs_base);  // 006D57D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D57DD push eax
    W32(c.fs_base, c.esp);  // 006D57DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D57E5 sub esp, 0x08
    Push(c, c.esi);  // 006D57E8 push esi
    Push(c, 0x819F2Cu);  // 006D57E9 push 0x819F2C
    c.ecx = c.esp + 0x8u;  // 006D57EE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006D57F7);  // 006D57F2 call 0x0011EB50
    Push(c, 0x0u);  // 006D57F7 push 0x00
    Push(c, 0x0u);  // 006D57F9 push 0x00
    Push(c, 0x0u);  // 006D57FB push 0x00
    c.eax = c.esp + 0x10u;  // 006D57FD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006D5801 push 0xD786B4C
    Push(c, c.eax);  // 006D5806 push eax
    W32(c.esp + 0x28u, 0x0u);  // 006D5807 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x006D5815);  // 006D580F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D5815 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006D5818 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006D581C mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006D581E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D582B);  // 006D5826 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006D582B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006D5830 push eax
    Push(c, c.ecx);  // 006D5831 push ecx
    c.eax = c.esp;  // 006D5832 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006D5834 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006D5838 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006D583F);  // 006D583A call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006D583F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006D5844 add esp, 0x08
    if (c.eax != 0) {  // 006D5849 jz 0x006D5850
        c.eax = c.eax + 0x4u;  // 006D584B add eax, 0x04
        goto loc_006D5852;  // 006D584E jmp 0x006D5852
    }
    c.eax = 0u;  // 006D5850 xor eax, eax
loc_006D5852:
    c.ecx = R32(c.eax);  // 006D5852 mov ecx, [eax]
    Push(c, 0x1C849BD6u);  // 006D5854 push 0x1C849BD6
    Push(c, c.ecx);  // 006D5859 push ecx
    CallAt(c, R32(0x9221A4u), 0x006D5860);  // 006D585A call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 006D5860 add esp, 0x04
    c.ecx = c.esp;  // 006D5863 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006D5865 mov [esp+0x0C], esp
    Push(c, 0x819F14u);  // 006D5869 push 0x819F14
    CallAt(c, 0x0011EB50, 0x006D5873);  // 006D586E call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x006D5878);  // 006D5873 call 0x0013BFC0
    c.ecx = c.esp;  // 006D5878 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006D587A mov [esp+0x0C], esp
    Push(c, 0x819EFCu);  // 006D587E push 0x819EFC
    CallAt(c, 0x0011EB50, 0x006D5888);  // 006D5883 call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x006D588D);  // 006D5888 call 0x0013BFC0
    c.ecx = R32(c.esp + 0x10u);  // 006D588D mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 006D5891 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 006D5894 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D589B pop esi
    c.esp = c.esp + 0x14u;  // 006D589C add esp, 0x14
    return Ret(c);  // 006D589F ret
}

// BroLvl_mons1_EndOnString_IsAlive (006DAAA0): calls Scr_EndOnString, the script interface's GScr_IsAlive, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_Wait, the script interface's GScr_IsAlive; in an SEH frame, its script strings released
void BroLvl_mons1_EndOnString_IsAlive(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006DAAA0 push 0xFFFFFFFF
    Push(c, 0x35FE3Au);  // 006DAAA2 push 0x35FE3A
    c.eax = R32(c.fs_base);  // 006DAAA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DAAAD push eax
    W32(c.fs_base, c.esp);  // 006DAAAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006DAAB5 sub esp, 0x18
    Push(c, c.esi);  // 006DAAB8 push esi
    Push(c, c.edi);  // 006DAAB9 push edi
    c.eax = R32(0x921FDCu);  // 006DAABA mov eax, [0x00921FDC]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x0u);  // 006DAAC1 mov dword ptr [esp+0x28], 0x00
    if (ua != 0) {  // 006DAAC9 jz 0x006DAAD0
        c.eax = c.eax + 0x4u;  // 006DAACB add eax, 0x04
        goto loc_006DAAD2;  // 006DAACE jmp 0x006DAAD2
    }
    c.eax = 0u;  // 006DAAD0 xor eax, eax
loc_006DAAD2:
    c.ecx = R32(c.eax);  // 006DAAD2 mov ecx, [eax]
    c.eax = R32(c.esp + 0x38u);  // 006DAAD4 mov eax, [esp+0x38]
    if (c.eax != 0) {  // 006DAADA jz 0x006DAAE1
        c.eax = c.eax + 0x6u;  // 006DAADC add eax, 0x06
        goto loc_006DAAE3;  // 006DAADF jmp 0x006DAAE3
    }
    c.eax = 0u;  // 006DAAE1 xor eax, eax
loc_006DAAE3:
    Push(c, c.eax);  // 006DAAE3 push eax
    Push(c, c.ecx);  // 006DAAE4 push ecx
    c.eax = c.esp;  // 006DAAE5 mov eax, esp
    W32(c.eax, c.ecx);  // 006DAAE7 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006DAAEE);  // 006DAAE9 call 0x0011D930
    c.esi = R32(c.esp + 0x38u);  // 006DAAEE mov esi, [esp+0x38]
    Push(c, c.esi);  // 006DAAF2 push esi
    CallAt(c, R32(0x922210u), 0x006DAAF9);  // 006DAAF3 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 006DAAF9 add esp, 0x0C
    if (c.eax == 0) goto loc_006DAB48;  // 006DAAFE jz 0x006DAB48
    c.edi = R32(c.esp + 0x34u);  // 006DAB00 mov edi, [esp+0x34]
loc_006DAB04:
    c.eax = c.esp + 0x14u;  // 006DAB04 lea eax, [esp+0x14]
    Push(c, c.esi);  // 006DAB08 push esi
    Push(c, c.eax);  // 006DAB09 push eax
    CallAt(c, R32(0x922B20u), 0x006DAB10);  // 006DAB0A call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DAB10 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 006DAB12 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DAB16 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x10u;  // 006DAB19 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 006DAB1D mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 006DAB21 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006DAB24 push ecx
    Push(c, c.edi);  // 006DAB25 push edi
    W32(c.esp + 0x20u, c.eax);  // 006DAB26 mov [esp+0x20], eax
    CallAt(c, R32(0x9222CCu), 0x006DAB30);  // 006DAB2A call [0x009222CC]
    Push(c, 0x3DCCCCCDu);  // 006DAB30 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006DAB3A);  // 006DAB35 call 0x0011E4F0
    Push(c, c.esi);  // 006DAB3A push esi
    CallAt(c, R32(0x922210u), 0x006DAB41);  // 006DAB3B call [0x00922210]
    c.esp = c.esp + 0x18u;  // 006DAB41 add esp, 0x18
    if (c.eax != 0) goto loc_006DAB04;  // 006DAB46 jnz 0x006DAB04
loc_006DAB48:
    c.ecx = c.esp + 0x38u;  // 006DAB48 lea ecx, [esp+0x38]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006DAB4C mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DAB59);  // 006DAB54 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 006DAB59 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 006DAB5D pop edi
    W32(c.fs_base, c.ecx);  // 006DAB5E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DAB65 pop esi
    c.esp = c.esp + 0x24u;  // 006DAB66 add esp, 0x24
    return Ret(c);  // 006DAB69 ret
}

// BroLvl_mons1_GetTime_Wait (006DAF10): calls the script interface's GScr_GetTime (2 times), Scr_Wait (2 times); in an SEH frame, its script strings released
void BroLvl_mons1_GetTime_Wait(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006DAF10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006DAF16 push 0xFFFFFFFF
    Push(c, 0x35FE8Au);  // 006DAF18 push 0x35FE8A
    Push(c, c.eax);  // 006DAF1D push eax
    W32(c.fs_base, c.esp);  // 006DAF1E mov fs:[0x00000000], esp
    c.ecx = R32(c.esp + 0x38u);  // 006DAF25 mov ecx, [esp+0x38]
    W32(c.esp + 0x38u, c.ecx);  // 006DAF29 mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006DAF2D movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006DAF3A lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x8u, 0x0u);  // 006DAF3E mov dword ptr [esp+0x08], 0x00
    if (!EvenParity(ua & ub)) goto loc_006DAFF0;  // 006DAF46 jnp 0x006DAFF0
    W32(c.esp + 0x38u, c.ecx);  // 006DAF4C mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006DAF50 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 006DAF56 mulss xmm0, [0x0083EB9C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006DAF5E movss [esp+0x38], xmm0
    CallAt(c, R32(0x9223C4u), 0x006DAF6A);  // 006DAF64 call [0x009223C4]
    c.ecx = R32(c.esp + 0x38u);  // 006DAF6A mov ecx, [esp+0x38]
    W32(c.esp + 0x38u, c.ecx);  // 006DAF6E mov [esp+0x38], ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006DAF72 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x38u));  // 006DAF76 addss xmm0, [esp+0x38]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006DAF7C movss [esp+0x38], xmm0
    c.edx = R32(c.esp + 0x38u);  // 006DAF82 mov edx, [esp+0x38]
    W32(c.esp + 0x38u, c.edx);  // 006DAF86 mov [esp+0x38], edx
    c.ebx = c.ebx;  // 006DAF8A lea ebx, [ebx]
loc_006DAF90:
    CallAt(c, R32(0x9223C4u), 0x006DAF96);  // 006DAF90 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 006DAF96 movss xmm1, dword ptr [esp+0x38]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006DAF9C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 006DAFA3 jbe 0x006DAFAC
        c.eax = 0x1u;  // 006DAFA5 mov eax, 0x01
        goto loc_006DAFAE;  // 006DAFAA jmp 0x006DAFAE
    }
    c.eax = 0u;  // 006DAFAC xor eax, eax
loc_006DAFAE:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006DAFAE cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006DAFB9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006DAFBD jnp 0x006DAFCB
        Push(c, 0x0u);  // 006DAFBF push 0x00
        CallAt(c, 0x0011E4F0, 0x006DAFC6);  // 006DAFC1 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006DAFC6 add esp, 0x04
        goto loc_006DAF90;  // 006DAFC9 jmp 0x006DAF90
    }
    c.ecx = c.esp + 0x20u;  // 006DAFCB lea ecx, [esp+0x20]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006DAFCF mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DAFDC);  // 006DAFD7 call 0x0011D640
    c.ecx = R32(c.esp);  // 006DAFDC mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006DAFDF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006DAFE6 add esp, 0x0C
    return Ret(c);  // 006DAFE9 ret
loc_006DAFF0:
    Push(c, 0x0u);  // 006DAFF0 push 0x00
    CallAt(c, 0x0011E4F0, 0x006DAFF7);  // 006DAFF2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DAFF7 add esp, 0x04
    goto loc_006DAFF0;  // 006DAFFA jmp 0x006DAFF0
}

// BroLvl_mons1_Wait_PlaySoundWithNotify_MON_E05LAH_HAW_LetsgoCor (006DC760): calls Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("MON_E05LAH_HAW_LetsgoCor"), Scr_WaitTill, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_mons1_Wait_PlaySoundWithNotify_MON_E05LAH_HAW_LetsgoCor(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006DC760 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006DC766 push 0xFFFFFFFF
    Push(c, 0x360020u);  // 006DC768 push 0x360020
    Push(c, c.eax);  // 006DC76D push eax
    W32(c.fs_base, c.esp);  // 006DC76E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DC775 sub esp, 0x08
    Push(c, c.esi);  // 006DC778 push esi
    Push(c, 0x41200000u);  // 006DC779 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x006DC783);  // 006DC77E call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006DC783 mov eax, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x99Cu)));  // 006DC788 mov al, byte ptr [eax+0x99C]
    c.esp = c.esp + 0x4u;  // 006DC78E add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_006DC820;  // 006DC793 jnz 0x006DC820
    c.esi = 0xDFB0A493u;  // 006DC799 mov esi, 0xDFB0A493
    c.edi = c.edi;  // 006DC79E mov edi, edi
loc_006DC7A0:
    Push(c, 0x81A624u);  // 006DC7A0 push 0x81A624
    c.ecx = c.esp + 0x8u;  // 006DC7A5 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DC7AE);  // 006DC7A9 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 006DC7AE mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA78u);  // 006DC7B4 mov eax, [ecx+0xA78]
    Push(c, 0x0u);  // 006DC7BA push 0x00
    Push(c, 0xDFB0A493u);  // 006DC7BC push 0xDFB0A493
    c.edx = c.esp + 0xCu;  // 006DC7C1 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006DC7C5 push edx
    Push(c, c.eax);  // 006DC7C6 push eax
    W32(c.esp + 0x24u, 0x0u);  // 006DC7C7 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x006DC7D5);  // 006DC7CF call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DC7D5 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DC7D8 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006DC7DC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DC7E9);  // 006DC7E4 call 0x0011D640
    Push(c, c.esi);  // 006DC7E9 push esi
    Push(c, c.ecx);  // 006DC7EA push ecx
    c.ecx = R32(0x921FDCu);  // 006DC7EB mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA78u);  // 006DC7F1 mov edx, [ecx+0xA78]
    c.eax = c.esp;  // 006DC7F7 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006DC7F9 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 006DC7FD mov [eax], edx
    CallAt(c, 0x0011E570, 0x006DC804);  // 006DC7FF call 0x0011E570
    Push(c, 0x41700000u);  // 006DC804 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x006DC80E);  // 006DC809 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006DC80E mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x99Cu)));  // 006DC813 mov cl, byte ptr [eax+0x99C]
    c.esp = c.esp + 0xCu;  // 006DC819 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_006DC7A0;  // 006DC81E jz 0x006DC7A0
loc_006DC820:
    c.ecx = R32(c.esp + 0xCu);  // 006DC820 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006DC824 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DC82B pop esi
    c.esp = c.esp + 0x14u;  // 006DC82C add esp, 0x14
    return Ret(c);  // 006DC82F ret
}

// BroLvl_mons1_Call (006E2A40): calls 0x6DAF10; in an SEH frame, its script strings released
void BroLvl_mons1_Call(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E2A40 push 0xFFFFFFFF
    Push(c, 0x36061Bu);  // 006E2A42 push 0x36061B
    c.eax = R32(c.fs_base);  // 006E2A47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E2A4D push eax
    W32(c.fs_base, c.esp);  // 006E2A4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006E2A55 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 006E2A56 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EB4u);  // 006E2A5E mov ecx, [0x00922EB4]
    c.edx = R32(c.esp + 0x34u);  // 006E2A64 mov edx, [esp+0x34]
    W32(c.esp, c.xmm[0].u[0]);  // 006E2A68 movss [esp], xmm0
    c.eax = R32(c.esp);  // 006E2A6D mov eax, [esp]
    Push(c, c.eax);  // 006E2A70 push eax
    Push(c, c.ecx);  // 006E2A71 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 006E2A72 mov ecx, [esp+0x30]
    Push(c, c.edx);  // 006E2A76 push edx
    c.edx = R32(c.esp + 0x38u);  // 006E2A77 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 006E2A7B sub esp, 0x0C
    c.eax = c.esp;  // 006E2A7E mov eax, esp
    W32(c.eax, c.ecx);  // 006E2A80 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 006E2A82 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 006E2A86 mov [eax+0x04], edx
    Push(c, c.ecx);  // 006E2A89 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 006E2A8A mov [eax+0x08], ecx
    c.edx = c.esp + 0x40u;  // 006E2A8D lea edx, [esp+0x40]
    c.ecx = c.esp;  // 006E2A91 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 006E2A93 mov [esp+0x50], esp
    Push(c, c.edx);  // 006E2A97 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 006E2A98 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x006E2AA5);  // 006E2AA0 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x34u);  // 006E2AA5 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 006E2AA9 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 006E2AAD sub esp, 0x0C
    c.eax = c.esp;  // 006E2AB0 mov eax, esp
    W32(c.eax, c.ecx);  // 006E2AB2 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 006E2AB4 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 006E2AB8 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 006E2ABB mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 006E2ABF push ecx
    W32(c.eax + 0x8u, c.ecx);  // 006E2AC0 mov [eax+0x08], ecx
    c.eax = c.esp;  // 006E2AC3 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 006E2AC5 mov [esp+0x60], esp
    W32(c.eax, c.edx);  // 006E2AC9 mov [eax], edx
    CallAt(c, 0x006DAF10, 0x006E2AD0);  // 006E2ACB call 0x006DAF10
    c.esp = c.esp + 0x2Cu;  // 006E2AD0 add esp, 0x2C
    c.ecx = c.esp + 0x24u;  // 006E2AD3 lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006E2AD7 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E2AE4);  // 006E2ADF call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006E2AE4 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006E2AE8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006E2AEF add esp, 0x10
    return Ret(c);  // 006E2AF2 ret
}

// BroLvl_mons1_AnimSingleAtEnt_Free_6EE650 (006EE650): calls BroScr_AnimSingleAtEnt, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_AnimSingleAtEnt_Free, 0x00626D20, of PIANLUPO)
void BroLvl_mons1_AnimSingleAtEnt_Free_6EE650(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006EE650 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006EE656 push 0xFFFFFFFF
    Push(c, 0x361169u);  // 006EE658 push 0x361169
    Push(c, c.eax);  // 006EE65D push eax
    W32(c.fs_base, c.esp);  // 006EE65E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x30u);  // 006EE665 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 006EE669 mov edx, [esp+0x28]
    Push(c, c.eax);  // 006EE66D push eax
    Push(c, c.ecx);  // 006EE66E push ecx
    c.ecx = R32(c.esp + 0x34u);  // 006EE66F mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006EE673 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006EE675 mov [esp+0x38], esp
    Push(c, c.ecx);  // 006EE679 push ecx
    W32(c.eax, c.ecx);  // 006EE67A mov [eax], ecx
    c.eax = c.esp;  // 006EE67C mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006EE67E mov [esp+0x3C], esp
    Push(c, c.ecx);  // 006EE682 push ecx
    W32(c.eax, c.edx);  // 006EE683 mov [eax], edx
    c.eax = c.esp + 0x34u;  // 006EE685 lea eax, [esp+0x34]
    c.ecx = c.esp;  // 006EE689 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 006EE68B mov [esp+0x40], esp
    Push(c, c.eax);  // 006EE68F push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 006EE690 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x006EE69D);  // 006EE698 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 006EE69D mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 006EE6A1 push ecx
    c.edx = c.esp + 0x28u;  // 006EE6A2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006EE6A6 push edx
    Push(c, c.ecx);  // 006EE6A7 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 006EE6A8 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 006EE6AC mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006EE6AE mov [esp+0x4C], esp
    W32(c.eax, c.ecx);  // 006EE6B2 mov [eax], ecx
    CallAt(c, 0x00178710, 0x006EE6B9);  // 006EE6B4 call 0x00178710
    c.eax = R32(c.esp + 0x30u);  // 006EE6B9 mov eax, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 006EE6BD add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 006EE6C2 mov byte ptr [esp+0x08], 0x00
    if (ua != 0) {  // 006EE6C7 jz 0x006EE6D2
        Push(c, c.eax);  // 006EE6C9 push eax
        CallAt(c, 0x002F5E10, 0x006EE6CF);  // 006EE6CA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EE6CF add esp, 0x04
    }
    c.ecx = c.esp + 0x24u;  // 006EE6D2 lea ecx, [esp+0x24]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006EE6D6 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EE6E3);  // 006EE6DE call 0x0011D640
    c.ecx = R32(c.esp);  // 006EE6E3 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006EE6E6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006EE6ED add esp, 0x0C
    return Ret(c);  // 006EE6F0 ret
}

// BroScr_AnimLoopAtNodeArrayCall_MONS1_6EEC20 (006EEC20): calls DynArray_Resize, Call178280_Args_179230, Scr_Free; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroScr_AnimLoopAtNodeArrayCall_PIANLUPO, 0x006272A0, of PIANLUPO)
void BroScr_AnimLoopAtNodeArrayCall_MONS1_6EEC20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EEC20 push 0xFFFFFFFF
    Push(c, 0x3611FFu);  // 006EEC22 push 0x3611FF
    c.eax = R32(c.fs_base);  // 006EEC27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EEC2D push eax
    W32(c.fs_base, c.esp);  // 006EEC2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006EEC35 sub esp, 0x10
    Push(c, c.ebx);  // 006EEC38 push ebx
    c.ebx = 0u;  // 006EEC39 xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006EEC3B mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 006EEC3F mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006EEC43 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006EEC47 mov [esp+0x10], ebx
    Push(c, 0x4u);  // 006EEC4B push 0x04
    Push(c, 0x1u);  // 006EEC4D push 0x01
    c.ecx = c.esp + 0x10u;  // 006EEC4F lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006EEC53 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x006EEC5D);  // 006EEC58 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 006EEC5D mov ecx, [esp+0x24]
    c.eax = R32(c.esp + 0x8u);  // 006EEC61 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x38u);  // 006EEC65 mov edx, [esp+0x38]
    Push(c, c.ecx);  // 006EEC69 push ecx
    W32(c.eax, c.ecx);  // 006EEC6A mov [eax], ecx
    c.ecx = R32(c.esp + 0x34u);  // 006EEC6C mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006EEC70 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006EEC72 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 006EEC76 mov [eax], edx
    c.eax = R32(c.esp + 0x38u);  // 006EEC78 mov eax, [esp+0x38]
    Push(c, c.eax);  // 006EEC7C push eax
    Push(c, c.ecx);  // 006EEC7D push ecx
    Push(c, c.ecx);  // 006EEC7E push ecx
    c.edx = c.esp + 0x3Cu;  // 006EEC7F lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 006EEC83 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 006EEC85 mov [esp+0x48], esp
    Push(c, c.edx);  // 006EEC89 push edx
    CallAt(c, 0x0011D5E0, 0x006EEC8F);  // 006EEC8A call 0x0011D5E0
    c.eax = R32(c.esp + 0x38u);  // 006EEC8F mov eax, [esp+0x38]
    Push(c, c.eax);  // 006EEC93 push eax
    c.ecx = c.esp + 0x1Cu;  // 006EEC94 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006EEC98 push ecx
    c.edx = c.esp + 0x3Cu;  // 006EEC99 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006EEC9D push edx
    CallAt(c, 0x00179230, 0x006EECA3);  // 006EEC9E call 0x00179230
    c.eax = R32(c.esp + 0x24u);  // 006EECA3 mov eax, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 006EECA7 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 006EECAC mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 006EECB0 jz 0x006EECBB
        Push(c, c.eax);  // 006EECB2 push eax
        CallAt(c, 0x002F5E10, 0x006EECB8);  // 006EECB3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EECB8 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 006EECBB lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006EECBF mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EECCC);  // 006EECC7 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006EECCC mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 006EECD0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EECD7 pop ebx
    c.esp = c.esp + 0x1Cu;  // 006EECD8 add esp, 0x1C
    return Ret(c);  // 006EECDB ret
}

// BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_StartThreadsLoop_MONS1 (006F2080): calls PtrVector_Assign_PROLOGUE_45C270, BroLvl_kasserine_StartThreadsLoop_MONS1, the script interface's Ent_SetSightFlags, Scr_WaitTill, the script interface's Ent_SetSightFlags, Scr_Free; in an SEH frame, its script strings released
void BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_StartThreadsLoop_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006F2080 push 0xFFFFFFFF
    Push(c, 0x361564u);  // 006F2082 push 0x361564
    c.eax = R32(c.fs_base);  // 006F2087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F208D push eax
    W32(c.fs_base, c.esp);  // 006F208E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006F2095 push ecx
    Push(c, c.esi);  // 006F2096 push esi
    c.esp = c.esp - 0xCu;  // 006F2097 sub esp, 0x0C
    c.ecx = c.esp;  // 006F209A mov ecx, esp
    c.eax = c.esp + 0x28u;  // 006F209C lea eax, [esp+0x28]
    W32(c.esp + 0x10u, c.esp);  // 006F20A0 mov [esp+0x10], esp
    Push(c, c.eax);  // 006F20A4 push eax
    W32(c.esp + 0x20u, 0x0u);  // 006F20A5 mov dword ptr [esp+0x20], 0x00
    W32(c.ecx, 0x0u);  // 006F20AD mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 006F20B3 mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 006F20BA mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x006F20C6);  // 006F20C1 call 0x0045C270
    Push(c, c.ecx);  // 006F20C6 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006F20C7 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 006F20CB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006F20CD mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006F20D1 mov [eax], ecx
    CallAt(c, 0x006ECF70, 0x006F20D8);  // 006F20D3 call 0x006ECF70
    c.esi = R32(c.esp + 0x38u);  // 006F20D8 mov esi, [esp+0x38]
    Push(c, 0x0u);  // 006F20DC push 0x00
    Push(c, 0x1u);  // 006F20DE push 0x01
    Push(c, 0x1u);  // 006F20E0 push 0x01
    Push(c, c.esi);  // 006F20E2 push esi
    CallAt(c, R32(0x9223A0u), 0x006F20E9);  // 006F20E3 call [0x009223A0]
    c.esp = c.esp + 0x20u;  // 006F20E9 add esp, 0x20
    c.eax = 0x32304Cu;  // 006F20EC mov eax, 0x32304C
    Push(c, c.eax);  // 006F20F1 push eax
    Push(c, c.ecx);  // 006F20F2 push ecx
    c.eax = c.esp;  // 006F20F3 mov eax, esp
    W32(c.eax, c.esi);  // 006F20F5 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006F20FC);  // 006F20F7 call 0x0011E570
    Push(c, 0x0u);  // 006F20FC push 0x00
    Push(c, 0x0u);  // 006F20FE push 0x00
    Push(c, 0x0u);  // 006F2100 push 0x00
    Push(c, c.esi);  // 006F2102 push esi
    CallAt(c, R32(0x9223A0u), 0x006F2109);  // 006F2103 call [0x009223A0]
    c.eax = R32(c.esp + 0x34u);  // 006F2109 mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 006F210D add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006F2112 mov dword ptr [esp+0x10], 0xFFFFFFFF
    if (ua != 0) {  // 006F211A jz 0x006F2125
        Push(c, c.eax);  // 006F211C push eax
        CallAt(c, 0x002F5E10, 0x006F2122);  // 006F211D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F2122 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 006F2125 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 006F2129 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006F2130 pop esi
    c.esp = c.esp + 0x10u;  // 006F2131 add esp, 0x10
    return Ret(c);  // 006F2134 ret
}

// Bro_mons1_ss_88s__Event11_ChargeFriendlyChain (006F84C0): calls Scr_HashName ("mons1_ss_88s::Event11_ChargeFriendlyChain"), the script interface's GScr_GetEntVar, Scr_StartThread_ent_ptrvec_ORAN, the script interface's GScr_IsTouching, Scr_Wait, the script interface's GScr_IsTouching, Scr_HashName ("mons1_ss_88s::Event11_ChargeFriendlyChain"), the script interface's GScr_SetEntVar; threads of Scr_StartThread_ent_MONS1
void Bro_mons1_ss_88s__Event11_ChargeFriendlyChain(X86Context& c) {
    Push(c, c.ecx);  // 006F84C0 push ecx
    Push(c, c.esi);  // 006F84C1 push esi
    c.eax = c.esp + 0x4u;  // 006F84C2 lea eax, [esp+0x04]
    Push(c, 0x81B988u);  // 006F84C6 push 0x81B988
    Push(c, c.eax);  // 006F84CB push eax
    CallAt(c, 0x0011D890, 0x006F84D1);  // 006F84CC call 0x0011D890
    c.eax = R32(c.eax);  // 006F84D1 mov eax, [eax]
    c.esi = R32(c.esp + 0x14u);  // 006F84D3 mov esi, [esp+0x14]
    Push(c, c.eax);  // 006F84D7 push eax
    Push(c, 0xE2A210CFu);  // 006F84D8 push 0xE2A210CF
    Push(c, c.esi);  // 006F84DD push esi
    CallAt(c, R32(0x9221C0u), 0x006F84E4);  // 006F84DE call [0x009221C0]
    c.eax = R32(0x921FDCu);  // 006F84E4 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006F84E9 add esp, 0x14
    if (c.eax != 0) {  // 006F84EE jz 0x006F84F5
        c.ecx = c.eax + 0x4u;  // 006F84F0 lea ecx, [eax+0x04]
        goto loc_006F84F7;  // 006F84F3 jmp 0x006F84F7
    }
    c.ecx = 0u;  // 006F84F5 xor ecx, ecx
loc_006F84F7:
    c.eax = c.eax + 0xA64u;  // 006F84F7 add eax, 0xA64
    Push(c, c.eax);  // 006F84FC push eax
    Push(c, c.ecx);  // 006F84FD push ecx
    c.ecx = R32(c.ecx);  // 006F84FE mov ecx, [ecx]
    c.eax = c.esp;  // 006F8500 mov eax, esp
    Push(c, 0x6ECF70u);  // 006F8502 push 0x6ECF70
    Push(c, 0x0u);  // 006F8507 push 0x00
    Push(c, 0x0u);  // 006F8509 push 0x00
    Push(c, 0x0u);  // 006F850B push 0x00
    Push(c, 0x0u);  // 006F850D push 0x00
    W32(c.eax, c.ecx);  // 006F850F mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006F8516);  // 006F8511 call 0x004B1850
    c.edx = R32(0x921FFCu);  // 006F8516 mov edx, [0x00921FFC]
    Push(c, c.esi);  // 006F851C push esi
    Push(c, c.edx);  // 006F851D push edx
    CallAt(c, R32(0x922530u), 0x006F8524);  // 006F851E call [0x00922530]
    c.esp = c.esp + 0x24u;  // 006F8524 add esp, 0x24
    if ((c.eax & 0xFF) == 0) goto loc_006F854E;  // 006F8529 jz 0x006F854E
    goto loc_006F8530;  // 006F852B jmp 0x006F8530
loc_006F8530:
    Push(c, 0x3E4CCCCDu);  // 006F8530 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x006F853A);  // 006F8535 call 0x0011E4F0
    c.eax = R32(0x921FFCu);  // 006F853A mov eax, [0x00921FFC]
    Push(c, c.esi);  // 006F853F push esi
    Push(c, c.eax);  // 006F8540 push eax
    CallAt(c, R32(0x922530u), 0x006F8547);  // 006F8541 call [0x00922530]
    c.esp = c.esp + 0xCu;  // 006F8547 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_006F8530;  // 006F854C jnz 0x006F8530
loc_006F854E:
    c.ecx = c.esp + 0x4u;  // 006F854E lea ecx, [esp+0x04]
    Push(c, 0x81B988u);  // 006F8552 push 0x81B988
    Push(c, c.ecx);  // 006F8557 push ecx
    CallAt(c, 0x0011D890, 0x006F855D);  // 006F8558 call 0x0011D890
    c.eax = R32(c.eax);  // 006F855D mov eax, [eax]
    Push(c, c.eax);  // 006F855F push eax
    Push(c, 0xE2A210CFu);  // 006F8560 push 0xE2A210CF
    Push(c, c.esi);  // 006F8565 push esi
    CallAt(c, R32(0x9221BCu), 0x006F856C);  // 006F8566 call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 006F856C add esp, 0x14
    c.esi = Pop(c);  // 006F856F pop esi
    c.ecx = Pop(c);  // 006F8570 pop ecx
    return Ret(c);  // 006F8571 ret
}

// BroLvl_mons1_EndOn_SetFloat_130c_grenade_danger (006FA490): calls the script interface's Scr_EndOn (2 times), the script interface's ScrActor_SetFloat_130c, ScrWait_NotifyName ("grenade danger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_mons1_EndOn_SetFloat_130c_grenade_danger(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006FA490 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006FA496 push 0xFFFFFFFF
    Push(c, 0x361E0Du);  // 006FA498 push 0x361E0D
    Push(c, c.eax);  // 006FA49D push eax
    W32(c.fs_base, c.esp);  // 006FA49E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006FA4A5 push esi
    Push(c, c.edi);  // 006FA4A6 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 006FA4A7 mov edi, [esp+0x1C]
    Push(c, 0xA79D83C5u);  // 006FA4AB push 0xA79D83C5
    Push(c, c.edi);  // 006FA4B0 push edi
    CallAt(c, R32(0x922188u), 0x006FA4B7);  // 006FA4B1 call [0x00922188]
    c.esi = R32(c.esp + 0x20u);  // 006FA4B7 mov esi, [esp+0x20]
    Push(c, 0x6730AE8u);  // 006FA4BB push 0x6730AE8
    Push(c, c.esi);  // 006FA4C0 push esi
    CallAt(c, R32(0x922188u), 0x006FA4C7);  // 006FA4C1 call [0x00922188]
    Push(c, 0x3F800000u);  // 006FA4C7 push 0x3F800000
    Push(c, c.esi);  // 006FA4CC push esi
    CallAt(c, R32(0x922D54u), 0x006FA4D3);  // 006FA4CD call [0x00922D54]
    c.esp = c.esp + 0x18u;  // 006FA4D3 add esp, 0x18
    Push(c, 0x83AD00u);  // 006FA4D6 push 0x83AD00
    c.ecx = c.esp + 0x20u;  // 006FA4DB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006FA4E4);  // 006FA4DF call 0x0011EB50
    c.eax = R32(c.eax);  // 006FA4E4 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 006FA4E8 mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 006FA4F0 jz 0x006FA4F7
        c.eax = c.eax + 0x6u;  // 006FA4F2 add eax, 0x06
        goto loc_006FA4F9;  // 006FA4F5 jmp 0x006FA4F9
    }
    c.eax = 0u;  // 006FA4F7 xor eax, eax
loc_006FA4F9:
    Push(c, c.eax);  // 006FA4F9 push eax
    Push(c, c.ecx);  // 006FA4FA push ecx
    c.eax = c.esp;  // 006FA4FB mov eax, esp
    W32(c.eax, c.esi);  // 006FA4FD mov [eax], esi
    CallAt(c, 0x0011E750, 0x006FA504);  // 006FA4FF call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006FA504 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006FA507 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006FA50B mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006FA518);  // 006FA513 call 0x0011D640
    Push(c, 0xCu);  // 006FA518 push 0x0C
    CallAt(c, R32(0x922928u), 0x006FA520);  // 006FA51A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006FA520 add esp, 0x04
    if (c.eax != 0) {  // 006FA525 jz 0x006FA539
        W32(c.eax, 0x7F5BA0u);  // 006FA527 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F3670u);  // 006FA52D mov dword ptr [eax+0x04], 0x6F3670
        W32(c.eax + 0x8u, c.edi);  // 006FA534 mov [eax+0x08], edi
        goto loc_006FA53B;  // 006FA537 jmp 0x006FA53B
    }
    c.eax = 0u;  // 006FA539 xor eax, eax
loc_006FA53B:
    Push(c, 0x0u);  // 006FA53B push 0x00
    Push(c, c.eax);  // 006FA53D push eax
    Push(c, c.edi);  // 006FA53E push edi
    Push(c, 0x0u);  // 006FA53F push 0x00
    Push(c, 0x0u);  // 006FA541 push 0x00
    Push(c, 0x0u);  // 006FA543 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FA54B);  // 006FA545 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 006FA54B mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 006FA54F add esp, 0x18
    c.edi = Pop(c);  // 006FA552 pop edi
    W32(c.fs_base, c.ecx);  // 006FA553 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006FA55A pop esi
    c.esp = c.esp + 0xCu;  // 006FA55B add esp, 0x0C
    return Ret(c);  // 006FA55E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D2E80) { decomp::BroLvl_mons1_EndOnString_Ent_PlaySoundWithNotify_death(ctx); }
DECOMP_FUNC(006D57D0) { decomp::BroLvl_mons1_Event11Hilltop(ctx); }
DECOMP_FUNC(006DAAA0) { decomp::BroLvl_mons1_EndOnString_IsAlive(ctx); }
DECOMP_FUNC(006DAF10) { decomp::BroLvl_mons1_GetTime_Wait(ctx); }
DECOMP_FUNC(006DC760) { decomp::BroLvl_mons1_Wait_PlaySoundWithNotify_MON_E05LAH_HAW_LetsgoCor(ctx); }
DECOMP_FUNC(006E2A40) { decomp::BroLvl_mons1_Call(ctx); }
DECOMP_FUNC(006EE650) { decomp::BroLvl_mons1_AnimSingleAtEnt_Free_6EE650(ctx); }
DECOMP_FUNC(006EEC20) { decomp::BroScr_AnimLoopAtNodeArrayCall_MONS1_6EEC20(ctx); }
DECOMP_FUNC(006F2080) { decomp::BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_StartThreadsLoop_MONS1(ctx); }
DECOMP_FUNC(006F84C0) { decomp::Bro_mons1_ss_88s__Event11_ChargeFriendlyChain(ctx); }
DECOMP_FUNC(006FA490) { decomp::BroLvl_mons1_EndOn_SetFloat_130c_grenade_danger(ctx); }
