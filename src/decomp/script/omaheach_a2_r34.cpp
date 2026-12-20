// script / OMAHEACH mission section, agent 2 round 34: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_omaheach_EndOnString_PlaySound_death (00695160): calls Scr_EndOnString ("death"), the script interface's GScr_PlaySound ("OMA_Radio_loop"), Scr_Wait; in an SEH frame, its script strings released
void BroLvl_omaheach_EndOnString_PlaySound_death(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00695160 push 0xFFFFFFFF
    Push(c, 0x35B92Eu);  // 00695162 push 0x35B92E
    c.eax = R32(c.fs_base);  // 00695167 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069516D push eax
    W32(c.fs_base, c.esp);  // 0069516E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00695175 push ecx
    Push(c, c.esi);  // 00695176 push esi
    c.esi = R32(c.esp + 0x18u);  // 00695177 mov esi, [esp+0x18]
    Push(c, 0x831F60u);  // 0069517B push 0x831F60
    Push(c, c.ecx);  // 00695180 push ecx
    c.eax = c.esp;  // 00695181 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00695183 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 00695187 mov [eax], esi
    CallAt(c, 0x0011D930, 0x0069518E);  // 00695189 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0069518E add esp, 0x08
loc_00695191:
    Push(c, 0x815D78u);  // 00695191 push 0x815D78
    c.ecx = c.esp + 0x1Cu;  // 00695196 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0069519F);  // 0069519A call 0x0011EB50
    Push(c, 0x0u);  // 0069519F push 0x00
    Push(c, 0x0u);  // 006951A1 push 0x00
    Push(c, 0x0u);  // 006951A3 push 0x00
    c.eax = c.esp + 0x24u;  // 006951A5 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006951A9 push eax
    Push(c, c.esi);  // 006951AA push esi
    W32(c.esp + 0x24u, 0x0u);  // 006951AB mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x006951B9);  // 006951B3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006951B9 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006951BC lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006951C0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006951CD);  // 006951C8 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 006951CD push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006951D7);  // 006951D2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006951D7 add esp, 0x04
    goto loc_00695191;  // 006951DA jmp 0x00695191
}

// BroLvl_omaheach_GetEntArray_ScrWait_NotifyName_basement_finish (00695BF0): calls the script interface's GScr_GetEntArray ("basement_finish"), ScrWait_NotifyName ("trigger"); in an SEH frame, its script strings released
void BroLvl_omaheach_GetEntArray_ScrWait_NotifyName_basement_finish(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00695BF0 push 0xFFFFFFFF
    Push(c, 0x35B9D4u);  // 00695BF2 push 0x35B9D4
    c.eax = R32(c.fs_base);  // 00695BF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00695BFD push eax
    W32(c.fs_base, c.esp);  // 00695BFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00695C05 sub esp, 0x08
    Push(c, c.esi);  // 00695C08 push esi
    Push(c, 0x815E50u);  // 00695C09 push 0x815E50
    c.ecx = c.esp + 0x8u;  // 00695C0E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00695C17);  // 00695C12 call 0x0011EB50
    Push(c, 0x0u);  // 00695C17 push 0x00
    Push(c, 0x0u);  // 00695C19 push 0x00
    Push(c, 0x0u);  // 00695C1B push 0x00
    c.eax = c.esp + 0x10u;  // 00695C1D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00695C21 push 0xD786B4C
    Push(c, c.eax);  // 00695C26 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00695C27 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00695C35);  // 00695C2F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00695C35 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00695C38 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00695C3C mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00695C3E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00695C4B);  // 00695C46 call 0x0011D640
    Push(c, 0x83AA58u);  // 00695C4B push 0x83AA58
    Push(c, c.ecx);  // 00695C50 push ecx
    c.eax = c.esp;  // 00695C51 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00695C53 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00695C57 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00695C5E);  // 00695C59 call 0x0011E750
    c.ecx = R32(c.esp + 0x14u);  // 00695C5E mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 00695C62 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 00695C65 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00695C6C pop esi
    c.esp = c.esp + 0x14u;  // 00695C6D add esp, 0x14
    return Ret(c);  // 00695C70 ret
}

// BroLvl_omaheach_GetEntArray_WaitTill_trigger_building_5 (006977C6): calls the script interface's GScr_GetEntArray ("trigger_building_5"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04q_HAW_Thatsrein")
void BroLvl_omaheach_GetEntArray_WaitTill_trigger_building_5(X86Context& c) {
    c.esp = c.esp;  // 006977C6 lea esp, [esp]
    c.ecx = c.ecx;  // 006977CD lea ecx, [ecx]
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

// BroLvl_omaheach_EndOn_GetFloat_82c_finished_spawning (00698160): calls the script interface's Scr_EndOn, the script interface's ScrActor_GetFloat_82c, ScrWait_NotifyName ("finished spawning"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrActor_SetFloat_82c (2 times)
void BroLvl_omaheach_EndOn_GetFloat_82c_finished_spawning(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.esi);  // 00698160 push esi
    c.esi = R32(c.esp + 0x8u);  // 00698161 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00698165 push edi
    Push(c, 0x6730AE8u);  // 00698166 push 0x6730AE8
    Push(c, c.esi);  // 0069816B push esi
    CallAt(c, R32(0x922188u), 0x00698172);  // 0069816C call [0x00922188]
    Push(c, c.esi);  // 00698172 push esi
    CallAt(c, R32(0x922C88u), 0x00698179);  // 00698173 call [0x00922C88]
    FstpF(c, c.esp + 0x18u);  // 00698179 fstp [esp+0x18]
    x87_push(c, double(F(0x922EACu)));  // 0069817D fld [0x00922EAC]
    c.edi = uint32_t(sse_cvtt(F(c.esp + 0x18u)));  // 00698183 cvttss2si edi, [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00698189 fld [esp+0x18]
    c.esp = c.esp + 0xCu;  // 0069818D add esp, 0x0C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00698190 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00698192 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00698194 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00698198 jp 0x006981A0
        c.edi = R32(0x922EC0u);  // 0069819A mov edi, [0x00922EC0]
    }
    Push(c, 0x7F6000u);  // 006981A0 push 0x7F6000
    Push(c, c.ecx);  // 006981A5 push ecx
    c.eax = c.esp;  // 006981A6 mov eax, esp
    W32(c.eax, c.esi);  // 006981A8 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006981AF);  // 006981AA call 0x0011E750
    Push(c, 0x41400000u);  // 006981AF push 0x41400000
    Push(c, c.esi);  // 006981B4 push esi
    CallAt(c, R32(0x922DF4u), 0x006981BB);  // 006981B5 call [0x00922DF4]
    Push(c, 0x49742400u);  // 006981BB push 0x49742400
    Push(c, c.esi);  // 006981C0 push esi
    CallAt(c, R32(0x922D0Cu), 0x006981C7);  // 006981C1 call [0x00922D0C]
    Push(c, 0x47AFC800u);  // 006981C7 push 0x47AFC800
    Push(c, c.esi);  // 006981CC push esi
    CallAt(c, R32(0x922C8Cu), 0x006981D3);  // 006981CD call [0x00922C8C]
    c.esp = c.esp + 0x1Cu;  // 006981D3 add esp, 0x1C
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 006981D6 cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 006981DA movss [esp], xmm0
    Push(c, c.esi);  // 006981DF push esi
    CallAt(c, R32(0x922C8Cu), 0x006981E6);  // 006981E0 call [0x00922C8C]
    c.esp = c.esp + 0x8u;  // 006981E6 add esp, 0x08
    c.edi = Pop(c);  // 006981E9 pop edi
    c.esi = Pop(c);  // 006981EA pop esi
    return Ret(c);  // 006981EB ret
}

// BroLvl_omaheach_ForceSpawn_ScrWait_NotifyName_finished_spawning (006987D0): calls the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), Scr_WaitTill, a tail jump to the script interface's Scr_QueueNotify (notify hash 0x9C814421)
void BroLvl_omaheach_ForceSpawn_ScrWait_NotifyName_finished_spawning(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 006987D0 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006987D4 push esi
    Push(c, 0x0u);  // 006987D5 push 0x00
    Push(c, c.eax);  // 006987D7 push eax
    CallAt(c, R32(0x922520u), 0x006987DE);  // 006987D8 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006987DE add esp, 0x08
    Push(c, 0x7F6000u);  // 006987E1 push 0x7F6000
    c.esi = c.eax;  // 006987E6 mov esi, eax
    Push(c, c.ecx);  // 006987E8 push ecx
    c.eax = c.esp;  // 006987E9 mov eax, esp
    W32(c.eax, c.esi);  // 006987EB mov [eax], esi
    CallAt(c, 0x0011E750, 0x006987F2);  // 006987ED call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006987F2 add esp, 0x08
    c.eax = 0x6730AE8u;  // 006987F5 mov eax, 0x6730AE8
    Push(c, c.eax);  // 006987FA push eax
    Push(c, c.ecx);  // 006987FB push ecx
    c.eax = c.esp;  // 006987FC mov eax, esp
    W32(c.eax, c.esi);  // 006987FE mov [eax], esi
    CallAt(c, 0x0011E570, 0x00698805);  // 00698800 call 0x0011E570
    c.eax = R32(0x921F94u);  // 00698805 mov eax, [0x00921F94]
    c.edx = R32(c.eax + 0x964u);  // 0069880A mov edx, [eax+0x964]
    c.esp = c.esp + 0x8u;  // 00698810 add esp, 0x08
    c.edx = c.edx - 1u;  // 00698813 dec edx
    W32(c.eax + 0x964u, c.edx);  // 00698814 mov [eax+0x964], edx
    c.eax = R32(0x921F94u);  // 0069881A mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x960u);  // 0069881F mov ecx, [eax+0x960]
    if (int32_t(c.ecx) > 0) goto loc_00698849;  // 00698827 jnle 0x00698849
    c.ecx = R32(c.eax + 0x964u);  // 00698829 mov ecx, [eax+0x964]
    if (int32_t(c.ecx) > 0) goto loc_00698849;  // 00698831 jnle 0x00698849
    c.esi = Pop(c);  // 00698833 pop esi
    W32(c.esp + 0x8u, 0x9C814421u);  // 00698834 mov dword ptr [esp+0x08], 0x9C814421
    c.ecx = R32(c.eax + 0x4u);  // 0069883C mov ecx, [eax+0x04]
    W32(c.esp + 0x4u, c.ecx);  // 0069883F mov [esp+0x04], ecx
    return Jump(c, R32(0x9221A4u));  // 00698843 jmp [0x009221A4]
loc_00698849:
    c.esi = Pop(c);  // 00698849 pop esi
    return Ret(c);  // 0069884A ret
}

// BroLvl_omaheach_EndOn_Wait_OMA_E07L04h_HAW_Foxonme (00698DB0): calls the script interface's Scr_EndOn, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04h_HAW_Foxonme"); in an SEH frame, its script strings released
void BroLvl_omaheach_EndOn_Wait_OMA_E07L04h_HAW_Foxonme(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00698DB0 push 0xFFFFFFFF
    Push(c, 0x35BD8Cu);  // 00698DB2 push 0x35BD8C
    c.eax = R32(c.fs_base);  // 00698DB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00698DBD push eax
    W32(c.fs_base, c.esp);  // 00698DBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00698DC5 push ecx
    c.eax = R32(0x921F94u);  // 00698DC6 mov eax, [0x00921F94]
    ua = c.eax;
    Push(c, c.esi);  // 00698DCD push esi
    if (ua != 0) {  // 00698DCE jz 0x00698DD5
        c.eax = c.eax + 0x4u;  // 00698DD0 add eax, 0x04
        goto loc_00698DD7;  // 00698DD3 jmp 0x00698DD7
    }
    c.eax = 0u;  // 00698DD5 xor eax, eax
loc_00698DD7:
    c.eax = R32(c.eax);  // 00698DD7 mov eax, [eax]
    Push(c, 0xDA522777u);  // 00698DD9 push 0xDA522777
    Push(c, c.eax);  // 00698DDE push eax
    CallAt(c, R32(0x922188u), 0x00698DE5);  // 00698DDF call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00698DE5 add esp, 0x08
    goto loc_00698DF0;  // 00698DE8 jmp 0x00698DF0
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

// BroLvl_omaheach_ForceSpawn_SetInt_7e8_death (006A2F20): calls the script interface's GScr_ForceSpawn, the script interface's ScrActor_SetInt_7e8, the script interface's ScrSentient_SetFloat_18, Scr_StartThreadFunctor1, ScrWait_NotifyName ("death")
void BroLvl_omaheach_ForceSpawn_SetInt_7e8_death(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 006A2F20 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006A2F24 push esi
    Push(c, 0x0u);  // 006A2F25 push 0x00
    Push(c, c.eax);  // 006A2F27 push eax
    CallAt(c, R32(0x922520u), 0x006A2F2E);  // 006A2F28 call [0x00922520]
    c.esi = c.eax;  // 006A2F2E mov esi, eax
    Push(c, 0x1u);  // 006A2F30 push 0x01
    Push(c, c.esi);  // 006A2F32 push esi
    CallAt(c, R32(0x922D14u), 0x006A2F39);  // 006A2F33 call [0x00922D14]
    Push(c, 0x41800000u);  // 006A2F39 push 0x41800000
    Push(c, c.esi);  // 006A2F3E push esi
    CallAt(c, R32(0x922DF4u), 0x006A2F45);  // 006A2F3F call [0x00922DF4]
    c.esp = c.esp + 0x14u;  // 006A2F45 add esp, 0x14
    c.eax = c.esp;  // 006A2F48 mov eax, esp
    Push(c, 0x6958D0u);  // 006A2F4A push 0x6958D0
    Push(c, 0x0u);  // 006A2F4F push 0x00
    Push(c, 0x0u);  // 006A2F51 push 0x00
    Push(c, 0x0u);  // 006A2F53 push 0x00
    Push(c, 0x0u);  // 006A2F55 push 0x00
    W32(c.eax, c.esi);  // 006A2F57 mov [eax], esi
    CallAt(c, 0x0011A910, 0x006A2F5E);  // 006A2F59 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006A2F5E add esp, 0x18
    Push(c, 0x831F60u);  // 006A2F61 push 0x831F60
    Push(c, c.ecx);  // 006A2F66 push ecx
    c.eax = c.esp;  // 006A2F67 mov eax, esp
    W32(c.eax, c.esi);  // 006A2F69 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A2F70);  // 006A2F6B call 0x0011E750
    c.eax = R32(0x921F94u);  // 006A2F70 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x90Cu);  // 006A2F75 mov ecx, [eax+0x90C]
    c.esp = c.esp + 0x8u;  // 006A2F7B add esp, 0x08
    c.ecx = c.ecx - 1u;  // 006A2F7E dec ecx
    W32(c.eax + 0x90Cu, c.ecx);  // 006A2F7F mov [eax+0x90C], ecx
    c.esi = Pop(c);  // 006A2F85 pop esi
    return Ret(c);  // 006A2F86 ret
}

// BroLvl_omaheach_Call178280_Args_179230_Free_6A4710 (006A4710): calls Call178280_Args_179230, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_prologue_Call178280_Args_179230_Free, 0x00430B00, of PROLOGUE)
void BroLvl_omaheach_Call178280_Args_179230_Free_6A4710(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006A4710 push 0xFFFFFFFF
    Push(c, 0x35CAD8u);  // 006A4712 push 0x35CAD8
    c.eax = R32(c.fs_base);  // 006A4717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A471D push eax
    W32(c.fs_base, c.esp);  // 006A471E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006A4725 push ecx
    c.edx = R32(c.esp + 0x30u);  // 006A4726 mov edx, [esp+0x30]
    Push(c, c.ecx);  // 006A472A push ecx
    c.ecx = R32(c.esp + 0x38u);  // 006A472B mov ecx, [esp+0x38]
    c.eax = c.esp;  // 006A472F mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 006A4731 mov [esp+0x04], esp
    Push(c, c.edx);  // 006A4735 push edx
    W32(c.eax, c.ecx);  // 006A4736 mov [eax], ecx
    c.eax = R32(c.esp + 0x34u);  // 006A4738 mov eax, [esp+0x34]
    Push(c, c.eax);  // 006A473C push eax
    Push(c, c.ecx);  // 006A473D push ecx
    c.edx = c.esp + 0x38u;  // 006A473E lea edx, [esp+0x38]
    c.ecx = c.esp;  // 006A4742 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 006A4744 mov [esp+0x44], esp
    Push(c, c.edx);  // 006A4748 push edx
    W32(c.esp + 0x20u, 0x1u);  // 006A4749 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x006A4756);  // 006A4751 call 0x0011D5E0
    c.eax = R32(c.esp + 0x34u);  // 006A4756 mov eax, [esp+0x34]
    Push(c, c.eax);  // 006A475A push eax
    c.ecx = c.esp + 0x2Cu;  // 006A475B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006A475F push ecx
    c.edx = c.esp + 0x2Cu;  // 006A4760 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006A4764 push edx
    CallAt(c, 0x00179230, 0x006A476A);  // 006A4765 call 0x00179230
    c.eax = R32(c.esp + 0x34u);  // 006A476A mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 006A476E add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 006A4773 mov byte ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006A4778 jz 0x006A4783
        Push(c, c.eax);  // 006A477A push eax
        CallAt(c, 0x002F5E10, 0x006A4780);  // 006A477B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A4780 add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 006A4783 lea ecx, [esp+0x28]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006A4787 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A4794);  // 006A478F call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006A4794 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006A4798 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006A479F add esp, 0x10
    return Ret(c);  // 006A47A2 ret
}

// BroLvl_omaheach_Call_6A4940 (006A4940): calls 0x6A4850 (the same code as BroLvl_gela_Call, 0x005DBD90, of GELA)
void BroLvl_omaheach_Call_6A4940(X86Context& c) {
    Push(c, c.ecx);  // 006A4940 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 006A4941 movss xmm0, dword ptr [0x00922EAC]
    c.eax = 0u;  // 006A4949 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006A494B mov al, byte ptr [0x00922ED0]
    W32(c.esp, c.xmm[0].u[0]);  // 006A4950 movss [esp], xmm0
    c.ecx = R32(c.esp);  // 006A4955 mov ecx, [esp]
    Push(c, c.eax);  // 006A4958 push eax
    Push(c, c.ecx);  // 006A4959 push ecx
    Push(c, c.ecx);  // 006A495A push ecx
    c.eax = c.esp;  // 006A495B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006A495D mov [esp+0x0C], esp
    W32(c.eax, 0x0u);  // 006A4961 mov dword ptr [eax], 0x00
    c.eax = 0u;  // 006A4967 xor eax, eax
    Push(c, c.eax);  // 006A4969 push eax
    Push(c, c.ecx);  // 006A496A push ecx
    c.ecx = c.esp;  // 006A496B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006A496D mov [esp+0x14], esp
    Push(c, c.eax);  // 006A4971 push eax
    CallAt(c, 0x0011D5D0, 0x006A4977);  // 006A4972 call 0x0011D5D0
    c.edx = R32(c.esp + 0x24u);  // 006A4977 mov edx, [esp+0x24]
    Push(c, c.edx);  // 006A497B push edx
    c.edx = R32(c.esp + 0x20u);  // 006A497C mov edx, [esp+0x20]
    Push(c, c.ecx);  // 006A4980 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006A4981 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 006A4985 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006A4987 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 006A498B push ecx
    W32(c.eax, c.ecx);  // 006A498C mov [eax], ecx
    c.eax = c.esp;  // 006A498E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006A4990 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 006A4994 mov [eax], edx
    CallAt(c, 0x006A4850, 0x006A499B);  // 006A4996 call 0x006A4850
    c.esp = c.esp + 0x24u;  // 006A499B add esp, 0x24
    return Ret(c);  // 006A499E ret
}

// BroLvl_omaheach_Call178280_Args_179230_Free_6A8CB0 (006A8CB0): calls Call178280_Args_179230, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_prologue_Call178280_Args_179230_Free, 0x00430B00, of PROLOGUE)
void BroLvl_omaheach_Call178280_Args_179230_Free_6A8CB0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006A8CB0 push 0xFFFFFFFF
    Push(c, 0x35D072u);  // 006A8CB2 push 0x35D072
    c.eax = R32(c.fs_base);  // 006A8CB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A8CBD push eax
    W32(c.fs_base, c.esp);  // 006A8CBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006A8CC5 push ecx
    c.edx = R32(c.esp + 0x30u);  // 006A8CC6 mov edx, [esp+0x30]
    Push(c, c.ecx);  // 006A8CCA push ecx
    c.ecx = R32(c.esp + 0x38u);  // 006A8CCB mov ecx, [esp+0x38]
    c.eax = c.esp;  // 006A8CCF mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 006A8CD1 mov [esp+0x04], esp
    Push(c, c.edx);  // 006A8CD5 push edx
    W32(c.eax, c.ecx);  // 006A8CD6 mov [eax], ecx
    c.eax = R32(c.esp + 0x34u);  // 006A8CD8 mov eax, [esp+0x34]
    Push(c, c.eax);  // 006A8CDC push eax
    Push(c, c.ecx);  // 006A8CDD push ecx
    c.edx = c.esp + 0x38u;  // 006A8CDE lea edx, [esp+0x38]
    c.ecx = c.esp;  // 006A8CE2 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 006A8CE4 mov [esp+0x44], esp
    Push(c, c.edx);  // 006A8CE8 push edx
    W32(c.esp + 0x20u, 0x1u);  // 006A8CE9 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x006A8CF6);  // 006A8CF1 call 0x0011D5E0
    c.eax = R32(c.esp + 0x34u);  // 006A8CF6 mov eax, [esp+0x34]
    Push(c, c.eax);  // 006A8CFA push eax
    c.ecx = c.esp + 0x2Cu;  // 006A8CFB lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006A8CFF push ecx
    c.edx = c.esp + 0x2Cu;  // 006A8D00 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006A8D04 push edx
    CallAt(c, 0x00179230, 0x006A8D0A);  // 006A8D05 call 0x00179230
    c.eax = R32(c.esp + 0x34u);  // 006A8D0A mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 006A8D0E add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 006A8D13 mov byte ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006A8D18 jz 0x006A8D23
        Push(c, c.eax);  // 006A8D1A push eax
        CallAt(c, 0x002F5E10, 0x006A8D20);  // 006A8D1B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A8D20 add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 006A8D23 lea ecx, [esp+0x28]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006A8D27 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A8D34);  // 006A8D2F call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006A8D34 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006A8D38 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006A8D3F add esp, 0x10
    return Ret(c);  // 006A8D42 ret
}

// BroLvl_omaheach_Call_6B49F0 (006B49F0): calls 0x6AFD90 (the same code as BroLvl_gela_Call, 0x005DBD90, of GELA)
void BroLvl_omaheach_Call_6B49F0(X86Context& c) {
    Push(c, c.ecx);  // 006B49F0 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 006B49F1 movss xmm0, dword ptr [0x00922EAC]
    c.eax = 0u;  // 006B49F9 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006B49FB mov al, byte ptr [0x00922ED0]
    W32(c.esp, c.xmm[0].u[0]);  // 006B4A00 movss [esp], xmm0
    c.ecx = R32(c.esp);  // 006B4A05 mov ecx, [esp]
    Push(c, c.eax);  // 006B4A08 push eax
    Push(c, c.ecx);  // 006B4A09 push ecx
    Push(c, c.ecx);  // 006B4A0A push ecx
    c.eax = c.esp;  // 006B4A0B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006B4A0D mov [esp+0x0C], esp
    W32(c.eax, 0x0u);  // 006B4A11 mov dword ptr [eax], 0x00
    c.eax = 0u;  // 006B4A17 xor eax, eax
    Push(c, c.eax);  // 006B4A19 push eax
    Push(c, c.ecx);  // 006B4A1A push ecx
    c.ecx = c.esp;  // 006B4A1B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006B4A1D mov [esp+0x14], esp
    Push(c, c.eax);  // 006B4A21 push eax
    CallAt(c, 0x0011D5D0, 0x006B4A27);  // 006B4A22 call 0x0011D5D0
    c.edx = R32(c.esp + 0x24u);  // 006B4A27 mov edx, [esp+0x24]
    Push(c, c.edx);  // 006B4A2B push edx
    c.edx = R32(c.esp + 0x20u);  // 006B4A2C mov edx, [esp+0x20]
    Push(c, c.ecx);  // 006B4A30 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006B4A31 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 006B4A35 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B4A37 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 006B4A3B push ecx
    W32(c.eax, c.ecx);  // 006B4A3C mov [eax], ecx
    c.eax = c.esp;  // 006B4A3E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B4A40 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 006B4A44 mov [eax], edx
    CallAt(c, 0x006AFD90, 0x006B4A4B);  // 006B4A46 call 0x006AFD90
    c.esp = c.esp + 0x24u;  // 006B4A4B add esp, 0x24
    return Ret(c);  // 006B4A4E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00695160) { decomp::BroLvl_omaheach_EndOnString_PlaySound_death(ctx); }
DECOMP_FUNC(00695BF0) { decomp::BroLvl_omaheach_GetEntArray_ScrWait_NotifyName_basement_finish(ctx); }
DECOMP_FUNC(006977C6) { decomp::BroLvl_omaheach_GetEntArray_WaitTill_trigger_building_5(ctx); }
DECOMP_FUNC(00698160) { decomp::BroLvl_omaheach_EndOn_GetFloat_82c_finished_spawning(ctx); }
DECOMP_FUNC(006987D0) { decomp::BroLvl_omaheach_ForceSpawn_ScrWait_NotifyName_finished_spawning(ctx); }
DECOMP_FUNC(00698DB0) { decomp::BroLvl_omaheach_EndOn_Wait_OMA_E07L04h_HAW_Foxonme(ctx); }
DECOMP_FUNC(006A2F20) { decomp::BroLvl_omaheach_ForceSpawn_SetInt_7e8_death(ctx); }
DECOMP_FUNC(006A4710) { decomp::BroLvl_omaheach_Call178280_Args_179230_Free_6A4710(ctx); }
DECOMP_FUNC(006A4940) { decomp::BroLvl_omaheach_Call_6A4940(ctx); }
DECOMP_FUNC(006A8CB0) { decomp::BroLvl_omaheach_Call178280_Args_179230_Free_6A8CB0(ctx); }
DECOMP_FUNC(006B49F0) { decomp::BroLvl_omaheach_Call_6B49F0(ctx); }
