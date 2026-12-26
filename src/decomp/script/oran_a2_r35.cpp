// script / ORAN mission section, agent 2 round 35: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_oran_EndOn_WaitTill (0046B2A0): calls the script interface's Scr_EndOn (2 times), Scr_WaitTill, the script interface's GScr_MissionFailed; in an SEH frame, its script strings released
void BroLvl_oran_EndOn_WaitTill(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0046B2A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0046B2A6 push 0xFFFFFFFF
    Push(c, 0x33F509u);  // 0046B2A8 push 0x33F509
    Push(c, c.eax);  // 0046B2AD push eax
    W32(c.fs_base, c.esp);  // 0046B2AE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0046B2B5 push esi
    c.esi = R32(c.esp + 0x14u);  // 0046B2B6 mov esi, [esp+0x14]
    Push(c, 0x4DD11434u);  // 0046B2BA push 0x4DD11434
    Push(c, c.esi);  // 0046B2BF push esi
    CallAt(c, R32(0x922188u), 0x0046B2C6);  // 0046B2C0 call [0x00922188]
    c.ecx = R32(c.esp + 0x20u);  // 0046B2C6 mov ecx, [esp+0x20]
    c.eax = R32(0x922EB4u);  // 0046B2CA mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 0046B2CF add esp, 0x08
    if (c.ecx == c.eax) goto loc_0046B2F3;  // 0046B2D4 jz 0x0046B2F3
    c.eax = R32(0x921D04u);  // 0046B2D6 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046B2DD jz 0x0046B2E4
        c.eax = c.eax + 0x4u;  // 0046B2DF add eax, 0x04
        goto loc_0046B2E6;  // 0046B2E2 jmp 0x0046B2E6
    }
    c.eax = 0u;  // 0046B2E4 xor eax, eax
loc_0046B2E6:
    c.eax = R32(c.eax);  // 0046B2E6 mov eax, [eax]
    Push(c, c.ecx);  // 0046B2E8 push ecx
    Push(c, c.eax);  // 0046B2E9 push eax
    CallAt(c, R32(0x922188u), 0x0046B2F0);  // 0046B2EA call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0046B2F0 add esp, 0x08
loc_0046B2F3:
    c.eax = 0xE2A210CFu;  // 0046B2F3 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0046B2F8 push eax
    Push(c, c.ecx);  // 0046B2F9 push ecx
    c.eax = c.esp;  // 0046B2FA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0046B2FC mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0046B300 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046B307);  // 0046B302 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046B307 add esp, 0x08
    Push(c, 0x7F90E8u);  // 0046B30A push 0x7F90E8
    c.ecx = c.esp + 0x18u;  // 0046B30F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0046B318);  // 0046B313 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0046B318 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0046B31C push eax
    W32(c.esp + 0x10u, 0x0u);  // 0046B31D mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922438u), 0x0046B32B);  // 0046B325 call [0x00922438]
    c.esp = c.esp + 0x4u;  // 0046B32B add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0046B32E lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0046B332 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046B33F);  // 0046B33A call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0046B33F mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0046B343 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046B34A pop esi
    c.esp = c.esp + 0xCu;  // 0046B34B add esp, 0x0C
    return Ret(c);  // 0046B34E ret
}

// BroLvl_oran_EndOn_Wait (0046BC90): calls the script interface's Scr_EndOn, Scr_Wait, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_WaitTill
void BroLvl_oran_EndOn_Wait(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921D04u);  // 0046BC90 mov eax, [0x00921D04]
    ua = c.eax;
    Push(c, c.esi);  // 0046BC97 push esi
    Push(c, c.edi);  // 0046BC98 push edi
    if (ua != 0) {  // 0046BC99 jz 0x0046BCA0
        c.eax = c.eax + 0x4u;  // 0046BC9B add eax, 0x04
        goto loc_0046BCA2;  // 0046BC9E jmp 0x0046BCA2
    }
    c.eax = 0u;  // 0046BCA0 xor eax, eax
loc_0046BCA2:
    c.eax = R32(c.eax);  // 0046BCA2 mov eax, [eax]
    Push(c, 0xA46596A2u);  // 0046BCA4 push 0xA46596A2
    Push(c, c.eax);  // 0046BCA9 push eax
    CallAt(c, R32(0x922188u), 0x0046BCB0);  // 0046BCAA call [0x00922188]
    c.eax = R32(0x921D04u);  // 0046BCB0 mov eax, [0x00921D04]
    Push(c, 0x41200000u);  // 0046BCB5 push 0x41200000
    W32(c.eax + 0x9CCu, 0x0u);  // 0046BCBA mov dword ptr [eax+0x9CC], 0x00
    CallAt(c, 0x0011E4F0, 0x0046BCC9);  // 0046BCC4 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0046BCC9 add esp, 0x0C
    c.esp = c.esp;  // 0046BCCC lea esp, [esp]
loc_0046BCD0:
    c.ecx = R32(0x8C6264u);  // 0046BCD0 mov ecx, [0x008C6264]
    c.edx = R32(0x8C6260u);  // 0046BCD6 mov edx, [0x008C6260]
    Push(c, c.ecx);  // 0046BCDC push ecx
    Push(c, c.edx);  // 0046BCDD push edx
    CallAt(c, R32(0x922238u), 0x0046BCE4);  // 0046BCDE call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0046BCE4 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0046BCE8 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x0046BCF0);  // 0046BCEB call 0x0011E4F0
    c.eax = R32(0x921D04u);  // 0046BCF0 mov eax, [0x00921D04]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x990u)));  // 0046BCF5 cvtsi2ss xmm0, [eax+0x990]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECA0u));  // 0046BCFD mulss xmm0, [0x0083ECA0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB20u));  // 0046BD05 addss xmm0, [0x0083EB20]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0046BD0D cvttss2si ecx, xmm0
    W32(c.eax + 0x9CCu, c.ecx);  // 0046BD11 mov [eax+0x9CC], ecx
    c.ecx = R32(0x921D04u);  // 0046BD17 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x9CCu);  // 0046BD1D mov eax, [ecx+0x9CC]
    c.edx = 0u;  // 0046BD23 xor edx, edx
    c.esp = c.esp + 0x4u;  // 0046BD25 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0046BD2A setnle dl
    if (c.edx == 0) goto loc_0046BCD0;  // 0046BD2F jz 0x0046BCD0
    c.edi = 0xC237AC9u;  // 0046BD31 mov edi, 0xC237AC9
    c.esi = c.eax;  // 0046BD36 mov esi, eax
    goto loc_0046BD40;  // 0046BD38 jmp 0x0046BD40
loc_0046BD3A:
    c.ecx = R32(0x921D04u);  // 0046BD3A mov ecx, [0x00921D04]
loc_0046BD40:
    if (c.ecx != 0) {  // 0046BD42 jz 0x0046BD49
        c.ecx = c.ecx + 0x4u;  // 0046BD44 add ecx, 0x04
        goto loc_0046BD4B;  // 0046BD47 jmp 0x0046BD4B
    }
    c.ecx = 0u;  // 0046BD49 xor ecx, ecx
loc_0046BD4B:
    c.edx = R32(c.ecx);  // 0046BD4B mov edx, [ecx]
    Push(c, c.edi);  // 0046BD4D push edi
    Push(c, c.ecx);  // 0046BD4E push ecx
    c.eax = c.esp;  // 0046BD4F mov eax, esp
    W32(c.eax, c.edx);  // 0046BD51 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0046BD58);  // 0046BD53 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046BD58 add esp, 0x08
    c.esi = c.esi - 1u;  // 0046BD5B dec esi
    if (c.esi != 0) goto loc_0046BD3A;  // 0046BD5C jnz 0x0046BD3A
    goto loc_0046BCD0;  // 0046BD5E jmp 0x0046BCD0
}

// BroLvl_oran_WaitTill_Wait (0046C6B0): calls Scr_WaitTill, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_WaitTill, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake
void BroLvl_oran_WaitTill_Wait(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 0046C6B0 sub esp, 0x18
    c.eax = 0x30D9D0u;  // 0046C6B3 mov eax, 0x30D9D0
    Push(c, c.eax);  // 0046C6B8 push eax
    Push(c, c.ecx);  // 0046C6B9 push ecx
    c.ecx = R32(0x921D04u);  // 0046C6BA mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x9BCu);  // 0046C6C0 mov edx, [ecx+0x9BC]
    c.eax = c.esp;  // 0046C6C6 mov eax, esp
    W32(c.eax, c.edx);  // 0046C6C8 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0046C6CF);  // 0046C6CA call 0x0011E570
    Push(c, 0x3E800000u);  // 0046C6CF push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0046C6D9);  // 0046C6D4 call 0x0011E4F0
    c.eax = R32(0x921D04u);  // 0046C6D9 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0046C6DE mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 0046C6E4 push ecx
    c.edx = c.esp + 0x1Cu;  // 0046C6E5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0046C6E9 push edx
    CallAt(c, R32(0x922B20u), 0x0046C6F0);  // 0046C6EA call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046C6F0 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0046C6F2 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0046C6F6 mov edx, [eax+0x04]
    Push(c, 0x44800000u);  // 0046C6F9 push 0x44800000
    c.ecx = c.esp + 0x18u;  // 0046C6FE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0046C702 push ecx
    W32(c.esp + 0x20u, c.edx);  // 0046C703 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0046C707 mov eax, [eax+0x08]
    Push(c, 0x3F400000u);  // 0046C70A push 0x3F400000
    Push(c, 0x3E99999Au);  // 0046C70F push 0x3E99999A
    W32(c.esp + 0x2Cu, c.eax);  // 0046C714 mov [esp+0x2C], eax
    CallAt(c, R32(0x922444u), 0x0046C71E);  // 0046C718 call [0x00922444]
    c.edx = R32(0x921D04u);  // 0046C71E mov edx, [0x00921D04]
    c.esp = c.esp + 0x24u;  // 0046C724 add esp, 0x24
    c.eax = 0x30D9D0u;  // 0046C727 mov eax, 0x30D9D0
    Push(c, c.eax);  // 0046C72C push eax
    Push(c, c.ecx);  // 0046C72D push ecx
    c.ecx = R32(c.edx + 0x9BCu);  // 0046C72E mov ecx, [edx+0x9BC]
    c.eax = c.esp;  // 0046C734 mov eax, esp
    W32(c.eax, c.ecx);  // 0046C736 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0046C73D);  // 0046C738 call 0x0011E570
    Push(c, 0x3E800000u);  // 0046C73D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0046C747);  // 0046C742 call 0x0011E4F0
    c.edx = R32(0x921D04u);  // 0046C747 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 0046C74D mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0046C753 push eax
    c.ecx = c.esp + 0x1Cu;  // 0046C754 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0046C758 push ecx
    CallAt(c, R32(0x922B20u), 0x0046C75F);  // 0046C759 call [0x00922B20]
    c.edx = R32(c.eax);  // 0046C75F mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 0046C761 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 0046C765 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 0046C768 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 0046C76C mov edx, [eax+0x08]
    Push(c, 0x44800000u);  // 0046C76F push 0x44800000
    c.eax = c.esp + 0x18u;  // 0046C774 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0046C778 push eax
    Push(c, 0x3F400000u);  // 0046C779 push 0x3F400000
    Push(c, 0x3E99999Au);  // 0046C77E push 0x3E99999A
    W32(c.esp + 0x2Cu, c.edx);  // 0046C783 mov [esp+0x2C], edx
    CallAt(c, R32(0x922444u), 0x0046C78D);  // 0046C787 call [0x00922444]
    c.esp = c.esp + 0x3Cu;  // 0046C78D add esp, 0x3C
    return Ret(c);  // 0046C790 ret
}

// BroLvl_oran_EndOn_GetCvarInt_g_player_maxhealth (0046D160): calls the script interface's Scr_EndOn, the script interface's GScr_GetCvarInt ("g_player_maxhealth"), the script interface's ScrEnt_GetHealth (2 times), the script interface's ScrEnt_SetHealth, Scr_Wait
void BroLvl_oran_EndOn_GetCvarInt_g_player_maxhealth(X86Context& c) {
    Push(c, c.ecx);  // 0046D160 push ecx
    Push(c, c.esi);  // 0046D161 push esi
    c.esi = R32(c.esp + 0xCu);  // 0046D162 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 0046D166 push edi
    Push(c, 0xDE8903AAu);  // 0046D167 push 0xDE8903AA
    Push(c, c.esi);  // 0046D16C push esi
    CallAt(c, R32(0x922188u), 0x0046D173);  // 0046D16D call [0x00922188]
    Push(c, 0x832FF8u);  // 0046D173 push 0x832FF8
    CallAt(c, R32(0x9222DCu), 0x0046D17E);  // 0046D178 call [0x009222DC]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0046D17E cvtsi2ss xmm0, eax
    c.eax = R32(c.esp + 0x20u);  // 0046D182 mov eax, [esp+0x20]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0046D186 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 0046D18C mov ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.eax);  // 0046D190 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0046D194 movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x1Cu, c.ecx);  // 0046D19A mov [esp+0x1C], ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 0046D19E mulss xmm0, [esp+0x1C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0046D1A4 movss [esp+0x1C], xmm0
    c.edi = R32(c.esp + 0x1Cu);  // 0046D1AA mov edi, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 0046D1AE add esp, 0x0C
    W32(c.esp + 0x10u, c.edi);  // 0046D1B1 mov [esp+0x10], edi
loc_0046D1B5:
    Push(c, c.esi);  // 0046D1B5 push esi
    CallAt(c, R32(0x922B90u), 0x0046D1BC);  // 0046D1B6 call [0x00922B90]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0046D1BC movss xmm1, dword ptr [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0046D1C2 add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0046D1C5 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0046D1CC jbe 0x0046D1D5
        c.eax = 0x1u;  // 0046D1CE mov eax, 0x01
        goto loc_0046D1D7;  // 0046D1D3 jmp 0x0046D1D7
    }
    c.eax = 0u;  // 0046D1D5 xor eax, eax
loc_0046D1D7:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0046D1D7 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0046D1E2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0046D1E6 jnp 0x0046D220
        W32(c.esp + 0x14u, c.edi);  // 0046D1E8 mov [esp+0x14], edi
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 0046D1EC movss xmm0, dword ptr [esp+0x14]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBF8u));  // 0046D1F2 mulss xmm0, [0x0083EBF8]
        Push(c, c.esi);  // 0046D1FA push esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0046D1FB movss [esp+0x0C], xmm0
        CallAt(c, R32(0x922B90u), 0x0046D207);  // 0046D201 call [0x00922B90]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0046D207 cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 0046D20B addss xmm0, [esp+0x0C]
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0046D211 cvttss2si edx, xmm0
        Push(c, c.edx);  // 0046D215 push edx
        Push(c, c.esi);  // 0046D216 push esi
        CallAt(c, R32(0x922B94u), 0x0046D21D);  // 0046D217 call [0x00922B94]
        c.esp = c.esp + 0xCu;  // 0046D21D add esp, 0x0C
    }
    Push(c, 0x3F800000u);  // 0046D220 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0046D22A);  // 0046D225 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0046D22A add esp, 0x04
    goto loc_0046D1B5;  // 0046D22D jmp 0x0046D1B5
}

// BroLvl_oran_Event2TowerLines (00480850): calls BroLvl_oran_FindVehicleByTargetname ("convoy0"), BroLvl_oran_Call_474FA0 ("ORA_E02L03_DEN_KnockKnock"), Scr_WaitTill, Scr_Wait, BroLvl_oran_Call ("ORA_E02L04_KEL_LeftTowerL"), BroLvl_oran_Call ("ORA_E02L07_DEN_WeGottaHit")
void BroLvl_oran_Event2TowerLines(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00480850 sub esp, 0x08
    Push(c, c.ecx);  // 00480853 push ecx
    c.ecx = c.esp;  // 00480854 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00480856 mov [esp+0x04], esp
    Push(c, 0x7FA4C4u);  // 0048085A push 0x7FA4C4
    CallAt(c, 0x0011EB50, 0x00480864);  // 0048085F call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00480864 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00480868 push eax
    CallAt(c, 0x0047CCC0, 0x0048086E);  // 00480869 call 0x0047CCC0
    c.esp = c.esp + 0x4u;  // 0048086E add esp, 0x04
    c.ecx = c.esp;  // 00480871 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00480873 mov [esp+0x08], esp
    Push(c, 0x7FA588u);  // 00480877 push 0x7FA588
    CallAt(c, 0x0011EB50, 0x00480881);  // 0048087C call 0x0011EB50
    Push(c, c.ecx);  // 00480881 push ecx
    c.ecx = R32(0x921D04u);  // 00480882 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x948u);  // 00480888 mov edx, [ecx+0x948]
    c.eax = c.esp;  // 0048088E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00480890 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00480894 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x0048089B);  // 00480896 call 0x00474FA0
    c.esp = c.esp + 0x8u;  // 0048089B add esp, 0x08
    c.eax = 0x286726F0u;  // 0048089E mov eax, 0x286726F0
    Push(c, c.eax);  // 004808A3 push eax
    Push(c, c.ecx);  // 004808A4 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 004808A5 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 004808A9 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004808AB mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004808AF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004808B6);  // 004808B1 call 0x0011E570
    Push(c, 0x3F800000u);  // 004808B6 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004808C0);  // 004808BB call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004808C0 add esp, 0x08
    c.ecx = c.esp;  // 004808C3 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004808C5 mov [esp+0x08], esp
    Push(c, 0x7FA56Cu);  // 004808C9 push 0x7FA56C
    CallAt(c, 0x0011EB50, 0x004808D3);  // 004808CE call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004808D3 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 004808D9 push ecx
    c.ecx = R32(c.edx + 0x84Cu);  // 004808DA mov ecx, [edx+0x84C]
    c.eax = c.esp;  // 004808E0 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004808E2 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004808E6 mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x004808ED);  // 004808E8 call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 004808ED add esp, 0x04
    c.ecx = c.esp;  // 004808F0 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004808F2 mov [esp+0x08], esp
    Push(c, 0x7FA550u);  // 004808F6 push 0x7FA550
    CallAt(c, 0x0011EB50, 0x00480900);  // 004808FB call 0x0011EB50
    c.edx = R32(0x921D04u);  // 00480900 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 00480906 push ecx
    c.ecx = R32(c.edx + 0x948u);  // 00480907 mov ecx, [edx+0x948]
    c.eax = c.esp;  // 0048090D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0048090F mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00480913 mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x0048091A);  // 00480915 call 0x00470FE0
    c.esp = c.esp + 0x10u;  // 0048091A add esp, 0x10
    return Ret(c);  // 0048091D ret
}

// BroLvl_oran_FindAndCall47CDE0_NamedEntCall922880_event3_convoy_tohanger (00484B70): calls BroLvl_oran_FindAndCall47CDE0 ("event3_convoy_tohanger_", "convoy"), BroLvl_oran_NamedEntCall922880 ("convoy"), BroLvl_oran_Call47D070 ("convoy"), Scr_Wait; in an SEH frame, its script strings released
void BroLvl_oran_FindAndCall47CDE0_NamedEntCall922880_event3_convoy_tohanger(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00484B70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00484B76 push 0xFFFFFFFF
    Push(c, 0x340F90u);  // 00484B78 push 0x340F90
    Push(c, c.eax);  // 00484B7D push eax
    W32(c.fs_base, c.esp);  // 00484B7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00484B85 sub esp, 0x08
    Push(c, c.esi);  // 00484B88 push esi
    c.esi = 0x2u;  // 00484B89 mov esi, 0x02
    c.edi = c.edi;  // 00484B8E mov edi, edi
loc_00484B90:
    Push(c, c.ecx);  // 00484B90 push ecx
    c.eax = c.esp;  // 00484B91 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00484B93 mov [esp+0x08], esp
    Push(c, c.esi);  // 00484B97 push esi
    Push(c, 0x7FAA24u);  // 00484B98 push 0x7FAA24
    Push(c, c.eax);  // 00484B9D push eax
    CallAt(c, 0x0011A7D0, 0x00484BA3);  // 00484B9E call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 00484BA3 add esp, 0x08
    c.ecx = c.esp;  // 00484BA6 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00484BA8 mov [esp+0x10], esp
    Push(c, c.esi);  // 00484BAC push esi
    Push(c, 0x7FAA1Cu);  // 00484BAD push 0x7FAA1C
    Push(c, c.ecx);  // 00484BB2 push ecx
    W32(c.esp + 0x28u, 0x0u);  // 00484BB3 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011A7D0, 0x00484BC0);  // 00484BBB call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 00484BC0 add esp, 0x0C
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00484BC3 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x00481F50, 0x00484BD0);  // 00484BCB call 0x00481F50
    c.esp = c.esp + 0x4u;  // 00484BD0 add esp, 0x04
    c.edx = c.esp;  // 00484BD3 mov edx, esp
    W32(c.esp + 0xCu, c.esp);  // 00484BD5 mov [esp+0x0C], esp
    Push(c, c.esi);  // 00484BD9 push esi
    Push(c, 0x7FAA1Cu);  // 00484BDA push 0x7FAA1C
    Push(c, c.edx);  // 00484BDF push edx
    CallAt(c, 0x0011A7D0, 0x00484BE5);  // 00484BE0 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 00484BE5 add esp, 0x0C
    CallAt(c, 0x0047CF60, 0x00484BED);  // 00484BE8 call 0x0047CF60
    c.eax = c.esp;  // 00484BED mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00484BEF mov [esp+0x0C], esp
    Push(c, c.esi);  // 00484BF3 push esi
    Push(c, 0x7FAA1Cu);  // 00484BF4 push 0x7FAA1C
    Push(c, c.eax);  // 00484BF9 push eax
    CallAt(c, 0x0011A7D0, 0x00484BFF);  // 00484BFA call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 00484BFF add esp, 0x0C
    CallAt(c, 0x00482070, 0x00484C07);  // 00484C02 call 0x00482070
    Push(c, 0x40400000u);  // 00484C07 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00484C11);  // 00484C0C call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00484C11 add esp, 0x08
    c.esi = c.esi + 1u;  // 00484C14 inc esi
    if (int32_t(c.esi) <= int32_t(0x3u)) goto loc_00484B90;  // 00484C18 jle 0x00484B90
    c.ecx = R32(c.esp + 0xCu);  // 00484C1E mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00484C22 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00484C29 pop esi
    c.esp = c.esp + 0x14u;  // 00484C2A add esp, 0x14
    return Ret(c);  // 00484C2D ret
}

// BroLvl_oran_Ent_SetSightFlags_SoldierOpenDoor (004937D0): calls the script interface's Ent_SetSightFlags, BroLvl_oran_SoldierOpenDoor, the script interface's Scr_QueueNotify, the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's Ent_SetSightFlags, the script interface's Scr_QueueNotify (notify hashes 0x13C3D9F5, 0xDDC3C0C6)
void BroLvl_oran_Ent_SetSightFlags_SoldierOpenDoor(X86Context& c) {
    Push(c, c.esi);  // 004937D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004937D1 mov esi, [esp+0x08]
    Push(c, 0x1u);  // 004937D5 push 0x01
    Push(c, 0x1u);  // 004937D7 push 0x01
    Push(c, 0x1u);  // 004937D9 push 0x01
    Push(c, c.esi);  // 004937DB push esi
    CallAt(c, R32(0x9223A0u), 0x004937E2);  // 004937DC call [0x009223A0]
    c.eax = R32(0x922EB4u);  // 004937E2 mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x2Cu);  // 004937E7 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 004937EB mov edx, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 004937EF add esp, 0x10
    Push(c, c.eax);  // 004937F2 push eax
    Push(c, c.ecx);  // 004937F3 push ecx
    Push(c, c.ecx);  // 004937F4 push ecx
    c.eax = c.esp;  // 004937F5 mov eax, esp
    W32(c.eax, c.edx);  // 004937F7 mov [eax], edx
    c.eax = R32(c.esp + 0x20u);  // 004937F9 mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x18u);  // 004937FD mov edx, [esp+0x18]
    Push(c, c.eax);  // 00493801 push eax
    Push(c, c.ecx);  // 00493802 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00493803 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 00493807 mov eax, esp
    Push(c, c.edx);  // 00493809 push edx
    W32(c.eax, c.ecx);  // 0049380A mov [eax], ecx
    Push(c, c.ecx);  // 0049380C push ecx
    c.eax = c.esp;  // 0049380D mov eax, esp
    W32(c.eax, c.esi);  // 0049380F mov [eax], esi
    CallAt(c, 0x004906C0, 0x00493816);  // 00493811 call 0x004906C0
    Push(c, 0x13C3D9F5u);  // 00493816 push 0x13C3D9F5
    Push(c, c.esi);  // 0049381B push esi
    CallAt(c, R32(0x9221A4u), 0x00493822);  // 0049381C call [0x009221A4]
    c.eax = c.esp + 0x44u;  // 00493822 lea eax, [esp+0x44]
    Push(c, c.eax);  // 00493826 push eax
    Push(c, c.esi);  // 00493827 push esi
    CallAt(c, R32(0x922688u), 0x0049382E);  // 00493828 call [0x00922688]
    c.esp = c.esp + 0x2Cu;  // 0049382E add esp, 0x2C
    c.eax = 0x32304Cu;  // 00493831 mov eax, 0x32304C
    Push(c, c.eax);  // 00493836 push eax
    Push(c, c.ecx);  // 00493837 push ecx
    c.eax = c.esp;  // 00493838 mov eax, esp
    W32(c.eax, c.esi);  // 0049383A mov [eax], esi
    CallAt(c, 0x0011E570, 0x00493841);  // 0049383C call 0x0011E570
    Push(c, 0x0u);  // 00493841 push 0x00
    Push(c, 0x0u);  // 00493843 push 0x00
    Push(c, 0x0u);  // 00493845 push 0x00
    Push(c, c.esi);  // 00493847 push esi
    CallAt(c, R32(0x9223A0u), 0x0049384E);  // 00493848 call [0x009223A0]
    Push(c, 0xDDC3C0C6u);  // 0049384E push 0xDDC3C0C6
    Push(c, c.esi);  // 00493853 push esi
    CallAt(c, R32(0x9221A4u), 0x0049385A);  // 00493854 call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0049385A add esp, 0x20
    c.esi = Pop(c);  // 0049385D pop esi
    return Ret(c);  // 0049385E ret
}

// BroLvl_oran_AttachVehicleDrones_4A5DF0 (004A5DF0): calls BroLvl_oran_AttachVehicleDrones; in an SEH frame, its script strings released
void BroLvl_oran_AttachVehicleDrones_4A5DF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004A5DF0 push 0xFFFFFFFF
    Push(c, 0x342757u);  // 004A5DF2 push 0x342757
    c.eax = R32(c.fs_base);  // 004A5DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A5DFD push eax
    W32(c.fs_base, c.esp);  // 004A5DFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004A5E05 sub esp, 0x10
    LoadSS(c, 0, R32(0x922EB8u));  // 004A5E08 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp - 0xCu;  // 004A5E10 sub esp, 0x0C
    c.eax = c.esp;  // 004A5E13 mov eax, esp
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004A5E15 movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 004A5E1B mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 004A5E1F mov [eax], ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004A5E21 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 004A5E27 mov edx, [esp+0x14]
    W32(c.eax + 0x4u, c.edx);  // 004A5E2B mov [eax+0x04], edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004A5E2E movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 004A5E34 mov ecx, [esp+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 004A5E38 mov [eax+0x08], ecx
    c.esp = c.esp - 0xCu;  // 004A5E3B sub esp, 0x0C
    c.edx = c.esp;  // 004A5E3E mov edx, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004A5E40 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 004A5E46 mov eax, [esp+0x1C]
    W32(c.edx, c.eax);  // 004A5E4A mov [edx], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004A5E4C movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 004A5E52 mov ecx, [esp+0x20]
    W32(c.edx + 0x4u, c.ecx);  // 004A5E56 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 004A5E59 mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 004A5E5F push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004A5E60 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 004A5E66 mov eax, [esp+0x28]
    Push(c, c.ecx);  // 004A5E6A push ecx
    W32(c.edx + 0x8u, c.eax);  // 004A5E6B mov [edx+0x08], eax
    c.edx = c.esp + 0x4Cu;  // 004A5E6E lea edx, [esp+0x4C]
    c.ecx = c.esp;  // 004A5E72 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A5E74 mov [esp+0x20], esp
    Push(c, c.edx);  // 004A5E78 push edx
    W32(c.esp + 0x3Cu, 0x0u);  // 004A5E79 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D5E0, 0x004A5E86);  // 004A5E81 call 0x0011D5E0
    c.eax = R32(c.esp + 0x48u);  // 004A5E86 mov eax, [esp+0x48]
    c.edx = R32(c.esp + 0x40u);  // 004A5E8A mov edx, [esp+0x40]
    Push(c, c.eax);  // 004A5E8E push eax
    Push(c, c.ecx);  // 004A5E8F push ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 004A5E90 mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 004A5E94 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 004A5E96 mov [esp+0x50], esp
    Push(c, c.ecx);  // 004A5E9A push ecx
    W32(c.eax, c.ecx);  // 004A5E9B mov [eax], ecx
    c.eax = c.esp;  // 004A5E9D mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 004A5E9F mov [esp+0x54], esp
    W32(c.eax, c.edx);  // 004A5EA3 mov [eax], edx
    CallAt(c, 0x004A25D0, 0x004A5EAA);  // 004A5EA5 call 0x004A25D0
    c.esp = c.esp + 0x2Cu;  // 004A5EAA add esp, 0x2C
    c.ecx = c.esp + 0x2Cu;  // 004A5EAD lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004A5EB1 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004A5EBE);  // 004A5EB9 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 004A5EBE mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004A5EC2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004A5EC9 add esp, 0x1C
    return Ret(c);  // 004A5ECC ret
}

// BroLvl_oran_AttachVehicleDrones (004A5FB0): calls BroLvl_oran_AttachVehicleDrones; in an SEH frame, its script strings released
void BroLvl_oran_AttachVehicleDrones(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004A5FB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004A5FB6 push 0xFFFFFFFF
    Push(c, 0x34277Bu);  // 004A5FB8 push 0x34277B
    Push(c, c.eax);  // 004A5FBD push eax
    W32(c.fs_base, c.esp);  // 004A5FBE mov fs:[0x00000000], esp
    c.ecx = R32(c.esp + 0x2Cu);  // 004A5FC5 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 004A5FC9 mov edx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 004A5FCD sub esp, 0x0C
    c.eax = c.esp;  // 004A5FD0 mov eax, esp
    W32(c.eax, c.ecx);  // 004A5FD2 mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 004A5FD4 mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 004A5FD8 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004A5FDB mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x2Cu);  // 004A5FDE mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 004A5FE2 mov ecx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 004A5FE6 sub esp, 0x0C
    c.edx = c.esp;  // 004A5FE9 mov edx, esp
    W32(c.edx, c.eax);  // 004A5FEB mov [edx], eax
    c.eax = R32(c.esp + 0x40u);  // 004A5FED mov eax, [esp+0x40]
    W32(c.edx + 0x4u, c.ecx);  // 004A5FF1 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 004A5FF4 mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 004A5FFA push ecx
    Push(c, c.ecx);  // 004A5FFB push ecx
    W32(c.edx + 0x8u, c.eax);  // 004A5FFC mov [edx+0x08], eax
    c.edx = c.esp + 0x3Cu;  // 004A5FFF lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 004A6003 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004A6005 mov [esp+0x4C], esp
    Push(c, c.edx);  // 004A6009 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 004A600A mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x004A6017);  // 004A6012 call 0x0011D5E0
    c.eax = R32(c.esp + 0x38u);  // 004A6017 mov eax, [esp+0x38]
    c.edx = R32(c.esp + 0x30u);  // 004A601B mov edx, [esp+0x30]
    Push(c, c.eax);  // 004A601F push eax
    Push(c, c.ecx);  // 004A6020 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 004A6021 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 004A6025 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004A6027 mov [esp+0x40], esp
    Push(c, c.ecx);  // 004A602B push ecx
    W32(c.eax, c.ecx);  // 004A602C mov [eax], ecx
    c.eax = c.esp;  // 004A602E mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 004A6030 mov [esp+0x44], esp
    W32(c.eax, c.edx);  // 004A6034 mov [eax], edx
    CallAt(c, 0x004A25D0, 0x004A603B);  // 004A6036 call 0x004A25D0
    c.esp = c.esp + 0x2Cu;  // 004A603B add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 004A603E lea ecx, [esp+0x1C]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 004A6042 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004A604F);  // 004A604A call 0x0011D640
    c.ecx = R32(c.esp);  // 004A604F mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 004A6052 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 004A6059 add esp, 0x0C
    return Ret(c);  // 004A605C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0046B2A0) { decomp::BroLvl_oran_EndOn_WaitTill(ctx); }
DECOMP_FUNC(0046BC90) { decomp::BroLvl_oran_EndOn_Wait(ctx); }
DECOMP_FUNC(0046C6B0) { decomp::BroLvl_oran_WaitTill_Wait(ctx); }
DECOMP_FUNC(0046D160) { decomp::BroLvl_oran_EndOn_GetCvarInt_g_player_maxhealth(ctx); }
DECOMP_FUNC(00480850) { decomp::BroLvl_oran_Event2TowerLines(ctx); }
DECOMP_FUNC(00484B70) { decomp::BroLvl_oran_FindAndCall47CDE0_NamedEntCall922880_event3_convoy_tohanger(ctx); }
DECOMP_FUNC(004937D0) { decomp::BroLvl_oran_Ent_SetSightFlags_SoldierOpenDoor(ctx); }
DECOMP_FUNC(004A5DF0) { decomp::BroLvl_oran_AttachVehicleDrones_4A5DF0(ctx); }
DECOMP_FUNC(004A5FB0) { decomp::BroLvl_oran_AttachVehicleDrones(ctx); }
