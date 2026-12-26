// script / MONS1 mission section, agent 2 round 40: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_mons1_EndOn_RandomFloatRange_script_origin (006D4B90): calls the script interface's Scr_EndOn, the script interface's Scr_RandomFloatRange, _ftol, the script interface's Scr_RandomFloatRange, _ftol, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_PlaySound ("shell_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_mons1_EndOn_RandomFloatRange_script_origin(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D4B90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006D4B96 push 0xFFFFFFFF
    Push(c, 0x35F9FDu);  // 006D4B98 push 0x35F9FD
    Push(c, c.eax);  // 006D4B9D push eax
    c.eax = R32(0x921FDCu);  // 006D4B9E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006D4BA3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x9Cu;  // 006D4BAA sub esp, 0x9C
    ua = c.eax;
    Push(c, c.ebx);  // 006D4BB2 push ebx
    Push(c, c.esi);  // 006D4BB3 push esi
    Push(c, c.edi);  // 006D4BB4 push edi
    if (ua != 0) {  // 006D4BB5 jz 0x006D4BBC
        c.eax = c.eax + 0x4u;  // 006D4BB7 add eax, 0x04
        goto loc_006D4BBE;  // 006D4BBA jmp 0x006D4BBE
    }
    c.eax = 0u;  // 006D4BBC xor eax, eax
loc_006D4BBE:
    c.eax = R32(c.eax);  // 006D4BBE mov eax, [eax]
    Push(c, 0x5191F79Du);  // 006D4BC0 push 0x5191F79D
    Push(c, c.eax);  // 006D4BC5 push eax
    CallAt(c, R32(0x922188u), 0x006D4BCC);  // 006D4BC6 call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 006D4BCC movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 006D4BD4 add esp, 0x08
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006D4BD7 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006D4BDD movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006D4BE3 movss [esp+0x14], xmm0
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006D4BE9 or ebx, 0xFFFFFFFF
    c.esp = c.esp;  // 006D4BEC lea esp, [esp]
loc_006D4BF0:
    Push(c, 0x43800000u);  // 006D4BF0 push 0x43800000
    Push(c, 0xC3800000u);  // 006D4BF5 push 0xC3800000
    CallAt(c, R32(0x922238u), 0x006D4C00);  // 006D4BFA call [0x00922238]
    CallAt(c, 0x001F0BF4, 0x006D4C05);  // 006D4C00 call 0x001F0BF4
    Push(c, 0x43800000u);  // 006D4C05 push 0x43800000
    Push(c, 0xC3800000u);  // 006D4C0A push 0xC3800000
    c.esi = c.eax;  // 006D4C0F mov esi, eax
    CallAt(c, R32(0x922238u), 0x006D4C17);  // 006D4C11 call [0x00922238]
    CallAt(c, 0x001F0BF4, 0x006D4C1C);  // 006D4C17 call 0x001F0BF4
    c.edi = c.eax;  // 006D4C1C mov edi, eax
    c.eax = R32(0x921FDCu);  // 006D4C1E mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x7F8u);  // 006D4C23 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 006D4C29 push ecx
    c.edx = c.esp + 0x98u;  // 006D4C2A lea edx, [esp+0x98]
    Push(c, c.edx);  // 006D4C31 push edx
    CallAt(c, R32(0x922BA0u), 0x006D4C38);  // 006D4C32 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006D4C38 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 006D4C3A movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x84u, c.ecx);  // 006D4C42 mov [esp+0x84], ecx
    c.edx = R32(c.eax + 0x4u);  // 006D4C49 mov edx, [eax+0x04]
    W32(c.esp + 0x88u, c.edx);  // 006D4C4C mov [esp+0x88], edx
    c.eax = R32(c.eax + 0x8u);  // 006D4C53 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x84u;  // 006D4C56 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 006D4C5D push ecx
    c.edx = c.esp + 0x40u;  // 006D4C5E lea edx, [esp+0x40]
    Push(c, c.edx);  // 006D4C62 push edx
    W32(c.esp + 0x94u, c.eax);  // 006D4C63 mov [esp+0x94], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006D4C6A movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006D4C70 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006D4C76 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922290u), 0x006D4C82);  // 006D4C7C call [0x00922290]
    c.eax = R32(c.esp + 0x44u);  // 006D4C82 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 006D4C86 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 006D4C8A mov edx, [esp+0x4C]
    LoadSS(c, 1, R32(0x83EBF4u));  // 006D4C8E movss xmm1, dword ptr [0x0083EBF4]
    W32(c.esp + 0x74u, c.eax);  // 006D4C96 mov [esp+0x74], eax
    c.eax = R32(0x921FDCu);  // 006D4C9A mov eax, [0x00921FDC]
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 006D4C9F movss xmm0, dword ptr [esp+0x74]
    W32(c.esp + 0x78u, c.ecx);  // 006D4CA5 mov [esp+0x78], ecx
    c.ecx = R32(c.eax + 0x7F8u);  // 006D4CA9 mov ecx, [eax+0x7F8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 006D4CAF mulss xmm0, xmm1
    W32(c.esp + 0x7Cu, c.edx);  // 006D4CB3 mov [esp+0x7C], edx
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 006D4CB7 movss [esp+0x80], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 006D4CC0 movss xmm0, dword ptr [esp+0x78]
    Push(c, c.ecx);  // 006D4CC6 push ecx
    c.edx = c.esp + 0xB4u;  // 006D4CC7 lea edx, [esp+0xB4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 006D4CCE mulss xmm0, xmm1
    Push(c, c.edx);  // 006D4CD2 push edx
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 006D4CD3 movss [esp+0x8C], xmm0
    CallAt(c, R32(0x922B20u), 0x006D4CE2);  // 006D4CDC call [0x00922B20]
    c.ecx = R32(c.eax);  // 006D4CE2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006D4CE4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006D4CE7 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 006D4CEA mov [esp+0x64], ecx
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 006D4CEE movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x88u));  // 006D4CF4 addss xmm2, [esp+0x88]
    W32(c.esp + 0x68u, c.edx);  // 006D4CFD mov [esp+0x68], edx
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 006D4D01 movss xmm0, dword ptr [esp+0x68]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x8Cu));  // 006D4D07 addss xmm0, [esp+0x8C]
    W32(c.esp + 0x6Cu, c.eax);  // 006D4D10 mov [esp+0x6C], eax
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 006D4D14 movss xmm1, dword ptr [esp+0x6C]
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 006D4D1A movss [esp+0x70], xmm2
    c.ecx = R32(c.esp + 0x70u);  // 006D4D20 mov ecx, [esp+0x70]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 006D4D24 movss [esp+0x74], xmm0
    c.edx = R32(c.esp + 0x74u);  // 006D4D2A mov edx, [esp+0x74]
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 006D4D2E movss [esp+0x78], xmm1
    c.eax = R32(c.esp + 0x78u);  // 006D4D34 mov eax, [esp+0x78]
    W32(c.esp + 0x34u, c.ecx);  // 006D4D38 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 006D4D3C mov [esp+0x38], edx
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 006D4D40 movss xmm2, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 006D4D46 mov [esp+0x3C], eax
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 006D4D4A movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7E5BF0u);  // 006D4D50 subss xmm1, [0x007E5BF0]
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 006D4D58 cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 006D4D5C addss xmm0, [esp+0x34]
    c.xmm[3].f[0] = float(int32_t(c.edi));  // 006D4D62 cvtsi2ss xmm3, edi
    c.esp = c.esp + 0x28u;  // 006D4D66 add esp, 0x28
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 006D4D69 addss xmm2, xmm3
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006D4D6D movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 006D4D73 mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 006D4D77 movss [esp+0x34], xmm2
    c.edx = R32(c.esp + 0x34u);  // 006D4D7D mov edx, [esp+0x34]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 006D4D81 movss [esp+0x38], xmm1
    c.eax = R32(c.esp + 0x38u);  // 006D4D87 mov eax, [esp+0x38]
    W32(c.esp + 0xCu, c.ecx);  // 006D4D8B mov [esp+0x0C], ecx
    Push(c, 0x83AB88u);  // 006D4D8F push 0x83AB88
    c.ecx = c.esp + 0x24u;  // 006D4D94 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, c.edx);  // 006D4D98 mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 006D4D9C mov [esp+0x18], eax
    CallAt(c, 0x0011EB50, 0x006D4DA5);  // 006D4DA0 call 0x0011EB50
    Push(c, 0x0u);  // 006D4DA5 push 0x00
    c.ecx = c.esp + 0x10u;  // 006D4DA7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006D4DAB push ecx
    c.edx = c.esp + 0x28u;  // 006D4DAC lea edx, [esp+0x28]
    Push(c, c.edx);  // 006D4DB0 push edx
    W32(c.esp + 0xBCu, 0x0u);  // 006D4DB1 mov dword ptr [esp+0xBC], 0x00
    CallAt(c, R32(0x9222F0u), 0x006D4DC2);  // 006D4DBC call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006D4DC2 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 006D4DC5 lea ecx, [esp+0x20]
    c.esi = c.eax;  // 006D4DC9 mov esi, eax
    W32(c.esp + 0xB0u, c.ebx);  // 006D4DCB mov [esp+0xB0], ebx
    CallAt(c, 0x0011D640, 0x006D4DD7);  // 006D4DD2 call 0x0011D640
    Push(c, 0x816454u);  // 006D4DD7 push 0x816454
    c.ecx = c.esp + 0x20u;  // 006D4DDC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006D4DE5);  // 006D4DE0 call 0x0011EB50
    Push(c, 0x0u);  // 006D4DE5 push 0x00
    Push(c, 0x0u);  // 006D4DE7 push 0x00
    Push(c, 0x0u);  // 006D4DE9 push 0x00
    c.eax = c.esp + 0x28u;  // 006D4DEB lea eax, [esp+0x28]
    Push(c, c.eax);  // 006D4DEF push eax
    Push(c, c.esi);  // 006D4DF0 push esi
    W32(c.esp + 0xC4u, 0x1u);  // 006D4DF1 mov dword ptr [esp+0xC4], 0x01
    CallAt(c, R32(0x9221DCu), 0x006D4E02);  // 006D4DFC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006D4E02 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006D4E05 lea ecx, [esp+0x1C]
    W32(c.esp + 0xB0u, c.ebx);  // 006D4E09 mov [esp+0xB0], ebx
    CallAt(c, 0x0011D640, 0x006D4E15);  // 006D4E10 call 0x0011D640
    Push(c, 0x3F800000u);  // 006D4E15 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006D4E1F);  // 006D4E1A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006D4E1F add esp, 0x04
    Push(c, 0x7F7C7Cu);  // 006D4E22 push 0x7F7C7C
    c.ecx = c.esp + 0x1Cu;  // 006D4E27 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006D4E30);  // 006D4E2B call 0x0011EB50
    Push(c, 0x0u);  // 006D4E30 push 0x00
    Push(c, 0x0u);  // 006D4E32 push 0x00
    Push(c, 0x0u);  // 006D4E34 push 0x00
    c.ecx = c.esp + 0x24u;  // 006D4E36 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006D4E3A push ecx
    Push(c, c.esi);  // 006D4E3B push esi
    W32(c.esp + 0xC4u, 0x2u);  // 006D4E3C mov dword ptr [esp+0xC4], 0x02
    CallAt(c, R32(0x9221DCu), 0x006D4E4D);  // 006D4E47 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006D4E4D add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006D4E50 lea ecx, [esp+0x18]
    W32(c.esp + 0xB0u, c.ebx);  // 006D4E54 mov [esp+0xB0], ebx
    CallAt(c, 0x0011D640, 0x006D4E60);  // 006D4E5B call 0x0011D640
    c.edx = R32(0x921FFCu);  // 006D4E60 mov edx, [0x00921FFC]
    Push(c, c.edx);  // 006D4E66 push edx
    c.eax = c.esp + 0xA0u;  // 006D4E67 lea eax, [esp+0xA0]
    Push(c, c.eax);  // 006D4E6E push eax
    CallAt(c, R32(0x922B20u), 0x006D4E75);  // 006D4E6F call [0x00922B20]
    c.ecx = R32(c.eax);  // 006D4E75 mov ecx, [eax]
    W32(c.esp + 0x80u, c.ecx);  // 006D4E77 mov [esp+0x80], ecx
    c.edx = R32(c.eax + 0x4u);  // 006D4E7E mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 006D4E81 push 0x44834000
    c.ecx = c.esp + 0x84u;  // 006D4E86 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 006D4E8D push ecx
    W32(c.esp + 0x8Cu, c.edx);  // 006D4E8E mov [esp+0x8C], edx
    c.eax = R32(c.eax + 0x8u);  // 006D4E95 mov eax, [eax+0x08]
    Push(c, 0x3F99999Au);  // 006D4E98 push 0x3F99999A
    Push(c, 0x3E99999Au);  // 006D4E9D push 0x3E99999A
    W32(c.esp + 0x98u, c.eax);  // 006D4EA2 mov [esp+0x98], eax
    CallAt(c, R32(0x922444u), 0x006D4EAF);  // 006D4EA9 call [0x00922444]
    Push(c, 0x3F000000u);  // 006D4EAF push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006D4EB9);  // 006D4EB4 call 0x0011E4F0
    Push(c, c.esi);  // 006D4EB9 push esi
    CallAt(c, R32(0x922540u), 0x006D4EC0);  // 006D4EBA call [0x00922540]
    c.esp = c.esp + 0x20u;  // 006D4EC0 add esp, 0x20
    goto loc_006D4BF0;  // 006D4EC3 jmp 0x006D4BF0
}

// BroLvl_mons1_Event9PiperDie (006D5D30): calls the script interface's GScr_PlaySound ("Piper_Die"), Scr_Wait, the script interface's GScr_GetEntArray ("event9_obj01"), the script interface's GScr_GetEntArray ("event9_planeExplode_org"), the script interface's GScr_PlaySound ("Piper_Explode"), the script interface's GScr_PlaySound ("event7_stonebridge_exp_2"), the script interface's GScr_PlaySoundWithNotify ("MON_E09LAB_BLO_Wasthatone"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E09LAC_HAW_Letsgetov"), Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("MON_E09LAD_BLO_Itdontloo"), Scr_WaitTill, the script interface's GScr_Delete, Scr_Wait (2 times), the script interface's GScr_PlaySoundWithNotify ("MON_E09L03_BLO_Krauts"), Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_mons1_Event9PiperDie(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D5D30 push 0xFFFFFFFF
    Push(c, 0x35FB71u);  // 006D5D32 push 0x35FB71
    c.eax = R32(c.fs_base);  // 006D5D37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D5D3D push eax
    W32(c.fs_base, c.esp);  // 006D5D3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D5D45 sub esp, 0x08
    Push(c, c.ebx);  // 006D5D48 push ebx
    Push(c, c.ebp);  // 006D5D49 push ebp
    Push(c, c.esi);  // 006D5D4A push esi
    Push(c, c.edi);  // 006D5D4B push edi
    Push(c, 0x81A020u);  // 006D5D4C push 0x81A020
    c.ecx = c.esp + 0x14u;  // 006D5D51 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D5D5A);  // 006D5D55 call 0x0011EB50
    c.edi = R32(c.esp + 0x2Cu);  // 006D5D5A mov edi, [esp+0x2C]
    Push(c, 0x0u);  // 006D5D5E push 0x00
    Push(c, 0x0u);  // 006D5D60 push 0x00
    Push(c, 0x0u);  // 006D5D62 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006D5D64 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006D5D68 push eax
    Push(c, c.edi);  // 006D5D69 push edi
    W32(c.esp + 0x34u, 0x0u);  // 006D5D6A mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221DCu), 0x006D5D78);  // 006D5D72 call [0x009221DC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006D5D78 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006D5D7B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D5D7E lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 006D5D82 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006D5D8B);  // 006D5D86 call 0x0011D640
    Push(c, 0x40E66666u);  // 006D5D8B push 0x40E66666
    CallAt(c, 0x0011E4F0, 0x006D5D95);  // 006D5D90 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006D5D95 add esp, 0x04
    Push(c, 0x81A010u);  // 006D5D98 push 0x81A010
    c.ecx = c.esp + 0x14u;  // 006D5D9D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D5DA6);  // 006D5DA1 call 0x0011EB50
    Push(c, 0x0u);  // 006D5DA6 push 0x00
    Push(c, 0x0u);  // 006D5DA8 push 0x00
    Push(c, 0x0u);  // 006D5DAA push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006D5DAC lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D5DB0 push 0xD786B4C
    Push(c, c.ecx);  // 006D5DB5 push ecx
    W32(c.esp + 0x34u, 0x1u);  // 006D5DB6 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x006D5DC4);  // 006D5DBE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D5DC4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D5DC7 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006D5DCB mov ebx, eax
    W32(c.esp + 0x20u, c.esi);  // 006D5DCD mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006D5DD6);  // 006D5DD1 call 0x0011D640
    Push(c, 0x819FF8u);  // 006D5DD6 push 0x819FF8
    c.ecx = c.esp + 0x14u;  // 006D5DDB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D5DE4);  // 006D5DDF call 0x0011EB50
    Push(c, 0x0u);  // 006D5DE4 push 0x00
    Push(c, 0x0u);  // 006D5DE6 push 0x00
    Push(c, 0x0u);  // 006D5DE8 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006D5DEA lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006D5DEE push 0xD786B4C
    Push(c, c.edx);  // 006D5DF3 push edx
    W32(c.esp + 0x34u, 0x2u);  // 006D5DF4 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x006D5E02);  // 006D5DFC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D5E02 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D5E05 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006D5E09 mov ebp, eax
    W32(c.esp + 0x20u, c.esi);  // 006D5E0B mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006D5E14);  // 006D5E0F call 0x0011D640
    Push(c, 0x819FE8u);  // 006D5E14 push 0x819FE8
    c.ecx = c.esp + 0x14u;  // 006D5E19 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D5E22);  // 006D5E1D call 0x0011EB50
    Push(c, 0x0u);  // 006D5E22 push 0x00
    Push(c, 0x0u);  // 006D5E24 push 0x00
    Push(c, 0x0u);  // 006D5E26 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006D5E28 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006D5E2C push eax
    Push(c, c.ebx);  // 006D5E2D push ebx
    W32(c.esp + 0x34u, 0x3u);  // 006D5E2E mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221DCu), 0x006D5E3C);  // 006D5E36 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006D5E3C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D5E3F lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 006D5E43 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006D5E4C);  // 006D5E47 call 0x0011D640
    Push(c, 0x819FCCu);  // 006D5E4C push 0x819FCC
    c.ecx = c.esp + 0x14u;  // 006D5E51 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D5E5A);  // 006D5E55 call 0x0011EB50
    W32(c.esp + 0x20u, 0x4u);  // 006D5E5A mov dword ptr [esp+0x20], 0x04
    Push(c, 0x0u);  // 006D5E62 push 0x00
    Push(c, 0x0u);  // 006D5E64 push 0x00
    Push(c, 0x0u);  // 006D5E66 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006D5E68 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006D5E6C push ecx
    Push(c, c.ebp);  // 006D5E6D push ebp
    CallAt(c, R32(0x9221DCu), 0x006D5E74);  // 006D5E6E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006D5E74 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006D5E77 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 006D5E7B mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006D5E84);  // 006D5E7F call 0x0011D640
    Push(c, 0x819FB0u);  // 006D5E84 push 0x819FB0
    c.ecx = c.esp + 0x14u;  // 006D5E89 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D5E92);  // 006D5E8D call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006D5E92 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9FCu);  // 006D5E98 mov eax, [edx+0x9FC]
    Push(c, 0x0u);  // 006D5E9E push 0x00
    Push(c, 0xDFB0A493u);  // 006D5EA0 push 0xDFB0A493
    c.ecx = c.esp + 0x18u;  // 006D5EA5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006D5EA9 push ecx
    Push(c, c.eax);  // 006D5EAA push eax
    W32(c.esp + 0x30u, 0x5u);  // 006D5EAB mov dword ptr [esp+0x30], 0x05
    CallAt(c, R32(0x92220Cu), 0x006D5EB9);  // 006D5EB3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D5EB9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006D5EBC lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 006D5EC0 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006D5EC9);  // 006D5EC4 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D5EC9 mov edx, [0x00921FDC]
    c.eax = 0xDFB0A493u;  // 006D5ECF mov eax, 0xDFB0A493
    Push(c, c.eax);  // 006D5ED4 push eax
    Push(c, c.ecx);  // 006D5ED5 push ecx
    c.ecx = R32(c.edx + 0x9FCu);  // 006D5ED6 mov ecx, [edx+0x9FC]
    c.eax = c.esp;  // 006D5EDC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006D5EDE mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006D5EE2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D5EE9);  // 006D5EE4 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D5EE9 add esp, 0x08
    Push(c, 0x819F94u);  // 006D5EEC push 0x819F94
    c.ecx = c.esp + 0x14u;  // 006D5EF1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D5EFA);  // 006D5EF5 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006D5EFA mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 006D5F00 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 006D5F06 push 0x00
    Push(c, 0xDFB0A493u);  // 006D5F08 push 0xDFB0A493
    c.ecx = c.esp + 0x18u;  // 006D5F0D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006D5F11 push ecx
    Push(c, c.eax);  // 006D5F12 push eax
    W32(c.esp + 0x30u, 0x6u);  // 006D5F13 mov dword ptr [esp+0x30], 0x06
    CallAt(c, R32(0x92220Cu), 0x006D5F21);  // 006D5F1B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D5F21 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006D5F24 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 006D5F28 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006D5F31);  // 006D5F2C call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D5F31 mov edx, [0x00921FDC]
    c.eax = 0xDFB0A493u;  // 006D5F37 mov eax, 0xDFB0A493
    Push(c, c.eax);  // 006D5F3C push eax
    Push(c, c.ecx);  // 006D5F3D push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006D5F3E mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006D5F44 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006D5F46 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006D5F4A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D5F51);  // 006D5F4C call 0x0011E570
    Push(c, 0x3F000000u);  // 006D5F51 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006D5F5B);  // 006D5F56 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006D5F5B add esp, 0x0C
    Push(c, 0x819F78u);  // 006D5F5E push 0x819F78
    c.ecx = c.esp + 0x14u;  // 006D5F63 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D5F6C);  // 006D5F67 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006D5F6C mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9FCu);  // 006D5F72 mov eax, [edx+0x9FC]
    Push(c, 0x0u);  // 006D5F78 push 0x00
    Push(c, 0xDFB0A493u);  // 006D5F7A push 0xDFB0A493
    c.ecx = c.esp + 0x18u;  // 006D5F7F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006D5F83 push ecx
    Push(c, c.eax);  // 006D5F84 push eax
    W32(c.esp + 0x30u, 0x7u);  // 006D5F85 mov dword ptr [esp+0x30], 0x07
    CallAt(c, R32(0x92220Cu), 0x006D5F93);  // 006D5F8D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D5F93 add esp, 0x10
    W32(c.esp + 0x20u, c.esi);  // 006D5F96 mov [esp+0x20], esi
    c.ecx = c.esp + 0x10u;  // 006D5F9A lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x006D5FA3);  // 006D5F9E call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D5FA3 mov edx, [0x00921FDC]
    c.eax = 0xDFB0A493u;  // 006D5FA9 mov eax, 0xDFB0A493
    Push(c, c.eax);  // 006D5FAE push eax
    Push(c, c.ecx);  // 006D5FAF push ecx
    c.ecx = R32(c.edx + 0x9FCu);  // 006D5FB0 mov ecx, [edx+0x9FC]
    c.eax = c.esp;  // 006D5FB6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006D5FB8 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006D5FBC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D5FC3);  // 006D5FBE call 0x0011E570
    Push(c, c.edi);  // 006D5FC3 push edi
    CallAt(c, R32(0x922540u), 0x006D5FCA);  // 006D5FC4 call [0x00922540]
    c.edx = R32(0x921FDCu);  // 006D5FCA mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0xA48u)));  // 006D5FD0 mov al, byte ptr [edx+0xA48]
    c.esp = c.esp + 0xCu;  // 006D5FD6 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) {  // 006D5FDB jz 0x006D5FEA
        Push(c, 0x3F800000u);  // 006D5FDD push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x006D5FE7);  // 006D5FE2 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006D5FE7 add esp, 0x04
    }
    c.eax = R32(0x921FDCu);  // 006D5FEA mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA48u)));  // 006D5FEF mov cl, byte ptr [eax+0xA48]
    if ((c.ecx & 0xFF) != 0) goto loc_006D601D;  // 006D5FF7 jnz 0x006D601D
    c.esp = c.esp;  // 006D5FF9 lea esp, [esp]
loc_006D6000:
    Push(c, 0x3F800000u);  // 006D6000 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006D600A);  // 006D6005 call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 006D600A mov ecx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xA48u)));  // 006D6010 mov al, byte ptr [ecx+0xA48]
    c.esp = c.esp + 0x4u;  // 006D6016 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_006D6000;  // 006D601B jz 0x006D6000
loc_006D601D:
    Push(c, 0x819F60u);  // 006D601D push 0x819F60
    c.ecx = c.esp + 0x18u;  // 006D6022 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006D602B);  // 006D6026 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006D602B mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9FCu);  // 006D6031 mov eax, [edx+0x9FC]
    Push(c, 0x0u);  // 006D6037 push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D6039 push 0xCBB3B1A5
    c.ecx = c.esp + 0x1Cu;  // 006D603E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006D6042 push ecx
    Push(c, c.eax);  // 006D6043 push eax
    W32(c.esp + 0x30u, 0x8u);  // 006D6044 mov dword ptr [esp+0x30], 0x08
    CallAt(c, R32(0x92220Cu), 0x006D6052);  // 006D604C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D6052 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006D6055 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 006D6059 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006D6062);  // 006D605D call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D6062 mov edx, [0x00921FDC]
    c.eax = 0xCBB3B1A5u;  // 006D6068 mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 006D606D push eax
    Push(c, c.ecx);  // 006D606E push ecx
    c.ecx = R32(c.edx + 0x9FCu);  // 006D606F mov ecx, [edx+0x9FC]
    c.eax = c.esp;  // 006D6075 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006D6077 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006D607B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D6082);  // 006D607D call 0x0011E570
    c.ecx = R32(c.esp + 0x20u);  // 006D6082 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 006D6086 add esp, 0x08
    c.edi = Pop(c);  // 006D6089 pop edi
    c.esi = Pop(c);  // 006D608A pop esi
    c.ebp = Pop(c);  // 006D608B pop ebp
    W32(c.fs_base, c.ecx);  // 006D608C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006D6093 pop ebx
    c.esp = c.esp + 0x14u;  // 006D6094 add esp, 0x14
    return Ret(c);  // 006D6097 ret
}

// BroLvl_mons1_Event9Lines (006D60A0): calls Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_ENE_08_GermansRig"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_TAC_04_EstablishA"), Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_KEL_SUP_08_PourItOn"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("SQD_SMI_SUP_01_DontLetUp"), Scr_WaitTill, Scr_Wait (2 times), the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_ALC_03_AllClearSi"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E09LAE_HAW_Theresnobo"), Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_mons1_Event9Lines(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D60A0 push 0xFFFFFFFF
    Push(c, 0x35FBABu);  // 006D60A2 push 0x35FBAB
    c.eax = R32(c.fs_base);  // 006D60A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D60AD push eax
    W32(c.fs_base, c.esp);  // 006D60AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D60B5 sub esp, 0x08
    Push(c, c.esi);  // 006D60B8 push esi
    Push(c, 0x40400000u);  // 006D60B9 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006D60C3);  // 006D60BE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006D60C3 add esp, 0x04
    Push(c, 0x81A064u);  // 006D60C6 push 0x81A064
    c.ecx = c.esp + 0x8u;  // 006D60CB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006D60D4);  // 006D60CF call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D60D4 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006D60D9 mov eax, [eax+0xA78]
    Push(c, 0x0u);  // 006D60DF push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D60E1 push 0xCBB3B1A5
    c.ecx = c.esp + 0xCu;  // 006D60E6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D60EA push ecx
    Push(c, c.eax);  // 006D60EB push eax
    W32(c.esp + 0x24u, 0x0u);  // 006D60EC mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x006D60FA);  // 006D60F4 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006D60FA or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006D60FD add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006D6100 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006D6104 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006D610D);  // 006D6108 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D610D mov edx, [0x00921FDC]
    c.eax = 0xCBB3B1A5u;  // 006D6113 mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 006D6118 push eax
    Push(c, c.ecx);  // 006D6119 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006D611A mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006D6120 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006D6122 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006D6126 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D612D);  // 006D6128 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D612D add esp, 0x08
    Push(c, 0x80D7D0u);  // 006D6130 push 0x80D7D0
    c.ecx = c.esp + 0x8u;  // 006D6135 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006D613E);  // 006D6139 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006D613E mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 006D6144 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 006D614A push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D614C push 0xCBB3B1A5
    c.ecx = c.esp + 0xCu;  // 006D6151 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D6155 push ecx
    Push(c, c.eax);  // 006D6156 push eax
    W32(c.esp + 0x24u, 0x1u);  // 006D6157 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x006D6165);  // 006D615F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D6165 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006D6168 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006D616C mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006D6175);  // 006D6170 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D6175 mov edx, [0x00921FDC]
    c.eax = 0xCBB3B1A5u;  // 006D617B mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 006D6180 push eax
    Push(c, c.ecx);  // 006D6181 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006D6182 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006D6188 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006D618A mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006D618E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D6195);  // 006D6190 call 0x0011E570
    Push(c, 0x40F00000u);  // 006D6195 push 0x40F00000
    CallAt(c, 0x0011E4F0, 0x006D619F);  // 006D619A call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006D619F add esp, 0x0C
    Push(c, 0x808A1Cu);  // 006D61A2 push 0x808A1C
    c.ecx = c.esp + 0x8u;  // 006D61A7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006D61B0);  // 006D61AB call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006D61B0 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x858u);  // 006D61B6 mov eax, [edx+0x858]
    Push(c, 0x0u);  // 006D61BC push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D61BE push 0xCBB3B1A5
    c.ecx = c.esp + 0xCu;  // 006D61C3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D61C7 push ecx
    Push(c, c.eax);  // 006D61C8 push eax
    W32(c.esp + 0x24u, 0x2u);  // 006D61C9 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x006D61D7);  // 006D61D1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D61D7 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006D61DA lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006D61DE mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006D61E7);  // 006D61E2 call 0x0011D640
    c.eax = 0xCBB3B1A5u;  // 006D61E7 mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 006D61EC push eax
    Push(c, c.ecx);  // 006D61ED push ecx
    c.edx = R32(0x921FDCu);  // 006D61EE mov edx, [0x00921FDC]
    c.ecx = R32(c.edx + 0x858u);  // 006D61F4 mov ecx, [edx+0x858]
    c.eax = c.esp;  // 006D61FA mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006D61FC mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006D6200 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D6207);  // 006D6202 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D6207 add esp, 0x08
    Push(c, 0x81A048u);  // 006D620A push 0x81A048
    c.ecx = c.esp + 0x8u;  // 006D620F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006D6218);  // 006D6213 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006D6218 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x938u);  // 006D621E mov eax, [edx+0x938]
    Push(c, 0x0u);  // 006D6224 push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D6226 push 0xCBB3B1A5
    c.ecx = c.esp + 0xCu;  // 006D622B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D622F push ecx
    Push(c, c.eax);  // 006D6230 push eax
    W32(c.esp + 0x24u, 0x3u);  // 006D6231 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x006D623F);  // 006D6239 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D623F add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006D6242 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006D6246 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006D624F);  // 006D624A call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D624F mov edx, [0x00921FDC]
    c.eax = 0xCBB3B1A5u;  // 006D6255 mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 006D625A push eax
    Push(c, c.ecx);  // 006D625B push ecx
    c.ecx = R32(c.edx + 0x938u);  // 006D625C mov ecx, [edx+0x938]
    c.eax = c.esp;  // 006D6262 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006D6264 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006D6268 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D626F);  // 006D626A call 0x0011E570
    c.edx = R32(0x921FDCu);  // 006D626F mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x8DCu)));  // 006D6275 mov al, byte ptr [edx+0x8DC]
    c.esp = c.esp + 0x8u;  // 006D627B add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006D6280 jz 0x006D628F
        Push(c, 0x3F800000u);  // 006D6282 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x006D628C);  // 006D6287 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006D628C add esp, 0x04
    }
    c.eax = R32(0x921FDCu);  // 006D628F mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8DCu)));  // 006D6294 mov cl, byte ptr [eax+0x8DC]
    if ((c.ecx & 0xFF) != 0) goto loc_006D62BD;  // 006D629C jnz 0x006D62BD
    c.edi = c.edi;  // 006D629E mov edi, edi
loc_006D62A0:
    Push(c, 0x3F800000u);  // 006D62A0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006D62AA);  // 006D62A5 call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 006D62AA mov ecx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8DCu)));  // 006D62B0 mov al, byte ptr [ecx+0x8DC]
    c.esp = c.esp + 0x4u;  // 006D62B6 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_006D62A0;  // 006D62BB jz 0x006D62A0
loc_006D62BD:
    Push(c, 0x7F5AC0u);  // 006D62BD push 0x7F5AC0
    c.ecx = c.esp + 0x8u;  // 006D62C2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006D62CB);  // 006D62C6 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006D62CB mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9FCu);  // 006D62D1 mov eax, [edx+0x9FC]
    Push(c, 0x0u);  // 006D62D7 push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D62D9 push 0xCBB3B1A5
    c.ecx = c.esp + 0xCu;  // 006D62DE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D62E2 push ecx
    Push(c, c.eax);  // 006D62E3 push eax
    W32(c.esp + 0x24u, 0x4u);  // 006D62E4 mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x92220Cu), 0x006D62F2);  // 006D62EC call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D62F2 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006D62F5 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006D62F9 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006D6302);  // 006D62FD call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D6302 mov edx, [0x00921FDC]
    c.eax = 0xCBB3B1A5u;  // 006D6308 mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 006D630D push eax
    Push(c, c.ecx);  // 006D630E push ecx
    c.ecx = R32(c.edx + 0x9FCu);  // 006D630F mov ecx, [edx+0x9FC]
    c.eax = c.esp;  // 006D6315 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006D6317 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006D631B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D6322);  // 006D631D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D6322 add esp, 0x08
    Push(c, 0x81A02Cu);  // 006D6325 push 0x81A02C
    c.ecx = c.esp + 0xCu;  // 006D632A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006D6333);  // 006D632E call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006D6333 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 006D6339 mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 006D633F push 0x00
    Push(c, 0xDFB0A493u);  // 006D6341 push 0xDFB0A493
    c.ecx = c.esp + 0x10u;  // 006D6346 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006D634A push ecx
    Push(c, c.eax);  // 006D634B push eax
    W32(c.esp + 0x24u, 0x5u);  // 006D634C mov dword ptr [esp+0x24], 0x05
    CallAt(c, R32(0x92220Cu), 0x006D635A);  // 006D6354 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D635A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006D635D lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 006D6361 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006D636A);  // 006D6365 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006D636A mov edx, [0x00921FDC]
    c.eax = 0xDFB0A493u;  // 006D6370 mov eax, 0xDFB0A493
    Push(c, c.eax);  // 006D6375 push eax
    Push(c, c.ecx);  // 006D6376 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006D6377 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006D637D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006D637F mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006D6383 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D638A);  // 006D6385 call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 006D638A mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 006D638E add esp, 0x08
    W32(c.fs_base, c.ecx);  // 006D6391 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D6398 pop esi
    c.esp = c.esp + 0x14u;  // 006D6399 add esp, 0x14
    return Ret(c);  // 006D639C ret
}

// BroLvl_mons1_Event5TruckEscape (006DBE80): calls the script interface's GScr_GetVehicleNode ("v_opeltruck_cover_mons", "opel", "targetname", "event5_battle2_escapingTruckPath"), the script interface's ScrVehNode_GetAngles ("event5_battle2_truck1"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, the script interface's GScr_GetEntArray ("event5_battle2_playerAtBattle"), Scr_WaitTillTimeout, Scr_Wait, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_PlaySound ("Mons1_truckEscape_wheelSpin"), the script interface's GScr_PlaySound ("Mons1_event1_jeep_horn"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("MON_E05LAA_SMI_Thattruck"); in an SEH frame, its script strings released
void BroLvl_mons1_Event5TruckEscape(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DBE80 push 0xFFFFFFFF
    Push(c, 0x35FF88u);  // 006DBE82 push 0x35FF88
    c.eax = R32(c.fs_base);  // 006DBE87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DBE8D push eax
    W32(c.fs_base, c.esp);  // 006DBE8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 006DBE95 sub esp, 0x44
    Push(c, c.ebx);  // 006DBE98 push ebx
    Push(c, c.esi);  // 006DBE99 push esi
    Push(c, c.edi);  // 006DBE9A push edi
    Push(c, 0x81A5ACu);  // 006DBE9B push 0x81A5AC
    c.ecx = c.esp + 0x20u;  // 006DBEA0 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006DBEA4 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011EB50, 0x006DBEB1);  // 006DBEAC call 0x0011EB50
    Push(c, 0x80E9E0u);  // 006DBEB1 push 0x80E9E0
    c.ecx = c.esp + 0x1Cu;  // 006DBEB6 lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, 0x0u);  // 006DBEBA mov dword ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011EB50, 0x006DBEC7);  // 006DBEC2 call 0x0011EB50
    SetLow8(c.ebx, 0x1u);  // 006DBEC7 mov bl, 0x01
    Push(c, 0x82DDA8u);  // 006DBEC9 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006DBECE lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 006DBED2 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011EB50, 0x006DBEDB);  // 006DBED6 call 0x0011EB50
    Push(c, 0x81A588u);  // 006DBEDB push 0x81A588
    c.ecx = c.esp + 0x14u;  // 006DBEE0 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 006DBEE4 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011EB50, 0x006DBEEE);  // 006DBEE9 call 0x0011EB50
    Push(c, 0x0u);  // 006DBEEE push 0x00
    Push(c, 0x0u);  // 006DBEF0 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006DBEF2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006DBEF6 push eax
    c.ecx = c.esp + 0x1Cu;  // 006DBEF7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006DBEFB push ecx
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 006DBEFC mov byte ptr [esp+0x68], 0x03
    CallAt(c, R32(0x9221D0u), 0x006DBF07);  // 006DBF01 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006DBF07 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006DBF0A lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.eax);  // 006DBF0E mov [esp+0x0C], eax
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 006DBF12 mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011D640, 0x006DBF1C);  // 006DBF17 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006DBF1C lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006DBF20 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006DBF29);  // 006DBF24 call 0x0011D640
    Push(c, 0x81A570u);  // 006DBF29 push 0x81A570
    c.ecx = c.esp + 0x18u;  // 006DBF2E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006DBF37);  // 006DBF32 call 0x0011EB50
    c.edx = R32(c.esp + 0xCu);  // 006DBF37 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 006DBF3B push edx
    c.eax = c.esp + 0x3Cu;  // 006DBF3C lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006DBF40 push eax
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 006DBF41 mov byte ptr [esp+0x60], 0x04
    CallAt(c, R32(0x922AF8u), 0x006DBF4C);  // 006DBF46 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 006DBF4C mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 006DBF4E mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DBF52 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x14u);  // 006DBF55 mov ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edx);  // 006DBF59 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 006DBF5D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006DBF60 push ecx
    c.edx = c.esp + 0x50u;  // 006DBF61 lea edx, [esp+0x50]
    Push(c, c.edx);  // 006DBF65 push edx
    W32(c.esp + 0x38u, c.eax);  // 006DBF66 mov [esp+0x38], eax
    CallAt(c, R32(0x922AF0u), 0x006DBF70);  // 006DBF6A call [0x00922AF0]
    c.ecx = R32(c.eax);  // 006DBF70 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006DBF72 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DBF76 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 006DBF79 mov ecx, [0x00921FDC]
    W32(c.esp + 0x40u, c.edx);  // 006DBF7F mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 006DBF83 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 006DBF86 mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0xA54u);  // 006DBF8A mov eax, [ecx+0xA54]
    Push(c, c.eax);  // 006DBF90 push eax
    c.edx = c.esp + 0x34u;  // 006DBF91 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006DBF95 push edx
    c.eax = c.esp + 0x44u;  // 006DBF96 lea eax, [esp+0x44]
    Push(c, c.eax);  // 006DBF9A push eax
    c.ecx = c.esp + 0x34u;  // 006DBF9B lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006DBF9F push ecx
    c.edx = c.esp + 0x34u;  // 006DBFA0 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006DBFA4 push edx
    c.eax = c.esp + 0x40u;  // 006DBFA5 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006DBFA9 push eax
    CallAt(c, R32(0x9222FCu), 0x006DBFB0);  // 006DBFAA call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 006DBFB0 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 006DBFB3 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006DBFB7 mov esi, eax
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006DBFB9 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006DBFC2);  // 006DBFBD call 0x0011D640
    Push(c, 0x81A550u);  // 006DBFC2 push 0x81A550
    c.ecx = c.esp + 0x18u;  // 006DBFC7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006DBFD0);  // 006DBFCB call 0x0011EB50
    Push(c, 0x0u);  // 006DBFD0 push 0x00
    Push(c, 0x0u);  // 006DBFD2 push 0x00
    Push(c, 0x0u);  // 006DBFD4 push 0x00
    c.ecx = c.esp + 0x20u;  // 006DBFD6 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006DBFDA push 0xD786B4C
    Push(c, c.ecx);  // 006DBFDF push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 006DBFE0 mov byte ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221C4u), 0x006DBFEB);  // 006DBFE5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006DBFEB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006DBFEE lea ecx, [esp+0x14]
    c.edi = c.eax;  // 006DBFF2 mov edi, eax
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006DBFF4 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006DBFFD);  // 006DBFF8 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006DBFFD mov eax, 0xE2A210CF
    Push(c, 0x41400000u);  // 006DC002 push 0x41400000
    Push(c, c.eax);  // 006DC007 push eax
    Push(c, c.ecx);  // 006DC008 push ecx
    c.eax = c.esp;  // 006DC009 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006DC00B mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 006DC00F mov [eax], edi
    CallAt(c, 0x0011E5E0, 0x006DC016);  // 006DC011 call 0x0011E5E0
    Push(c, 0x40A00000u);  // 006DC016 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006DC020);  // 006DC01B call 0x0011E4F0
    c.edx = c.esp + 0x1Cu;  // 006DC020 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006DC024 push edx
    Push(c, c.esi);  // 006DC025 push esi
    CallAt(c, R32(0x92287Cu), 0x006DC02C);  // 006DC026 call [0x0092287C]
    Push(c, c.esi);  // 006DC02C push esi
    CallAt(c, R32(0x922880u), 0x006DC033);  // 006DC02D call [0x00922880]
    c.esp = c.esp + 0x1Cu;  // 006DC033 add esp, 0x1C
    Push(c, 0x81A534u);  // 006DC036 push 0x81A534
    c.ecx = c.esp + 0x18u;  // 006DC03B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006DC044);  // 006DC03F call 0x0011EB50
    Push(c, 0x0u);  // 006DC044 push 0x00
    Push(c, 0x0u);  // 006DC046 push 0x00
    Push(c, 0x0u);  // 006DC048 push 0x00
    c.eax = c.esp + 0x20u;  // 006DC04A lea eax, [esp+0x20]
    Push(c, c.eax);  // 006DC04E push eax
    Push(c, c.esi);  // 006DC04F push esi
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 006DC050 mov byte ptr [esp+0x6C], 0x06
    CallAt(c, R32(0x9221DCu), 0x006DC05B);  // 006DC055 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006DC05B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006DC05E lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006DC062 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006DC06B);  // 006DC066 call 0x0011D640
    c.edi = 0u;  // 006DC06B xor edi, edi
    c.ecx = c.ecx;  // 006DC06D lea ecx, [ecx]
loc_006DC070:
    Push(c, 0x81A51Cu);  // 006DC070 push 0x81A51C
    c.ecx = c.esp + 0x18u;  // 006DC075 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006DC07E);  // 006DC079 call 0x0011EB50
    Push(c, 0x0u);  // 006DC07E push 0x00
    Push(c, 0x0u);  // 006DC080 push 0x00
    Push(c, 0x0u);  // 006DC082 push 0x00
    c.ecx = c.esp + 0x20u;  // 006DC084 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006DC088 push ecx
    Push(c, c.esi);  // 006DC089 push esi
    W8(c.esp + 0x6Cu, uint8_t(0x7u));  // 006DC08A mov byte ptr [esp+0x6C], 0x07
    CallAt(c, R32(0x9221DCu), 0x006DC095);  // 006DC08F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006DC095 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006DC098 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006DC09C mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006DC0A5);  // 006DC0A0 call 0x0011D640
    Push(c, 0x40000000u);  // 006DC0A5 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006DC0AF);  // 006DC0AA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DC0AF add esp, 0x04
    c.edi = c.edi + 1u;  // 006DC0B2 inc edi
    c.eax = 0u;  // 006DC0B3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x2u)) ? 1u : 0u);  // 006DC0B8 setl al
    if (c.eax != 0) goto loc_006DC070;  // 006DC0BD jnz 0x006DC070
    Push(c, 0x81A500u);  // 006DC0BF push 0x81A500
    c.ecx = c.esp + 0x18u;  // 006DC0C4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006DC0CD);  // 006DC0C8 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DC0CD mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x938u);  // 006DC0D3 mov eax, [edx+0x938]
    Push(c, 0x0u);  // 006DC0D9 push 0x00
    Push(c, 0x0u);  // 006DC0DB push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006DC0DD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006DC0E1 push ecx
    Push(c, c.eax);  // 006DC0E2 push eax
    W8(c.esp + 0x68u, uint8_t(0x8u));  // 006DC0E3 mov byte ptr [esp+0x68], 0x08
    CallAt(c, R32(0x92220Cu), 0x006DC0EE);  // 006DC0E8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DC0EE add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006DC0F1 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006DC0F5 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006DC0FE);  // 006DC0F9 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006DC0FE lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006DC102 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006DC10C);  // 006DC107 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006DC10C lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 006DC110 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DC11D);  // 006DC118 call 0x0011D640
    c.ecx = R32(c.esp + 0x50u);  // 006DC11D mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 006DC121 pop edi
    c.esi = Pop(c);  // 006DC122 pop esi
    W32(c.fs_base, c.ecx);  // 006DC123 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006DC12A pop ebx
    c.esp = c.esp + 0x50u;  // 006DC12B add esp, 0x50
    return Ret(c);  // 006DC12E ret
}

// BroLvl_mons1_EndOn_RandomFloatRange_script_origin_6DC830 (006DC830): calls the script interface's Scr_EndOn, the script interface's Scr_RandomFloatRange, _ftol, the script interface's Scr_RandomFloatRange, _ftol, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin, the script interface's GScr_LocationalTraceSurface, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's GScr_Delete, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_mons1_EndOn_RandomFloatRange_script_origin_6DC830(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006DC830 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006DC836 push 0xFFFFFFFF
    Push(c, 0x360053u);  // 006DC838 push 0x360053
    Push(c, c.eax);  // 006DC83D push eax
    c.eax = R32(0x921FDCu);  // 006DC83E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006DC843 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xD8u;  // 006DC84A sub esp, 0xD8
    ua = c.eax;
    Push(c, c.ebx);  // 006DC852 push ebx
    Push(c, c.esi);  // 006DC853 push esi
    Push(c, c.edi);  // 006DC854 push edi
    if (ua != 0) {  // 006DC855 jz 0x006DC85C
        c.eax = c.eax + 0x4u;  // 006DC857 add eax, 0x04
        goto loc_006DC85E;  // 006DC85A jmp 0x006DC85E
    }
    c.eax = 0u;  // 006DC85C xor eax, eax
loc_006DC85E:
    c.eax = R32(c.eax);  // 006DC85E mov eax, [eax]
    Push(c, 0x19FB3AFBu);  // 006DC860 push 0x19FB3AFB
    Push(c, c.eax);  // 006DC865 push eax
    CallAt(c, R32(0x922188u), 0x006DC86C);  // 006DC866 call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 006DC86C movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 006DC874 add esp, 0x08
    Push(c, 0x0u);  // 006DC877 push 0x00
    c.ecx = c.esp + 0x9Cu;  // 006DC879 lea ecx, [esp+0x9C]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 006DC880 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 006DC889 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 006DC892 movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, 0x0u);  // 006DC89B mov dword ptr [esp+0x8C], 0x00
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 006DC8A6 movss [esp+0x90], xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 006DC8AF movss [esp+0x94], xmm0
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 006DC8B8 movss [esp+0x98], xmm0
    CallAt(c, 0x0011D5D0, 0x006DC8C6);  // 006DC8C1 call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EB8u));  // 006DC8C6 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0xECu, 0x0u);  // 006DC8CE mov dword ptr [esp+0xEC], 0x00
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006DC8D9 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006DC8DF movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006DC8E5 movss [esp+0x14], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006DC8EB movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006DC8F1 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006DC8F7 movss [esp+0x34], xmm0
    SetLow8(c.ebx, 0x1u);  // 006DC8FD mov bl, 0x01
loc_006DC900:
    Push(c, 0x43800000u);  // 006DC900 push 0x43800000
    Push(c, 0xC3800000u);  // 006DC905 push 0xC3800000
    CallAt(c, R32(0x922238u), 0x006DC910);  // 006DC90A call [0x00922238]
    CallAt(c, 0x001F0BF4, 0x006DC915);  // 006DC910 call 0x001F0BF4
    Push(c, 0x43800000u);  // 006DC915 push 0x43800000
    Push(c, 0xC3800000u);  // 006DC91A push 0xC3800000
    c.esi = c.eax;  // 006DC91F mov esi, eax
    CallAt(c, R32(0x922238u), 0x006DC927);  // 006DC921 call [0x00922238]
    CallAt(c, 0x001F0BF4, 0x006DC92C);  // 006DC927 call 0x001F0BF4
    c.edi = c.eax;  // 006DC92C mov edi, eax
    c.eax = R32(0x921FDCu);  // 006DC92E mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x7F8u);  // 006DC933 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 006DC939 push ecx
    c.edx = c.esp + 0xECu;  // 006DC93A lea edx, [esp+0xEC]
    Push(c, c.edx);  // 006DC941 push edx
    CallAt(c, R32(0x922BA0u), 0x006DC948);  // 006DC942 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006DC948 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 006DC94A movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0xB4u, c.ecx);  // 006DC952 mov [esp+0xB4], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DC959 mov edx, [eax+0x04]
    W32(c.esp + 0xB8u, c.edx);  // 006DC95C mov [esp+0xB8], edx
    c.eax = R32(c.eax + 0x8u);  // 006DC963 mov eax, [eax+0x08]
    c.ecx = c.esp + 0xB4u;  // 006DC966 lea ecx, [esp+0xB4]
    Push(c, c.ecx);  // 006DC96D push ecx
    c.edx = c.esp + 0x3Cu;  // 006DC96E lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006DC972 push edx
    W32(c.esp + 0xC4u, c.eax);  // 006DC973 mov [esp+0xC4], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006DC97A movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006DC980 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006DC986 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922290u), 0x006DC992);  // 006DC98C call [0x00922290]
    c.eax = R32(c.esp + 0x40u);  // 006DC992 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 006DC996 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 006DC99A mov edx, [esp+0x48]
    LoadSS(c, 1, R32(0x7F65B4u));  // 006DC99E movss xmm1, dword ptr [0x007F65B4]
    W32(c.esp + 0x8Cu, c.eax);  // 006DC9A6 mov [esp+0x8C], eax
    c.eax = R32(0x921FDCu);  // 006DC9AD mov eax, [0x00921FDC]
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 006DC9B2 movss xmm0, dword ptr [esp+0x8C]
    W32(c.esp + 0x90u, c.ecx);  // 006DC9BB mov [esp+0x90], ecx
    c.ecx = R32(c.eax + 0x7F8u);  // 006DC9C2 mov ecx, [eax+0x7F8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 006DC9C8 mulss xmm0, xmm1
    W32(c.esp + 0x94u, c.edx);  // 006DC9CC mov [esp+0x94], edx
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 006DC9D3 movss [esp+0xC8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 006DC9DC movss xmm0, dword ptr [esp+0x90]
    Push(c, c.ecx);  // 006DC9E5 push ecx
    c.edx = c.esp + 0xE4u;  // 006DC9E6 lea edx, [esp+0xE4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 006DC9ED mulss xmm0, xmm1
    Push(c, c.edx);  // 006DC9F1 push edx
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 006DC9F2 movss [esp+0xD4], xmm0
    CallAt(c, R32(0x922B20u), 0x006DCA01);  // 006DC9FB call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DCA01 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006DCA03 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DCA06 mov eax, [eax+0x08]
    LoadSS(c, 3, R32(0x83EBF4u));  // 006DCA09 movss xmm3, dword ptr [0x0083EBF4]
    W32(c.esp + 0x88u, c.ecx);  // 006DCA11 mov [esp+0x88], ecx
    LoadSS(c, 2, R32(c.esp + 0x88u));  // 006DCA18 movss xmm2, dword ptr [esp+0x88]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0xD0u));  // 006DCA21 addss xmm2, [esp+0xD0]
    W32(c.esp + 0x8Cu, c.edx);  // 006DCA2A mov [esp+0x8C], edx
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 006DCA31 movss xmm0, dword ptr [esp+0x8C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xD4u));  // 006DCA3A addss xmm0, [esp+0xD4]
    W32(c.esp + 0x90u, c.eax);  // 006DCA43 mov [esp+0x90], eax
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 006DCA4A movss xmm1, dword ptr [esp+0x90]
    W32(c.esp + 0x7Cu, c.xmm[2].u[0]);  // 006DCA53 movss [esp+0x7C], xmm2
    c.ecx = R32(c.esp + 0x7Cu);  // 006DCA59 mov ecx, [esp+0x7C]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 006DCA5D movss [esp+0x80], xmm0
    c.edx = R32(c.esp + 0x80u);  // 006DCA66 mov edx, [esp+0x80]
    W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 006DCA6D movss [esp+0x84], xmm1
    c.eax = R32(c.esp + 0x84u);  // 006DCA76 mov eax, [esp+0x84]
    W32(c.esp + 0x34u, c.ecx);  // 006DCA7D mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 006DCA81 mov [esp+0x38], edx
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 006DCA85 movss xmm2, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 006DCA8B mov [esp+0x3C], eax
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 006DCA8F movss xmm1, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 006DCA95 cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 006DCA99 addss xmm0, [esp+0x34]
    c.xmm[4].f[0] = float(int32_t(c.edi));  // 006DCA9F cvtsi2ss xmm4, edi
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 006DCAA3 addss xmm1, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 006DCAA7 addss xmm2, xmm4
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006DCAAB movss [esp+0x60], xmm0
    c.ecx = R32(c.esp + 0x60u);  // 006DCAB1 mov ecx, [esp+0x60]
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 006DCAB5 movss [esp+0x68], xmm1
    c.eax = R32(c.esp + 0x68u);  // 006DCABB mov eax, [esp+0x68]
    W32(c.esp + 0x34u, c.ecx);  // 006DCABF mov [esp+0x34], ecx
    W32(c.esp + 0x3Cu, c.eax);  // 006DCAC3 mov [esp+0x3C], eax
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 006DCAC7 movss xmm1, dword ptr [esp+0x3C]
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 006DCACD movss [esp+0x64], xmm2
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 006DCAD3 movss xmm2, dword ptr [esp+0x34]
    c.edx = R32(c.esp + 0x64u);  // 006DCAD9 mov edx, [esp+0x64]
    c.xmm[0] = c.xmm[1];  // 006DCADD movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 006DCAE0 subss xmm0, xmm3
    W32(c.esp + 0x38u, c.edx);  // 006DCAE4 mov [esp+0x38], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 006DCAE8 subss xmm0, xmm3
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 006DCAEC movss [esp+0x70], xmm2
    c.ecx = R32(c.esp + 0x70u);  // 006DCAF2 mov ecx, [esp+0x70]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 006DCAF6 addss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006DCAFA movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x54u, c.ecx);  // 006DCB00 mov [esp+0x54], ecx
    c.ecx = R32(0x922E84u);  // 006DCB04 mov ecx, [0x00922E84]
    Push(c, c.ecx);  // 006DCB0A push ecx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 006DCB0B movss [esp+0x78], xmm0
    c.edx = R32(c.esp + 0x78u);  // 006DCB11 mov edx, [esp+0x78]
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 006DCB15 movss [esp+0x7C], xmm1
    c.eax = R32(c.esp + 0x7Cu);  // 006DCB1B mov eax, [esp+0x7C]
    W32(c.esp + 0x5Cu, c.edx);  // 006DCB1F mov [esp+0x5C], edx
    Push(c, 0x0u);  // 006DCB23 push 0x00
    c.edx = c.esp + 0x5Cu;  // 006DCB25 lea edx, [esp+0x5C]
    W32(c.esp + 0x64u, c.eax);  // 006DCB29 mov [esp+0x64], eax
    Push(c, c.edx);  // 006DCB2D push edx
    c.eax = c.esp + 0x40u;  // 006DCB2E lea eax, [esp+0x40]
    Push(c, c.eax);  // 006DCB32 push eax
    c.ecx = c.esp + 0xB0u;  // 006DCB33 lea ecx, [esp+0xB0]
    Push(c, c.ecx);  // 006DCB3A push ecx
    CallAt(c, R32(0x922414u), 0x006DCB41);  // 006DCB3B call [0x00922414]
    c.esp = c.esp + 0x3Cu;  // 006DCB41 add esp, 0x3C
    c.edx = c.esp + 0x98u;  // 006DCB44 lea edx, [esp+0x98]
    Push(c, c.edx);  // 006DCB4B push edx
    c.ecx = c.esp + 0x48u;  // 006DCB4C lea ecx, [esp+0x48]
    CallAt(c, 0x0011D5E0, 0x006DCB55);  // 006DCB50 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x80u);  // 006DCB55 mov ecx, [esp+0x80]
    c.eax = R32(c.esp + 0x7Cu);  // 006DCB5C mov eax, [esp+0x7C]
    c.edx = R32(c.esp + 0x84u);  // 006DCB60 mov edx, [esp+0x84]
    W32(c.esp + 0x10u, c.ecx);  // 006DCB67 mov [esp+0x10], ecx
    Push(c, 0x83AB88u);  // 006DCB6B push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 006DCB70 lea ecx, [esp+0x1C]
    W8(c.esp + 0xF0u, uint8_t((c.ebx & 0xFF)));  // 006DCB74 mov byte ptr [esp+0xF0], bl
    W32(c.esp + 0x10u, c.eax);  // 006DCB7B mov [esp+0x10], eax
    W32(c.esp + 0x18u, c.edx);  // 006DCB7F mov [esp+0x18], edx
    CallAt(c, 0x0011EB50, 0x006DCB88);  // 006DCB83 call 0x0011EB50
    Push(c, 0x0u);  // 006DCB88 push 0x00
    c.eax = c.esp + 0x10u;  // 006DCB8A lea eax, [esp+0x10]
    Push(c, c.eax);  // 006DCB8E push eax
    c.ecx = c.esp + 0x20u;  // 006DCB8F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006DCB93 push ecx
    W8(c.esp + 0xF8u, uint8_t(0x2u));  // 006DCB94 mov byte ptr [esp+0xF8], 0x02
    CallAt(c, R32(0x9222F0u), 0x006DCBA2);  // 006DCB9C call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006DCBA2 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 006DCBA5 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 006DCBA9 mov esi, eax
    W8(c.esp + 0xECu, uint8_t((c.ebx & 0xFF)));  // 006DCBAB mov byte ptr [esp+0xEC], bl
    CallAt(c, 0x0011D640, 0x006DCBB7);  // 006DCBB2 call 0x0011D640
    Push(c, 0x7F7C7Cu);  // 006DCBB7 push 0x7F7C7C
    c.ecx = c.esp + 0x20u;  // 006DCBBC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006DCBC5);  // 006DCBC0 call 0x0011EB50
    Push(c, 0x0u);  // 006DCBC5 push 0x00
    Push(c, 0x0u);  // 006DCBC7 push 0x00
    Push(c, 0x0u);  // 006DCBC9 push 0x00
    c.edx = c.esp + 0x28u;  // 006DCBCB lea edx, [esp+0x28]
    Push(c, c.edx);  // 006DCBCF push edx
    Push(c, c.esi);  // 006DCBD0 push esi
    W8(c.esp + 0x100u, uint8_t(0x3u));  // 006DCBD1 mov byte ptr [esp+0x100], 0x03
    CallAt(c, R32(0x9221DCu), 0x006DCBDF);  // 006DCBD9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006DCBDF add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006DCBE2 lea ecx, [esp+0x1C]
    W8(c.esp + 0xECu, uint8_t((c.ebx & 0xFF)));  // 006DCBE6 mov byte ptr [esp+0xEC], bl
    CallAt(c, 0x0011D640, 0x006DCBF2);  // 006DCBED call 0x0011D640
    c.eax = R32(0x921FFCu);  // 006DCBF2 mov eax, [0x00921FFC]
    Push(c, c.eax);  // 006DCBF7 push eax
    c.ecx = c.esp + 0xD0u;  // 006DCBF8 lea ecx, [esp+0xD0]
    Push(c, c.ecx);  // 006DCBFF push ecx
    CallAt(c, R32(0x922B20u), 0x006DCC06);  // 006DCC00 call [0x00922B20]
    c.edx = R32(c.eax);  // 006DCC06 mov edx, [eax]
    W32(c.esp + 0xBCu, c.edx);  // 006DCC08 mov [esp+0xBC], edx
    c.ecx = R32(c.eax + 0x4u);  // 006DCC0F mov ecx, [eax+0x04]
    W32(c.esp + 0xC0u, c.ecx);  // 006DCC12 mov [esp+0xC0], ecx
    c.edx = R32(c.eax + 0x8u);  // 006DCC19 mov edx, [eax+0x08]
    Push(c, 0x44834000u);  // 006DCC1C push 0x44834000
    c.eax = c.esp + 0xC0u;  // 006DCC21 lea eax, [esp+0xC0]
    Push(c, c.eax);  // 006DCC28 push eax
    Push(c, 0x3F99999Au);  // 006DCC29 push 0x3F99999A
    Push(c, 0x3E99999Au);  // 006DCC2E push 0x3E99999A
    W32(c.esp + 0xD4u, c.edx);  // 006DCC33 mov [esp+0xD4], edx
    CallAt(c, R32(0x922444u), 0x006DCC40);  // 006DCC3A call [0x00922444]
    Push(c, 0x3FD9999Au);  // 006DCC40 push 0x3FD9999A
    Push(c, 0x3F4CCCCDu);  // 006DCC45 push 0x3F4CCCCD
    CallAt(c, R32(0x922238u), 0x006DCC50);  // 006DCC4A call [0x00922238]
    FstpF(c, c.esp + 0x1Cu);  // 006DCC50 fstp [esp+0x1C]
    c.esp = c.esp + 0x1Cu;  // 006DCC54 add esp, 0x1C
    CallAt(c, 0x0011E4F0, 0x006DCC5C);  // 006DCC57 call 0x0011E4F0
    Push(c, c.esi);  // 006DCC5C push esi
    CallAt(c, R32(0x922540u), 0x006DCC63);  // 006DCC5D call [0x00922540]
    Push(c, 0x3FC00000u);  // 006DCC63 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x006DCC6D);  // 006DCC68 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006DCC6D add esp, 0x0C
    c.ecx = c.esp + 0x44u;  // 006DCC70 lea ecx, [esp+0x44]
    W8(c.esp + 0xECu, uint8_t(0x0u));  // 006DCC74 mov byte ptr [esp+0xEC], 0x00
    CallAt(c, 0x0011D640, 0x006DCC81);  // 006DCC7C call 0x0011D640
    goto loc_006DC900;  // 006DCC81 jmp 0x006DC900
}

// BroLvl_mons1_Event11HawkinsLetsGo (006E5360): calls Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E11L06_HAW_LetsGoOnMe"), Scr_WaitTill, the script interface's GScr_ConnectPaths, Scr_WaitTill, the script interface's GScr_GetTagOrigin ("Bip01 R Clavicle"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("play_BG_MX_MON_Hawkins"), the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's GScr_GetTagOrigin ("Bip01 L Clavicle"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrField_hasweapon, BroScr_PutGunInHand (notify hashes 0xFFFFFFFF, 0xCBB3B1A5); in an SEH frame, its script strings released
void BroLvl_mons1_Event11HawkinsLetsGo(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E5360 push 0xFFFFFFFF
    Push(c, 0x3608D4u);  // 006E5362 push 0x3608D4
    c.eax = R32(c.fs_base);  // 006E5367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E536D push eax
    W32(c.fs_base, c.esp);  // 006E536E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006E5375 sub esp, 0x10
    Push(c, c.esi);  // 006E5378 push esi
    c.esi = R32(c.esp + 0x24u);  // 006E5379 mov esi, [esp+0x24]
    Push(c, c.edi);  // 006E537D push edi
    c.eax = 0x5E54C27u;  // 006E537E mov eax, 0x5E54C27
    Push(c, c.eax);  // 006E5383 push eax
    Push(c, c.ecx);  // 006E5384 push ecx
    c.eax = c.esp;  // 006E5385 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006E5387 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006E538B mov [eax], esi
    CallAt(c, 0x0011E570, 0x006E5392);  // 006E538D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006E5392 add esp, 0x08
    Push(c, 0x81AC98u);  // 006E5395 push 0x81AC98
    c.ecx = c.esp + 0x2Cu;  // 006E539A lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006E53A3);  // 006E539E call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006E53A3 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006E53A8 mov eax, [eax+0xA78]
    c.edi = 0u;  // 006E53AE xor edi, edi
    Push(c, c.edi);  // 006E53B0 push edi
    Push(c, 0xCBB3B1A5u);  // 006E53B1 push 0xCBB3B1A5
    c.ecx = c.esp + 0x30u;  // 006E53B6 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006E53BA push ecx
    Push(c, c.eax);  // 006E53BB push eax
    W32(c.esp + 0x30u, c.edi);  // 006E53BC mov [esp+0x30], edi
    CallAt(c, R32(0x92220Cu), 0x006E53C6);  // 006E53C0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006E53C6 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 006E53C9 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006E53CD mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E53DA);  // 006E53D5 call 0x0011D640
    c.eax = 0xCFC5CEF4u;  // 006E53DA mov eax, 0xCFC5CEF4
    Push(c, c.eax);  // 006E53DF push eax
    Push(c, c.ecx);  // 006E53E0 push ecx
    c.eax = c.esp;  // 006E53E1 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006E53E3 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006E53E7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006E53EE);  // 006E53E9 call 0x0011E570
    c.edx = R32(c.esp + 0x34u);  // 006E53EE mov edx, [esp+0x34]
    Push(c, c.edx);  // 006E53F2 push edx
    CallAt(c, R32(0x922574u), 0x006E53F9);  // 006E53F3 call [0x00922574]
    c.esp = c.esp + 0xCu;  // 006E53F9 add esp, 0x0C
    c.eax = 0xE0B65B81u;  // 006E53FC mov eax, 0xE0B65B81
    Push(c, c.eax);  // 006E5401 push eax
    Push(c, c.ecx);  // 006E5402 push ecx
    c.eax = c.esp;  // 006E5403 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006E5405 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006E5409 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006E5410);  // 006E540B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006E5410 add esp, 0x08
    Push(c, 0x81AC84u);  // 006E5413 push 0x81AC84
    c.ecx = c.esp + 0x2Cu;  // 006E5418 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006E5421);  // 006E541C call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006E5421 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x28u;  // 006E5429 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006E542D push eax
    c.ecx = c.esp + 0x10u;  // 006E542E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006E5432 push ecx
    Push(c, c.esi);  // 006E5433 push esi
    W32(c.esp + 0x2Cu, 0x1u);  // 006E5434 mov dword ptr [esp+0x2C], 0x01
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006E543C movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006E5442 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E5448 movss [esp+0x20], xmm0
    CallAt(c, R32(0x92261Cu), 0x006E5454);  // 006E544E call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 006E5454 add esp, 0x0C
    c.ecx = c.esp + 0x28u;  // 006E5457 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006E545B mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E5468);  // 006E5463 call 0x0011D640
    Push(c, 0x18u);  // 006E5468 push 0x18
    CallAt(c, R32(0x922928u), 0x006E5470);  // 006E546A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006E5470 add esp, 0x04
    if (c.eax != c.edi) {  // 006E5475 jz 0x006E54A0
        c.ecx = R32(c.esp + 0xCu);  // 006E5477 mov ecx, [esp+0x0C]
        c.edx = c.eax + 0xCu;  // 006E547B lea edx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 006E547E mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x6D6750u);  // 006E5484 mov dword ptr [eax+0x04], 0x6D6750
        W32(c.eax + 0x8u, c.esi);  // 006E548B mov [eax+0x08], esi
        W32(c.edx, c.ecx);  // 006E548E mov [edx], ecx
        c.ecx = R32(c.esp + 0x10u);  // 006E5490 mov ecx, [esp+0x10]
        W32(c.edx + 0x4u, c.ecx);  // 006E5494 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x14u);  // 006E5497 mov ecx, [esp+0x14]
        W32(c.edx + 0x8u, c.ecx);  // 006E549B mov [edx+0x08], ecx
        goto loc_006E54A2;  // 006E549E jmp 0x006E54A2
    }
    c.eax = 0u;  // 006E54A0 xor eax, eax
loc_006E54A2:
    Push(c, c.edi);  // 006E54A2 push edi
    Push(c, c.eax);  // 006E54A3 push eax
    Push(c, c.esi);  // 006E54A4 push esi
    Push(c, c.edi);  // 006E54A5 push edi
    Push(c, c.edi);  // 006E54A6 push edi
    Push(c, c.edi);  // 006E54A7 push edi
    CallAt(c, R32(0x92216Cu), 0x006E54AE);  // 006E54A8 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 006E54AE mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 006E54B3 add esp, 0x18
    if (c.eax != c.edi) {  // 006E54B8 jz 0x006E54BD
        c.edi = c.eax + 0x4u;  // 006E54BA lea edi, [eax+0x04]
    }
    c.edx = c.esp + 0x28u;  // 006E54BD lea edx, [esp+0x28]
    Push(c, 0x81AC6Cu);  // 006E54C1 push 0x81AC6C
    Push(c, c.edx);  // 006E54C6 push edx
    CallAt(c, 0x0011D890, 0x006E54CC);  // 006E54C7 call 0x0011D890
    c.eax = R32(c.eax);  // 006E54CC mov eax, [eax]
    c.ecx = R32(c.edi);  // 006E54CE mov ecx, [edi]
    Push(c, c.eax);  // 006E54D0 push eax
    Push(c, c.ecx);  // 006E54D1 push ecx
    CallAt(c, R32(0x9221A4u), 0x006E54D8);  // 006E54D2 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006E54D8 add esp, 0x10
    c.eax = 0xE0B65B82u;  // 006E54DB mov eax, 0xE0B65B82
    Push(c, c.eax);  // 006E54E0 push eax
    Push(c, c.ecx);  // 006E54E1 push ecx
    c.eax = c.esp;  // 006E54E2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006E54E4 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006E54E8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006E54EF);  // 006E54EA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006E54EF add esp, 0x08
    Push(c, 0x7F9D10u);  // 006E54F2 push 0x7F9D10
    c.ecx = c.esp + 0x2Cu;  // 006E54F7 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006E5500);  // 006E54FB call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006E5500 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x28u;  // 006E5508 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006E550C push eax
    c.ecx = c.esp + 0x10u;  // 006E550D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006E5511 push ecx
    Push(c, c.esi);  // 006E5512 push esi
    W32(c.esp + 0x2Cu, 0x2u);  // 006E5513 mov dword ptr [esp+0x2C], 0x02
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006E551B movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006E5521 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E5527 movss [esp+0x20], xmm0
    CallAt(c, R32(0x92261Cu), 0x006E5533);  // 006E552D call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 006E5533 add esp, 0x0C
    c.ecx = c.esp + 0x28u;  // 006E5536 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006E553A mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E5547);  // 006E5542 call 0x0011D640
    Push(c, 0x18u);  // 006E5547 push 0x18
    CallAt(c, R32(0x922928u), 0x006E554F);  // 006E5549 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006E554F add esp, 0x04
    if (c.eax != 0) {  // 006E5554 jz 0x006E557F
        c.ecx = R32(c.esp + 0xCu);  // 006E5556 mov ecx, [esp+0x0C]
        c.edx = c.eax + 0xCu;  // 006E555A lea edx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 006E555D mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x6D6750u);  // 006E5563 mov dword ptr [eax+0x04], 0x6D6750
        W32(c.eax + 0x8u, c.esi);  // 006E556A mov [eax+0x08], esi
        W32(c.edx, c.ecx);  // 006E556D mov [edx], ecx
        c.ecx = R32(c.esp + 0x10u);  // 006E556F mov ecx, [esp+0x10]
        W32(c.edx + 0x4u, c.ecx);  // 006E5573 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x14u);  // 006E5576 mov ecx, [esp+0x14]
        W32(c.edx + 0x8u, c.ecx);  // 006E557A mov [edx+0x08], ecx
        goto loc_006E5581;  // 006E557D jmp 0x006E5581
    }
    c.eax = 0u;  // 006E557F xor eax, eax
loc_006E5581:
    Push(c, 0x0u);  // 006E5581 push 0x00
    Push(c, c.eax);  // 006E5583 push eax
    Push(c, c.esi);  // 006E5584 push esi
    Push(c, 0x0u);  // 006E5585 push 0x00
    Push(c, 0x0u);  // 006E5587 push 0x00
    Push(c, 0x0u);  // 006E5589 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E5591);  // 006E558B call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 006E5591 mov edx, [0x00921FDC]
    c.ecx = R32(c.edx + 0xA78u);  // 006E5597 mov ecx, [edx+0xA78]
    c.esp = c.esp + 0x14u;  // 006E559D add esp, 0x14
    c.eax = c.esp;  // 006E55A0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006E55A2 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006E55A6 mov [eax], ecx
    CallAt(c, 0x001951F0, 0x006E55AD);  // 006E55A8 call 0x001951F0
    W32(c.eax, 0x0u);  // 006E55AD mov dword ptr [eax], 0x00
    c.edx = R32(0x921FDCu);  // 006E55B3 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 006E55B9 add esp, 0x04
    c.eax = 0x36B1A5u;  // 006E55BC mov eax, 0x36B1A5
    Push(c, c.eax);  // 006E55C1 push eax
    Push(c, c.ecx);  // 006E55C2 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006E55C3 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006E55C9 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006E55CB mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 006E55CF mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x006E55D6);  // 006E55D1 call 0x001AD3F0
    c.ecx = R32(c.esp + 0x20u);  // 006E55D6 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 006E55DA add esp, 0x08
    c.edi = Pop(c);  // 006E55DD pop edi
    W32(c.fs_base, c.ecx);  // 006E55DE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E55E5 pop esi
    c.esp = c.esp + 0x1Cu;  // 006E55E6 add esp, 0x1C
    return Ret(c);  // 006E55E9 ret
}

// BroLvl_mons1_PlaneCrash (006E5B70): calls Scr_Wait, the script interface's GScr_GetEntArray ("plane_crash_dist"), DynArray_Resize, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, DynArray_Resize ("fire_trail"), the script interface's GScr_PlaySound, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_MoveTo, DynArray_Resize, ScrWait_NotifyName ("movedone"), DynArray_Resize, the script interface's GScr_Delete (2 times), Scr_Free; sets to 1 the bytes +0x50, +0x50 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_PlaneCrash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E5B70 push 0xFFFFFFFF
    Push(c, 0x36093Cu);  // 006E5B72 push 0x36093C
    c.eax = R32(c.fs_base);  // 006E5B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E5B7D push eax
    W32(c.fs_base, c.esp);  // 006E5B7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006E5B85 sub esp, 0x38
    Push(c, c.ebx);  // 006E5B88 push ebx
    Push(c, c.ebp);  // 006E5B89 push ebp
    Push(c, c.esi);  // 006E5B8A push esi
    Push(c, c.edi);  // 006E5B8B push edi
    Push(c, 0x41F00000u);  // 006E5B8C push 0x41F00000
    CallAt(c, 0x0011E4F0, 0x006E5B96);  // 006E5B91 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006E5B96 add esp, 0x04
    Push(c, 0x81ACCCu);  // 006E5B99 push 0x81ACCC
    c.ecx = c.esp + 0x1Cu;  // 006E5B9E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006E5BA7);  // 006E5BA2 call 0x0011EB50
    c.edi = 0u;  // 006E5BA7 xor edi, edi
    Push(c, c.edi);  // 006E5BA9 push edi
    Push(c, c.edi);  // 006E5BAA push edi
    Push(c, c.edi);  // 006E5BAB push edi
    c.eax = c.esp + 0x24u;  // 006E5BAC lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006E5BB0 push 0xD786B4C
    Push(c, c.eax);  // 006E5BB5 push eax
    W32(c.esp + 0x64u, c.edi);  // 006E5BB6 mov [esp+0x64], edi
    CallAt(c, R32(0x9221C4u), 0x006E5BC0);  // 006E5BBA call [0x009221C4]
    c.esi = c.eax;  // 006E5BC0 mov esi, eax
    c.esp = c.esp + 0x14u;  // 006E5BC2 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006E5BC5 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.esi);  // 006E5BC9 mov [esp+0x14], esi
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006E5BCD mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E5BDA);  // 006E5BD5 call 0x0011D640
    c.ebp = 0u;  // 006E5BDA xor ebp, ebp
    W32(c.esp + 0x24u, c.edi);  // 006E5BDC mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 006E5BE0 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.ebp);  // 006E5BE4 mov [esp+0x2C], ebp
    c.ebx = 0x1u;  // 006E5BE8 mov ebx, 0x01
    Push(c, c.esi);  // 006E5BED push esi
    W32(c.esp + 0x54u, c.ebx);  // 006E5BEE mov [esp+0x54], ebx
    CallAt(c, R32(0x922214u), 0x006E5BF8);  // 006E5BF2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E5BF8 add esp, 0x04
    if (c.eax == 0) goto loc_006E5CB1;  // 006E5BFD jz 0x006E5CB1
    c.esi = 0u;  // 006E5C03 xor esi, esi
    goto loc_006E5C10;  // 006E5C05 jmp 0x006E5C10
loc_006E5C07:
    c.esi = R32(c.esp + 0x18u);  // 006E5C07 mov esi, [esp+0x18]
    goto loc_006E5C10;  // 006E5C0B jmp 0x006E5C10
loc_006E5C10:
    c.ecx = c.ebx - 0x1u;  // 006E5C10 lea ecx, [ebx-0x01]
    if (c.ecx >= c.ebp) {  // 006E5C15 jb 0x006E5C2D
        c.edx = c.ebx + 0x3u;  // 006E5C17 lea edx, [ebx+0x03]
        Push(c, c.edx);  // 006E5C1A push edx
        Push(c, c.ebx);  // 006E5C1B push ebx
        c.ecx = c.esp + 0x2Cu;  // 006E5C1C lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006E5C25);  // 006E5C20 call 0x00015A90
        c.edi = R32(c.esp + 0x24u);  // 006E5C25 mov edi, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 006E5C29 mov ebp, [esp+0x2C]
    }
    c.eax = R32(c.esp + 0x14u);  // 006E5C2D mov eax, [esp+0x14]
    c.ecx = c.esp + 0x1Cu;  // 006E5C31 lea ecx, [esp+0x1C]
    W32(c.esi + c.edi * 1, c.eax);  // 006E5C35 mov [esi+edi*1], eax
    Push(c, c.ecx);  // 006E5C38 push ecx
    c.esi = c.esi + 0x4u;  // 006E5C39 add esi, 0x04
    c.ecx = c.esp + 0x18u;  // 006E5C3C lea ecx, [esp+0x18]
    c.ebx = c.ebx + 1u;  // 006E5C40 inc ebx
    W32(c.esp + 0x1Cu, c.esi);  // 006E5C41 mov [esp+0x1C], esi
    CallAt(c, 0x00119E50, 0x006E5C4A);  // 006E5C45 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x1Cu;  // 006E5C4D lea ecx, [esp+0x1C]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 006E5C51 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x006E5C5B);  // 006E5C56 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 006E5C5B mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_006E5CB1;  // 006E5C61 jz 0x006E5CB1
    c.edx = c.esp + 0x20u;  // 006E5C63 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006E5C67 push edx
    c.ecx = c.esp + 0x18u;  // 006E5C68 lea ecx, [esp+0x18]
    CallAt(c, 0x00119E50, 0x006E5C71);  // 006E5C6C call 0x00119E50
    Push(c, 0x0u);  // 006E5C71 push 0x00
    Push(c, 0x0u);  // 006E5C73 push 0x00
    Push(c, 0x0u);  // 006E5C75 push 0x00
    Push(c, 0xD786B4Cu);  // 006E5C77 push 0xD786B4C
    Push(c, c.eax);  // 006E5C7C push eax
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 006E5C7D mov byte ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x006E5C88);  // 006E5C82 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E5C88 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 006E5C8B lea ecx, [esp+0x20]
    c.esi = c.eax;  // 006E5C8F mov esi, eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006E5C91 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x006E5C9B);  // 006E5C96 call 0x0011D640
    Push(c, c.esi);  // 006E5C9B push esi
    W32(c.esp + 0x18u, c.esi);  // 006E5C9C mov [esp+0x18], esi
    CallAt(c, R32(0x922214u), 0x006E5CA6);  // 006E5CA0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E5CA6 add esp, 0x04
    if (c.eax != 0) goto loc_006E5C07;  // 006E5CAB jnz 0x006E5C07
loc_006E5CB1:
    Push(c, 0x81ACC0u);  // 006E5CB1 push 0x81ACC0
    c.ecx = c.esp + 0x1Cu;  // 006E5CB6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006E5CBF);  // 006E5CBA call 0x0011EB50
    ua = c.ebp;
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 006E5CC1 mov byte ptr [esp+0x50], 0x03
    if (int32_t(ua) == 0) {  // 006E5CC6 jnbe 0x006E5CDD
        Push(c, 0x4u);  // 006E5CC8 push 0x04
        Push(c, 0x1u);  // 006E5CCA push 0x01
        c.ecx = c.esp + 0x2Cu;  // 006E5CCC lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006E5CD5);  // 006E5CD0 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 006E5CD5 mov ebp, [esp+0x2C]
        c.edi = R32(c.esp + 0x24u);  // 006E5CD9 mov edi, [esp+0x24]
    }
    c.eax = R32(c.edi);  // 006E5CDD mov eax, [edi]
    Push(c, 0x0u);  // 006E5CDF push 0x00
    Push(c, 0x0u);  // 006E5CE1 push 0x00
    Push(c, 0x0u);  // 006E5CE3 push 0x00
    c.ecx = c.esp + 0x24u;  // 006E5CE5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006E5CE9 push ecx
    Push(c, c.eax);  // 006E5CEA push eax
    CallAt(c, R32(0x9221DCu), 0x006E5CF1);  // 006E5CEB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006E5CF1 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006E5CF4 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006E5CF8 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x006E5D02);  // 006E5CFD call 0x0011D640
    c.eax = 0u;  // 006E5D02 xor eax, eax
    c.edx = c.ebp - 0x1u;  // 006E5D04 lea edx, [ebp-0x01]
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 006E5D09 setnle al
    if (c.eax == 0) goto loc_006E5E0A;  // 006E5D0E jz 0x006E5E0A
    c.esi = 0x2u;  // 006E5D14 mov esi, 0x02
    c.ebx = 0x4u;  // 006E5D19 mov ebx, 0x04
    c.edi = c.edi;  // 006E5D1E mov edi, edi
loc_006E5D20:
    c.eax = c.esi - 0x1u;  // 006E5D20 lea eax, [esi-0x01]
    if (c.eax >= c.ebp) {  // 006E5D25 jb 0x006E5D3D
        c.eax = c.esi + 0x3u;  // 006E5D27 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006E5D2A push eax
        Push(c, c.esi);  // 006E5D2B push esi
        c.ecx = c.esp + 0x2Cu;  // 006E5D2C lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006E5D35);  // 006E5D30 call 0x00015A90
        c.edi = R32(c.esp + 0x24u);  // 006E5D35 mov edi, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 006E5D39 mov ebp, [esp+0x2C]
    }
    c.ecx = R32(c.ebx + c.edi * 1);  // 006E5D3D mov ecx, [ebx+edi*1]
    Push(c, c.ecx);  // 006E5D40 push ecx
    c.edx = c.esp + 0x40u;  // 006E5D41 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006E5D45 push edx
    CallAt(c, R32(0x922B20u), 0x006E5D4C);  // 006E5D46 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006E5D4C mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 006E5D4E mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E5D52 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 006E5D55 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 006E5D59 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 006E5D5C add esp, 0x08
    ua = c.ebp;
    W32(c.esp + 0x38u, c.eax);  // 006E5D61 mov [esp+0x38], eax
    if (int32_t(ua) == 0) {  // 006E5D65 jnbe 0x006E5D7C
        Push(c, 0x4u);  // 006E5D67 push 0x04
        Push(c, 0x1u);  // 006E5D69 push 0x01
        c.ecx = c.esp + 0x2Cu;  // 006E5D6B lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006E5D74);  // 006E5D6F call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 006E5D74 mov ebp, [esp+0x2C]
        c.edi = R32(c.esp + 0x24u);  // 006E5D78 mov edi, [esp+0x24]
    }
    c.eax = R32(c.edi);  // 006E5D7C mov eax, [edi]
    Push(c, 0x0u);  // 006E5D7E push 0x00
    Push(c, 0x0u);  // 006E5D80 push 0x00
    Push(c, 0x40A00000u);  // 006E5D82 push 0x40A00000
    c.ecx = c.esp + 0x3Cu;  // 006E5D87 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006E5D8B push ecx
    Push(c, c.eax);  // 006E5D8C push eax
    CallAt(c, R32(0x922794u), 0x006E5D93);  // 006E5D8D call [0x00922794]
    c.esp = c.esp + 0x14u;  // 006E5D93 add esp, 0x14
    if (int32_t(c.ebp) == 0) {  // 006E5D98 jnbe 0x006E5DAF
        Push(c, 0x4u);  // 006E5D9A push 0x04
        Push(c, 0x1u);  // 006E5D9C push 0x01
        c.ecx = c.esp + 0x2Cu;  // 006E5D9E lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006E5DA7);  // 006E5DA2 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 006E5DA7 mov ebp, [esp+0x2C]
        c.edi = R32(c.esp + 0x24u);  // 006E5DAB mov edi, [esp+0x24]
    }
    c.edx = R32(c.edi);  // 006E5DAF mov edx, [edi]
    Push(c, 0x83AC7Cu);  // 006E5DB1 push 0x83AC7C
    Push(c, c.ecx);  // 006E5DB6 push ecx
    c.eax = c.esp;  // 006E5DB7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006E5DB9 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 006E5DBD mov [eax], edx
    CallAt(c, 0x0011E750, 0x006E5DC4);  // 006E5DBF call 0x0011E750
    c.eax = c.esi - 0x1u;  // 006E5DC4 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 006E5DC7 add esp, 0x08
    if (c.eax >= c.ebp) {  // 006E5DCC jb 0x006E5DE4
        c.eax = c.esi + 0x3u;  // 006E5DCE lea eax, [esi+0x03]
        Push(c, c.eax);  // 006E5DD1 push eax
        Push(c, c.esi);  // 006E5DD2 push esi
        c.ecx = c.esp + 0x2Cu;  // 006E5DD3 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006E5DDC);  // 006E5DD7 call 0x00015A90
        c.edi = R32(c.esp + 0x24u);  // 006E5DDC mov edi, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 006E5DE0 mov ebp, [esp+0x2C]
    }
    c.eax = R32(c.ebx + c.edi * 1);  // 006E5DE4 mov eax, [ebx+edi*1]
    Push(c, c.eax);  // 006E5DE7 push eax
    CallAt(c, R32(0x922540u), 0x006E5DEE);  // 006E5DE8 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006E5DEE add esp, 0x04
    c.ebx = c.ebx + 0x4u;  // 006E5DF1 add ebx, 0x04
    c.esi = c.esi + 1u;  // 006E5DF4 inc esi
    c.eax = 0u;  // 006E5DF5 xor eax, eax
    c.ecx = c.esi - 0x2u;  // 006E5DF7 lea ecx, [esi-0x02]
    c.edx = c.ebp - 0x1u;  // 006E5DFA lea edx, [ebp-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 006E5DFF setl al
    if (c.eax != 0) goto loc_006E5D20;  // 006E5E04 jnz 0x006E5D20
loc_006E5E0A:
    c.eax = R32(c.esp + 0x14u);  // 006E5E0A mov eax, [esp+0x14]
    Push(c, c.eax);  // 006E5E0E push eax
    CallAt(c, R32(0x922540u), 0x006E5E15);  // 006E5E0F call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006E5E15 add esp, 0x04
    ua = c.edi;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006E5E1A mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != 0) {  // 006E5E22 jz 0x006E5E2D
        Push(c, c.edi);  // 006E5E24 push edi
        CallAt(c, 0x002F5E10, 0x006E5E2A);  // 006E5E25 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E5E2A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 006E5E2D mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 006E5E31 pop edi
    c.esi = Pop(c);  // 006E5E32 pop esi
    c.ebp = Pop(c);  // 006E5E33 pop ebp
    W32(c.fs_base, c.ecx);  // 006E5E34 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E5E3B pop ebx
    c.esp = c.esp + 0x44u;  // 006E5E3C add esp, 0x44
    return Ret(c);  // 006E5E3F ret
}

// BroLvl_mons1_EndOnString_ScrEnt_GetTargetname_objective_12_complete (006EC650): calls Scr_EndOnString ("objective 12 complete"), ScrCall_ScrEnt_GetTargetname ("target"), the script interface's GScr_GetNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill (2 times), the script interface's Scr_GetTurretTarget, the script interface's GScr_IsAlive, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); threads of BroScr_TurretStutter; in an SEH frame, its script strings released
void BroLvl_mons1_EndOnString_ScrEnt_GetTargetname_objective_12_complete(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006EC650 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006EC656 push 0xFFFFFFFF
    Push(c, 0x360FADu);  // 006EC658 push 0x360FAD
    Push(c, c.eax);  // 006EC65D push eax
    c.eax = R32(0x921FDCu);  // 006EC65E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006EC663 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006EC66A sub esp, 0x10
    Push(c, c.ebx);  // 006EC66D push ebx
    Push(c, c.ebp);  // 006EC66E push ebp
    Push(c, c.esi);  // 006EC66F push esi
    c.esi = 0u;  // 006EC670 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 006EC674 push edi
    if (ua != ub) {  // 006EC675 jz 0x006EC67C
        c.ecx = c.eax + 0x4u;  // 006EC677 lea ecx, [eax+0x04]
        goto loc_006EC67E;  // 006EC67A jmp 0x006EC67E
    }
    c.ecx = 0u;  // 006EC67C xor ecx, ecx
loc_006EC67E:
    Push(c, 0x8103F8u);  // 006EC67E push 0x8103F8
    Push(c, c.ecx);  // 006EC683 push ecx
    c.ecx = R32(c.ecx);  // 006EC684 mov ecx, [ecx]
    c.eax = c.esp;  // 006EC686 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006EC688 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006EC68C mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006EC693);  // 006EC68E call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006EC693 add esp, 0x08
    Push(c, 0x833AD0u);  // 006EC696 push 0x833AD0
    c.ecx = c.esp + 0x14u;  // 006EC69B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006EC6A4);  // 006EC69F call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 006EC6A4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006EC6A8 push edx
    c.ecx = c.esp + 0x34u;  // 006EC6A9 lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, c.esi);  // 006EC6AD mov [esp+0x2C], esi
    CallAt(c, 0x00119EF0, 0x006EC6B6);  // 006EC6B1 call 0x00119EF0
    Push(c, c.esi);  // 006EC6B6 push esi
    Push(c, c.esi);  // 006EC6B7 push esi
    c.ecx = c.esp + 0x18u;  // 006EC6B8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006EC6BC push ecx
    Push(c, c.eax);  // 006EC6BD push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006EC6BE mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x006EC6C9);  // 006EC6C3 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006EC6C9 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 006EC6CF mov [esp+0x14], eax
    if (ua == ub) {  // 006EC6D3 jnz 0x006EC6D9
        W32(c.esp + 0x14u, c.esi);  // 006EC6D5 mov [esp+0x14], esi
    }
    c.ecx = c.esp + 0x18u;  // 006EC6D9 lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 006EC6DD mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x006EC6E7);  // 006EC6E2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006EC6E7 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006EC6EB mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EC6F8);  // 006EC6F3 call 0x0011D640
    Push(c, 0xCu);  // 006EC6F8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006EC700);  // 006EC6FA call [0x00922928]
    c.ebp = R32(c.esp + 0x34u);  // 006EC700 mov ebp, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 006EC704 add esp, 0x04
    if (c.eax != c.esi) {  // 006EC709 jz 0x006EC71D
        W32(c.eax, 0x7F5BA0u);  // 006EC70B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D59C0u);  // 006EC711 mov dword ptr [eax+0x04], 0x6D59C0
        W32(c.eax + 0x8u, c.ebp);  // 006EC718 mov [eax+0x08], ebp
        goto loc_006EC71F;  // 006EC71B jmp 0x006EC71F
    }
    c.eax = 0u;  // 006EC71D xor eax, eax
loc_006EC71F:
    Push(c, c.esi);  // 006EC71F push esi
    Push(c, c.eax);  // 006EC720 push eax
    Push(c, c.ebp);  // 006EC721 push ebp
    Push(c, c.esi);  // 006EC722 push esi
    Push(c, c.esi);  // 006EC723 push esi
    Push(c, c.esi);  // 006EC724 push esi
    CallAt(c, R32(0x92216Cu), 0x006EC72B);  // 006EC725 call [0x0092216C]
    LoadSS(c, 0, R32(0x83ED78u));  // 006EC72B movss xmm0, dword ptr [0x0083ED78]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006EC733 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 006EC739 movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006EC741 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 006EC747 movss xmm0, dword ptr [0x0083EB98]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006EC74F movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 006EC755 movss xmm0, dword ptr [0x007BD0C8]
    Push(c, 0x1Cu);  // 006EC75D push 0x1C
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006EC75F movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922928u), 0x006EC76B);  // 006EC765 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006EC76B add esp, 0x1C
    if (c.eax != c.esi) {  // 006EC770 jz 0x006EC7A0
        c.edx = R32(c.esp + 0x30u);  // 006EC772 mov edx, [esp+0x30]
        c.ecx = R32(c.esp + 0x18u);  // 006EC776 mov ecx, [esp+0x18]
        W32(c.eax, 0x7FFBD8u);  // 006EC77A mov dword ptr [eax], 0x7FFBD8
        W32(c.eax + 0x4u, 0x135030u);  // 006EC780 mov dword ptr [eax+0x04], 0x135030
        W32(c.eax + 0x8u, c.ebp);  // 006EC787 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.edx);  // 006EC78A mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x10u);  // 006EC78D mov edx, [esp+0x10]
        W32(c.eax + 0x10u, c.ecx);  // 006EC791 mov [eax+0x10], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 006EC794 mov ecx, [esp+0x1C]
        W32(c.eax + 0x14u, c.edx);  // 006EC798 mov [eax+0x14], edx
        W32(c.eax + 0x18u, c.ecx);  // 006EC79B mov [eax+0x18], ecx
        goto loc_006EC7A2;  // 006EC79E jmp 0x006EC7A2
    }
    c.eax = 0u;  // 006EC7A0 xor eax, eax
loc_006EC7A2:
    Push(c, c.esi);  // 006EC7A2 push esi
    Push(c, c.eax);  // 006EC7A3 push eax
    Push(c, c.ebp);  // 006EC7A4 push ebp
    Push(c, c.esi);  // 006EC7A5 push esi
    Push(c, c.esi);  // 006EC7A6 push esi
    Push(c, c.esi);  // 006EC7A7 push esi
    CallAt(c, R32(0x92216Cu), 0x006EC7AE);  // 006EC7A8 call [0x0092216C]
    c.ebx = 0x2B740DD3u;  // 006EC7AE mov ebx, 0x2B740DD3
    c.esp = c.esp + 0x18u;  // 006EC7B3 add esp, 0x18
    W32(c.esp + 0x30u, c.ebx);  // 006EC7B6 mov [esp+0x30], ebx
    c.ebx = c.ebx;  // 006EC7BA lea ebx, [ebx]
loc_006EC7C0:
    Push(c, c.ebx);  // 006EC7C0 push ebx
    Push(c, c.ecx);  // 006EC7C1 push ecx
    c.eax = c.esp;  // 006EC7C2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006EC7C4 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 006EC7C8 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x006EC7CF);  // 006EC7CA call 0x0011E570
    c.edx = R32(c.esp + 0x38u);  // 006EC7CF mov edx, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 006EC7D3 add esp, 0x08
    Push(c, c.edx);  // 006EC7D6 push edx
    Push(c, c.ecx);  // 006EC7D7 push ecx
    c.eax = c.esp;  // 006EC7D8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006EC7DA mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 006EC7DE mov [eax], ebp
    CallAt(c, 0x0011E570, 0x006EC7E5);  // 006EC7E0 call 0x0011E570
    Push(c, c.ebp);  // 006EC7E5 push ebp
    CallAt(c, R32(0x922588u), 0x006EC7EC);  // 006EC7E6 call [0x00922588]
    c.esi = c.eax;  // 006EC7EC mov esi, eax
    Push(c, c.esi);  // 006EC7EE push esi
    CallAt(c, R32(0x922210u), 0x006EC7F5);  // 006EC7EF call [0x00922210]
    c.esp = c.esp + 0x10u;  // 006EC7F5 add esp, 0x10
    if (c.eax == 0) goto loc_006EC7C0;  // 006EC7FA jz 0x006EC7C0
    Push(c, c.esi);  // 006EC7FC push esi
    CallAt(c, 0x0011DB20, 0x006EC802);  // 006EC7FD call 0x0011DB20
    c.edi = c.eax;  // 006EC802 mov edi, eax
    c.esp = c.esp + 0x4u;  // 006EC804 add esp, 0x04
    if (c.edi == 0) {  // 006EC809 jnz 0x006EC810
        c.edi = 0x922E94u;  // 006EC80B mov edi, 0x922E94
    }
    Push(c, 0xD50635C7u);  // 006EC810 push 0xD50635C7
    c.ecx = c.edi;  // 006EC815 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006EC81C);  // 006EC817 call 0x0011DB70
    if (c.eax == 0) {  // 006EC81E jnz 0x006EC83A
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006EC820 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 006EC825 mov byte ptr [esp+0x1C], al
        c.ecx = R32(c.esp + 0x1Cu);  // 006EC829 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 006EC82D push ecx
        Push(c, 0xD50635C7u);  // 006EC82E push 0xD50635C7
        c.ecx = c.edi;  // 006EC833 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006EC83A);  // 006EC835 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_006EC7C0;  // 006EC83D jnz 0x006EC7C0
    Push(c, 0x10u);  // 006EC83F push 0x10
    CallAt(c, R32(0x922928u), 0x006EC847);  // 006EC841 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006EC847 add esp, 0x04
    if (c.eax != 0) {  // 006EC84C jz 0x006EC867
        c.edx = R32(c.esp + 0x14u);  // 006EC84E mov edx, [esp+0x14]
        W32(c.eax, 0x7F4AACu);  // 006EC852 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x6E55F0u);  // 006EC858 mov dword ptr [eax+0x04], 0x6E55F0
        W32(c.eax + 0x8u, c.esi);  // 006EC85F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 006EC862 mov [eax+0x0C], edx
        goto loc_006EC869;  // 006EC865 jmp 0x006EC869
    }
    c.eax = 0u;  // 006EC867 xor eax, eax
loc_006EC869:
    Push(c, 0x0u);  // 006EC869 push 0x00
    Push(c, c.eax);  // 006EC86B push eax
    Push(c, c.esi);  // 006EC86C push esi
    Push(c, 0x0u);  // 006EC86D push 0x00
    Push(c, 0x0u);  // 006EC86F push 0x00
    Push(c, 0x0u);  // 006EC871 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006EC879);  // 006EC873 call [0x0092216C]
    Push(c, c.esi);  // 006EC879 push esi
    CallAt(c, 0x0011DB20, 0x006EC87F);  // 006EC87A call 0x0011DB20
    c.esi = c.eax;  // 006EC87F mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 006EC881 add esp, 0x1C
    if (c.esi == 0) {  // 006EC886 jnz 0x006EC88D
        c.esi = 0x922E94u;  // 006EC888 mov esi, 0x922E94
    }
    Push(c, 0xD50635C7u);  // 006EC88D push 0xD50635C7
    c.ecx = c.esi;  // 006EC892 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006EC899);  // 006EC894 call 0x0011DB70
    if (c.eax == 0) {  // 006EC89B jnz 0x006EC8B7
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006EC89D mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 006EC8A2 mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 006EC8A6 mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 006EC8AA push ecx
        Push(c, 0xD50635C7u);  // 006EC8AB push 0xD50635C7
        c.ecx = c.esi;  // 006EC8B0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006EC8B7);  // 006EC8B2 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 006EC8B7 mov byte ptr [eax], 0x01
    goto loc_006EC7C0;  // 006EC8BA jmp 0x006EC7C0
}

// BroLvl_mons1_DroneAiAnim (006EF210): calls the script interface's GScr_UseAnimTree ("drone_ai"), Scr_EndOnString ("death"), Scr_EndOnString ("stop_anim"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, ScrIface_Jump9E8 ("idle"), ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_RandomInt, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_SetFlaggedAnimKnobAll, BroLvl_mons1_WaitFinished; in an SEH frame, its script strings released
void BroLvl_mons1_DroneAiAnim(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006EF210 push 0xFFFFFFFF
    Push(c, 0x36128Au);  // 006EF212 push 0x36128A
    c.eax = R32(c.fs_base);  // 006EF217 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EF21D push eax
    W32(c.fs_base, c.esp);  // 006EF21E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006EF225 sub esp, 0x08
    Push(c, c.ebx);  // 006EF228 push ebx
    Push(c, c.ebp);  // 006EF229 push ebp
    Push(c, c.esi);  // 006EF22A push esi
    Push(c, c.edi);  // 006EF22B push edi
    Push(c, 0x81A338u);  // 006EF22C push 0x81A338
    c.ecx = c.esp + 0x14u;  // 006EF231 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006EF23A);  // 006EF235 call 0x0011EB50
    c.ebp = R32(c.esp + 0x28u);  // 006EF23A mov ebp, [esp+0x28]
    c.eax = c.esp + 0x10u;  // 006EF23E lea eax, [esp+0x10]
    Push(c, c.eax);  // 006EF242 push eax
    Push(c, c.ebp);  // 006EF243 push ebp
    W32(c.esp + 0x28u, 0x0u);  // 006EF244 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9225F0u), 0x006EF252);  // 006EF24C call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006EF252 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006EF255 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006EF259 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EF266);  // 006EF261 call 0x0011D640
    Push(c, 0x831F60u);  // 006EF266 push 0x831F60
    Push(c, c.ecx);  // 006EF26B push ecx
    c.eax = c.esp;  // 006EF26C mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006EF26E mov [esp+0x30], esp
    W32(c.eax, c.ebp);  // 006EF272 mov [eax], ebp
    CallAt(c, 0x0011D930, 0x006EF279);  // 006EF274 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006EF279 add esp, 0x08
    Push(c, 0x81B12Cu);  // 006EF27C push 0x81B12C
    Push(c, c.ecx);  // 006EF281 push ecx
    c.eax = c.esp;  // 006EF282 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006EF284 mov [esp+0x30], esp
    W32(c.eax, c.ebp);  // 006EF288 mov [eax], ebp
    CallAt(c, 0x0011D930, 0x006EF28F);  // 006EF28A call 0x0011D930
    Push(c, c.ebp);  // 006EF28F push ebp
    CallAt(c, 0x0011DB20, 0x006EF295);  // 006EF290 call 0x0011DB20
    c.esi = c.eax;  // 006EF295 mov esi, eax
    c.esp = c.esp + 0xCu;  // 006EF297 add esp, 0x0C
    if (c.esi == 0) {  // 006EF29C jnz 0x006EF2A3
        c.esi = 0x922E94u;  // 006EF29E mov esi, 0x922E94
    }
    Push(c, 0x5C91D92Fu);  // 006EF2A3 push 0x5C91D92F
    c.ecx = c.esi;  // 006EF2A8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006EF2AF);  // 006EF2AA call 0x0011DB70
    c.edi = c.eax;  // 006EF2AF mov edi, eax
    if (c.edi == 0) {  // 006EF2B3 jnz 0x006EF2C4
        Push(c, c.eax);  // 006EF2B5 push eax
        Push(c, 0x5C91D92Fu);  // 006EF2B6 push 0x5C91D92F
        c.ecx = c.esi;  // 006EF2BB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006EF2C2);  // 006EF2BD call 0x0011EA10
        c.edi = c.eax;  // 006EF2C2 mov edi, eax
    }
    CallAt(c, R32(0x92219Cu), 0x006EF2CA);  // 006EF2C4 call [0x0092219C]
    W32(c.edi, c.eax);  // 006EF2CA mov [edi], eax
    c.ebx = 0x1u;  // 006EF2CC mov ebx, 0x01
loc_006EF2D1:
    Push(c, 0x804310u);  // 006EF2D1 push 0x804310
    Push(c, c.ebp);  // 006EF2D6 push ebp
    CallAt(c, 0x0011DB20, 0x006EF2DC);  // 006EF2D7 call 0x0011DB20
    c.esi = c.eax;  // 006EF2DC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006EF2DE add esp, 0x04
    if (c.esi == 0) {  // 006EF2E3 jnz 0x006EF2EA
        c.esi = 0x922E94u;  // 006EF2E5 mov esi, 0x922E94
    }
    Push(c, 0x9FCB880Fu);  // 006EF2EA push 0x9FCB880F
    c.ecx = c.esi;  // 006EF2EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006EF2F6);  // 006EF2F1 call 0x0011DB70
    c.edi = c.eax;  // 006EF2F6 mov edi, eax
    if (c.edi == 0) {  // 006EF2FA jnz 0x006EF345
        Push(c, c.eax);  // 006EF2FC push eax
        c.ecx = c.esp + 0x18u;  // 006EF2FD lea ecx, [esp+0x18]
        CallAt(c, 0x0011D5D0, 0x006EF306);  // 006EF301 call 0x0011D5D0
        c.ecx = c.esp + 0x2Cu;  // 006EF306 lea ecx, [esp+0x2C]
        W32(c.esp + 0x24u, c.ebx);  // 006EF30A mov [esp+0x24], ebx
        W32(c.esp + 0x18u, c.ecx);  // 006EF30E mov [esp+0x18], ecx
        Push(c, c.eax);  // 006EF312 push eax
        W8(c.esp + 0x28u, uint8_t(0x2u));  // 006EF313 mov byte ptr [esp+0x28], 0x02
        CallAt(c, 0x0011D5E0, 0x006EF31D);  // 006EF318 call 0x0011D5E0
        c.edx = R32(c.esp + 0x2Cu);  // 006EF31D mov edx, [esp+0x2C]
        Push(c, c.edx);  // 006EF321 push edx
        Push(c, 0x9FCB880Fu);  // 006EF322 push 0x9FCB880F
        c.ecx = c.esi;  // 006EF327 mov ecx, esi
        W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006EF329 mov byte ptr [esp+0x2C], bl
        CallAt(c, 0x0011EA10, 0x006EF332);  // 006EF32D call 0x0011EA10
        c.ecx = c.esp + 0x14u;  // 006EF332 lea ecx, [esp+0x14]
        c.edi = c.eax;  // 006EF336 mov edi, eax
        W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006EF338 mov dword ptr [esp+0x24], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006EF345);  // 006EF340 call 0x0011D640
    }
    Push(c, c.edi);  // 006EF345 push edi
    CallAt(c, 0x0011D7C0, 0x006EF34B);  // 006EF346 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006EF34B add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006EF447;  // 006EF350 jz 0x006EF447
    Push(c, 0x64u);  // 006EF356 push 0x64
    CallAt(c, R32(0x92222Cu), 0x006EF35E);  // 006EF358 call [0x0092222C]
    c.ecx = 0u;  // 006EF35E xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 006EF360 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x14u)) ? 1u : 0u);  // 006EF366 setl cl
    if (c.ecx == 0) goto loc_006EF3AB;  // 006EF36B jz 0x006EF3AB
loc_006EF36D:
    Push(c, c.ebp);  // 006EF36D push ebp
    CallAt(c, 0x0011DB20, 0x006EF373);  // 006EF36E call 0x0011DB20
    c.esi = c.eax;  // 006EF373 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006EF375 add esp, 0x04
    if (c.esi == 0) {  // 006EF37A jnz 0x006EF381
        c.esi = 0x922E94u;  // 006EF37C mov esi, 0x922E94
    }
    Push(c, 0xB7C14635u);  // 006EF381 push 0xB7C14635
    c.ecx = c.esi;  // 006EF386 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006EF38D);  // 006EF388 call 0x0011DB70
    if (c.eax == 0) {  // 006EF38F jnz 0x006EF39E
        Push(c, c.eax);  // 006EF391 push eax
        Push(c, 0xB7C14635u);  // 006EF392 push 0xB7C14635
        c.ecx = c.esi;  // 006EF397 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006EF39E);  // 006EF399 call 0x0011EA10
    }
    c.ecx = R32(0x8CB7A4u);  // 006EF39E mov ecx, [0x008CB7A4]
    W32(c.eax, c.ecx);  // 006EF3A4 mov [eax], ecx
    goto loc_006EF447;  // 006EF3A6 jmp 0x006EF447
loc_006EF3AB:
    c.ecx = 0u;  // 006EF3AB xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x28u)) ? 1u : 0u);  // 006EF3B0 setl cl
    if (c.ecx == 0) {  // 006EF3B5 jnz 0x006EF40E
        SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3Cu)) ? 1u : 0u);  // 006EF3BA setl cl
        if (c.ecx != 0) {  // 006EF3BF jz 0x006EF3FC
            Push(c, c.ebp);  // 006EF3C1 push ebp
            CallAt(c, 0x0011DB20, 0x006EF3C7);  // 006EF3C2 call 0x0011DB20
            c.esi = c.eax;  // 006EF3C7 mov esi, eax
            c.esp = c.esp + 0x4u;  // 006EF3C9 add esp, 0x04
            if (c.esi == 0) {  // 006EF3CE jnz 0x006EF3D5
                c.esi = 0x922E94u;  // 006EF3D0 mov esi, 0x922E94
            }
            Push(c, 0xB7C14635u);  // 006EF3D5 push 0xB7C14635
            c.ecx = c.esi;  // 006EF3DA mov ecx, esi
            CallAt(c, 0x0011DB70, 0x006EF3E1);  // 006EF3DC call 0x0011DB70
            if (c.eax == 0) {  // 006EF3E3 jnz 0x006EF3F2
                Push(c, c.eax);  // 006EF3E5 push eax
                Push(c, 0xB7C14635u);  // 006EF3E6 push 0xB7C14635
                c.ecx = c.esi;  // 006EF3EB mov ecx, esi
                CallAt(c, 0x0011EA10, 0x006EF3F2);  // 006EF3ED call 0x0011EA10
            }
            c.ecx = R32(0x8CB7D4u);  // 006EF3F2 mov ecx, [0x008CB7D4]
            W32(c.eax, c.ecx);  // 006EF3F8 mov [eax], ecx
            goto loc_006EF447;  // 006EF3FA jmp 0x006EF447
        }
        c.edx = 0u;  // 006EF3FC xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x50u)) ? 1u : 0u);  // 006EF401 setl dl
        c.eax = c.edx;  // 006EF404 mov eax, edx
        if (c.eax != 0) goto loc_006EF36D;  // 006EF408 jnz 0x006EF36D
    }
    Push(c, c.ebp);  // 006EF40E push ebp
    CallAt(c, 0x0011DB20, 0x006EF414);  // 006EF40F call 0x0011DB20
    c.esi = c.eax;  // 006EF414 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006EF416 add esp, 0x04
    if (c.esi == 0) {  // 006EF41B jnz 0x006EF422
        c.esi = 0x922E94u;  // 006EF41D mov esi, 0x922E94
    }
    c.ecx = c.esi;  // 006EF422 mov ecx, esi
    Push(c, 0xB7C14635u);  // 006EF424 push 0xB7C14635
    CallAt(c, 0x0011DB70, 0x006EF42E);  // 006EF429 call 0x0011DB70
    if (c.eax == 0) {  // 006EF430 jnz 0x006EF43F
        Push(c, c.eax);  // 006EF432 push eax
        c.ecx = c.esi;  // 006EF433 mov ecx, esi
        Push(c, 0xB7C14635u);  // 006EF435 push 0xB7C14635
        CallAt(c, 0x0011EA10, 0x006EF43F);  // 006EF43A call 0x0011EA10
    }
    c.edx = R32(0x8CB7B0u);  // 006EF43F mov edx, [0x008CB7B0]
    W32(c.eax, c.edx);  // 006EF445 mov [eax], edx
loc_006EF447:
    Push(c, c.ebp);  // 006EF447 push ebp
    CallAt(c, 0x0011DB20, 0x006EF44D);  // 006EF448 call 0x0011DB20
    c.esi = c.eax;  // 006EF44D mov esi, eax
    c.esp = c.esp + 0x4u;  // 006EF44F add esp, 0x04
    if (c.esi == 0) {  // 006EF454 jnz 0x006EF45B
        c.esi = 0x922E94u;  // 006EF456 mov esi, 0x922E94
    }
    Push(c, 0xB7C14635u);  // 006EF45B push 0xB7C14635
    c.ecx = c.esi;  // 006EF460 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006EF467);  // 006EF462 call 0x0011DB70
    if (c.eax == 0) {  // 006EF469 jnz 0x006EF478
        Push(c, c.eax);  // 006EF46B push eax
        Push(c, 0xB7C14635u);  // 006EF46C push 0xB7C14635
        c.ecx = c.esi;  // 006EF471 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006EF478);  // 006EF473 call 0x0011EA10
    }
    c.ecx = R32(0x8CB7C8u);  // 006EF478 mov ecx, [0x008CB7C8]
    c.eax = R32(c.eax);  // 006EF47E mov eax, [eax]
    Push(c, c.ebx);  // 006EF480 push ebx
    Push(c, 0x3F800000u);  // 006EF481 push 0x3F800000
    Push(c, 0x3E99999Au);  // 006EF486 push 0x3E99999A
    Push(c, 0x3F800000u);  // 006EF48B push 0x3F800000
    Push(c, c.ecx);  // 006EF490 push ecx
    Push(c, c.eax);  // 006EF491 push eax
    Push(c, 0x54E3B2B6u);  // 006EF492 push 0x54E3B2B6
    Push(c, c.ebp);  // 006EF497 push ebp
    CallAt(c, R32(0x9225E4u), 0x006EF49E);  // 006EF498 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 006EF49E add esp, 0x20
    c.eax = 0x199A4u;  // 006EF4A1 mov eax, 0x199A4
    Push(c, c.eax);  // 006EF4A6 push eax
    c.eax = 0x54E3B2B6u;  // 006EF4A7 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 006EF4AC push eax
    Push(c, c.ecx);  // 006EF4AD push ecx
    c.eax = c.esp;  // 006EF4AE mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006EF4B0 mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 006EF4B4 mov [eax], ebp
    CallAt(c, 0x006E7190, 0x006EF4BB);  // 006EF4B6 call 0x006E7190
    c.esp = c.esp + 0xCu;  // 006EF4BB add esp, 0x0C
    goto loc_006EF2D1;  // 006EF4BE jmp 0x006EF2D1
}

// BroLvl_mons1_Event11AlleyTriggers (006F8260): calls the script interface's GScr_GetEntArray ("event11_alleyTrigger_1"), Scr_WaitTill, Scr_StartThread_ent_ptrvec_ORAN, the script interface's GScr_GetEntArray ("event11_alleyTrigger_2"), Scr_WaitTill, Scr_StartThread_ent_ptrvec_ORAN, the script interface's GScr_GetEntArray ("event11_fc_outsideBarn_1"), Scr_WaitTill, Scr_StartThread_ent_ptrvec_ORAN, the script interface's GScr_GetEntArray ("event11_fc_outsideBarn_2"), Scr_WaitTill, Scr_StartThread_ent_ptrvec_ORAN; threads of Scr_StartThread_ent_MONS1; in an SEH frame, its script strings released
void BroLvl_mons1_Event11AlleyTriggers(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F8260 push 0xFFFFFFFF
    Push(c, 0x361C4Bu);  // 006F8262 push 0x361C4B
    c.eax = R32(c.fs_base);  // 006F8267 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F826D push eax
    W32(c.fs_base, c.esp);  // 006F826E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006F8275 sub esp, 0x08
    Push(c, c.esi);  // 006F8278 push esi
    Push(c, c.edi);  // 006F8279 push edi
    Push(c, 0x81B970u);  // 006F827A push 0x81B970
    c.ecx = c.esp + 0xCu;  // 006F827F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F8288);  // 006F8283 call 0x0011EB50
    Push(c, 0x0u);  // 006F8288 push 0x00
    Push(c, 0x0u);  // 006F828A push 0x00
    Push(c, 0x0u);  // 006F828C push 0x00
    c.eax = c.esp + 0x14u;  // 006F828E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006F8292 push 0xD786B4C
    Push(c, c.eax);  // 006F8297 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006F8298 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006F82A6);  // 006F82A0 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006F82A6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006F82A9 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006F82AC lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006F82B0 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 006F82B2 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x006F82BB);  // 006F82B6 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006F82BB mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006F82C0 push eax
    Push(c, c.ecx);  // 006F82C1 push ecx
    c.eax = c.esp;  // 006F82C2 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006F82C4 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006F82C8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006F82CF);  // 006F82CA call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006F82CF mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006F82D4 add esp, 0x08
    if (c.eax != 0) {  // 006F82D9 jz 0x006F82E0
        c.ecx = c.eax + 0x4u;  // 006F82DB lea ecx, [eax+0x04]
        goto loc_006F82E2;  // 006F82DE jmp 0x006F82E2
    }
    c.ecx = 0u;  // 006F82E0 xor ecx, ecx
loc_006F82E2:
    c.eax = c.eax + 0xA64u;  // 006F82E2 add eax, 0xA64
    Push(c, c.eax);  // 006F82E7 push eax
    Push(c, c.ecx);  // 006F82E8 push ecx
    c.ecx = R32(c.ecx);  // 006F82E9 mov ecx, [ecx]
    c.eax = c.esp;  // 006F82EB mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006F82ED mov [esp+0x10], esp
    Push(c, 0x6ECF70u);  // 006F82F1 push 0x6ECF70
    Push(c, 0x0u);  // 006F82F6 push 0x00
    Push(c, 0x0u);  // 006F82F8 push 0x00
    Push(c, 0x0u);  // 006F82FA push 0x00
    Push(c, 0x0u);  // 006F82FC push 0x00
    W32(c.eax, c.ecx);  // 006F82FE mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006F8305);  // 006F8300 call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 006F8305 add esp, 0x1C
    Push(c, 0x81B958u);  // 006F8308 push 0x81B958
    c.ecx = c.esp + 0xCu;  // 006F830D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F8316);  // 006F8311 call 0x0011EB50
    Push(c, 0x0u);  // 006F8316 push 0x00
    Push(c, 0x0u);  // 006F8318 push 0x00
    Push(c, 0x0u);  // 006F831A push 0x00
    c.edx = c.esp + 0x14u;  // 006F831C lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006F8320 push 0xD786B4C
    Push(c, c.edx);  // 006F8325 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 006F8326 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006F8334);  // 006F832E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F8334 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006F8337 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006F833B mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 006F833D mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x006F8346);  // 006F8341 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006F8346 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006F834B push eax
    Push(c, c.ecx);  // 006F834C push ecx
    c.eax = c.esp;  // 006F834D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006F834F mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006F8353 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006F835A);  // 006F8355 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006F835A mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006F835F add esp, 0x08
    if (c.eax != 0) {  // 006F8364 jz 0x006F836B
        c.ecx = c.eax + 0x4u;  // 006F8366 lea ecx, [eax+0x04]
        goto loc_006F836D;  // 006F8369 jmp 0x006F836D
    }
    c.ecx = 0u;  // 006F836B xor ecx, ecx
loc_006F836D:
    c.eax = c.eax + 0xA64u;  // 006F836D add eax, 0xA64
    Push(c, c.eax);  // 006F8372 push eax
    Push(c, c.ecx);  // 006F8373 push ecx
    c.ecx = R32(c.ecx);  // 006F8374 mov ecx, [ecx]
    c.eax = c.esp;  // 006F8376 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006F8378 mov [esp+0x10], esp
    Push(c, 0x6ECF70u);  // 006F837C push 0x6ECF70
    Push(c, 0x0u);  // 006F8381 push 0x00
    Push(c, 0x0u);  // 006F8383 push 0x00
    Push(c, 0x0u);  // 006F8385 push 0x00
    Push(c, 0x0u);  // 006F8387 push 0x00
    W32(c.eax, c.ecx);  // 006F8389 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006F8390);  // 006F838B call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 006F8390 add esp, 0x1C
    Push(c, 0x819EE0u);  // 006F8393 push 0x819EE0
    c.ecx = c.esp + 0xCu;  // 006F8398 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F83A1);  // 006F839C call 0x0011EB50
    Push(c, 0x0u);  // 006F83A1 push 0x00
    Push(c, 0x0u);  // 006F83A3 push 0x00
    Push(c, 0x0u);  // 006F83A5 push 0x00
    c.edx = c.esp + 0x14u;  // 006F83A7 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006F83AB push 0xD786B4C
    Push(c, c.edx);  // 006F83B0 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 006F83B1 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006F83BF);  // 006F83B9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F83BF add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006F83C2 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006F83C6 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 006F83C8 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x006F83D1);  // 006F83CC call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006F83D1 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006F83D6 push eax
    Push(c, c.ecx);  // 006F83D7 push ecx
    c.eax = c.esp;  // 006F83D8 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006F83DA mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006F83DE mov [eax], esi
    CallAt(c, 0x0011E570, 0x006F83E5);  // 006F83E0 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006F83E5 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006F83EA add esp, 0x08
    if (c.eax != 0) {  // 006F83EF jz 0x006F83F6
        c.ecx = c.eax + 0x4u;  // 006F83F1 lea ecx, [eax+0x04]
        goto loc_006F83F8;  // 006F83F4 jmp 0x006F83F8
    }
    c.ecx = 0u;  // 006F83F6 xor ecx, ecx
loc_006F83F8:
    c.eax = c.eax + 0xA64u;  // 006F83F8 add eax, 0xA64
    Push(c, c.eax);  // 006F83FD push eax
    Push(c, c.ecx);  // 006F83FE push ecx
    c.ecx = R32(c.ecx);  // 006F83FF mov ecx, [ecx]
    c.eax = c.esp;  // 006F8401 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006F8403 mov [esp+0x10], esp
    Push(c, 0x6ECF70u);  // 006F8407 push 0x6ECF70
    Push(c, 0x0u);  // 006F840C push 0x00
    Push(c, 0x0u);  // 006F840E push 0x00
    Push(c, 0x0u);  // 006F8410 push 0x00
    Push(c, 0x0u);  // 006F8412 push 0x00
    W32(c.eax, c.ecx);  // 006F8414 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006F841B);  // 006F8416 call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 006F841B add esp, 0x1C
    Push(c, 0x81B93Cu);  // 006F841E push 0x81B93C
    c.ecx = c.esp + 0x10u;  // 006F8423 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F842C);  // 006F8427 call 0x0011EB50
    Push(c, 0x0u);  // 006F842C push 0x00
    Push(c, 0x0u);  // 006F842E push 0x00
    Push(c, 0x0u);  // 006F8430 push 0x00
    c.edx = c.esp + 0x18u;  // 006F8432 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006F8436 push 0xD786B4C
    Push(c, c.edx);  // 006F843B push edx
    W32(c.esp + 0x2Cu, 0x3u);  // 006F843C mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221C4u), 0x006F844A);  // 006F8444 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F844A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006F844D lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006F8451 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 006F8453 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x006F845C);  // 006F8457 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006F845C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006F8461 push eax
    Push(c, c.ecx);  // 006F8462 push ecx
    c.eax = c.esp;  // 006F8463 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006F8465 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006F8469 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006F8470);  // 006F846B call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006F8470 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006F8475 add esp, 0x08
    if (c.eax != 0) {  // 006F847A jz 0x006F8481
        c.ecx = c.eax + 0x4u;  // 006F847C lea ecx, [eax+0x04]
        goto loc_006F8483;  // 006F847F jmp 0x006F8483
    }
    c.ecx = 0u;  // 006F8481 xor ecx, ecx
loc_006F8483:
    c.eax = c.eax + 0xA64u;  // 006F8483 add eax, 0xA64
    Push(c, c.eax);  // 006F8488 push eax
    Push(c, c.ecx);  // 006F8489 push ecx
    c.ecx = R32(c.ecx);  // 006F848A mov ecx, [ecx]
    c.eax = c.esp;  // 006F848C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006F848E mov [esp+0x10], esp
    Push(c, 0x6ECF70u);  // 006F8492 push 0x6ECF70
    Push(c, 0x0u);  // 006F8497 push 0x00
    Push(c, 0x0u);  // 006F8499 push 0x00
    Push(c, 0x0u);  // 006F849B push 0x00
    Push(c, 0x0u);  // 006F849D push 0x00
    W32(c.eax, c.ecx);  // 006F849F mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006F84A6);  // 006F84A1 call 0x004B1850
    c.ecx = R32(c.esp + 0x2Cu);  // 006F84A6 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 006F84AA add esp, 0x1C
    c.edi = Pop(c);  // 006F84AD pop edi
    W32(c.fs_base, c.ecx);  // 006F84AE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006F84B5 pop esi
    c.esp = c.esp + 0x14u;  // 006F84B6 add esp, 0x14
    return Ret(c);  // 006F84B9 ret
}

// BroLvl_mons1_Event5WaterMortars1 (006FB4B0): calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_water"), Scr_GetEntArray ("event5_waterMortars1"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_WaitTill, Scr_StartThread_ent_ptrvec_ORAN, Scr_Free; sets to 1 the byte +0x44 of an object it holds (the level object for a notify); threads of BroScr_MortarGroupShuffledLoop; in an SEH frame, its script strings released
void BroLvl_mons1_Event5WaterMortars1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006FB4B0 push 0xFFFFFFFF
    Push(c, 0x361EC3u);  // 006FB4B2 push 0x361EC3
    c.eax = R32(c.fs_base);  // 006FB4B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FB4BD push eax
    W32(c.fs_base, c.esp);  // 006FB4BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 006FB4C5 sub esp, 0x20
    Push(c, c.ebx);  // 006FB4C8 push ebx
    Push(c, c.esi);  // 006FB4C9 push esi
    c.esi = R32(0x921FDCu);  // 006FB4CA mov esi, [0x00921FDC]
    Push(c, c.edi);  // 006FB4D0 push edi
    c.eax = c.esp + 0xCu;  // 006FB4D1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006FB4D5 push eax
    c.ecx = c.esp + 0x14u;  // 006FB4D6 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 006FB4DA add esi, 0x2E8
    Push(c, c.ecx);  // 006FB4E0 push ecx
    c.edi = 0xF28BF5E3u;  // 006FB4E1 mov edi, 0xF28BF5E3
    c.ecx = c.esi;  // 006FB4E6 mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 006FB4E8 mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x006FB4F1);  // 006FB4EC call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FB4F1 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 006FB4F4 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 006FB4FA jnz 0x006FB51D
        c.edx = R32(0x922EC0u);  // 006FB4FC mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 006FB502 lea eax, [esp+0x18]
        Push(c, c.eax);  // 006FB506 push eax
        c.ecx = c.esp + 0x14u;  // 006FB507 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006FB50B push ecx
        c.ecx = c.esi;  // 006FB50C mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FB50E mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 006FB512 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x006FB51B);  // 006FB516 call 0x004608A0
        c.eax = R32(c.eax);  // 006FB51B mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x9u);  // 006FB51D mov dword ptr [eax+0x0C], 0x09
    c.esi = R32(0x921FDCu);  // 006FB524 mov esi, [0x00921FDC]
    c.edx = c.esp + 0x10u;  // 006FB52A lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FB52E push edx
    c.eax = c.esp + 0x10u;  // 006FB52F lea eax, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 006FB533 add esi, 0x208
    Push(c, c.eax);  // 006FB539 push eax
    c.ecx = c.esi;  // 006FB53A mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006FB53C mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006FB545);  // 006FB540 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FB545 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006FB548 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006FB54E jnz 0x006FB571
        c.ecx = R32(0x922EC0u);  // 006FB550 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 006FB556 lea edx, [esp+0x18]
        Push(c, c.edx);  // 006FB55A push edx
        c.eax = c.esp + 0x14u;  // 006FB55B lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 006FB55F mov [esp+0x20], ecx
        Push(c, c.eax);  // 006FB563 push eax
        c.ecx = c.esi;  // 006FB564 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FB566 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x006FB56F);  // 006FB56A call 0x004608A0
        c.eax = R32(c.eax);  // 006FB56F mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0xEu);  // 006FB571 mov dword ptr [eax+0x0C], 0x0E
    c.esi = R32(0x921FDCu);  // 006FB578 mov esi, [0x00921FDC]
    c.ecx = c.esp + 0x10u;  // 006FB57E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FB582 push ecx
    c.edx = c.esp + 0x10u;  // 006FB583 lea edx, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 006FB587 add esi, 0x71C
    Push(c, c.edx);  // 006FB58D push edx
    c.ecx = c.esi;  // 006FB58E mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006FB590 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006FB599);  // 006FB594 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FB599 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006FB59C mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006FB5A2 jnz 0x006FB5C4
        c.eax = R32(0x922EC0u);  // 006FB5A4 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 006FB5A9 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006FB5AD push ecx
        c.edx = c.esp + 0x14u;  // 006FB5AE lea edx, [esp+0x14]
        Push(c, c.edx);  // 006FB5B2 push edx
        c.ecx = c.esi;  // 006FB5B3 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FB5B5 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 006FB5B9 mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x006FB5C2);  // 006FB5BD call 0x004608A0
        c.eax = R32(c.eax);  // 006FB5C2 mov eax, [eax]
    }
    c.ebx = 0u;  // 006FB5C4 xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 006FB5C6 mov [eax+0x0C], ebx
    c.ecx = R32(0x921FDCu);  // 006FB5C9 mov ecx, [0x00921FDC]
    Push(c, 0x7F7ABCu);  // 006FB5CF push 0x7F7ABC
    c.eax = c.esp + 0x14u;  // 006FB5D4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006FB5D8 push eax
    c.ecx = c.ecx + 0x488u;  // 006FB5D9 add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 006FB5DF mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x006FB5E8);  // 006FB5E3 call 0x00461120
    c.ecx = c.eax;  // 006FB5E8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FB5EF);  // 006FB5EA call 0x0011DD20
    W32(c.esp + 0x20u, c.ebx);  // 006FB5EF mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006FB5F3 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006FB5F7 mov [esp+0x28], ebx
    Push(c, 0x81B460u);  // 006FB5FB push 0x81B460
    c.ecx = c.esp + 0x10u;  // 006FB600 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 006FB604 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x006FB60D);  // 006FB608 call 0x0011EB50
    Push(c, c.ebx);  // 006FB60D push ebx
    c.ecx = c.esp + 0x24u;  // 006FB60E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006FB612 push ecx
    c.eax = 0xD786B4Cu;  // 006FB613 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FB618 push eax
    c.edx = c.esp + 0x18u;  // 006FB619 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006FB61D push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 006FB61E mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x006FB628);  // 006FB623 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006FB628 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006FB62B lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006FB62F mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006FB638);  // 006FB633 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006FB638 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006FB63F jz 0x006FB646
        c.ecx = c.eax + 0x4u;  // 006FB641 lea ecx, [eax+0x04]
        goto loc_006FB648;  // 006FB644 jmp 0x006FB648
    }
    c.ecx = 0u;  // 006FB646 xor ecx, ecx
loc_006FB648:
    c.eax = c.esp + 0x10u;  // 006FB648 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FB64C push eax
    c.edx = c.esp + 0x10u;  // 006FB64D lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FB651 push edx
    c.eax = c.esp + 0x28u;  // 006FB652 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006FB656 push eax
    Push(c, c.ecx);  // 006FB657 push ecx
    c.ecx = R32(c.ecx);  // 006FB658 mov ecx, [ecx]
    c.eax = c.esp;  // 006FB65A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006FB65C mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 006FB660 push 0x170A90
    Push(c, c.ebx);  // 006FB665 push ebx
    Push(c, c.ebx);  // 006FB666 push ebx
    Push(c, c.ebx);  // 006FB667 push ebx
    Push(c, c.ebx);  // 006FB668 push ebx
    W32(c.esp + 0x34u, c.edi);  // 006FB669 mov [esp+0x34], edi
    W32(c.esp + 0x30u, 0xBC19E113u);  // 006FB66D mov dword ptr [esp+0x30], 0xBC19E113
    W32(c.eax, c.ecx);  // 006FB675 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x006FB67C);  // 006FB677 call 0x0045DEF0
    c.eax = R32(0x921FDCu);  // 006FB67C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 006FB681 add esp, 0x24
    if (c.eax != c.ebx) {  // 006FB686 jz 0x006FB68D
        c.ecx = c.eax + 0x4u;  // 006FB688 lea ecx, [eax+0x04]
        goto loc_006FB68F;  // 006FB68B jmp 0x006FB68F
    }
    c.ecx = 0u;  // 006FB68D xor ecx, ecx
loc_006FB68F:
    c.edx = R32(c.ecx);  // 006FB68F mov edx, [ecx]
    c.eax = 0xBC19E113u;  // 006FB691 mov eax, 0xBC19E113
    Push(c, c.eax);  // 006FB696 push eax
    Push(c, c.ecx);  // 006FB697 push ecx
    c.eax = c.esp;  // 006FB698 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006FB69A mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 006FB69E mov [eax], edx
    CallAt(c, 0x0011E570, 0x006FB6A5);  // 006FB6A0 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006FB6A5 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FB6AA add esp, 0x08
    if (c.eax != c.ebx) {  // 006FB6AF jz 0x006FB6B6
        c.ecx = c.eax + 0x4u;  // 006FB6B1 lea ecx, [eax+0x04]
        goto loc_006FB6B8;  // 006FB6B4 jmp 0x006FB6B8
    }
    c.ecx = 0u;  // 006FB6B6 xor ecx, ecx
loc_006FB6B8:
    c.eax = c.esp + 0x20u;  // 006FB6B8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006FB6BC push eax
    Push(c, c.ecx);  // 006FB6BD push ecx
    c.ecx = R32(c.ecx);  // 006FB6BE mov ecx, [ecx]
    c.eax = c.esp;  // 006FB6C0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006FB6C2 mov [esp+0x20], esp
    Push(c, 0x6EECE0u);  // 006FB6C6 push 0x6EECE0
    Push(c, c.ebx);  // 006FB6CB push ebx
    Push(c, c.ebx);  // 006FB6CC push ebx
    Push(c, c.ebx);  // 006FB6CD push ebx
    Push(c, c.ebx);  // 006FB6CE push ebx
    W32(c.eax, c.ecx);  // 006FB6CF mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006FB6D6);  // 006FB6D1 call 0x004B1850
    c.eax = R32(c.esp + 0x3Cu);  // 006FB6D6 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 006FB6DA add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006FB6DF mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 006FB6E7 jz 0x006FB6F2
        Push(c, c.eax);  // 006FB6E9 push eax
        CallAt(c, 0x002F5E10, 0x006FB6EF);  // 006FB6EA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FB6EF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 006FB6F2 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 006FB6F6 pop edi
    c.esi = Pop(c);  // 006FB6F7 pop esi
    W32(c.fs_base, c.ecx);  // 006FB6F8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FB6FF pop ebx
    c.esp = c.esp + 0x2Cu;  // 006FB700 add esp, 0x2C
    return Ret(c);  // 006FB703 ret
}

// BroLvl_mons1_Event5MortarRunIntro (006FBD90): calls StringMap_Index_PROLOGUE_461120, StringMap_Index_PROLOGUE_461120 ("artillery_water"), Scr_StartThread_ent_str_PROLOGUE ("event5_mortarRun_introTree2"), Scr_Wait, the script interface's GScr_GetEntArray ("event5_mortarRun_introWaterMortar1"), Mission_Call15C390Then16FA40, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_KEL_INA_03_Mortars"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_MVT_04_LetsGo"), Scr_Wait, Scr_StartThread_ent_str_PROLOGUE ("event5_mortarRun_introTree1"), the script interface's GScr_PlaySoundWithNotify ("BAN_KEL_OhmanIcantdothi"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E05LAG_HAW_Wehavetoge"), the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_mons1_Event5MortarRunIntro(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006FBD90 push 0xFFFFFFFF
    Push(c, 0x361F69u);  // 006FBD92 push 0x361F69
    c.eax = R32(c.fs_base);  // 006FBD97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FBD9D push eax
    W32(c.fs_base, c.esp);  // 006FBD9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006FBDA5 sub esp, 0x0C
    c.ecx = R32(0x921FDCu);  // 006FBDA8 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 006FBDAE push ebx
    Push(c, c.esi);  // 006FBDAF push esi
    Push(c, c.edi);  // 006FBDB0 push edi
    c.eax = c.esp + 0xCu;  // 006FBDB1 lea eax, [esp+0x0C]
    c.ebx = 0x8C7CA2FFu;  // 006FBDB5 mov ebx, 0x8C7CA2FF
    Push(c, c.eax);  // 006FBDBA push eax
    c.ecx = c.ecx + 0x488u;  // 006FBDBB add ecx, 0x488
    W32(c.esp + 0x10u, c.ebx);  // 006FBDC1 mov [esp+0x10], ebx
    CallAt(c, 0x00461120, 0x006FBDCA);  // 006FBDC5 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 006FBDCD jnz 0x006FBDF5
        Push(c, 0x7F7ABCu);  // 006FBDCF push 0x7F7ABC
        c.ecx = c.esp + 0x10u;  // 006FBDD4 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006FBDD8 push ecx
        c.ecx = R32(0x921FDCu);  // 006FBDD9 mov ecx, [0x00921FDC]
        c.ecx = c.ecx + 0x488u;  // 006FBDDF add ecx, 0x488
        W32(c.esp + 0x14u, c.ebx);  // 006FBDE5 mov [esp+0x14], ebx
        CallAt(c, 0x00461120, 0x006FBDEE);  // 006FBDE9 call 0x00461120
        c.ecx = c.eax;  // 006FBDEE mov ecx, eax
        CallAt(c, 0x0011DD20, 0x006FBDF5);  // 006FBDF0 call 0x0011DD20
    }
    c.eax = R32(0x921FDCu);  // 006FBDF5 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006FBDFC jz 0x006FBE03
        c.esi = c.eax + 0x4u;  // 006FBDFE lea esi, [eax+0x04]
        goto loc_006FBE05;  // 006FBE01 jmp 0x006FBE05
    }
    c.esi = 0u;  // 006FBE03 xor esi, esi
loc_006FBE05:
    Push(c, 0x81BCACu);  // 006FBE05 push 0x81BCAC
    c.ecx = c.esp + 0x10u;  // 006FBE0A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006FBE13);  // 006FBE0E call 0x0011EB50
    c.edx = R32(c.esi);  // 006FBE13 mov edx, [esi]
    Push(c, c.eax);  // 006FBE15 push eax
    Push(c, c.ecx);  // 006FBE16 push ecx
    c.eax = c.esp;  // 006FBE17 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FBE19 mov [esp+0x1C], esp
    Push(c, 0x6DC570u);  // 006FBE1D push 0x6DC570
    Push(c, 0x0u);  // 006FBE22 push 0x00
    Push(c, 0x0u);  // 006FBE24 push 0x00
    Push(c, 0x0u);  // 006FBE26 push 0x00
    Push(c, 0x0u);  // 006FBE28 push 0x00
    W32(c.esp + 0x3Cu, 0x0u);  // 006FBE2A mov dword ptr [esp+0x3C], 0x00
    W32(c.eax, c.edx);  // 006FBE32 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006FBE39);  // 006FBE34 call 0x0045A7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 006FBE39 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 006FBE3C add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 006FBE3F lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.esi);  // 006FBE43 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006FBE4C);  // 006FBE47 call 0x0011D640
    Push(c, 0x3F000000u);  // 006FBE4C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006FBE56);  // 006FBE51 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006FBE56 add esp, 0x04
    Push(c, 0x81BC88u);  // 006FBE59 push 0x81BC88
    c.ecx = c.esp + 0x10u;  // 006FBE5E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006FBE67);  // 006FBE62 call 0x0011EB50
    Push(c, 0x0u);  // 006FBE67 push 0x00
    Push(c, 0x0u);  // 006FBE69 push 0x00
    Push(c, 0x0u);  // 006FBE6B push 0x00
    c.eax = c.esp + 0x18u;  // 006FBE6D lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006FBE71 push 0xD786B4C
    Push(c, c.eax);  // 006FBE76 push eax
    W32(c.esp + 0x34u, 0x1u);  // 006FBE77 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x006FBE85);  // 006FBE7F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006FBE85 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006FBE88 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 006FBE8C mov edi, eax
    W32(c.esp + 0x20u, c.esi);  // 006FBE8E mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006FBE97);  // 006FBE92 call 0x0011D640
    LoadSS(c, 0, R32(0x83EBF4u));  // 006FBE97 movss xmm0, dword ptr [0x0083EBF4]
    c.eax = c.ebx;  // 006FBE9F mov eax, ebx
    Push(c, c.eax);  // 006FBEA1 push eax
    Push(c, c.ecx);  // 006FBEA2 push ecx
    c.eax = c.esp;  // 006FBEA3 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FBEA5 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 006FBEA9 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x1Cu, c.esp);  // 006FBEB1 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 006FBEB5 push ecx
    c.eax = c.esp;  // 006FBEB6 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FBEB8 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 006FBEBC movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x20u, c.esp);  // 006FBEC4 mov [esp+0x20], esp
    Push(c, c.ecx);  // 006FBEC8 push ecx
    c.eax = c.esp;  // 006FBEC9 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FBECB movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 006FBECF movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x24u, c.esp);  // 006FBED7 mov [esp+0x24], esp
    Push(c, c.ecx);  // 006FBEDB push ecx
    c.eax = c.esp;  // 006FBEDC mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FBEDE movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 006FBEE2 movss xmm0, dword ptr [0x0083EB98]
    W32(c.esp + 0x28u, c.esp);  // 006FBEEA mov [esp+0x28], esp
    Push(c, c.ecx);  // 006FBEEE push ecx
    c.eax = c.esp;  // 006FBEEF mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FBEF1 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ECF4u));  // 006FBEF5 movss xmm0, dword ptr [0x0083ECF4]
    W32(c.esp + 0x2Cu, c.esp);  // 006FBEFD mov [esp+0x2C], esp
    Push(c, c.ecx);  // 006FBF01 push ecx
    c.eax = c.esp;  // 006FBF02 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006FBF04 mov [esp+0x30], esp
    Push(c, c.ecx);  // 006FBF08 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 006FBF09 movss [eax], xmm0
    c.eax = c.esp;  // 006FBF0D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006FBF0F mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 006FBF13 mov [eax], edi
    CallAt(c, 0x001705A0, 0x006FBF1A);  // 006FBF15 call 0x001705A0
    Push(c, 0x3F800000u);  // 006FBF1A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006FBF24);  // 006FBF1F call 0x0011E4F0
    c.esp = c.esp + 0x24u;  // 006FBF24 add esp, 0x24
    Push(c, 0x8087ECu);  // 006FBF27 push 0x8087EC
    c.ecx = c.esp + 0x10u;  // 006FBF2C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006FBF35);  // 006FBF30 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 006FBF35 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x858u);  // 006FBF3B mov eax, [ecx+0x858]
    Push(c, 0x0u);  // 006FBF41 push 0x00
    Push(c, 0xDFB0A493u);  // 006FBF43 push 0xDFB0A493
    c.edx = c.esp + 0x14u;  // 006FBF48 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006FBF4C push edx
    Push(c, c.eax);  // 006FBF4D push eax
    W32(c.esp + 0x30u, 0x2u);  // 006FBF4E mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x92220Cu), 0x006FBF5C);  // 006FBF56 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006FBF5C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006FBF5F lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.esi);  // 006FBF63 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006FBF6C);  // 006FBF67 call 0x0011D640
    c.eax = 0xDFB0A493u;  // 006FBF6C mov eax, 0xDFB0A493
    Push(c, c.eax);  // 006FBF71 push eax
    Push(c, c.ecx);  // 006FBF72 push ecx
    c.ecx = R32(0x921FDCu);  // 006FBF73 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x858u);  // 006FBF79 mov edx, [ecx+0x858]
    c.eax = c.esp;  // 006FBF7F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FBF81 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 006FBF85 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006FBF8C);  // 006FBF87 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006FBF8C add esp, 0x08
    Push(c, 0x7F5914u);  // 006FBF8F push 0x7F5914
    c.ecx = c.esp + 0x10u;  // 006FBF94 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006FBF9D);  // 006FBF98 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006FBF9D mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9FCu);  // 006FBFA2 mov eax, [eax+0x9FC]
    Push(c, 0x0u);  // 006FBFA8 push 0x00
    Push(c, 0x0u);  // 006FBFAA push 0x00
    c.ecx = c.esp + 0x14u;  // 006FBFAC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006FBFB0 push ecx
    Push(c, c.eax);  // 006FBFB1 push eax
    W32(c.esp + 0x30u, 0x3u);  // 006FBFB2 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x92220Cu), 0x006FBFC0);  // 006FBFBA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006FBFC0 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006FBFC3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.esi);  // 006FBFC7 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006FBFD0);  // 006FBFCB call 0x0011D640
    Push(c, 0x3F800000u);  // 006FBFD0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006FBFDA);  // 006FBFD5 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006FBFDA mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 006FBFDF add esp, 0x04
    if (c.eax != 0) {  // 006FBFE4 jz 0x006FBFEB
        c.ebx = c.eax + 0x4u;  // 006FBFE6 lea ebx, [eax+0x04]
        goto loc_006FBFED;  // 006FBFE9 jmp 0x006FBFED
    }
    c.ebx = 0u;  // 006FBFEB xor ebx, ebx
loc_006FBFED:
    Push(c, 0x81BC6Cu);  // 006FBFED push 0x81BC6C
    c.ecx = c.esp + 0x10u;  // 006FBFF2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006FBFFB);  // 006FBFF6 call 0x0011EB50
    c.edx = R32(c.ebx);  // 006FBFFB mov edx, [ebx]
    Push(c, c.eax);  // 006FBFFD push eax
    Push(c, c.ecx);  // 006FBFFE push ecx
    c.eax = c.esp;  // 006FBFFF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FC001 mov [esp+0x1C], esp
    Push(c, 0x6DC570u);  // 006FC005 push 0x6DC570
    Push(c, 0x0u);  // 006FC00A push 0x00
    Push(c, 0x0u);  // 006FC00C push 0x00
    Push(c, 0x0u);  // 006FC00E push 0x00
    Push(c, 0x0u);  // 006FC010 push 0x00
    W32(c.esp + 0x3Cu, 0x4u);  // 006FC012 mov dword ptr [esp+0x3C], 0x04
    W32(c.eax, c.edx);  // 006FC01A mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006FC021);  // 006FC01C call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006FC021 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 006FC024 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.esi);  // 006FC028 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006FC031);  // 006FC02C call 0x0011D640
    Push(c, 0x80AD34u);  // 006FC031 push 0x80AD34
    c.ecx = c.esp + 0x10u;  // 006FC036 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006FC03F);  // 006FC03A call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006FC03F mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x858u);  // 006FC044 mov eax, [eax+0x858]
    Push(c, 0x0u);  // 006FC04A push 0x00
    Push(c, 0xF7458E42u);  // 006FC04C push 0xF7458E42
    c.ecx = c.esp + 0x14u;  // 006FC051 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006FC055 push ecx
    Push(c, c.eax);  // 006FC056 push eax
    W32(c.esp + 0x30u, 0x5u);  // 006FC057 mov dword ptr [esp+0x30], 0x05
    CallAt(c, R32(0x92220Cu), 0x006FC065);  // 006FC05F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006FC065 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006FC068 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.esi);  // 006FC06C mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006FC075);  // 006FC070 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006FC075 mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006FC07B mov eax, 0xF7458E42
    Push(c, c.eax);  // 006FC080 push eax
    Push(c, c.ecx);  // 006FC081 push ecx
    c.ecx = R32(c.edx + 0x858u);  // 006FC082 mov ecx, [edx+0x858]
    c.eax = c.esp;  // 006FC088 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FC08A mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006FC08E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006FC095);  // 006FC090 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006FC095 add esp, 0x08
    Push(c, 0x81BC50u);  // 006FC098 push 0x81BC50
    c.ecx = c.esp + 0x14u;  // 006FC09D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FC0A6);  // 006FC0A1 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006FC0A6 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 006FC0AC mov eax, [edx+0xA78]
    Push(c, 0x0u);  // 006FC0B2 push 0x00
    Push(c, 0x0u);  // 006FC0B4 push 0x00
    c.ecx = c.esp + 0x18u;  // 006FC0B6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006FC0BA push ecx
    Push(c, c.eax);  // 006FC0BB push eax
    W32(c.esp + 0x30u, 0x6u);  // 006FC0BC mov dword ptr [esp+0x30], 0x06
    CallAt(c, R32(0x92220Cu), 0x006FC0CA);  // 006FC0C4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006FC0CA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006FC0CD lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 006FC0D1 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006FC0DA);  // 006FC0D5 call 0x0011D640
    Push(c, c.edi);  // 006FC0DA push edi
    CallAt(c, R32(0x922540u), 0x006FC0E1);  // 006FC0DB call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 006FC0E1 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 006FC0E5 add esp, 0x04
    c.edi = Pop(c);  // 006FC0E8 pop edi
    c.esi = Pop(c);  // 006FC0E9 pop esi
    W32(c.fs_base, c.ecx);  // 006FC0EA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FC0F1 pop ebx
    c.esp = c.esp + 0x18u;  // 006FC0F2 add esp, 0x18
    return Ret(c);  // 006FC0F5 ret
}

// BroLvl_mons1_EndOn_StringMap_Index_PROLOGUE_461120_tracer_flak_distant (006FF9C0): calls the script interface's Scr_EndOn, StringMap_Index_PROLOGUE_461120 ("tracer_flak_distant"), Scr_GetEntArray, DynArray_Resize, the script interface's ScrEnt_GetOrigin, Scr_StartThread_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO, Scr_WaitFrames, Scr_WaitTill, Scr_Wait, Scr_StartThread_ent_ptrvec_ORAN, Scr_Free; sets to 1 the byte +0x4C of an object it holds (the level object for a notify); threads of BroScr_SpawnLoopSoundOrigin; in an SEH frame, its script strings released
void BroLvl_mons1_EndOn_StringMap_Index_PROLOGUE_461120_tracer_flak_distant(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006FF9C0 push 0xFFFFFFFF
    Push(c, 0x36238Eu);  // 006FF9C2 push 0x36238E
    c.eax = R32(c.fs_base);  // 006FF9C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FF9CD push eax
    W32(c.fs_base, c.esp);  // 006FF9CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006FF9D5 sub esp, 0x2C
    Push(c, c.ebx);  // 006FF9D8 push ebx
    Push(c, c.ebp);  // 006FF9D9 push ebp
    Push(c, c.esi);  // 006FF9DA push esi
    Push(c, c.edi);  // 006FF9DB push edi
    c.eax = R32(c.esp + 0x50u);  // 006FF9DC mov eax, [esp+0x50]
    c.ebx = 0u;  // 006FF9E0 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x44u, c.ebx);  // 006FF9E4 mov [esp+0x44], ebx
    if (ua == ub) goto loc_006FFBC1;  // 006FF9E8 jz 0x006FFBC1
    c.eax = R32(0x921FDCu);  // 006FF9EE mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006FF9F5 jz 0x006FF9FC
        c.eax = c.eax + 0x4u;  // 006FF9F7 add eax, 0x04
        goto loc_006FF9FE;  // 006FF9FA jmp 0x006FF9FE
    }
    c.eax = 0u;  // 006FF9FC xor eax, eax
loc_006FF9FE:
    c.ebp = R32(c.esp + 0x6Cu);  // 006FF9FE mov ebp, [esp+0x6C]
    c.eax = R32(c.eax);  // 006FFA02 mov eax, [eax]
    Push(c, c.ebp);  // 006FFA04 push ebp
    Push(c, c.eax);  // 006FFA05 push eax
    CallAt(c, R32(0x922188u), 0x006FFA0C);  // 006FFA06 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006FFA0C add esp, 0x08
    W32(c.esp + 0x18u, c.ebx);  // 006FFA0F mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006FFA13 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006FFA17 mov [esp+0x20], ebx
    c.ecx = R32(0x921FDCu);  // 006FFA1B mov ecx, [0x00921FDC]
    Push(c, 0x7F7E30u);  // 006FFA21 push 0x7F7E30
    c.eax = c.esp + 0x14u;  // 006FFA26 lea eax, [esp+0x14]
    c.edi = 0x856FEC1Cu;  // 006FFA2A mov edi, 0x856FEC1C
    Push(c, c.eax);  // 006FFA2F push eax
    c.ecx = c.ecx + 0x57Cu;  // 006FFA30 add ecx, 0x57C
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 006FFA36 mov byte ptr [esp+0x4C], 0x01
    W32(c.esp + 0x18u, c.edi);  // 006FFA3B mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x006FFA44);  // 006FFA3F call 0x00461120
    c.ecx = c.eax;  // 006FFA44 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FFA4B);  // 006FFA46 call 0x0011DD20
    Push(c, c.ebx);  // 006FFA4B push ebx
    c.ecx = c.esp + 0x1Cu;  // 006FFA4C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006FFA50 push ecx
    c.eax = 0xD786B4Cu;  // 006FFA51 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FFA56 push eax
    c.edx = c.esp + 0x5Cu;  // 006FFA57 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006FFA5B push edx
    CallAt(c, 0x0011F5D0, 0x006FFA61);  // 006FFA5C call 0x0011F5D0
    c.eax = R32(c.esp + 0x2Cu);  // 006FFA61 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 006FFA65 add esp, 0x10
    if (c.eax == c.ebx) goto loc_006FFBAC;  // 006FFA6A jz 0x006FFBAC
    c.ecx = R32(c.esp + 0x20u);  // 006FFA70 mov ecx, [esp+0x20]
    c.eax = 0u;  // 006FFA74 xor eax, eax
    c.esi = 0u;  // 006FFA76 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006FFA7A setnle al
    if (c.eax == c.ebx) goto loc_006FFB4D;  // 006FFA7F jz 0x006FFB4D
    W32(c.esp + 0x10u, c.edi);  // 006FFA85 mov [esp+0x10], edi
    c.esp = c.esp;  // 006FFA89 lea esp, [esp]
loc_006FFA90:
    c.eax = R32(0x921FDCu);  // 006FFA90 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006FFA97 jz 0x006FFA9E
        c.edi = c.eax + 0x4u;  // 006FFA99 lea edi, [eax+0x04]
        goto loc_006FFAA0;  // 006FFA9C jmp 0x006FFAA0
    }
    c.edi = 0u;  // 006FFA9E xor edi, edi
loc_006FFAA0:
    if (c.esi < c.ecx) {  // 006FFAA2 jnb 0x006FFAAD
        c.eax = R32(c.esp + 0x18u);  // 006FFAA4 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 006FFAA8 lea eax, [eax+esi*4]
        goto loc_006FFAC5;  // 006FFAAB jmp 0x006FFAC5
    }
    c.eax = c.esi + 0x1u;  // 006FFAAD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006FFAB0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006FFAB3 push ecx
    Push(c, c.eax);  // 006FFAB4 push eax
    c.ecx = c.esp + 0x20u;  // 006FFAB5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006FFABE);  // 006FFAB9 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 006FFABE mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 006FFAC2 lea eax, [edx+esi*4]
loc_006FFAC5:
    c.eax = R32(c.eax);  // 006FFAC5 mov eax, [eax]
    Push(c, c.eax);  // 006FFAC7 push eax
    c.ecx = c.esp + 0x34u;  // 006FFAC8 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006FFACC push ecx
    CallAt(c, R32(0x922B20u), 0x006FFAD3);  // 006FFACD call [0x00922B20]
    c.edx = R32(c.eax);  // 006FFAD3 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006FFAD5 mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 006FFAD8 add esp, 0x08
    W32(c.esp + 0x24u, c.edx);  // 006FFADB mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 006FFADF mov edx, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 006FFAE2 mov [esp+0x28], ecx
    c.eax = c.esp + 0x6Cu;  // 006FFAE6 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 006FFAEA push eax
    W32(c.esp + 0x30u, c.edx);  // 006FFAEB mov [esp+0x30], edx
    c.ecx = c.esp + 0x6Cu;  // 006FFAEF lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 006FFAF3 push ecx
    c.edx = c.esp + 0x6Cu;  // 006FFAF4 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 006FFAF8 push edx
    c.eax = c.esp + 0x6Cu;  // 006FFAF9 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 006FFAFD push eax
    c.ecx = c.esp + 0x6Cu;  // 006FFAFE lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 006FFB02 push ecx
    c.edx = c.esp + 0x6Cu;  // 006FFB03 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 006FFB07 push edx
    c.eax = c.esp + 0x6Cu;  // 006FFB08 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 006FFB0C push eax
    c.ecx = c.esp + 0x40u;  // 006FFB0D lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006FFB11 push ecx
    c.edx = c.esp + 0x30u;  // 006FFB12 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006FFB16 push edx
    Push(c, c.ecx);  // 006FFB17 push ecx
    c.ecx = R32(c.edi);  // 006FFB18 mov ecx, [edi]
    c.eax = c.esp;  // 006FFB1A mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006FFB1C mov [esp+0x3C], esp
    Push(c, 0x1653B0u);  // 006FFB20 push 0x1653B0
    Push(c, c.ebx);  // 006FFB25 push ebx
    Push(c, c.ebx);  // 006FFB26 push ebx
    Push(c, c.ebx);  // 006FFB27 push ebx
    Push(c, c.ebx);  // 006FFB28 push ebx
    W32(c.eax, c.ecx);  // 006FFB29 mov [eax], ecx
    CallAt(c, 0x00660510, 0x006FFB30);  // 006FFB2B call 0x00660510
    Push(c, c.ebx);  // 006FFB30 push ebx
    CallAt(c, 0x0011E540, 0x006FFB36);  // 006FFB31 call 0x0011E540
    c.ecx = R32(c.esp + 0x60u);  // 006FFB36 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x40u;  // 006FFB3A add esp, 0x40
    c.esi = c.esi + 1u;  // 006FFB3D inc esi
    c.eax = 0u;  // 006FFB3E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006FFB42 setl al
    if (c.eax != c.ebx) goto loc_006FFA90;  // 006FFB47 jnz 0x006FFA90
loc_006FFB4D:
    c.eax = R32(0x921FDCu);  // 006FFB4D mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006FFB54 jz 0x006FFB5B
        c.ecx = c.eax + 0x4u;  // 006FFB56 lea ecx, [eax+0x04]
        goto loc_006FFB5D;  // 006FFB59 jmp 0x006FFB5D
    }
    c.ecx = 0u;  // 006FFB5B xor ecx, ecx
loc_006FFB5D:
    c.edx = R32(c.ecx);  // 006FFB5D mov edx, [ecx]
    Push(c, c.ebp);  // 006FFB5F push ebp
    Push(c, c.ecx);  // 006FFB60 push ecx
    c.eax = c.esp;  // 006FFB61 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FFB63 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 006FFB67 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006FFB6E);  // 006FFB69 call 0x0011E570
    Push(c, 0x3E800000u);  // 006FFB6E push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006FFB78);  // 006FFB73 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006FFB78 mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 006FFB7D add esp, 0x0C
    if (c.eax != c.ebx) {  // 006FFB82 jz 0x006FFB89
        c.ecx = c.eax + 0x4u;  // 006FFB84 lea ecx, [eax+0x04]
        goto loc_006FFB8B;  // 006FFB87 jmp 0x006FFB8B
    }
    c.ecx = 0u;  // 006FFB89 xor ecx, ecx
loc_006FFB8B:
    c.eax = c.esp + 0x18u;  // 006FFB8B lea eax, [esp+0x18]
    Push(c, c.eax);  // 006FFB8F push eax
    Push(c, c.ecx);  // 006FFB90 push ecx
    c.ecx = R32(c.ecx);  // 006FFB91 mov ecx, [ecx]
    c.eax = c.esp;  // 006FFB93 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FFB95 mov [esp+0x1C], esp
    Push(c, 0x6EECE0u);  // 006FFB99 push 0x6EECE0
    Push(c, c.ebx);  // 006FFB9E push ebx
    Push(c, c.ebx);  // 006FFB9F push ebx
    Push(c, c.ebx);  // 006FFBA0 push ebx
    Push(c, c.ebx);  // 006FFBA1 push ebx
    W32(c.eax, c.ecx);  // 006FFBA2 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006FFBA9);  // 006FFBA4 call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 006FFBA9 add esp, 0x1C
loc_006FFBAC:
    c.eax = R32(c.esp + 0x18u);  // 006FFBAC mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006FFBB2 mov byte ptr [esp+0x44], bl
    if (ua == ub) goto loc_006FFBC1;  // 006FFBB6 jz 0x006FFBC1
    Push(c, c.eax);  // 006FFBB8 push eax
    CallAt(c, 0x002F5E10, 0x006FFBBE);  // 006FFBB9 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006FFBBE add esp, 0x04
loc_006FFBC1:
    c.ecx = c.esp + 0x50u;  // 006FFBC1 lea ecx, [esp+0x50]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006FFBC5 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006FFBD2);  // 006FFBCD call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 006FFBD2 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 006FFBD6 pop edi
    c.esi = Pop(c);  // 006FFBD7 pop esi
    c.ebp = Pop(c);  // 006FFBD8 pop ebp
    W32(c.fs_base, c.ecx);  // 006FFBD9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FFBE0 pop ebx
    c.esp = c.esp + 0x38u;  // 006FFBE1 add esp, 0x38
    return Ret(c);  // 006FFBE4 ret
}

// BroLvl_mons1_DroneAiAnim_2 (00702720): calls Scr_EndOnString ("death"), ScrCall_ScrEnt_GetAnimname, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's ScrEnt_SetAnimname ("drone_ai"), ScrField_fire_sound_IsDefined_MONS1_6E0870, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScrIface_Jump9E8 ("idle", "idle"), ScriptKeyTable_GetString, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScrIface_Jump9E8, KasserinePass_Call52F900, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_HashScriptString, HashMap_Index_PROLOGUE_13, HashMap_Dtor_PROLOGUE_2, Scr_HashName ("stop_anim"), the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames (notify hashes 0xFFFFFFFF, 0x62DA55D6, 0x9FCB880F, 0xB7C14635); sets to 1 the bytes +0x44, +0x44, +0x44 of an object it holds (the level object for a notify); threads of BroLvl_mons1_DroneAiAnim; in an SEH frame, its script strings released
void BroLvl_mons1_DroneAiAnim_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00702720 push 0xFFFFFFFF
    Push(c, 0x362452u);  // 00702722 push 0x362452
    c.eax = R32(c.fs_base);  // 00702727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0070272D push eax
    W32(c.fs_base, c.esp);  // 0070272E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00702735 sub esp, 0x2C
    Push(c, c.ebx);  // 00702738 push ebx
    Push(c, c.ebp);  // 00702739 push ebp
    Push(c, c.esi);  // 0070273A push esi
    Push(c, c.edi);  // 0070273B push edi
    c.edi = R32(c.esp + 0x4Cu);  // 0070273C mov edi, [esp+0x4C]
    Push(c, 0x831F60u);  // 00702740 push 0x831F60
    Push(c, c.ecx);  // 00702745 push ecx
    c.eax = c.esp;  // 00702746 mov eax, esp
    W32(c.esp + 0x4Cu, 0x1u);  // 00702748 mov dword ptr [esp+0x4C], 0x01
    W32(c.esp + 0x18u, c.esp);  // 00702750 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00702754 mov [eax], edi
    CallAt(c, 0x0011D930, 0x0070275B);  // 00702756 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0070275B add esp, 0x08
    c.eax = c.esp + 0x10u;  // 0070275E lea eax, [esp+0x10]
    Push(c, c.eax);  // 00702762 push eax
    c.ecx = c.esp + 0x50u;  // 00702763 lea ecx, [esp+0x50]
    CallAt(c, 0x0011A170, 0x0070276C);  // 00702767 call 0x0011A170
    Push(c, c.eax);  // 0070276C push eax
    Push(c, c.edi);  // 0070276D push edi
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0070276E mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011DB20, 0x00702778);  // 00702773 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00702778 add esp, 0x04
    if (c.eax == 0) {  // 0070277D jnz 0x00702784
        c.eax = 0x922E94u;  // 0070277F mov eax, 0x922E94
    }
    Push(c, 0x62DA55D6u);  // 00702784 push 0x62DA55D6
    c.ecx = c.eax;  // 00702789 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00702790);  // 0070278B call 0x00458DA0
    c.ecx = c.eax;  // 00702790 mov ecx, eax
    CallAt(c, 0x0011D600, 0x00702797);  // 00702792 call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 00702797 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0070279B mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D640, 0x007027A5);  // 007027A0 call 0x0011D640
    Push(c, 0x81A338u);  // 007027A5 push 0x81A338
    c.ecx = c.esp + 0x50u;  // 007027AA lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x007027B3);  // 007027AE call 0x0011EB50
    Push(c, c.ecx);  // 007027B3 push ecx
    c.edx = c.esp + 0x50u;  // 007027B4 lea edx, [esp+0x50]
    c.ecx = c.esp;  // 007027B8 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007027BA mov [esp+0x14], esp
    Push(c, c.edx);  // 007027BE push edx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 007027BF mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011D5E0, 0x007027C9);  // 007027C4 call 0x0011D5E0
    Push(c, c.edi);  // 007027C9 push edi
    CallAt(c, R32(0x922C44u), 0x007027D0);  // 007027CA call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007027D0 add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 007027D3 lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 007027D7 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D640, 0x007027E1);  // 007027DC call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x54u)));  // 007027E1 mov al, byte ptr [esp+0x54]
    if ((c.eax & 0xFF) != 0) goto loc_00702838;  // 007027E7 jnz 0x00702838
    Push(c, c.ecx);  // 007027E9 push ecx
    c.eax = c.esp;  // 007027EA mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 007027EC mov [esp+0x50], esp
    c.esi = c.esp + 0x50u;  // 007027F0 lea esi, [esp+0x50]
    W32(c.eax, c.edi);  // 007027F4 mov [eax], edi
    CallAt(c, 0x006E0870, 0x007027FB);  // 007027F6 call 0x006E0870
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007027FB mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007027FD add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00702838;  // 00702802 jz 0x00702838
    c.eax = c.esp + 0x50u;  // 00702804 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00702808 push eax
    Push(c, c.edi);  // 00702809 push edi
    CallAt(c, 0x0011DB20, 0x0070280F);  // 0070280A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0070280F add esp, 0x04
    if (c.eax == 0) {  // 00702814 jnz 0x0070281B
        c.eax = 0x922E94u;  // 00702816 mov eax, 0x922E94
    }
    Push(c, 0x9FCB880Fu);  // 0070281B push 0x9FCB880F
    c.ecx = c.eax;  // 00702820 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00702827);  // 00702822 call 0x00458DA0
    Push(c, c.eax);  // 00702827 push eax
    CallAt(c, 0x0011D820, 0x0070282D);  // 00702828 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0070282D add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_007029A5;  // 00702832 jnz 0x007029A5
loc_00702838:
    c.ecx = c.esp + 0x50u;  // 00702838 lea ecx, [esp+0x50]
    Push(c, 0x804310u);  // 0070283C push 0x804310
    Push(c, c.ecx);  // 00702841 push ecx
    CallAt(c, 0x0011D7C0, 0x00702847);  // 00702842 call 0x0011D7C0
    c.eax = R32(c.esp + 0x58u);  // 00702847 mov eax, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 0070284B add esp, 0x08
    if (c.eax == 0) {  // 00702850 jnz 0x00702881
        Push(c, 0x804310u);  // 00702852 push 0x804310
        Push(c, c.edi);  // 00702857 push edi
        CallAt(c, 0x0011DB20, 0x0070285D);  // 00702858 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0070285D add esp, 0x04
        if (c.eax == 0) {  // 00702862 jnz 0x00702869
            c.eax = 0x922E94u;  // 00702864 mov eax, 0x922E94
        }
        Push(c, 0x9FCB880Fu);  // 00702869 push 0x9FCB880F
        c.ecx = c.eax;  // 0070286E mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00702875);  // 00702870 call 0x00458DA0
        c.ecx = c.eax;  // 00702875 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x0070287C);  // 00702877 call 0x0011DD20
        goto loc_0070293B;  // 0070287C jmp 0x0070293B
    }
    c.edx = c.esp + 0x50u;  // 00702881 lea edx, [esp+0x50]
    Push(c, c.edx);  // 00702885 push edx
    Push(c, c.edi);  // 00702886 push edi
    CallAt(c, 0x0011DB20, 0x0070288C);  // 00702887 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0070288C add esp, 0x04
    if (c.eax == 0) {  // 00702891 jnz 0x00702898
        c.eax = 0x922E94u;  // 00702893 mov eax, 0x922E94
    }
    Push(c, 0x9FCB880Fu);  // 00702898 push 0x9FCB880F
    c.ecx = c.eax;  // 0070289D mov ecx, eax
    CallAt(c, 0x00458DA0, 0x007028A4);  // 0070289F call 0x00458DA0
    c.ecx = c.eax;  // 007028A4 mov ecx, eax
    CallAt(c, 0x0011D600, 0x007028AB);  // 007028A6 call 0x0011D600
    c.eax = R32(0x921FDCu);  // 007028AB mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x4u);  // 007028B0 mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 007028B3 push ecx
    CallAt(c, 0x0011DB20, 0x007028B9);  // 007028B4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007028B9 add esp, 0x04
    if (c.eax == 0) {  // 007028BE jnz 0x007028C5
        c.eax = 0x922E94u;  // 007028C0 mov eax, 0x922E94
    }
    c.edx = c.esp + 0x14u;  // 007028C5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007028C9 push edx
    c.ecx = c.eax + 0x14u;  // 007028CA lea ecx, [eax+0x14]
    CallAt(c, 0x0011BDC0, 0x007028D2);  // 007028CD call 0x0011BDC0
    c.ebx = c.eax;  // 007028D2 mov ebx, eax
    Push(c, c.edi);  // 007028D4 push edi
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 007028D5 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011DB20, 0x007028DF);  // 007028DA call 0x0011DB20
    c.esi = c.eax;  // 007028DF mov esi, eax
    c.esp = c.esp + 0x4u;  // 007028E1 add esp, 0x04
    if (c.esi == 0) {  // 007028E6 jnz 0x007028ED
        c.esi = 0x922E94u;  // 007028E8 mov esi, 0x922E94
    }
    Push(c, 0xB7C14635u);  // 007028ED push 0xB7C14635
    c.ecx = c.esi;  // 007028F2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007028F9);  // 007028F4 call 0x0011DB70
    c.ebp = c.eax;  // 007028F9 mov ebp, eax
    if (c.ebp == 0) {  // 007028FD jnz 0x0070290E
        Push(c, c.eax);  // 007028FF push eax
        Push(c, 0xB7C14635u);  // 00702900 push 0xB7C14635
        c.ecx = c.esi;  // 00702905 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0070290C);  // 00702907 call 0x0011EA10
        c.ebp = c.eax;  // 0070290C mov ebp, eax
    }
    c.eax = c.esp + 0x50u;  // 0070290E lea eax, [esp+0x50]
    Push(c, c.eax);  // 00702912 push eax
    c.ecx = c.esp + 0x50u;  // 00702913 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00702917 push ecx
    CallAt(c, 0x0011D8B0, 0x0070291D);  // 00702918 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 0070291D add esp, 0x08
    Push(c, c.eax);  // 00702920 push eax
    c.ecx = c.ebx;  // 00702921 mov ecx, ebx
    CallAt(c, 0x00461030, 0x00702928);  // 00702923 call 0x00461030
    c.edx = R32(c.eax);  // 00702928 mov edx, [eax]
    c.ecx = c.esp + 0x14u;  // 0070292A lea ecx, [esp+0x14]
    W32(c.ebp, c.edx);  // 0070292E mov [ebp], edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00702931 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0045EC50, 0x0070293B);  // 00702936 call 0x0045EC50
loc_0070293B:
    c.eax = c.esp + 0x4Cu;  // 0070293B lea eax, [esp+0x4C]
    Push(c, 0x81B12Cu);  // 0070293F push 0x81B12C
    Push(c, c.eax);  // 00702944 push eax
    CallAt(c, 0x0011D890, 0x0070294A);  // 00702945 call 0x0011D890
    c.eax = R32(c.eax);  // 0070294A mov eax, [eax]
    Push(c, c.eax);  // 0070294C push eax
    Push(c, c.edi);  // 0070294D push edi
    CallAt(c, R32(0x9221A4u), 0x00702954);  // 0070294E call [0x009221A4]
    Push(c, 0x2u);  // 00702954 push 0x02
    CallAt(c, 0x0011E540, 0x0070295B);  // 00702956 call 0x0011E540
    Push(c, 0xCu);  // 0070295B push 0x0C
    CallAt(c, R32(0x922928u), 0x00702963);  // 0070295D call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00702963 add esp, 0x18
    if (c.eax != 0) {  // 00702968 jz 0x0070297C
        W32(c.eax, 0x7F5BA0u);  // 0070296A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EF210u);  // 00702970 mov dword ptr [eax+0x04], 0x6EF210
        W32(c.eax + 0x8u, c.edi);  // 00702977 mov [eax+0x08], edi
        goto loc_0070297E;  // 0070297A jmp 0x0070297E
    }
    c.eax = 0u;  // 0070297C xor eax, eax
loc_0070297E:
    Push(c, 0x0u);  // 0070297E push 0x00
    Push(c, c.eax);  // 00702980 push eax
    Push(c, c.edi);  // 00702981 push edi
    Push(c, 0x0u);  // 00702982 push 0x00
    Push(c, 0x0u);  // 00702984 push 0x00
    Push(c, 0x0u);  // 00702986 push 0x00
    CallAt(c, R32(0x922168u), 0x0070298E);  // 00702988 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0070298E add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x00702997);  // 00702991 call [0x0092218C]
    if ((c.eax & 0xFF) == 0) goto loc_007029A5;  // 00702999 jz 0x007029A5
    Push(c, 0x0u);  // 0070299B push 0x00
    CallAt(c, 0x0011E540, 0x007029A2);  // 0070299D call 0x0011E540
    c.esp = c.esp + 0x4u;  // 007029A2 add esp, 0x04
loc_007029A5:
    c.ecx = c.esp + 0x50u;  // 007029A5 lea ecx, [esp+0x50]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 007029A9 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x007029B3);  // 007029AE call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 007029B3 lea ecx, [esp+0x5C]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 007029B7 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007029C4);  // 007029BF call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 007029C4 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 007029C8 pop edi
    c.esi = Pop(c);  // 007029C9 pop esi
    c.ebp = Pop(c);  // 007029CA pop ebp
    W32(c.fs_base, c.ecx);  // 007029CB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007029D2 pop ebx
    c.esp = c.esp + 0x38u;  // 007029D3 add esp, 0x38
    return Ret(c);  // 007029D6 ret
}

// BroLvl_mons1_StartThreadFunctor1_ScrIface_Jump9E8_703EA0 (00703EA0): calls Scr_StartThreadFunctor1, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_SetOrigin, Scr_Wait (4 times) (the same code as BroLvl_gela_StartThreadFunctor1_ScrIface_Jump9E8, 0x005DD6A0, of GELA)
void BroLvl_mons1_StartThreadFunctor1_ScrIface_Jump9E8_703EA0(X86Context& c) {
    c.esp = c.esp - 0x3Cu;  // 00703EA0 sub esp, 0x3C
    LoadSS(c, 0, R32(0x922EACu));  // 00703EA3 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.ebx);  // 00703EAB push ebx
    Push(c, c.ebp);  // 00703EAC push ebp
    Push(c, c.esi);  // 00703EAD push esi
    c.esi = R32(c.esp + 0x4Cu);  // 00703EAE mov esi, [esp+0x4C]
    Push(c, c.edi);  // 00703EB2 push edi
    Push(c, c.ecx);  // 00703EB3 push ecx
    c.eax = c.esp;  // 00703EB4 mov eax, esp
    Push(c, 0x6FE190u);  // 00703EB6 push 0x6FE190
    Push(c, 0x0u);  // 00703EBB push 0x00
    Push(c, 0x0u);  // 00703EBD push 0x00
    Push(c, 0x0u);  // 00703EBF push 0x00
    Push(c, 0x0u);  // 00703EC1 push 0x00
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00703EC3 movss [esp+0x30], xmm0
    W32(c.eax, c.esi);  // 00703EC9 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00703ED0);  // 00703ECB call 0x0011A910
    LoadSS(c, 0, R32(0x922EB8u));  // 00703ED0 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x18u;  // 00703ED8 add esp, 0x18
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00703EDB movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00703EE1 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00703EE7 movss [esp+0x30], xmm0
    c.ecx = c.ecx;  // 00703EED lea ecx, [ecx]
loc_00703EF0:
    LoadSS(c, 0, R32(0x83F010u));  // 00703EF0 movss xmm0, dword ptr [0x0083F010]
    c.ebx = 0u;  // 00703EF8 xor ebx, ebx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00703EFA movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.ebx);  // 00703F00 mov [esp+0x10], ebx
    c.edi = 0x1u;  // 00703F04 mov edi, 0x01
    c.esp = c.esp;  // 00703F09 lea esp, [esp]
loc_00703F10:
    Push(c, c.esi);  // 00703F10 push esi
    CallAt(c, 0x0011DB20, 0x00703F16);  // 00703F11 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00703F16 add esp, 0x04
    if (c.eax == 0) {  // 00703F1B jnz 0x00703F22
        c.eax = 0x922E94u;  // 00703F1D mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 00703F22 push 0x1CD93
    c.ecx = c.eax;  // 00703F27 mov ecx, eax
    CallAt(c, 0x00602A40, 0x00703F2E);  // 00703F29 call 0x00602A40
    c.edx = R32(c.eax + 0x8u);  // 00703F2E mov edx, [eax+0x08]
    c.ecx = c.edi - 0x1u;  // 00703F31 lea ecx, [edi-0x01]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_00704056;  // 00703F36 jnl 0x00704056
    Push(c, c.esi);  // 00703F3C push esi
    CallAt(c, 0x0011DB20, 0x00703F42);  // 00703F3D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00703F42 add esp, 0x04
    if (c.eax == 0) {  // 00703F47 jnz 0x00703F4E
        c.eax = 0x922E94u;  // 00703F49 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 00703F4E push 0x1CD93
    c.ecx = c.eax;  // 00703F53 mov ecx, eax
    CallAt(c, 0x00602A40, 0x00703F5A);  // 00703F55 call 0x00602A40
    c.esi = c.eax;  // 00703F5A mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00703F5C mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 00703F5F lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 00703F64 jb 0x00703F72
        c.edx = c.edi + 0x3u;  // 00703F66 lea edx, [edi+0x03]
        Push(c, c.edx);  // 00703F69 push edx
        Push(c, c.edi);  // 00703F6A push edi
        c.ecx = c.esi;  // 00703F6B mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x00703F72);  // 00703F6D call 0x0045CDE0
    }
    c.eax = R32(0x921FFCu);  // 00703F72 mov eax, [0x00921FFC]
    c.esi = R32(c.esi);  // 00703F77 mov esi, [esi]
    Push(c, c.eax);  // 00703F79 push eax
    c.ecx = c.esp + 0x44u;  // 00703F7A lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00703F7E push ecx
    c.esi = c.esi + c.ebx;  // 00703F7F add esi, ebx
    CallAt(c, R32(0x922B20u), 0x00703F87);  // 00703F81 call [0x00922B20]
    c.edx = R32(c.eax);  // 00703F87 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 00703F89 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00703F8D mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00703F90 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00703F94 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 00703F97 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 00703F9B push esi
    Push(c, c.eax);  // 00703F9C push eax
    W32(c.esp + 0x4Cu, c.edx);  // 00703F9D mov [esp+0x4C], edx
    CallAt(c, R32(0x922268u), 0x00703FA7);  // 00703FA1 call [0x00922268]
    c.ecx = R32(c.esp + 0x24u);  // 00703FA7 mov ecx, [esp+0x24]
    FstpF(c, c.esp + 0x2Cu);  // 00703FAB fstp [esp+0x2C]
    c.ebx = R32(c.esp + 0x2Cu);  // 00703FAF mov ebx, [esp+0x2C]
    W32(c.esp + 0x30u, c.ecx);  // 00703FB3 mov [esp+0x30], ecx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00703FB7 movss xmm0, dword ptr [esp+0x30]
    c.esp = c.esp + 0x10u;  // 00703FBD add esp, 0x10
    W32(c.esp + 0x24u, c.ebx);  // 00703FC0 mov [esp+0x24], ebx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 00703FC9 jbe 0x00703FD2
        c.eax = 0x1u;  // 00703FCB mov eax, 0x01
        goto loc_00703FD4;  // 00703FD0 jmp 0x00703FD4
    }
    c.eax = 0u;  // 00703FD2 xor eax, eax
loc_00703FD4:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00703FD4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00703FDF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00703FE3 jnp 0x0070403F
        c.edx = R32(c.esp + 0x50u);  // 00703FE5 mov edx, [esp+0x50]
        Push(c, c.edx);  // 00703FE9 push edx
        CallAt(c, 0x0011DB20, 0x00703FEF);  // 00703FEA call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00703FEF add esp, 0x04
        if (c.eax == 0) {  // 00703FF4 jnz 0x00703FFB
            c.eax = 0x922E94u;  // 00703FF6 mov eax, 0x922E94
        }
        Push(c, 0x1CD93u);  // 00703FFB push 0x1CD93
        c.ecx = c.eax;  // 00704000 mov ecx, eax
        CallAt(c, 0x00602A40, 0x00704007);  // 00704002 call 0x00602A40
        c.esi = c.eax;  // 00704007 mov esi, eax
        if (c.ebp >= R32(c.esi + 0x8u)) {  // 0070400C jb 0x0070401A
            c.eax = c.edi + 0x3u;  // 0070400E lea eax, [edi+0x03]
            Push(c, c.eax);  // 00704011 push eax
            Push(c, c.edi);  // 00704012 push edi
            c.ecx = c.esi;  // 00704013 mov ecx, esi
            CallAt(c, 0x0045CDE0, 0x0070401A);  // 00704015 call 0x0045CDE0
        }
        c.ecx = R32(c.esp + 0x10u);  // 0070401A mov ecx, [esp+0x10]
        c.eax = R32(c.esi);  // 0070401E mov eax, [esi]
        c.edx = R32(c.eax + c.ecx * 1 + 0x4u);  // 00704020 mov edx, [eax+ecx*1+0x04]
        c.eax = c.eax + c.ecx;  // 00704024 add eax, ecx
        c.ecx = R32(c.eax);  // 00704026 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 00704028 mov eax, [eax+0x08]
        W32(c.esp + 0x28u, c.ecx);  // 0070402B mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 0070402F mov [esp+0x2C], edx
        W32(c.esp + 0x30u, c.eax);  // 00704033 mov [esp+0x30], eax
        W32(c.esp + 0x14u, c.ebx);  // 00704037 mov [esp+0x14], ebx
        W32(c.esp + 0x18u, c.ebx);  // 0070403B mov [esp+0x18], ebx
    }
    c.eax = R32(c.esp + 0x10u);  // 0070403F mov eax, [esp+0x10]
    c.esi = R32(c.esp + 0x50u);  // 00704043 mov esi, [esp+0x50]
    c.edi = c.edi + 1u;  // 00704047 inc edi
    c.eax = c.eax + 0xCu;  // 00704048 add eax, 0x0C
    W32(c.esp + 0x10u, c.eax);  // 0070404B mov [esp+0x10], eax
    c.ebx = c.eax;  // 0070404F mov ebx, eax
    goto loc_00703F10;  // 00704051 jmp 0x00703F10
loc_00704056:
    LoadSS(c, 0, R32(0x922EB8u));  // 00704056 movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0070405E movss xmm1, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00704067 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0070408F;  // 0070406B jp 0x0070408F
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0070406D movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00704076 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0070408F;  // 0070407A jp 0x0070408F
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0070407C movss xmm1, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00704085 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00704141;  // 00704089 jnp 0x00704141
loc_0070408F:
    c.edx = R32(c.esp + 0x28u);  // 0070408F mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 00704093 mov eax, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 00704097 sub esp, 0x0C
    c.ecx = c.esp;  // 0070409A mov ecx, esp
    W32(c.ecx, c.edx);  // 0070409C mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0070409E mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 007040A2 mov [ecx+0x04], eax
    Push(c, c.esi);  // 007040A5 push esi
    W32(c.ecx + 0x8u, c.edx);  // 007040A6 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x007040AF);  // 007040A9 call [0x00922B24]
    c.ecx = R32(c.esp + 0x28u);  // 007040AF mov ecx, [esp+0x28]
    W32(c.esp + 0x34u, c.ecx);  // 007040B3 mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 007040B7 movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x10u;  // 007040BD add esp, 0x10
    if (c.xmm[0].f[0] > F(0x83EFF8u)) {  // 007040C7 jbe 0x007040D0
        c.eax = 0x1u;  // 007040C9 mov eax, 0x01
        goto loc_007040D2;  // 007040CE jmp 0x007040D2
    }
    c.eax = 0u;  // 007040D0 xor eax, eax
loc_007040D2:
    c.xmm[0] = X86Xmm{};  // 007040D2 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 007040D5 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 007040DC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 007040E0 jnp 0x007040F4
        Push(c, 0x40000000u);  // 007040E2 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x007040EC);  // 007040E7 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 007040EC add esp, 0x04
        goto loc_00703EF0;  // 007040EF jmp 0x00703EF0
    }
    W32(c.esp + 0x24u, c.ecx);  // 007040F4 mov [esp+0x24], ecx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 007040F8 movss xmm1, dword ptr [esp+0x24]
    if (c.xmm[1].f[0] > F(0x83EBF4u)) {  // 00704105 jbe 0x0070410E
        c.eax = 0x1u;  // 00704107 mov eax, 0x01
        goto loc_00704110;  // 0070410C jmp 0x00704110
    }
    c.eax = 0u;  // 0070410E xor eax, eax
loc_00704110:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00704110 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00704117 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0070411B jnp 0x0070412F
        Push(c, 0x3F800000u);  // 0070411D push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x00704127);  // 00704122 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00704127 add esp, 0x04
        goto loc_00703EF0;  // 0070412A jmp 0x00703EF0
    }
    Push(c, 0x3F000000u);  // 0070412F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00704139);  // 00704134 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00704139 add esp, 0x04
    goto loc_00703EF0;  // 0070413C jmp 0x00703EF0
loc_00704141:
    Push(c, 0x40400000u);  // 00704141 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0070414B);  // 00704146 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0070414B add esp, 0x04
    goto loc_00703EF0;  // 0070414E jmp 0x00703EF0
}

// BroLvl_mons1_EndOn_ScrIface_Jump9E8_flak_reload (0070F030): calls the script interface's Scr_EndOn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_RandomFloatRange, Scr_Wait, ScrField_2E267BEB_IsDefined_MONS1, the script interface's GScr_Vehicle_FireWeapon, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySound ("flak_reload"); in an SEH frame, its script strings released
void BroLvl_mons1_EndOn_ScrIface_Jump9E8_flak_reload(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0070F030 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0070F036 push 0xFFFFFFFF
    Push(c, 0x362A10u);  // 0070F038 push 0x362A10
    Push(c, c.eax);  // 0070F03D push eax
    W32(c.fs_base, c.esp);  // 0070F03E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0070F045 sub esp, 0x38
    Push(c, c.ebx);  // 0070F048 push ebx
    Push(c, c.esi);  // 0070F049 push esi
    Push(c, c.edi);  // 0070F04A push edi
    c.edi = R32(c.esp + 0x58u);  // 0070F04B mov edi, [esp+0x58]
    Push(c, 0x6730AE8u);  // 0070F04F push 0x6730AE8
    Push(c, c.edi);  // 0070F054 push edi
    CallAt(c, R32(0x922188u), 0x0070F05B);  // 0070F055 call [0x00922188]
    c.ebx = R32(c.esp + 0x64u);  // 0070F05B mov ebx, [esp+0x64]
    Push(c, c.ebx);  // 0070F05F push ebx
    CallAt(c, R32(0x922214u), 0x0070F066);  // 0070F060 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0070F066 add esp, 0x0C
    if (c.eax != 0) {  // 0070F06B jz 0x0070F0A2
        Push(c, c.edi);  // 0070F06D push edi
        CallAt(c, 0x0011DB20, 0x0070F073);  // 0070F06E call 0x0011DB20
        c.esi = c.eax;  // 0070F073 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0070F075 add esp, 0x04
        if (c.esi == 0) {  // 0070F07A jnz 0x0070F081
            c.esi = 0x922E94u;  // 0070F07C mov esi, 0x922E94
        }
        Push(c, 0x2E267BEBu);  // 0070F081 push 0x2E267BEB
        c.ecx = c.esi;  // 0070F086 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0070F08D);  // 0070F088 call 0x0011DB70
        if (c.eax == 0) {  // 0070F08F jnz 0x0070F09E
            Push(c, c.eax);  // 0070F091 push eax
            Push(c, 0x2E267BEBu);  // 0070F092 push 0x2E267BEB
            c.ecx = c.esi;  // 0070F097 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0070F09E);  // 0070F099 call 0x0011EA10
        }
        W32(c.eax, c.ebx);  // 0070F09E mov [eax], ebx
        goto loc_0070F0C1;  // 0070F0A0 jmp 0x0070F0C1
    }
    Push(c, 0x40000000u);  // 0070F0A2 push 0x40000000
    Push(c, 0x3F000000u);  // 0070F0A7 push 0x3F000000
    CallAt(c, R32(0x922238u), 0x0070F0B2);  // 0070F0AC call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0070F0B2 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0070F0B6 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x0070F0BE);  // 0070F0B9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0070F0BE add esp, 0x04
loc_0070F0C1:
    Push(c, c.ecx);  // 0070F0C1 push ecx
    c.eax = c.esp;  // 0070F0C2 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0070F0C4 mov [esp+0x5C], esp
    c.esi = c.esp + 0x5Cu;  // 0070F0C8 lea esi, [esp+0x5C]
    W32(c.eax, c.edi);  // 0070F0CC mov [eax], edi
    CallAt(c, 0x006E04F0, 0x0070F0D3);  // 0070F0CE call 0x006E04F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0070F0D3 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0070F0D5 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0070F2A1;  // 0070F0DA jz 0x0070F2A1
    Push(c, c.edi);  // 0070F0E0 push edi
    CallAt(c, R32(0x9228D4u), 0x0070F0E7);  // 0070F0E1 call [0x009228D4]
    c.ecx = R32(0x921FDCu);  // 0070F0E7 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 0070F0ED add esp, 0x04
    c.eax = c.esp + 0x58u;  // 0070F0F0 lea eax, [esp+0x58]
    c.esi = 0x5E2412D7u;  // 0070F0F4 mov esi, 0x5E2412D7
    Push(c, c.eax);  // 0070F0F9 push eax
    c.ecx = c.ecx + 0x238u;  // 0070F0FA add ecx, 0x238
    W32(c.esp + 0x5Cu, c.esi);  // 0070F100 mov [esp+0x5C], esi
    CallAt(c, 0x00461120, 0x0070F109);  // 0070F104 call 0x00461120
    Push(c, c.eax);  // 0070F109 push eax
    Push(c, c.edi);  // 0070F10A push edi
    CallAt(c, R32(0x9225F0u), 0x0070F111);  // 0070F10B call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0070F111 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 0070F114 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0070F118 push ecx
    c.ecx = R32(0x921FDCu);  // 0070F119 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x14u;  // 0070F11F lea edx, [esp+0x14]
    c.ebx = 0x32AA25u;  // 0070F123 mov ebx, 0x32AA25
    Push(c, c.edx);  // 0070F128 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070F129 add ecx, 0x19C
    W32(c.esp + 0x60u, c.ebx);  // 0070F12F mov [esp+0x60], ebx
    W32(c.esp + 0x18u, c.esi);  // 0070F133 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x0070F13C);  // 0070F137 call 0x004641E0
    c.ecx = c.eax;  // 0070F13C mov ecx, eax
    CallAt(c, 0x00461030, 0x0070F143);  // 0070F13E call 0x00461030
    c.esi = R32(c.eax);  // 0070F143 mov esi, [eax]
    c.eax = c.esp + 0x2Cu;  // 0070F145 lea eax, [esp+0x2C]
    Push(c, c.edi);  // 0070F149 push edi
    Push(c, c.eax);  // 0070F14A push eax
    CallAt(c, R32(0x922BA0u), 0x0070F151);  // 0070F14B call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0070F151 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0070F153 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0070F157 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0070F15A mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0070F15E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 0070F161 lea ecx, [esp+0x40]
    Push(c, c.edi);  // 0070F165 push edi
    Push(c, c.ecx);  // 0070F166 push ecx
    W32(c.esp + 0x2Cu, c.eax);  // 0070F167 mov [esp+0x2C], eax
    CallAt(c, R32(0x922B20u), 0x0070F171);  // 0070F16B call [0x00922B20]
    c.edx = R32(c.eax);  // 0070F171 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0070F173 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0070F177 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0070F17A mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0070F17E mov edx, [eax+0x08]
    Push(c, c.esi);  // 0070F181 push esi
    c.eax = c.esp + 0x28u;  // 0070F182 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0070F186 push eax
    c.ecx = c.esp + 0x38u;  // 0070F187 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0070F18B push ecx
    Push(c, 0x54E3B2B6u);  // 0070F18C push 0x54E3B2B6
    Push(c, c.edi);  // 0070F191 push edi
    W32(c.esp + 0x4Cu, c.edx);  // 0070F192 mov [esp+0x4C], edx
    CallAt(c, R32(0x9224C0u), 0x0070F19C);  // 0070F196 call [0x009224C0]
    Push(c, c.edi);  // 0070F19C push edi
    CallAt(c, 0x0011DB20, 0x0070F1A2);  // 0070F19D call 0x0011DB20
    c.esi = c.eax;  // 0070F1A2 mov esi, eax
    c.esp = c.esp + 0x28u;  // 0070F1A4 add esp, 0x28
    if (c.esi == 0) {  // 0070F1A9 jnz 0x0070F1B0
        c.esi = 0x922E94u;  // 0070F1AB mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 0070F1B0 push 0x2E267BEB
    c.ecx = c.esi;  // 0070F1B5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0070F1BC);  // 0070F1B7 call 0x0011DB70
    if (c.eax == 0) {  // 0070F1BE jnz 0x0070F1CD
        Push(c, c.eax);  // 0070F1C0 push eax
        Push(c, 0x2E267BEBu);  // 0070F1C1 push 0x2E267BEB
        c.ecx = c.esi;  // 0070F1C6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0070F1CD);  // 0070F1C8 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0070F1CD mov edx, [eax]
    Push(c, c.edx);  // 0070F1CF push edx
    c.eax = c.esp + 0x3Cu;  // 0070F1D0 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0070F1D4 push eax
    CallAt(c, R32(0x922B20u), 0x0070F1DB);  // 0070F1D5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0070F1DB mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0070F1DD mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0070F1E1 mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 0070F1E4 push 0x44834000
    c.ecx = c.esp + 0x2Cu;  // 0070F1E9 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0070F1ED push ecx
    W32(c.esp + 0x34u, c.edx);  // 0070F1EE mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0070F1F2 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 0070F1F5 push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 0070F1FA push 0x3ECCCCCD
    W32(c.esp + 0x40u, c.eax);  // 0070F1FF mov [esp+0x40], eax
    CallAt(c, R32(0x922444u), 0x0070F209);  // 0070F203 call [0x00922444]
    Push(c, 0x10u);  // 0070F209 push 0x10
    CallAt(c, R32(0x922928u), 0x0070F211);  // 0070F20B call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0070F211 add esp, 0x1C
    if (c.eax != 0) {  // 0070F216 jz 0x0070F22D
        W32(c.eax, 0x7F4B00u);  // 0070F218 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x7063E0u);  // 0070F21E mov dword ptr [eax+0x04], 0x7063E0
        W32(c.eax + 0x8u, c.edi);  // 0070F225 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0070F228 mov [eax+0x0C], ebx
        goto loc_0070F22F;  // 0070F22B jmp 0x0070F22F
    }
    c.eax = 0u;  // 0070F22D xor eax, eax
loc_0070F22F:
    Push(c, 0x0u);  // 0070F22F push 0x00
    Push(c, c.eax);  // 0070F231 push eax
    Push(c, c.edi);  // 0070F232 push edi
    Push(c, 0x0u);  // 0070F233 push 0x00
    Push(c, 0x0u);  // 0070F235 push 0x00
    Push(c, 0x0u);  // 0070F237 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0070F23F);  // 0070F239 call [0x0092216C]
    Push(c, 0x3F800000u);  // 0070F23F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0070F249);  // 0070F244 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0070F249 add esp, 0x1C
    Push(c, 0x7FF3DCu);  // 0070F24C push 0x7FF3DC
    c.ecx = c.esp + 0x10u;  // 0070F251 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0070F25A);  // 0070F255 call 0x0011EB50
    Push(c, 0x0u);  // 0070F25A push 0x00
    Push(c, 0x0u);  // 0070F25C push 0x00
    Push(c, 0x0u);  // 0070F25E push 0x00
    c.edx = c.esp + 0x18u;  // 0070F260 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0070F264 push edx
    Push(c, c.edi);  // 0070F265 push edi
    W32(c.esp + 0x60u, 0x0u);  // 0070F266 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9221DCu), 0x0070F274);  // 0070F26E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0070F274 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0070F277 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0070F27B mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0070F288);  // 0070F283 call 0x0011D640
    c.eax = R32(c.esp + 0x54u);  // 0070F288 mov eax, [esp+0x54]
    W8(c.eax, uint8_t(0x1u));  // 0070F28C mov byte ptr [eax], 0x01
    c.ecx = R32(c.esp + 0x44u);  // 0070F28F mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0070F293 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0070F29A pop edi
    c.esi = Pop(c);  // 0070F29B pop esi
    c.ebx = Pop(c);  // 0070F29C pop ebx
    c.esp = c.esp + 0x44u;  // 0070F29D add esp, 0x44
    return Ret(c);  // 0070F2A0 ret
loc_0070F2A1:
    c.eax = R32(c.esp + 0x54u);  // 0070F2A1 mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x44u);  // 0070F2A5 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 0070F2A9 pop edi
    c.esi = Pop(c);  // 0070F2AA pop esi
    W8(c.eax, uint8_t(0x0u));  // 0070F2AB mov byte ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 0070F2AE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0070F2B5 pop ebx
    c.esp = c.esp + 0x44u;  // 0070F2B6 add esp, 0x44
    return Ret(c);  // 0070F2B9 ret
}

// BroLvl_mons1_WaitDeathCrash (00719FF0): calls Scr_EndOnString ("death"), Scr_EndOnString ("crash"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, the script interface's Scr_RandomInt, the script interface's Vehicle_GetSpeedMph, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's Vehicle_GetSpeedMph, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's Vehicle_GetSpeedMph, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_SetFlaggedAnimKnobAll, Scr_Wait, Scr_StartThreadFunctor1, Scr_WaitTill
void BroLvl_mons1_WaitDeathCrash(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x2Cu;  // 00719FF0 sub esp, 0x2C
    Push(c, c.ebx);  // 00719FF3 push ebx
    Push(c, c.ebp);  // 00719FF4 push ebp
    Push(c, c.esi);  // 00719FF5 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 00719FF6 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 00719FFA push edi
    Push(c, 0x831F60u);  // 00719FFB push 0x831F60
    Push(c, c.ecx);  // 0071A000 push ecx
    c.eax = c.esp;  // 0071A001 mov eax, esp
    W32(c.eax, c.esi);  // 0071A003 mov [eax], esi
    CallAt(c, 0x0011D930, 0x0071A00A);  // 0071A005 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0071A00A add esp, 0x08
    Push(c, 0x837BECu);  // 0071A00D push 0x837BEC
    Push(c, c.ecx);  // 0071A012 push ecx
    c.eax = c.esp;  // 0071A013 mov eax, esp
    W32(c.eax, c.esi);  // 0071A015 mov [eax], esi
    CallAt(c, 0x0011D930, 0x0071A01C);  // 0071A017 call 0x0011D930
    Push(c, c.esi);  // 0071A01C push esi
    CallAt(c, 0x0011DB20, 0x0071A022);  // 0071A01D call 0x0011DB20
    c.edi = c.eax;  // 0071A022 mov edi, eax
    c.esp = c.esp + 0xCu;  // 0071A024 add esp, 0x0C
    if (c.edi == 0) {  // 0071A029 jnz 0x0071A030
        c.edi = 0x922E94u;  // 0071A02B mov edi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 0071A030 push 0x4FCF92F3
    c.ecx = c.edi;  // 0071A035 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0071A03C);  // 0071A037 call 0x0011DB70
    if (c.eax == 0) {  // 0071A03E jnz 0x0071A04D
        Push(c, c.eax);  // 0071A040 push eax
        Push(c, 0x4FCF92F3u);  // 0071A041 push 0x4FCF92F3
        c.ecx = c.edi;  // 0071A046 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0071A04D);  // 0071A048 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0071A04D mov eax, [eax]
    Push(c, c.eax);  // 0071A04F push eax
    CallAt(c, R32(0x9221A0u), 0x0071A056);  // 0071A050 call [0x009221A0]
    Push(c, c.esi);  // 0071A056 push esi
    CallAt(c, 0x0011DB20, 0x0071A05C);  // 0071A057 call 0x0011DB20
    c.edi = c.eax;  // 0071A05C mov edi, eax
    c.esp = c.esp + 0x8u;  // 0071A05E add esp, 0x08
    if (c.edi == 0) {  // 0071A063 jnz 0x0071A06A
        c.edi = 0x922E94u;  // 0071A065 mov edi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 0071A06A push 0xB8B83CDC
    c.ecx = c.edi;  // 0071A06F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0071A076);  // 0071A071 call 0x0011DB70
    if (c.eax == 0) {  // 0071A078 jnz 0x0071A087
        Push(c, c.eax);  // 0071A07A push eax
        Push(c, 0xB8B83CDCu);  // 0071A07B push 0xB8B83CDC
        c.ecx = c.edi;  // 0071A080 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0071A087);  // 0071A082 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0071A087 mov eax, [eax]
    Push(c, c.eax);  // 0071A089 push eax
    CallAt(c, R32(0x9221A0u), 0x0071A090);  // 0071A08A call [0x009221A0]
    Push(c, c.esi);  // 0071A090 push esi
    CallAt(c, 0x0011DB20, 0x0071A096);  // 0071A091 call 0x0011DB20
    c.edi = c.eax;  // 0071A096 mov edi, eax
    c.esp = c.esp + 0x8u;  // 0071A098 add esp, 0x08
    if (c.edi == 0) {  // 0071A09D jnz 0x0071A0A4
        c.edi = 0x922E94u;  // 0071A09F mov edi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 0071A0A4 push 0x4FCF92F3
    c.ecx = c.edi;  // 0071A0A9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0071A0B0);  // 0071A0AB call 0x0011DB70
    c.ebx = c.eax;  // 0071A0B0 mov ebx, eax
    if (c.ebx == 0) {  // 0071A0B4 jnz 0x0071A0C5
        Push(c, c.eax);  // 0071A0B6 push eax
        Push(c, 0x4FCF92F3u);  // 0071A0B7 push 0x4FCF92F3
        c.ecx = c.edi;  // 0071A0BC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0071A0C3);  // 0071A0BE call 0x0011EA10
        c.ebx = c.eax;  // 0071A0C3 mov ebx, eax
    }
    CallAt(c, R32(0x92219Cu), 0x0071A0CB);  // 0071A0C5 call [0x0092219C]
    Push(c, c.esi);  // 0071A0CB push esi
    W32(c.ebx, c.eax);  // 0071A0CC mov [ebx], eax
    CallAt(c, 0x0011DB20, 0x0071A0D3);  // 0071A0CE call 0x0011DB20
    c.edi = c.eax;  // 0071A0D3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0071A0D5 add esp, 0x04
    if (c.edi == 0) {  // 0071A0DA jnz 0x0071A0E1
        c.edi = 0x922E94u;  // 0071A0DC mov edi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 0071A0E1 push 0xB8B83CDC
    c.ecx = c.edi;  // 0071A0E6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0071A0ED);  // 0071A0E8 call 0x0011DB70
    c.ebx = c.eax;  // 0071A0ED mov ebx, eax
    if (c.ebx == 0) {  // 0071A0F1 jnz 0x0071A102
        Push(c, c.eax);  // 0071A0F3 push eax
        Push(c, 0xB8B83CDCu);  // 0071A0F4 push 0xB8B83CDC
        c.ecx = c.edi;  // 0071A0F9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0071A100);  // 0071A0FB call 0x0011EA10
        c.ebx = c.eax;  // 0071A100 mov ebx, eax
    }
    CallAt(c, R32(0x92219Cu), 0x0071A108);  // 0071A102 call [0x0092219C]
    W32(c.ebx, c.eax);  // 0071A108 mov [ebx], eax
    c.ebx = 0x555537BDu;  // 0071A10A mov ebx, 0x555537BD
    c.ebp = 0x1C0EBu;  // 0071A10F mov ebp, 0x1C0EB
loc_0071A114:
    Push(c, 0x3u);  // 0071A114 push 0x03
    CallAt(c, R32(0x92222Cu), 0x0071A11C);  // 0071A116 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0071A11C add esp, 0x04
    ua = c.eax;
    Push(c, c.esi);  // 0071A121 push esi
    if (ua == 0) {  // 0071A122 jnz 0x0071A1AA
        CallAt(c, R32(0x9228A4u), 0x0071A12E);  // 0071A128 call [0x009228A4]
        x87_push(c, double(F(0x83EB98u)));  // 0071A12E fld [0x0083EB98]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0071A134 fxch st1
        c.esp = c.esp + 0x4u;  // 0071A136 add esp, 0x04
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0071A139 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0071A13B fstp st0
        if (!(da > db)) goto loc_0071A29B;  // 0071A13D jbe 0x0071A29B
        c.ecx = R32(0x921FDCu);  // 0071A143 mov ecx, [0x00921FDC]
        c.eax = c.esp + 0x14u;  // 0071A149 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0071A14D push eax
        c.ecx = c.ecx + 0x19Cu;  // 0071A14E add ecx, 0x19C
        W32(c.esp + 0x1Cu, c.ebx);  // 0071A154 mov [esp+0x1C], ebx
        W32(c.esp + 0x18u, c.ebp);  // 0071A158 mov [esp+0x18], ebp
        CallAt(c, 0x004641E0, 0x0071A161);  // 0071A15C call 0x004641E0
        c.ecx = c.esp + 0x18u;  // 0071A161 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0071A165 push ecx
        c.edi = c.eax;  // 0071A166 mov edi, eax
        c.edx = c.esp + 0x44u;  // 0071A168 lea edx, [esp+0x44]
        Push(c, c.edx);  // 0071A16C push edx
        c.ecx = c.edi;  // 0071A16D mov ecx, edi
        CallAt(c, 0x0045E6D0, 0x0071A174);  // 0071A16F call 0x0045E6D0
        c.ecx = R32(c.edi + 0x8u);  // 0071A174 mov ecx, [edi+0x08]
        c.eax = R32(c.esp + 0x40u);  // 0071A177 mov eax, [esp+0x40]
        if (c.eax == c.ecx) {  // 0071A17D jnz 0x0071A1A2
            c.eax = c.esp + 0x1Cu;  // 0071A17F lea eax, [esp+0x1C]
            Push(c, c.eax);  // 0071A183 push eax
            c.ecx = c.esp + 0x30u;  // 0071A184 lea ecx, [esp+0x30]
            Push(c, c.ecx);  // 0071A188 push ecx
            c.ecx = c.edi;  // 0071A189 mov ecx, edi
            W32(c.esp + 0x24u, c.ebx);  // 0071A18B mov [esp+0x24], ebx
            W32(c.esp + 0x28u, 0x0u);  // 0071A18F mov dword ptr [esp+0x28], 0x00
            CallAt(c, 0x004608A0, 0x0071A19C);  // 0071A197 call 0x004608A0
            c.eax = R32(c.eax);  // 0071A19C mov eax, [eax]
            W32(c.esp + 0x40u, c.eax);  // 0071A19E mov [esp+0x40], eax
        }
        c.eax = R32(c.eax + 0xCu);  // 0071A1A2 mov eax, [eax+0x0C]
        goto loc_0071A271;  // 0071A1A5 jmp 0x0071A271
    }
    if (c.eax == 0x1u) {  // 0071A1AD jnz 0x0071A22E
        CallAt(c, R32(0x9228A4u), 0x0071A1B5);  // 0071A1AF call [0x009228A4]
        x87_push(c, double(F(0x83EB98u)));  // 0071A1B5 fld [0x0083EB98]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0071A1BB fxch st1
        c.esp = c.esp + 0x4u;  // 0071A1BD add esp, 0x04
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0071A1C0 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0071A1C2 fstp st0
        if (!(da > db)) goto loc_0071A29B;  // 0071A1C4 jbe 0x0071A29B
        c.ecx = R32(0x921FDCu);  // 0071A1CA mov ecx, [0x00921FDC]
        c.eax = c.esp + 0x18u;  // 0071A1D0 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0071A1D4 push eax
        c.ecx = c.ecx + 0x19Cu;  // 0071A1D5 add ecx, 0x19C
        W32(c.esp + 0x18u, c.ebx);  // 0071A1DB mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebp);  // 0071A1DF mov [esp+0x1C], ebp
        CallAt(c, 0x004641E0, 0x0071A1E8);  // 0071A1E3 call 0x004641E0
        c.ecx = c.esp + 0x14u;  // 0071A1E8 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0071A1EC push ecx
        c.edi = c.eax;  // 0071A1ED mov edi, eax
        c.edx = c.esp + 0x14u;  // 0071A1EF lea edx, [esp+0x14]
        Push(c, c.edx);  // 0071A1F3 push edx
        c.ecx = c.edi;  // 0071A1F4 mov ecx, edi
        CallAt(c, 0x0045E6D0, 0x0071A1FB);  // 0071A1F6 call 0x0045E6D0
        c.ecx = R32(c.edi + 0x8u);  // 0071A1FB mov ecx, [edi+0x08]
        c.eax = R32(c.esp + 0x10u);  // 0071A1FE mov eax, [esp+0x10]
        if (c.eax == c.ecx) {  // 0071A204 jnz 0x0071A229
            c.eax = c.esp + 0x24u;  // 0071A206 lea eax, [esp+0x24]
            Push(c, c.eax);  // 0071A20A push eax
            c.ecx = c.esp + 0x38u;  // 0071A20B lea ecx, [esp+0x38]
            Push(c, c.ecx);  // 0071A20F push ecx
            c.ecx = c.edi;  // 0071A210 mov ecx, edi
            W32(c.esp + 0x2Cu, c.ebx);  // 0071A212 mov [esp+0x2C], ebx
            W32(c.esp + 0x30u, 0x0u);  // 0071A216 mov dword ptr [esp+0x30], 0x00
            CallAt(c, 0x004608A0, 0x0071A223);  // 0071A21E call 0x004608A0
            c.eax = R32(c.eax);  // 0071A223 mov eax, [eax]
            W32(c.esp + 0x10u, c.eax);  // 0071A225 mov [esp+0x10], eax
        }
        c.eax = R32(c.eax + 0xCu);  // 0071A229 mov eax, [eax+0x0C]
        goto loc_0071A271;  // 0071A22C jmp 0x0071A271
    }
    CallAt(c, R32(0x9228A4u), 0x0071A234);  // 0071A22E call [0x009228A4]
    x87_push(c, double(F(0x83EB98u)));  // 0071A234 fld [0x0083EB98]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0071A23A fxch st1
    c.esp = c.esp + 0x4u;  // 0071A23C add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0071A23F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0071A241 fstp st0
    if (!(da > db)) goto loc_0071A29B;  // 0071A243 jbe 0x0071A29B
    c.eax = c.esp + 0x18u;  // 0071A245 lea eax, [esp+0x18]
    c.ecx = c.esp + 0x14u;  // 0071A249 lea ecx, [esp+0x14]
    Push(c, c.eax);  // 0071A24D push eax
    Push(c, c.ecx);  // 0071A24E push ecx
    c.ecx = R32(0x921FDCu);  // 0071A24F mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x19Cu;  // 0071A255 add ecx, 0x19C
    W32(c.esp + 0x20u, c.ebx);  // 0071A25B mov [esp+0x20], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 0071A25F mov [esp+0x1C], ebp
    CallAt(c, 0x004641E0, 0x0071A268);  // 0071A263 call 0x004641E0
    c.ecx = c.eax;  // 0071A268 mov ecx, eax
    CallAt(c, 0x00461030, 0x0071A26F);  // 0071A26A call 0x00461030
    c.eax = R32(c.eax);  // 0071A26F mov eax, [eax]
loc_0071A271:
    c.edx = R32(0x8CB978u);  // 0071A271 mov edx, [0x008CB978]
    Push(c, 0x1u);  // 0071A277 push 0x01
    Push(c, 0x3F800000u);  // 0071A279 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 0071A27E push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 0071A283 push 0x3F800000
    Push(c, c.edx);  // 0071A288 push edx
    Push(c, c.eax);  // 0071A289 push eax
    Push(c, 0xD3C3B224u);  // 0071A28A push 0xD3C3B224
    Push(c, c.esi);  // 0071A28F push esi
    CallAt(c, R32(0x9225E4u), 0x0071A296);  // 0071A290 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 0071A296 add esp, 0x20
    goto loc_0071A2BE;  // 0071A299 jmp 0x0071A2BE
loc_0071A29B:
    Push(c, 0x3E4CCCCDu);  // 0071A29B push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0071A2A5);  // 0071A2A0 call 0x0011E4F0
    c.eax = c.esp;  // 0071A2A5 mov eax, esp
    Push(c, 0x719FF0u);  // 0071A2A7 push 0x719FF0
    Push(c, 0x0u);  // 0071A2AC push 0x00
    Push(c, 0x0u);  // 0071A2AE push 0x00
    Push(c, 0x0u);  // 0071A2B0 push 0x00
    Push(c, 0x0u);  // 0071A2B2 push 0x00
    W32(c.eax, c.esi);  // 0071A2B4 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0071A2BB);  // 0071A2B6 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0071A2BB add esp, 0x18
loc_0071A2BE:
    c.eax = 0xD3C3B224u;  // 0071A2BE mov eax, 0xD3C3B224
    Push(c, c.eax);  // 0071A2C3 push eax
    Push(c, c.ecx);  // 0071A2C4 push ecx
    c.eax = c.esp;  // 0071A2C5 mov eax, esp
    W32(c.eax, c.esi);  // 0071A2C7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0071A2CE);  // 0071A2C9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0071A2CE add esp, 0x08
    goto loc_0071A114;  // 0071A2D1 jmp 0x0071A114
}

// BroLvl_mons1_EndOn_GetOrigin (0071DAB0): calls the script interface's Scr_EndOn (3 times), the script interface's ScrEnt_GetOrigin, BroLvl_mons1_EntFlagD4D42A1D, ScrField_D4D42A1D_MONS1, the script interface's Scr_QueueNotify, the script interface's ScrEnt_SetHealth, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill, BroLvl_mons1_MuzzleFlashShot, Scr_Wait, the script interface's Scr_RandomFloatRange, Scr_Wait, 0x70F030, Scr_WaitTill, the script interface's ScrEnt_GetOrigin, the script interface's Scr_RandomInt, the script interface's Scr_RandomIntRange, the script interface's ScrEnt_GetOrigin (2 times), the script interface's GScr_MoveTo (notify hashes 0xA79D83C5, 0xBC55CF1E, 0x3F800000, 0x3DCCCCCD)
void BroLvl_mons1_EndOn_GetOrigin(X86Context& c) {
    c.esp = c.esp - 0x88u;  // 0071DAB0 sub esp, 0x88
    Push(c, c.ebx);  // 0071DAB6 push ebx
    Push(c, c.ebp);  // 0071DAB7 push ebp
    Push(c, c.esi);  // 0071DAB8 push esi
    Push(c, c.edi);  // 0071DAB9 push edi
    c.edi = R32(c.esp + 0x9Cu);  // 0071DABA mov edi, [esp+0x9C]
    Push(c, 0x6730AE8u);  // 0071DAC1 push 0x6730AE8
    Push(c, c.edi);  // 0071DAC6 push edi
    CallAt(c, R32(0x922188u), 0x0071DACD);  // 0071DAC7 call [0x00922188]
    Push(c, 0xA79D83C5u);  // 0071DACD push 0xA79D83C5
    Push(c, c.edi);  // 0071DAD2 push edi
    CallAt(c, R32(0x922188u), 0x0071DAD9);  // 0071DAD3 call [0x00922188]
    Push(c, 0xBC55CF1Eu);  // 0071DAD9 push 0xBC55CF1E
    Push(c, c.edi);  // 0071DADE push edi
    CallAt(c, R32(0x922188u), 0x0071DAE5);  // 0071DADF call [0x00922188]
    c.ebp = R32(c.esp + 0xB8u);  // 0071DAE5 mov ebp, [esp+0xB8]
    c.eax = c.esp + 0x44u;  // 0071DAEC lea eax, [esp+0x44]
    Push(c, c.ebp);  // 0071DAF0 push ebp
    Push(c, c.eax);  // 0071DAF1 push eax
    CallAt(c, R32(0x922B20u), 0x0071DAF8);  // 0071DAF2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071DAF8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0071DAFA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0071DAFD mov eax, [eax+0x08]
    c.esp = c.esp + 0x1Cu;  // 0071DB00 add esp, 0x1C
    W32(c.esp + 0x5Cu, c.eax);  // 0071DB03 mov [esp+0x5C], eax
    c.eax = c.esp;  // 0071DB07 mov eax, esp
    c.esi = c.esp + 0x17u;  // 0071DB09 lea esi, [esp+0x17]
    W32(c.esp + 0x54u, c.ecx);  // 0071DB0D mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 0071DB11 mov [esp+0x58], edx
    W32(c.esp + 0x1Cu, c.esp);  // 0071DB15 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0071DB19 mov [eax], edi
    CallAt(c, 0x006DFFE0, 0x0071DB20);  // 0071DB1B call 0x006DFFE0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0071DB20 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0071DB22 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0071DB4F;  // 0071DB27 jz 0x0071DB4F
    Push(c, c.ecx);  // 0071DB29 push ecx
    c.eax = c.esp;  // 0071DB2A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0071DB2C mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0071DB30 mov [eax], edi
    CallAt(c, 0x006DFF90, 0x0071DB37);  // 0071DB32 call 0x006DFF90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0071DB37 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0071DB39 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0071DB4F;  // 0071DB3E jz 0x0071DB4F
    Push(c, 0xA79D83C5u);  // 0071DB40 push 0xA79D83C5
    Push(c, c.edi);  // 0071DB45 push edi
    CallAt(c, R32(0x9221A4u), 0x0071DB4C);  // 0071DB46 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0071DB4C add esp, 0x08
loc_0071DB4F:
    Push(c, 0xF4240u);  // 0071DB4F push 0xF4240
    Push(c, c.edi);  // 0071DB54 push edi
    CallAt(c, R32(0x922B94u), 0x0071DB5B);  // 0071DB55 call [0x00922B94]
    c.xmm[0] = X86Xmm{};  // 0071DB5B xorps xmm0, xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0071DB5E movss [esp+0x2C], xmm0
    c.ebx = R32(c.esp + 0x2Cu);  // 0071DB64 mov ebx, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0071DB68 add esp, 0x08
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0071DB6B movss [esp+0x20], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071DB71 movss [esp+0x28], xmm0
    goto loc_0071DB80;  // 0071DB77 jmp 0x0071DB80
loc_0071DB79:
    c.xmm[0] = X86Xmm{};  // 0071DB79 xorps xmm0, xmm0
    c.esp = c.esp;  // 0071DB7C lea esp, [esp]
loc_0071DB80:
    c.ecx = c.esp + 0x44u;  // 0071DB80 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0071DB84 push ecx
    Push(c, c.ebp);  // 0071DB85 push ebp
    Push(c, c.edi);  // 0071DB86 push edi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0071DB87 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0071DB8D movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0071DB93 movss [esp+0x58], xmm0
    CallAt(c, R32(0x9228CCu), 0x0071DB9F);  // 0071DB99 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 0071DB9F add esp, 0x0C
    c.eax = 0x3D70A110u;  // 0071DBA2 mov eax, 0x3D70A110
    Push(c, c.eax);  // 0071DBA7 push eax
    Push(c, c.ecx);  // 0071DBA8 push ecx
    c.eax = c.esp;  // 0071DBA9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0071DBAB mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0071DBAF mov [eax], edi
    CallAt(c, 0x0011E570, 0x0071DBB6);  // 0071DBB1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0071DBB6 add esp, 0x08
    c.esp = c.esp;  // 0071DBB9 lea esp, [esp]
loc_0071DBC0:
    c.eax = R32(c.esp + 0x20u);  // 0071DBC0 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x28u);  // 0071DBC4 mov ecx, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 0071DBC8 sub esp, 0x0C
    c.edx = c.esp;  // 0071DBCB mov edx, esp
    W32(c.edx, c.eax);  // 0071DBCD mov [edx], eax
    Push(c, c.ecx);  // 0071DBCF push ecx
    W32(c.edx + 0x4u, c.ebx);  // 0071DBD0 mov [edx+0x04], ebx
    W32(c.edx + 0x8u, c.ecx);  // 0071DBD3 mov [edx+0x08], ecx
    c.ecx = c.esp;  // 0071DBD6 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0071DBD8 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 0071DBDC push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0071DBE6);  // 0071DBE1 call 0x0011D5E0
    Push(c, c.ecx);  // 0071DBE6 push ecx
    c.eax = c.esp;  // 0071DBE7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0071DBE9 mov [esp+0x28], esp
    Push(c, c.ecx);  // 0071DBED push ecx
    W32(c.eax, c.ebp);  // 0071DBEE mov [eax], ebp
    c.eax = c.esp;  // 0071DBF0 mov eax, esp
    c.edx = c.esp + 0x2Bu;  // 0071DBF2 lea edx, [esp+0x2B]
    W32(c.esp + 0x2Cu, c.esp);  // 0071DBF6 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0071DBFA push edx
    W32(c.eax, c.edi);  // 0071DBFB mov [eax], edi
    CallAt(c, 0x006DB030, 0x0071DC02);  // 0071DBFD call 0x006DB030
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0071DC02 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 0071DC04 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) {  // 0071DC09 jnz 0x0071DC1A
        Push(c, 0x3F800000u);  // 0071DC0B push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x0071DC15);  // 0071DC10 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0071DC15 add esp, 0x04
        goto loc_0071DBC0;  // 0071DC18 jmp 0x0071DBC0
    }
    c.eax = R32(c.esp + 0xA8u);  // 0071DC1A mov eax, [esp+0xA8]
    c.ecx = R32(c.esp + 0xA4u);  // 0071DC21 mov ecx, [esp+0xA4]
    Push(c, c.eax);  // 0071DC28 push eax
    Push(c, c.ecx);  // 0071DC29 push ecx
    CallAt(c, R32(0x922238u), 0x0071DC30);  // 0071DC2A call [0x00922238]
    FstpF(c, c.esp + 0x20u);  // 0071DC30 fstp [esp+0x20]
    c.edx = R32(c.esp + 0x20u);  // 0071DC34 mov edx, [esp+0x20]
    Push(c, c.edx);  // 0071DC38 push edx
    CallAt(c, 0x0011E4F0, 0x0071DC3E);  // 0071DC39 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0071DC3E add esp, 0x08
    c.eax = c.esp;  // 0071DC41 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0071DC43 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0071DC47 push ecx
    W32(c.eax, c.ebp);  // 0071DC48 mov [eax], ebp
    c.eax = c.esp;  // 0071DC4A mov eax, esp
    W32(c.eax, c.edi);  // 0071DC4C mov [eax], edi
    c.eax = c.esp + 0x27u;  // 0071DC4E lea eax, [esp+0x27]
    W32(c.esp + 0x1Cu, c.esp);  // 0071DC52 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0071DC56 push eax
    CallAt(c, 0x0070F030, 0x0071DC5C);  // 0071DC57 call 0x0070F030
    c.esp = c.esp + 0xCu;  // 0071DC5C add esp, 0x0C
    c.eax = 0x6EE43305u;  // 0071DC5F mov eax, 0x6EE43305
    Push(c, c.eax);  // 0071DC64 push eax
    Push(c, c.ecx);  // 0071DC65 push ecx
    c.eax = c.esp;  // 0071DC66 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0071DC68 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0071DC6C mov [eax], edi
    CallAt(c, 0x0011E570, 0x0071DC73);  // 0071DC6E call 0x0011E570
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xB4u)));  // 0071DC73 mov al, byte ptr [esp+0xB4]
    c.esp = c.esp + 0x8u;  // 0071DC7A add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0071DB79;  // 0071DC7F jz 0x0071DB79
    c.ecx = c.esp + 0x74u;  // 0071DC85 lea ecx, [esp+0x74]
    Push(c, c.ebp);  // 0071DC89 push ebp
    Push(c, c.ecx);  // 0071DC8A push ecx
    CallAt(c, R32(0x922B20u), 0x0071DC91);  // 0071DC8B call [0x00922B20]
    c.edx = R32(c.eax);  // 0071DC91 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0071DC93 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0071DC96 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 0071DC9A mov edx, [eax+0x08]
    W32(c.esp + 0x48u, c.edx);  // 0071DC9D mov [esp+0x48], edx
    c.esi = uint32_t(sse_cvtt(F(c.esp + 0x48u)));  // 0071DCA1 cvttss2si esi, [esp+0x48]
    Push(c, 0x64u);  // 0071DCA7 push 0x64
    W32(c.esp + 0x48u, c.ecx);  // 0071DCA9 mov [esp+0x48], ecx
    CallAt(c, R32(0x92222Cu), 0x0071DCB3);  // 0071DCAD call [0x0092222C]
    c.esp = c.esp + 0xCu;  // 0071DCB3 add esp, 0x0C
    if (int32_t(c.eax) < int32_t(0x46u)) goto loc_0071DCDA;  // 0071DCB9 jl 0x0071DCDA
    Push(c, 0x3Cu);  // 0071DCBB push 0x3C
    Push(c, 0x28u);  // 0071DCBD push 0x28
    CallAt(c, R32(0x922234u), 0x0071DCC5);  // 0071DCBF call [0x00922234]
    c.ecx = uint32_t(sse_cvtt(F(c.esp + 0x60u)));  // 0071DCC5 cvttss2si ecx, [esp+0x60]
    c.esp = c.esp + 0x8u;  // 0071DCCB add esp, 0x08
    if (int32_t(c.esi) > int32_t(c.ecx)) {  // 0071DCD0 jle 0x0071DCD6
        c.ecx = c.ecx - c.eax;  // 0071DCD2 sub ecx, eax
        goto loc_0071DCD8;  // 0071DCD4 jmp 0x0071DCD8
    }
    c.ecx = c.ecx + c.eax;  // 0071DCD6 add ecx, eax
loc_0071DCD8:
    c.esi = c.ecx;  // 0071DCD8 mov esi, ecx
loc_0071DCDA:
    c.eax = c.esp + 0x80u;  // 0071DCDA lea eax, [esp+0x80]
    Push(c, c.ebp);  // 0071DCE1 push ebp
    Push(c, c.eax);  // 0071DCE2 push eax
    CallAt(c, R32(0x922B20u), 0x0071DCE9);  // 0071DCE3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071DCE9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0071DCEB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0071DCEE mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 0071DCF1 mov [esp+0x64], ecx
    c.ecx = c.esp + 0x94u;  // 0071DCF5 lea ecx, [esp+0x94]
    Push(c, c.ebp);  // 0071DCFC push ebp
    Push(c, c.ecx);  // 0071DCFD push ecx
    W32(c.esp + 0x70u, c.edx);  // 0071DCFE mov [esp+0x70], edx
    W32(c.esp + 0x74u, c.eax);  // 0071DD02 mov [esp+0x74], eax
    CallAt(c, R32(0x922B20u), 0x0071DD0C);  // 0071DD06 call [0x00922B20]
    c.edx = R32(c.eax);  // 0071DD0C mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0071DD0E mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 0071DD11 push 0x00
    W32(c.esp + 0x7Cu, c.edx);  // 0071DD13 mov [esp+0x7C], edx
    c.edx = R32(c.eax + 0x8u);  // 0071DD17 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 0071DD1A movss xmm0, dword ptr [esp+0x7C]
    Push(c, 0x0u);  // 0071DD20 push 0x00
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0071DD22 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 0071DD28 movss xmm0, dword ptr [esp+0x78]
    Push(c, 0x3DCCCCCDu);  // 0071DD2E push 0x3DCCCCCD
    c.eax = c.esp + 0x48u;  // 0071DD33 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0071DD37 push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0071DD38 movss [esp+0x50], xmm0
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 0071DD3E cvtsi2ss xmm0, esi
    Push(c, c.ebp);  // 0071DD42 push ebp
    W32(c.esp + 0x90u, c.ecx);  // 0071DD43 mov [esp+0x90], ecx
    W32(c.esp + 0x94u, c.edx);  // 0071DD4A mov [esp+0x94], edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0071DD51 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922794u), 0x0071DD5D);  // 0071DD57 call [0x00922794]
    c.esp = c.esp + 0x24u;  // 0071DD5D add esp, 0x24
    goto loc_0071DB79;  // 0071DD60 jmp 0x0071DB79
}

// BroLvl_mons1_ScrIface_Jump9E8_ScriptKeyTable_Find (00720B00): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, ScrIface_Call5E4, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_mons1_ScrIface_Jump9E8_ScriptKeyTable_Find(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00720B00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00720B06 push 0xFFFFFFFF
    Push(c, 0x363B81u);  // 00720B08 push 0x363B81
    Push(c, c.eax);  // 00720B0D push eax
    W32(c.fs_base, c.esp);  // 00720B0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00720B15 sub esp, 0x08
    Push(c, c.ebx);  // 00720B18 push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 00720B19 mov ebx, [esp+0x1C]
    Push(c, c.esi);  // 00720B1D push esi
    Push(c, c.edi);  // 00720B1E push edi
    Push(c, c.ebx);  // 00720B1F push ebx
    CallAt(c, 0x0011DB20, 0x00720B25);  // 00720B20 call 0x0011DB20
    c.esi = c.eax;  // 00720B25 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00720B27 add esp, 0x04
    if (c.esi == 0) {  // 00720B2C jnz 0x00720B33
        c.esi = 0x922E94u;  // 00720B2E mov esi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 00720B33 push 0x4FCF92F3
    c.ecx = c.esi;  // 00720B38 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00720B3F);  // 00720B3A call 0x0011DB70
    if (c.eax == 0) {  // 00720B41 jnz 0x00720B50
        Push(c, c.eax);  // 00720B43 push eax
        Push(c, 0x4FCF92F3u);  // 00720B44 push 0x4FCF92F3
        c.ecx = c.esi;  // 00720B49 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00720B50);  // 00720B4B call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00720B50 mov eax, [eax]
    Push(c, c.eax);  // 00720B52 push eax
    CallAt(c, R32(0x9221A0u), 0x00720B59);  // 00720B53 call [0x009221A0]
    Push(c, c.ebx);  // 00720B59 push ebx
    CallAt(c, 0x0011DB20, 0x00720B5F);  // 00720B5A call 0x0011DB20
    c.esi = c.eax;  // 00720B5F mov esi, eax
    c.esp = c.esp + 0x8u;  // 00720B61 add esp, 0x08
    if (c.esi == 0) {  // 00720B66 jnz 0x00720B6D
        c.esi = 0x922E94u;  // 00720B68 mov esi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 00720B6D push 0xB8B83CDC
    c.ecx = c.esi;  // 00720B72 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00720B79);  // 00720B74 call 0x0011DB70
    if (c.eax == 0) {  // 00720B7B jnz 0x00720B8A
        Push(c, c.eax);  // 00720B7D push eax
        Push(c, 0xB8B83CDCu);  // 00720B7E push 0xB8B83CDC
        c.ecx = c.esi;  // 00720B83 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00720B8A);  // 00720B85 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00720B8A mov eax, [eax]
    Push(c, c.eax);  // 00720B8C push eax
    CallAt(c, R32(0x9221A0u), 0x00720B93);  // 00720B8D call [0x009221A0]
    Push(c, c.ebx);  // 00720B93 push ebx
    CallAt(c, 0x0011DB20, 0x00720B99);  // 00720B94 call 0x0011DB20
    c.esi = c.eax;  // 00720B99 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00720B9B add esp, 0x08
    if (c.esi == 0) {  // 00720BA0 jnz 0x00720BA7
        c.esi = 0x922E94u;  // 00720BA2 mov esi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 00720BA7 push 0x4FCF92F3
    c.ecx = c.esi;  // 00720BAC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00720BB3);  // 00720BAE call 0x0011DB70
    c.edi = c.eax;  // 00720BB3 mov edi, eax
    if (c.edi == 0) {  // 00720BB7 jnz 0x00720BC8
        Push(c, c.eax);  // 00720BB9 push eax
        Push(c, 0x4FCF92F3u);  // 00720BBA push 0x4FCF92F3
        c.ecx = c.esi;  // 00720BBF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00720BC6);  // 00720BC1 call 0x0011EA10
        c.edi = c.eax;  // 00720BC6 mov edi, eax
    }
    CallAt(c, R32(0x92219Cu), 0x00720BCE);  // 00720BC8 call [0x0092219C]
    Push(c, c.ebx);  // 00720BCE push ebx
    W32(c.edi, c.eax);  // 00720BCF mov [edi], eax
    CallAt(c, 0x0011DB20, 0x00720BD6);  // 00720BD1 call 0x0011DB20
    c.edi = c.eax;  // 00720BD6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00720BD8 add esp, 0x04
    if (c.edi == 0) {  // 00720BDD jnz 0x00720BE4
        c.edi = 0x922E94u;  // 00720BDF mov edi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 00720BE4 push 0xB8B83CDC
    c.ecx = c.edi;  // 00720BE9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00720BF0);  // 00720BEB call 0x0011DB70
    c.esi = c.eax;  // 00720BF0 mov esi, eax
    if (c.esi == 0) {  // 00720BF4 jnz 0x00720C05
        Push(c, c.eax);  // 00720BF6 push eax
        Push(c, 0xB8B83CDCu);  // 00720BF7 push 0xB8B83CDC
        c.ecx = c.edi;  // 00720BFC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00720C03);  // 00720BFE call 0x0011EA10
        c.esi = c.eax;  // 00720C03 mov esi, eax
    }
    CallAt(c, R32(0x92219Cu), 0x00720C0B);  // 00720C05 call [0x0092219C]
    W32(c.esi, c.eax);  // 00720C0B mov [esi], eax
    c.eax = c.esp + 0xCu;  // 00720C0D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00720C11 push eax
    c.ecx = c.esp + 0x28u;  // 00720C12 lea ecx, [esp+0x28]
    CallAt(c, 0x0011A170, 0x00720C1B);  // 00720C16 call 0x0011A170
    Push(c, c.eax);  // 00720C1B push eax
    c.ecx = c.esp + 0x14u;  // 00720C1C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00720C20 push ecx
    W32(c.esp + 0x24u, 0x0u);  // 00720C21 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D8B0, 0x00720C2E);  // 00720C29 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00720C2E mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00720C34 add esp, 0x08
    Push(c, c.eax);  // 00720C37 push eax
    c.ecx = c.ecx + 0x238u;  // 00720C38 add ecx, 0x238
    CallAt(c, 0x00461120, 0x00720C43);  // 00720C3E call 0x00461120
    Push(c, c.eax);  // 00720C43 push eax
    Push(c, c.ebx);  // 00720C44 push ebx
    CallAt(c, R32(0x9225F0u), 0x00720C4B);  // 00720C45 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00720C4B add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00720C4E lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00720C52 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00720C5F);  // 00720C5A call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 00720C5F mov eax, [esp+0x28]
    ua = c.eax; ub = 0x14u;
    c.esi = 0xA5C3D894u;  // 00720C66 mov esi, 0xA5C3D894
    if (ua > ub) goto loc_00720DA9;  // 00720C6B jnbe 0x00720DA9
    switch (R32(c.eax * 4 + 0x720E00u)) {  // 00720C71 jmp [eax*4+0x720E00]
    case 0x720C78u: goto loc_00720C78;
    case 0x720C8Fu: goto loc_00720C8F;
    case 0x720C9Cu: goto loc_00720C9C;
    case 0x720DA9u: goto loc_00720DA9;
    case 0x720CA9u: goto loc_00720CA9;
    case 0x720CB6u: goto loc_00720CB6;
    case 0x720CC3u: goto loc_00720CC3;
    case 0x720CD0u: goto loc_00720CD0;
    case 0x720CDAu: goto loc_00720CDA;
    case 0x720CE4u: goto loc_00720CE4;
    case 0x720CEEu: goto loc_00720CEE;
    case 0x720CF8u: goto loc_00720CF8;
    case 0x720D02u: goto loc_00720D02;
    case 0x720D0Cu: goto loc_00720D0C;
    case 0x720D16u: goto loc_00720D16;
    case 0x720D20u: goto loc_00720D20;
    case 0x720D2Au: goto loc_00720D2A;
    case 0x720D34u: goto loc_00720D34;
    case 0x720D3Eu: goto loc_00720D3E;
    case 0x720D48u: goto loc_00720D48;
    default: return Jump(c, R32(c.eax * 4 + 0x720E00u));
    }
loc_00720C78:
    c.edx = c.esp + 0x28u;  // 00720C78 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00720C7C push edx
    c.eax = c.esp + 0x10u;  // 00720C7D lea eax, [esp+0x10]
    W32(c.esp + 0x2Cu, 0x9B3AEB9Bu);  // 00720C81 mov dword ptr [esp+0x2C], 0x9B3AEB9B
    Push(c, c.eax);  // 00720C89 push eax
    goto loc_00720D5A;  // 00720C8A jmp 0x00720D5A
loc_00720C8F:
    W32(c.esp + 0x28u, 0xDB2B6D68u);  // 00720C8F mov dword ptr [esp+0x28], 0xDB2B6D68
    goto loc_00720D50;  // 00720C97 jmp 0x00720D50
loc_00720C9C:
    W32(c.esp + 0x28u, 0xE6D306B4u);  // 00720C9C mov dword ptr [esp+0x28], 0xE6D306B4
    goto loc_00720D50;  // 00720CA4 jmp 0x00720D50
loc_00720CA9:
    W32(c.esp + 0x28u, 0x8DE93BCEu);  // 00720CA9 mov dword ptr [esp+0x28], 0x8DE93BCE
    goto loc_00720D50;  // 00720CB1 jmp 0x00720D50
loc_00720CB6:
    W32(c.esp + 0x28u, 0x8DE93BD0u);  // 00720CB6 mov dword ptr [esp+0x28], 0x8DE93BD0
    goto loc_00720D50;  // 00720CBE jmp 0x00720D50
loc_00720CC3:
    W32(c.esp + 0x28u, 0x8DE82FCEu);  // 00720CC3 mov dword ptr [esp+0x28], 0x8DE82FCE
    goto loc_00720D50;  // 00720CCB jmp 0x00720D50
loc_00720CD0:
    W32(c.esp + 0x28u, 0x8DE82FD0u);  // 00720CD0 mov dword ptr [esp+0x28], 0x8DE82FD0
    goto loc_00720D50;  // 00720CD8 jmp 0x00720D50
loc_00720CDA:
    W32(c.esp + 0x28u, 0xBDAA5C1Bu);  // 00720CDA mov dword ptr [esp+0x28], 0xBDAA5C1B
    goto loc_00720D50;  // 00720CE2 jmp 0x00720D50
loc_00720CE4:
    W32(c.esp + 0x28u, 0x555537BDu);  // 00720CE4 mov dword ptr [esp+0x28], 0x555537BD
    goto loc_00720D50;  // 00720CEC jmp 0x00720D50
loc_00720CEE:
    W32(c.esp + 0x28u, 0xEC431567u);  // 00720CEE mov dword ptr [esp+0x28], 0xEC431567
    goto loc_00720D50;  // 00720CF6 jmp 0x00720D50
loc_00720CF8:
    W32(c.esp + 0x28u, 0x555537BEu);  // 00720CF8 mov dword ptr [esp+0x28], 0x555537BE
    goto loc_00720D50;  // 00720D00 jmp 0x00720D50
loc_00720D02:
    W32(c.esp + 0x28u, 0x555537BFu);  // 00720D02 mov dword ptr [esp+0x28], 0x555537BF
    goto loc_00720D50;  // 00720D0A jmp 0x00720D50
loc_00720D0C:
    W32(c.esp + 0x28u, 0xEE5E0B8Au);  // 00720D0C mov dword ptr [esp+0x28], 0xEE5E0B8A
    goto loc_00720D50;  // 00720D14 jmp 0x00720D50
loc_00720D16:
    W32(c.esp + 0x28u, 0xEB4C5883u);  // 00720D16 mov dword ptr [esp+0x28], 0xEB4C5883
    goto loc_00720D50;  // 00720D1E jmp 0x00720D50
loc_00720D20:
    W32(c.esp + 0x28u, 0x8DEAAFCEu);  // 00720D20 mov dword ptr [esp+0x28], 0x8DEAAFCE
    goto loc_00720D50;  // 00720D28 jmp 0x00720D50
loc_00720D2A:
    W32(c.esp + 0x28u, 0x8DEAAFD0u);  // 00720D2A mov dword ptr [esp+0x28], 0x8DEAAFD0
    goto loc_00720D50;  // 00720D32 jmp 0x00720D50
loc_00720D34:
    W32(c.esp + 0x28u, 0x70B8A34u);  // 00720D34 mov dword ptr [esp+0x28], 0x70B8A34
    goto loc_00720D50;  // 00720D3C jmp 0x00720D50
loc_00720D3E:
    W32(c.esp + 0x28u, 0x385D90u);  // 00720D3E mov dword ptr [esp+0x28], 0x385D90
    goto loc_00720D50;  // 00720D46 jmp 0x00720D50
loc_00720D48:
    W32(c.esp + 0x28u, 0x6E548578u);  // 00720D48 mov dword ptr [esp+0x28], 0x6E548578
loc_00720D50:
    c.ecx = c.esp + 0x28u;  // 00720D50 lea ecx, [esp+0x28]
    c.edx = c.esp + 0xCu;  // 00720D54 lea edx, [esp+0x0C]
    Push(c, c.ecx);  // 00720D58 push ecx
    Push(c, c.edx);  // 00720D59 push edx
loc_00720D5A:
    c.ecx = R32(0x921FDCu);  // 00720D5A mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x19Cu;  // 00720D60 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x3498D0u);  // 00720D66 mov dword ptr [esp+0x14], 0x3498D0
    CallAt(c, 0x004641E0, 0x00720D73);  // 00720D6E call 0x004641E0
    c.ecx = c.eax;  // 00720D73 mov ecx, eax
    CallAt(c, 0x00461030, 0x00720D7A);  // 00720D75 call 0x00461030
    c.ecx = R32(0x8CC128u);  // 00720D7A mov ecx, [0x008CC128]
    c.eax = R32(c.eax);  // 00720D80 mov eax, [eax]
    Push(c, 0x3F800000u);  // 00720D82 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00720D87 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00720D8C push 0x3F800000
    Push(c, c.ecx);  // 00720D91 push ecx
    Push(c, c.eax);  // 00720D92 push eax
    c.edx = c.esp + 0x3Cu;  // 00720D93 lea edx, [esp+0x3C]
    c.eax = c.esp + 0x38u;  // 00720D97 lea eax, [esp+0x38]
    Push(c, c.edx);  // 00720D9B push edx
    Push(c, c.eax);  // 00720D9C push eax
    W32(c.esp + 0x44u, c.esi);  // 00720D9D mov [esp+0x44], esi
    CallAt(c, 0x0011A460, 0x00720DA6);  // 00720DA1 call 0x0011A460
    c.esp = c.esp + 0x1Cu;  // 00720DA6 add esp, 0x1C
loc_00720DA9:
    Push(c, c.esi);  // 00720DA9 push esi
    Push(c, c.ecx);  // 00720DAA push ecx
    c.eax = c.esp;  // 00720DAB mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00720DAD mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 00720DB1 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x00720DB8);  // 00720DB3 call 0x0011E570
    Push(c, 0xCu);  // 00720DB8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00720DC0);  // 00720DBA call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00720DC0 add esp, 0x0C
    if (c.eax != 0) {  // 00720DC5 jz 0x00720DD9
        W32(c.eax, 0x7F5BA0u);  // 00720DC7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x719980u);  // 00720DCD mov dword ptr [eax+0x04], 0x719980
        W32(c.eax + 0x8u, c.ebx);  // 00720DD4 mov [eax+0x08], ebx
        goto loc_00720DDB;  // 00720DD7 jmp 0x00720DDB
    }
    c.eax = 0u;  // 00720DD9 xor eax, eax
loc_00720DDB:
    Push(c, 0x0u);  // 00720DDB push 0x00
    Push(c, c.eax);  // 00720DDD push eax
    Push(c, c.ebx);  // 00720DDE push ebx
    Push(c, 0x0u);  // 00720DDF push 0x00
    Push(c, 0x0u);  // 00720DE1 push 0x00
    Push(c, 0x0u);  // 00720DE3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00720DEB);  // 00720DE5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00720DEB mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00720DEF add esp, 0x18
    c.edi = Pop(c);  // 00720DF2 pop edi
    c.esi = Pop(c);  // 00720DF3 pop esi
    W32(c.fs_base, c.ecx);  // 00720DF4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00720DFB pop ebx
    c.esp = c.esp + 0x14u;  // 00720DFC add esp, 0x14
    return Ret(c);  // 00720DFF ret
}

// BroLvl_mons1_DroneMountDone (00724790): calls Scr_StartThread_ent_str_PROLOGUE, ScrWait_NotifyName ("drone_movement_done"), BroLvl_mons1_DroneMountVehicle, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), ScrCall_ScrPathNode_GetTarget, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), ScrCall_ScrPathNode_GetTarget, BroLvl_mons1_JeepMountGuys, Scr_HashName ("mount_done"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x40800000); sets to 1 the bytes +0x20, +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_DroneMountDone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00724790 push 0xFFFFFFFF
    Push(c, 0x363ECDu);  // 00724792 push 0x363ECD
    c.eax = R32(c.fs_base);  // 00724797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072479D push eax
    W32(c.fs_base, c.esp);  // 0072479E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 007247A5 sub esp, 0x10
    Push(c, c.ebx);  // 007247A8 push ebx
    Push(c, c.esi);  // 007247A9 push esi
    c.eax = R32(0x921FDCu);  // 007247AA mov eax, [0x00921FDC]
    W32(c.eax + 0x934u, R32(c.eax + 0x934u) + 1u);  // 007247AF inc [eax+0x934]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x30u)));  // 007247B5 mov al, byte ptr [esp+0x30]
    ua = (c.eax & 0xFF); ub = uint32_t(R8(0x922ED0u));
    W32(c.esp + 0x20u, 0x1u);  // 007247BF mov dword ptr [esp+0x20], 0x01
    if (ua == ub) goto loc_0072483A;  // 007247C7 jz 0x0072483A
    if ((c.eax & 0xFF) == 0) goto loc_0072483A;  // 007247CB jz 0x0072483A
    c.esi = R32(c.esp + 0x2Cu);  // 007247CD mov esi, [esp+0x2C]
    c.eax = c.esp + 0x34u;  // 007247D1 lea eax, [esp+0x34]
    Push(c, c.eax);  // 007247D5 push eax
    Push(c, c.ecx);  // 007247D6 push ecx
    c.eax = c.esp;  // 007247D7 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 007247D9 mov [esp+0x38], esp
    Push(c, 0x708240u);  // 007247DD push 0x708240
    Push(c, 0x0u);  // 007247E2 push 0x00
    Push(c, 0x0u);  // 007247E4 push 0x00
    Push(c, 0x0u);  // 007247E6 push 0x00
    Push(c, 0x0u);  // 007247E8 push 0x00
    W32(c.eax, c.esi);  // 007247EA mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x007247F1);  // 007247EC call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 007247F1 add esp, 0x1C
    Push(c, 0x81C354u);  // 007247F4 push 0x81C354
    Push(c, c.ecx);  // 007247F9 push ecx
    c.eax = c.esp;  // 007247FA mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 007247FC mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00724800 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00724807);  // 00724802 call 0x0011E750
    c.esp = c.esp + 0x4u;  // 00724807 add esp, 0x04
    c.edx = c.esp + 0x40u;  // 0072480A lea edx, [esp+0x40]
    c.ecx = c.esp;  // 0072480E mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00724810 mov [esp+0x34], esp
    Push(c, c.edx);  // 00724814 push edx
    CallAt(c, 0x0011D5E0, 0x0072481A);  // 00724815 call 0x0011D5E0
    Push(c, c.ecx);  // 0072481A push ecx
    c.ecx = R32(c.esp + 0x40u);  // 0072481B mov ecx, [esp+0x40]
    c.eax = c.esp;  // 0072481F mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00724821 mov [esp+0x38], esp
    Push(c, c.ecx);  // 00724825 push ecx
    W32(c.eax, c.ecx);  // 00724826 mov [eax], ecx
    c.eax = c.esp;  // 00724828 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0072482A mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0072482E mov [eax], esi
    CallAt(c, 0x00724650, 0x00724835);  // 00724830 call 0x00724650
    goto loc_007249B6;  // 00724835 jmp 0x007249B6
loc_0072483A:
    c.esi = R32(c.esp + 0x2Cu);  // 0072483A mov esi, [esp+0x2C]
    Push(c, 0x40800000u);  // 0072483E push 0x40800000
    Push(c, c.esi);  // 00724843 push esi
    CallAt(c, R32(0x922DF4u), 0x0072484A);  // 00724844 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 0072484A add esp, 0x08
    Push(c, 0x82DDA8u);  // 0072484D push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00724852 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0072485B);  // 00724856 call 0x0011EB50
    Push(c, 0x0u);  // 0072485B push 0x00
    Push(c, 0x0u);  // 0072485D push 0x00
    c.edx = c.esp + 0x10u;  // 0072485F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00724863 push edx
    c.eax = c.esp + 0x40u;  // 00724864 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00724868 push eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 00724869 mov byte ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221CCu), 0x00724874);  // 0072486E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00724874 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x30u, c.eax);  // 0072487A mov [esp+0x30], eax
    if (ua == ub) {  // 0072487E jnz 0x00724888
        W32(c.esp + 0x30u, 0x0u);  // 00724880 mov dword ptr [esp+0x30], 0x00
    }
    c.ecx = c.esp + 0x8u;  // 00724888 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0072488C mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D640, 0x00724896);  // 00724891 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 00724896 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0072489A push ecx
    Push(c, c.esi);  // 0072489B push esi
    CallAt(c, R32(0x922688u), 0x007248A2);  // 0072489C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 007248A2 add esp, 0x08
    Push(c, 0x83AD18u);  // 007248A5 push 0x83AD18
    Push(c, c.ecx);  // 007248AA push ecx
    c.eax = c.esp;  // 007248AB mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007248AD mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 007248B1 mov [eax], esi
    CallAt(c, 0x0011E750, 0x007248B8);  // 007248B3 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 007248B8 add esp, 0x08
    c.edx = c.esp + 0x8u;  // 007248BB lea edx, [esp+0x08]
    Push(c, c.edx);  // 007248BF push edx
    c.ecx = c.esp + 0x34u;  // 007248C0 lea ecx, [esp+0x34]
    CallAt(c, 0x00119A80, 0x007248C9);  // 007248C4 call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x8u;  // 007248CC lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 007248D0 setnz bl
    CallAt(c, 0x0011D640, 0x007248D8);  // 007248D3 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0072498A;  // 007248DA jz 0x0072498A
loc_007248E0:
    Push(c, 0x82DDA8u);  // 007248E0 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 007248E5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007248EE);  // 007248E9 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007248EE lea eax, [esp+0x10]
    Push(c, c.eax);  // 007248F2 push eax
    c.ecx = c.esp + 0x34u;  // 007248F3 lea ecx, [esp+0x34]
    W8(c.esp + 0x24u, uint8_t(0x3u));  // 007248F7 mov byte ptr [esp+0x24], 0x03
    CallAt(c, 0x00119A80, 0x00724901);  // 007248FC call 0x00119A80
    Push(c, 0x0u);  // 00724901 push 0x00
    Push(c, 0x0u);  // 00724903 push 0x00
    c.ecx = c.esp + 0x14u;  // 00724905 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00724909 push ecx
    Push(c, c.eax);  // 0072490A push eax
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 0072490B mov byte ptr [esp+0x30], 0x04
    CallAt(c, R32(0x9221CCu), 0x00724916);  // 00724910 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00724916 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 0072491C jnz 0x00724920
        c.eax = 0u;  // 0072491E xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 00724920 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.eax);  // 00724924 mov [esp+0x30], eax
    W8(c.esp + 0x20u, uint8_t(0x3u));  // 00724928 mov byte ptr [esp+0x20], 0x03
    CallAt(c, 0x0011D640, 0x00724932);  // 0072492D call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00724932 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00724936 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D640, 0x00724940);  // 0072493B call 0x0011D640
    c.edx = c.esp + 0x30u;  // 00724940 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00724944 push edx
    Push(c, c.esi);  // 00724945 push esi
    CallAt(c, R32(0x922688u), 0x0072494C);  // 00724946 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0072494C add esp, 0x08
    Push(c, 0x83AD18u);  // 0072494F push 0x83AD18
    Push(c, c.ecx);  // 00724954 push ecx
    c.eax = c.esp;  // 00724955 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00724957 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0072495B mov [eax], esi
    CallAt(c, 0x0011E750, 0x00724962);  // 0072495D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00724962 add esp, 0x08
    c.eax = c.esp + 0x8u;  // 00724965 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00724969 push eax
    c.ecx = c.esp + 0x34u;  // 0072496A lea ecx, [esp+0x34]
    CallAt(c, 0x00119A80, 0x00724973);  // 0072496E call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x8u;  // 00724976 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0072497A setnz bl
    CallAt(c, 0x0011D640, 0x00724982);  // 0072497D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_007248E0;  // 00724984 jnz 0x007248E0
loc_0072498A:
    Push(c, c.ecx);  // 0072498A push ecx
    c.edx = c.esp + 0x40u;  // 0072498B lea edx, [esp+0x40]
    c.ecx = c.esp;  // 0072498F mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00724991 mov [esp+0x18], esp
    Push(c, c.edx);  // 00724995 push edx
    CallAt(c, 0x0011D5E0, 0x0072499B);  // 00724996 call 0x0011D5E0
    Push(c, c.ecx);  // 0072499B push ecx
    c.ecx = R32(c.esp + 0x40u);  // 0072499C mov ecx, [esp+0x40]
    c.eax = c.esp;  // 007249A0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007249A2 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 007249A6 push ecx
    W32(c.eax, c.ecx);  // 007249A7 mov [eax], ecx
    c.eax = c.esp;  // 007249A9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007249AB mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 007249AF mov [eax], esi
    CallAt(c, 0x00721D30, 0x007249B6);  // 007249B1 call 0x00721D30
loc_007249B6:
    c.eax = R32(0x921FDCu);  // 007249B6 mov eax, [0x00921FDC]
    c.edx = R32(c.eax + 0x934u);  // 007249BB mov edx, [eax+0x934]
    c.esp = c.esp + 0xCu;  // 007249C1 add esp, 0x0C
    c.edx = c.edx - 1u;  // 007249C4 dec edx
    W32(c.eax + 0x934u, c.edx);  // 007249C5 mov [eax+0x934], edx
    c.eax = R32(0x921FDCu);  // 007249CB mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x934u);  // 007249D0 mov ecx, [eax+0x934]
    if (c.ecx == 0) {  // 007249D8 jnz 0x007249FB
        c.edx = c.esp + 0x30u;  // 007249DA lea edx, [esp+0x30]
        Push(c, 0x81CB44u);  // 007249DE push 0x81CB44
        Push(c, c.edx);  // 007249E3 push edx
        c.esi = c.eax + 0x4u;  // 007249E4 lea esi, [eax+0x04]
        CallAt(c, 0x0011D890, 0x007249EC);  // 007249E7 call 0x0011D890
        c.eax = R32(c.eax);  // 007249EC mov eax, [eax]
        c.esi = R32(c.esi);  // 007249EE mov esi, [esi]
        Push(c, c.eax);  // 007249F0 push eax
        Push(c, c.esi);  // 007249F1 push esi
        CallAt(c, R32(0x9221A4u), 0x007249F8);  // 007249F2 call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 007249F8 add esp, 0x10
    }
    c.ecx = c.esp + 0x34u;  // 007249FB lea ecx, [esp+0x34]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 007249FF mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00724A09);  // 00724A04 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 00724A09 lea ecx, [esp+0x3C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00724A0D mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00724A1A);  // 00724A15 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00724A1A mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 00724A1E pop esi
    W32(c.fs_base, c.ecx);  // 00724A1F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00724A26 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00724A27 add esp, 0x1C
    return Ret(c);  // 00724A2A ret
}

// BroLvl_mons1_StartThread_ent_i_PROLOGUE_StartThreadFunctor1 (0072B220): calls Scr_StartThread_ent_i_PROLOGUE, Scr_StartThreadFunctor1, BroLvl_mons1_StartThread_ent_vec_vec_f_TROINA_WaitTill, BroLvl_mons1_MoveToMillSpot5, Scr_WaitOnObject, Scr_StartThreadFunctor1, BroLvl_mons1_Event5MillAssaultSetup, BroLvl_mons1_GetMillDoors, Scr_StartThreadFunctor1 (4 times), BroLvl_mons1_NotifyObjectivesComplete, BroLvl_mons1_CheckpointRailWeapons, Scr_StartThreadFunctor1; threads of BroLvl_mons1_Event6MillHoles, BroLvl_mons1_Event6Briefing
void BroLvl_mons1_StartThread_ent_i_PROLOGUE_StartThreadFunctor1(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x1Cu;  // 0072B220 sub esp, 0x1C
    LoadSS(c, 0, R32(0x81D328u));  // 0072B223 movss xmm0, dword ptr [0x0081D328]
    c.eax = R32(0x921FDCu);  // 0072B22B mov eax, [0x00921FDC]
    ua = c.eax;
    LoadSS(c, 1, R32(0x83F01Cu));  // 0072B232 movss xmm1, dword ptr [0x0083F01C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0072B23A movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x81D324u));  // 0072B240 movss xmm0, dword ptr [0x0081D324]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0072B248 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 0072B24E movss xmm0, dword ptr [0x0083EB90]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0072B256 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 0072B25C xorps xmm0, xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0072B25F movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0072B265 movss [esp+0x08], xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0072B26B movss [esp+0x0C], xmm0
    if (ua != 0) {  // 0072B271 jz 0x0072B278
        c.ecx = c.eax + 0x4u;  // 0072B273 lea ecx, [eax+0x04]
        goto loc_0072B27A;  // 0072B276 jmp 0x0072B27A
    }
    c.ecx = 0u;  // 0072B278 xor ecx, ecx
loc_0072B27A:
    c.eax = c.esp;  // 0072B27A lea eax, [esp]
    Push(c, c.eax);  // 0072B27D push eax
    Push(c, c.ecx);  // 0072B27E push ecx
    c.ecx = R32(c.ecx);  // 0072B27F mov ecx, [ecx]
    c.eax = c.esp;  // 0072B281 mov eax, esp
    Push(c, 0x6FA2B0u);  // 0072B283 push 0x6FA2B0
    Push(c, 0x0u);  // 0072B288 push 0x00
    Push(c, 0x0u);  // 0072B28A push 0x00
    Push(c, 0x0u);  // 0072B28C push 0x00
    Push(c, 0x0u);  // 0072B28E push 0x00
    W32(c.esp + 0x1Cu, 0x2u);  // 0072B290 mov dword ptr [esp+0x1C], 0x02
    W32(c.eax, c.ecx);  // 0072B298 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x0072B29F);  // 0072B29A call 0x0045A680
    c.eax = R32(0x921FDCu);  // 0072B29F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 0072B2A4 add esp, 0x1C
    if (c.eax != 0) {  // 0072B2A9 jz 0x0072B2B0
        c.ecx = c.eax + 0x4u;  // 0072B2AB lea ecx, [eax+0x04]
        goto loc_0072B2B2;  // 0072B2AE jmp 0x0072B2B2
    }
    c.ecx = 0u;  // 0072B2B0 xor ecx, ecx
loc_0072B2B2:
    c.edx = R32(c.ecx);  // 0072B2B2 mov edx, [ecx]
    Push(c, c.ecx);  // 0072B2B4 push ecx
    c.eax = c.esp;  // 0072B2B5 mov eax, esp
    Push(c, 0x6E1790u);  // 0072B2B7 push 0x6E1790
    Push(c, 0x0u);  // 0072B2BC push 0x00
    Push(c, 0x0u);  // 0072B2BE push 0x00
    Push(c, 0x0u);  // 0072B2C0 push 0x00
    Push(c, 0x0u);  // 0072B2C2 push 0x00
    W32(c.eax, c.edx);  // 0072B2C4 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0072B2CB);  // 0072B2C6 call 0x0011A910
    c.ecx = R32(c.esp + 0x1Cu);  // 0072B2CB mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0072B2CF mov edx, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 0072B2D3 add esp, 0x14
    c.eax = c.esp;  // 0072B2D6 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0072B2D8 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 0072B2DB sub esp, 0x0C
    c.eax = c.esp;  // 0072B2DE mov eax, esp
    W32(c.eax, c.ecx);  // 0072B2E0 mov [eax], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0072B2E2 mov ecx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 0072B2E6 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0072B2E9 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x20u);  // 0072B2EC mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 0072B2F0 mov ecx, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 0072B2F4 sub esp, 0x0C
    c.edx = c.esp;  // 0072B2F7 mov edx, esp
    W32(c.edx, c.eax);  // 0072B2F9 mov [edx], eax
    c.eax = R32(c.esp + 0x34u);  // 0072B2FB mov eax, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 0072B2FF mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 0072B302 mov [edx+0x08], eax
    CallAt(c, 0x006EF020, 0x0072B30A);  // 0072B305 call 0x006EF020
    CallAt(c, 0x006DD3B0, 0x0072B30F);  // 0072B30A call 0x006DD3B0
    c.ecx = R32(0x921FDCu);  // 0072B30F mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x984u);  // 0072B315 mov edx, [ecx+0x984]
    Push(c, c.edx);  // 0072B31B push edx
    CallAt(c, 0x0011E780, 0x0072B321);  // 0072B31C call 0x0011E780
    c.eax = R32(0x921FDCu);  // 0072B321 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 0072B326 add esp, 0x20
    if (c.eax != 0) {  // 0072B32B jz 0x0072B332
        c.ecx = c.eax + 0x4u;  // 0072B32D lea ecx, [eax+0x04]
        goto loc_0072B334;  // 0072B330 jmp 0x0072B334
    }
    c.ecx = 0u;  // 0072B332 xor ecx, ecx
loc_0072B334:
    Push(c, c.ecx);  // 0072B334 push ecx
    c.ecx = R32(c.ecx);  // 0072B335 mov ecx, [ecx]
    c.eax = c.esp;  // 0072B337 mov eax, esp
    Push(c, 0x6F4370u);  // 0072B339 push 0x6F4370
    Push(c, 0x0u);  // 0072B33E push 0x00
    Push(c, 0x0u);  // 0072B340 push 0x00
    Push(c, 0x0u);  // 0072B342 push 0x00
    Push(c, 0x0u);  // 0072B344 push 0x00
    W32(c.eax, c.ecx);  // 0072B346 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0072B34D);  // 0072B348 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0072B34D add esp, 0x18
    CallAt(c, 0x006E8AA0, 0x0072B355);  // 0072B350 call 0x006E8AA0
    CallAt(c, 0x006DD740, 0x0072B35A);  // 0072B355 call 0x006DD740
    c.eax = R32(0x921FDCu);  // 0072B35A mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072B361 jz 0x0072B368
        c.ecx = c.eax + 0x4u;  // 0072B363 lea ecx, [eax+0x04]
        goto loc_0072B36A;  // 0072B366 jmp 0x0072B36A
    }
    c.ecx = 0u;  // 0072B368 xor ecx, ecx
loc_0072B36A:
    c.edx = R32(c.ecx);  // 0072B36A mov edx, [ecx]
    Push(c, c.ecx);  // 0072B36C push ecx
    c.eax = c.esp;  // 0072B36D mov eax, esp
    Push(c, 0x6E8EA0u);  // 0072B36F push 0x6E8EA0
    Push(c, 0x0u);  // 0072B374 push 0x00
    Push(c, 0x0u);  // 0072B376 push 0x00
    Push(c, 0x0u);  // 0072B378 push 0x00
    Push(c, 0x0u);  // 0072B37A push 0x00
    W32(c.eax, c.edx);  // 0072B37C mov [eax], edx
    CallAt(c, 0x0011A910, 0x0072B383);  // 0072B37E call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0072B383 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072B388 add esp, 0x18
    if (c.eax != 0) {  // 0072B38D jz 0x0072B394
        c.ecx = c.eax + 0x4u;  // 0072B38F lea ecx, [eax+0x04]
        goto loc_0072B396;  // 0072B392 jmp 0x0072B396
    }
    c.ecx = 0u;  // 0072B394 xor ecx, ecx
loc_0072B396:
    Push(c, c.ecx);  // 0072B396 push ecx
    c.ecx = R32(c.ecx);  // 0072B397 mov ecx, [ecx]
    c.eax = c.esp;  // 0072B399 mov eax, esp
    Push(c, 0x6EEE10u);  // 0072B39B push 0x6EEE10
    Push(c, 0x0u);  // 0072B3A0 push 0x00
    Push(c, 0x0u);  // 0072B3A2 push 0x00
    Push(c, 0x0u);  // 0072B3A4 push 0x00
    Push(c, 0x0u);  // 0072B3A6 push 0x00
    W32(c.eax, c.ecx);  // 0072B3A8 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0072B3AF);  // 0072B3AA call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0072B3AF mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072B3B4 add esp, 0x18
    if (c.eax != 0) {  // 0072B3B9 jz 0x0072B3C0
        c.ecx = c.eax + 0x4u;  // 0072B3BB lea ecx, [eax+0x04]
        goto loc_0072B3C2;  // 0072B3BE jmp 0x0072B3C2
    }
    c.ecx = 0u;  // 0072B3C0 xor ecx, ecx
loc_0072B3C2:
    c.edx = R32(c.ecx);  // 0072B3C2 mov edx, [ecx]
    Push(c, c.ecx);  // 0072B3C4 push ecx
    c.eax = c.esp;  // 0072B3C5 mov eax, esp
    Push(c, 0x6EEF00u);  // 0072B3C7 push 0x6EEF00
    Push(c, 0x0u);  // 0072B3CC push 0x00
    Push(c, 0x0u);  // 0072B3CE push 0x00
    Push(c, 0x0u);  // 0072B3D0 push 0x00
    Push(c, 0x0u);  // 0072B3D2 push 0x00
    W32(c.eax, c.edx);  // 0072B3D4 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0072B3DB);  // 0072B3D6 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0072B3DB mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072B3E0 add esp, 0x18
    if (c.eax != 0) {  // 0072B3E5 jz 0x0072B3EC
        c.ecx = c.eax + 0x4u;  // 0072B3E7 lea ecx, [eax+0x04]
        goto loc_0072B3EE;  // 0072B3EA jmp 0x0072B3EE
    }
    c.ecx = 0u;  // 0072B3EC xor ecx, ecx
loc_0072B3EE:
    Push(c, c.ecx);  // 0072B3EE push ecx
    c.ecx = R32(c.ecx);  // 0072B3EF mov ecx, [ecx]
    c.eax = c.esp;  // 0072B3F1 mov eax, esp
    Push(c, 0x6F4040u);  // 0072B3F3 push 0x6F4040
    Push(c, 0x0u);  // 0072B3F8 push 0x00
    Push(c, 0x0u);  // 0072B3FA push 0x00
    Push(c, 0x0u);  // 0072B3FC push 0x00
    Push(c, 0x0u);  // 0072B3FE push 0x00
    W32(c.eax, c.ecx);  // 0072B400 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0072B407);  // 0072B402 call 0x0011A910
    c.eax = 0x5u;  // 0072B407 mov eax, 0x05
    Push(c, c.eax);  // 0072B40C push eax
    CallAt(c, 0x006DA9D0, 0x0072B412);  // 0072B40D call 0x006DA9D0
    c.esp = c.esp + 0x1Cu;  // 0072B412 add esp, 0x1C
    CallAt(c, 0x006D6840, 0x0072B41A);  // 0072B415 call 0x006D6840
    c.eax = R32(0x921FDCu);  // 0072B41A mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072B421 jz 0x0072B428
        c.eax = c.eax + 0x4u;  // 0072B423 add eax, 0x04
        goto loc_0072B42A;  // 0072B426 jmp 0x0072B42A
    }
    c.eax = 0u;  // 0072B428 xor eax, eax
loc_0072B42A:
    c.edx = R32(c.eax);  // 0072B42A mov edx, [eax]
    Push(c, c.ecx);  // 0072B42C push ecx
    c.ecx = c.esp;  // 0072B42D mov ecx, esp
    Push(c, 0x72A020u);  // 0072B42F push 0x72A020
    Push(c, 0x0u);  // 0072B434 push 0x00
    Push(c, 0x0u);  // 0072B436 push 0x00
    Push(c, 0x0u);  // 0072B438 push 0x00
    Push(c, 0x0u);  // 0072B43A push 0x00
    W32(c.ecx, c.edx);  // 0072B43C mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0072B443);  // 0072B43E call 0x0011A910
    c.esp = c.esp + 0x34u;  // 0072B443 add esp, 0x34
    return Ret(c);  // 0072B446 ret
}

// BroLvl_mons1_Wait_QueueNotify_event6_mill_wave2 (0072C90D): calls Scr_Wait, the script interface's Scr_QueueNotify, Mission_Call13BE00_Level ("event6_mill_wave2"), Mission_Call13BE00_Level ("event6_mill_wave2a"), 0x6F5BD0 ("event6_mill_wave2a"), 0x6F5BD0 ("event6_mill_wave2"), 0x6F5BD0 ("event6_mill_wave2_truckSpawner"), the script interface's Scr_QueueNotify, ScrWait_NotifyName ("event6_sdks_dead"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasspass_ReleaseStringB970 (notify hashes 0x3F800000, 0x7B448ECA, 0x9991D500, 0xFFFFFFFF); sets to 1 the bytes +0x9C4, +0x148 of an object it holds (the level object for a notify); threads of BroLvl_mons1_MillRadioSpot; in an SEH frame, its script strings released
void BroLvl_mons1_Wait_QueueNotify_event6_mill_wave2(X86Context& c) {
    c.ecx = c.ecx;  // 0072C90D lea ecx, [ecx]
loc_0072C910:
    if (uint32_t(R8(c.edi)) != 0x0u) goto loc_0072C953;  // 0072C913 jnz 0x0072C953
    Push(c, 0x3F800000u);  // 0072C915 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072C91F);  // 0072C91A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072C91F add esp, 0x04
    c.esi = c.esi - 1u;  // 0072C922 dec esi
    c.eax = 0u;  // 0072C923 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 0072C927 setnle al
    if (c.eax != 0) goto loc_0072C910;  // 0072C92C jnz 0x0072C910
    goto loc_0072C953;  // 0072C92E jmp 0x0072C953
loc_0072C953:
    c.eax = R32(0x921FDCu);  // 0072C953 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072C95A jz 0x0072C961
        c.eax = c.eax + 0x4u;  // 0072C95C add eax, 0x04
        goto loc_0072C963;  // 0072C95F jmp 0x0072C963
    }
    c.eax = 0u;  // 0072C961 xor eax, eax
loc_0072C963:
    c.eax = R32(c.eax);  // 0072C963 mov eax, [eax]
    Push(c, 0x7B448ECAu);  // 0072C965 push 0x7B448ECA
    Push(c, c.eax);  // 0072C96A push eax
    CallAt(c, R32(0x9221A4u), 0x0072C971);  // 0072C96B call [0x009221A4]
    c.edx = R32(0x921FDCu);  // 0072C971 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 0072C977 add esp, 0x04
    c.ecx = c.esp;  // 0072C97A mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0072C97C mov [esp+0x14], esp
    Push(c, 0x81D43Cu);  // 0072C980 push 0x81D43C
    W8(c.edx + 0x9C4u, uint8_t(0x1u));  // 0072C985 mov byte ptr [edx+0x9C4], 0x01
    CallAt(c, 0x0011EB50, 0x0072C991);  // 0072C98C call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x0072C996);  // 0072C991 call 0x0013BFC0
    c.ecx = c.esp;  // 0072C996 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0072C998 mov [esp+0x14], esp
    Push(c, 0x81D428u);  // 0072C99C push 0x81D428
    CallAt(c, 0x0011EB50, 0x0072C9A6);  // 0072C9A1 call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x0072C9AB);  // 0072C9A6 call 0x0013BFC0
    c.eax = R32(0x921FDCu);  // 0072C9AB mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 0072C9B0 add esp, 0x04
    if (c.eax != 0) {  // 0072C9B5 jz 0x0072C9BC
        c.esi = c.eax + 0x4u;  // 0072C9B7 lea esi, [eax+0x04]
        goto loc_0072C9BE;  // 0072C9BA jmp 0x0072C9BE
    }
    c.esi = 0u;  // 0072C9BC xor esi, esi
loc_0072C9BE:
    LoadSS(c, 0, R32(0x83EB20u));  // 0072C9BE movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 0072C9C6 push ecx
    c.eax = c.esp;  // 0072C9C7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0072C9C9 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0072C9CD push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0072C9CE movss [eax], xmm0
    c.eax = c.esp;  // 0072C9D2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0072C9D4 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0072C9D8 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0072C9D9 mov byte ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 0072C9DC mov [esp+0x1C], esp
    c.eax = c.esp;  // 0072C9E0 mov eax, esp
    Push(c, c.ecx);  // 0072C9E2 push ecx
    c.ecx = c.esp;  // 0072C9E3 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0072C9E5 mov [esp+0x20], esp
    Push(c, 0x81D428u);  // 0072C9E9 push 0x81D428
    W32(c.eax, 0x1u);  // 0072C9EE mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0072C9F9);  // 0072C9F4 call 0x0011EB50
    Push(c, c.ecx);  // 0072C9F9 push ecx
    c.ecx = c.esp;  // 0072C9FA mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072C9FC mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 0072CA00 push 0x922E90
    W8(c.esp + 0x160u, uint8_t(0xEu));  // 0072CA05 mov byte ptr [esp+0x160], 0x0E
    CallAt(c, 0x0011D5E0, 0x0072CA12);  // 0072CA0D call 0x0011D5E0
    Push(c, c.ecx);  // 0072CA12 push ecx
    c.ecx = R32(c.esi);  // 0072CA13 mov ecx, [esi]
    c.eax = c.esp;  // 0072CA15 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072CA17 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0072CA1B mov [eax], ecx
    W8(c.esp + 0x160u, uint8_t(0x6u));  // 0072CA1D mov byte ptr [esp+0x160], 0x06
    CallAt(c, 0x006F5BD0, 0x0072CA2A);  // 0072CA25 call 0x006F5BD0
    c.esi = R32(0x921FDCu);  // 0072CA2A mov esi, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072CA30 add esp, 0x18
    if (c.esi != 0) {  // 0072CA35 jz 0x0072CA3C
        c.esi = c.esi + 0x4u;  // 0072CA37 add esi, 0x04
        goto loc_0072CA3E;  // 0072CA3A jmp 0x0072CA3E
    }
    c.esi = 0u;  // 0072CA3C xor esi, esi
loc_0072CA3E:
    LoadSS(c, 0, R32(0x83EB20u));  // 0072CA3E movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 0072CA46 push ecx
    c.eax = c.esp;  // 0072CA47 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0072CA49 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0072CA4D push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0072CA4E movss [eax], xmm0
    c.eax = c.esp;  // 0072CA52 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0072CA54 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0072CA58 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0072CA59 mov byte ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 0072CA5C mov [esp+0x1C], esp
    c.eax = c.esp;  // 0072CA60 mov eax, esp
    Push(c, c.ecx);  // 0072CA62 push ecx
    c.ecx = c.esp;  // 0072CA63 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0072CA65 mov [esp+0x20], esp
    Push(c, 0x81D43Cu);  // 0072CA69 push 0x81D43C
    W32(c.eax, 0x3u);  // 0072CA6E mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0072CA79);  // 0072CA74 call 0x0011EB50
    Push(c, c.ecx);  // 0072CA79 push ecx
    c.ecx = c.esp;  // 0072CA7A mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072CA7C mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 0072CA80 push 0x922E90
    W8(c.esp + 0x160u, uint8_t(0xFu));  // 0072CA85 mov byte ptr [esp+0x160], 0x0F
    CallAt(c, 0x0011D5E0, 0x0072CA92);  // 0072CA8D call 0x0011D5E0
    c.edx = R32(c.esi);  // 0072CA92 mov edx, [esi]
    Push(c, c.ecx);  // 0072CA94 push ecx
    c.eax = c.esp;  // 0072CA95 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072CA97 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0072CA9B mov [eax], edx
    W8(c.esp + 0x160u, uint8_t(0x6u));  // 0072CA9D mov byte ptr [esp+0x160], 0x06
    CallAt(c, 0x006F5BD0, 0x0072CAAA);  // 0072CAA5 call 0x006F5BD0
    c.esi = R32(0x921FDCu);  // 0072CAAA mov esi, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072CAB0 add esp, 0x18
    if (c.esi != 0) {  // 0072CAB5 jz 0x0072CABC
        c.esi = c.esi + 0x4u;  // 0072CAB7 add esi, 0x04
        goto loc_0072CABE;  // 0072CABA jmp 0x0072CABE
    }
    c.esi = 0u;  // 0072CABC xor esi, esi
loc_0072CABE:
    LoadSS(c, 0, R32(0x83EB20u));  // 0072CABE movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 0072CAC6 push ecx
    c.eax = c.esp;  // 0072CAC7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0072CAC9 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0072CACD push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0072CACE movss [eax], xmm0
    c.eax = c.esp;  // 0072CAD2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0072CAD4 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0072CAD8 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0072CAD9 mov byte ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 0072CADC mov [esp+0x1C], esp
    c.eax = c.esp;  // 0072CAE0 mov eax, esp
    Push(c, c.ecx);  // 0072CAE2 push ecx
    c.ecx = c.esp;  // 0072CAE3 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0072CAE5 mov [esp+0x20], esp
    Push(c, 0x81D450u);  // 0072CAE9 push 0x81D450
    W32(c.eax, 0x1u);  // 0072CAEE mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0072CAF9);  // 0072CAF4 call 0x0011EB50
    Push(c, c.ecx);  // 0072CAF9 push ecx
    c.ecx = c.esp;  // 0072CAFA mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072CAFC mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 0072CB00 push 0x922E90
    W8(c.esp + 0x160u, uint8_t(0x10u));  // 0072CB05 mov byte ptr [esp+0x160], 0x10
    CallAt(c, 0x0011D5E0, 0x0072CB12);  // 0072CB0D call 0x0011D5E0
    Push(c, c.ecx);  // 0072CB12 push ecx
    c.ecx = R32(c.esi);  // 0072CB13 mov ecx, [esi]
    c.eax = c.esp;  // 0072CB15 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072CB17 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0072CB1B mov [eax], ecx
    W8(c.esp + 0x160u, uint8_t(0x6u));  // 0072CB1D mov byte ptr [esp+0x160], 0x06
    CallAt(c, 0x006F5BD0, 0x0072CB2A);  // 0072CB25 call 0x006F5BD0
    c.eax = R32(0x921FDCu);  // 0072CB2A mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072CB2F add esp, 0x18
    if (c.eax != 0) {  // 0072CB34 jz 0x0072CB3B
        c.eax = c.eax + 0x4u;  // 0072CB36 add eax, 0x04
        goto loc_0072CB3D;  // 0072CB39 jmp 0x0072CB3D
    }
    c.eax = 0u;  // 0072CB3B xor eax, eax
loc_0072CB3D:
    c.eax = R32(c.eax);  // 0072CB3D mov eax, [eax]
    Push(c, 0x9991D500u);  // 0072CB3F push 0x9991D500
    Push(c, c.eax);  // 0072CB44 push eax
    CallAt(c, R32(0x9221A4u), 0x0072CB4B);  // 0072CB45 call [0x009221A4]
    c.ecx = R32(0x921FDCu);  // 0072CB4B mov ecx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x970u)));  // 0072CB51 mov al, byte ptr [ecx+0x970]
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0072CB57 mov dl, byte ptr [0x00922ED0]
    c.esp = c.esp + 0x8u;  // 0072CB5D add esp, 0x08
    if ((c.eax & 0xFF) != (c.edx & 0xFF)) {  // 0072CB62 jz 0x0072CB68
        if ((c.eax & 0xFF) != 0) goto loc_0072CB87;  // 0072CB66 jnz 0x0072CB87
    }
    c.edx = R32(c.ecx + 0x4u);  // 0072CB68 mov edx, [ecx+0x04]
    Push(c, 0x81AF4Cu);  // 0072CB6B push 0x81AF4C
    Push(c, c.ecx);  // 0072CB70 push ecx
    c.eax = c.esp;  // 0072CB71 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0072CB73 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0072CB77 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0072CB7E);  // 0072CB79 call 0x0011E750
    c.ecx = R32(0x921FDCu);  // 0072CB7E mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072CB84 add esp, 0x08
loc_0072CB87:
    if (c.ecx != 0) {  // 0072CB89 jz 0x0072CB90
        c.eax = c.ecx + 0x4u;  // 0072CB8B lea eax, [ecx+0x04]
        goto loc_0072CB92;  // 0072CB8E jmp 0x0072CB92
    }
    c.eax = 0u;  // 0072CB90 xor eax, eax
loc_0072CB92:
    c.esi = R32(c.eax);  // 0072CB92 mov esi, [eax]
    Push(c, 0xCu);  // 0072CB94 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072CB9C);  // 0072CB96 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072CB9C add esp, 0x04
    if (c.eax != 0) {  // 0072CBA1 jz 0x0072CBB5
        W32(c.eax, 0x7F5BA0u);  // 0072CBA3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72BF10u);  // 0072CBA9 mov dword ptr [eax+0x04], 0x72BF10
        W32(c.eax + 0x8u, c.esi);  // 0072CBB0 mov [eax+0x08], esi
        goto loc_0072CBB7;  // 0072CBB3 jmp 0x0072CBB7
    }
    c.eax = 0u;  // 0072CBB5 xor eax, eax
loc_0072CBB7:
    Push(c, 0x0u);  // 0072CBB7 push 0x00
    Push(c, c.eax);  // 0072CBB9 push eax
    Push(c, c.esi);  // 0072CBBA push esi
    Push(c, 0x0u);  // 0072CBBB push 0x00
    Push(c, 0x0u);  // 0072CBBD push 0x00
    Push(c, 0x0u);  // 0072CBBF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072CBC7);  // 0072CBC1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072CBC7 add esp, 0x18
    c.ecx = c.esp + 0x60u;  // 0072CBCA lea ecx, [esp+0x60]
    W8(c.esp + 0x148u, uint8_t(0x1u));  // 0072CBCE mov byte ptr [esp+0x148], 0x01
    CallAt(c, 0x0052B970, 0x0072CBDB);  // 0072CBD6 call 0x0052B970
    c.ecx = c.esp + 0x2Cu;  // 0072CBDB lea ecx, [esp+0x2C]
    W8(c.esp + 0x148u, uint8_t(0x0u));  // 0072CBDF mov byte ptr [esp+0x148], 0x00
    CallAt(c, 0x0011D640, 0x0072CBEC);  // 0072CBE7 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0072CBEC lea ecx, [esp+0x28]
    W32(c.esp + 0x148u, 0xFFFFFFFFu);  // 0072CBF0 mov dword ptr [esp+0x148], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072CC00);  // 0072CBFB call 0x0011D640
    c.ecx = R32(c.esp + 0x140u);  // 0072CC00 mov ecx, [esp+0x140]
    c.edi = Pop(c);  // 0072CC07 pop edi
    c.esi = Pop(c);  // 0072CC08 pop esi
    c.ebp = Pop(c);  // 0072CC09 pop ebp
    W32(c.fs_base, c.ecx);  // 0072CC0A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072CC11 pop ebx
    c.esp = c.esp + 0x13Cu;  // 0072CC12 add esp, 0x13C
    return Ret(c);  // 0072CC18 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D4B90) { decomp::BroLvl_mons1_EndOn_RandomFloatRange_script_origin(ctx); }
DECOMP_FUNC(006D5D30) { decomp::BroLvl_mons1_Event9PiperDie(ctx); }
DECOMP_FUNC(006D60A0) { decomp::BroLvl_mons1_Event9Lines(ctx); }
DECOMP_FUNC(006DBE80) { decomp::BroLvl_mons1_Event5TruckEscape(ctx); }
DECOMP_FUNC(006DC830) { decomp::BroLvl_mons1_EndOn_RandomFloatRange_script_origin_6DC830(ctx); }
DECOMP_FUNC(006E5360) { decomp::BroLvl_mons1_Event11HawkinsLetsGo(ctx); }
DECOMP_FUNC(006E5B70) { decomp::BroLvl_mons1_PlaneCrash(ctx); }
DECOMP_FUNC(006EC650) { decomp::BroLvl_mons1_EndOnString_ScrEnt_GetTargetname_objective_12_complete(ctx); }
DECOMP_FUNC(006EF210) { decomp::BroLvl_mons1_DroneAiAnim(ctx); }
DECOMP_FUNC(006F8260) { decomp::BroLvl_mons1_Event11AlleyTriggers(ctx); }
DECOMP_FUNC(006FB4B0) { decomp::BroLvl_mons1_Event5WaterMortars1(ctx); }
DECOMP_FUNC(006FBD90) { decomp::BroLvl_mons1_Event5MortarRunIntro(ctx); }
DECOMP_FUNC(006FF9C0) { decomp::BroLvl_mons1_EndOn_StringMap_Index_PROLOGUE_461120_tracer_flak_distant(ctx); }
DECOMP_FUNC(00702720) { decomp::BroLvl_mons1_DroneAiAnim_2(ctx); }
DECOMP_FUNC(00703EA0) { decomp::BroLvl_mons1_StartThreadFunctor1_ScrIface_Jump9E8_703EA0(ctx); }
DECOMP_FUNC(0070F030) { decomp::BroLvl_mons1_EndOn_ScrIface_Jump9E8_flak_reload(ctx); }
DECOMP_FUNC(00719FF0) { decomp::BroLvl_mons1_WaitDeathCrash(ctx); }
DECOMP_FUNC(0071DAB0) { decomp::BroLvl_mons1_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(00720B00) { decomp::BroLvl_mons1_ScrIface_Jump9E8_ScriptKeyTable_Find(ctx); }
DECOMP_FUNC(00724790) { decomp::BroLvl_mons1_DroneMountDone(ctx); }
DECOMP_FUNC(0072B220) { decomp::BroLvl_mons1_StartThread_ent_i_PROLOGUE_StartThreadFunctor1(ctx); }
DECOMP_FUNC(0072C90D) { decomp::BroLvl_mons1_Wait_QueueNotify_event6_mill_wave2(ctx); }
