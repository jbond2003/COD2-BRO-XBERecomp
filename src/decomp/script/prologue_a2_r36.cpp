// script / PROLOGUE mission section, agent 2 round 36: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_prologue_EndOn_GetOrigin (0041D160): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin (3 times), the script interface's GScr_Vehicle_SetSpeed, Scr_Wait, the script interface's GScr_Vehicle_SetSpeedMode2
void BroLvl_prologue_EndOn_GetOrigin(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(0x921CBCu);  // 0041D160 mov eax, [0x00921CBC]
    c.esp = c.esp - 0x50u;  // 0041D165 sub esp, 0x50
    ua = c.eax;
    Push(c, c.esi);  // 0041D16A push esi
    if (ua != 0) {  // 0041D16B jz 0x0041D172
        c.eax = c.eax + 0x4u;  // 0041D16D add eax, 0x04
        goto loc_0041D174;  // 0041D170 jmp 0x0041D174
    }
    c.eax = 0u;  // 0041D172 xor eax, eax
loc_0041D174:
    c.eax = R32(c.eax);  // 0041D174 mov eax, [eax]
    Push(c, 0x429E0D55u);  // 0041D176 push 0x429E0D55
    Push(c, c.eax);  // 0041D17B push eax
    CallAt(c, R32(0x922188u), 0x0041D182);  // 0041D17C call [0x00922188]
    c.esi = R32(c.esp + 0x60u);  // 0041D182 mov esi, [esp+0x60]
    c.esp = c.esp + 0x8u;  // 0041D186 add esp, 0x08
    c.esp = c.esp;  // 0041D189 lea esp, [esp]
loc_0041D190:
    c.eax = R32(0x921CD0u);  // 0041D190 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 0041D195 push eax
    c.ecx = c.esp + 0x34u;  // 0041D196 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0041D19A push ecx
    CallAt(c, R32(0x922B20u), 0x0041D1A1);  // 0041D19B call [0x00922B20]
    c.edx = R32(c.eax);  // 0041D1A1 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0041D1A3 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x7F4EA0u));  // 0041D1A6 movss xmm0, dword ptr [0x007F4EA0]
    W32(c.esp + 0x14u, c.edx);  // 0041D1AE mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 0041D1B2 mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0041D1B5 add esp, 0x08
    W32(c.esp + 0x10u, c.ecx);  // 0041D1B8 mov [esp+0x10], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x10u);
    W32(c.esp + 0x14u, c.edx);  // 0041D1C1 mov [esp+0x14], edx
    if (fa > fb) goto loc_0041D257;  // 0041D1C5 jnbe 0x0041D257
    c.eax = c.esp + 0x3Cu;  // 0041D1CB lea eax, [esp+0x3C]
    Push(c, c.esi);  // 0041D1CF push esi
    Push(c, c.eax);  // 0041D1D0 push eax
    CallAt(c, R32(0x922B20u), 0x0041D1D7);  // 0041D1D1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0041D1D7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0041D1D9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0041D1DC mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 0041D1DF mov [esp+0x20], ecx
    c.ecx = R32(0x921CD0u);  // 0041D1E3 mov ecx, [0x00921CD0]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0041D1E9 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECF4u));  // 0041D1EF addss xmm0, [0x0083ECF4]
    W32(c.esp + 0x24u, c.edx);  // 0041D1F7 mov [esp+0x24], edx
    Push(c, c.ecx);  // 0041D1FB push ecx
    c.edx = c.esp + 0x54u;  // 0041D1FC lea edx, [esp+0x54]
    Push(c, c.edx);  // 0041D200 push edx
    W32(c.esp + 0x30u, c.eax);  // 0041D201 mov [esp+0x30], eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0041D205 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922B20u), 0x0041D211);  // 0041D20B call [0x00922B20]
    c.ecx = R32(c.eax);  // 0041D211 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0041D213 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0041D216 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 0041D219 mov [esp+0x34], ecx
    c.ecx = R32(c.esp + 0x14u);  // 0041D21D mov ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.ecx);  // 0041D221 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0041D225 movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0x10u;  // 0041D22B add esp, 0x10
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x24u);
    W32(c.esp + 0x28u, c.edx);  // 0041D233 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0041D237 mov [esp+0x2C], eax
    if (fa > fb) {  // 0041D23B jbe 0x0041D244
        c.eax = 0x1u;  // 0041D23D mov eax, 0x01
        goto loc_0041D246;  // 0041D242 jmp 0x0041D246
    }
    c.eax = 0u;  // 0041D244 xor eax, eax
loc_0041D246:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0041D246 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0041D251 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0041D277;  // 0041D255 jp 0x0041D277
loc_0041D257:
    Push(c, 0x40A00000u);  // 0041D257 push 0x40A00000
    Push(c, 0x0u);  // 0041D25C push 0x00
    Push(c, c.esi);  // 0041D25E push esi
    CallAt(c, R32(0x922890u), 0x0041D265);  // 0041D25F call [0x00922890]
    Push(c, 0x3E800000u);  // 0041D265 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0041D26F);  // 0041D26A call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 0041D26F add esp, 0x10
    goto loc_0041D190;  // 0041D272 jmp 0x0041D190
loc_0041D277:
    Push(c, 0x40A00000u);  // 0041D277 push 0x40A00000
    Push(c, c.esi);  // 0041D27C push esi
    CallAt(c, R32(0x922894u), 0x0041D283);  // 0041D27D call [0x00922894]
    c.esp = c.esp + 0x8u;  // 0041D283 add esp, 0x08
    c.esi = Pop(c);  // 0041D286 pop esi
    c.esp = c.esp + 0x50u;  // 0041D287 add esp, 0x50
    return Ret(c);  // 0041D28A ret
}

// BroLvl_prologue_GameApi_SetFloat34AndBump_WaitOnObject_ARPL_StukaBy_New_1 (0041D760): calls the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, BroLvl_prologue_SpawnVehicleDrone ("ARPL_StukaBy_New_1", "event3_stuka_canal_path1"); sets to 1 the byte +0x04 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_GameApi_SetFloat34AndBump_WaitOnObject_ARPL_StukaBy_New_1(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0041D760 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0041D766 push 0xFFFFFFFF
    Push(c, 0x33B296u);  // 0041D768 push 0x33B296
    Push(c, c.eax);  // 0041D76D push eax
    c.eax = R32(0x921CBCu);  // 0041D76E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 0041D773 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x864u);  // 0041D77A mov eax, [eax+0x864]
    c.esp = c.esp - 0xCu;  // 0041D780 sub esp, 0x0C
    Push(c, c.esi);  // 0041D783 push esi
    Push(c, 0x0u);  // 0041D784 push 0x00
    Push(c, c.eax);  // 0041D786 push eax
    CallAt(c, R32(0x9224A4u), 0x0041D78D);  // 0041D787 call [0x009224A4]
    c.ecx = R32(0x921CBCu);  // 0041D78D mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x864u);  // 0041D793 mov edx, [ecx+0x864]
    Push(c, c.edx);  // 0041D799 push edx
    CallAt(c, 0x0011E780, 0x0041D79F);  // 0041D79A call 0x0011E780
    c.eax = R32(0x921CBCu);  // 0041D79F mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 0041D7A4 add esp, 0x0C
    if (c.eax != 0) {  // 0041D7A9 jz 0x0041D7B0
        c.esi = c.eax + 0x4u;  // 0041D7AB lea esi, [eax+0x04]
        goto loc_0041D7B2;  // 0041D7AE jmp 0x0041D7B2
    }
    c.esi = 0u;  // 0041D7B0 xor esi, esi
loc_0041D7B2:
    LoadSS(c, 0, R32(0x83EBF8u));  // 0041D7B2 movss xmm0, dword ptr [0x0083EBF8]
    W8(c.esp + 0x4u, uint8_t(0x1u));  // 0041D7BA mov byte ptr [esp+0x04], 0x01
    c.eax = R32(c.esp + 0x4u);  // 0041D7BF mov eax, [esp+0x04]
    Push(c, c.eax);  // 0041D7C3 push eax
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 0041D7C4 mov byte ptr [esp+0x08], 0x00
    c.ecx = R32(c.esp + 0x8u);  // 0041D7C9 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0041D7CD push ecx
    Push(c, c.ecx);  // 0041D7CE push ecx
    W32(c.esp + 0x10u, c.esp);  // 0041D7CF mov [esp+0x10], esp
    c.eax = c.esp;  // 0041D7D3 mov eax, esp
    Push(c, c.ecx);  // 0041D7D5 push ecx
    c.ecx = c.esp;  // 0041D7D6 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0041D7D8 mov [esp+0x14], esp
    Push(c, 0x7F4ED4u);  // 0041D7DC push 0x7F4ED4
    W32(c.eax, c.xmm[0].u[0]);  // 0041D7E1 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0041D7EA);  // 0041D7E5 call 0x0011EB50
    Push(c, c.ecx);  // 0041D7EA push ecx
    c.eax = c.esp;  // 0041D7EB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0041D7ED mov [esp+0x1C], esp
    W32(c.eax, 0x2710u);  // 0041D7F1 mov dword ptr [eax], 0x2710
    c.edx = R32(0x922EA4u);  // 0041D7F7 mov edx, [0x00922EA4]
    Push(c, c.edx);  // 0041D7FD push edx
    Push(c, c.ecx);  // 0041D7FE push ecx
    c.ecx = c.esp;  // 0041D7FF mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0041D801 mov [esp+0x24], esp
    Push(c, 0x7F4EB8u);  // 0041D805 push 0x7F4EB8
    W32(c.esp + 0x38u, 0x0u);  // 0041D80A mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011EB50, 0x0041D817);  // 0041D812 call 0x0011EB50
    c.eax = 0x229C91ACu;  // 0041D817 mov eax, 0x229C91AC
    Push(c, c.eax);  // 0041D81C push eax
    Push(c, c.ecx);  // 0041D81D push ecx
    c.ecx = R32(c.esi);  // 0041D81E mov ecx, [esi]
    c.eax = c.esp;  // 0041D820 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0041D822 lea edx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.esp);  // 0041D826 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0041D82A push edx
    W32(c.eax, c.ecx);  // 0041D82B mov [eax], ecx
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0041D82D mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0044E120, 0x0041D83A);  // 0041D835 call 0x0044E120
    c.ecx = R32(c.esp + 0x38u);  // 0041D83A mov ecx, [esp+0x38]
    c.esp = c.esp + 0x28u;  // 0041D83E add esp, 0x28
    W32(c.fs_base, c.ecx);  // 0041D841 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041D848 pop esi
    c.esp = c.esp + 0x18u;  // 0041D849 add esp, 0x18
    return Ret(c);  // 0041D84C ret
}

// BroLvl_prologue_GetTagOrigin_GetTagAngles (0041DF30): calls the script interface's GScr_GetTagOrigin, the script interface's GScr_GetTagAngles, the script interface's ScrSentient_GetFloat_18, the script interface's ScrSentient_SetFloat_18, the script interface's Actor_SetAllowedStances, the script interface's GScr_SetGoalPos, Scr_WaitTill, the script interface's ScrSentient_SetFloat_18; in an SEH frame, its script strings released
void BroLvl_prologue_GetTagOrigin_GetTagAngles(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041DF30 push 0xFFFFFFFF
    Push(c, 0x33B332u);  // 0041DF32 push 0x33B332
    c.eax = R32(c.fs_base);  // 0041DF37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041DF3D push eax
    W32(c.fs_base, c.esp);  // 0041DF3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0041DF45 sub esp, 0x1C
    Push(c, c.esi);  // 0041DF48 push esi
    LoadSS(c, 0, R32(0x922EB8u));  // 0041DF49 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x34u);  // 0041DF51 mov esi, [esp+0x34]
    c.eax = c.esp + 0x38u;  // 0041DF55 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0041DF59 push eax
    c.ecx = c.esp + 0xCu;  // 0041DF5A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0041DF5E push ecx
    Push(c, c.esi);  // 0041DF5F push esi
    W32(c.esp + 0x34u, 0x0u);  // 0041DF60 mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0041DF68 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0041DF6E movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041DF74 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0041DF80);  // 0041DF7A call [0x0092261C]
    c.edx = R32(c.esp + 0x14u);  // 0041DF80 mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0041DF84 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0041DF88 mov ecx, [esp+0x1C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0041DF8C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x20u, c.edx);  // 0041DF94 mov [esp+0x20], edx
    c.edx = c.esp + 0x44u;  // 0041DF98 lea edx, [esp+0x44]
    W32(c.esp + 0x24u, c.eax);  // 0041DF9C mov [esp+0x24], eax
    Push(c, c.edx);  // 0041DFA0 push edx
    c.eax = c.esp + 0x18u;  // 0041DFA1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0041DFA5 push eax
    Push(c, c.esi);  // 0041DFA6 push esi
    W32(c.esp + 0x34u, c.ecx);  // 0041DFA7 mov [esp+0x34], ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0041DFAB movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041DFB1 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0041DFB7 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922620u), 0x0041DFC3);  // 0041DFBD call [0x00922620]
    c.esi = R32(c.esp + 0x48u);  // 0041DFC3 mov esi, [esp+0x48]
    Push(c, c.esi);  // 0041DFC7 push esi
    CallAt(c, R32(0x922DF0u), 0x0041DFCE);  // 0041DFC8 call [0x00922DF0]
    FstpF(c, c.esp + 0x4Cu);  // 0041DFCE fstp [esp+0x4C]
    Push(c, 0x42800000u);  // 0041DFD2 push 0x42800000
    Push(c, c.esi);  // 0041DFD7 push esi
    CallAt(c, R32(0x922DF4u), 0x0041DFDE);  // 0041DFD8 call [0x00922DF4]
    Push(c, 0xC1165808u);  // 0041DFDE push 0xC1165808
    Push(c, 0xC1165808u);  // 0041DFE3 push 0xC1165808
    Push(c, 0xC1165808u);  // 0041DFE8 push 0xC1165808
    Push(c, c.esi);  // 0041DFED push esi
    CallAt(c, R32(0x922710u), 0x0041DFF4);  // 0041DFEE call [0x00922710]
    c.ecx = c.esp + 0x48u;  // 0041DFF4 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0041DFF8 push ecx
    Push(c, c.esi);  // 0041DFF9 push esi
    CallAt(c, R32(0x922684u), 0x0041E000);  // 0041DFFA call [0x00922684]
    c.esp = c.esp + 0x3Cu;  // 0041E000 add esp, 0x3C
    c.eax = 0x32304Cu;  // 0041E003 mov eax, 0x32304C
    Push(c, c.eax);  // 0041E008 push eax
    Push(c, c.ecx);  // 0041E009 push ecx
    c.eax = c.esp;  // 0041E00A mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0041E00C mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0041E010 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0041E017);  // 0041E012 call 0x0011E570
    c.edx = R32(c.esp + 0x38u);  // 0041E017 mov edx, [esp+0x38]
    Push(c, c.edx);  // 0041E01B push edx
    Push(c, c.esi);  // 0041E01C push esi
    CallAt(c, R32(0x922DF4u), 0x0041E023);  // 0041E01D call [0x00922DF4]
    c.eax = R32(0x921CBCu);  // 0041E023 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x870u);  // 0041E028 mov ecx, [eax+0x870]
    c.esp = c.esp + 0x10u;  // 0041E02E add esp, 0x10
    c.ecx = c.ecx + 1u;  // 0041E031 inc ecx
    W32(c.eax + 0x870u, c.ecx);  // 0041E032 mov [eax+0x870], ecx
    c.ecx = c.esp + 0x38u;  // 0041E038 lea ecx, [esp+0x38]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0041E03C mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041E049);  // 0041E044 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0041E049 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 0041E04D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041E054 pop esi
    c.esp = c.esp + 0x28u;  // 0041E055 add esp, 0x28
    return Ret(c);  // 0041E058 ret
}

// BroLvl_prologue_GetCurrentZoneId_ScrHudElem_Set_04_black (00420D00): calls the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_SetFloat_6c, the script interface's GScr_HudSetShader ("black"), the script interface's ScrHudElem_SetAlpha, the script interface's GScr_HudFadeOverTime, the script interface's ScrHudElem_SetAlpha, Scr_Wait, the script interface's GScr_HudFadeOverTime, the script interface's ScrHudElem_SetAlpha, Scr_Wait, the script interface's GScr_HudDestroy; in an SEH frame, its script strings released
void BroLvl_prologue_GetCurrentZoneId_ScrHudElem_Set_04_black(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00420D00 push 0xFFFFFFFF
    Push(c, 0x33B5B6u);  // 00420D02 push 0x33B5B6
    c.eax = R32(c.fs_base);  // 00420D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00420D0D push eax
    W32(c.fs_base, c.esp);  // 00420D0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00420D15 sub esp, 0x0C
    c.eax = c.esp + 0x8u;  // 00420D18 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00420D1C push eax
    CallAt(c, R32(0x92248Cu), 0x00420D23);  // 00420D1D call [0x0092248C]
    c.eax = R32(c.eax);  // 00420D23 mov eax, [eax]
    Push(c, 0xAu);  // 00420D25 push 0x0A
    Push(c, c.eax);  // 00420D27 push eax
    W32(c.esp + 0xCu, c.eax);  // 00420D28 mov [esp+0x0C], eax
    CallAt(c, R32(0x922A48u), 0x00420D32);  // 00420D2C call [0x00922A48]
    c.ecx = R32(c.esp + 0xCu);  // 00420D32 mov ecx, [esp+0x0C]
    Push(c, 0x1B8u);  // 00420D36 push 0x1B8
    Push(c, c.ecx);  // 00420D3B push ecx
    CallAt(c, R32(0x922A50u), 0x00420D42);  // 00420D3C call [0x00922A50]
    c.edx = R32(c.esp + 0x14u);  // 00420D42 mov edx, [esp+0x14]
    Push(c, 0x0u);  // 00420D46 push 0x00
    Push(c, c.edx);  // 00420D48 push edx
    CallAt(c, R32(0x922A68u), 0x00420D4F);  // 00420D49 call [0x00922A68]
    c.esp = c.esp + 0x1Cu;  // 00420D4F add esp, 0x1C
    Push(c, 0x7F51F8u);  // 00420D52 push 0x7F51F8
    c.ecx = c.esp + 0x8u;  // 00420D57 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00420D60);  // 00420D5B call 0x0011EB50
    Push(c, 0xAu);  // 00420D60 push 0x0A
    Push(c, 0xAu);  // 00420D62 push 0x0A
    c.eax = c.esp + 0xCu;  // 00420D64 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00420D68 push eax
    c.ecx = c.esp + 0xCu;  // 00420D69 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00420D6D push ecx
    W32(c.esp + 0x24u, 0x0u);  // 00420D6E mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9228ECu), 0x00420D7C);  // 00420D76 call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 00420D7C add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00420D7F lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00420D83 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00420D90);  // 00420D8B call 0x0011D640
    c.edx = R32(c.esp);  // 00420D90 mov edx, [esp]
    Push(c, 0x0u);  // 00420D93 push 0x00
    Push(c, c.edx);  // 00420D95 push edx
    CallAt(c, R32(0x922A78u), 0x00420D9C);  // 00420D96 call [0x00922A78]
    c.eax = c.esp + 0x8u;  // 00420D9C lea eax, [esp+0x08]
    Push(c, 0x3DCCCCCDu);  // 00420DA0 push 0x3DCCCCCD
    Push(c, c.eax);  // 00420DA5 push eax
    CallAt(c, R32(0x92290Cu), 0x00420DAC);  // 00420DA6 call [0x0092290C]
    c.ecx = R32(c.esp + 0x10u);  // 00420DAC mov ecx, [esp+0x10]
    Push(c, 0x32u);  // 00420DB0 push 0x32
    Push(c, c.ecx);  // 00420DB2 push ecx
    CallAt(c, R32(0x922A78u), 0x00420DB9);  // 00420DB3 call [0x00922A78]
    Push(c, 0x3E4CCCCDu);  // 00420DB9 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00420DC3);  // 00420DBE call 0x0011E4F0
    c.edx = c.esp + 0x1Cu;  // 00420DC3 lea edx, [esp+0x1C]
    Push(c, 0x3DCCCCCDu);  // 00420DC7 push 0x3DCCCCCD
    Push(c, c.edx);  // 00420DCC push edx
    CallAt(c, R32(0x92290Cu), 0x00420DD3);  // 00420DCD call [0x0092290C]
    c.eax = R32(c.esp + 0x24u);  // 00420DD3 mov eax, [esp+0x24]
    Push(c, 0x0u);  // 00420DD7 push 0x00
    Push(c, c.eax);  // 00420DD9 push eax
    CallAt(c, R32(0x922A78u), 0x00420DE0);  // 00420DDA call [0x00922A78]
    Push(c, 0x3E4CCCCDu);  // 00420DE0 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00420DEA);  // 00420DE5 call 0x0011E4F0
    c.ecx = c.esp + 0x30u;  // 00420DEA lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00420DEE push ecx
    CallAt(c, R32(0x92291Cu), 0x00420DF5);  // 00420DEF call [0x0092291C]
    c.ecx = R32(c.esp + 0x40u);  // 00420DF5 mov ecx, [esp+0x40]
    W32(c.fs_base, c.ecx);  // 00420DF9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x4Cu;  // 00420E00 add esp, 0x4C
    return Ret(c);  // 00420E03 ret
}

// BroLvl_prologue_EndOn_GetAngles_deathplant (00421050): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetAngles ("deathplant"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScripted, Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_prologue_EndOn_GetAngles_deathplant(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00421050 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00421056 push 0xFFFFFFFF
    Push(c, 0x33B5C8u);  // 00421058 push 0x33B5C8
    Push(c, c.eax);  // 0042105D push eax
    W32(c.fs_base, c.esp);  // 0042105E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00421065 sub esp, 0x30
    Push(c, c.esi);  // 00421068 push esi
    c.esi = R32(c.esp + 0x44u);  // 00421069 mov esi, [esp+0x44]
    Push(c, c.edi);  // 0042106D push edi
    Push(c, 0x6730AE8u);  // 0042106E push 0x6730AE8
    Push(c, c.esi);  // 00421073 push esi
    CallAt(c, R32(0x922188u), 0x0042107A);  // 00421074 call [0x00922188]
    c.eax = R32(c.esp + 0x54u);  // 0042107A mov eax, [esp+0x54]
    c.esp = c.esp + 0x8u;  // 0042107E add esp, 0x08
    if (c.eax == 0x3798B4u) {  // 00421086 jnz 0x00421090
        c.edi = R32(0x8C5A7Cu);  // 00421088 mov edi, [0x008C5A7C]
        goto loc_004210BF;  // 0042108E jmp 0x004210BF
    }
    if (c.eax == 0x7151174u) {  // 00421095 jnz 0x0042109F
        c.edi = R32(0x8C5A88u);  // 00421097 mov edi, [0x008C5A88]
        goto loc_004210BF;  // 0042109D jmp 0x004210BF
    }
    if (c.eax == 0x591A0A3Du) {  // 004210A4 jnz 0x004210AE
        c.edi = R32(0x8C5A70u);  // 004210A6 mov edi, [0x008C5A70]
        goto loc_004210BF;  // 004210AC jmp 0x004210BF
    }
    if (c.eax != 0x808A092Cu) goto loc_00421160;  // 004210B3 jnz 0x00421160
    c.edi = R32(0x8C5A64u);  // 004210B9 mov edi, [0x008C5A64]
loc_004210BF:
    Push(c, 0x83AE54u);  // 004210BF push 0x83AE54
    c.ecx = c.esp + 0x4Cu;  // 004210C4 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x004210CD);  // 004210C8 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 004210CD lea eax, [esp+0x20]
    Push(c, c.esi);  // 004210D1 push esi
    Push(c, c.eax);  // 004210D2 push eax
    W32(c.esp + 0x48u, 0x0u);  // 004210D3 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922BA0u), 0x004210E1);  // 004210DB call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004210E1 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 004210E3 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 004210E7 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 004210EA mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 004210EE mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 004210F1 lea ecx, [esp+0x34]
    Push(c, c.esi);  // 004210F5 push esi
    Push(c, c.ecx);  // 004210F6 push ecx
    W32(c.esp + 0x20u, c.eax);  // 004210F7 mov [esp+0x20], eax
    CallAt(c, R32(0x922B20u), 0x00421101);  // 004210FB call [0x00922B20]
    c.edx = R32(c.eax);  // 00421101 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 00421103 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 00421107 mov ecx, [eax+0x04]
    Push(c, 0x1u);  // 0042110A push 0x01
    Push(c, 0x0u);  // 0042110C push 0x00
    W32(c.esp + 0x30u, c.ecx);  // 0042110E mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 00421112 mov edx, [eax+0x08]
    c.eax = c.esp + 0x60u;  // 00421115 lea eax, [esp+0x60]
    Push(c, c.eax);  // 00421119 push eax
    Push(c, c.edi);  // 0042111A push edi
    c.ecx = c.esp + 0x28u;  // 0042111B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0042111F push ecx
    W32(c.esp + 0x40u, c.edx);  // 00421120 mov [esp+0x40], edx
    c.edx = c.esp + 0x38u;  // 00421124 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00421128 push edx
    Push(c, 0x6DCDDDF6u);  // 00421129 push 0x6DCDDDF6
    Push(c, c.esi);  // 0042112E push esi
    CallAt(c, R32(0x9224C4u), 0x00421135);  // 0042112F call [0x009224C4]
    c.esp = c.esp + 0x30u;  // 00421135 add esp, 0x30
    c.ecx = c.esp + 0x48u;  // 00421138 lea ecx, [esp+0x48]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0042113C mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00421149);  // 00421144 call 0x0011D640
    c.eax = 0x6DCDDDF6u;  // 00421149 mov eax, 0x6DCDDDF6
    Push(c, c.eax);  // 0042114E push eax
    Push(c, c.ecx);  // 0042114F push ecx
    c.eax = c.esp;  // 00421150 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00421152 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 00421156 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0042115D);  // 00421158 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0042115D add esp, 0x08
loc_00421160:
    c.ecx = R32(c.esp + 0x38u);  // 00421160 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 00421164 pop edi
    W32(c.fs_base, c.ecx);  // 00421165 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0042116C pop esi
    c.esp = c.esp + 0x3Cu;  // 0042116D add esp, 0x3C
    return Ret(c);  // 00421170 ret
}

// BroLvl_prologue_GetOrigin_DistanceSquared (00421BD9): calls the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, the script interface's GScr_DoDamage, the script interface's Scr_RandomFloat, Scr_Wait
void BroLvl_prologue_GetOrigin_DistanceSquared(X86Context& c) {
    c.esp = c.esp;  // 00421BD9 lea esp, [esp]
loc_00421BE0:
    c.eax = R32(0x921CD0u);  // 00421BE0 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00421BE5 push eax
    c.ecx = c.esp + 0x1Cu;  // 00421BE6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00421BEA push ecx
    CallAt(c, R32(0x922B20u), 0x00421BF1);  // 00421BEB call [0x00922B20]
    c.edx = R32(c.eax);  // 00421BF1 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 00421BF3 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 00421BF7 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 00421BFA mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 00421BFE mov edx, [eax+0x08]
    c.eax = c.esp + 0x14u;  // 00421C01 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00421C05 push eax
    c.ecx = c.esp + 0x38u;  // 00421C06 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00421C0A push ecx
    W32(c.esp + 0x24u, c.edx);  // 00421C0B mov [esp+0x24], edx
    CallAt(c, R32(0x92226Cu), 0x00421C15);  // 00421C0F call [0x0092226C]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00421C15 movss xmm0, dword ptr [esp+0x14]
    FstpF(c, c.esp + 0x10u);  // 00421C1B fstp [esp+0x10]
    c.edx = R32(c.esp + 0x10u);  // 00421C1F mov edx, [esp+0x10]
    c.esp = c.esp + 0x10u;  // 00421C23 add esp, 0x10
    W32(c.esp + 0x8u, c.edx);  // 00421C26 mov [esp+0x08], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x8u)) {  // 00421C2F jbe 0x00421C38
        c.eax = 0x1u;  // 00421C31 mov eax, 0x01
        goto loc_00421C3A;  // 00421C36 jmp 0x00421C3A
    }
    c.eax = 0u;  // 00421C38 xor eax, eax
loc_00421C3A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00421C3A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00421C45 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00421C49 jnp 0x00421CA2
        LoadSS(c, 0, R32(c.esp));  // 00421C4B movss xmm0, dword ptr [esp]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x38u);  // 00421C50 divss xmm0, [esp+0x38]
        LoadSS(c, 1, R32(0x83EB20u));  // 00421C56 movss xmm1, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00421C5E subss xmm1, xmm0
        W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 00421C62 movss [esp+0x3C], xmm1
        c.eax = R32(c.esp + 0x3Cu);  // 00421C68 mov eax, [esp+0x3C]
        c.ecx = c.esp + 0x2Cu;  // 00421C6C lea ecx, [esp+0x2C]
        W32(c.esp + 0x8u, c.eax);  // 00421C70 mov [esp+0x08], eax
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 00421C74 movss xmm0, dword ptr [esp+0x08]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC30u));  // 00421C7A mulss xmm0, [0x0083EC30]
        c.eax = R32(0x921CD0u);  // 00421C82 mov eax, [0x00921CD0]
        Push(c, c.ecx);  // 00421C87 push ecx
        Push(c, c.ecx);  // 00421C88 push ecx
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00421C89 cvttss2si edx, xmm0
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 00421C8D cvtsi2ss xmm0, edx
        W32(c.esp, c.xmm[0].u[0]);  // 00421C91 movss [esp], xmm0
        Push(c, c.eax);  // 00421C96 push eax
        CallAt(c, R32(0x922558u), 0x00421C9D);  // 00421C97 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 00421C9D add esp, 0x0C
        goto loc_00421CB0;  // 00421CA0 jmp 0x00421CB0
    }
    LoadSS(c, 0, R32(0x83EB24u));  // 00421CA2 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00421CAA movss [esp+0x3C], xmm0
loc_00421CB0:
    Push(c, 0x3E800000u);  // 00421CB0 push 0x3E800000
    CallAt(c, R32(0x922230u), 0x00421CBB);  // 00421CB5 call [0x00922230]
    c.ecx = R32(c.esp + 0x40u);  // 00421CBB mov ecx, [esp+0x40]
    W32(c.esp + 0xCu, c.ecx);  // 00421CBF mov [esp+0x0C], ecx
    x87_push(c, double(F(c.esp + 0xCu)));  // 00421CC3 fld [esp+0x0C]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00421CC7 fadd st0, st1
    FstpF(c, c.esp);  // 00421CC9 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00421CCC fstp st0
    CallAt(c, 0x0011E4F0, 0x00421CD3);  // 00421CCE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00421CD3 add esp, 0x04
    goto loc_00421BE0;  // 00421CD6 jmp 0x00421BE0
}

// BroLvl_prologue_Wait_HudSetTextByHash (0042FBD0): calls Scr_Wait, the script interface's GScr_HudSetTextByHash; in an SEH frame, its script strings released
void BroLvl_prologue_Wait_HudSetTextByHash(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0042FBD0 push 0xFFFFFFFF
    Push(c, 0x33BFEEu);  // 0042FBD2 push 0x33BFEE
    c.eax = R32(c.fs_base);  // 0042FBD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042FBDD push eax
    W32(c.fs_base, c.esp);  // 0042FBDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0042FBE5 sub esp, 0x0C
    c.eax = 0u;  // 0042FBE8 xor eax, eax
    Push(c, c.esi);  // 0042FBEA push esi
    W32(c.esp + 0x4u, c.eax);  // 0042FBEB mov [esp+0x04], eax
    W32(c.esp + 0x8u, c.eax);  // 0042FBEF mov [esp+0x08], eax
    W32(c.esp + 0xCu, c.eax);  // 0042FBF3 mov [esp+0x0C], eax
    c.ecx = R32(c.esp + 0x28u);  // 0042FBF7 mov ecx, [esp+0x28]
    c.esi = R32(0x922EB4u);  // 0042FBFB mov esi, [0x00922EB4]
    W32(c.esp + 0x28u, c.ecx);  // 0042FC01 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0042FC05 movss xmm0, dword ptr [esp+0x28]
    fa = c.xmm[0].f[0]; fb = F(0x922EACu);
    W32(c.esp + 0x18u, c.eax);  // 0042FC12 mov [esp+0x18], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0042FC16 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0042FC1A jnp 0x0042FC25
        Push(c, c.ecx);  // 0042FC1C push ecx
        CallAt(c, 0x0011E4F0, 0x0042FC22);  // 0042FC1D call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0042FC22 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 0042FC25 mov eax, [esp+0x24]
    if (c.eax == 0x8178D59Au) {  // 0042FC2E jnz 0x0042FC3A
        c.esi = 0x4B5F6FB8u;  // 0042FC30 mov esi, 0x4B5F6FB8
        goto loc_0042FCD5;  // 0042FC35 jmp 0x0042FCD5
    }
    if (c.eax == 0x4ABD5EBu) {  // 0042FC3F jnz 0x0042FC4B
        c.esi = 0xCF3C0FE4u;  // 0042FC41 mov esi, 0xCF3C0FE4
        goto loc_0042FCD5;  // 0042FC46 jmp 0x0042FCD5
    }
    if (c.eax == 0x6E28ADC5u) {  // 0042FC50 jnz 0x0042FC59
        c.esi = 0x4F3C2F2Fu;  // 0042FC52 mov esi, 0x4F3C2F2F
        goto loc_0042FCD5;  // 0042FC57 jmp 0x0042FCD5
    }
    if (c.eax == 0x32AA25u) {  // 0042FC5E jnz 0x0042FC67
        c.esi = 0x28AC42AEu;  // 0042FC60 mov esi, 0x28AC42AE
        goto loc_0042FCD5;  // 0042FC65 jmp 0x0042FCD5
    }
    if (c.eax == 0xC1165808u) {  // 0042FC6C jnz 0x0042FC75
        c.esi = 0xBAB474AAu;  // 0042FC6E mov esi, 0xBAB474AA
        goto loc_0042FCD5;  // 0042FC73 jmp 0x0042FCD5
    }
    if (c.eax == 0x70B89A4u) {  // 0042FC7A jnz 0x0042FC83
        c.esi = 0x14D698C1u;  // 0042FC7C mov esi, 0x14D698C1
        goto loc_0042FCD5;  // 0042FC81 jmp 0x0042FCD5
    }
    if (c.eax == 0x226688FCu) {  // 0042FC88 jnz 0x0042FC91
        c.esi = 0x56231CB3u;  // 0042FC8A mov esi, 0x56231CB3
        goto loc_0042FCD5;  // 0042FC8F jmp 0x0042FCD5
    }
    if (c.eax == 0x1D605B1Eu) {  // 0042FC96 jnz 0x0042FC9F
        c.esi = 0xE713C870u;  // 0042FC98 mov esi, 0xE713C870
        goto loc_0042FCD5;  // 0042FC9D jmp 0x0042FCD5
    }
    if (c.eax == 0x2F6614EBu) {  // 0042FCA4 jnz 0x0042FCAD
        c.esi = 0x153B48D1u;  // 0042FCA6 mov esi, 0x153B48D1
        goto loc_0042FCD5;  // 0042FCAB jmp 0x0042FCD5
    }
    if (c.eax == 0x34D9D0u) {  // 0042FCB2 jnz 0x0042FCBB
        c.esi = 0x28AA315Bu;  // 0042FCB4 mov esi, 0x28AA315B
        goto loc_0042FCD5;  // 0042FCB9 jmp 0x0042FCD5
    }
    if (c.eax == 0xE138A9B4u) {  // 0042FCC0 jnz 0x0042FCC9
        c.esi = 0x9A9A8516u;  // 0042FCC2 mov esi, 0x9A9A8516
        goto loc_0042FCD5;  // 0042FCC7 jmp 0x0042FCD5
    }
    if (c.eax != 0x58763228u) goto loc_0042FCD5;  // 0042FCCE jnz 0x0042FCD5
    c.esi = 0x2C33A667u;  // 0042FCD0 mov esi, 0x2C33A667
loc_0042FCD5:
    Push(c, c.esi);  // 0042FCD5 push esi
    CallAt(c, R32(0x922364u), 0x0042FCDC);  // 0042FCD6 call [0x00922364]
    c.ecx = R32(c.esp + 0x14u);  // 0042FCDC mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0042FCE0 add esp, 0x04
    c.esi = Pop(c);  // 0042FCE3 pop esi
    W32(c.fs_base, c.ecx);  // 0042FCE4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0042FCEB add esp, 0x18
    return Ret(c);  // 0042FCEE ret
}

// BroLvl_prologue_Wait_DynArray_Resize (00430D30): calls Scr_Wait, DynArray_Resize, BroScr_AnimSingleAtEnt, Scr_Free; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_Wait_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00430D30 push 0xFFFFFFFF
    Push(c, 0x33C0ECu);  // 00430D32 push 0x33C0EC
    c.eax = R32(c.fs_base);  // 00430D37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00430D3D push eax
    W32(c.fs_base, c.esp);  // 00430D3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00430D45 sub esp, 0x0C
    Push(c, c.ebx);  // 00430D48 push ebx
    c.ecx = R32(c.esp + 0x38u);  // 00430D49 mov ecx, [esp+0x38]
    c.ebx = 0u;  // 00430D4D xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 00430D4F mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00430D53 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00430D60 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 00430D64 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 00430D68 jnp 0x00430D73
        Push(c, c.ecx);  // 00430D6A push ecx
        CallAt(c, 0x0011E4F0, 0x00430D70);  // 00430D6B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00430D70 add esp, 0x04
    }
    W32(c.esp + 0x4u, c.ebx);  // 00430D73 mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 00430D77 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00430D7B mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 00430D7F push 0x04
    Push(c, 0x1u);  // 00430D81 push 0x01
    c.ecx = c.esp + 0xCu;  // 00430D83 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00430D87 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x00430D91);  // 00430D8C call 0x00015A90
    c.eax = R32(c.esp + 0x4u);  // 00430D91 mov eax, [esp+0x04]
    c.edx = R32(c.esp + 0x3Cu);  // 00430D95 mov edx, [esp+0x3C]
    c.ecx = R32(c.esp + 0x24u);  // 00430D99 mov ecx, [esp+0x24]
    W32(c.eax, c.ecx);  // 00430D9D mov [eax], ecx
    Push(c, c.edx);  // 00430D9F push edx
    c.edx = R32(c.esp + 0x34u);  // 00430DA0 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00430DA4 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00430DA5 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 00430DA9 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00430DAB mov [esp+0x40], esp
    Push(c, c.ecx);  // 00430DAF push ecx
    W32(c.eax, c.ecx);  // 00430DB0 mov [eax], ecx
    c.eax = c.esp;  // 00430DB2 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00430DB4 mov [esp+0x44], esp
    Push(c, c.ecx);  // 00430DB8 push ecx
    W32(c.eax, c.edx);  // 00430DB9 mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 00430DBB lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00430DBF mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00430DC1 mov [esp+0x48], esp
    Push(c, c.eax);  // 00430DC5 push eax
    CallAt(c, 0x0011D5E0, 0x00430DCB);  // 00430DC6 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00430DCB mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00430DCF push ecx
    c.edx = c.esp + 0x18u;  // 00430DD0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00430DD4 push edx
    Push(c, c.ecx);  // 00430DD5 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00430DD6 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 00430DDA mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00430DDC mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 00430DE0 mov [eax], ecx
    CallAt(c, 0x00178710, 0x00430DE7);  // 00430DE2 call 0x00178710
    c.eax = R32(c.esp + 0x20u);  // 00430DE7 mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 00430DEB add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00430DF0 mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 00430DF4 jz 0x00430DFF
        Push(c, c.eax);  // 00430DF6 push eax
        CallAt(c, 0x002F5E10, 0x00430DFC);  // 00430DF7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00430DFC add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 00430DFF lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00430E03 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00430E10);  // 00430E0B call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00430E10 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00430E14 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00430E1B pop ebx
    c.esp = c.esp + 0x18u;  // 00430E1C add esp, 0x18
    return Ret(c);  // 00430E1F ret
}

// BroLvl_prologue_EndOn_DynArray_Shuffle_3 (00433660): calls the script interface's Scr_EndOn, DynArray_Shuffle_3, DynArray_ReserveIntNeg1_PROLOGUE, BroLvl_prologue_StukaFlyby, the script interface's Scr_RandomFloat, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_prologue_EndOn_DynArray_Shuffle_3(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00433660 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00433666 push 0xFFFFFFFF
    Push(c, 0x33C396u);  // 00433668 push 0x33C396
    Push(c, c.eax);  // 0043366D push eax
    W32(c.fs_base, c.esp);  // 0043366E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00433675 push ebx
    Push(c, c.ebp);  // 00433676 push ebp
    Push(c, c.esi);  // 00433677 push esi
    Push(c, c.edi);  // 00433678 push edi
    c.eax = R32(0x921CBCu);  // 00433679 mov eax, [0x00921CBC]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x0u);  // 00433680 mov dword ptr [esp+0x18], 0x00
    if (ua != 0) {  // 00433688 jz 0x0043368F
        c.eax = c.eax + 0x4u;  // 0043368A add eax, 0x04
        goto loc_00433691;  // 0043368D jmp 0x00433691
    }
    c.eax = 0u;  // 0043368F xor eax, eax
loc_00433691:
    c.ecx = R32(c.esp + 0x38u);  // 00433691 mov ecx, [esp+0x38]
    c.eax = R32(c.eax);  // 00433695 mov eax, [eax]
    Push(c, c.ecx);  // 00433697 push ecx
    Push(c, c.eax);  // 00433698 push eax
    CallAt(c, R32(0x922188u), 0x0043369F);  // 00433699 call [0x00922188]
    c.ebx = R32(c.esp + 0x3Cu);  // 0043369F mov ebx, [esp+0x3C]
    c.ebp = R32(c.esp + 0x38u);  // 004336A3 mov ebp, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 004336A7 add esp, 0x08
    c.ebx = c.ebx;  // 004336AA lea ebx, [ebx]
loc_004336B0:
    c.edx = c.esp + 0x24u;  // 004336B0 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004336B4 push edx
    CallAt(c, 0x001A99D0, 0x004336BA);  // 004336B5 call 0x001A99D0
    c.eax = R32(c.esp + 0x30u);  // 004336BA mov eax, [esp+0x30]
    c.ecx = 0u;  // 004336BE xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004336C0 add esp, 0x04
    c.esi = 0u;  // 004336C3 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004336C7 setnle cl
    if (c.ecx == 0) goto loc_004336B0;  // 004336CC jz 0x004336B0
    W32(c.esp + 0x38u, c.ebp);  // 004336CE mov [esp+0x38], ebp
loc_004336D2:
    c.ecx = R32(0x921CBCu);  // 004336D2 mov ecx, [0x00921CBC]
    if (c.ecx != 0) {  // 004336DA jz 0x004336E1
        c.edi = c.ecx + 0x4u;  // 004336DC lea edi, [ecx+0x04]
        goto loc_004336E3;  // 004336DF jmp 0x004336E3
    }
    c.edi = 0u;  // 004336E1 xor edi, edi
loc_004336E3:
    if (c.esi < c.eax) {  // 004336E5 jnb 0x004336F0
        c.eax = R32(c.esp + 0x24u);  // 004336E7 mov eax, [esp+0x24]
        c.eax = c.eax + c.esi * 4;  // 004336EB lea eax, [eax+esi*4]
        goto loc_00433708;  // 004336EE jmp 0x00433708
    }
    c.eax = c.esi + 0x1u;  // 004336F0 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004336F3 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004336F6 push ecx
    Push(c, c.eax);  // 004336F7 push eax
    c.ecx = c.esp + 0x2Cu;  // 004336F8 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045C4A0, 0x00433701);  // 004336FC call 0x0045C4A0
    c.edx = R32(c.esp + 0x24u);  // 00433701 mov edx, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 00433705 lea eax, [edx+esi*4]
loc_00433708:
    c.eax = R32(c.eax);  // 00433708 mov eax, [eax]
    Push(c, c.eax);  // 0043370A push eax
    Push(c, c.ecx);  // 0043370B push ecx
    c.ecx = R32(c.edi);  // 0043370C mov ecx, [edi]
    c.eax = c.esp;  // 0043370E mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00433710 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 00433714 mov [eax], ecx
    CallAt(c, 0x00429E70, 0x0043371B);  // 00433716 call 0x00429E70
    Push(c, c.ebx);  // 0043371B push ebx
    CallAt(c, R32(0x922230u), 0x00433722);  // 0043371C call [0x00922230]
    x87_push(c, double(F(c.esp + 0x44u)));  // 00433722 fld [esp+0x44]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00433726 fadd st0, st1
    c.esp = c.esp + 0x8u;  // 00433728 add esp, 0x08
    FstpF(c, c.esp);  // 0043372B fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0043372E fstp st0
    CallAt(c, 0x0011E4F0, 0x00433735);  // 00433730 call 0x0011E4F0
    c.eax = R32(c.esp + 0x30u);  // 00433735 mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 00433739 add esp, 0x04
    c.esi = c.esi + 1u;  // 0043373C inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_004336D2;  // 0043373F jl 0x004336D2
    goto loc_004336B0;  // 00433741 jmp 0x004336B0
}

// BroLvl_prologue_QueueNotify_SpawnGroup_437A90_wounded_drones (0043E9D0): calls the script interface's Scr_QueueNotify, BroLvl_prologue_SpawnGroup_437A90 ("wounded_drones"), BroLvl_prologue_SpawnGroup_437A90 ("event1_panzer1"), BroLvl_prologue_SpawnGroup_437A90 ("event2_ceiling_dust") (notify hash 0x62B86D47)
void BroLvl_prologue_QueueNotify_SpawnGroup_437A90_wounded_drones(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0043E9D0 push ecx
    c.eax = R32(0x921CBCu);  // 0043E9D1 mov eax, [0x00921CBC]
    ua = c.eax;
    Push(c, c.esi);  // 0043E9D8 push esi
    if (ua != 0) {  // 0043E9D9 jz 0x0043E9E0
        c.eax = c.eax + 0x4u;  // 0043E9DB add eax, 0x04
        goto loc_0043E9E2;  // 0043E9DE jmp 0x0043E9E2
    }
    c.eax = 0u;  // 0043E9E0 xor eax, eax
loc_0043E9E2:
    c.eax = R32(c.eax);  // 0043E9E2 mov eax, [eax]
    Push(c, 0x62B86D47u);  // 0043E9E4 push 0x62B86D47
    Push(c, c.eax);  // 0043E9E9 push eax
    CallAt(c, R32(0x9221A4u), 0x0043E9F0);  // 0043E9EA call [0x009221A4]
    c.eax = R32(0x921CBCu);  // 0043E9F0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043E9F5 add esp, 0x08
    if (c.eax != 0) {  // 0043E9FA jz 0x0043EA01
        c.esi = c.eax + 0x4u;  // 0043E9FC lea esi, [eax+0x04]
        goto loc_0043EA03;  // 0043E9FF jmp 0x0043EA03
    }
    c.esi = 0u;  // 0043EA01 xor esi, esi
loc_0043EA03:
    Push(c, c.ecx);  // 0043EA03 push ecx
    c.ecx = c.esp;  // 0043EA04 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043EA06 mov [esp+0x08], esp
    Push(c, 0x7F60ECu);  // 0043EA0A push 0x7F60EC
    CallAt(c, 0x0011EB50, 0x0043EA14);  // 0043EA0F call 0x0011EB50
    Push(c, c.ecx);  // 0043EA14 push ecx
    c.ecx = R32(c.esi);  // 0043EA15 mov ecx, [esi]
    c.eax = c.esp;  // 0043EA17 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043EA19 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043EA1D mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043EA24);  // 0043EA1F call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043EA24 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043EA29 add esp, 0x08
    if (c.eax != 0) {  // 0043EA2E jz 0x0043EA35
        c.esi = c.eax + 0x4u;  // 0043EA30 lea esi, [eax+0x04]
        goto loc_0043EA37;  // 0043EA33 jmp 0x0043EA37
    }
    c.esi = 0u;  // 0043EA35 xor esi, esi
loc_0043EA37:
    Push(c, c.ecx);  // 0043EA37 push ecx
    c.ecx = c.esp;  // 0043EA38 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043EA3A mov [esp+0x08], esp
    Push(c, 0x7F759Cu);  // 0043EA3E push 0x7F759C
    CallAt(c, 0x0011EB50, 0x0043EA48);  // 0043EA43 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043EA48 mov edx, [esi]
    Push(c, c.ecx);  // 0043EA4A push ecx
    c.eax = c.esp;  // 0043EA4B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043EA4D mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043EA51 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043EA58);  // 0043EA53 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043EA58 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043EA5D add esp, 0x08
    if (c.eax != 0) {  // 0043EA62 jz 0x0043EA69
        c.esi = c.eax + 0x4u;  // 0043EA64 lea esi, [eax+0x04]
        goto loc_0043EA6B;  // 0043EA67 jmp 0x0043EA6B
    }
    c.esi = 0u;  // 0043EA69 xor esi, esi
loc_0043EA6B:
    Push(c, c.ecx);  // 0043EA6B push ecx
    c.ecx = c.esp;  // 0043EA6C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043EA6E mov [esp+0x08], esp
    Push(c, 0x7F6144u);  // 0043EA72 push 0x7F6144
    CallAt(c, 0x0011EB50, 0x0043EA7C);  // 0043EA77 call 0x0011EB50
    Push(c, c.ecx);  // 0043EA7C push ecx
    c.ecx = R32(c.esi);  // 0043EA7D mov ecx, [esi]
    c.eax = c.esp;  // 0043EA7F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043EA81 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043EA85 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043EA8C);  // 0043EA87 call 0x00437A90
    c.esp = c.esp + 0x8u;  // 0043EA8C add esp, 0x08
    c.esi = Pop(c);  // 0043EA8F pop esi
    c.ecx = Pop(c);  // 0043EA90 pop ecx
    return Ret(c);  // 0043EA91 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041D160) { decomp::BroLvl_prologue_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(0041D760) { decomp::BroLvl_prologue_GameApi_SetFloat34AndBump_WaitOnObject_ARPL_StukaBy_New_1(ctx); }
DECOMP_FUNC(0041DF30) { decomp::BroLvl_prologue_GetTagOrigin_GetTagAngles(ctx); }
DECOMP_FUNC(00420D00) { decomp::BroLvl_prologue_GetCurrentZoneId_ScrHudElem_Set_04_black(ctx); }
DECOMP_FUNC(00421050) { decomp::BroLvl_prologue_EndOn_GetAngles_deathplant(ctx); }
DECOMP_FUNC(00421BD9) { decomp::BroLvl_prologue_GetOrigin_DistanceSquared(ctx); }
DECOMP_FUNC(0042FBD0) { decomp::BroLvl_prologue_Wait_HudSetTextByHash(ctx); }
DECOMP_FUNC(00430D30) { decomp::BroLvl_prologue_Wait_DynArray_Resize(ctx); }
DECOMP_FUNC(00433660) { decomp::BroLvl_prologue_EndOn_DynArray_Shuffle_3(ctx); }
DECOMP_FUNC(0043E9D0) { decomp::BroLvl_prologue_QueueNotify_SpawnGroup_437A90_wounded_drones(ctx); }
