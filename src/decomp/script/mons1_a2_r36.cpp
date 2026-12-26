// script / MONS1 mission section, agent 2 round 36: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_mons1_GetCurrentZoneId_ScrHudElem_Set_04_black (006D40E0): calls the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_SetFloat_6c, the script interface's GScr_HudSetShader ("black"), the script interface's GScr_PlayerSetInt_58c, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, the script interface's GScr_HudFadeOverTime, the script interface's ScrHudElem_SetAlpha, the script interface's GScr_PlayerSetInt_58c, Scr_Wait, the script interface's GScr_HudDestroy; in an SEH frame, its script strings released
void BroLvl_mons1_GetCurrentZoneId_ScrHudElem_Set_04_black(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D40E0 push 0xFFFFFFFF
    Push(c, 0x35F934u);  // 006D40E2 push 0x35F934
    c.eax = R32(c.fs_base);  // 006D40E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D40ED push eax
    W32(c.fs_base, c.esp);  // 006D40EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006D40F5 sub esp, 0x14
    c.eax = c.esp + 0x4u;  // 006D40F8 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006D40FC push eax
    W32(c.esp + 0x4u, 0xFFFFFFFFu);  // 006D40FD mov dword ptr [esp+0x04], 0xFFFFFFFF
    CallAt(c, R32(0x92248Cu), 0x006D410B);  // 006D4105 call [0x0092248C]
    c.eax = R32(c.eax);  // 006D410B mov eax, [eax]
    Push(c, 0x0u);  // 006D410D push 0x00
    Push(c, c.eax);  // 006D410F push eax
    W32(c.esp + 0xCu, c.eax);  // 006D4110 mov [esp+0x0C], eax
    CallAt(c, R32(0x922A48u), 0x006D411A);  // 006D4114 call [0x00922A48]
    c.ecx = R32(c.esp + 0xCu);  // 006D411A mov ecx, [esp+0x0C]
    Push(c, 0x0u);  // 006D411E push 0x00
    Push(c, c.ecx);  // 006D4120 push ecx
    CallAt(c, R32(0x922A50u), 0x006D4127);  // 006D4121 call [0x00922A50]
    c.edx = R32(c.esp + 0x14u);  // 006D4127 mov edx, [esp+0x14]
    Push(c, 0x0u);  // 006D412B push 0x00
    Push(c, c.edx);  // 006D412D push edx
    CallAt(c, R32(0x922A68u), 0x006D4134);  // 006D412E call [0x00922A68]
    c.esp = c.esp + 0x1Cu;  // 006D4134 add esp, 0x1C
    Push(c, 0x7F51F8u);  // 006D4137 push 0x7F51F8
    c.ecx = c.esp + 0x8u;  // 006D413C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006D4145);  // 006D4140 call 0x0011EB50
    Push(c, 0x1E0u);  // 006D4145 push 0x1E0
    Push(c, 0x280u);  // 006D414A push 0x280
    c.eax = c.esp + 0xCu;  // 006D414F lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006D4153 push eax
    c.ecx = c.esp + 0xCu;  // 006D4154 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D4158 push ecx
    W32(c.esp + 0x2Cu, 0x0u);  // 006D4159 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9228ECu), 0x006D4167);  // 006D4161 call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 006D4167 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006D416A lea ecx, [esp+0x04]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006D416E mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D417B);  // 006D4176 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D417B mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x7F8u);  // 006D4181 mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 006D4187 push 0x01
    Push(c, c.eax);  // 006D4189 push eax
    CallAt(c, R32(0x922844u), 0x006D4190);  // 006D418A call [0x00922844]
    Push(c, 0x40400000u);  // 006D4190 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006D419A);  // 006D4195 call 0x0011E4F0
    c.ecx = R32(0x921FFCu);  // 006D419A mov ecx, [0x00921FFC]
    Push(c, c.ecx);  // 006D41A0 push ecx
    c.edx = c.esp + 0x18u;  // 006D41A1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006D41A5 push edx
    CallAt(c, R32(0x922B20u), 0x006D41AC);  // 006D41A6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006D41AC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006D41AE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006D41B1 mov eax, [eax+0x08]
    Push(c, c.eax);  // 006D41B4 push eax
    Push(c, c.edx);  // 006D41B5 push edx
    Push(c, c.ecx);  // 006D41B6 push ecx
    CallAt(c, R32(0x92249Cu), 0x006D41BD);  // 006D41B7 call [0x0092249C]
    Push(c, c.eax);  // 006D41BD push eax
    CallAt(c, 0x0011E780, 0x006D41C3);  // 006D41BE call 0x0011E780
    c.eax = c.esp + 0x24u;  // 006D41C3 lea eax, [esp+0x24]
    Push(c, 0x40400000u);  // 006D41C7 push 0x40400000
    Push(c, c.eax);  // 006D41CC push eax
    CallAt(c, R32(0x92290Cu), 0x006D41D3);  // 006D41CD call [0x0092290C]
    c.ecx = R32(c.esp + 0x2Cu);  // 006D41D3 mov ecx, [esp+0x2C]
    Push(c, 0x0u);  // 006D41D7 push 0x00
    Push(c, c.ecx);  // 006D41D9 push ecx
    CallAt(c, R32(0x922A78u), 0x006D41E0);  // 006D41DA call [0x00922A78]
    c.edx = R32(0x921FDCu);  // 006D41E0 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x7F8u);  // 006D41E6 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 006D41EC push 0x00
    Push(c, c.eax);  // 006D41EE push eax
    CallAt(c, R32(0x922844u), 0x006D41F5);  // 006D41EF call [0x00922844]
    Push(c, 0x40400000u);  // 006D41F5 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006D41FF);  // 006D41FA call 0x0011E4F0
    c.esp = c.esp + 0x40u;  // 006D41FF add esp, 0x40
    c.ecx = c.esp;  // 006D4202 lea ecx, [esp]
    Push(c, c.ecx);  // 006D4205 push ecx
    CallAt(c, R32(0x92291Cu), 0x006D420C);  // 006D4206 call [0x0092291C]
    c.ecx = R32(c.esp + 0x18u);  // 006D420C mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006D4210 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 006D4217 add esp, 0x24
    return Ret(c);  // 006D421A ret
}

// BroLvl_mons1_IsSentient_IsAlive_allies (006D4FF0): calls the script interface's GScr_IsSentient, the script interface's GScr_IsAlive, ScrCall_ScrSentient_GetTeam, the script interface's ScrSentient_GetInt_30 ("allies"), the script interface's ScrSentient_SetInt_30, the script interface's GScr_IsTouching, Scr_Wait, the script interface's GScr_IsTouching, the script interface's ScrSentient_SetInt_30; in an SEH frame, its script strings released
void BroLvl_mons1_IsSentient_IsAlive_allies(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D4FF0 push 0xFFFFFFFF
    Push(c, 0x35FA21u);  // 006D4FF2 push 0x35FA21
    c.eax = R32(c.fs_base);  // 006D4FF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D4FFD push eax
    W32(c.fs_base, c.esp);  // 006D4FFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D5005 push ecx
    Push(c, c.esi);  // 006D5006 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 006D5007 mov esi, [esp+0x1C]
    Push(c, c.esi);  // 006D500B push esi
    CallAt(c, R32(0x922220u), 0x006D5012);  // 006D500C call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006D5012 add esp, 0x04
    if (c.eax == 0) goto loc_006D50C6;  // 006D5017 jz 0x006D50C6
    Push(c, c.esi);  // 006D501D push esi
    CallAt(c, R32(0x922210u), 0x006D5024);  // 006D501E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006D5024 add esp, 0x04
    if (c.eax == 0) goto loc_006D50C6;  // 006D5029 jz 0x006D50C6
    Push(c, c.ebx);  // 006D502F push ebx
    c.eax = c.esp + 0x8u;  // 006D5030 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006D5034 push eax
    c.ecx = c.esp + 0x24u;  // 006D5035 lea ecx, [esp+0x24]
    CallAt(c, 0x0011B2D0, 0x006D503E);  // 006D5039 call 0x0011B2D0
    Push(c, 0x832084u);  // 006D503E push 0x832084
    Push(c, c.eax);  // 006D5043 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 006D5044 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D7C0, 0x006D5051);  // 006D504C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006D5051 add esp, 0x08
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006D5054 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 006D5056 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 006D5058 sbb bl, bl (the carry of neg bl: it was not 0)
    c.ecx = c.esp + 0x8u;  // 006D505A lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 006D505E inc bl
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006D5060 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D506D);  // 006D5068 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 006D506F pop ebx
    if (ua != 0) goto loc_006D50C6;  // 006D5070 jnz 0x006D50C6
    Push(c, c.esi);  // 006D5072 push esi
    CallAt(c, R32(0x922E08u), 0x006D5079);  // 006D5073 call [0x00922E08]
    c.esp = c.esp + 0x4u;  // 006D5079 add esp, 0x04
    if (c.eax != 0) goto loc_006D50C6;  // 006D507E jnz 0x006D50C6
    Push(c, c.edi);  // 006D5080 push edi
    Push(c, 0x1u);  // 006D5081 push 0x01
    Push(c, c.esi);  // 006D5083 push esi
    CallAt(c, R32(0x922E0Cu), 0x006D508A);  // 006D5084 call [0x00922E0C]
    c.edi = R32(c.esp + 0x24u);  // 006D508A mov edi, [esp+0x24]
    Push(c, c.edi);  // 006D508E push edi
    Push(c, c.esi);  // 006D508F push esi
    CallAt(c, R32(0x922530u), 0x006D5096);  // 006D5090 call [0x00922530]
    c.esp = c.esp + 0x10u;  // 006D5096 add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_006D50B9;  // 006D509B jz 0x006D50B9
    c.ecx = c.ecx;  // 006D509D lea ecx, [ecx]
loc_006D50A0:
    Push(c, 0x3E800000u);  // 006D50A0 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006D50AA);  // 006D50A5 call 0x0011E4F0
    Push(c, c.edi);  // 006D50AA push edi
    Push(c, c.esi);  // 006D50AB push esi
    CallAt(c, R32(0x922530u), 0x006D50B2);  // 006D50AC call [0x00922530]
    c.esp = c.esp + 0xCu;  // 006D50B2 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_006D50A0;  // 006D50B7 jnz 0x006D50A0
loc_006D50B9:
    Push(c, 0x0u);  // 006D50B9 push 0x00
    Push(c, c.esi);  // 006D50BB push esi
    CallAt(c, R32(0x922E0Cu), 0x006D50C2);  // 006D50BC call [0x00922E0C]
    c.esp = c.esp + 0x8u;  // 006D50C2 add esp, 0x08
    c.edi = Pop(c);  // 006D50C5 pop edi
loc_006D50C6:
    c.ecx = R32(c.esp + 0x8u);  // 006D50C6 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 006D50CA pop esi
    W32(c.fs_base, c.ecx);  // 006D50CB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D50D2 add esp, 0x10
    return Ret(c);  // 006D50D5 ret
}

// BroLvl_mons1_NotifyObjectivesComplete (006DA9D0): calls Scr_HashScriptString ("objective ", " complete"), the script interface's Scr_QueueNotify, Scr_Wait (notify hashes 0xFFFFFFFF, 0x3F000000); in an SEH frame, its script strings released
void BroLvl_mons1_NotifyObjectivesComplete(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DA9D0 push 0xFFFFFFFF
    Push(c, 0x35FE28u);  // 006DA9D2 push 0x35FE28
    c.eax = R32(c.fs_base);  // 006DA9D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DA9DD push eax
    W32(c.fs_base, c.esp);  // 006DA9DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006DA9E5 push ecx
    Push(c, c.ebx);  // 006DA9E6 push ebx
    Push(c, c.esi);  // 006DA9E7 push esi
    Push(c, 0x0u);  // 006DA9E8 push 0x00
    c.ecx = c.esp + 0xCu;  // 006DA9EA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x006DA9F3);  // 006DA9EE call 0x0011D5D0
    c.ebx = R32(c.esp + 0x1Cu);  // 006DA9F3 mov ebx, [esp+0x1C]
    c.ebx = c.ebx + 1u;  // 006DA9F7 inc ebx
    c.eax = 0u;  // 006DA9F8 xor eax, eax
    c.esi = 0x1u;  // 006DA9FA mov esi, 0x01
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.esi)) ? 1u : 0u);  // 006DAA01 setnle al
    W32(c.esp + 0x14u, 0x0u);  // 006DAA04 mov dword ptr [esp+0x14], 0x00
    if (c.eax == 0) goto loc_006DAA7C;  // 006DAA0E jz 0x006DAA7C
    Push(c, c.edi);  // 006DAA10 push edi
loc_006DAA11:
    Push(c, 0x81A458u);  // 006DAA11 push 0x81A458
    c.ecx = c.esp + 0x10u;  // 006DAA16 lea ecx, [esp+0x10]
    CallAt(c, 0x0011DD20, 0x006DAA1F);  // 006DAA1A call 0x0011DD20
    Push(c, c.esi);  // 006DAA1F push esi
    c.ecx = c.esp + 0x10u;  // 006DAA20 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EC30, 0x006DAA29);  // 006DAA24 call 0x0011EC30
    Push(c, 0x81A44Cu);  // 006DAA29 push 0x81A44C
    c.ecx = c.esp + 0x10u;  // 006DAA2E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EBC0, 0x006DAA37);  // 006DAA32 call 0x0011EBC0
    c.eax = R32(0x921FDCu);  // 006DAA37 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006DAA3E jz 0x006DAA45
        c.edi = c.eax + 0x4u;  // 006DAA40 lea edi, [eax+0x04]
        goto loc_006DAA47;  // 006DAA43 jmp 0x006DAA47
    }
    c.edi = 0u;  // 006DAA45 xor edi, edi
loc_006DAA47:
    c.eax = c.esp + 0xCu;  // 006DAA47 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006DAA4B push eax
    c.ecx = c.esp + 0x24u;  // 006DAA4C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006DAA50 push ecx
    CallAt(c, 0x0011D8B0, 0x006DAA56);  // 006DAA51 call 0x0011D8B0
    c.eax = R32(c.eax);  // 006DAA56 mov eax, [eax]
    c.ecx = R32(c.edi);  // 006DAA58 mov ecx, [edi]
    Push(c, c.eax);  // 006DAA5A push eax
    Push(c, c.ecx);  // 006DAA5B push ecx
    CallAt(c, R32(0x9221A4u), 0x006DAA62);  // 006DAA5C call [0x009221A4]
    Push(c, 0x3F000000u);  // 006DAA62 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006DAA6C);  // 006DAA67 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 006DAA6C add esp, 0x14
    c.esi = c.esi + 1u;  // 006DAA6F inc esi
    c.eax = 0u;  // 006DAA70 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 006DAA74 setl al
    if (c.eax != 0) goto loc_006DAA11;  // 006DAA79 jnz 0x006DAA11
    c.edi = Pop(c);  // 006DAA7B pop edi
loc_006DAA7C:
    c.ecx = c.esp + 0x8u;  // 006DAA7C lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006DAA80 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DAA8D);  // 006DAA88 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006DAA8D mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 006DAA91 pop esi
    c.ebx = Pop(c);  // 006DAA92 pop ebx
    W32(c.fs_base, c.ecx);  // 006DAA93 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006DAA9A add esp, 0x10
    return Ret(c);  // 006DAA9D ret
}

// BroLvl_mons1_EndOn_QueueNotify_6DB580 (006DB580): calls the script interface's Scr_EndOn, the script interface's Scr_QueueNotify, the script interface's Scr_EndOn, the script interface's GScr_GetTime (2 times), Scr_Wait (2 times) (notify hash 0x3D4CCCCD) (the same code as BroLvl_troina_EndOn_QueueNotify, 0x00668F90, of TROINA)
void BroLvl_mons1_EndOn_QueueNotify_6DB580(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 006DB580 push esi
    c.esi = R32(c.esp + 0x8u);  // 006DB581 mov esi, [esp+0x08]
    Push(c, c.edi);  // 006DB585 push edi
    Push(c, 0x6730AE8u);  // 006DB586 push 0x6730AE8
    Push(c, c.esi);  // 006DB58B push esi
    CallAt(c, R32(0x922188u), 0x006DB592);  // 006DB58C call [0x00922188]
    c.edi = R32(c.esp + 0x30u);  // 006DB592 mov edi, [esp+0x30]
    c.eax = R32(0x922EB4u);  // 006DB596 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 006DB59B add esp, 0x08
    if (c.edi != c.eax) {  // 006DB5A0 jz 0x006DB5B5
        Push(c, c.edi);  // 006DB5A2 push edi
        Push(c, c.esi);  // 006DB5A3 push esi
        CallAt(c, R32(0x9221A4u), 0x006DB5AA);  // 006DB5A4 call [0x009221A4]
        Push(c, c.edi);  // 006DB5AA push edi
        Push(c, c.esi);  // 006DB5AB push esi
        CallAt(c, R32(0x922188u), 0x006DB5B2);  // 006DB5AC call [0x00922188]
        c.esp = c.esp + 0x10u;  // 006DB5B2 add esp, 0x10
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 006DB5B5 mov ecx, [esp+0x2C]
    LoadSS(c, 0, R32(0x922EACu));  // 006DB5B9 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x28u, c.ecx);  // 006DB5C1 mov [esp+0x28], ecx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 006DB5C5 movss xmm1, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006DB5CE lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006DB5D2 movss [esp+0x0C], xmm0
    if (EvenParity(ua & ub)) {  // 006DB5D8 jnp 0x006DB610
        W32(c.esp + 0x28u, c.ecx);  // 006DB5DA mov [esp+0x28], ecx
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 006DB5DE movss xmm0, dword ptr [esp+0x28]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 006DB5E4 mulss xmm0, [0x0083EB9C]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006DB5EC movss [esp+0x28], xmm0
        CallAt(c, R32(0x9223C4u), 0x006DB5F8);  // 006DB5F2 call [0x009223C4]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 006DB5F8 cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 006DB5FC addss xmm0, [esp+0x28]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006DB602 movss [esp+0x0C], xmm0
        LoadSS(c, 0, R32(0x922EACu));  // 006DB608 movss xmm0, dword ptr [0x00922EAC]
    }
    c.ecx = R32(c.esp + 0xCu);  // 006DB610 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 006DB614 mov [esp+0x0C], ecx
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 006DB618 movss xmm1, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006DB621 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006DB670;  // 006DB625 jnp 0x006DB670
    W32(c.esp + 0xCu, c.ecx);  // 006DB627 mov [esp+0x0C], ecx
    goto loc_006DB630;  // 006DB62B jmp 0x006DB630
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
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006DB67F;  // 006DB65D jnp 0x006DB67F
    Push(c, 0x3D4CCCCDu);  // 006DB65F push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006DB669);  // 006DB664 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DB669 add esp, 0x04
    goto loc_006DB630;  // 006DB66C jmp 0x006DB630
loc_006DB670:
    Push(c, 0x3D4CCCCDu);  // 006DB670 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006DB67A);  // 006DB675 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DB67A add esp, 0x04
    goto loc_006DB670;  // 006DB67D jmp 0x006DB670
loc_006DB67F:
    c.edi = Pop(c);  // 006DB67F pop edi
    c.esi = Pop(c);  // 006DB680 pop esi
    return Ret(c);  // 006DB681 ret
}

// BroLvl_kasserine_pass_CrateAttachDetach_MONS1_6E5FE0 (006E5FE0): calls BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0 ("p_lvl_crate_small", "tag_weapon_right"), the script interface's GScr_Attach ("detach"), the script interface's GScr_DetachEx ("attach"); in an SEH frame, its script strings released (the same code as BroLvl_kasserine_pass_CrateAttachDetach, 0x004FF000, of KASSPASS)
void BroLvl_kasserine_pass_CrateAttachDetach_MONS1_6E5FE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E5FE0 push 0xFFFFFFFF
    Push(c, 0x360980u);  // 006E5FE2 push 0x360980
    c.eax = R32(c.fs_base);  // 006E5FE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E5FED push eax
    W32(c.fs_base, c.esp);  // 006E5FEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006E5FF5 sub esp, 0x0C
    Push(c, c.ebx);  // 006E5FF8 push ebx
    Push(c, c.ebp);  // 006E5FF9 push ebp
    Push(c, c.esi);  // 006E5FFA push esi
    Push(c, c.edi);  // 006E5FFB push edi
    c.edi = 0u;  // 006E5FFC xor edi, edi
    Push(c, c.edi);  // 006E5FFE push edi
    c.ecx = c.esp + 0x14u;  // 006E5FFF lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x006E6008);  // 006E6003 call 0x0011D5D0
    c.esi = R32(c.esp + 0x2Cu);  // 006E6008 mov esi, [esp+0x2C]
    W32(c.esp + 0x24u, c.edi);  // 006E600C mov [esp+0x24], edi
    c.ebp = 0x54E3B2B6u;  // 006E6010 mov ebp, 0x54E3B2B6
    c.ebx = 0x1u;  // 006E6015 mov ebx, 0x01
    c.ebx = c.ebx;  // 006E601A lea ebx, [ebx]
loc_006E6020:
    Push(c, 0x800B24u);  // 006E6020 push 0x800B24
    c.ecx = c.esp + 0x18u;  // 006E6025 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006E602E);  // 006E6029 call 0x0011EB50
    Push(c, 0x831E14u);  // 006E602E push 0x831E14
    c.ecx = c.esp + 0x30u;  // 006E6033 lea ecx, [esp+0x30]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006E6037 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011EB50, 0x006E6040);  // 006E603B call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 006E6040 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006E6044 push eax
    Push(c, c.ebp);  // 006E6045 push ebp
    Push(c, c.ecx);  // 006E6046 push ecx
    c.eax = c.esp;  // 006E6047 mov eax, esp
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006E6049 mov byte ptr [esp+0x30], 0x02
    W32(c.esp + 0x24u, c.esp);  // 006E604E mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006E6052 mov [eax], esi
    CallAt(c, 0x004B14F0, 0x006E6059);  // 006E6054 call 0x004B14F0
    c.eax = R32(c.esp + 0x1Cu);  // 006E6059 mov eax, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 006E605D add esp, 0x0C
    if (c.eax == 0) goto loc_006E60CD;  // 006E6062 jz 0x006E60CD
    c.ecx = c.esp + 0x10u;  // 006E6064 lea ecx, [esp+0x10]
    Push(c, 0x800B1Cu);  // 006E6068 push 0x800B1C
    Push(c, c.ecx);  // 006E606D push ecx
    CallAt(c, 0x0011D7C0, 0x006E6073);  // 006E606E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E6073 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006E6094;  // 006E6078 jz 0x006E6094
    if (c.edi != c.ebx) goto loc_006E6094;  // 006E607C jnz 0x006E6094
    c.edx = c.esp + 0x2Cu;  // 006E607E lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006E6082 push edx
    c.eax = c.esp + 0x18u;  // 006E6083 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006E6087 push eax
    Push(c, c.esi);  // 006E6088 push esi
    CallAt(c, R32(0x9224D8u), 0x006E608F);  // 006E6089 call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 006E608F add esp, 0x0C
    c.edi = 0u;  // 006E6092 xor edi, edi
loc_006E6094:
    c.eax = R32(c.esp + 0x10u);  // 006E6094 mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_006E60CD;  // 006E609A jz 0x006E60CD
    c.ecx = c.esp + 0x10u;  // 006E609C lea ecx, [esp+0x10]
    Push(c, 0x800B14u);  // 006E60A0 push 0x800B14
    Push(c, c.ecx);  // 006E60A5 push ecx
    CallAt(c, 0x0011D7C0, 0x006E60AB);  // 006E60A6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E60AB add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006E60CD;  // 006E60B0 jz 0x006E60CD
    if (c.edi != 0) goto loc_006E60CD;  // 006E60B4 jnz 0x006E60CD
    Push(c, c.edi);  // 006E60B6 push edi
    c.edx = c.esp + 0x30u;  // 006E60B7 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006E60BB push edx
    c.eax = c.esp + 0x1Cu;  // 006E60BC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006E60C0 push eax
    Push(c, c.esi);  // 006E60C1 push esi
    CallAt(c, R32(0x9224D0u), 0x006E60C8);  // 006E60C2 call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 006E60C8 add esp, 0x10
    c.edi = c.ebx;  // 006E60CB mov edi, ebx
loc_006E60CD:
    c.ecx = c.esp + 0x2Cu;  // 006E60CD lea ecx, [esp+0x2C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 006E60D1 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x006E60DA);  // 006E60D5 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006E60DA lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 006E60DE mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x006E60E8);  // 006E60E3 call 0x0011D640
    goto loc_006E6020;  // 006E60E8 jmp 0x006E6020
}

// BroLvl_mons1_WaitFinished (006E7190): calls Scr_WaitTillOutputStr_ORAN, Scr_HashScriptString ("undefined", "end", "finished", "undefined"); in an SEH frame, its script strings released
void BroLvl_mons1_WaitFinished(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E7190 push 0xFFFFFFFF
    Push(c, 0x360A4Bu);  // 006E7192 push 0x360A4B
    c.eax = R32(c.fs_base);  // 006E7197 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E719D push eax
    W32(c.fs_base, c.esp);  // 006E719E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006E71A5 push ecx
    Push(c, c.ebx);  // 006E71A6 push ebx
    Push(c, c.esi);  // 006E71A7 push esi
    Push(c, c.edi);  // 006E71A8 push edi
    Push(c, 0x0u);  // 006E71A9 push 0x00
    c.ecx = c.esp + 0x10u;  // 006E71AB lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x006E71B4);  // 006E71AF call 0x0011D5D0
    c.ebx = R32(c.esp + 0x28u);  // 006E71B4 mov ebx, [esp+0x28]
    c.esi = R32(c.esp + 0x24u);  // 006E71B8 mov esi, [esp+0x24]
    c.edi = R32(c.esp + 0x20u);  // 006E71BC mov edi, [esp+0x20]
    W32(c.esp + 0x18u, 0x0u);  // 006E71C0 mov dword ptr [esp+0x18], 0x00
loc_006E71C8:
    c.eax = c.esp + 0xCu;  // 006E71C8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006E71CC push eax
    Push(c, c.esi);  // 006E71CD push esi
    Push(c, c.ecx);  // 006E71CE push ecx
    c.eax = c.esp;  // 006E71CF mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006E71D1 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 006E71D5 mov [eax], edi
    CallAt(c, 0x004B14F0, 0x006E71DC);  // 006E71D7 call 0x004B14F0
    c.eax = R32(c.esp + 0x18u);  // 006E71DC mov eax, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 006E71E0 add esp, 0x0C
    if (c.eax == 0) {  // 006E71E5 jnz 0x006E71F5
        Push(c, 0x7F9E88u);  // 006E71E7 push 0x7F9E88
        c.ecx = c.esp + 0x10u;  // 006E71EC lea ecx, [esp+0x10]
        CallAt(c, 0x0011DD20, 0x006E71F5);  // 006E71F0 call 0x0011DD20
    }
    c.ecx = c.esp + 0xCu;  // 006E71F5 lea ecx, [esp+0x0C]
    Push(c, 0x832B28u);  // 006E71F9 push 0x832B28
    Push(c, c.ecx);  // 006E71FE push ecx
    CallAt(c, 0x0011D7C0, 0x006E7204);  // 006E71FF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E7204 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_006E7253;  // 006E7209 jnz 0x006E7253
    c.edx = c.esp + 0xCu;  // 006E720B lea edx, [esp+0x0C]
    Push(c, 0x7F9E7Cu);  // 006E720F push 0x7F9E7C
    Push(c, c.edx);  // 006E7214 push edx
    CallAt(c, 0x0011D7C0, 0x006E721A);  // 006E7215 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E721A add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_006E7253;  // 006E721F jnz 0x006E7253
    c.eax = c.esp + 0xCu;  // 006E7221 lea eax, [esp+0x0C]
    Push(c, 0x7F9E88u);  // 006E7225 push 0x7F9E88
    Push(c, c.eax);  // 006E722A push eax
    CallAt(c, 0x0011D7C0, 0x006E7230);  // 006E722B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E7230 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_006E7253;  // 006E7235 jnz 0x006E7253
    c.ecx = c.esp + 0xCu;  // 006E7237 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006E723B push ecx
    c.edx = c.esp + 0x24u;  // 006E723C lea edx, [esp+0x24]
    Push(c, c.edx);  // 006E7240 push edx
    CallAt(c, 0x0011D8B0, 0x006E7246);  // 006E7241 call 0x0011D8B0
    c.ecx = R32(c.eax);  // 006E7246 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 006E7248 add esp, 0x08
    if (c.ecx != c.ebx) goto loc_006E71C8;  // 006E724D jnz 0x006E71C8
loc_006E7253:
    c.ecx = c.esp + 0xCu;  // 006E7253 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006E7257 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E7264);  // 006E725F call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006E7264 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006E7268 pop edi
    c.esi = Pop(c);  // 006E7269 pop esi
    W32(c.fs_base, c.ecx);  // 006E726A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E7271 pop ebx
    c.esp = c.esp + 0x10u;  // 006E7272 add esp, 0x10
    return Ret(c);  // 006E7275 ret
}

// BroLvl_mons1_EndOn_GetHealth (006EB3F0): calls the script interface's Scr_EndOn (2 times), the script interface's ScrEnt_GetHealth, Scr_StartThread_ent_i_PROLOGUE, the script interface's ScrEnt_SetHealth, 0x6609C0, the script interface's ScrEnt_SetHealth, the script interface's ScrEnt_GetOrigin, the script interface's GScr_DoDamage
void BroLvl_mons1_EndOn_GetHealth(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 006EB3F0 sub esp, 0x20
    Push(c, c.esi);  // 006EB3F3 push esi
    c.esi = R32(c.esp + 0x28u);  // 006EB3F4 mov esi, [esp+0x28]
    Push(c, c.edi);  // 006EB3F8 push edi
    Push(c, 0x6730AE8u);  // 006EB3F9 push 0x6730AE8
    Push(c, c.esi);  // 006EB3FE push esi
    CallAt(c, R32(0x922188u), 0x006EB405);  // 006EB3FF call [0x00922188]
    Push(c, 0xB91D07AAu);  // 006EB405 push 0xB91D07AA
    Push(c, c.esi);  // 006EB40A push esi
    CallAt(c, R32(0x922188u), 0x006EB411);  // 006EB40B call [0x00922188]
    Push(c, c.esi);  // 006EB411 push esi
    CallAt(c, R32(0x922B90u), 0x006EB418);  // 006EB412 call [0x00922B90]
    c.esp = c.esp + 0x14u;  // 006EB418 add esp, 0x14
    W32(c.esp + 0x2Cu, c.eax);  // 006EB41B mov [esp+0x2C], eax
    c.eax = c.esp + 0x2Cu;  // 006EB41F lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006EB423 push eax
    Push(c, c.ecx);  // 006EB424 push ecx
    c.eax = c.esp;  // 006EB425 mov eax, esp
    Push(c, 0x6D2E50u);  // 006EB427 push 0x6D2E50
    Push(c, 0x0u);  // 006EB42C push 0x00
    Push(c, 0x0u);  // 006EB42E push 0x00
    Push(c, 0x0u);  // 006EB430 push 0x00
    Push(c, 0x0u);  // 006EB432 push 0x00
    W32(c.eax, c.esi);  // 006EB434 mov [eax], esi
    CallAt(c, 0x0045A680, 0x006EB43B);  // 006EB436 call 0x0045A680
    Push(c, 0x3E8u);  // 006EB43B push 0x3E8
    Push(c, c.esi);  // 006EB440 push esi
    CallAt(c, R32(0x922B94u), 0x006EB447);  // 006EB441 call [0x00922B94]
    LoadSS(c, 0, R32(0x922EACu));  // 006EB447 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x24u;  // 006EB44F add esp, 0x24
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006EB452 movss [esp+0x08], xmm0
    W32(c.esp + 0x2Cu, 0x0u);  // 006EB458 mov dword ptr [esp+0x2C], 0x00
    c.edi = 0xCE270885u;  // 006EB460 mov edi, 0xCE270885
loc_006EB465:
    c.ecx = c.esp + 0x2Cu;  // 006EB465 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006EB469 push ecx
    c.edx = c.esp + 0xCu;  // 006EB46A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006EB46E push edx
    Push(c, c.edi);  // 006EB46F push edi
    Push(c, c.ecx);  // 006EB470 push ecx
    c.eax = c.esp;  // 006EB471 mov eax, esp
    W32(c.eax, c.esi);  // 006EB473 mov [eax], esi
    CallAt(c, 0x006609C0, 0x006EB47A);  // 006EB475 call 0x006609C0
    c.eax = R32(0x921FFCu);  // 006EB47A mov eax, [0x00921FFC]
    c.ecx = R32(c.esp + 0x3Cu);  // 006EB47F mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x10u;  // 006EB483 add esp, 0x10
    if (c.ecx != c.eax) {  // 006EB488 jz 0x006EB49B
        Push(c, 0x3E8u);  // 006EB48A push 0x3E8
        Push(c, c.esi);  // 006EB48F push esi
        CallAt(c, R32(0x922B94u), 0x006EB496);  // 006EB490 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 006EB496 add esp, 0x08
        goto loc_006EB465;  // 006EB499 jmp 0x006EB465
    }
    Push(c, c.eax);  // 006EB49B push eax
    c.eax = c.esp + 0x20u;  // 006EB49C lea eax, [esp+0x20]
    Push(c, c.eax);  // 006EB4A0 push eax
    CallAt(c, R32(0x922B20u), 0x006EB4A7);  // 006EB4A1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006EB4A7 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 006EB4A9 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 006EB4AD mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x10u);  // 006EB4B0 mov ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.edx);  // 006EB4B4 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 006EB4B8 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 006EB4BB add esp, 0x08
    c.edx = c.esp + 0x10u;  // 006EB4BE lea edx, [esp+0x10]
    Push(c, c.edx);  // 006EB4C2 push edx
    W32(c.esp + 0x10u, c.ecx);  // 006EB4C3 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 006EB4C7 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB98u));  // 006EB4CD mulss xmm0, [0x0083EB98]
    Push(c, c.ecx);  // 006EB4D5 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 006EB4D6 movss [esp], xmm0
    Push(c, c.esi);  // 006EB4DB push esi
    W32(c.esp + 0x24u, c.eax);  // 006EB4DC mov [esp+0x24], eax
    CallAt(c, R32(0x922558u), 0x006EB4E6);  // 006EB4E0 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 006EB4E6 add esp, 0x0C
    goto loc_006EB465;  // 006EB4E9 jmp 0x006EB465
}

// BroLvl_mons1_MusicPlay_ScrWait_NotifyName_BG_Mons_4_Battle (006EF130): calls the script interface's GScr_MusicPlay ("BG_Mons_4_Battle"), ScrWait_NotifyName ("play_BG_MX_MON_Hawkins"), the script interface's GScr_MusicStop, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_mons1_MusicPlay_ScrWait_NotifyName_BG_Mons_4_Battle(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006EF130 push 0xFFFFFFFF
    Push(c, 0x36125Fu);  // 006EF132 push 0x36125F
    c.eax = R32(c.fs_base);  // 006EF137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EF13D push eax
    W32(c.fs_base, c.esp);  // 006EF13E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006EF145 push ecx
    Push(c, c.esi);  // 006EF146 push esi
    Push(c, 0x81A464u);  // 006EF147 push 0x81A464
    c.ecx = c.esp + 0x8u;  // 006EF14C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006EF155);  // 006EF150 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 006EF155 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006EF159 push eax
    W32(c.esp + 0x14u, 0x0u);  // 006EF15A mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922308u), 0x006EF168);  // 006EF162 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 006EF168 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 006EF16B lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006EF16F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EF17C);  // 006EF177 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EF17C mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006EF183 jz 0x006EF18A
        c.ecx = c.eax + 0x4u;  // 006EF185 lea ecx, [eax+0x04]
        goto loc_006EF18C;  // 006EF188 jmp 0x006EF18C
    }
    c.ecx = 0u;  // 006EF18A xor ecx, ecx
loc_006EF18C:
    Push(c, 0x81AC6Cu);  // 006EF18C push 0x81AC6C
    Push(c, c.ecx);  // 006EF191 push ecx
    c.ecx = R32(c.ecx);  // 006EF192 mov ecx, [ecx]
    c.eax = c.esp;  // 006EF194 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006EF196 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006EF19A mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006EF1A1);  // 006EF19C call 0x0011E750
    Push(c, 0x0u);  // 006EF1A1 push 0x00
    CallAt(c, R32(0x92230Cu), 0x006EF1A9);  // 006EF1A3 call [0x0092230C]
    Push(c, 0x3DCCCCCDu);  // 006EF1A9 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006EF1B3);  // 006EF1AE call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006EF1B3 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 006EF1B8 add esp, 0x10
    if (c.eax != 0) {  // 006EF1BD jz 0x006EF1C4
        c.eax = c.eax + 0x4u;  // 006EF1BF add eax, 0x04
        goto loc_006EF1C6;  // 006EF1C2 jmp 0x006EF1C6
    }
    c.eax = 0u;  // 006EF1C4 xor eax, eax
loc_006EF1C6:
    c.esi = R32(c.eax);  // 006EF1C6 mov esi, [eax]
    Push(c, 0xCu);  // 006EF1C8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006EF1D0);  // 006EF1CA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006EF1D0 add esp, 0x04
    if (c.eax != 0) {  // 006EF1D5 jz 0x006EF1E9
        W32(c.eax, 0x7F5BA0u);  // 006EF1D7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E65D0u);  // 006EF1DD mov dword ptr [eax+0x04], 0x6E65D0
        W32(c.eax + 0x8u, c.esi);  // 006EF1E4 mov [eax+0x08], esi
        goto loc_006EF1EB;  // 006EF1E7 jmp 0x006EF1EB
    }
    c.eax = 0u;  // 006EF1E9 xor eax, eax
loc_006EF1EB:
    Push(c, 0x0u);  // 006EF1EB push 0x00
    Push(c, c.eax);  // 006EF1ED push eax
    Push(c, c.esi);  // 006EF1EE push esi
    Push(c, 0x0u);  // 006EF1EF push 0x00
    Push(c, 0x0u);  // 006EF1F1 push 0x00
    Push(c, 0x0u);  // 006EF1F3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006EF1FB);  // 006EF1F5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 006EF1FB mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 006EF1FF add esp, 0x18
    W32(c.fs_base, c.ecx);  // 006EF202 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006EF209 pop esi
    c.esp = c.esp + 0x10u;  // 006EF20A add esp, 0x10
    return Ret(c);  // 006EF20D ret
}

// BroLvl_mons1_Wait_ObjectiveAddLocalizedWithPosition_active (006F10B8): calls Scr_Wait, the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active"), the script interface's GScr_ObjectiveCurrent, BroLvl_mons1_Call_6EE910; sets to 1 the byte +0x864 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_Wait_ObjectiveAddLocalizedWithPosition_active(X86Context& c) {
    c.esp = c.esp;  // 006F10B8 lea esp, [esp]
loc_006F10C0:
    c.ecx = R32(0x921FDCu);  // 006F10C0 mov ecx, [0x00921FDC]
    LoadSS(c, 1, R32(c.ecx + 0x89Cu));  // 006F10C6 movss xmm1, dword ptr [ecx+0x89C]
    LoadSS(c, 0, R32(0x922EB8u));  // 006F10CE movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006F10D9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006F1110;  // 006F10DD jp 0x006F1110
    LoadSS(c, 1, R32(c.ecx + 0x8A0u));  // 006F10DF movss xmm1, dword ptr [ecx+0x8A0]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006F10EA lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006F1110;  // 006F10EE jp 0x006F1110
    LoadSS(c, 1, R32(c.ecx + 0x8A4u));  // 006F10F0 movss xmm1, dword ptr [ecx+0x8A4]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006F10FB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006F1110;  // 006F10FF jp 0x006F1110
    Push(c, 0x3F000000u);  // 006F1101 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006F110B);  // 006F1106 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006F110B add esp, 0x04
    goto loc_006F10C0;  // 006F110E jmp 0x006F10C0
loc_006F1110:
    Push(c, 0x83AECCu);  // 006F1110 push 0x83AECC
    c.ecx = c.esp + 0x44u;  // 006F1115 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006F111E);  // 006F1119 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F111E mov eax, [0x00921FDC]
    c.eax = c.eax + 0x89Cu;  // 006F1123 add eax, 0x89C
    c.ecx = R32(c.eax);  // 006F1128 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006F112A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006F112D mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 006F1130 mov [esp+0x14], ecx
    c.ecx = c.esp + 0x14u;  // 006F1134 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F1138 push ecx
    W32(c.esp + 0x1Cu, c.edx);  // 006F1139 mov [esp+0x1C], edx
    Push(c, 0x2F25C88Bu);  // 006F113D push 0x2F25C88B
    c.edx = c.esp + 0x48u;  // 006F1142 lea edx, [esp+0x48]
    Push(c, c.edx);  // 006F1146 push edx
    Push(c, 0xEu);  // 006F1147 push 0x0E
    W32(c.esp + 0x44u, 0x0u);  // 006F1149 mov dword ptr [esp+0x44], 0x00
    W32(c.esp + 0x2Cu, c.eax);  // 006F1151 mov [esp+0x2C], eax
    CallAt(c, R32(0x9222B4u), 0x006F115B);  // 006F1155 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006F115B add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 006F115E lea ecx, [esp+0x40]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006F1162 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F116F);  // 006F116A call 0x0011D640
    Push(c, 0xEu);  // 006F116F push 0x0E
    CallAt(c, R32(0x9222D0u), 0x006F1177);  // 006F1171 call [0x009222D0]
    c.eax = R32(0x921FDCu);  // 006F1177 mov eax, [0x00921FDC]
    W8(c.eax + 0x864u, uint8_t(0x1u));  // 006F117C mov byte ptr [eax+0x864], 0x01
    c.eax = R32(0x921FDCu);  // 006F1183 mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x970u)));  // 006F1188 mov cl, byte ptr [eax+0x970]
    c.esp = c.esp + 0x4u;  // 006F118E add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 006F1193 jnz 0x006F11B2
        c.edx = R32(c.eax + 0xA78u);  // 006F1195 mov edx, [eax+0xA78]
        c.ecx = 0x82F10DCBu;  // 006F119B mov ecx, 0x82F10DCB
        Push(c, c.ecx);  // 006F11A0 push ecx
        Push(c, c.ecx);  // 006F11A1 push ecx
        c.ecx = c.esp;  // 006F11A2 mov ecx, esp
        W32(c.esp + 0x4Cu, c.esp);  // 006F11A4 mov [esp+0x4C], esp
        W32(c.ecx, c.edx);  // 006F11A8 mov [ecx], edx
        CallAt(c, 0x006EE910, 0x006F11AF);  // 006F11AA call 0x006EE910
        c.esp = c.esp + 0x8u;  // 006F11AF add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 006F11B2 mov ecx, [esp+0x2C]
    W32(c.fs_base, c.ecx);  // 006F11B6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006F11BD pop esi
    c.esp = c.esp + 0x34u;  // 006F11BE add esp, 0x34
    return Ret(c);  // 006F11C1 ret
}

// BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2C70 (006F2C70): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free; sets to 1 the bytes +0x28, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270, 0x0062F710, of PIANLUPO)
void BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2C70(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F2C70 push 0xFFFFFFFF
    Push(c, 0x36166Au);  // 006F2C72 push 0x36166A
    c.eax = R32(c.fs_base);  // 006F2C77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F2C7D push eax
    W32(c.fs_base, c.esp);  // 006F2C7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006F2C85 sub esp, 0x0C
    Push(c, c.ebx);  // 006F2C88 push ebx
    Push(c, c.esi);  // 006F2C89 push esi
    Push(c, c.edi);  // 006F2C8A push edi
    c.ebx = 0u;  // 006F2C8B xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 006F2C8D mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006F2C91 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006F2C95 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006F2C99 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 006F2C9D push 0x04
    Push(c, 0x1u);  // 006F2C9F push 0x01
    c.ecx = c.esp + 0x14u;  // 006F2CA1 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 006F2CA5 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x006F2CAF);  // 006F2CAA call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 006F2CAF mov esi, [esp+0x28]
    c.edx = R32(c.esp + 0x34u);  // 006F2CB3 mov edx, [esp+0x34]
    c.edi = R32(c.esp + 0xCu);  // 006F2CB7 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 006F2CBB push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006F2CBC mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 006F2CC0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006F2CC2 mov [esp+0x2C], esp
    Push(c, c.edx);  // 006F2CC6 push edx
    Push(c, c.ecx);  // 006F2CC7 push ecx
    W32(c.edi, c.esi);  // 006F2CC8 mov [edi], esi
    W32(c.eax, c.ecx);  // 006F2CCA mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 006F2CCC lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006F2CD0 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006F2CD2 mov [esp+0x34], esp
    Push(c, c.eax);  // 006F2CD6 push eax
    CallAt(c, 0x0011D5E0, 0x006F2CDC);  // 006F2CD7 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006F2CDC mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006F2CE0 push ecx
    c.esp = c.esp - 0xCu;  // 006F2CE1 sub esp, 0x0C
    c.ecx = c.esp;  // 006F2CE4 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006F2CE6 lea edx, [esp+0x28]
    W32(c.esp + 0x54u, c.esp);  // 006F2CEA mov [esp+0x54], esp
    Push(c, c.edx);  // 006F2CEE push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006F2CEF mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 006F2CF4 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006F2CF6 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006F2CF9 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006F2D01);  // 006F2CFC call 0x0045C270
    Push(c, c.ecx);  // 006F2D01 push ecx
    c.eax = c.esp;  // 006F2D02 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006F2D04 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006F2D08 mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006F2D0A mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CE40, 0x006F2D14);  // 006F2D0F call 0x0016CE40
    Push(c, c.edi);  // 006F2D14 push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006F2D15 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x006F2D1E);  // 006F2D19 call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 006F2D1E add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 006F2D21 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006F2D25 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F2D32);  // 006F2D2D call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006F2D32 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 006F2D36 pop edi
    c.esi = Pop(c);  // 006F2D37 pop esi
    W32(c.fs_base, c.ecx);  // 006F2D38 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F2D3F pop ebx
    c.esp = c.esp + 0x18u;  // 006F2D40 add esp, 0x18
    return Ret(c);  // 006F2D43 ret
}

// BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2D50 (006F2D50): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free; sets to 1 the bytes +0x28, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270, 0x004735D0, of ORAN)
void BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2D50(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F2D50 push 0xFFFFFFFF
    Push(c, 0x36168Cu);  // 006F2D52 push 0x36168C
    c.eax = R32(c.fs_base);  // 006F2D57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F2D5D push eax
    W32(c.fs_base, c.esp);  // 006F2D5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006F2D65 sub esp, 0x0C
    Push(c, c.ebx);  // 006F2D68 push ebx
    Push(c, c.esi);  // 006F2D69 push esi
    Push(c, c.edi);  // 006F2D6A push edi
    c.ebx = 0u;  // 006F2D6B xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 006F2D6D mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006F2D71 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006F2D75 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006F2D79 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 006F2D7D push 0x04
    Push(c, 0x1u);  // 006F2D7F push 0x01
    c.ecx = c.esp + 0x14u;  // 006F2D81 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 006F2D85 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x006F2D8F);  // 006F2D8A call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 006F2D8F mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0xCu);  // 006F2D93 mov edi, [esp+0x0C]
    c.edx = R32(c.esp + 0x34u);  // 006F2D97 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 006F2D9B push ecx
    c.eax = c.esp;  // 006F2D9C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006F2D9E mov [esp+0x2C], esp
    W32(c.edi, c.esi);  // 006F2DA2 mov [edi], esi
    c.ecx = R32(0x922E84u);  // 006F2DA4 mov ecx, [0x00922E84]
    Push(c, c.edx);  // 006F2DAA push edx
    Push(c, c.ecx);  // 006F2DAB push ecx
    W32(c.eax, c.ecx);  // 006F2DAC mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 006F2DAE lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006F2DB2 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006F2DB4 mov [esp+0x34], esp
    Push(c, c.eax);  // 006F2DB8 push eax
    CallAt(c, 0x0011D5E0, 0x006F2DBE);  // 006F2DB9 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006F2DBE mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006F2DC2 push ecx
    c.esp = c.esp - 0xCu;  // 006F2DC3 sub esp, 0x0C
    c.ecx = c.esp;  // 006F2DC6 mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006F2DC8 lea edx, [esp+0x28]
    W32(c.esp + 0x50u, c.esp);  // 006F2DCC mov [esp+0x50], esp
    Push(c, c.edx);  // 006F2DD0 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006F2DD1 mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 006F2DD6 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006F2DD8 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006F2DDB mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006F2DE3);  // 006F2DDE call 0x0045C270
    Push(c, c.ecx);  // 006F2DE3 push ecx
    c.eax = c.esp;  // 006F2DE4 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006F2DE6 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006F2DEA mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006F2DEC mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CE40, 0x006F2DF6);  // 006F2DF1 call 0x0016CE40
    Push(c, c.edi);  // 006F2DF6 push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006F2DF7 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x006F2E00);  // 006F2DFB call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 006F2E00 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 006F2E03 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006F2E07 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F2E14);  // 006F2E0F call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006F2E14 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 006F2E18 pop edi
    c.esi = Pop(c);  // 006F2E19 pop esi
    W32(c.fs_base, c.ecx);  // 006F2E1A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F2E21 pop ebx
    c.esp = c.esp + 0x18u;  // 006F2E22 add esp, 0x18
    return Ret(c);  // 006F2E25 ret
}

// BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2E30 (006F2E30): calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReachEnt, Scr_Free; sets to 1 the bytes +0x28, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_4736B0, 0x004736B0, of ORAN)
void BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2E30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F2E30 push 0xFFFFFFFF
    Push(c, 0x3616AEu);  // 006F2E32 push 0x3616AE
    c.eax = R32(c.fs_base);  // 006F2E37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F2E3D push eax
    W32(c.fs_base, c.esp);  // 006F2E3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006F2E45 sub esp, 0x0C
    Push(c, c.ebx);  // 006F2E48 push ebx
    Push(c, c.esi);  // 006F2E49 push esi
    Push(c, c.edi);  // 006F2E4A push edi
    c.ebx = 0u;  // 006F2E4B xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 006F2E4D mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006F2E51 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006F2E55 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006F2E59 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 006F2E5D push 0x04
    Push(c, 0x1u);  // 006F2E5F push 0x01
    c.ecx = c.esp + 0x14u;  // 006F2E61 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 006F2E65 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x006F2E6F);  // 006F2E6A call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 006F2E6F mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0xCu);  // 006F2E73 mov edi, [esp+0x0C]
    c.edx = R32(c.esp + 0x34u);  // 006F2E77 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 006F2E7B push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006F2E7C mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 006F2E80 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006F2E82 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 006F2E86 push ecx
    W32(c.edi, c.esi);  // 006F2E87 mov [edi], esi
    W32(c.eax, c.ecx);  // 006F2E89 mov [eax], ecx
    c.eax = c.esp;  // 006F2E8B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006F2E8D mov [esp+0x30], esp
    Push(c, c.ecx);  // 006F2E91 push ecx
    W32(c.eax, c.edx);  // 006F2E92 mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 006F2E94 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006F2E98 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006F2E9A mov [esp+0x34], esp
    Push(c, c.eax);  // 006F2E9E push eax
    CallAt(c, 0x0011D5E0, 0x006F2EA4);  // 006F2E9F call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006F2EA4 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006F2EA8 push ecx
    c.esp = c.esp - 0xCu;  // 006F2EA9 sub esp, 0x0C
    c.ecx = c.esp;  // 006F2EAC mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006F2EAE lea edx, [esp+0x28]
    W32(c.esp + 0x54u, c.esp);  // 006F2EB2 mov [esp+0x54], esp
    Push(c, c.edx);  // 006F2EB6 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006F2EB7 mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 006F2EBC mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006F2EBE mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006F2EC1 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006F2EC9);  // 006F2EC4 call 0x0045C270
    Push(c, c.ecx);  // 006F2EC9 push ecx
    c.eax = c.esp;  // 006F2ECA mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006F2ECC mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006F2ED0 mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006F2ED2 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CF80, 0x006F2EDC);  // 006F2ED7 call 0x0016CF80
    Push(c, c.edi);  // 006F2EDC push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006F2EDD mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x006F2EE6);  // 006F2EE1 call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 006F2EE6 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 006F2EE9 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006F2EED mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F2EFA);  // 006F2EF5 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006F2EFA mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 006F2EFE pop edi
    c.esi = Pop(c);  // 006F2EFF pop esi
    W32(c.fs_base, c.ecx);  // 006F2F00 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F2F07 pop ebx
    c.esp = c.esp + 0x18u;  // 006F2F08 add esp, 0x18
    return Ret(c);  // 006F2F0B ret
}

// BroLvl_mons1_StartThreadFunctor1_Wait_6F3670 (006F3670): calls Scr_StartThreadFunctor1, Scr_Wait, ScrField_5E241A2A_IsDefined_MONS1, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, BroLvl_mons1_DeathEndAliveCheck (the same code as BroLvl_troina_StartThreadFunctor1_Wait, 0x00679940, of TROINA)
void BroLvl_mons1_StartThreadFunctor1_Wait_6F3670(X86Context& c) {
    Push(c, c.ebx);  // 006F3670 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 006F3671 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 006F3675 push esi
    Push(c, c.edi);  // 006F3676 push edi
    Push(c, c.ecx);  // 006F3677 push ecx
    c.eax = c.esp;  // 006F3678 mov eax, esp
    Push(c, 0x6E2E50u);  // 006F367A push 0x6E2E50
    Push(c, 0x0u);  // 006F367F push 0x00
    Push(c, 0x0u);  // 006F3681 push 0x00
    Push(c, 0x0u);  // 006F3683 push 0x00
    Push(c, 0x0u);  // 006F3685 push 0x00
    W32(c.eax, c.ebx);  // 006F3687 mov [eax], ebx
    CallAt(c, 0x0011A910, 0x006F368E);  // 006F3689 call 0x0011A910
    Push(c, 0x3DCCCCCDu);  // 006F368E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F3698);  // 006F3693 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 006F3698 add esp, 0x18
    c.eax = c.esp;  // 006F369B mov eax, esp
    c.esi = c.esp + 0x14u;  // 006F369D lea esi, [esp+0x14]
    W32(c.eax, c.ebx);  // 006F36A1 mov [eax], ebx
    CallAt(c, 0x006F3220, 0x006F36A8);  // 006F36A3 call 0x006F3220
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006F36A8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006F36AA add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_006F372C;  // 006F36AF jz 0x006F372C
    c.esi = 0u;  // 006F36B1 xor esi, esi
loc_006F36B3:
    Push(c, c.ebx);  // 006F36B3 push ebx
    CallAt(c, 0x0011DB20, 0x006F36B9);  // 006F36B4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F36B9 add esp, 0x04
    if (c.eax == 0) {  // 006F36BE jnz 0x006F36C5
        c.eax = 0x922E94u;  // 006F36C0 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006F36C5 push 0x5E241A2A
    c.ecx = c.eax;  // 006F36CA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F36D1);  // 006F36CC call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 006F36D1 mov eax, [eax+0x08]
    c.ecx = 0u;  // 006F36D4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006F36D8 setl cl
    c.eax = c.ecx;  // 006F36DB mov eax, ecx
    if (c.eax == 0) goto loc_006F372C;  // 006F36DF jz 0x006F372C
    Push(c, c.ebx);  // 006F36E1 push ebx
    CallAt(c, 0x0011DB20, 0x006F36E7);  // 006F36E2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F36E7 add esp, 0x04
    if (c.eax == 0) {  // 006F36EC jnz 0x006F36F3
        c.eax = 0x922E94u;  // 006F36EE mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006F36F3 push 0x5E241A2A
    c.ecx = c.eax;  // 006F36F8 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F36FF);  // 006F36FA call 0x0045CD50
    c.edi = c.eax;  // 006F36FF mov edi, eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 006F3704 jb 0x006F3715
        c.eax = c.esi + 0x1u;  // 006F3706 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006F3709 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006F370C push ecx
        Push(c, c.eax);  // 006F370D push eax
        c.ecx = c.edi;  // 006F370E mov ecx, edi
        CallAt(c, 0x00015A90, 0x006F3715);  // 006F3710 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 006F3715 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 006F3717 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 006F371A mov eax, [eax]
    Push(c, c.ecx);  // 006F371C push ecx
    c.ecx = c.esp;  // 006F371D mov ecx, esp
    W32(c.ecx, c.eax);  // 006F371F mov [ecx], eax
    CallAt(c, 0x006E2BF0, 0x006F3726);  // 006F3721 call 0x006E2BF0
    c.esp = c.esp + 0x4u;  // 006F3726 add esp, 0x04
    c.esi = c.esi + 1u;  // 006F3729 inc esi
    goto loc_006F36B3;  // 006F372A jmp 0x006F36B3
loc_006F372C:
    c.edi = Pop(c);  // 006F372C pop edi
    c.esi = Pop(c);  // 006F372D pop esi
    c.ebx = Pop(c);  // 006F372E pop ebx
    return Ret(c);  // 006F372F ret
}

// BroLvl_mons1_DynArray_Resize_PlaySound_event3_sniper_areaDust (006F3F48): calls DynArray_Resize ("event3_sniper_areaDust"), the script interface's GScr_PlaySound, ScrWait_NotifyName ("kill_mortarRun_mood_fx"), Scr_StartThread_ent_ptrvec_ORAN, Scr_Free; in an SEH frame, its script strings released
void BroLvl_mons1_DynArray_Resize_PlaySound_event3_sniper_areaDust(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 006F3F48 lea esp, [esp]
loc_006F3F50:
    Push(c, 0x81B00Cu);  // 006F3F50 push 0x81B00C
    c.ecx = c.esp + 0xCu;  // 006F3F55 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F3F5E);  // 006F3F59 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x18u);
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 006F3F62 mov byte ptr [esp+0x24], 0x02
    if (ua < ub) {  // 006F3F67 jnb 0x006F3F72
        c.eax = R32(c.esp + 0x10u);  // 006F3F69 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 006F3F6D lea eax, [eax+esi*4]
        goto loc_006F3F8A;  // 006F3F70 jmp 0x006F3F8A
    }
    c.eax = c.esi + 0x1u;  // 006F3F72 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006F3F75 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006F3F78 push ecx
    Push(c, c.eax);  // 006F3F79 push eax
    c.ecx = c.esp + 0x18u;  // 006F3F7A lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x006F3F83);  // 006F3F7E call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 006F3F83 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 006F3F87 lea eax, [edx+esi*4]
loc_006F3F8A:
    c.eax = R32(c.eax);  // 006F3F8A mov eax, [eax]
    Push(c, c.ebx);  // 006F3F8C push ebx
    Push(c, c.ebx);  // 006F3F8D push ebx
    Push(c, c.ebx);  // 006F3F8E push ebx
    c.ecx = c.esp + 0x14u;  // 006F3F8F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F3F93 push ecx
    Push(c, c.eax);  // 006F3F94 push eax
    CallAt(c, R32(0x9221DCu), 0x006F3F9B);  // 006F3F95 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006F3F9B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006F3F9E lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 006F3FA2 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x006F3FAB);  // 006F3FA6 call 0x0011D640
    c.edx = R32(c.esp + 0x18u);  // 006F3FAB mov edx, [esp+0x18]
    c.esi = c.esi + 1u;  // 006F3FAF inc esi
    c.eax = 0u;  // 006F3FB0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 006F3FB4 setl al
    if (c.eax != c.ebx) goto loc_006F3F50;  // 006F3FB9 jnz 0x006F3F50
    c.eax = R32(0x921FDCu);  // 006F3FBB mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006F3FC2 jz 0x006F3FC9
        c.ecx = c.eax + 0x4u;  // 006F3FC4 lea ecx, [eax+0x04]
        goto loc_006F3FCB;  // 006F3FC7 jmp 0x006F3FCB
    }
    c.ecx = 0u;  // 006F3FC9 xor ecx, ecx
loc_006F3FCB:
    c.edx = R32(c.ecx);  // 006F3FCB mov edx, [ecx]
    Push(c, 0x81B3D4u);  // 006F3FCD push 0x81B3D4
    Push(c, c.ecx);  // 006F3FD2 push ecx
    c.eax = c.esp;  // 006F3FD3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006F3FD5 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006F3FD9 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006F3FE0);  // 006F3FDB call 0x0011E750
    c.eax = R32(0x921FDCu);  // 006F3FE0 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006F3FE5 add esp, 0x08
    if (c.eax != c.ebx) {  // 006F3FEA jz 0x006F3FF1
        c.ecx = c.eax + 0x4u;  // 006F3FEC lea ecx, [eax+0x04]
        goto loc_006F3FF3;  // 006F3FEF jmp 0x006F3FF3
    }
    c.ecx = 0u;  // 006F3FF1 xor ecx, ecx
loc_006F3FF3:
    c.eax = c.esp + 0x10u;  // 006F3FF3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006F3FF7 push eax
    Push(c, c.ecx);  // 006F3FF8 push ecx
    c.ecx = R32(c.ecx);  // 006F3FF9 mov ecx, [ecx]
    c.eax = c.esp;  // 006F3FFB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006F3FFD mov [esp+0x14], esp
    Push(c, 0x6EECE0u);  // 006F4001 push 0x6EECE0
    Push(c, c.ebx);  // 006F4006 push ebx
    Push(c, c.ebx);  // 006F4007 push ebx
    Push(c, c.ebx);  // 006F4008 push ebx
    Push(c, c.ebx);  // 006F4009 push ebx
    W32(c.eax, c.ecx);  // 006F400A mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006F4011);  // 006F400C call 0x004B1850
    c.eax = R32(c.esp + 0x2Cu);  // 006F4011 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 006F4015 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006F401A mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 006F4022 jz 0x006F402D
        Push(c, c.eax);  // 006F4024 push eax
        CallAt(c, 0x002F5E10, 0x006F402A);  // 006F4025 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F402A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 006F402D mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 006F4031 pop esi
    W32(c.fs_base, c.ecx);  // 006F4032 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F4039 pop ebx
    c.esp = c.esp + 0x20u;  // 006F403A add esp, 0x20
    return Ret(c);  // 006F403D ret
}

// BroLvl_mons1_EndOn_GetOrigin (006FA560): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_StartThreadFunctor1
void BroLvl_mons1_EndOn_GetOrigin(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x30u;  // 006FA560 sub esp, 0x30
    Push(c, c.esi);  // 006FA563 push esi
    c.esi = R32(c.esp + 0x38u);  // 006FA564 mov esi, [esp+0x38]
    Push(c, 0xA79D83C5u);  // 006FA568 push 0xA79D83C5
    Push(c, c.esi);  // 006FA56D push esi
    CallAt(c, R32(0x922188u), 0x006FA574);  // 006FA56E call [0x00922188]
    LoadSS(c, 0, R32(0x83EE5Cu));  // 006FA574 movss xmm0, dword ptr [0x0083EE5C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006FA57C movss [esp+0x40], xmm0
    c.eax = R32(c.esp + 0x40u);  // 006FA582 mov eax, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 006FA586 add esp, 0x08
    W32(c.esp + 0x38u, c.eax);  // 006FA589 mov [esp+0x38], eax
    c.ecx = c.ecx;  // 006FA58D lea ecx, [ecx]
loc_006FA590:
    c.ecx = c.esp + 0x1Cu;  // 006FA590 lea ecx, [esp+0x1C]
    Push(c, c.esi);  // 006FA594 push esi
    Push(c, c.ecx);  // 006FA595 push ecx
    CallAt(c, R32(0x922B20u), 0x006FA59C);  // 006FA596 call [0x00922B20]
    c.edx = R32(c.eax);  // 006FA59C mov edx, [eax]
    W32(c.esp + 0xCu, c.edx);  // 006FA59E mov [esp+0x0C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006FA5A2 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 006FA5A5 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x8u);  // 006FA5A9 mov edx, [eax+0x08]
    c.eax = R32(0x921FFCu);  // 006FA5AC mov eax, [0x00921FFC]
    Push(c, c.eax);  // 006FA5B1 push eax
    c.ecx = c.esp + 0x34u;  // 006FA5B2 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006FA5B6 push ecx
    W32(c.esp + 0x1Cu, c.edx);  // 006FA5B7 mov [esp+0x1C], edx
    CallAt(c, R32(0x922B20u), 0x006FA5C1);  // 006FA5BB call [0x00922B20]
    c.edx = R32(c.eax);  // 006FA5C1 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 006FA5C3 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 006FA5C7 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 006FA5CA mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 006FA5CE mov edx, [eax+0x08]
    c.eax = c.esp + 0x14u;  // 006FA5D1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006FA5D5 push eax
    c.ecx = c.esp + 0x24u;  // 006FA5D6 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006FA5DA push ecx
    W32(c.esp + 0x30u, c.edx);  // 006FA5DB mov [esp+0x30], edx
    CallAt(c, R32(0x92226Cu), 0x006FA5E5);  // 006FA5DF call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x50u)));  // 006FA5E5 fld [esp+0x50]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 006FA5E9 fxch st1
    c.esp = c.esp + 0x18u;  // 006FA5EB add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006FA5EE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006FA5F0 fstp st0
    if (da > db) {  // 006FA5F2 jbe 0x006FA5FB
        c.eax = 0x1u;  // 006FA5F4 mov eax, 0x01
        goto loc_006FA5FD;  // 006FA5F9 jmp 0x006FA5FD
    }
    c.eax = 0u;  // 006FA5FB xor eax, eax
loc_006FA5FD:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006FA5FD cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006FA608 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006FA60C jnp 0x006FA632
        Push(c, 0x3F000000u);  // 006FA60E push 0x3F000000
        Push(c, 0x3DCCCCCDu);  // 006FA613 push 0x3DCCCCCD
        CallAt(c, R32(0x922238u), 0x006FA61E);  // 006FA618 call [0x00922238]
        FstpF(c, c.esp + 0x4u);  // 006FA61E fstp [esp+0x04]
        c.esp = c.esp + 0x4u;  // 006FA622 add esp, 0x04
        CallAt(c, 0x0011E4F0, 0x006FA62A);  // 006FA625 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006FA62A add esp, 0x04
        goto loc_006FA590;  // 006FA62D jmp 0x006FA590
    }
    Push(c, c.ecx);  // 006FA632 push ecx
    c.eax = c.esp;  // 006FA633 mov eax, esp
    Push(c, 0x6F3670u);  // 006FA635 push 0x6F3670
    Push(c, 0x0u);  // 006FA63A push 0x00
    Push(c, 0x0u);  // 006FA63C push 0x00
    Push(c, 0x0u);  // 006FA63E push 0x00
    Push(c, 0x0u);  // 006FA640 push 0x00
    W32(c.eax, c.esi);  // 006FA642 mov [eax], esi
    CallAt(c, 0x0011A910, 0x006FA649);  // 006FA644 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006FA649 add esp, 0x18
    c.esi = Pop(c);  // 006FA64C pop esi
    c.esp = c.esp + 0x30u;  // 006FA64D add esp, 0x30
    return Ret(c);  // 006FA650 ret
}

// BroLvl_mons1_DynArray_Reserve12_PROLOGUE_ScrIface_Alloc_6FFD6D (006FFD6D): calls DynArray_Reserve12_PROLOGUE, the script interface's ScrIface_Alloc, AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO_Ctor, the script interface's Scr_CreateThread, Scr_WaitFrames, Scr_Free; threads of BroScr_SpawnLoopSoundOrigin; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_DynArray_Reserve12_PROLOGUE_ScrIface_Alloc, 0x00642FBD, of PIANLUPO)
void BroLvl_mons1_DynArray_Reserve12_PROLOGUE_ScrIface_Alloc_6FFD6D(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx;  // 006FFD6D lea ecx, [ecx]
loc_006FFD70:
    c.eax = R32(0x921FDCu);  // 006FFD70 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006FFD77 jz 0x006FFD7E
        c.ebx = c.eax + 0x4u;  // 006FFD79 lea ebx, [eax+0x04]
        goto loc_006FFD80;  // 006FFD7C jmp 0x006FFD80
    }
    c.ebx = 0u;  // 006FFD7E xor ebx, ebx
loc_006FFD80:
    if (c.esi < R32(c.esp + 0x40u)) {  // 006FFD84 jnb 0x006FFD8F
        c.eax = R32(c.esp + 0x38u);  // 006FFD86 mov eax, [esp+0x38]
        c.edi = c.eax + c.ebp * 1;  // 006FFD8A lea edi, [eax+ebp*1]
        goto loc_006FFDA7;  // 006FFD8D jmp 0x006FFDA7
    }
    c.eax = c.esi + 0x1u;  // 006FFD8F lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006FFD92 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006FFD95 push ecx
    Push(c, c.eax);  // 006FFD96 push eax
    c.ecx = c.esp + 0x40u;  // 006FFD97 lea ecx, [esp+0x40]
    CallAt(c, 0x0045CDE0, 0x006FFDA0);  // 006FFD9B call 0x0045CDE0
    c.edx = R32(c.esp + 0x38u);  // 006FFDA0 mov edx, [esp+0x38]
    c.edi = c.edx + c.ebp * 1;  // 006FFDA4 lea edi, [edx+ebp*1]
loc_006FFDA7:
    c.ebx = R32(c.ebx);  // 006FFDA7 mov ebx, [ebx]
    Push(c, 0x38u);  // 006FFDA9 push 0x38
    W32(c.esp + 0x18u, c.ebx);  // 006FFDAB mov [esp+0x18], ebx
    CallAt(c, R32(0x922928u), 0x006FFDB5);  // 006FFDAF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006FFDB5 add esp, 0x04
    if (c.eax != 0) {  // 006FFDBA jz 0x006FFDF8
        c.ecx = c.esp + 0x5Cu;  // 006FFDBC lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 006FFDC0 push ecx
        c.edx = c.esp + 0x5Cu;  // 006FFDC1 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 006FFDC5 push edx
        c.ecx = c.esp + 0x5Cu;  // 006FFDC6 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 006FFDCA push ecx
        c.edx = c.esp + 0x5Cu;  // 006FFDCB lea edx, [esp+0x5C]
        Push(c, c.edx);  // 006FFDCF push edx
        c.ecx = c.esp + 0x5Cu;  // 006FFDD0 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 006FFDD4 push ecx
        c.edx = c.esp + 0x5Cu;  // 006FFDD5 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 006FFDD9 push edx
        c.ecx = c.esp + 0x5Cu;  // 006FFDDA lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 006FFDDE push ecx
        Push(c, c.edi);  // 006FFDDF push edi
        c.edx = c.esp + 0x30u;  // 006FFDE0 lea edx, [esp+0x30]
        Push(c, c.edx);  // 006FFDE4 push edx
        c.ecx = c.esp + 0x38u;  // 006FFDE5 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 006FFDE9 push ecx
        Push(c, 0x1653B0u);  // 006FFDEA push 0x1653B0
        c.ecx = c.eax;  // 006FFDEF mov ecx, eax
        CallAt(c, 0x0065FFC0, 0x006FFDF6);  // 006FFDF1 call 0x0065FFC0
        goto loc_006FFDFA;  // 006FFDF6 jmp 0x006FFDFA
    }
    c.eax = 0u;  // 006FFDF8 xor eax, eax
loc_006FFDFA:
    Push(c, 0x0u);  // 006FFDFA push 0x00
    Push(c, c.eax);  // 006FFDFC push eax
    Push(c, c.ebx);  // 006FFDFD push ebx
    Push(c, 0x0u);  // 006FFDFE push 0x00
    Push(c, 0x0u);  // 006FFE00 push 0x00
    Push(c, 0x0u);  // 006FFE02 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006FFE0A);  // 006FFE04 call [0x0092216C]
    Push(c, 0x0u);  // 006FFE0A push 0x00
    CallAt(c, 0x0011E540, 0x006FFE11);  // 006FFE0C call 0x0011E540
    c.edx = R32(c.esp + 0x5Cu);  // 006FFE11 mov edx, [esp+0x5C]
    c.esp = c.esp + 0x1Cu;  // 006FFE15 add esp, 0x1C
    c.esi = c.esi + 1u;  // 006FFE18 inc esi
    c.eax = 0u;  // 006FFE19 xor eax, eax
    c.ebp = c.ebp + 0xCu;  // 006FFE1B add ebp, 0x0C
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 006FFE20 setl al
    if (c.eax != 0) goto loc_006FFD70;  // 006FFE25 jnz 0x006FFD70
    c.eax = R32(c.esp + 0x38u);  // 006FFE2B mov eax, [esp+0x38]
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006FFE31 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != 0) {  // 006FFE39 jz 0x006FFE44
        Push(c, c.eax);  // 006FFE3B push eax
        CallAt(c, 0x002F5E10, 0x006FFE41);  // 006FFE3C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FFE41 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 006FFE44 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006FFE48 pop edi
    c.esi = Pop(c);  // 006FFE49 pop esi
    c.ebp = Pop(c);  // 006FFE4A pop ebp
    W32(c.fs_base, c.ecx);  // 006FFE4B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FFE52 pop ebx
    c.esp = c.esp + 0x20u;  // 006FFE53 add esp, 0x20
    return Ret(c);  // 006FFE56 ret
}

// BroLvl_mons1_StartThread_ent_i_PROLOGUE_StartThreadFunctor1 (007353A0): calls Scr_StartThread_ent_i_PROLOGUE, Scr_StartThreadFunctor1, BroLvl_mons1_NotifyObjectivesComplete, Scr_Wait, Scr_StartThread_ent_b_PROLOGUE; sets to 1 the byte +0x23 of an object it holds (the level object for a notify); threads of BroLvl_mons1_JeepCrashSquadSpots
void BroLvl_mons1_StartThread_ent_i_PROLOGUE_StartThreadFunctor1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921FDCu);  // 007353A0 mov eax, [0x00921FDC]
    c.esp = c.esp - 0x8u;  // 007353A5 sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 007353AA push esi
    c.esi = 0x2u;  // 007353AB mov esi, 0x02
    if (ua != 0) {  // 007353B0 jz 0x007353B7
        c.ecx = c.eax + 0x4u;  // 007353B2 lea ecx, [eax+0x04]
        goto loc_007353B9;  // 007353B5 jmp 0x007353B9
    }
    c.ecx = 0u;  // 007353B7 xor ecx, ecx
loc_007353B9:
    c.eax = c.esp + 0x8u;  // 007353B9 lea eax, [esp+0x08]
    Push(c, c.eax);  // 007353BD push eax
    Push(c, c.ecx);  // 007353BE push ecx
    c.ecx = R32(c.ecx);  // 007353BF mov ecx, [ecx]
    c.eax = c.esp;  // 007353C1 mov eax, esp
    Push(c, 0x6FA2B0u);  // 007353C3 push 0x6FA2B0
    Push(c, 0x0u);  // 007353C8 push 0x00
    Push(c, 0x0u);  // 007353CA push 0x00
    Push(c, 0x0u);  // 007353CC push 0x00
    Push(c, 0x0u);  // 007353CE push 0x00
    W32(c.esp + 0x24u, c.esi);  // 007353D0 mov [esp+0x24], esi
    W32(c.eax, c.ecx);  // 007353D4 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x007353DB);  // 007353D6 call 0x0045A680
    c.eax = R32(0x921FDCu);  // 007353DB mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 007353E0 add esp, 0x1C
    if (c.eax != 0) {  // 007353E5 jz 0x007353EC
        c.ecx = c.eax + 0x4u;  // 007353E7 lea ecx, [eax+0x04]
        goto loc_007353EE;  // 007353EA jmp 0x007353EE
    }
    c.ecx = 0u;  // 007353EC xor ecx, ecx
loc_007353EE:
    c.edx = R32(c.ecx);  // 007353EE mov edx, [ecx]
    Push(c, c.ecx);  // 007353F0 push ecx
    c.eax = c.esp;  // 007353F1 mov eax, esp
    Push(c, 0x6E1790u);  // 007353F3 push 0x6E1790
    Push(c, 0x0u);  // 007353F8 push 0x00
    Push(c, 0x0u);  // 007353FA push 0x00
    Push(c, 0x0u);  // 007353FC push 0x00
    Push(c, 0x0u);  // 007353FE push 0x00
    W32(c.eax, c.edx);  // 00735400 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00735407);  // 00735402 call 0x0011A910
    Push(c, c.esi);  // 00735407 push esi
    CallAt(c, 0x006DA9D0, 0x0073540D);  // 00735408 call 0x006DA9D0
    Push(c, 0x3F800000u);  // 0073540D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00735417);  // 00735412 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00735417 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 0073541C add esp, 0x20
    if (c.eax != 0) {  // 00735421 jz 0x00735428
        c.eax = c.eax + 0x4u;  // 00735423 add eax, 0x04
        goto loc_0073542A;  // 00735426 jmp 0x0073542A
    }
    c.eax = 0u;  // 00735428 xor eax, eax
loc_0073542A:
    c.edx = R32(c.eax);  // 0073542A mov edx, [eax]
    c.ecx = c.esp + 0x7u;  // 0073542C lea ecx, [esp+0x07]
    Push(c, c.ecx);  // 00735430 push ecx
    Push(c, c.ecx);  // 00735431 push ecx
    c.ecx = c.esp;  // 00735432 mov ecx, esp
    Push(c, 0x7318A0u);  // 00735434 push 0x7318A0
    Push(c, 0x0u);  // 00735439 push 0x00
    Push(c, 0x0u);  // 0073543B push 0x00
    Push(c, 0x0u);  // 0073543D push 0x00
    Push(c, 0x0u);  // 0073543F push 0x00
    W8(c.esp + 0x23u, uint8_t(0x1u));  // 00735441 mov byte ptr [esp+0x23], 0x01
    W32(c.ecx, c.edx);  // 00735446 mov [ecx], edx
    CallAt(c, 0x0045B810, 0x0073544D);  // 00735448 call 0x0045B810
    c.esp = c.esp + 0x1Cu;  // 0073544D add esp, 0x1C
    c.esi = Pop(c);  // 00735450 pop esi
    c.esp = c.esp + 0x8u;  // 00735451 add esp, 0x08
    return Ret(c);  // 00735454 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D40E0) { decomp::BroLvl_mons1_GetCurrentZoneId_ScrHudElem_Set_04_black(ctx); }
DECOMP_FUNC(006D4FF0) { decomp::BroLvl_mons1_IsSentient_IsAlive_allies(ctx); }
DECOMP_FUNC(006DA9D0) { decomp::BroLvl_mons1_NotifyObjectivesComplete(ctx); }
DECOMP_FUNC(006DB580) { decomp::BroLvl_mons1_EndOn_QueueNotify_6DB580(ctx); }
DECOMP_FUNC(006E5FE0) { decomp::BroLvl_kasserine_pass_CrateAttachDetach_MONS1_6E5FE0(ctx); }
DECOMP_FUNC(006E7190) { decomp::BroLvl_mons1_WaitFinished(ctx); }
DECOMP_FUNC(006EB3F0) { decomp::BroLvl_mons1_EndOn_GetHealth(ctx); }
DECOMP_FUNC(006EF130) { decomp::BroLvl_mons1_MusicPlay_ScrWait_NotifyName_BG_Mons_4_Battle(ctx); }
DECOMP_FUNC(006F10B8) { decomp::BroLvl_mons1_Wait_ObjectiveAddLocalizedWithPosition_active(ctx); }
DECOMP_FUNC(006F2C70) { decomp::BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2C70(ctx); }
DECOMP_FUNC(006F2D50) { decomp::BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2D50(ctx); }
DECOMP_FUNC(006F2E30) { decomp::BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2E30(ctx); }
DECOMP_FUNC(006F3670) { decomp::BroLvl_mons1_StartThreadFunctor1_Wait_6F3670(ctx); }
DECOMP_FUNC(006F3F48) { decomp::BroLvl_mons1_DynArray_Resize_PlaySound_event3_sniper_areaDust(ctx); }
DECOMP_FUNC(006FA560) { decomp::BroLvl_mons1_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(006FFD6D) { decomp::BroLvl_mons1_DynArray_Reserve12_PROLOGUE_ScrIface_Alloc_6FFD6D(ctx); }
DECOMP_FUNC(007353A0) { decomp::BroLvl_mons1_StartThread_ent_i_PROLOGUE_StartThreadFunctor1(ctx); }
