// script / MONS1 mission section, agent 2 round 33: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_mons1_PlaneTurretsFire_RandomFloatRange_stop_firing (006D3490): calls BroScr_PlaneTurretsFire, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_HashName ("stop firing"), the script interface's Scr_QueueNotify (notify hashes 0x3F000000, 0x3DCCCCCD)
void BroLvl_mons1_PlaneTurretsFire_RandomFloatRange_stop_firing(X86Context& c) {
    Push(c, c.esi);  // 006D3490 push esi
    c.esi = R32(c.esp + 0x8u);  // 006D3491 mov esi, [esp+0x08]
loc_006D3495:
    Push(c, c.ecx);  // 006D3495 push ecx
    c.eax = c.esp;  // 006D3496 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 006D3498 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 006D349B push ecx
    c.eax = c.esp;  // 006D349C mov eax, esp
    W32(c.eax, c.esi);  // 006D349E mov [eax], esi
    CallAt(c, 0x00132280, 0x006D34A5);  // 006D34A0 call 0x00132280
    Push(c, 0x3F000000u);  // 006D34A5 push 0x3F000000
    Push(c, 0x3DCCCCCDu);  // 006D34AA push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x006D34B5);  // 006D34AF call [0x00922238]
    FstpF(c, c.esp + 0xCu);  // 006D34B5 fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 006D34B9 add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x006D34C1);  // 006D34BC call 0x0011E4F0
    c.eax = c.esp + 0xCu;  // 006D34C1 lea eax, [esp+0x0C]
    Push(c, 0x819AE4u);  // 006D34C5 push 0x819AE4
    Push(c, c.eax);  // 006D34CA push eax
    CallAt(c, 0x0011D890, 0x006D34D0);  // 006D34CB call 0x0011D890
    c.ecx = R32(c.eax);  // 006D34D0 mov ecx, [eax]
    Push(c, c.ecx);  // 006D34D2 push ecx
    Push(c, c.esi);  // 006D34D3 push esi
    CallAt(c, R32(0x9221A4u), 0x006D34DA);  // 006D34D4 call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 006D34DA add esp, 0x14
    goto loc_006D3495;  // 006D34DD jmp 0x006D3495
}

// BroLvl_mons1_EndOnString_SetHealth_death (006D4220): calls Scr_EndOnString ("death"), the script interface's ScrEnt_SetHealth, the script interface's ScrEnt_GetHealth, ScrWait_NotifyName ("damage"), the script interface's ScrEnt_SetHealth, Scr_Wait
void BroLvl_mons1_EndOnString_SetHealth_death(X86Context& c) {
    Push(c, c.esi);  // 006D4220 push esi
    c.esi = R32(c.esp + 0x8u);  // 006D4221 mov esi, [esp+0x08]
    Push(c, c.edi);  // 006D4225 push edi
    Push(c, 0x831F60u);  // 006D4226 push 0x831F60
    Push(c, c.ecx);  // 006D422B push ecx
    c.eax = c.esp;  // 006D422C mov eax, esp
    W32(c.eax, c.esi);  // 006D422E mov [eax], esi
    CallAt(c, 0x0011D930, 0x006D4235);  // 006D4230 call 0x0011D930
    Push(c, 0x5F5E100u);  // 006D4235 push 0x5F5E100
    Push(c, c.esi);  // 006D423A push esi
    CallAt(c, R32(0x922B94u), 0x006D4241);  // 006D423B call [0x00922B94]
    Push(c, c.esi);  // 006D4241 push esi
    CallAt(c, R32(0x922B90u), 0x006D4248);  // 006D4242 call [0x00922B90]
    c.edi = c.eax;  // 006D4248 mov edi, eax
loc_006D424A:
    c.esp = c.esp + 0x14u;  // 006D424A add esp, 0x14
    Push(c, 0x836254u);  // 006D424D push 0x836254
    Push(c, c.ecx);  // 006D4252 push ecx
    c.eax = c.esp;  // 006D4253 mov eax, esp
    W32(c.eax, c.esi);  // 006D4255 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006D425C);  // 006D4257 call 0x0011E750
    Push(c, c.edi);  // 006D425C push edi
    Push(c, c.esi);  // 006D425D push esi
    CallAt(c, R32(0x922B94u), 0x006D4264);  // 006D425E call [0x00922B94]
    Push(c, 0x3E800000u);  // 006D4264 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006D426E);  // 006D4269 call 0x0011E4F0
    goto loc_006D424A;  // 006D426E jmp 0x006D424A
}

// BroLvl_mons1_HashName_WaitTill_objective_11_2_complete (006D4F90): calls Scr_HashName ("objective 11_2 complete"), Scr_WaitTill; sets to 1 the byte +0x914 of an object it holds (the level object for a notify)
void BroLvl_mons1_HashName_WaitTill_objective_11_2_complete(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 006D4F90 push ecx
    c.eax = R32(0x921FDCu);  // 006D4F91 mov eax, [0x00921FDC]
    W8(c.eax + 0x914u, uint8_t(0x0u));  // 006D4F96 mov byte ptr [eax+0x914], 0x00
    c.eax = R32(0x921FDCu);  // 006D4F9D mov eax, [0x00921FDC]
    ua = c.eax;
    Push(c, c.esi);  // 006D4FA4 push esi
    if (ua != 0) {  // 006D4FA5 jz 0x006D4FAC
        c.esi = c.eax + 0x4u;  // 006D4FA7 lea esi, [eax+0x04]
        goto loc_006D4FAE;  // 006D4FAA jmp 0x006D4FAE
    }
    c.esi = 0u;  // 006D4FAC xor esi, esi
loc_006D4FAE:
    c.ecx = c.esp + 0x4u;  // 006D4FAE lea ecx, [esp+0x04]
    Push(c, 0x819D50u);  // 006D4FB2 push 0x819D50
    Push(c, c.ecx);  // 006D4FB7 push ecx
    CallAt(c, 0x0011D890, 0x006D4FBD);  // 006D4FB8 call 0x0011D890
    c.edx = R32(c.eax);  // 006D4FBD mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 006D4FBF add esp, 0x08
    Push(c, c.edx);  // 006D4FC2 push edx
    Push(c, c.ecx);  // 006D4FC3 push ecx
    c.ecx = R32(c.esi);  // 006D4FC4 mov ecx, [esi]
    c.eax = c.esp;  // 006D4FC6 mov eax, esp
    W32(c.eax, c.ecx);  // 006D4FC8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D4FCF);  // 006D4FCA call 0x0011E570
    c.edx = R32(0x921FDCu);  // 006D4FCF mov edx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006D4FD5 add esp, 0x08
    W8(c.edx + 0x914u, uint8_t(0x1u));  // 006D4FD8 mov byte ptr [edx+0x914], 0x01
    c.esi = Pop(c);  // 006D4FDF pop esi
    c.ecx = Pop(c);  // 006D4FE0 pop ecx
    return Ret(c);  // 006D4FE1 ret
}

// BroLvl_mons1_EndOn_SetInt_1308 (006D5960): calls the script interface's Scr_EndOn (2 times), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetInt_7e8, Scr_Wait
void BroLvl_mons1_EndOn_SetInt_1308(X86Context& c) {
    Push(c, c.esi);  // 006D5960 push esi
    c.esi = R32(c.esp + 0x8u);  // 006D5961 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 006D5965 push 0x6730AE8
    Push(c, c.esi);  // 006D596A push esi
    CallAt(c, R32(0x922188u), 0x006D5971);  // 006D596B call [0x00922188]
    c.eax = R32(0x921FDCu);  // 006D5971 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006D5976 add esp, 0x08
    if (c.eax != 0) {  // 006D597B jz 0x006D5982
        c.eax = c.eax + 0x4u;  // 006D597D add eax, 0x04
        goto loc_006D5984;  // 006D5980 jmp 0x006D5984
    }
    c.eax = 0u;  // 006D5982 xor eax, eax
loc_006D5984:
    c.eax = R32(c.eax);  // 006D5984 mov eax, [eax]
    Push(c, 0xDEB2EFE3u);  // 006D5986 push 0xDEB2EFE3
    Push(c, c.eax);  // 006D598B push eax
    CallAt(c, R32(0x922188u), 0x006D5992);  // 006D598C call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006D5992 add esp, 0x08
loc_006D5995:
    Push(c, 0x0u);  // 006D5995 push 0x00
    Push(c, c.esi);  // 006D5997 push esi
    CallAt(c, R32(0x922D24u), 0x006D599E);  // 006D5998 call [0x00922D24]
    Push(c, 0x1u);  // 006D599E push 0x01
    Push(c, c.esi);  // 006D59A0 push esi
    CallAt(c, R32(0x922D14u), 0x006D59A7);  // 006D59A1 call [0x00922D14]
    Push(c, 0x3DCCCCCDu);  // 006D59A7 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006D59B1);  // 006D59AC call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 006D59B1 add esp, 0x14
    goto loc_006D5995;  // 006D59B4 jmp 0x006D5995
}

// BroLvl_mons1_LinkTo_WaitTill (006D5CF0): calls the script interface's GScr_LinkTo, Scr_WaitTill, the script interface's GScr_Unlink, the script interface's GScr_Delete
void BroLvl_mons1_LinkTo_WaitTill(X86Context& c) {
    Push(c, c.esi);  // 006D5CF0 push esi
    c.esi = R32(c.esp + 0xCu);  // 006D5CF1 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 006D5CF5 push edi
    c.edi = R32(c.esp + 0x14u);  // 006D5CF6 mov edi, [esp+0x14]
    Push(c, c.esi);  // 006D5CFA push esi
    Push(c, c.edi);  // 006D5CFB push edi
    CallAt(c, R32(0x9224FCu), 0x006D5D02);  // 006D5CFC call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 006D5D02 add esp, 0x08
    c.eax = 0x485DE552u;  // 006D5D05 mov eax, 0x485DE552
    Push(c, c.eax);  // 006D5D0A push eax
    Push(c, c.ecx);  // 006D5D0B push ecx
    c.eax = c.esp;  // 006D5D0C mov eax, esp
    W32(c.eax, c.esi);  // 006D5D0E mov [eax], esi
    CallAt(c, 0x0011E570, 0x006D5D15);  // 006D5D10 call 0x0011E570
    Push(c, c.edi);  // 006D5D15 push edi
    CallAt(c, R32(0x92250Cu), 0x006D5D1C);  // 006D5D16 call [0x0092250C]
    Push(c, c.esi);  // 006D5D1C push esi
    CallAt(c, R32(0x922540u), 0x006D5D23);  // 006D5D1D call [0x00922540]
    c.esp = c.esp + 0x10u;  // 006D5D23 add esp, 0x10
    c.edi = Pop(c);  // 006D5D26 pop edi
    c.esi = Pop(c);  // 006D5D27 pop esi
    return Ret(c);  // 006D5D28 ret
}

// BroLvl_mons1_Wait (006D6A40): calls Scr_Wait
void BroLvl_mons1_Wait(X86Context& c) {
    Push(c, c.esi);  // 006D6A40 push esi
    c.esi = uint32_t(sse_cvtt(F(c.esp + 0x8u)));  // 006D6A41 cvttss2si esi, [esp+0x08]
    if (int32_t(c.esi) <= 0) goto loc_006D6A68;  // 006D6A49 jle 0x006D6A68
    Push(c, c.edi);  // 006D6A4B push edi
    c.edi = R32(c.esp + 0x10u);  // 006D6A4C mov edi, [esp+0x10]
loc_006D6A50:
    if (uint32_t(R8(c.edi)) == 0x0u) {  // 006D6A53 jnz 0x006D6A67
        Push(c, 0x3F800000u);  // 006D6A55 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x006D6A5F);  // 006D6A5A call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006D6A5F add esp, 0x04
        c.esi = c.esi - 1u;  // 006D6A62 dec esi
        if (int32_t(c.esi) > 0) goto loc_006D6A50;  // 006D6A65 jnle 0x006D6A50
    }
    c.edi = Pop(c);  // 006D6A67 pop edi
loc_006D6A68:
    c.esi = Pop(c);  // 006D6A68 pop esi
    return Ret(c);  // 006D6A69 ret
}

// BroLvl_mons1_Wait_GetOrigin (006DA980): calls Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake
void BroLvl_mons1_Wait_GetOrigin(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 006DA980 sub esp, 0x18
    Push(c, 0x40D00000u);  // 006DA983 push 0x40D00000
    CallAt(c, 0x0011E4F0, 0x006DA98D);  // 006DA988 call 0x0011E4F0
    c.eax = R32(0x921FFCu);  // 006DA98D mov eax, [0x00921FFC]
    Push(c, c.eax);  // 006DA992 push eax
    c.ecx = c.esp + 0x14u;  // 006DA993 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006DA997 push ecx
    CallAt(c, R32(0x922B20u), 0x006DA99E);  // 006DA998 call [0x00922B20]
    c.edx = R32(c.eax);  // 006DA99E mov edx, [eax]
    W32(c.esp + 0xCu, c.edx);  // 006DA9A0 mov [esp+0x0C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006DA9A4 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 006DA9A7 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x8u);  // 006DA9AB mov edx, [eax+0x08]
    Push(c, 0x44834000u);  // 006DA9AE push 0x44834000
    c.eax = c.esp + 0x10u;  // 006DA9B3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006DA9B7 push eax
    Push(c, 0x40400000u);  // 006DA9B8 push 0x40400000
    Push(c, 0x3E4CCCCDu);  // 006DA9BD push 0x3E4CCCCD
    W32(c.esp + 0x24u, c.edx);  // 006DA9C2 mov [esp+0x24], edx
    CallAt(c, R32(0x922444u), 0x006DA9CC);  // 006DA9C6 call [0x00922444]
    c.esp = c.esp + 0x34u;  // 006DA9CC add esp, 0x34
    return Ret(c);  // 006DA9CF ret
}

// BroLvl_mons1_Wait_MusicStop_BG_Mons_4_Battle (006DAB70): calls Scr_Wait, the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay ("BG_Mons_4_Battle"); in an SEH frame, its script strings released
void BroLvl_mons1_Wait_MusicStop_BG_Mons_4_Battle(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DAB70 push 0xFFFFFFFF
    Push(c, 0x35FE4Cu);  // 006DAB72 push 0x35FE4C
    c.eax = R32(c.fs_base);  // 006DAB77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DAB7D push eax
    W32(c.fs_base, c.esp);  // 006DAB7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006DAB85 push ecx
    Push(c, 0x41B80000u);  // 006DAB86 push 0x41B80000
    CallAt(c, 0x0011E4F0, 0x006DAB90);  // 006DAB8B call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006DAB90 mov eax, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x971u)));  // 006DAB95 mov al, byte ptr [eax+0x971]
    c.esp = c.esp + 0x4u;  // 006DAB9B add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 006DABA0 jnz 0x006DABEA
        Push(c, 0x0u);  // 006DABA2 push 0x00
        CallAt(c, R32(0x92230Cu), 0x006DABAA);  // 006DABA4 call [0x0092230C]
        Push(c, 0x3DCCCCCDu);  // 006DABAA push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x006DABB4);  // 006DABAF call 0x0011E4F0
        c.esp = c.esp + 0x8u;  // 006DABB4 add esp, 0x08
        Push(c, 0x81A464u);  // 006DABB7 push 0x81A464
        c.ecx = c.esp + 0x4u;  // 006DABBC lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x006DABC5);  // 006DABC0 call 0x0011EB50
        c.ecx = c.esp;  // 006DABC5 lea ecx, [esp]
        Push(c, c.ecx);  // 006DABC8 push ecx
        W32(c.esp + 0x10u, 0x0u);  // 006DABC9 mov dword ptr [esp+0x10], 0x00
        CallAt(c, R32(0x922308u), 0x006DABD7);  // 006DABD1 call [0x00922308]
        c.esp = c.esp + 0x4u;  // 006DABD7 add esp, 0x04
        c.ecx = c.esp;  // 006DABDA lea ecx, [esp]
        W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006DABDD mov dword ptr [esp+0x0C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006DABEA);  // 006DABE5 call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x4u);  // 006DABEA mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006DABEE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006DABF5 add esp, 0x10
    return Ret(c);  // 006DABF8 ret
}

// BroLvl_mons1_GetTime_Wait_6DB62D (006DB62D): calls the script interface's GScr_GetTime, Scr_Wait (the same code as BroLvl_troina_GetTime_Wait, 0x0066903D, of TROINA)
void BroLvl_mons1_GetTime_Wait_6DB62D(X86Context& c) {
    c.ecx = c.ecx;  // 006DB62D lea ecx, [ecx]
loc_006DB630:
    CallAt(c, R32(0x9223C4u), 0x006DB636);  // 006DB630 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 006DB636 movss xmm1, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006DB63C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 006DB643 jbe 0x006DB64C
        c.eax = 0x1u;  // 006DB645 mov eax, 0x01
        goto loc_006DB64E;  // 006DB64A jmp 0x006DB64E
    }
    c.eax = 0u;  // 006DB64C xor eax, eax
loc_006DB64E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006DB64E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006DB659 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006DB65D jnp 0x006DB67F
        Push(c, 0x3D4CCCCDu);  // 006DB65F push 0x3D4CCCCD
        CallAt(c, 0x0011E4F0, 0x006DB669);  // 006DB664 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006DB669 add esp, 0x04
        goto loc_006DB630;  // 006DB66C jmp 0x006DB630
    }
    c.edi = Pop(c);  // 006DB67F pop edi
    c.esi = Pop(c);  // 006DB680 pop esi
    return Ret(c);  // 006DB681 ret
}

// BroLvl_mons1_Notify3D4CCCCD_6DB690 (006DB690): calls the script interface's Scr_QueueNotify, the script interface's Scr_EndOn, Scr_Wait (notify hash 0x3D4CCCCD) (the same code as BroLvl_troina_Notify3D4CCCCD, 0x006690A0, of TROINA)
void BroLvl_mons1_Notify3D4CCCCD_6DB690(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 006DB690 mov eax, [0x00922EB4]
    Push(c, c.esi);  // 006DB695 push esi
    c.esi = R32(c.esp + 0x24u);  // 006DB696 mov esi, [esp+0x24]
    if (c.esi == c.eax) goto loc_006DB6E0;  // 006DB69C jz 0x006DB6E0
    c.eax = R32(0x921FDCu);  // 006DB69E mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006DB6A5 jz 0x006DB6AC
        c.eax = c.eax + 0x4u;  // 006DB6A7 add eax, 0x04
        goto loc_006DB6AE;  // 006DB6AA jmp 0x006DB6AE
    }
    c.eax = 0u;  // 006DB6AC xor eax, eax
loc_006DB6AE:
    c.eax = R32(c.eax);  // 006DB6AE mov eax, [eax]
    Push(c, c.esi);  // 006DB6B0 push esi
    Push(c, c.eax);  // 006DB6B1 push eax
    CallAt(c, R32(0x9221A4u), 0x006DB6B8);  // 006DB6B2 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 006DB6B8 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006DB6BD add esp, 0x08
    if (c.eax != 0) {  // 006DB6C2 jz 0x006DB6C9
        c.eax = c.eax + 0x4u;  // 006DB6C4 add eax, 0x04
        goto loc_006DB6CB;  // 006DB6C7 jmp 0x006DB6CB
    }
    c.eax = 0u;  // 006DB6C9 xor eax, eax
loc_006DB6CB:
    c.eax = R32(c.eax);  // 006DB6CB mov eax, [eax]
    Push(c, c.esi);  // 006DB6CD push esi
    Push(c, c.eax);  // 006DB6CE push eax
    CallAt(c, R32(0x922188u), 0x006DB6D5);  // 006DB6CF call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006DB6D5 add esp, 0x08
    goto loc_006DB6E0;  // 006DB6D8 jmp 0x006DB6E0
loc_006DB6E0:
    Push(c, 0x3D4CCCCDu);  // 006DB6E0 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006DB6EA);  // 006DB6E5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DB6EA add esp, 0x04
    goto loc_006DB6E0;  // 006DB6ED jmp 0x006DB6E0
}

// BroLvl_mons1_Wait_SetEntFlag400 (006DE180): calls Scr_Wait, the script interface's GScr_SetEntFlag400, the script interface's GScr_Delete
void BroLvl_mons1_Wait_SetEntFlag400(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 006DE180 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 006DE184 mov [esp+0x0C], ecx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 006DE188 movss xmm0, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006DE195 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006DE199 jnp 0x006DE1A4
        Push(c, c.ecx);  // 006DE19B push ecx
        CallAt(c, 0x0011E4F0, 0x006DE1A1);  // 006DE19C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006DE1A1 add esp, 0x04
    }
    Push(c, c.esi);  // 006DE1A4 push esi
    c.esi = R32(c.esp + 0xCu);  // 006DE1A5 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 006DE1A9 push esi
    CallAt(c, R32(0x922568u), 0x006DE1B0);  // 006DE1AA call [0x00922568]
    Push(c, c.esi);  // 006DE1B0 push esi
    CallAt(c, R32(0x922540u), 0x006DE1B7);  // 006DE1B1 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 006DE1B7 add esp, 0x08
    c.esi = Pop(c);  // 006DE1BA pop esi
    return Ret(c);  // 006DE1BB ret
}

// BroLvl_mons1_Default_EF6522F9_Delete (006DECD0): calls ScrField_Default_EF6522F9, the script interface's GScr_Delete, ScrField_Default_EEAD8089, the script interface's GScr_Delete, Scr_WaitFrames, the script interface's GScr_Delete
void BroLvl_mons1_Default_EF6522F9_Delete(X86Context& c) {
    Push(c, c.esi);  // 006DECD0 push esi
    c.esi = R32(c.esp + 0x8u);  // 006DECD1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 006DECD5 push esi
    CallAt(c, R32(0x922214u), 0x006DECDC);  // 006DECD6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DECDC add esp, 0x04
    if (c.eax != 0) {  // 006DECE1 jz 0x006DECF9
        Push(c, c.ecx);  // 006DECE3 push ecx
        c.eax = c.esp;  // 006DECE4 mov eax, esp
        W32(c.eax, c.esi);  // 006DECE6 mov [eax], esi
        CallAt(c, 0x0012E160, 0x006DECED);  // 006DECE8 call 0x0012E160
        c.eax = R32(c.eax);  // 006DECED mov eax, [eax]
        Push(c, c.eax);  // 006DECEF push eax
        CallAt(c, R32(0x922540u), 0x006DECF6);  // 006DECF0 call [0x00922540]
        c.esp = c.esp + 0x8u;  // 006DECF6 add esp, 0x08
    }
    Push(c, c.ecx);  // 006DECF9 push ecx
    c.eax = c.esp;  // 006DECFA mov eax, esp
    W32(c.eax, c.esi);  // 006DECFC mov [eax], esi
    CallAt(c, 0x0012ED10, 0x006DED03);  // 006DECFE call 0x0012ED10
    c.ecx = R32(c.eax);  // 006DED03 mov ecx, [eax]
    Push(c, c.ecx);  // 006DED05 push ecx
    CallAt(c, R32(0x922540u), 0x006DED0C);  // 006DED06 call [0x00922540]
    Push(c, 0x0u);  // 006DED0C push 0x00
    CallAt(c, 0x0011E540, 0x006DED13);  // 006DED0E call 0x0011E540
    Push(c, c.esi);  // 006DED13 push esi
    CallAt(c, R32(0x922540u), 0x006DED1A);  // 006DED14 call [0x00922540]
    c.esp = c.esp + 0x10u;  // 006DED1A add esp, 0x10
    c.esi = Pop(c);  // 006DED1D pop esi
    return Ret(c);  // 006DED1E ret
}

// BroLvl_mons1_ScrWait_NotifyName_Delete_reached_end_node (006DF850): calls ScrWait_NotifyName ("reached_end_node"), the script interface's GScr_Delete
void BroLvl_mons1_ScrWait_NotifyName_Delete_reached_end_node(X86Context& c) {
    Push(c, c.esi);  // 006DF850 push esi
    c.esi = R32(c.esp + 0x8u);  // 006DF851 mov esi, [esp+0x08]
    Push(c, 0x83ABFCu);  // 006DF855 push 0x83ABFC
    Push(c, c.ecx);  // 006DF85A push ecx
    c.eax = c.esp;  // 006DF85B mov eax, esp
    W32(c.eax, c.esi);  // 006DF85D mov [eax], esi
    CallAt(c, 0x0011E750, 0x006DF864);  // 006DF85F call 0x0011E750
    Push(c, c.esi);  // 006DF864 push esi
    CallAt(c, R32(0x922214u), 0x006DF86B);  // 006DF865 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 006DF86B add esp, 0x0C
    if (c.eax != 0) {  // 006DF870 jz 0x006DF87C
        Push(c, c.esi);  // 006DF872 push esi
        CallAt(c, R32(0x922540u), 0x006DF879);  // 006DF873 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006DF879 add esp, 0x04
    }
    c.esi = Pop(c);  // 006DF87C pop esi
    return Ret(c);  // 006DF87D ret
}

// BroLvl_mons1_GetCvarInt_WaitFrames_debug_delaney_movement (006E3FE8): calls the script interface's GScr_GetCvarInt ("debug_delaney_movement"), Scr_WaitFrames, the script interface's GScr_GetCvarInt ("debug_delaney_movement"), Scr_Wait
void BroLvl_mons1_GetCvarInt_WaitFrames_debug_delaney_movement(X86Context& c) {
    c.esp = c.esp;  // 006E3FE8 lea esp, [esp]
loc_006E3FF0:
    Push(c, 0x81AC08u);  // 006E3FF0 push 0x81AC08
    CallAt(c, R32(0x9222DCu), 0x006E3FFB);  // 006E3FF5 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 006E3FFB add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_006E401B;  // 006E4000 jle 0x006E401B
loc_006E4002:
    Push(c, 0x0u);  // 006E4002 push 0x00
    CallAt(c, 0x0011E540, 0x006E4009);  // 006E4004 call 0x0011E540
    Push(c, 0x81AC08u);  // 006E4009 push 0x81AC08
    CallAt(c, R32(0x9222DCu), 0x006E4014);  // 006E400E call [0x009222DC]
    c.esp = c.esp + 0x8u;  // 006E4014 add esp, 0x08
    if (int32_t(c.eax) > 0) goto loc_006E4002;  // 006E4019 jnle 0x006E4002
loc_006E401B:
    Push(c, 0x3F800000u);  // 006E401B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006E4025);  // 006E4020 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006E4025 add esp, 0x04
    goto loc_006E3FF0;  // 006E4028 jmp 0x006E3FF0
}

// BroLvl_mons1_Call (006E5880): calls 0x6E57C0
void BroLvl_mons1_Call(X86Context& c) {
    c.eax = R32(0x922E88u);  // 006E5880 mov eax, [0x00922E88]
    c.ecx = R32(c.esp + 0xCu);  // 006E5885 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 006E5889 mov edx, [esp+0x08]
    Push(c, c.eax);  // 006E588D push eax
    Push(c, c.ecx);  // 006E588E push ecx
    Push(c, c.ecx);  // 006E588F push ecx
    c.eax = c.esp;  // 006E5890 mov eax, esp
    Push(c, c.ecx);  // 006E5892 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 006E5893 mov ecx, [esp+0x14]
    W32(c.eax, c.edx);  // 006E5897 mov [eax], edx
    c.eax = c.esp;  // 006E5899 mov eax, esp
    W32(c.eax, c.ecx);  // 006E589B mov [eax], ecx
    CallAt(c, 0x006E57C0, 0x006E58A2);  // 006E589D call 0x006E57C0
    c.esp = c.esp + 0x10u;  // 006E58A2 add esp, 0x10
    return Ret(c);  // 006E58A5 ret
}

// BroLvl_mons1_Wait_Free (006ED16A): calls Scr_Wait, Scr_Free; in an SEH frame, its script strings released
void BroLvl_mons1_Wait_Free(X86Context& c) {
    uint32_t ua = 0;
    c.ebx = c.ebx;  // 006ED16A lea ebx, [ebx]
loc_006ED170:
    Push(c, 0x3DCCCCCDu);  // 006ED170 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006ED17A);  // 006ED175 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006ED17A mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA1Cu);  // 006ED17F mov eax, [eax+0xA1C]
    c.ecx = 0u;  // 006ED185 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 006ED187 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 006ED18C setl cl
    c.eax = c.ecx;  // 006ED18F mov eax, ecx
    if (c.eax != 0) goto loc_006ED170;  // 006ED193 jnz 0x006ED170
    c.eax = R32(c.esp + 0x20u);  // 006ED195 mov eax, [esp+0x20]
    ua = c.eax;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006ED19B mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006ED1A3 jz 0x006ED1AE
        Push(c, c.eax);  // 006ED1A5 push eax
        CallAt(c, 0x002F5E10, 0x006ED1AB);  // 006ED1A6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006ED1AB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006ED1AE mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006ED1B2 pop edi
    c.esi = Pop(c);  // 006ED1B3 pop esi
    c.ebp = Pop(c);  // 006ED1B4 pop ebp
    W32(c.fs_base, c.ecx);  // 006ED1B5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006ED1BC pop ebx
    c.esp = c.esp + 0xCu;  // 006ED1BD add esp, 0x0C
    return Ret(c);  // 006ED1C0 ret
}

// BroLvl_mons1_Call_6EE910 (006EE910): calls 0x6EE700 (the same code as BroLvl_troina_Call, 0x00674E70, of TROINA)
void BroLvl_mons1_Call_6EE910(X86Context& c) {
    Push(c, c.ecx);  // 006EE910 push ecx
    c.eax = R32(0x922EA4u);  // 006EE911 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 006EE916 push eax
    Push(c, c.ecx);  // 006EE917 push ecx
    c.ecx = R32(0x922E84u);  // 006EE918 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 006EE91E mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006EE920 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 006EE924 mov [eax], ecx
    c.edx = R32(0x922EA0u);  // 006EE926 mov edx, [0x00922EA0]
    Push(c, c.edx);  // 006EE92C push edx
    Push(c, c.ecx);  // 006EE92D push ecx
    c.ecx = c.esp;  // 006EE92E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006EE930 mov [esp+0x10], esp
    Push(c, 0x922E90u);  // 006EE934 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x006EE93E);  // 006EE939 call 0x0011D5E0
    c.eax = R32(c.esp + 0x1Cu);  // 006EE93E mov eax, [esp+0x1C]
    Push(c, c.eax);  // 006EE942 push eax
    Push(c, c.ecx);  // 006EE943 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 006EE944 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 006EE948 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006EE94A mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006EE94E mov [eax], ecx
    CallAt(c, 0x006EE700, 0x006EE955);  // 006EE950 call 0x006EE700
    c.esp = c.esp + 0x1Cu;  // 006EE955 add esp, 0x1C
    return Ret(c);  // 006EE958 ret
}

// BroLvl_mons1_Call_6EEBD0 (006EEBD0): calls 0x6EE700 (the same code as BroLvl_pianlupo_Call, 0x00627250, of PIANLUPO)
void BroLvl_mons1_Call_6EEBD0(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 006EEBD0 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 006EEBD4 push eax
    Push(c, c.ecx);  // 006EEBD5 push ecx
    c.ecx = R32(0x922E84u);  // 006EEBD6 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 006EEBDC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006EEBDE mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006EEBE2 mov [eax], ecx
    c.edx = R32(0x922EA0u);  // 006EEBE4 mov edx, [0x00922EA0]
    Push(c, c.edx);  // 006EEBEA push edx
    Push(c, c.ecx);  // 006EEBEB push ecx
    c.ecx = c.esp;  // 006EEBEC mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006EEBEE mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 006EEBF2 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x006EEBFC);  // 006EEBF7 call 0x0011D5E0
    c.eax = R32(c.esp + 0x18u);  // 006EEBFC mov eax, [esp+0x18]
    Push(c, c.eax);  // 006EEC00 push eax
    Push(c, c.ecx);  // 006EEC01 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 006EEC02 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 006EEC06 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006EEC08 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006EEC0C mov [eax], ecx
    CallAt(c, 0x006EE700, 0x006EEC13);  // 006EEC0E call 0x006EE700
    c.esp = c.esp + 0x18u;  // 006EEC13 add esp, 0x18
    return Ret(c);  // 006EEC16 ret
}

// BroLvl_mons1_Call_708240 (00708240): calls BroLvl_mons1_DroneMoveForward; in an SEH frame, its script strings released (the same code as BroLvl_oran_Call, 0x00470FE0, of ORAN)
void BroLvl_mons1_Call_708240(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00708240 push 0xFFFFFFFF
    Push(c, 0x362956u);  // 00708242 push 0x362956
    c.eax = R32(c.fs_base);  // 00708247 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0070824D push eax
    W32(c.fs_base, c.esp);  // 0070824E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00708255 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00708256 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 0070825E movss [esp], xmm0
    c.eax = R32(c.esp);  // 00708263 mov eax, [esp]
    Push(c, c.eax);  // 00708266 push eax
    Push(c, c.ecx);  // 00708267 push ecx
    c.edx = c.esp + 0x20u;  // 00708268 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 0070826C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0070826E mov [esp+0x08], esp
    Push(c, c.edx);  // 00708272 push edx
    W32(c.esp + 0x18u, 0x0u);  // 00708273 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00708280);  // 0070827B call 0x0011D5E0
    Push(c, c.ecx);  // 00708280 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00708281 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00708285 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00708287 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0070828B mov [eax], ecx
    CallAt(c, 0x00706E50, 0x00708292);  // 0070828D call 0x00706E50
    c.esp = c.esp + 0xCu;  // 00708292 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00708295 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00708299 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007082A6);  // 007082A1 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 007082A6 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007082AA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 007082B1 add esp, 0x10
    return Ret(c);  // 007082B4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D3490) { decomp::BroLvl_mons1_PlaneTurretsFire_RandomFloatRange_stop_firing(ctx); }
DECOMP_FUNC(006D4220) { decomp::BroLvl_mons1_EndOnString_SetHealth_death(ctx); }
DECOMP_FUNC(006D4F90) { decomp::BroLvl_mons1_HashName_WaitTill_objective_11_2_complete(ctx); }
DECOMP_FUNC(006D5960) { decomp::BroLvl_mons1_EndOn_SetInt_1308(ctx); }
DECOMP_FUNC(006D5CF0) { decomp::BroLvl_mons1_LinkTo_WaitTill(ctx); }
DECOMP_FUNC(006D6A40) { decomp::BroLvl_mons1_Wait(ctx); }
DECOMP_FUNC(006DA980) { decomp::BroLvl_mons1_Wait_GetOrigin(ctx); }
DECOMP_FUNC(006DAB70) { decomp::BroLvl_mons1_Wait_MusicStop_BG_Mons_4_Battle(ctx); }
DECOMP_FUNC(006DB62D) { decomp::BroLvl_mons1_GetTime_Wait_6DB62D(ctx); }
DECOMP_FUNC(006DB690) { decomp::BroLvl_mons1_Notify3D4CCCCD_6DB690(ctx); }
DECOMP_FUNC(006DE180) { decomp::BroLvl_mons1_Wait_SetEntFlag400(ctx); }
DECOMP_FUNC(006DECD0) { decomp::BroLvl_mons1_Default_EF6522F9_Delete(ctx); }
DECOMP_FUNC(006DF850) { decomp::BroLvl_mons1_ScrWait_NotifyName_Delete_reached_end_node(ctx); }
DECOMP_FUNC(006E3FE8) { decomp::BroLvl_mons1_GetCvarInt_WaitFrames_debug_delaney_movement(ctx); }
DECOMP_FUNC(006E5880) { decomp::BroLvl_mons1_Call(ctx); }
DECOMP_FUNC(006ED16A) { decomp::BroLvl_mons1_Wait_Free(ctx); }
DECOMP_FUNC(006EE910) { decomp::BroLvl_mons1_Call_6EE910(ctx); }
DECOMP_FUNC(006EEBD0) { decomp::BroLvl_mons1_Call_6EEBD0(ctx); }
DECOMP_FUNC(00708240) { decomp::BroLvl_mons1_Call_708240(ctx); }
