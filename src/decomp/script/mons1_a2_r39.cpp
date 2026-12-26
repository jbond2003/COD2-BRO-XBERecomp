// script / MONS1 mission section, agent 2 round 39: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_mons1_EndOn_Client_GetVelocity (006D3860): calls the script interface's Scr_EndOn, the script interface's Client_GetVelocity, the script interface's Player_Call24EBF0, Scr_WaitFrames, the script interface's Client_GetVelocity, the script interface's ScrEnt_GetAngles (4 times), the script interface's Player_Call24EBF0, Scr_WaitFrames
void BroLvl_mons1_EndOn_Client_GetVelocity(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x7Cu;  // 006D3860 sub esp, 0x7C
    c.eax = R32(0x921FDCu);  // 006D3863 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x7F8u);  // 006D3868 mov eax, [eax+0x7F8]
    Push(c, c.esi);  // 006D386E push esi
    Push(c, 0xD439C2A1u);  // 006D386F push 0xD439C2A1
    Push(c, c.eax);  // 006D3874 push eax
    CallAt(c, R32(0x922188u), 0x006D387B);  // 006D3875 call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 006D387B movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(0x921FDCu);  // 006D3883 mov ecx, [0x00921FDC]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006D3889 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006D388F movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006D3895 movss [esp+0x18], xmm0
    c.eax = R32(c.ecx + 0x7F8u);  // 006D389B mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 006D38A1 push eax
    c.edx = c.esp + 0x44u;  // 006D38A2 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006D38A6 push edx
    CallAt(c, R32(0x922800u), 0x006D38AD);  // 006D38A7 call [0x00922800]
    c.esi = R32(c.eax);  // 006D38AD mov esi, [eax]
    c.xmm[2] = X86Xmm{};  // 006D38AF xorps xmm2, xmm2
    W32(c.esp + 0x18u, c.esi);  // 006D38B2 mov [esp+0x18], esi
    c.edx = R32(c.eax + 0x4u);  // 006D38B6 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 006D38B9 mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 006D38BD movss xmm1, dword ptr [esp+0x1C]
    c.ecx = R32(c.eax + 0x8u);  // 006D38C3 mov ecx, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 006D38C6 add esp, 0x10
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 006D38CC jbe 0x006D3905
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EB60u));  // 006D38CE addss xmm1, [0x0083EB60]
        c.xmm[0] = c.xmm[2];  // 006D38D6 movaps xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 006D38D9 subss xmm0, xmm1
        LoadSS(c, 1, R32(0x83F094u));  // 006D38DD movss xmm1, dword ptr [0x0083F094]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006D38E5 movss [esp+0x04], xmm0
        c.eax = R32(c.esp + 0x4u);  // 006D38EB mov eax, [esp+0x04]
        W32(c.esp + 0x4u, c.eax);  // 006D38EF mov [esp+0x04], eax
        LoadSS(c, 3, R32(c.esp + 0x4u));  // 006D38F3 movss xmm3, dword ptr [esp+0x04]
        if (!(c.xmm[3].f[0] > c.xmm[1].f[0])) goto loc_006D3935;  // 006D38FC jbe 0x006D3935
        c.eax = 0x1u;  // 006D38FE mov eax, 0x01
        goto loc_006D3937;  // 006D3903 jmp 0x006D3937
    }
    LoadSS(c, 0, R32(0x83EB60u));  // 006D3905 movss xmm0, dword ptr [0x0083EB60]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 006D390D subss xmm0, xmm1
    LoadSS(c, 1, R32(0x83ECE8u));  // 006D3911 movss xmm1, dword ptr [0x0083ECE8]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006D3919 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 006D391F mov eax, [esp+0x04]
    W32(c.esp + 0x4u, c.eax);  // 006D3923 mov [esp+0x04], eax
    if (!(c.xmm[1].f[0] > F(c.esp + 0x4u))) goto loc_006D3935;  // 006D392C jbe 0x006D3935
    c.eax = 0x1u;  // 006D392E mov eax, 0x01
    goto loc_006D3937;  // 006D3933 jmp 0x006D3937
loc_006D3935:
    c.eax = 0u;  // 006D3935 xor eax, eax
loc_006D3937:
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 006D3937 cvtsi2ss xmm3, eax
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[2].f[0]));  // 006D393E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006D3942 jnp 0x006D3947
        c.xmm[0] = c.xmm[1];  // 006D3944 movaps xmm0, xmm1
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F0CCu));  // 006D3947 mulss xmm0, [0x0083F0CC]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006D394F movss [esp+0x04], xmm0
    c.eax = c.esi;  // 006D3955 mov eax, esi
    c.esi = R32(c.esp + 0x4u);  // 006D3957 mov esi, [esp+0x04]
    W32(c.esp + 0x4u, c.esi);  // 006D395B mov [esp+0x04], esi
    c.esi = 0x1Eu;  // 006D395F mov esi, 0x1E
    goto loc_006D3980;  // 006D3964 jmp 0x006D3980
loc_006D3966:
    c.ecx = R32(0x921FF8u);  // 006D3966 mov ecx, [0x00921FF8]
    c.edx = R32(0x921FF4u);  // 006D396C mov edx, [0x00921FF4]
    c.eax = R32(0x921FF0u);  // 006D3972 mov eax, [0x00921FF0]
    goto loc_006D3980;  // 006D3977 jmp 0x006D3980
loc_006D3980:
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 006D3980 movss xmm0, dword ptr [esp+0x04]
    W32(c.esp + 0xCu, c.edx);  // 006D3986 mov [esp+0x0C], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 006D398A addss xmm0, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006D3990 movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 006D3996 mov edx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 006D399A mov [esp+0x08], eax
    W32(c.esp + 0x10u, c.ecx);  // 006D399E mov [esp+0x10], ecx
    W32(0x921FF0u, c.eax);  // 006D39A2 mov [0x00921FF0], eax
    W32(0x921FF8u, c.ecx);  // 006D39A7 mov [0x00921FF8], ecx
    c.ecx = R32(0x921FDCu);  // 006D39AD mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x8u;  // 006D39B3 lea eax, [esp+0x08]
    W32(0x921FF4u, c.edx);  // 006D39B7 mov [0x00921FF4], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 006D39BD mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 006D39C3 push eax
    Push(c, c.edx);  // 006D39C4 push edx
    CallAt(c, R32(0x9227FCu), 0x006D39CB);  // 006D39C5 call [0x009227FC]
    Push(c, 0x0u);  // 006D39CB push 0x00
    CallAt(c, 0x0011E540, 0x006D39D2);  // 006D39CD call 0x0011E540
    c.esp = c.esp + 0xCu;  // 006D39D2 add esp, 0x0C
    c.esi = c.esi - 1u;  // 006D39D5 dec esi
    if (c.esi != 0) goto loc_006D3966;  // 006D39D6 jnz 0x006D3966
    goto loc_006D39E0;  // 006D39D8 jmp 0x006D39E0
loc_006D39E0:
    c.eax = R32(0x921FDCu);  // 006D39E0 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x7F8u);  // 006D39E5 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 006D39EB push eax
    c.ecx = c.esp + 0x48u;  // 006D39EC lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006D39F0 push ecx
    CallAt(c, R32(0x922800u), 0x006D39F7);  // 006D39F1 call [0x00922800]
    c.edx = R32(c.eax);  // 006D39F7 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 006D39F9 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 006D39FD mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 006D3A00 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 006D3A04 mov edx, [eax+0x08]
    c.eax = R32(0x921FDCu);  // 006D3A07 mov eax, [0x00921FDC]
    W32(c.esp + 0x18u, c.edx);  // 006D3A0C mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x7F8u);  // 006D3A10 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 006D3A16 push ecx
    c.edx = c.esp + 0x5Cu;  // 006D3A17 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006D3A1B push edx
    CallAt(c, R32(0x922BA0u), 0x006D3A22);  // 006D3A1C call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 006D3A22 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 006D3A25 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 006D3A27 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.edx);  // 006D3A2A mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006D3A2E movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x10u;  // 006D3A34 add esp, 0x10
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esp + 0x14u, c.ecx);  // 006D3A3E mov [esp+0x14], ecx
    W32(c.esp + 0x1Cu, c.eax);  // 006D3A42 mov [esp+0x1C], eax
    if (fa > fb) {  // 006D3A46 jbe 0x006D3A86
        c.ecx = R32(0x921FDCu);  // 006D3A48 mov ecx, [0x00921FDC]
        c.edx = R32(c.ecx + 0x7F8u);  // 006D3A4E mov edx, [ecx+0x7F8]
        Push(c, c.edx);  // 006D3A54 push edx
        c.eax = c.esp + 0x60u;  // 006D3A55 lea eax, [esp+0x60]
        Push(c, c.eax);  // 006D3A59 push eax
        CallAt(c, R32(0x922BA0u), 0x006D3A60);  // 006D3A5A call [0x00922BA0]
        c.edx = R32(c.eax + 0x4u);  // 006D3A60 mov edx, [eax+0x04]
        c.ecx = R32(c.eax);  // 006D3A63 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 006D3A65 mov eax, [eax+0x08]
        LoadSS(c, 0, R32(0x83EDCCu));  // 006D3A68 movss xmm0, dword ptr [0x0083EDCC]
        c.esp = c.esp + 0x8u;  // 006D3A70 add esp, 0x08
        W32(c.esp + 0x24u, c.edx);  // 006D3A73 mov [esp+0x24], edx
        fa = c.xmm[0].f[0]; fb = F(c.esp + 0x24u);
        W32(c.esp + 0x20u, c.ecx);  // 006D3A7C mov [esp+0x20], ecx
        W32(c.esp + 0x28u, c.eax);  // 006D3A80 mov [esp+0x28], eax
        if (fa > fb) goto loc_006D3B01;  // 006D3A84 jnbe 0x006D3B01
    }
    c.ecx = R32(0x921FDCu);  // 006D3A86 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x7F8u);  // 006D3A8C mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 006D3A92 push edx
    c.eax = c.esp + 0x6Cu;  // 006D3A93 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 006D3A97 push eax
    CallAt(c, R32(0x922BA0u), 0x006D3A9E);  // 006D3A98 call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 006D3A9E mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 006D3AA1 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 006D3AA3 mov eax, [eax+0x08]
    c.xmm[0] = X86Xmm{};  // 006D3AA6 xorps xmm0, xmm0
    c.esp = c.esp + 0x8u;  // 006D3AA9 add esp, 0x08
    W32(c.esp + 0x30u, c.edx);  // 006D3AAC mov [esp+0x30], edx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x30u);
    W32(c.esp + 0x2Cu, c.ecx);  // 006D3AB5 mov [esp+0x2C], ecx
    W32(c.esp + 0x34u, c.eax);  // 006D3AB9 mov [esp+0x34], eax
    if (!(fa > fb)) goto loc_006D3B22;  // 006D3ABD jbe 0x006D3B22
    c.ecx = R32(0x921FDCu);  // 006D3ABF mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x7F8u);  // 006D3AC5 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 006D3ACB push edx
    c.eax = c.esp + 0x78u;  // 006D3ACC lea eax, [esp+0x78]
    Push(c, c.eax);  // 006D3AD0 push eax
    CallAt(c, R32(0x922BA0u), 0x006D3AD7);  // 006D3AD1 call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 006D3AD7 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 006D3ADA mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 006D3ADC mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x808750u));  // 006D3ADF movss xmm0, dword ptr [0x00808750]
    W32(c.esp + 0x44u, c.edx);  // 006D3AE7 mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 006D3AEB movss xmm1, dword ptr [esp+0x44]
    c.esp = c.esp + 0x8u;  // 006D3AF1 add esp, 0x08
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x38u, c.ecx);  // 006D3AF7 mov [esp+0x38], ecx
    W32(c.esp + 0x40u, c.eax);  // 006D3AFB mov [esp+0x40], eax
    if (!(fa > fb)) goto loc_006D3B22;  // 006D3AFF jbe 0x006D3B22
loc_006D3B01:
    c.edx = R32(0x921FDCu);  // 006D3B01 mov edx, [0x00921FDC]
    c.ecx = c.esp + 0x8u;  // 006D3B07 lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006D3B0B movss [esp+0x0C], xmm0
    c.eax = R32(c.edx + 0x7F8u);  // 006D3B11 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 006D3B17 push ecx
    Push(c, c.eax);  // 006D3B18 push eax
    CallAt(c, R32(0x9227FCu), 0x006D3B1F);  // 006D3B19 call [0x009227FC]
    c.esp = c.esp + 0x8u;  // 006D3B1F add esp, 0x08
loc_006D3B22:
    Push(c, 0x0u);  // 006D3B22 push 0x00
    CallAt(c, 0x0011E540, 0x006D3B29);  // 006D3B24 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006D3B29 add esp, 0x04
    goto loc_006D39E0;  // 006D3B2C jmp 0x006D39E0
}

// BroLvl_mons1_EndOn_GetEntArray_event4_mortarWall_failsafe (006DBA90): calls the script interface's Scr_EndOn (2 times), the script interface's GScr_GetEntArray ("event4_mortarWall_failsafe"), Scr_WaitTill, the script interface's GScr_GetCvarInt ("g_player_maxhealth"), the script interface's Scr_RandomFloatRange (2 times), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn ("script_origin"), Mission_Call15C390Then16FA40, the script interface's ScrEnt_GetOrigin, the script interface's GScr_DoDamage, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_mons1_EndOn_GetEntArray_event4_mortarWall_failsafe(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006DBA90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006DBA96 push 0xFFFFFFFF
    Push(c, 0x35FF1Cu);  // 006DBA98 push 0x35FF1C
    Push(c, c.eax);  // 006DBA9D push eax
    c.eax = R32(c.esp + 0x10u);  // 006DBA9E mov eax, [esp+0x10]
    W32(c.fs_base, c.esp);  // 006DBAA2 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 006DBAA9 sub esp, 0x40
    Push(c, c.esi);  // 006DBAAC push esi
    Push(c, c.edi);  // 006DBAAD push edi
    Push(c, 0x6730AE8u);  // 006DBAAE push 0x6730AE8
    Push(c, c.eax);  // 006DBAB3 push eax
    CallAt(c, R32(0x922188u), 0x006DBABA);  // 006DBAB4 call [0x00922188]
    c.eax = R32(0x921FDCu);  // 006DBABA mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006DBABF add esp, 0x08
    if (c.eax != 0) {  // 006DBAC4 jz 0x006DBACB
        c.eax = c.eax + 0x4u;  // 006DBAC6 add eax, 0x04
        goto loc_006DBACD;  // 006DBAC9 jmp 0x006DBACD
    }
    c.eax = 0u;  // 006DBACB xor eax, eax
loc_006DBACD:
    c.eax = R32(c.eax);  // 006DBACD mov eax, [eax]
    Push(c, 0x4B203259u);  // 006DBACF push 0x4B203259
    Push(c, c.eax);  // 006DBAD4 push eax
    CallAt(c, R32(0x922188u), 0x006DBADB);  // 006DBAD5 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006DBADB add esp, 0x08
    Push(c, 0x81A4ACu);  // 006DBADE push 0x81A4AC
    c.ecx = c.esp + 0x5Cu;  // 006DBAE3 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x006DBAEC);  // 006DBAE7 call 0x0011EB50
    Push(c, 0x0u);  // 006DBAEC push 0x00
    Push(c, 0x0u);  // 006DBAEE push 0x00
    Push(c, 0x0u);  // 006DBAF0 push 0x00
    c.ecx = c.esp + 0x64u;  // 006DBAF2 lea ecx, [esp+0x64]
    Push(c, 0xD786B4Cu);  // 006DBAF6 push 0xD786B4C
    Push(c, c.ecx);  // 006DBAFB push ecx
    W32(c.esp + 0x64u, 0x0u);  // 006DBAFC mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x006DBB0A);  // 006DBB04 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006DBB0A add esp, 0x14
    c.ecx = c.esp + 0x58u;  // 006DBB0D lea ecx, [esp+0x58]
    c.esi = c.eax;  // 006DBB11 mov esi, eax
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006DBB13 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DBB20);  // 006DBB1B call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006DBB20 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006DBB25 push eax
    Push(c, c.ecx);  // 006DBB26 push ecx
    c.eax = c.esp;  // 006DBB27 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 006DBB29 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 006DBB2D mov [eax], esi
    CallAt(c, 0x0011E570, 0x006DBB34);  // 006DBB2F call 0x0011E570
    LoadSS(c, 0, R32(0x922EB8u));  // 006DBB34 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x832FF8u);  // 006DBB3C push 0x832FF8
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006DBB41 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006DBB47 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006DBB4D movss [esp+0x20], xmm0
    CallAt(c, R32(0x9222DCu), 0x006DBB59);  // 006DBB53 call [0x009222DC]
    c.edi = c.eax;  // 006DBB59 mov edi, eax
    c.eax = R32(0x922EC0u);  // 006DBB5B mov eax, [0x00922EC0]
    c.esp = c.esp + 0xCu;  // 006DBB60 add esp, 0x0C
    if (c.edi != c.eax) {  // 006DBB65 jz 0x006DBB6B
        if (int32_t(c.edi) > 0) goto loc_006DBB70;  // 006DBB69 jnle 0x006DBB70
    }
    c.edi = 0x2EE0u;  // 006DBB6B mov edi, 0x2EE0
loc_006DBB70:
    Push(c, 0x43000000u);  // 006DBB70 push 0x43000000
    Push(c, 0xC3000000u);  // 006DBB75 push 0xC3000000
    CallAt(c, R32(0x922238u), 0x006DBB80);  // 006DBB7A call [0x00922238]
    Push(c, 0x43000000u);  // 006DBB80 push 0x43000000
    FstpF(c, c.esp + 0x14u);  // 006DBB85 fstp [esp+0x14]
    Push(c, 0xC3000000u);  // 006DBB89 push 0xC3000000
    CallAt(c, R32(0x922238u), 0x006DBB94);  // 006DBB8E call [0x00922238]
    c.edx = R32(0x921FFCu);  // 006DBB94 mov edx, [0x00921FFC]
    Push(c, c.edx);  // 006DBB9A push edx
    c.eax = c.esp + 0x44u;  // 006DBB9B lea eax, [esp+0x44]
    FstpF(c, c.esp + 0x6Cu);  // 006DBB9F fstp [esp+0x6C]
    Push(c, c.eax);  // 006DBBA3 push eax
    CallAt(c, R32(0x922B20u), 0x006DBBAA);  // 006DBBA4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DBBAA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006DBBAC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DBBAF mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 006DBBB2 mov [esp+0x30], ecx
    x87_push(c, double(F(c.esp + 0x30u)));  // 006DBBB6 fld [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006DBBBA fadd [esp+0x20]
    W32(c.esp + 0x34u, c.edx);  // 006DBBBE mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006DBBC2 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x70u));  // 006DBBC8 addss xmm0, [esp+0x70]
    W32(c.esp + 0x38u, c.eax);  // 006DBBCE mov [esp+0x38], eax
    FstpF(c, c.esp + 0x30u);  // 006DBBD2 fstp [esp+0x30]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 006DBBD6 movss xmm1, dword ptr [esp+0x38]
    c.ecx = R32(c.esp + 0x30u);  // 006DBBDC mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 006DBBE0 add esp, 0x18
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006DBBE3 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 006DBBE9 mov edx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006DBBED movss [esp+0x20], xmm1
    c.eax = R32(c.esp + 0x20u);  // 006DBBF3 mov eax, [esp+0x20]
    W32(c.esp + 0xCu, c.ecx);  // 006DBBF7 mov [esp+0x0C], ecx
    Push(c, 0x83AB88u);  // 006DBBFB push 0x83AB88
    c.ecx = c.esp + 0x5Cu;  // 006DBC00 lea ecx, [esp+0x5C]
    W32(c.esp + 0x14u, c.edx);  // 006DBC04 mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 006DBC08 mov [esp+0x18], eax
    CallAt(c, 0x0011EB50, 0x006DBC11);  // 006DBC0C call 0x0011EB50
    Push(c, 0x0u);  // 006DBC11 push 0x00
    c.ecx = c.esp + 0x10u;  // 006DBC13 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006DBC17 push ecx
    c.edx = c.esp + 0x60u;  // 006DBC18 lea edx, [esp+0x60]
    Push(c, c.edx);  // 006DBC1C push edx
    W32(c.esp + 0x5Cu, 0x1u);  // 006DBC1D mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9222F0u), 0x006DBC2B);  // 006DBC25 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006DBC2B add esp, 0x0C
    c.ecx = c.esp + 0x58u;  // 006DBC2E lea ecx, [esp+0x58]
    c.esi = c.eax;  // 006DBC32 mov esi, eax
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006DBC34 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DBC41);  // 006DBC3C call 0x0011D640
    LoadSS(c, 0, R32(0x83EBF4u));  // 006DBC41 movss xmm0, dword ptr [0x0083EBF4]
    LoadSS(c, 1, R32(0x83EBA8u));  // 006DBC49 movss xmm1, dword ptr [0x0083EBA8]
    c.eax = 0xD4F7F8B4u;  // 006DBC51 mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 006DBC56 push eax
    Push(c, c.ecx);  // 006DBC57 push ecx
    c.eax = c.esp;  // 006DBC58 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006DBC5A movss [eax], xmm0
    W32(c.esp + 0x60u, c.esp);  // 006DBC5E mov [esp+0x60], esp
    Push(c, c.ecx);  // 006DBC62 push ecx
    c.eax = c.esp;  // 006DBC63 mov eax, esp
    W32(c.eax, c.xmm[1].u[0]);  // 006DBC65 movss [eax], xmm1
    LoadSS(c, 1, R32(0x83EB24u));  // 006DBC69 movss xmm1, dword ptr [0x0083EB24]
    W32(c.esp + 0x64u, c.esp);  // 006DBC71 mov [esp+0x64], esp
    Push(c, c.ecx);  // 006DBC75 push ecx
    c.eax = c.esp;  // 006DBC76 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 006DBC78 mov [esp+0x68], esp
    W32(c.eax, c.xmm[1].u[0]);  // 006DBC7C movss [eax], xmm1
    LoadSS(c, 1, R32(0x83F0DCu));  // 006DBC80 movss xmm1, dword ptr [0x0083F0DC]
    Push(c, c.ecx);  // 006DBC88 push ecx
    c.eax = c.esp;  // 006DBC89 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 006DBC8B mov [esp+0x6C], esp
    Push(c, c.ecx);  // 006DBC8F push ecx
    W32(c.eax, c.xmm[1].u[0]);  // 006DBC90 movss [eax], xmm1
    c.eax = c.esp;  // 006DBC94 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 006DBC96 mov [esp+0x70], esp
    Push(c, c.ecx);  // 006DBC9A push ecx
    W32(c.eax, c.xmm[1].u[0]);  // 006DBC9B movss [eax], xmm1
    W32(c.esp + 0x74u, c.esp);  // 006DBC9F mov [esp+0x74], esp
    c.eax = c.esp;  // 006DBCA3 mov eax, esp
    Push(c, c.ecx);  // 006DBCA5 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 006DBCA6 movss [eax], xmm0
    c.eax = c.esp;  // 006DBCAA mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 006DBCAC mov [esp+0x78], esp
    W32(c.eax, c.esi);  // 006DBCB0 mov [eax], esi
    CallAt(c, 0x001705A0, 0x006DBCB7);  // 006DBCB2 call 0x001705A0
    c.eax = R32(0x921FFCu);  // 006DBCB7 mov eax, [0x00921FFC]
    Push(c, c.eax);  // 006DBCBC push eax
    c.ecx = c.esp + 0x60u;  // 006DBCBD lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 006DBCC1 push ecx
    CallAt(c, R32(0x922B20u), 0x006DBCC8);  // 006DBCC2 call [0x00922B20]
    c.edx = R32(c.eax);  // 006DBCC8 mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 006DBCCA mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006DBCCE mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 006DBCD1 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 006DBCD5 mov edx, [eax+0x08]
    c.esp = c.esp + 0x28u;  // 006DBCD8 add esp, 0x28
    c.eax = c.esp + 0x24u;  // 006DBCDB lea eax, [esp+0x24]
    Push(c, c.eax);  // 006DBCDF push eax
    Push(c, c.ecx);  // 006DBCE0 push ecx
    c.ecx = R32(0x921FFCu);  // 006DBCE1 mov ecx, [0x00921FFC]
    c.edi = c.edi + 0x32u;  // 006DBCE7 add edi, 0x32
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 006DBCEA cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 006DBCEE movss [esp], xmm0
    Push(c, c.ecx);  // 006DBCF3 push ecx
    W32(c.esp + 0x38u, c.edx);  // 006DBCF4 mov [esp+0x38], edx
    CallAt(c, R32(0x922558u), 0x006DBCFE);  // 006DBCF8 call [0x00922558]
    Push(c, 0x3DCCCCCDu);  // 006DBCFE push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006DBD08);  // 006DBD03 call 0x0011E4F0
    Push(c, c.esi);  // 006DBD08 push esi
    CallAt(c, R32(0x922540u), 0x006DBD0F);  // 006DBD09 call [0x00922540]
    c.ecx = R32(c.esp + 0x5Cu);  // 006DBD0F mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x14u;  // 006DBD13 add esp, 0x14
    c.edi = Pop(c);  // 006DBD16 pop edi
    W32(c.fs_base, c.ecx);  // 006DBD17 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DBD1E pop esi
    c.esp = c.esp + 0x4Cu;  // 006DBD1F add esp, 0x4C
    return Ret(c);  // 006DBD22 ret
}

// BroLvl_mons1_Event5MillP47Flyby (006DCF50): calls Scr_Wait ("mons1_dvehicle_mill"), the script interface's GScr_GetVehicleNode ("targetname", "event5_headToMill_planeFlyby1"), the script interface's ScrVehNode_GetAngles ("p47", "p47", "v_p47"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, BroScr_PlaneSpawnWingTurrets_P47, the script interface's GScr_PlaySound ("Mons1_event5_P47By_1"), Scr_Wait, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's ScrEnt_SetTargetname ("event5_battle2_p47_1"); sets to 1 the byte +0x64 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_Event5MillP47Flyby(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DCF50 push 0xFFFFFFFF
    Push(c, 0x3600AFu);  // 006DCF52 push 0x3600AF
    c.eax = R32(c.fs_base);  // 006DCF57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DCF5D push eax
    W32(c.fs_base, c.esp);  // 006DCF5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 006DCF65 sub esp, 0x44
    c.ecx = R32(0x921FDCu);  // 006DCF68 mov ecx, [0x00921FDC]
    Push(c, c.esi);  // 006DCF6E push esi
    Push(c, c.edi);  // 006DCF6F push edi
    Push(c, 0x81A20Cu);  // 006DCF70 push 0x81A20C
    c.ecx = c.ecx + 0x480u;  // 006DCF75 add ecx, 0x480
    CallAt(c, 0x0011DD20, 0x006DCF80);  // 006DCF7B call 0x0011DD20
    Push(c, 0x40000000u);  // 006DCF80 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006DCF8A);  // 006DCF85 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DCF8A add esp, 0x04
    Push(c, 0x82DDA8u);  // 006DCF8D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006DCF92 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006DCF9B);  // 006DCF96 call 0x0011EB50
    Push(c, 0x81A694u);  // 006DCF9B push 0x81A694
    c.ecx = c.esp + 0x10u;  // 006DCFA0 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0x0u);  // 006DCFA4 mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011EB50, 0x006DCFB1);  // 006DCFAC call 0x0011EB50
    Push(c, 0x0u);  // 006DCFB1 push 0x00
    Push(c, 0x0u);  // 006DCFB3 push 0x00
    c.eax = c.esp + 0x18u;  // 006DCFB5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006DCFB9 push eax
    c.ecx = c.esp + 0x18u;  // 006DCFBA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006DCFBE push ecx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 006DCFBF mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221D0u), 0x006DCFCA);  // 006DCFC4 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006DCFCA add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006DCFCD lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 006DCFD1 mov [esp+0x08], eax
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 006DCFD5 mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x006DCFDF);  // 006DCFDA call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 006DCFDF or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 006DCFE2 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.edi);  // 006DCFE6 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x006DCFEF);  // 006DCFEA call 0x0011D640
    Push(c, 0x7F82B4u);  // 006DCFEF push 0x7F82B4
    c.ecx = c.esp + 0x18u;  // 006DCFF4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006DCFFD);  // 006DCFF8 call 0x0011EB50
    Push(c, 0x7F82B4u);  // 006DCFFD push 0x7F82B4
    c.ecx = c.esp + 0x10u;  // 006DD002 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0x2u);  // 006DD006 mov dword ptr [esp+0x58], 0x02
    CallAt(c, 0x0011EB50, 0x006DD013);  // 006DD00E call 0x0011EB50
    Push(c, 0x7F82ACu);  // 006DD013 push 0x7F82AC
    c.ecx = c.esp + 0x14u;  // 006DD018 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 006DD01C mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x006DD026);  // 006DD021 call 0x0011EB50
    c.edx = R32(c.esp + 0x8u);  // 006DD026 mov edx, [esp+0x08]
    Push(c, c.edx);  // 006DD02A push edx
    c.eax = c.esp + 0x38u;  // 006DD02B lea eax, [esp+0x38]
    Push(c, c.eax);  // 006DD02F push eax
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 006DD030 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x922AF8u), 0x006DD03B);  // 006DD035 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 006DD03B mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 006DD03D mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DD041 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x10u);  // 006DD044 mov ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edx);  // 006DD048 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 006DD04C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006DD04F push ecx
    c.edx = c.esp + 0x4Cu;  // 006DD050 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006DD054 push edx
    W32(c.esp + 0x34u, c.eax);  // 006DD055 mov [esp+0x34], eax
    CallAt(c, R32(0x922AF0u), 0x006DD05F);  // 006DD059 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 006DD05F mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 006DD061 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DD065 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 006DD068 mov ecx, [0x00921FDC]
    W32(c.esp + 0x3Cu, c.edx);  // 006DD06E mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 006DD072 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.eax);  // 006DD075 mov [esp+0x40], eax
    c.eax = R32(c.ecx + 0xA54u);  // 006DD079 mov eax, [ecx+0xA54]
    Push(c, c.eax);  // 006DD07F push eax
    c.edx = c.esp + 0x30u;  // 006DD080 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006DD084 push edx
    c.eax = c.esp + 0x40u;  // 006DD085 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006DD089 push eax
    c.ecx = c.esp + 0x30u;  // 006DD08A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006DD08E push ecx
    c.edx = c.esp + 0x2Cu;  // 006DD08F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006DD093 push edx
    c.eax = c.esp + 0x34u;  // 006DD094 lea eax, [esp+0x34]
    Push(c, c.eax);  // 006DD098 push eax
    CallAt(c, R32(0x9222FCu), 0x006DD09F);  // 006DD099 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 006DD09F add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 006DD0A2 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006DD0A6 mov esi, eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 006DD0A8 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x006DD0B2);  // 006DD0AD call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006DD0B2 lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006DD0B6 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006DD0C0);  // 006DD0BB call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006DD0C0 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.edi);  // 006DD0C4 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x006DD0CD);  // 006DD0C8 call 0x0011D640
    Push(c, c.ecx);  // 006DD0CD push ecx
    c.eax = c.esp;  // 006DD0CE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006DD0D0 mov [esp+0x18], esp
    Push(c, c.ecx);  // 006DD0D4 push ecx
    W32(c.eax, 0x0u);  // 006DD0D5 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006DD0DB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006DD0DD mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006DD0E1 mov [eax], esi
    CallAt(c, 0x00155E50, 0x006DD0E8);  // 006DD0E3 call 0x00155E50
    c.esp = c.esp + 0x8u;  // 006DD0E8 add esp, 0x08
    Push(c, 0x81A67Cu);  // 006DD0EB push 0x81A67C
    c.ecx = c.esp + 0x18u;  // 006DD0F0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006DD0F9);  // 006DD0F4 call 0x0011EB50
    Push(c, 0x0u);  // 006DD0F9 push 0x00
    Push(c, 0x0u);  // 006DD0FB push 0x00
    Push(c, 0x0u);  // 006DD0FD push 0x00
    c.ecx = c.esp + 0x20u;  // 006DD0FF lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006DD103 push ecx
    Push(c, c.esi);  // 006DD104 push esi
    W32(c.esp + 0x68u, 0x5u);  // 006DD105 mov dword ptr [esp+0x68], 0x05
    CallAt(c, R32(0x9221DCu), 0x006DD113);  // 006DD10D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006DD113 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006DD116 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.edi);  // 006DD11A mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x006DD123);  // 006DD11E call 0x0011D640
    Push(c, 0x3F000000u);  // 006DD123 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006DD12D);  // 006DD128 call 0x0011E4F0
    c.edx = c.esp + 0xCu;  // 006DD12D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006DD131 push edx
    Push(c, c.esi);  // 006DD132 push esi
    CallAt(c, R32(0x92287Cu), 0x006DD139);  // 006DD133 call [0x0092287C]
    Push(c, c.esi);  // 006DD139 push esi
    CallAt(c, R32(0x922880u), 0x006DD140);  // 006DD13A call [0x00922880]
    c.esp = c.esp + 0x10u;  // 006DD140 add esp, 0x10
    Push(c, 0x81A664u);  // 006DD143 push 0x81A664
    c.ecx = c.esp + 0x1Cu;  // 006DD148 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006DD151);  // 006DD14C call 0x0011EB50
    Push(c, c.ecx);  // 006DD151 push ecx
    c.eax = c.esp + 0x1Cu;  // 006DD152 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 006DD156 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006DD158 mov [esp+0x18], esp
    Push(c, c.eax);  // 006DD15C push eax
    W32(c.esp + 0x5Cu, 0x6u);  // 006DD15D mov dword ptr [esp+0x5C], 0x06
    CallAt(c, 0x0011D5E0, 0x006DD16A);  // 006DD165 call 0x0011D5E0
    Push(c, c.esi);  // 006DD16A push esi
    CallAt(c, R32(0x922B54u), 0x006DD171);  // 006DD16B call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006DD171 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006DD174 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.edi);  // 006DD178 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x006DD181);  // 006DD17C call 0x0011D640
    c.ecx = R32(c.esp + 0x4Cu);  // 006DD181 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 006DD185 pop edi
    W32(c.fs_base, c.ecx);  // 006DD186 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DD18D pop esi
    c.esp = c.esp + 0x50u;  // 006DD18E add esp, 0x50
    return Ret(c);  // 006DD191 ret
}

// BroLvl_mons1_MoveToMillSpot5 (006DD3B0): calls the script interface's GScr_GetNode ("targetname", "event5_mill_spot5"), the script interface's ScrPathNode_GetOrigin, the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, PtrArray_RemoveValue, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_MoveTo, ScrWait_NotifyName ("movedone"), the script interface's GScr_Unlink, Scr_Wait, the script interface's GScr_Delete, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage; sets to 1 the byte +0x5C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_MoveToMillSpot5(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DD3B0 push 0xFFFFFFFF
    Push(c, 0x360105u);  // 006DD3B2 push 0x360105
    c.eax = R32(c.fs_base);  // 006DD3B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DD3BD push eax
    W32(c.fs_base, c.esp);  // 006DD3BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006DD3C5 sub esp, 0x38
    c.eax = R32(0x921FDCu);  // 006DD3C8 mov eax, [0x00921FDC]
    Push(c, c.ebp);  // 006DD3CD push ebp
    Push(c, c.esi);  // 006DD3CE push esi
    c.esi = R32(c.eax + 0xA60u);  // 006DD3CF mov esi, [eax+0xA60]
    Push(c, c.edi);  // 006DD3D5 push edi
    Push(c, 0x82DDA8u);  // 006DD3D6 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006DD3DB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006DD3E4);  // 006DD3DF call 0x0011EB50
    Push(c, 0x81A724u);  // 006DD3E4 push 0x81A724
    c.ecx = c.esp + 0x10u;  // 006DD3E9 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, 0x0u);  // 006DD3ED mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x0011EB50, 0x006DD3FA);  // 006DD3F5 call 0x0011EB50
    Push(c, 0x0u);  // 006DD3FA push 0x00
    Push(c, 0x0u);  // 006DD3FC push 0x00
    c.ecx = c.esp + 0x18u;  // 006DD3FE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006DD402 push ecx
    c.edx = c.esp + 0x18u;  // 006DD403 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006DD407 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 006DD408 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221CCu), 0x006DD413);  // 006DD40D call [0x009221CC]
    c.ebp = c.eax;  // 006DD413 mov ebp, eax
    c.esp = c.esp + 0x10u;  // 006DD415 add esp, 0x10
    if (c.ebp == 0xFFFFFFFFu) {  // 006DD41B jnz 0x006DD41F
        c.ebp = 0u;  // 006DD41D xor ebp, ebp
    }
    c.ecx = c.esp + 0xCu;  // 006DD41F lea ecx, [esp+0x0C]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 006DD423 mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x006DD42D);  // 006DD428 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006DD42D lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 006DD431 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DD43E);  // 006DD439 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 006DD43E lea eax, [esp+0x14]
    Push(c, c.ebp);  // 006DD442 push ebp
    Push(c, c.eax);  // 006DD443 push eax
    CallAt(c, R32(0x922AB8u), 0x006DD44A);  // 006DD444 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006DD44A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006DD44C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DD44F mov eax, [eax+0x08]
    Push(c, c.eax);  // 006DD452 push eax
    Push(c, c.edx);  // 006DD453 push edx
    Push(c, c.ecx);  // 006DD454 push ecx
    CallAt(c, R32(0x92249Cu), 0x006DD45B);  // 006DD455 call [0x0092249C]
    Push(c, c.eax);  // 006DD45B push eax
    CallAt(c, 0x0011E780, 0x006DD461);  // 006DD45C call 0x0011E780
    c.esp = c.esp + 0x14u;  // 006DD461 add esp, 0x14
    c.eax = c.esp;  // 006DD464 mov eax, esp
    W32(c.eax, c.esi);  // 006DD466 mov [eax], esi
    c.ecx = R32(0x921FDCu);  // 006DD468 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0xA64u;  // 006DD46E add ecx, 0xA64
    W32(c.esp + 0x14u, c.esp);  // 006DD474 mov [esp+0x14], esp
    Push(c, c.ecx);  // 006DD478 push ecx
    CallAt(c, 0x0019BA60, 0x006DD47E);  // 006DD479 call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 006DD47E add esp, 0x08
    Push(c, 0x83AB88u);  // 006DD481 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 006DD486 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006DD48F);  // 006DD48A call 0x0011EB50
    c.edx = c.esp + 0x2Cu;  // 006DD48F lea edx, [esp+0x2C]
    Push(c, c.esi);  // 006DD493 push esi
    Push(c, c.edx);  // 006DD494 push edx
    W32(c.esp + 0x54u, 0x2u);  // 006DD495 mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x922B20u), 0x006DD4A3);  // 006DD49D call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DD4A3 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 006DD4A5 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DD4A9 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 006DD4AC mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 006DD4B0 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006DD4B3 push 0x00
    c.ecx = c.esp + 0x20u;  // 006DD4B5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006DD4B9 push ecx
    c.edx = c.esp + 0x20u;  // 006DD4BA lea edx, [esp+0x20]
    Push(c, c.edx);  // 006DD4BE push edx
    W32(c.esp + 0x30u, c.eax);  // 006DD4BF mov [esp+0x30], eax
    CallAt(c, R32(0x9222F0u), 0x006DD4C9);  // 006DD4C3 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006DD4C9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006DD4CC lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006DD4D0 mov edi, eax
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 006DD4D2 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DD4DF);  // 006DD4DA call 0x0011D640
    Push(c, c.edi);  // 006DD4DF push edi
    Push(c, c.esi);  // 006DD4E0 push esi
    CallAt(c, R32(0x9224FCu), 0x006DD4E7);  // 006DD4E1 call [0x009224FC]
    c.eax = c.esp + 0x34u;  // 006DD4E7 lea eax, [esp+0x34]
    Push(c, c.ebp);  // 006DD4EB push ebp
    Push(c, c.eax);  // 006DD4EC push eax
    CallAt(c, R32(0x922AB8u), 0x006DD4F3);  // 006DD4ED call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006DD4F3 mov ecx, [eax]
    Push(c, 0x0u);  // 006DD4F5 push 0x00
    W32(c.esp + 0x28u, c.ecx);  // 006DD4F7 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DD4FB mov edx, [eax+0x04]
    Push(c, 0x0u);  // 006DD4FE push 0x00
    Push(c, 0x3E4CCCCDu);  // 006DD500 push 0x3E4CCCCD
    c.ecx = c.esp + 0x30u;  // 006DD505 lea ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.edx);  // 006DD509 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 006DD50D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006DD510 push ecx
    Push(c, c.edi);  // 006DD511 push edi
    W32(c.esp + 0x40u, c.eax);  // 006DD512 mov [esp+0x40], eax
    CallAt(c, R32(0x922794u), 0x006DD51C);  // 006DD516 call [0x00922794]
    c.esp = c.esp + 0x24u;  // 006DD51C add esp, 0x24
    Push(c, 0x83AC7Cu);  // 006DD51F push 0x83AC7C
    Push(c, c.ecx);  // 006DD524 push ecx
    c.eax = c.esp;  // 006DD525 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006DD527 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 006DD52B mov [eax], edi
    CallAt(c, 0x0011E750, 0x006DD532);  // 006DD52D call 0x0011E750
    Push(c, c.esi);  // 006DD532 push esi
    CallAt(c, R32(0x92250Cu), 0x006DD539);  // 006DD533 call [0x0092250C]
    Push(c, 0x3E800000u);  // 006DD539 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006DD543);  // 006DD53E call 0x0011E4F0
    Push(c, c.edi);  // 006DD543 push edi
    CallAt(c, R32(0x922540u), 0x006DD54A);  // 006DD544 call [0x00922540]
    Push(c, 0x3F800000u);  // 006DD54A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006DD554);  // 006DD54F call 0x0011E4F0
    c.edx = c.esp + 0x50u;  // 006DD554 lea edx, [esp+0x50]
    Push(c, c.esi);  // 006DD558 push esi
    Push(c, c.edx);  // 006DD559 push edx
    CallAt(c, R32(0x922B20u), 0x006DD560);  // 006DD55A call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DD560 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006DD562 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DD566 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 006DD569 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 006DD56D mov eax, [eax+0x08]
    Push(c, c.esi);  // 006DD570 push esi
    W32(c.esp + 0x4Cu, c.eax);  // 006DD571 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B90u), 0x006DD57B);  // 006DD575 call [0x00922B90]
    c.esp = c.esp + 0x24u;  // 006DD57B add esp, 0x24
    c.ecx = c.esp + 0x20u;  // 006DD57E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006DD582 push ecx
    Push(c, c.ecx);  // 006DD583 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006DD584 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC30u));  // 006DD588 addss xmm0, [0x0083EC30]
    W32(c.esp, c.xmm[0].u[0]);  // 006DD590 movss [esp], xmm0
    Push(c, c.esi);  // 006DD595 push esi
    CallAt(c, R32(0x922558u), 0x006DD59C);  // 006DD596 call [0x00922558]
    c.ecx = R32(c.esp + 0x50u);  // 006DD59C mov ecx, [esp+0x50]
    c.esp = c.esp + 0xCu;  // 006DD5A0 add esp, 0x0C
    c.edi = Pop(c);  // 006DD5A3 pop edi
    c.esi = Pop(c);  // 006DD5A4 pop esi
    W32(c.fs_base, c.ecx);  // 006DD5A5 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 006DD5AC pop ebp
    c.esp = c.esp + 0x44u;  // 006DD5AD add esp, 0x44
    return Ret(c);  // 006DD5B0 ret
}

// BroLvl_mons1_EndOnString_StartThread_ent_str_str_PROLOGUE_pitch (006E4EE0): calls Scr_EndOnString, Scr_StartThread_ent_str_str_PROLOGUE ("pitch", "yaw", "roll"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_mons1_EndOnString_StartThread_ent_str_str_PROLOGUE_pitch(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006E4EE0 push 0xFFFFFFFF
    Push(c, 0x360898u);  // 006E4EE2 push 0x360898
    c.eax = R32(c.fs_base);  // 006E4EE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E4EED push eax
    W32(c.fs_base, c.esp);  // 006E4EEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006E4EF5 sub esp, 0x1C
    Push(c, c.ebx);  // 006E4EF8 push ebx
    Push(c, c.ebp);  // 006E4EF9 push ebp
    Push(c, c.esi);  // 006E4EFA push esi
    Push(c, c.edi);  // 006E4EFB push edi
    c.ecx = R32(c.esp + 0x40u);  // 006E4EFC mov ecx, [esp+0x40]
    ua = c.ecx;
    W32(c.esp + 0x34u, 0x2u);  // 006E4F02 mov dword ptr [esp+0x34], 0x02
    if (ua == 0) goto loc_006E4F2F;  // 006E4F0A jz 0x006E4F2F
    c.eax = R32(0x921FDCu);  // 006E4F0C mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006E4F13 jz 0x006E4F1A
        c.eax = c.eax + 0x4u;  // 006E4F15 add eax, 0x04
        goto loc_006E4F1C;  // 006E4F18 jmp 0x006E4F1C
    }
    c.eax = 0u;  // 006E4F1A xor eax, eax
loc_006E4F1C:
    c.eax = R32(c.eax);  // 006E4F1C mov eax, [eax]
    c.ecx = c.ecx + 0x6u;  // 006E4F1E add ecx, 0x06
    Push(c, c.ecx);  // 006E4F21 push ecx
    Push(c, c.ecx);  // 006E4F22 push ecx
    c.ecx = c.esp;  // 006E4F23 mov ecx, esp
    W32(c.ecx, c.eax);  // 006E4F25 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x006E4F2C);  // 006E4F27 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006E4F2C add esp, 0x08
loc_006E4F2F:
    c.ecx = R32(c.esp + 0x48u);  // 006E4F2F mov ecx, [esp+0x48]
    W32(c.esp + 0x10u, c.ecx);  // 006E4F33 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 006E4F37 movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006E4F44 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006E4F48 jp 0x006E4F54
        LoadSS(c, 0, R32(0x83EC30u));  // 006E4F4A movss xmm0, dword ptr [0x0083EC30]
        goto loc_006E4F66;  // 006E4F52 jmp 0x006E4F66
    }
    W32(c.esp + 0x10u, c.ecx);  // 006E4F54 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 006E4F58 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC24u));  // 006E4F5E mulss xmm0, [0x0083EC24]
loc_006E4F66:
    c.eax = c.esp + 0x44u;  // 006E4F66 lea eax, [esp+0x44]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006E4F6A movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006E4F70 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x81AC44u);  // 006E4F78 push 0x81AC44
    Push(c, c.eax);  // 006E4F7D push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006E4F7E movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E4F84 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006E4F8A movss [esp+0x24], xmm0
    CallAt(c, 0x0011D7C0, 0x006E4F95);  // 006E4F90 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E4F95 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006E4F9A jz 0x006E4FD6
        LoadSS(c, 0, R32(0x83EB64u));  // 006E4F9C movss xmm0, dword ptr [0x0083EB64]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E4FA4 movss [esp+0x20], xmm0
        c.xmm[0] = X86Xmm{};  // 006E4FAA xorps xmm0, xmm0
        c.edi = R32(c.esp + 0x20u);  // 006E4FAD mov edi, [esp+0x20]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006E4FB1 movss [esp+0x24], xmm0
        c.ebx = R32(c.esp + 0x24u);  // 006E4FB7 mov ebx, [esp+0x24]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006E4FBB movss [esp+0x28], xmm0
        c.ebp = R32(c.esp + 0x28u);  // 006E4FC1 mov ebp, [esp+0x28]
        W32(c.esp + 0x14u, c.edi);  // 006E4FC5 mov [esp+0x14], edi
        W32(c.esp + 0x18u, c.ebx);  // 006E4FC9 mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebp);  // 006E4FCD mov [esp+0x1C], ebp
        goto loc_006E507C;  // 006E4FD1 jmp 0x006E507C
    }
    c.ecx = c.esp + 0x44u;  // 006E4FD6 lea ecx, [esp+0x44]
    Push(c, 0x81AC40u);  // 006E4FDA push 0x81AC40
    Push(c, c.ecx);  // 006E4FDF push ecx
    CallAt(c, 0x0011D7C0, 0x006E4FE5);  // 006E4FE0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E4FE5 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006E4FEA jz 0x006E5023
        c.xmm[0] = X86Xmm{};  // 006E4FEC xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB64u));  // 006E4FEF movss xmm1, dword ptr [0x0083EB64]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E4FF7 movss [esp+0x20], xmm0
        c.edi = R32(c.esp + 0x20u);  // 006E4FFD mov edi, [esp+0x20]
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006E5001 movss [esp+0x24], xmm1
        c.ebx = R32(c.esp + 0x24u);  // 006E5007 mov ebx, [esp+0x24]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006E500B movss [esp+0x28], xmm0
        c.ebp = R32(c.esp + 0x28u);  // 006E5011 mov ebp, [esp+0x28]
        W32(c.esp + 0x14u, c.edi);  // 006E5015 mov [esp+0x14], edi
        W32(c.esp + 0x18u, c.ebx);  // 006E5019 mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebp);  // 006E501D mov [esp+0x1C], ebp
        goto loc_006E507C;  // 006E5021 jmp 0x006E507C
    }
    c.edx = c.esp + 0x44u;  // 006E5023 lea edx, [esp+0x44]
    Push(c, 0x81AC38u);  // 006E5027 push 0x81AC38
    Push(c, c.edx);  // 006E502C push edx
    CallAt(c, 0x0011D7C0, 0x006E5032);  // 006E502D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E5032 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006E5037 jz 0x006E5070
        c.xmm[0] = X86Xmm{};  // 006E5039 xorps xmm0, xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E503C movss [esp+0x20], xmm0
        c.edi = R32(c.esp + 0x20u);  // 006E5042 mov edi, [esp+0x20]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006E5046 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x83EB64u));  // 006E504C movss xmm0, dword ptr [0x0083EB64]
        c.ebx = R32(c.esp + 0x24u);  // 006E5054 mov ebx, [esp+0x24]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006E5058 movss [esp+0x28], xmm0
        c.ebp = R32(c.esp + 0x28u);  // 006E505E mov ebp, [esp+0x28]
        W32(c.esp + 0x14u, c.edi);  // 006E5062 mov [esp+0x14], edi
        W32(c.esp + 0x18u, c.ebx);  // 006E5066 mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebp);  // 006E506A mov [esp+0x1C], ebp
        goto loc_006E507C;  // 006E506E jmp 0x006E507C
    }
    c.ebx = R32(c.esp + 0x18u);  // 006E5070 mov ebx, [esp+0x18]
    c.ebp = R32(c.esp + 0x1Cu);  // 006E5074 mov ebp, [esp+0x1C]
    c.edi = R32(c.esp + 0x14u);  // 006E5078 mov edi, [esp+0x14]
loc_006E507C:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4Cu)));  // 006E507C mov al, byte ptr [esp+0x4C]
    if ((c.eax & 0xFF) == uint32_t(R8(0x922ED0u))) goto loc_006E50D0;  // 006E5086 jz 0x006E50D0
    if ((c.eax & 0xFF) == 0) goto loc_006E50D0;  // 006E508A jz 0x006E50D0
    LoadSS(c, 0, R32(0x83EB34u));  // 006E508C movss xmm0, dword ptr [0x0083EB34]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 006E5094 movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 006E509A movss xmm2, dword ptr [esp+0x18]
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 006E50A0 movss xmm3, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 006E50A6 mulss xmm1, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 006E50AA mulss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 006E50AE mulss xmm3, xmm0
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 006E50B2 movss [esp+0x20], xmm3
    c.edi = R32(c.esp + 0x20u);  // 006E50B8 mov edi, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 006E50BC movss [esp+0x24], xmm2
    c.ebx = R32(c.esp + 0x24u);  // 006E50C2 mov ebx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 006E50C6 movss [esp+0x28], xmm1
    c.ebp = R32(c.esp + 0x28u);  // 006E50CC mov ebp, [esp+0x28]
loc_006E50D0:
    c.eax = R32(c.esp + 0x50u);  // 006E50D0 mov eax, [esp+0x50]
    ua = c.eax;
    c.esi = R32(c.esp + 0x3Cu);  // 006E50D6 mov esi, [esp+0x3C]
    if (ua != 0) {  // 006E50DA jz 0x006E5104
        c.eax = c.esp + 0x40u;  // 006E50DC lea eax, [esp+0x40]
        Push(c, c.eax);  // 006E50E0 push eax
        c.ecx = c.esp + 0x54u;  // 006E50E1 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 006E50E5 push ecx
        Push(c, c.ecx);  // 006E50E6 push ecx
        c.eax = c.esp;  // 006E50E7 mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 006E50E9 mov [esp+0x58], esp
        Push(c, 0x6D2E80u);  // 006E50ED push 0x6D2E80
        Push(c, 0x0u);  // 006E50F2 push 0x00
        Push(c, 0x0u);  // 006E50F4 push 0x00
        Push(c, 0x0u);  // 006E50F6 push 0x00
        Push(c, 0x0u);  // 006E50F8 push 0x00
        W32(c.eax, c.esi);  // 006E50FA mov [eax], esi
        CallAt(c, 0x0045AFF0, 0x006E5101);  // 006E50FC call 0x0045AFF0
        c.esp = c.esp + 0x20u;  // 006E5101 add esp, 0x20
    }
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 006E5104 movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECA0u);  // 006E510A subss xmm0, [0x0083ECA0]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006E5112 movss [esp+0x4C], xmm0
loc_006E5118:
    Push(c, 0x1Cu);  // 006E5118 push 0x1C
    CallAt(c, R32(0x922928u), 0x006E5120);  // 006E511A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006E5120 add esp, 0x04
    if (c.eax != 0) {  // 006E5125 jz 0x006E514B
        c.ecx = R32(c.esp + 0x48u);  // 006E5127 mov ecx, [esp+0x48]
        c.edx = c.eax + 0xCu;  // 006E512B lea edx, [eax+0x0C]
        W32(c.eax, 0x7FFC14u);  // 006E512E mov dword ptr [eax], 0x7FFC14
        W32(c.eax + 0x4u, 0x6DEC20u);  // 006E5134 mov dword ptr [eax+0x04], 0x6DEC20
        W32(c.eax + 0x8u, c.esi);  // 006E513B mov [eax+0x08], esi
        W32(c.edx, c.edi);  // 006E513E mov [edx], edi
        W32(c.edx + 0x4u, c.ebx);  // 006E5140 mov [edx+0x04], ebx
        W32(c.edx + 0x8u, c.ebp);  // 006E5143 mov [edx+0x08], ebp
        W32(c.eax + 0x18u, c.ecx);  // 006E5146 mov [eax+0x18], ecx
        goto loc_006E514D;  // 006E5149 jmp 0x006E514D
    }
    c.eax = 0u;  // 006E514B xor eax, eax
loc_006E514D:
    Push(c, 0x0u);  // 006E514D push 0x00
    Push(c, c.eax);  // 006E514F push eax
    Push(c, c.esi);  // 006E5150 push esi
    Push(c, 0x0u);  // 006E5151 push 0x00
    Push(c, 0x0u);  // 006E5153 push 0x00
    Push(c, 0x0u);  // 006E5155 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E515D);  // 006E5157 call [0x0092216C]
    c.edx = R32(c.esp + 0x64u);  // 006E515D mov edx, [esp+0x64]
    Push(c, c.edx);  // 006E5161 push edx
    CallAt(c, 0x0011E4F0, 0x006E5167);  // 006E5162 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 006E5167 add esp, 0x1C
    goto loc_006E5118;  // 006E516A jmp 0x006E5118
}

// BroLvl_mons1_DynArray_Resize_ScrEnt_GetTarget_fire_trail (006E5C0D): calls DynArray_Resize, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, DynArray_Resize ("fire_trail"), the script interface's GScr_PlaySound, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_MoveTo, DynArray_Resize, ScrWait_NotifyName ("movedone"), DynArray_Resize, the script interface's GScr_Delete (2 times), Scr_Free; sets to 1 the bytes +0x50, +0x50 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_DynArray_Resize_ScrEnt_GetTarget_fire_trail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_006E5C0D;
loc_006E5C07:
    c.esi = R32(c.esp + 0x18u);  // 006E5C07 mov esi, [esp+0x18]
    goto loc_006E5C10;  // 006E5C0B jmp 0x006E5C10
loc_006E5C0D:
    c.ecx = c.ecx;  // 006E5C0D lea ecx, [ecx]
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
    if ((c.eax & 0xFF) != 0) {  // 006E5C61 jz 0x006E5CB1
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
    }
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

// BroLvl_mons1_Event5MillMg42Shooter2 (006E84F0): calls the script interface's GScr_GetEntArray ("event5_mill_mg42_shooter2"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_GetZoneAtPoint, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrEnt_SetTargetname ("event5_mill_mg42_shooter2"), the script interface's ScrEnt_SetHealth, ScrCall_ScrEnt_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, ScrCall_ScrPathNode_GetTarget, the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_mons1_Event5MillMg42Shooter2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E84F0 push 0xFFFFFFFF
    Push(c, 0x360C3Cu);  // 006E84F2 push 0x360C3C
    c.eax = R32(c.fs_base);  // 006E84F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E84FD push eax
    W32(c.fs_base, c.esp);  // 006E84FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006E8505 sub esp, 0x1C
    Push(c, c.esi);  // 006E8508 push esi
    Push(c, c.edi);  // 006E8509 push edi
    Push(c, 0x81ADECu);  // 006E850A push 0x81ADEC
    c.ecx = c.esp + 0x10u;  // 006E850F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006E8518);  // 006E8513 call 0x0011EB50
    Push(c, 0x0u);  // 006E8518 push 0x00
    Push(c, 0x0u);  // 006E851A push 0x00
    Push(c, 0x0u);  // 006E851C push 0x00
    c.eax = c.esp + 0x18u;  // 006E851E lea eax, [esp+0x18]
    Push(c, 0x2D36ED4Eu);  // 006E8522 push 0x2D36ED4E
    Push(c, c.eax);  // 006E8527 push eax
    W32(c.esp + 0x40u, 0x0u);  // 006E8528 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x006E8536);  // 006E8530 call [0x009221C4]
    c.esi = c.eax;  // 006E8536 mov esi, eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 006E8538 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006E853B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006E853E lea ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.esi);  // 006E8542 mov [esp+0x10], esi
    W32(c.esp + 0x2Cu, c.edi);  // 006E8546 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006E854F);  // 006E854A call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006E854F lea ecx, [esp+0x18]
    Push(c, c.esi);  // 006E8553 push esi
    Push(c, c.ecx);  // 006E8554 push ecx
    CallAt(c, R32(0x922B20u), 0x006E855B);  // 006E8555 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006E855B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006E855D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006E8560 mov eax, [eax+0x08]
    Push(c, c.eax);  // 006E8563 push eax
    Push(c, c.edx);  // 006E8564 push edx
    Push(c, c.ecx);  // 006E8565 push ecx
    CallAt(c, R32(0x92249Cu), 0x006E856C);  // 006E8566 call [0x0092249C]
    Push(c, c.eax);  // 006E856C push eax
    Push(c, c.esi);  // 006E856D push esi
    CallAt(c, R32(0x922520u), 0x006E8574);  // 006E856E call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 006E8574 add esp, 0x1C
    Push(c, 0x7F6000u);  // 006E8577 push 0x7F6000
    Push(c, c.ecx);  // 006E857C push ecx
    c.esi = c.eax;  // 006E857D mov esi, eax
    c.eax = c.esp;  // 006E857F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E8581 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006E8585 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006E858C);  // 006E8587 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006E858C add esp, 0x08
    Push(c, 0x81ADECu);  // 006E858F push 0x81ADEC
    c.ecx = c.esp + 0x10u;  // 006E8594 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006E859D);  // 006E8598 call 0x0011EB50
    Push(c, c.ecx);  // 006E859D push ecx
    c.edx = c.esp + 0x10u;  // 006E859E lea edx, [esp+0x10]
    c.ecx = c.esp;  // 006E85A2 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E85A4 mov [esp+0x18], esp
    Push(c, c.edx);  // 006E85A8 push edx
    W32(c.esp + 0x34u, 0x1u);  // 006E85A9 mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D5E0, 0x006E85B6);  // 006E85B1 call 0x0011D5E0
    Push(c, c.esi);  // 006E85B6 push esi
    CallAt(c, R32(0x922B54u), 0x006E85BD);  // 006E85B7 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006E85BD add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006E85C0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 006E85C4 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006E85CD);  // 006E85C8 call 0x0011D640
    Push(c, 0x1A4u);  // 006E85CD push 0x1A4
    Push(c, c.esi);  // 006E85D2 push esi
    CallAt(c, R32(0x922B94u), 0x006E85D9);  // 006E85D3 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 006E85D9 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006E85DC push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 006E85E1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006E85EA);  // 006E85E5 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 006E85EA lea eax, [esp+0x14]
    Push(c, c.eax);  // 006E85EE push eax
    c.ecx = c.esp + 0x14u;  // 006E85EF lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0x2u);  // 006E85F3 mov dword ptr [esp+0x30], 0x02
    CallAt(c, 0x00119E50, 0x006E8600);  // 006E85FB call 0x00119E50
    Push(c, 0x0u);  // 006E8600 push 0x00
    Push(c, 0x0u);  // 006E8602 push 0x00
    c.ecx = c.esp + 0x14u;  // 006E8604 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006E8608 push ecx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 006E8609 mov byte ptr [esp+0x38], 0x03
    Push(c, c.eax);  // 006E860E push eax
    CallAt(c, R32(0x9221CCu), 0x006E8615);  // 006E860F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006E8615 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x8u, c.eax);  // 006E861A mov [esp+0x08], eax
    if (ua == ub) {  // 006E861E jnz 0x006E8628
        W32(c.esp + 0x8u, 0x0u);  // 006E8620 mov dword ptr [esp+0x08], 0x00
    }
    c.ecx = c.esp + 0x14u;  // 006E8628 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 006E862C mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D640, 0x006E8636);  // 006E8631 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006E8636 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 006E863A mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006E8643);  // 006E863E call 0x0011D640
    c.edx = c.esp + 0x8u;  // 006E8643 lea edx, [esp+0x08]
    Push(c, c.edx);  // 006E8647 push edx
    Push(c, c.esi);  // 006E8648 push esi
    CallAt(c, R32(0x922688u), 0x006E864F);  // 006E8649 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006E864F add esp, 0x08
    c.eax = 0x32304Cu;  // 006E8652 mov eax, 0x32304C
    Push(c, c.eax);  // 006E8657 push eax
    Push(c, c.ecx);  // 006E8658 push ecx
    c.eax = c.esp;  // 006E8659 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E865B mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006E865F mov [eax], esi
    CallAt(c, 0x0011E570, 0x006E8666);  // 006E8661 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006E8666 add esp, 0x08
    c.eax = c.esp + 0x14u;  // 006E8669 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006E866D push eax
    c.ecx = c.esp + 0xCu;  // 006E866E lea ecx, [esp+0x0C]
    CallAt(c, 0x00119A80, 0x006E8677);  // 006E8672 call 0x00119A80
    Push(c, 0x0u);  // 006E8677 push 0x00
    Push(c, 0x0u);  // 006E8679 push 0x00
    Push(c, 0x0u);  // 006E867B push 0x00
    Push(c, 0xD786B4Cu);  // 006E867D push 0xD786B4C
    Push(c, c.eax);  // 006E8682 push eax
    W32(c.esp + 0x40u, 0x4u);  // 006E8683 mov dword ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221C4u), 0x006E8691);  // 006E868B call [0x009221C4]
    c.ecx = R32(0x921FDCu);  // 006E8691 mov ecx, [0x00921FDC]
    W32(c.ecx + 0x950u, c.eax);  // 006E8697 mov [ecx+0x950], eax
    c.esp = c.esp + 0x14u;  // 006E869D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006E86A0 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 006E86A4 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006E86AD);  // 006E86A8 call 0x0011D640
    Push(c, 0x10u);  // 006E86AD push 0x10
    CallAt(c, R32(0x922928u), 0x006E86B5);  // 006E86AF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006E86B5 add esp, 0x04
    if (c.eax != 0) {  // 006E86BA jz 0x006E86D5
        W32(c.eax, 0x7F4AACu);  // 006E86BC mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x6E55F0u);  // 006E86C2 mov dword ptr [eax+0x04], 0x6E55F0
        W32(c.eax + 0x8u, c.esi);  // 006E86C9 mov [eax+0x08], esi
        c.edx = R32(c.esp + 0x8u);  // 006E86CC mov edx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 006E86D0 mov [eax+0x0C], edx
        goto loc_006E86D7;  // 006E86D3 jmp 0x006E86D7
    }
    c.eax = 0u;  // 006E86D5 xor eax, eax
loc_006E86D7:
    Push(c, 0x0u);  // 006E86D7 push 0x00
    Push(c, c.eax);  // 006E86D9 push eax
    Push(c, c.esi);  // 006E86DA push esi
    Push(c, 0x0u);  // 006E86DB push 0x00
    Push(c, 0x0u);  // 006E86DD push 0x00
    Push(c, 0x0u);  // 006E86DF push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E86E7);  // 006E86E1 call [0x0092216C]
    c.eax = R32(c.esp + 0x4Cu);  // 006E86E7 mov eax, [esp+0x4C]
    c.ecx = R32(c.esp + 0x3Cu);  // 006E86EB mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006E86EF add esp, 0x18
    W32(c.eax, c.esi);  // 006E86F2 mov [eax], esi
    c.edi = Pop(c);  // 006E86F4 pop edi
    W32(c.fs_base, c.ecx);  // 006E86F5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E86FC pop esi
    c.esp = c.esp + 0x28u;  // 006E86FD add esp, 0x28
    return Ret(c);  // 006E8700 ret
}

// BroLvl_mons1_WaitReachedWaitNode (006EC450): calls DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetTarget, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_SetWaitNode, ScrWait_NotifyName ("reached_wait_node"), ScrField_fire_sound_IsDefined_MONS1_6DFF00, Scr_Free; sets to 1 the bytes +0x34, +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_WaitReachedWaitNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EC450 push 0xFFFFFFFF
    Push(c, 0x360F93u);  // 006EC452 push 0x360F93
    c.eax = R32(c.fs_base);  // 006EC457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EC45D push eax
    W32(c.fs_base, c.esp);  // 006EC45E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006EC465 sub esp, 0x18
    Push(c, c.ebx);  // 006EC468 push ebx
    Push(c, c.ebp);  // 006EC469 push ebp
    Push(c, c.esi);  // 006EC46A push esi
    c.esi = R32(c.esp + 0x38u);  // 006EC46B mov esi, [esp+0x38]
    c.ebx = 0u;  // 006EC46F xor ebx, ebx
    Push(c, c.edi);  // 006EC471 push edi
    W32(c.esp + 0x3Cu, c.esi);  // 006EC472 mov [esp+0x3C], esi
    W32(c.esp + 0x1Cu, c.ebx);  // 006EC476 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006EC47A mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006EC47E mov [esp+0x24], ebx
    ua = c.esi; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x30u, c.ebx);  // 006EC485 mov [esp+0x30], ebx
    if (ua == ub) goto loc_006EC54B;  // 006EC489 jz 0x006EC54B
    c.ebp = 0u;  // 006EC48F xor ebp, ebp
    c.edi = 0x1u;  // 006EC491 mov edi, 0x01
loc_006EC496:
    c.ecx = R32(c.esp + 0x24u);  // 006EC496 mov ecx, [esp+0x24]
    c.eax = c.edi - 0x1u;  // 006EC49A lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 006EC49F jnb 0x006EC4AA
        c.ecx = R32(c.esp + 0x1Cu);  // 006EC4A1 mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 1;  // 006EC4A5 lea eax, [ecx+ebp*1]
        goto loc_006EC4BE;  // 006EC4A8 jmp 0x006EC4BE
    }
    c.edx = c.edi + 0x3u;  // 006EC4AA lea edx, [edi+0x03]
    Push(c, c.edx);  // 006EC4AD push edx
    Push(c, c.edi);  // 006EC4AE push edi
    c.ecx = c.esp + 0x24u;  // 006EC4AF lea ecx, [esp+0x24]
    CallAt(c, 0x0045C4A0, 0x006EC4B8);  // 006EC4B3 call 0x0045C4A0
    c.eax = R32(c.esp + 0x1Cu);  // 006EC4B8 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp;  // 006EC4BC add eax, ebp
loc_006EC4BE:
    c.ecx = c.esp + 0x14u;  // 006EC4BE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006EC4C2 push ecx
    c.ecx = c.esp + 0x40u;  // 006EC4C3 lea ecx, [esp+0x40]
    W32(c.eax, c.esi);  // 006EC4C7 mov [eax], esi
    c.edi = c.edi + 1u;  // 006EC4C9 inc edi
    c.ebp = c.ebp + 0x4u;  // 006EC4CA add ebp, 0x04
    CallAt(c, 0x00119BE0, 0x006EC4D2);  // 006EC4CD call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 006EC4D5 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006EC4D9 setnz bl
    CallAt(c, 0x0011D640, 0x006EC4E1);  // 006EC4DC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006EC4E3 jz 0x006EC549
        Push(c, 0x82DDA8u);  // 006EC4E5 push 0x82DDA8
        c.ecx = c.esp + 0x14u;  // 006EC4EA lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006EC4F3);  // 006EC4EE call 0x0011EB50
        c.edx = c.esp + 0x18u;  // 006EC4F3 lea edx, [esp+0x18]
        Push(c, c.edx);  // 006EC4F7 push edx
        c.ecx = c.esp + 0x40u;  // 006EC4F8 lea ecx, [esp+0x40]
        W8(c.esp + 0x34u, uint8_t(0x1u));  // 006EC4FC mov byte ptr [esp+0x34], 0x01
        CallAt(c, 0x00119BE0, 0x006EC506);  // 006EC501 call 0x00119BE0
        Push(c, 0x0u);  // 006EC506 push 0x00
        Push(c, 0x0u);  // 006EC508 push 0x00
        c.ecx = c.esp + 0x18u;  // 006EC50A lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006EC50E push ecx
        Push(c, c.eax);  // 006EC50F push eax
        W8(c.esp + 0x40u, uint8_t(0x2u));  // 006EC510 mov byte ptr [esp+0x40], 0x02
        CallAt(c, R32(0x9221D0u), 0x006EC51B);  // 006EC515 call [0x009221D0]
        c.esi = c.eax;  // 006EC51B mov esi, eax
        c.esp = c.esp + 0x10u;  // 006EC51D add esp, 0x10
        c.ecx = c.esp + 0x18u;  // 006EC520 lea ecx, [esp+0x18]
        W32(c.esp + 0x3Cu, c.esi);  // 006EC524 mov [esp+0x3C], esi
        W8(c.esp + 0x30u, uint8_t(0x1u));  // 006EC528 mov byte ptr [esp+0x30], 0x01
        CallAt(c, 0x0011D640, 0x006EC532);  // 006EC52D call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 006EC532 lea ecx, [esp+0x10]
        W8(c.esp + 0x30u, uint8_t(0x0u));  // 006EC536 mov byte ptr [esp+0x30], 0x00
        CallAt(c, 0x0011D640, 0x006EC540);  // 006EC53B call 0x0011D640
        if (c.esi != 0xFFFFFFFFu) goto loc_006EC496;  // 006EC543 jnz 0x006EC496
    }
    c.ebx = 0u;  // 006EC549 xor ebx, ebx
loc_006EC54B:
    c.edx = R32(c.esp + 0x24u);  // 006EC54B mov edx, [esp+0x24]
    c.eax = 0u;  // 006EC54F xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EC553 setnle al
    if (c.eax == c.ebx) goto loc_006EC60B;  // 006EC558 jz 0x006EC60B
    c.esi = 0x1u;  // 006EC55E mov esi, 0x01
loc_006EC563:
    c.eax = R32(c.esp + 0x24u);  // 006EC563 mov eax, [esp+0x24]
    c.ebp = c.esi - 0x1u;  // 006EC567 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 006EC56C jnb 0x006EC577
        c.edx = R32(c.esp + 0x1Cu);  // 006EC56E mov edx, [esp+0x1C]
        c.edi = c.ebx + c.edx * 1;  // 006EC572 lea edi, [ebx+edx*1]
        goto loc_006EC58C;  // 006EC575 jmp 0x006EC58C
    }
    c.eax = c.esi + 0x3u;  // 006EC577 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006EC57A push eax
    Push(c, c.esi);  // 006EC57B push esi
    c.ecx = c.esp + 0x24u;  // 006EC57C lea ecx, [esp+0x24]
    CallAt(c, 0x0045C4A0, 0x006EC585);  // 006EC580 call 0x0045C4A0
    c.ecx = R32(c.esp + 0x1Cu);  // 006EC585 mov ecx, [esp+0x1C]
    c.edi = c.ebx + c.ecx * 1;  // 006EC589 lea edi, [ebx+ecx*1]
loc_006EC58C:
    c.edx = c.esp + 0x18u;  // 006EC58C lea edx, [esp+0x18]
    Push(c, c.edx);  // 006EC590 push edx
    c.ecx = c.edi;  // 006EC591 mov ecx, edi
    CallAt(c, 0x00119C90, 0x006EC598);  // 006EC593 call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x18u;  // 006EC59B lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((ua != ub) ? 1u : 0u));  // 006EC59F setnz byte ptr [esp+0x3C]
    CallAt(c, 0x0011D640, 0x006EC5A9);  // 006EC5A4 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 006EC5A9 mov al, byte ptr [esp+0x3C]
    if ((c.eax & 0xFF) != 0) {  // 006EC5AF jz 0x006EC5F1
        if (c.ebp >= R32(c.esp + 0x24u)) {  // 006EC5B5 jb 0x006EC5CC
            c.eax = c.esi + 0x3u;  // 006EC5B7 lea eax, [esi+0x03]
            Push(c, c.eax);  // 006EC5BA push eax
            Push(c, c.esi);  // 006EC5BB push esi
            c.ecx = c.esp + 0x24u;  // 006EC5BC lea ecx, [esp+0x24]
            CallAt(c, 0x0045C4A0, 0x006EC5C5);  // 006EC5C0 call 0x0045C4A0
            c.ecx = R32(c.esp + 0x1Cu);  // 006EC5C5 mov ecx, [esp+0x1C]
            c.edi = c.ebx + c.ecx * 1;  // 006EC5C9 lea edi, [ebx+ecx*1]
        }
        Push(c, c.edi);  // 006EC5CC push edi
        c.edi = R32(c.esp + 0x3Cu);  // 006EC5CD mov edi, [esp+0x3C]
        Push(c, c.edi);  // 006EC5D1 push edi
        CallAt(c, R32(0x922888u), 0x006EC5D8);  // 006EC5D2 call [0x00922888]
        c.esp = c.esp + 0x8u;  // 006EC5D8 add esp, 0x08
        Push(c, 0x83ABE8u);  // 006EC5DB push 0x83ABE8
        Push(c, c.ecx);  // 006EC5E0 push ecx
        c.eax = c.esp;  // 006EC5E1 mov eax, esp
        W32(c.esp + 0x44u, c.esp);  // 006EC5E3 mov [esp+0x44], esp
        W32(c.eax, c.edi);  // 006EC5E7 mov [eax], edi
        CallAt(c, 0x0011E750, 0x006EC5EE);  // 006EC5E9 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 006EC5EE add esp, 0x08
    }
    c.edi = R32(c.esp + 0x24u);  // 006EC5F1 mov edi, [esp+0x24]
    c.esi = c.esi + 1u;  // 006EC5F5 inc esi
    c.eax = 0u;  // 006EC5F6 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 006EC5F8 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 006EC5FB lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 006EC600 setl al
    if (c.eax != 0) goto loc_006EC563;  // 006EC605 jnz 0x006EC563
loc_006EC60B:
    Push(c, c.ecx);  // 006EC60B push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006EC60C mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 006EC610 mov eax, esp
    c.esi = c.esp + 0x3Cu;  // 006EC612 lea esi, [esp+0x3C]
    W32(c.esp + 0x40u, c.esp);  // 006EC616 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 006EC61A mov [eax], ecx
    CallAt(c, 0x006DFF00, 0x006EC621);  // 006EC61C call 0x006DFF00
    c.eax = R32(c.esp + 0x20u);  // 006EC621 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 006EC625 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006EC62A mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != 0) {  // 006EC632 jz 0x006EC63D
        Push(c, c.eax);  // 006EC634 push eax
        CallAt(c, 0x002F5E10, 0x006EC63A);  // 006EC635 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EC63A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 006EC63D mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 006EC641 pop edi
    c.esi = Pop(c);  // 006EC642 pop esi
    c.ebp = Pop(c);  // 006EC643 pop ebp
    W32(c.fs_base, c.ecx);  // 006EC644 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EC64B pop ebx
    c.esp = c.esp + 0x24u;  // 006EC64C add esp, 0x24
    return Ret(c);  // 006EC64F ret
}

// BroLvl_mons1_Wait_DynArray_Resize_6EDA80 (006EDA80): calls Scr_Wait, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrActor_GetInt_7e8, DynArray_Resize (2 times), the script interface's ScrActor_GetInt_7e8, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_Wait_DynArray_Resize, 0x006264F0, of PIANLUPO)
void BroLvl_mons1_Wait_DynArray_Resize_6EDA80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006EDA80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006EDA86 push 0xFFFFFFFF
    Push(c, 0x36108Fu);  // 006EDA88 push 0x36108F
    Push(c, c.eax);  // 006EDA8D push eax
    W32(c.fs_base, c.esp);  // 006EDA8E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006EDA95 push ebx
    Push(c, c.ebp);  // 006EDA96 push ebp
    Push(c, c.esi);  // 006EDA97 push esi
    Push(c, c.edi);  // 006EDA98 push edi
    c.ecx = R32(c.esp + 0x34u);  // 006EDA99 mov ecx, [esp+0x34]
    c.ebp = 0u;  // 006EDA9D xor ebp, ebp
    W32(c.esp + 0x34u, c.ecx);  // 006EDA9F mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006EDAA3 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006EDAB0 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebp);  // 006EDAB4 mov [esp+0x18], ebp
    if (EvenParity(ua & ub)) {  // 006EDAB8 jnp 0x006EDAC3
        Push(c, c.ecx);  // 006EDABA push ecx
        CallAt(c, 0x0011E4F0, 0x006EDAC0);  // 006EDABB call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006EDAC0 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006EDAC3 mov edx, [esp+0x2C]
    c.ebx = R32(c.esp + 0x24u);  // 006EDAC7 mov ebx, [esp+0x24]
    c.eax = 0u;  // 006EDACB xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 006EDACF setnle al
    if (c.eax == c.ebp) goto loc_006EDBFC;  // 006EDAD4 jz 0x006EDBFC
    c.esi = 0x1u;  // 006EDADA mov esi, 0x01
loc_006EDAE0:
    c.ecx = R32(c.esp + 0x2Cu);  // 006EDAE0 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006EDAE4 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006EDAE9 jb 0x006EDAFD
        c.eax = c.esi + 0x3u;  // 006EDAEB lea eax, [esi+0x03]
        Push(c, c.eax);  // 006EDAEE push eax
        Push(c, c.esi);  // 006EDAEF push esi
        c.ecx = c.esp + 0x2Cu;  // 006EDAF0 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006EDAF9);  // 006EDAF4 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 006EDAF9 mov ebx, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006EDAFD lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 006EDB00 mov eax, edi
    c.eax = R32(c.eax);  // 006EDB02 mov eax, [eax]
    Push(c, c.eax);  // 006EDB04 push eax
    CallAt(c, R32(0x922210u), 0x006EDB0B);  // 006EDB05 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006EDB0B add esp, 0x04
    if (c.eax == 0) goto loc_006EDBE0;  // 006EDB10 jz 0x006EDBE0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x30u)));  // 006EDB16 mov al, byte ptr [esp+0x30]
    if ((c.eax & 0xFF) == 0x1u) {  // 006EDB1C jnz 0x006EDB7C
        c.ecx = R32(c.esp + 0x2Cu);  // 006EDB1E mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 006EDB22 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006EDB27 jb 0x006EDB3E
            c.ecx = c.esi + 0x3u;  // 006EDB29 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006EDB2C push ecx
            Push(c, c.esi);  // 006EDB2D push esi
            c.ecx = c.esp + 0x2Cu;  // 006EDB2E lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x006EDB37);  // 006EDB32 call 0x00015A90
            c.ebx = R32(c.esp + 0x24u);  // 006EDB37 mov ebx, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 006EDB3B lea edi, [ebx+ebp*1]
        }
        c.eax = c.edi;  // 006EDB3E mov eax, edi
        c.edx = R32(c.eax);  // 006EDB40 mov edx, [eax]
        Push(c, c.edx);  // 006EDB42 push edx
        CallAt(c, R32(0x922D10u), 0x006EDB49);  // 006EDB43 call [0x00922D10]
        c.esp = c.esp + 0x4u;  // 006EDB49 add esp, 0x04
        if (c.eax == 0x1u) goto loc_006EDBE0;  // 006EDB4F jz 0x006EDBE0
        c.ecx = R32(c.esp + 0x2Cu);  // 006EDB55 mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 006EDB59 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006EDB5E jb 0x006EDB75
            c.eax = c.esi + 0x3u;  // 006EDB60 lea eax, [esi+0x03]
            Push(c, c.eax);  // 006EDB63 push eax
            Push(c, c.esi);  // 006EDB64 push esi
            c.ecx = c.esp + 0x2Cu;  // 006EDB65 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x006EDB6E);  // 006EDB69 call 0x00015A90
            c.ebx = R32(c.esp + 0x24u);  // 006EDB6E mov ebx, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 006EDB72 lea edi, [ebx+ebp*1]
        }
        c.ecx = R32(c.edi);  // 006EDB75 mov ecx, [edi]
        Push(c, 0x1u);  // 006EDB77 push 0x01
        Push(c, c.ecx);  // 006EDB79 push ecx
        goto loc_006EDBD7;  // 006EDB7A jmp 0x006EDBD7
    }
    if ((c.eax & 0xFF) != 0) goto loc_006EDBE0;  // 006EDB7E jnz 0x006EDBE0
    c.ecx = R32(c.esp + 0x2Cu);  // 006EDB80 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006EDB84 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006EDB89 jb 0x006EDBA0
        c.edx = c.esi + 0x3u;  // 006EDB8B lea edx, [esi+0x03]
        Push(c, c.edx);  // 006EDB8E push edx
        Push(c, c.esi);  // 006EDB8F push esi
        c.ecx = c.esp + 0x2Cu;  // 006EDB90 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006EDB99);  // 006EDB94 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 006EDB99 mov ebx, [esp+0x24]
        c.edi = c.ebx + c.ebp * 1;  // 006EDB9D lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 006EDBA0 mov eax, edi
    c.eax = R32(c.eax);  // 006EDBA2 mov eax, [eax]
    Push(c, c.eax);  // 006EDBA4 push eax
    CallAt(c, R32(0x922D10u), 0x006EDBAB);  // 006EDBA5 call [0x00922D10]
    c.esp = c.esp + 0x4u;  // 006EDBAB add esp, 0x04
    if (c.eax == 0) goto loc_006EDBE0;  // 006EDBB0 jz 0x006EDBE0
    c.ecx = R32(c.esp + 0x2Cu);  // 006EDBB2 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006EDBB6 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006EDBBB jb 0x006EDBD2
        c.ecx = c.esi + 0x3u;  // 006EDBBD lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006EDBC0 push ecx
        Push(c, c.esi);  // 006EDBC1 push esi
        c.ecx = c.esp + 0x2Cu;  // 006EDBC2 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006EDBCB);  // 006EDBC6 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 006EDBCB mov ebx, [esp+0x24]
        c.edi = c.ebx + c.ebp * 1;  // 006EDBCF lea edi, [ebx+ebp*1]
    }
    c.edx = R32(c.edi);  // 006EDBD2 mov edx, [edi]
    Push(c, 0x0u);  // 006EDBD4 push 0x00
    Push(c, c.edx);  // 006EDBD6 push edx
loc_006EDBD7:
    CallAt(c, R32(0x922D14u), 0x006EDBDD);  // 006EDBD7 call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 006EDBDD add esp, 0x08
loc_006EDBE0:
    c.edx = R32(c.esp + 0x2Cu);  // 006EDBE0 mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 006EDBE4 inc esi
    c.ecx = 0u;  // 006EDBE5 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 006EDBE7 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 006EDBEA add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006EDBEF setl cl
    c.eax = c.ecx;  // 006EDBF2 mov eax, ecx
    if (c.eax != 0) goto loc_006EDAE0;  // 006EDBF6 jnz 0x006EDAE0
loc_006EDBFC:
    ua = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006EDBFE mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006EDC06 jz 0x006EDC11
        Push(c, c.ebx);  // 006EDC08 push ebx
        CallAt(c, 0x002F5E10, 0x006EDC0E);  // 006EDC09 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EDC0E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EDC11 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006EDC15 pop edi
    c.esi = Pop(c);  // 006EDC16 pop esi
    c.ebp = Pop(c);  // 006EDC17 pop ebp
    W32(c.fs_base, c.ecx);  // 006EDC18 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EDC1F pop ebx
    c.esp = c.esp + 0xCu;  // 006EDC20 add esp, 0x0C
    return Ret(c);  // 006EDC23 ret
}

// BroLvl_mons1_WaitTill_GetEntArray_event11_windowGuys (006F1D10): calls Scr_WaitTill, Scr_GetEntArray ("event11_windowGuys"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_IsSentient, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the bytes +0x38, +0x0C of an object it holds (the level object for a notify); threads of BroLvl_mons1_RandomBoneHits; in an SEH frame, its script strings released
void BroLvl_mons1_WaitTill_GetEntArray_event11_windowGuys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006F1D10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F1D16 push 0xFFFFFFFF
    Push(c, 0x361538u);  // 006F1D18 push 0x361538
    Push(c, c.eax);  // 006F1D1D push eax
    c.eax = R32(0x921FDCu);  // 006F1D1E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006F1D23 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006F1D2A sub esp, 0x10
    Push(c, c.ebx);  // 006F1D2D push ebx
    Push(c, c.ebp);  // 006F1D2E push ebp
    c.ebx = 0u;  // 006F1D2F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 006F1D33 push esi
    Push(c, c.edi);  // 006F1D34 push edi
    if (ua != ub) {  // 006F1D35 jz 0x006F1D3C
        c.ecx = c.eax + 0x4u;  // 006F1D37 lea ecx, [eax+0x04]
        goto loc_006F1D3E;  // 006F1D3A jmp 0x006F1D3E
    }
    c.ecx = 0u;  // 006F1D3C xor ecx, ecx
loc_006F1D3E:
    c.eax = 0x1C849BD6u;  // 006F1D3E mov eax, 0x1C849BD6
    Push(c, c.eax);  // 006F1D43 push eax
    Push(c, c.ecx);  // 006F1D44 push ecx
    c.ecx = R32(c.ecx);  // 006F1D45 mov ecx, [ecx]
    c.eax = c.esp;  // 006F1D47 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F1D49 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006F1D4D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006F1D54);  // 006F1D4F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006F1D54 add esp, 0x08
    W32(c.esp + 0x14u, c.ebx);  // 006F1D57 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006F1D5B mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006F1D5F mov [esp+0x1C], ebx
    Push(c, 0x81B2F8u);  // 006F1D63 push 0x81B2F8
    c.ecx = c.esp + 0x14u;  // 006F1D68 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 006F1D6C mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x006F1D75);  // 006F1D70 call 0x0011EB50
    Push(c, c.ebx);  // 006F1D75 push ebx
    c.edx = c.esp + 0x18u;  // 006F1D76 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006F1D7A push edx
    c.eax = 0x2D36ED4Eu;  // 006F1D7B mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006F1D80 push eax
    c.eax = c.esp + 0x1Cu;  // 006F1D81 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006F1D85 push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006F1D86 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x006F1D90);  // 006F1D8B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006F1D90 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006F1D93 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006F1D97 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006F1DA0);  // 006F1D9B call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006F1DA0 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 006F1DA4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006F1DA8 setnle al
    if (c.eax == c.ebx) goto loc_006F1EB0;  // 006F1DAD jz 0x006F1EB0
    c.edi = 0u;  // 006F1DB3 xor edi, edi
    c.esi = 0x1u;  // 006F1DB5 mov esi, 0x01
    c.ebx = c.ebx;  // 006F1DBA lea ebx, [ebx]
loc_006F1DC0:
    c.ebp = c.esi - 0x1u;  // 006F1DC0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006F1DC5 jnb 0x006F1DD0
        c.ecx = R32(c.esp + 0x14u);  // 006F1DC7 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 006F1DCB lea eax, [edi+ecx*1]
        goto loc_006F1DE4;  // 006F1DCE jmp 0x006F1DE4
    }
    c.edx = c.esi + 0x3u;  // 006F1DD0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006F1DD3 push edx
    Push(c, c.esi);  // 006F1DD4 push esi
    c.ecx = c.esp + 0x1Cu;  // 006F1DD5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006F1DDE);  // 006F1DD9 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006F1DDE mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006F1DE2 add eax, edi
loc_006F1DE4:
    c.eax = R32(c.eax);  // 006F1DE4 mov eax, [eax]
    Push(c, c.eax);  // 006F1DE6 push eax
    CallAt(c, R32(0x922210u), 0x006F1DED);  // 006F1DE7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006F1DED add esp, 0x04
    if (c.eax == 0) goto loc_006F1E96;  // 006F1DF2 jz 0x006F1E96
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 006F1DFC jnb 0x006F1E07
        c.ecx = R32(c.esp + 0x14u);  // 006F1DFE mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 006F1E02 lea eax, [edi+ecx*1]
        goto loc_006F1E1B;  // 006F1E05 jmp 0x006F1E1B
    }
    c.edx = c.esi + 0x3u;  // 006F1E07 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006F1E0A push edx
    Push(c, c.esi);  // 006F1E0B push esi
    c.ecx = c.esp + 0x1Cu;  // 006F1E0C lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006F1E15);  // 006F1E10 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006F1E15 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006F1E19 add eax, edi
loc_006F1E1B:
    c.eax = R32(c.eax);  // 006F1E1B mov eax, [eax]
    Push(c, c.eax);  // 006F1E1D push eax
    CallAt(c, R32(0x922220u), 0x006F1E24);  // 006F1E1E call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006F1E24 add esp, 0x04
    if (c.eax == 0) goto loc_006F1E96;  // 006F1E29 jz 0x006F1E96
    ua = c.ebp; ub = R32(c.esp + 0x1Cu);
    c.xmm[0] = X86Xmm{};  // 006F1E2F xorps xmm0, xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006F1E32 movss [esp+0x10], xmm0
    if (ua < ub) {  // 006F1E38 jnb 0x006F1E43
        c.ecx = R32(c.esp + 0x14u);  // 006F1E3A mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 006F1E3E lea eax, [edi+ecx*1]
        goto loc_006F1E57;  // 006F1E41 jmp 0x006F1E57
    }
    c.edx = c.esi + 0x3u;  // 006F1E43 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006F1E46 push edx
    Push(c, c.esi);  // 006F1E47 push esi
    c.ecx = c.esp + 0x1Cu;  // 006F1E48 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006F1E51);  // 006F1E4C call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006F1E51 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006F1E55 add eax, edi
loc_006F1E57:
    c.ebp = R32(c.eax);  // 006F1E57 mov ebp, [eax]
    Push(c, 0x14u);  // 006F1E59 push 0x14
    CallAt(c, R32(0x922928u), 0x006F1E61);  // 006F1E5B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F1E61 add esp, 0x04
    if (c.eax != c.ebx) {  // 006F1E66 jz 0x006F1E85
        c.ecx = R32(c.esp + 0x10u);  // 006F1E68 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F8FA0u);  // 006F1E6C mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x6ED1D0u);  // 006F1E72 mov dword ptr [eax+0x04], 0x6ED1D0
        W32(c.eax + 0x8u, c.ebp);  // 006F1E79 mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 006F1E7C mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ecx);  // 006F1E80 mov [eax+0x10], ecx
        goto loc_006F1E87;  // 006F1E83 jmp 0x006F1E87
    }
    c.eax = 0u;  // 006F1E85 xor eax, eax
loc_006F1E87:
    Push(c, c.ebx);  // 006F1E87 push ebx
    Push(c, c.eax);  // 006F1E88 push eax
    Push(c, c.ebp);  // 006F1E89 push ebp
    Push(c, c.ebx);  // 006F1E8A push ebx
    Push(c, c.ebx);  // 006F1E8B push ebx
    Push(c, c.ebx);  // 006F1E8C push ebx
    CallAt(c, R32(0x92216Cu), 0x006F1E93);  // 006F1E8D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006F1E93 add esp, 0x18
loc_006F1E96:
    c.ecx = R32(c.esp + 0x1Cu);  // 006F1E96 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006F1E9A inc esi
    c.eax = 0u;  // 006F1E9B xor eax, eax
    c.edi = c.edi + 0x4u;  // 006F1E9D add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006F1EA0 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006F1EA5 setl al
    if (c.eax != c.ebx) goto loc_006F1DC0;  // 006F1EAA jnz 0x006F1DC0
loc_006F1EB0:
    c.eax = R32(c.esp + 0x14u);  // 006F1EB0 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006F1EB6 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 006F1EBE jz 0x006F1EC9
        Push(c, c.eax);  // 006F1EC0 push eax
        CallAt(c, 0x002F5E10, 0x006F1EC6);  // 006F1EC1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F1EC6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 006F1EC9 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 006F1ECD pop edi
    c.esi = Pop(c);  // 006F1ECE pop esi
    c.ebp = Pop(c);  // 006F1ECF pop ebp
    W32(c.fs_base, c.ecx);  // 006F1ED0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F1ED7 pop ebx
    c.esp = c.esp + 0x1Cu;  // 006F1ED8 add esp, 0x1C
    return Ret(c);  // 006F1EDB ret
}

// BroLvl_mons1_CreateThread_Wait_MON_E03L01_CAS_WhatTheHel (006F6D6D): calls the script interface's Scr_CreateThread, Scr_Wait, ScrIface_Jump9E8 ("MON_E03L01_CAS_WhatTheHel"), ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_PlaySoundWithNotify, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_mons1_CreateThread_Wait_MON_E03L01_CAS_WhatTheHel(X86Context& c) {
    uint32_t ua = 0;
    c.eax = 0u;  // 006F6D6D xor eax, eax
    c.edx = R32(c.esp + 0x10u);  // 006F6D6F mov edx, [esp+0x10]
    Push(c, 0x0u);  // 006F6D73 push 0x00
    Push(c, c.eax);  // 006F6D75 push eax
    Push(c, c.edx);  // 006F6D76 push edx
    Push(c, 0x0u);  // 006F6D77 push 0x00
    Push(c, 0x0u);  // 006F6D79 push 0x00
    Push(c, 0x0u);  // 006F6D7B push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6D83);  // 006F6D7D call [0x0092216C]
    Push(c, 0x40800000u);  // 006F6D83 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x006F6D8D);  // 006F6D88 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 006F6D8D add esp, 0x1C
    Push(c, 0x81B5C4u);  // 006F6D90 push 0x81B5C4
    c.ecx = c.esp + 0x24u;  // 006F6D95 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006F6D9E);  // 006F6D99 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F6D9E mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 006F6DA3 mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 006F6DA9 push eax
    W32(c.esp + 0x4Cu, 0x1Cu);  // 006F6DAA mov dword ptr [esp+0x4C], 0x1C
    CallAt(c, 0x0011DB20, 0x006F6DB7);  // 006F6DB2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F6DB7 add esp, 0x04
    if (c.eax == 0) {  // 006F6DBC jnz 0x006F6DC3
        c.eax = 0x922E94u;  // 006F6DBE mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F6DC3 push 0x2D315AF3
    c.ecx = c.eax;  // 006F6DC8 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F6DCF);  // 006F6DCA call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 006F6DCF mov ecx, [eax+0x08]
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.eax);  // 006F6DD4 mov [esp+0x1C], eax
    if (int32_t(ua) != 0) {  // 006F6DD8 jbe 0x006F6DDE
        c.eax = R32(c.eax);  // 006F6DDA mov eax, [eax]
        goto loc_006F6DEF;  // 006F6DDC jmp 0x006F6DEF
    }
    Push(c, 0x4u);  // 006F6DDE push 0x04
    Push(c, 0x1u);  // 006F6DE0 push 0x01
    c.ecx = c.eax;  // 006F6DE2 mov ecx, eax
    CallAt(c, 0x00015A90, 0x006F6DE9);  // 006F6DE4 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 006F6DE9 mov ecx, [esp+0x1C]
    c.eax = R32(c.ecx);  // 006F6DED mov eax, [ecx]
loc_006F6DEF:
    c.eax = R32(c.eax);  // 006F6DEF mov eax, [eax]
    Push(c, 0x0u);  // 006F6DF1 push 0x00
    Push(c, 0xF7458E42u);  // 006F6DF3 push 0xF7458E42
    c.edx = c.esp + 0x28u;  // 006F6DF8 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006F6DFC push edx
    Push(c, c.eax);  // 006F6DFD push eax
    CallAt(c, R32(0x92220Cu), 0x006F6E04);  // 006F6DFE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006F6E04 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 006F6E07 lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.esi);  // 006F6E0B mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F6E14);  // 006F6E0F call 0x0011D640
    Push(c, 0x41200000u);  // 006F6E14 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x006F6E1E);  // 006F6E19 call 0x0011E4F0
    Push(c, 0xCu);  // 006F6E1E push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6E26);  // 006F6E20 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 006F6E26 add esp, 0x08
    ua = c.eax;
    c.esi = 0x6DECD0u;  // 006F6E2B mov esi, 0x6DECD0
    if (ua != 0) {  // 006F6E30 jz 0x006F6E40
        W32(c.eax, 0x7F5BA0u);  // 006F6E32 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.esi);  // 006F6E38 mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.ebp);  // 006F6E3B mov [eax+0x08], ebp
        goto loc_006F6E42;  // 006F6E3E jmp 0x006F6E42
    }
    c.eax = 0u;  // 006F6E40 xor eax, eax
loc_006F6E42:
    Push(c, 0x0u);  // 006F6E42 push 0x00
    Push(c, c.eax);  // 006F6E44 push eax
    Push(c, c.ebp);  // 006F6E45 push ebp
    Push(c, 0x0u);  // 006F6E46 push 0x00
    Push(c, 0x0u);  // 006F6E48 push 0x00
    Push(c, 0x0u);  // 006F6E4A push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6E52);  // 006F6E4C call [0x0092216C]
    Push(c, 0xCu);  // 006F6E52 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6E5A);  // 006F6E54 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006F6E5A add esp, 0x1C
    if (c.eax != 0) {  // 006F6E5F jz 0x006F6E6F
        W32(c.eax, 0x7F5BA0u);  // 006F6E61 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.esi);  // 006F6E67 mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.ebx);  // 006F6E6A mov [eax+0x08], ebx
        goto loc_006F6E71;  // 006F6E6D jmp 0x006F6E71
    }
    c.eax = 0u;  // 006F6E6F xor eax, eax
loc_006F6E71:
    Push(c, 0x0u);  // 006F6E71 push 0x00
    Push(c, c.eax);  // 006F6E73 push eax
    Push(c, c.ebx);  // 006F6E74 push ebx
    Push(c, 0x0u);  // 006F6E75 push 0x00
    Push(c, 0x0u);  // 006F6E77 push 0x00
    Push(c, 0x0u);  // 006F6E79 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6E81);  // 006F6E7B call [0x0092216C]
    Push(c, 0xCu);  // 006F6E81 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6E89);  // 006F6E83 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006F6E89 add esp, 0x1C
    if (c.eax != 0) {  // 006F6E8E jz 0x006F6EA2
        c.ecx = R32(c.esp + 0x24u);  // 006F6E90 mov ecx, [esp+0x24]
        W32(c.eax, 0x7F5BA0u);  // 006F6E94 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.esi);  // 006F6E9A mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.ecx);  // 006F6E9D mov [eax+0x08], ecx
        goto loc_006F6EA4;  // 006F6EA0 jmp 0x006F6EA4
    }
    c.eax = 0u;  // 006F6EA2 xor eax, eax
loc_006F6EA4:
    c.edx = R32(c.esp + 0x24u);  // 006F6EA4 mov edx, [esp+0x24]
    Push(c, 0x0u);  // 006F6EA8 push 0x00
    Push(c, c.eax);  // 006F6EAA push eax
    Push(c, c.edx);  // 006F6EAB push edx
    Push(c, 0x0u);  // 006F6EAC push 0x00
    Push(c, 0x0u);  // 006F6EAE push 0x00
    Push(c, 0x0u);  // 006F6EB0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6EB8);  // 006F6EB2 call [0x0092216C]
    Push(c, 0xCu);  // 006F6EB8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6EC0);  // 006F6EBA call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006F6EC0 add esp, 0x1C
    if (c.eax != 0) {  // 006F6EC5 jz 0x006F6ED5
        W32(c.eax, 0x7F5BA0u);  // 006F6EC7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.esi);  // 006F6ECD mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.edi);  // 006F6ED0 mov [eax+0x08], edi
        goto loc_006F6ED7;  // 006F6ED3 jmp 0x006F6ED7
    }
    c.eax = 0u;  // 006F6ED5 xor eax, eax
loc_006F6ED7:
    Push(c, 0x0u);  // 006F6ED7 push 0x00
    Push(c, c.eax);  // 006F6ED9 push eax
    Push(c, c.edi);  // 006F6EDA push edi
    Push(c, 0x0u);  // 006F6EDB push 0x00
    Push(c, 0x0u);  // 006F6EDD push 0x00
    Push(c, 0x0u);  // 006F6EDF push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6EE7);  // 006F6EE1 call [0x0092216C]
    Push(c, 0xCu);  // 006F6EE7 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6EEF);  // 006F6EE9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006F6EEF add esp, 0x1C
    if (c.eax != 0) {  // 006F6EF4 jz 0x006F6F08
        c.ecx = R32(c.esp + 0x10u);  // 006F6EF6 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F5BA0u);  // 006F6EFA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.esi);  // 006F6F00 mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.ecx);  // 006F6F03 mov [eax+0x08], ecx
        goto loc_006F6F0A;  // 006F6F06 jmp 0x006F6F0A
    }
    c.eax = 0u;  // 006F6F08 xor eax, eax
loc_006F6F0A:
    c.edx = R32(c.esp + 0x10u);  // 006F6F0A mov edx, [esp+0x10]
    Push(c, 0x0u);  // 006F6F0E push 0x00
    Push(c, c.eax);  // 006F6F10 push eax
    Push(c, c.edx);  // 006F6F11 push edx
    Push(c, 0x0u);  // 006F6F12 push 0x00
    Push(c, 0x0u);  // 006F6F14 push 0x00
    Push(c, 0x0u);  // 006F6F16 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6F1E);  // 006F6F18 call [0x0092216C]
    c.ecx = R32(c.esp + 0x58u);  // 006F6F1E mov ecx, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 006F6F22 add esp, 0x18
    c.edi = Pop(c);  // 006F6F25 pop edi
    c.esi = Pop(c);  // 006F6F26 pop esi
    c.ebp = Pop(c);  // 006F6F27 pop ebp
    W32(c.fs_base, c.ecx);  // 006F6F28 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F6F2F pop ebx
    c.esp = c.esp + 0x3Cu;  // 006F6F30 add esp, 0x3C
    return Ret(c);  // 006F6F33 ret
}

// Bro_mons1_rail__event3_reactionDialogue (006F7960): calls Scr_HashName ("mons1_rail::event3_reactionDialogue"), the script interface's GScr_GetEntVar, ScrCall_ScrEnt_GetScriptNoteworthy, Scr_HashScriptString, BroLvl_mons1_GetEntKey2D315AF3 ("MON_E04L03_HAW_Left", "MON_E04L04_HAW_Right", "MON_E04L07g_HAW_Watchyour", "MON_E04L07i_HAW_Watchyour" ...), BroLvl_prologue_DynArray_At_Resize, Scr_Wait ("MON_E04L07l_HAW_Krautsint", "MON_E04L07m_HAW_Watchthos", "MON_E03LAC_HAW_Castillowa"), Scr_Wait, Scr_StartThread_ent_str_PROLOGUE, Scr_Wait, the script interface's GScr_Delete; sets to 1 the bytes +0x2C, +0x0C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void Bro_mons1_rail__event3_reactionDialogue(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F7960 push 0xFFFFFFFF
    Push(c, 0x361C21u);  // 006F7962 push 0x361C21
    c.eax = R32(c.fs_base);  // 006F7967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F796D push eax
    W32(c.fs_base, c.esp);  // 006F796E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006F7975 sub esp, 0x14
    Push(c, c.esi);  // 006F7978 push esi
    Push(c, c.edi);  // 006F7979 push edi
    Push(c, 0x0u);  // 006F797A push 0x00
    c.ecx = c.esp + 0xCu;  // 006F797C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x006F7985);  // 006F7980 call 0x0011D5D0
    c.eax = c.esp + 0x10u;  // 006F7985 lea eax, [esp+0x10]
    Push(c, 0x81B908u);  // 006F7989 push 0x81B908
    Push(c, c.eax);  // 006F798E push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006F798F mov dword ptr [esp+0x2C], 0x00
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 006F7997 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D890, 0x006F79A1);  // 006F799C call 0x0011D890
    c.eax = R32(c.eax);  // 006F79A1 mov eax, [eax]
    c.edi = R32(c.esp + 0x34u);  // 006F79A3 mov edi, [esp+0x34]
    Push(c, c.eax);  // 006F79A7 push eax
    Push(c, 0xE2A210CFu);  // 006F79A8 push 0xE2A210CF
    Push(c, c.edi);  // 006F79AD push edi
    CallAt(c, R32(0x9221C0u), 0x006F79B4);  // 006F79AE call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 006F79B4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006F79B7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006F79BB push ecx
    c.ecx = c.esp + 0x30u;  // 006F79BC lea ecx, [esp+0x30]
    CallAt(c, 0x0011A0D0, 0x006F79C5);  // 006F79C0 call 0x0011A0D0
    Push(c, c.eax);  // 006F79C5 push eax
    c.edx = c.esp + 0x18u;  // 006F79C6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006F79CA push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006F79CB mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D8B0, 0x006F79D5);  // 006F79D0 call 0x0011D8B0
    c.esi = R32(c.eax);  // 006F79D5 mov esi, [eax]
    c.esp = c.esp + 0x8u;  // 006F79D7 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006F79DA lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 006F79DE mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x006F79E8);  // 006F79E3 call 0x0011D640
    if (c.esi == 0xA2D79B09u) {  // 006F79EE jnz 0x006F79FA
        Push(c, 0x81B8F4u);  // 006F79F0 push 0x81B8F4
        goto loc_006F7AFB;  // 006F79F5 jmp 0x006F7AFB
    }
    if (c.esi == 0x5B1566C0u) {  // 006F7A00 jnz 0x006F7A0C
        Push(c, 0x81B8DCu);  // 006F7A02 push 0x81B8DC
        goto loc_006F7AFB;  // 006F7A07 jmp 0x006F7AFB
    }
    if (c.esi == 0xC0B7ECA1u) {  // 006F7A12 jnz 0x006F7A1E
        Push(c, 0x81B8C0u);  // 006F7A14 push 0x81B8C0
        goto loc_006F7AFB;  // 006F7A19 jmp 0x006F7AFB
    }
    if (c.esi == 0x171B93CCu) {  // 006F7A24 jnz 0x006F7A30
        Push(c, 0x81B8A4u);  // 006F7A26 push 0x81B8A4
        goto loc_006F7AFB;  // 006F7A2B jmp 0x006F7AFB
    }
    if (c.esi == 0x5702D49u) {  // 006F7A36 jnz 0x006F7A42
        Push(c, 0x81B88Cu);  // 006F7A38 push 0x81B88C
        goto loc_006F7AFB;  // 006F7A3D jmp 0x006F7AFB
    }
    if (c.esi == 0xD667F4D9u) {  // 006F7A48 jnz 0x006F7A54
        Push(c, 0x81B870u);  // 006F7A4A push 0x81B870
        goto loc_006F7AFB;  // 006F7A4F jmp 0x006F7AFB
    }
    if (c.esi == 0xCD189CCEu) {  // 006F7A5A jnz 0x006F7A66
        Push(c, 0x81B854u);  // 006F7A5C push 0x81B854
        goto loc_006F7AFB;  // 006F7A61 jmp 0x006F7AFB
    }
    if (c.esi == 0xEAF2050Du) {  // 006F7A6C jnz 0x006F7A78
        Push(c, 0x81B838u);  // 006F7A6E push 0x81B838
        goto loc_006F7AFB;  // 006F7A73 jmp 0x006F7AFB
    }
    if (c.esi == 0xF83A177Fu) {  // 006F7A7E jnz 0x006F7A87
        Push(c, 0x81B81Cu);  // 006F7A80 push 0x81B81C
        goto loc_006F7AFB;  // 006F7A85 jmp 0x006F7AFB
    }
    if (c.esi == 0x17764782u) {  // 006F7A8D jnz 0x006F7ACC
        Push(c, 0x81B800u);  // 006F7A8F push 0x81B800
        c.ecx = c.esp + 0xCu;  // 006F7A94 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011DD20, 0x006F7A9D);  // 006F7A98 call 0x0011DD20
        Push(c, 0x0u);  // 006F7A9D push 0x00
        Push(c, c.ecx);  // 006F7A9F push ecx
        c.ecx = R32(0x921FDCu);  // 006F7AA0 mov ecx, [0x00921FDC]
        c.edx = R32(c.ecx + 0x9CCu);  // 006F7AA6 mov edx, [ecx+0x9CC]
        c.eax = c.esp;  // 006F7AAC mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 006F7AAE mov [esp+0x20], esp
        W32(c.eax, c.edx);  // 006F7AB2 mov [eax], edx
        CallAt(c, 0x006F31C0, 0x006F7AB9);  // 006F7AB4 call 0x006F31C0
        c.esp = c.esp + 0x4u;  // 006F7AB9 add esp, 0x04
        c.ecx = c.eax;  // 006F7ABC mov ecx, eax
        CallAt(c, 0x0045CB70, 0x006F7AC3);  // 006F7ABE call 0x0045CB70
        c.esi = R32(c.eax);  // 006F7AC3 mov esi, [eax]
        c.eax = R32(0x921FDCu);  // 006F7AC5 mov eax, [0x00921FDC]
        goto loc_006F7B0F;  // 006F7ACA jmp 0x006F7B0F
    }
    if (c.esi == 0x48987AF8u) {  // 006F7AD2 jnz 0x006F7ADB
        Push(c, 0x81B7E4u);  // 006F7AD4 push 0x81B7E4
        goto loc_006F7AFB;  // 006F7AD9 jmp 0x006F7AFB
    }
    if (c.esi == 0x7D566EB2u) {  // 006F7AE1 jnz 0x006F7AEA
        Push(c, 0x81B7C8u);  // 006F7AE3 push 0x81B7C8
        goto loc_006F7AFB;  // 006F7AE8 jmp 0x006F7AFB
    }
    if (c.esi != 0xDB3B5ED5u) goto loc_006F7B8B;  // 006F7AF0 jnz 0x006F7B8B
    Push(c, 0x81B7ACu);  // 006F7AF6 push 0x81B7AC
loc_006F7AFB:
    c.ecx = c.esp + 0xCu;  // 006F7AFB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011DD20, 0x006F7B04);  // 006F7AFF call 0x0011DD20
    c.eax = R32(0x921FDCu);  // 006F7B04 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0xA78u);  // 006F7B09 mov esi, [eax+0xA78]
loc_006F7B0F:
    if (c.esi != R32(c.eax + 0xA88u)) goto loc_006F7B57;  // 006F7B15 jnz 0x006F7B57
    SetLow8(c.eax, uint32_t(R8(c.eax + 0xA30u)));  // 006F7B17 mov al, byte ptr [eax+0xA30]
    if ((c.eax & 0xFF) == 0) goto loc_006F7B42;  // 006F7B1F jz 0x006F7B42
    W8(c.esp + 0xCu, uint8_t(0x1u));  // 006F7B21 mov byte ptr [esp+0x0C], 0x01
loc_006F7B26:
    Push(c, 0x3DCCCCCDu);  // 006F7B26 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F7B30);  // 006F7B2B call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006F7B30 mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA30u)));  // 006F7B35 mov cl, byte ptr [eax+0xA30]
    c.esp = c.esp + 0x4u;  // 006F7B3B add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_006F7B26;  // 006F7B40 jnz 0x006F7B26
loc_006F7B42:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 006F7B42 mov al, byte ptr [esp+0x0C]
    if ((c.eax & 0xFF) == 0) goto loc_006F7B57;  // 006F7B48 jz 0x006F7B57
    Push(c, 0x3F000000u);  // 006F7B4A push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006F7B54);  // 006F7B4F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006F7B54 add esp, 0x04
loc_006F7B57:
    c.ecx = c.esp + 0x8u;  // 006F7B57 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006F7B5B push ecx
    Push(c, c.ecx);  // 006F7B5C push ecx
    c.eax = c.esp;  // 006F7B5D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006F7B5F mov [esp+0x20], esp
    Push(c, 0x6D4040u);  // 006F7B63 push 0x6D4040
    Push(c, 0x0u);  // 006F7B68 push 0x00
    Push(c, 0x0u);  // 006F7B6A push 0x00
    Push(c, 0x0u);  // 006F7B6C push 0x00
    Push(c, 0x0u);  // 006F7B6E push 0x00
    W32(c.eax, c.esi);  // 006F7B70 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x006F7B77);  // 006F7B72 call 0x0045A7C0
    Push(c, 0x3E800000u);  // 006F7B77 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006F7B81);  // 006F7B7C call 0x0011E4F0
    Push(c, c.edi);  // 006F7B81 push edi
    CallAt(c, R32(0x922540u), 0x006F7B88);  // 006F7B82 call [0x00922540]
    c.esp = c.esp + 0x24u;  // 006F7B88 add esp, 0x24
loc_006F7B8B:
    c.ecx = c.esp + 0x8u;  // 006F7B8B lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006F7B8F mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F7B9C);  // 006F7B97 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006F7B9C mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 006F7BA0 pop edi
    W32(c.fs_base, c.ecx);  // 006F7BA1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006F7BA8 pop esi
    c.esp = c.esp + 0x20u;  // 006F7BA9 add esp, 0x20
    return Ret(c);  // 006F7BAC ret
}

// BroLvl_mons1_Event5MortarRunWall (006FCA90): calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), the script interface's GScr_GetEntArray ("event5_mortarRun_mortarWall"), Scr_StartThread_ent_ent_hash_i_i_i_f_f_PROLOGUE, Scr_WaitTill, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x8FF01D8D); threads of BroScr_PathMoverFromTargetChain; in an SEH frame, its script strings released
void BroLvl_mons1_Event5MortarRunWall(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006FCA90 push 0xFFFFFFFF
    Push(c, 0x361FEDu);  // 006FCA92 push 0x361FED
    c.eax = R32(c.fs_base);  // 006FCA97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FCA9D push eax
    W32(c.fs_base, c.esp);  // 006FCA9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006FCAA5 sub esp, 0x28
    Push(c, c.esi);  // 006FCAA8 push esi
    c.esi = R32(0x921FDCu);  // 006FCAA9 mov esi, [0x00921FDC]
    Push(c, c.edi);  // 006FCAAF push edi
    c.eax = c.esp + 0x8u;  // 006FCAB0 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006FCAB4 push eax
    c.ecx = c.esp + 0x10u;  // 006FCAB5 lea ecx, [esp+0x10]
    c.esi = c.esi + 0x2E8u;  // 006FCAB9 add esi, 0x2E8
    Push(c, c.ecx);  // 006FCABF push ecx
    c.edi = 0x915CD135u;  // 006FCAC0 mov edi, 0x915CD135
    c.ecx = c.esi;  // 006FCAC5 mov ecx, esi
    W32(c.esp + 0x10u, c.edi);  // 006FCAC7 mov [esp+0x10], edi
    CallAt(c, 0x0045E6D0, 0x006FCAD0);  // 006FCACB call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FCAD0 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006FCAD3 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006FCAD9 jnz 0x006FCAFC
        c.edx = R32(0x922EC0u);  // 006FCADB mov edx, [0x00922EC0]
        c.eax = c.esp + 0x28u;  // 006FCAE1 lea eax, [esp+0x28]
        Push(c, c.eax);  // 006FCAE5 push eax
        c.ecx = c.esp + 0x24u;  // 006FCAE6 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 006FCAEA push ecx
        c.ecx = c.esi;  // 006FCAEB mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 006FCAED mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.edx);  // 006FCAF1 mov [esp+0x34], edx
        CallAt(c, 0x004608A0, 0x006FCAFA);  // 006FCAF5 call 0x004608A0
        c.eax = R32(c.eax);  // 006FCAFA mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x0u);  // 006FCAFC mov dword ptr [eax+0x0C], 0x00
    c.esi = R32(0x921FDCu);  // 006FCB03 mov esi, [0x00921FDC]
    c.edx = c.esp + 0xCu;  // 006FCB09 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006FCB0D push edx
    c.eax = c.esp + 0xCu;  // 006FCB0E lea eax, [esp+0x0C]
    c.esi = c.esi + 0x208u;  // 006FCB12 add esi, 0x208
    Push(c, c.eax);  // 006FCB18 push eax
    c.ecx = c.esi;  // 006FCB19 mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 006FCB1B mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x006FCB24);  // 006FCB1F call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FCB24 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x8u);  // 006FCB27 mov eax, [esp+0x08]
    if (c.eax == c.ecx) {  // 006FCB2D jnz 0x006FCB50
        c.ecx = R32(0x922EC0u);  // 006FCB2F mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x28u;  // 006FCB35 lea edx, [esp+0x28]
        Push(c, c.edx);  // 006FCB39 push edx
        c.eax = c.esp + 0x24u;  // 006FCB3A lea eax, [esp+0x24]
        W32(c.esp + 0x30u, c.ecx);  // 006FCB3E mov [esp+0x30], ecx
        Push(c, c.eax);  // 006FCB42 push eax
        c.ecx = c.esi;  // 006FCB43 mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 006FCB45 mov [esp+0x30], edi
        CallAt(c, 0x004608A0, 0x006FCB4E);  // 006FCB49 call 0x004608A0
        c.eax = R32(c.eax);  // 006FCB4E mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x2u);  // 006FCB50 mov dword ptr [eax+0x0C], 0x02
    c.esi = R32(0x921FDCu);  // 006FCB57 mov esi, [0x00921FDC]
    c.ecx = c.esp + 0xCu;  // 006FCB5D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006FCB61 push ecx
    c.edx = c.esp + 0xCu;  // 006FCB62 lea edx, [esp+0x0C]
    c.esi = c.esi + 0x71Cu;  // 006FCB66 add esi, 0x71C
    Push(c, c.edx);  // 006FCB6C push edx
    c.ecx = c.esi;  // 006FCB6D mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 006FCB6F mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x006FCB78);  // 006FCB73 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FCB78 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x8u);  // 006FCB7B mov eax, [esp+0x08]
    if (c.eax == c.ecx) {  // 006FCB81 jnz 0x006FCBA3
        c.eax = R32(0x922EC0u);  // 006FCB83 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x28u;  // 006FCB88 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 006FCB8C push ecx
        c.edx = c.esp + 0x24u;  // 006FCB8D lea edx, [esp+0x24]
        Push(c, c.edx);  // 006FCB91 push edx
        c.ecx = c.esi;  // 006FCB92 mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 006FCB94 mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.eax);  // 006FCB98 mov [esp+0x34], eax
        CallAt(c, 0x004608A0, 0x006FCBA1);  // 006FCB9C call 0x004608A0
        c.eax = R32(c.eax);  // 006FCBA1 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x0u);  // 006FCBA3 mov dword ptr [eax+0x0C], 0x00
    c.ecx = R32(0x921FDCu);  // 006FCBAA mov ecx, [0x00921FDC]
    Push(c, 0x7F7C7Cu);  // 006FCBB0 push 0x7F7C7C
    c.eax = c.esp + 0x10u;  // 006FCBB5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FCBB9 push eax
    c.ecx = c.ecx + 0x488u;  // 006FCBBA add ecx, 0x488
    W32(c.esp + 0x14u, c.edi);  // 006FCBC0 mov [esp+0x14], edi
    CallAt(c, 0x00461120, 0x006FCBC9);  // 006FCBC4 call 0x00461120
    c.ecx = c.eax;  // 006FCBC9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FCBD0);  // 006FCBCB call 0x0011DD20
    Push(c, 0x81BCE8u);  // 006FCBD0 push 0x81BCE8
    c.ecx = c.esp + 0xCu;  // 006FCBD5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006FCBDE);  // 006FCBD9 call 0x0011EB50
    Push(c, 0x0u);  // 006FCBDE push 0x00
    Push(c, 0x0u);  // 006FCBE0 push 0x00
    Push(c, 0x0u);  // 006FCBE2 push 0x00
    c.ecx = c.esp + 0x14u;  // 006FCBE4 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006FCBE8 push 0xD786B4C
    Push(c, c.ecx);  // 006FCBED push ecx
    W32(c.esp + 0x4Cu, 0x0u);  // 006FCBEE mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006FCBFC);  // 006FCBF6 call [0x009221C4]
    c.esi = c.eax;  // 006FCBFC mov esi, eax
    c.esp = c.esp + 0x14u;  // 006FCBFE add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006FCC01 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.esi);  // 006FCC05 mov [esp+0x20], esi
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 006FCC09 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006FCC16);  // 006FCC11 call 0x0011D640
    Push(c, c.esi);  // 006FCC16 push esi
    CallAt(c, R32(0x922214u), 0x006FCC1D);  // 006FCC17 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006FCC1D add esp, 0x04
    if (c.eax == 0) goto loc_006FCCD6;  // 006FCC22 jz 0x006FCCD6
    c.eax = R32(0x921FDCu);  // 006FCC28 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006FCC2F jz 0x006FCC36
        c.ecx = c.eax + 0x4u;  // 006FCC31 lea ecx, [eax+0x04]
        goto loc_006FCC38;  // 006FCC34 jmp 0x006FCC38
    }
    c.ecx = 0u;  // 006FCC36 xor ecx, ecx
loc_006FCC38:
    LoadSS(c, 0, R32(0x83F1FCu));  // 006FCC38 movss xmm0, dword ptr [0x0083F1FC]
    c.edx = c.esp + 0xCu;  // 006FCC40 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006FCC44 push edx
    c.eax = c.esp + 0xCu;  // 006FCC45 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006FCC49 push eax
    c.edx = c.esp + 0x18u;  // 006FCC4A lea edx, [esp+0x18]
    Push(c, c.edx);  // 006FCC4E push edx
    c.eax = c.esp + 0x20u;  // 006FCC4F lea eax, [esp+0x20]
    Push(c, c.eax);  // 006FCC53 push eax
    c.edx = c.esp + 0x28u;  // 006FCC54 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006FCC58 push edx
    c.eax = c.esp + 0x30u;  // 006FCC59 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006FCC5D push eax
    c.edx = c.esp + 0x38u;  // 006FCC5E lea edx, [esp+0x38]
    Push(c, c.edx);  // 006FCC62 push edx
    Push(c, c.ecx);  // 006FCC63 push ecx
    c.ecx = R32(c.ecx);  // 006FCC64 mov ecx, [ecx]
    c.eax = c.esp;  // 006FCC66 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006FCC68 mov [esp+0x48], esp
    Push(c, 0x174D40u);  // 006FCC6C push 0x174D40
    Push(c, 0x0u);  // 006FCC71 push 0x00
    Push(c, 0x0u);  // 006FCC73 push 0x00
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006FCC75 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 006FCC7B movss xmm0, dword ptr [0x0083EC24]
    Push(c, 0x0u);  // 006FCC83 push 0x00
    Push(c, 0x0u);  // 006FCC85 push 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006FCC87 movss [esp+0x3C], xmm0
    W32(c.esp + 0x44u, 0xFAu);  // 006FCC8D mov dword ptr [esp+0x44], 0xFA
    W32(c.esp + 0x48u, 0x28Au);  // 006FCC95 mov dword ptr [esp+0x48], 0x28A
    W32(c.esp + 0x4Cu, 0x78u);  // 006FCC9D mov dword ptr [esp+0x4C], 0x78
    W32(c.esp + 0x50u, c.edi);  // 006FCCA5 mov [esp+0x50], edi
    W32(c.eax, c.ecx);  // 006FCCA9 mov [eax], ecx
    CallAt(c, 0x0045AB20, 0x006FCCB0);  // 006FCCAB call 0x0045AB20
    c.esp = c.esp + 0x34u;  // 006FCCB0 add esp, 0x34
    c.eax = 0x596979D8u;  // 006FCCB3 mov eax, 0x596979D8
    Push(c, c.eax);  // 006FCCB8 push eax
    Push(c, c.ecx);  // 006FCCB9 push ecx
    c.eax = c.esp;  // 006FCCBA mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006FCCBC mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006FCCC0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006FCCC7);  // 006FCCC2 call 0x0011E570
    Push(c, 0x8FF01D8Du);  // 006FCCC7 push 0x8FF01D8D
    Push(c, c.esi);  // 006FCCCC push esi
    CallAt(c, R32(0x9221A4u), 0x006FCCD3);  // 006FCCCD call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006FCCD3 add esp, 0x10
loc_006FCCD6:
    c.ecx = R32(c.esp + 0x30u);  // 006FCCD6 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 006FCCDA pop edi
    W32(c.fs_base, c.ecx);  // 006FCCDB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006FCCE2 pop esi
    c.esp = c.esp + 0x34u;  // 006FCCE3 add esp, 0x34
    return Ret(c);  // 006FCCE6 ret
}

// BroLvl_mons1_CheckpointRail (00706C40): calls the script interface's Scr_EntSetModel ("c_1stInffall_Multi_4M"), the script interface's GScr_DetachEx ("xmodel/worldmodel_m1", "tag_weapon_right"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_GScr_GetCvar ("skipto"), ScrCall_GScr_GetCvar ("rail", "checkpoint"), Scr_StartThread_ent_str_f_KASSPASS ("chk_rail", "idle"), Scr_WaitFrames; sets to 1 the bytes +0x24, +0x28 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_CheckpointRail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00706C40 push 0xFFFFFFFF
    Push(c, 0x3627F6u);  // 00706C42 push 0x3627F6
    c.eax = R32(c.fs_base);  // 00706C47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00706C4D push eax
    W32(c.fs_base, c.esp);  // 00706C4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00706C55 sub esp, 0x0C
    Push(c, c.ebx);  // 00706C58 push ebx
    Push(c, c.esi);  // 00706C59 push esi
    c.ebx = 0u;  // 00706C5A xor ebx, ebx
    Push(c, c.ebx);  // 00706C5C push ebx
    c.ecx = c.esp + 0x10u;  // 00706C5D lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.ebx);  // 00706C61 mov [esp+0x0C], ebx
    CallAt(c, 0x0011D5D0, 0x00706C6A);  // 00706C65 call 0x0011D5D0
    Push(c, 0x81BE5Cu);  // 00706C6A push 0x81BE5C
    c.ecx = c.esp + 0xCu;  // 00706C6F lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.ebx);  // 00706C73 mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x00706C7C);  // 00706C77 call 0x0011EB50
    c.esi = R32(c.esp + 0x24u);  // 00706C7C mov esi, [esp+0x24]
    c.eax = c.esp + 0x8u;  // 00706C80 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00706C84 push eax
    Push(c, c.esi);  // 00706C85 push esi
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00706C86 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922674u), 0x00706C91);  // 00706C8B call [0x00922674]
    c.esp = c.esp + 0x8u;  // 00706C91 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00706C94 lea ecx, [esp+0x08]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00706C98 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x00706CA1);  // 00706C9C call 0x0011D640
    Push(c, 0x80E304u);  // 00706CA1 push 0x80E304
    c.ecx = c.esp + 0x10u;  // 00706CA6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011DD20, 0x00706CAF);  // 00706CAA call 0x0011DD20
    Push(c, 0x831E14u);  // 00706CAF push 0x831E14
    c.ecx = c.esp + 0x28u;  // 00706CB4 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00706CBD);  // 00706CB8 call 0x0011EB50
    Push(c, c.ebx);  // 00706CBD push ebx
    c.ecx = c.esp + 0x28u;  // 00706CBE lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00706CC2 push ecx
    c.edx = c.esp + 0x14u;  // 00706CC3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00706CC7 push edx
    Push(c, c.esi);  // 00706CC8 push esi
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00706CC9 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9224D0u), 0x00706CD4);  // 00706CCE call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 00706CD4 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 00706CD7 lea ecx, [esp+0x24]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00706CDB mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x00706CE4);  // 00706CDF call 0x0011D640
    Push(c, 0xCu);  // 00706CE4 push 0x0C
    CallAt(c, R32(0x922928u), 0x00706CEC);  // 00706CE6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00706CEC add esp, 0x04
    if (c.eax != 0) {  // 00706CF1 jz 0x00706D05
        W32(c.eax, 0x7F5BA0u);  // 00706CF3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E2850u);  // 00706CF9 mov dword ptr [eax+0x04], 0x6E2850
        W32(c.eax + 0x8u, c.esi);  // 00706D00 mov [eax+0x08], esi
        goto loc_00706D07;  // 00706D03 jmp 0x00706D07
    }
    c.eax = 0u;  // 00706D05 xor eax, eax
loc_00706D07:
    Push(c, 0x0u);  // 00706D07 push 0x00
    Push(c, c.eax);  // 00706D09 push eax
    Push(c, c.esi);  // 00706D0A push esi
    Push(c, 0x0u);  // 00706D0B push 0x00
    Push(c, 0x0u);  // 00706D0D push 0x00
    Push(c, 0x0u);  // 00706D0F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00706D17);  // 00706D11 call [0x0092216C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x40u)));  // 00706D17 mov al, byte ptr [esp+0x40]
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00706D1B mov cl, byte ptr [0x00922ED0]
    c.esp = c.esp + 0x18u;  // 00706D21 add esp, 0x18
    if ((c.eax & 0xFF) != (c.ecx & 0xFF)) goto loc_00706D8E;  // 00706D26 jnz 0x00706D8E
    c.ecx = c.esp + 0x10u;  // 00706D28 lea ecx, [esp+0x10]
    Push(c, 0x7F4CCCu);  // 00706D2C push 0x7F4CCC
    Push(c, c.ecx);  // 00706D31 push ecx
    CallAt(c, 0x0011A6B0, 0x00706D37);  // 00706D32 call 0x0011A6B0
    Push(c, 0x81C34Cu);  // 00706D37 push 0x81C34C
    c.ebx = 0x1u;  // 00706D3C mov ebx, 0x01
    Push(c, c.eax);  // 00706D41 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 00706D42 mov byte ptr [esp+0x2C], 0x03
    W32(c.esp + 0x18u, c.ebx);  // 00706D47 mov [esp+0x18], ebx
    CallAt(c, 0x0011D7C0, 0x00706D50);  // 00706D4B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00706D50 add esp, 0x10
    if ((c.eax & 0xFF) != 0) goto loc_00706D8E;  // 00706D55 jnz 0x00706D8E
    c.edx = c.esp + 0x24u;  // 00706D57 lea edx, [esp+0x24]
    Push(c, 0x8353B8u);  // 00706D5B push 0x8353B8
    Push(c, c.edx);  // 00706D60 push edx
    CallAt(c, 0x0011A6B0, 0x00706D66);  // 00706D61 call 0x0011A6B0
    Push(c, 0x81A080u);  // 00706D66 push 0x81A080
    c.ebx = 0x3u;  // 00706D6B mov ebx, 0x03
    Push(c, c.eax);  // 00706D70 push eax
    W32(c.esp + 0x2Cu, 0x4u);  // 00706D71 mov dword ptr [esp+0x2C], 0x04
    W32(c.esp + 0x18u, c.ebx);  // 00706D79 mov [esp+0x18], ebx
    CallAt(c, 0x0011D7C0, 0x00706D82);  // 00706D7D call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00706D82 add esp, 0x10
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00706D87 mov byte ptr [esp+0x28], 0x01
    if (ua == 0) goto loc_00706D93;  // 00706D8C jz 0x00706D93
loc_00706D8E:
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00706D8E mov byte ptr [esp+0x28], 0x00
loc_00706D93:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x1Cu, 0x3u);  // 00706D96 mov dword ptr [esp+0x1C], 0x03
    if ((ua & ub) != 0) {  // 00706D9E jz 0x00706DB0
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 00706DA0 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x24u;  // 00706DA3 lea ecx, [esp+0x24]
        W32(c.esp + 0x8u, c.ebx);  // 00706DA7 mov [esp+0x08], ebx
        CallAt(c, 0x0011D640, 0x00706DB0);  // 00706DAB call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x1Cu, 0x0u);  // 00706DB3 mov dword ptr [esp+0x1C], 0x00
    if ((ua & ub) != 0) {  // 00706DBB jz 0x00706DC6
        c.ecx = c.esp + 0x10u;  // 00706DBD lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x00706DC6);  // 00706DC1 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 00706DC6 mov al, byte ptr [esp+0x28]
    if ((c.eax & 0xFF) != 0) {  // 00706DCC jz 0x00706E18
        Push(c, 0x804310u);  // 00706DCE push 0x804310
        c.ecx = c.esp + 0x28u;  // 00706DD3 lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x00706DDC);  // 00706DD7 call 0x0011EB50
        c.ecx = c.esp + 0x28u;  // 00706DDC lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00706DE0 push ecx
        Push(c, c.eax);  // 00706DE1 push eax
        Push(c, c.ecx);  // 00706DE2 push ecx
        c.eax = c.esp;  // 00706DE3 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00706DE5 mov [esp+0x1C], esp
        Push(c, 0x706070u);  // 00706DE9 push 0x706070
        Push(c, 0x0u);  // 00706DEE push 0x00
        Push(c, 0x0u);  // 00706DF0 push 0x00
        Push(c, 0x0u);  // 00706DF2 push 0x00
        Push(c, 0x0u);  // 00706DF4 push 0x00
        W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 00706DF6 mov byte ptr [esp+0x3C], 0x05
        W8(c.esp + 0x48u, uint8_t(0x0u));  // 00706DFB mov byte ptr [esp+0x48], 0x00
        W32(c.eax, c.esi);  // 00706E00 mov [eax], esi
        CallAt(c, 0x0052CDC0, 0x00706E07);  // 00706E02 call 0x0052CDC0
        c.esp = c.esp + 0x20u;  // 00706E07 add esp, 0x20
        c.ecx = c.esp + 0x24u;  // 00706E0A lea ecx, [esp+0x24]
        W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00706E0E mov byte ptr [esp+0x1C], 0x00
        CallAt(c, 0x0011D640, 0x00706E18);  // 00706E13 call 0x0011D640
    }
    Push(c, 0x2u);  // 00706E18 push 0x02
    CallAt(c, 0x0011E540, 0x00706E1F);  // 00706E1A call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00706E1F add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 00706E22 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00706E26 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00706E33);  // 00706E2E call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00706E33 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 00706E37 pop esi
    W32(c.fs_base, c.ecx);  // 00706E38 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00706E3F pop ebx
    c.esp = c.esp + 0x18u;  // 00706E40 add esp, 0x18
    return Ret(c);  // 00706E43 ret
}

// BroLvl_mons1_DriverDead (0070F460): calls ScrCall_ScrEnt_GetTargetname, Scr_HashScriptString ("_dead"), the script interface's Scr_EndOn (2 times), ScrCall_ScrEnt_GetAnimname ("tag_driver", "tag_driver"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x88 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_DriverDead(X86Context& c) {
    Push(c, c.ebp);  // 0070F460 push ebp
    c.ebp = c.esp;  // 0070F461 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0070F463 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 0070F466 push 0xFFFFFFFF
    Push(c, 0x362A5Cu);  // 0070F468 push 0x362A5C
    c.eax = R32(c.fs_base);  // 0070F46D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0070F473 push eax
    W32(c.fs_base, c.esp);  // 0070F474 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 0070F47B sub esp, 0x60
    Push(c, c.ebx);  // 0070F47E push ebx
    Push(c, c.esi);  // 0070F47F push esi
    Push(c, c.edi);  // 0070F480 push edi
    c.eax = c.esp + 0x18u;  // 0070F481 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070F485 push eax
    c.ecx = c.ebp + 0x8u;  // 0070F486 lea ecx, [ebp+0x08]
    CallAt(c, 0x00119EF0, 0x0070F48E);  // 0070F489 call 0x00119EF0
    Push(c, 0x81AF44u);  // 0070F48E push 0x81AF44
    Push(c, c.eax);  // 0070F493 push eax
    c.ecx = c.esp + 0x14u;  // 0070F494 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070F498 push ecx
    W32(c.esp + 0x80u, 0x0u);  // 0070F499 mov dword ptr [esp+0x80], 0x00
    CallAt(c, 0x0011EEC0, 0x0070F4A9);  // 0070F4A4 call 0x0011EEC0
    Push(c, c.eax);  // 0070F4A9 push eax
    c.edx = c.esp + 0x2Cu;  // 0070F4AA lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0070F4AE push edx
    W8(c.esp + 0x88u, uint8_t(0x1u));  // 0070F4AF mov byte ptr [esp+0x88], 0x01
    CallAt(c, 0x0011D8B0, 0x0070F4BC);  // 0070F4B7 call 0x0011D8B0
    c.esp = c.esp + 0x14u;  // 0070F4BC add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0070F4BF lea ecx, [esp+0x0C]
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 0070F4C3 mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x0070F4CD);  // 0070F4C8 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0070F4CD lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0070F4D1 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0070F4DE);  // 0070F4D9 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0070F4DE mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0070F4E5 jz 0x0070F4EC
        c.eax = c.eax + 0x4u;  // 0070F4E7 add eax, 0x04
        goto loc_0070F4EE;  // 0070F4EA jmp 0x0070F4EE
    }
    c.eax = 0u;  // 0070F4EC xor eax, eax
loc_0070F4EE:
    c.ecx = R32(c.esp + 0x1Cu);  // 0070F4EE mov ecx, [esp+0x1C]
    c.eax = R32(c.eax);  // 0070F4F2 mov eax, [eax]
    Push(c, c.ecx);  // 0070F4F4 push ecx
    Push(c, c.eax);  // 0070F4F5 push eax
    CallAt(c, R32(0x922188u), 0x0070F4FC);  // 0070F4F6 call [0x00922188]
    c.eax = R32(0x921FDCu);  // 0070F4FC mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0070F501 add esp, 0x08
    if (c.eax != 0) {  // 0070F506 jz 0x0070F50D
        c.eax = c.eax + 0x4u;  // 0070F508 add eax, 0x04
        goto loc_0070F50F;  // 0070F50B jmp 0x0070F50F
    }
    c.eax = 0u;  // 0070F50D xor eax, eax
loc_0070F50F:
    c.edx = R32(c.ebp + 0x14u);  // 0070F50F mov edx, [ebp+0x14]
    c.eax = R32(c.eax);  // 0070F512 mov eax, [eax]
    Push(c, c.edx);  // 0070F514 push edx
    Push(c, c.eax);  // 0070F515 push eax
    CallAt(c, R32(0x922188u), 0x0070F51C);  // 0070F516 call [0x00922188]
    c.edi = R32(c.ebp + 0xCu);  // 0070F51C mov edi, [ebp+0x0C]
    c.ebx = R32(c.ebp + 0x8u);  // 0070F51F mov ebx, [ebp+0x08]
loc_0070F522:
    c.esp = c.esp + 0x8u;  // 0070F522 add esp, 0x08
    Push(c, 0x7F5C28u);  // 0070F525 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 0070F52A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0070F533);  // 0070F52E call 0x0011EB50
    Push(c, 0x7F5C28u);  // 0070F533 push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 0070F538 lea ecx, [esp+0x14]
    W32(c.esp + 0x78u, 0x2u);  // 0070F53C mov dword ptr [esp+0x78], 0x02
    CallAt(c, 0x0011EB50, 0x0070F549);  // 0070F544 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 0070F549 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0070F54D push eax
    c.ecx = c.ebp + 0x8u;  // 0070F54E lea ecx, [ebp+0x08]
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 0070F551 mov byte ptr [esp+0x78], 0x03
    CallAt(c, 0x0011A170, 0x0070F55B);  // 0070F556 call 0x0011A170
    Push(c, c.eax);  // 0070F55B push eax
    c.ecx = c.esp + 0x28u;  // 0070F55C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0070F560 push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 0070F561 mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011D8B0, 0x0070F56B);  // 0070F566 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0070F56B mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0070F571 add esp, 0x08
    Push(c, c.eax);  // 0070F574 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070F575 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0070F580);  // 0070F57B call 0x004641E0
    c.esi = c.eax;  // 0070F580 mov esi, eax
    c.edx = c.ebp + 0x10u;  // 0070F582 lea edx, [ebp+0x10]
    Push(c, c.edx);  // 0070F585 push edx
    c.eax = c.esp + 0x10u;  // 0070F586 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0070F58A push eax
    c.ecx = c.esi;  // 0070F58B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0070F592);  // 0070F58D call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0070F592 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0070F595 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0070F59B jnz 0x0070F5C3
        c.ecx = R32(c.ebp + 0x10u);  // 0070F59D mov ecx, [ebp+0x10]
        c.edx = c.esp + 0x28u;  // 0070F5A0 lea edx, [esp+0x28]
        Push(c, c.edx);  // 0070F5A4 push edx
        c.eax = c.esp + 0x34u;  // 0070F5A5 lea eax, [esp+0x34]
        W32(c.esp + 0x2Cu, c.ecx);  // 0070F5A9 mov [esp+0x2C], ecx
        Push(c, c.eax);  // 0070F5AD push eax
        c.ecx = c.esi;  // 0070F5AE mov ecx, esi
        W32(c.esp + 0x34u, 0x0u);  // 0070F5B0 mov dword ptr [esp+0x34], 0x00
        CallAt(c, 0x004608A0, 0x0070F5BD);  // 0070F5B8 call 0x004608A0
        c.eax = R32(c.eax);  // 0070F5BD mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 0070F5BF mov [esp+0x0C], eax
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0070F5C3 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.eax + 0xCu);  // 0070F5CB mov esi, [eax+0x0C]
    c.ecx = c.esp + 0x14u;  // 0070F5CE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070F5D2 push ecx
    c.edx = c.esp + 0x3Cu;  // 0070F5D3 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0070F5D7 push edx
    Push(c, c.edi);  // 0070F5D8 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0070F5D9 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0070F5DF movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0070F5E5 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x0070F5F1);  // 0070F5EB call [0x00922620]
    c.eax = R32(c.esp + 0x44u);  // 0070F5F1 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0070F5F5 mov ecx, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 0070F5F9 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x4Cu);  // 0070F601 mov edx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.eax);  // 0070F605 mov [esp+0x5C], eax
    c.eax = c.esp + 0x1Cu;  // 0070F609 lea eax, [esp+0x1C]
    W32(c.esp + 0x60u, c.ecx);  // 0070F60D mov [esp+0x60], ecx
    Push(c, c.eax);  // 0070F611 push eax
    c.ecx = c.esp + 0x54u;  // 0070F612 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0070F616 push ecx
    Push(c, c.edi);  // 0070F617 push edi
    W32(c.esp + 0x70u, c.edx);  // 0070F618 mov [esp+0x70], edx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0070F61C movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0070F622 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0070F628 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x0070F634);  // 0070F62E call [0x0092261C]
    c.edx = R32(c.esp + 0x5Cu);  // 0070F634 mov edx, [esp+0x5C]
    c.eax = R32(c.esp + 0x60u);  // 0070F638 mov eax, [esp+0x60]
    c.ecx = R32(c.esp + 0x64u);  // 0070F63C mov ecx, [esp+0x64]
    Push(c, c.esi);  // 0070F640 push esi
    W32(c.esp + 0x78u, c.edx);  // 0070F641 mov [esp+0x78], edx
    c.edx = c.esp + 0x6Cu;  // 0070F645 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0070F649 push edx
    W32(c.esp + 0x80u, c.eax);  // 0070F64A mov [esp+0x80], eax
    c.eax = c.esp + 0x7Cu;  // 0070F651 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 0070F655 push eax
    Push(c, 0x54E3B2B6u);  // 0070F656 push 0x54E3B2B6
    Push(c, c.ebx);  // 0070F65B push ebx
    W32(c.esp + 0x90u, c.ecx);  // 0070F65C mov [esp+0x90], ecx
    CallAt(c, R32(0x9224C0u), 0x0070F669);  // 0070F663 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0070F669 add esp, 0x2C
    c.ecx = c.esp + 0x20u;  // 0070F66C lea ecx, [esp+0x20]
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 0070F670 mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x0011D640, 0x0070F67A);  // 0070F675 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0070F67A lea ecx, [esp+0x10]
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 0070F67E mov byte ptr [esp+0x74], 0x02
    CallAt(c, 0x0011D640, 0x0070F688);  // 0070F683 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0070F688 lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0070F68C mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0070F699);  // 0070F694 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0070F699 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0070F69E push eax
    Push(c, c.ecx);  // 0070F69F push ecx
    c.eax = c.esp;  // 0070F6A0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0070F6A2 mov [esp+0x20], esp
    W32(c.eax, c.ebx);  // 0070F6A6 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0070F6AD);  // 0070F6A8 call 0x0011E570
    goto loc_0070F522;  // 0070F6AD jmp 0x0070F522
}

// BroLvl_mons1_JeepPassengerDummies (0071D590): calls the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's GScr_UseAnimTree ("mons1_jeep_passenger_dummies"), the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, ScrField_hc17829fb_IsDefined_MONS1_6DFD20, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's ScrEnt_SetAnimname ("passenger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x25C145F6, 0x5C91D92F, 0x1EA70556); sets to 1 the byte +0x48 of an object it holds (the level object for a notify); threads of BroLvl_mons1_JeepCrashSmithDeath; in an SEH frame, its script strings released
void BroLvl_mons1_JeepPassengerDummies(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0071D590 push 0xFFFFFFFF
    Push(c, 0x36386Au);  // 0071D592 push 0x36386A
    c.eax = R32(c.fs_base);  // 0071D597 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071D59D push eax
    W32(c.fs_base, c.esp);  // 0071D59E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0071D5A5 sub esp, 0x28
    Push(c, c.ebx);  // 0071D5A8 push ebx
    Push(c, c.ebp);  // 0071D5A9 push ebp
    Push(c, c.esi);  // 0071D5AA push esi
    Push(c, c.edi);  // 0071D5AB push edi
    c.edi = R32(c.esp + 0x48u);  // 0071D5AC mov edi, [esp+0x48]
    Push(c, 0x25C145F6u);  // 0071D5B0 push 0x25C145F6
    c.ebx = 0u;  // 0071D5B5 xor ebx, ebx
    Push(c, c.edi);  // 0071D5B7 push edi
    W32(c.esp + 0x48u, c.ebx);  // 0071D5B8 mov [esp+0x48], ebx
    CallAt(c, R32(0x9221A4u), 0x0071D5C2);  // 0071D5BC call [0x009221A4]
    Push(c, 0x2u);  // 0071D5C2 push 0x02
    CallAt(c, 0x0011E540, 0x0071D5C9);  // 0071D5C4 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 0071D5C9 add esp, 0x0C
    Push(c, 0x81A2CCu);  // 0071D5CC push 0x81A2CC
    c.ecx = c.esp + 0x4Cu;  // 0071D5D1 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x0071D5DA);  // 0071D5D5 call 0x0011EB50
    c.eax = c.esp + 0x48u;  // 0071D5DA lea eax, [esp+0x48]
    Push(c, c.eax);  // 0071D5DE push eax
    Push(c, c.edi);  // 0071D5DF push edi
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0071D5E0 mov byte ptr [esp+0x48], 0x01
    CallAt(c, R32(0x9225F0u), 0x0071D5EB);  // 0071D5E5 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071D5EB add esp, 0x08
    c.ecx = c.esp + 0x48u;  // 0071D5EE lea ecx, [esp+0x48]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0071D5F2 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0071D5FB);  // 0071D5F6 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 0071D5FB movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x4Cu);  // 0071D603 mov esi, [esp+0x4C]
    c.ebp = R32(0x8CC008u);  // 0071D607 mov ebp, [0x008CC008]
    c.ecx = c.esp + 0x50u;  // 0071D60D lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0071D611 push ecx
    c.edx = c.esp + 0x18u;  // 0071D612 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0071D616 push edx
    Push(c, c.esi);  // 0071D617 push esi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0071D618 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0071D61E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071D624 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922620u), 0x0071D630);  // 0071D62A call [0x00922620]
    c.eax = R32(c.esp + 0x20u);  // 0071D630 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 0071D634 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0071D638 mov edx, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 0071D63C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x2Cu, c.eax);  // 0071D644 mov [esp+0x2C], eax
    c.eax = c.esp + 0x5Cu;  // 0071D648 lea eax, [esp+0x5C]
    W32(c.esp + 0x30u, c.ecx);  // 0071D64C mov [esp+0x30], ecx
    Push(c, c.eax);  // 0071D650 push eax
    c.ecx = c.esp + 0x24u;  // 0071D651 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0071D655 push ecx
    Push(c, c.esi);  // 0071D656 push esi
    W32(c.esp + 0x40u, c.edx);  // 0071D657 mov [esp+0x40], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0071D65B movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0071D661 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0071D667 movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x0071D673);  // 0071D66D call [0x0092261C]
    c.eax = R32(c.esp + 0x30u);  // 0071D673 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x2Cu);  // 0071D677 mov edx, [esp+0x2C]
    c.ecx = R32(c.esp + 0x34u);  // 0071D67B mov ecx, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 0071D67F add esp, 0x14
    W32(c.esp + 0x34u, c.eax);  // 0071D682 mov [esp+0x34], eax
    c.eax = c.esp;  // 0071D686 mov eax, esp
    W32(c.esp + 0x30u, c.edx);  // 0071D688 mov [esp+0x30], edx
    W32(c.esp + 0x38u, c.ecx);  // 0071D68C mov [esp+0x38], ecx
    W32(c.esp + 0x4Cu, c.esp);  // 0071D690 mov [esp+0x4C], esp
    c.esi = c.esp + 0x4Cu;  // 0071D694 lea esi, [esp+0x4C]
    W32(c.eax, c.edi);  // 0071D698 mov [eax], edi
    CallAt(c, 0x006DFD20, 0x0071D69F);  // 0071D69A call 0x006DFD20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0071D69F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0071D6A1 add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 0071D6A6 jz 0x0071D6E5
        Push(c, c.edi);  // 0071D6A8 push edi
        CallAt(c, 0x0011DB20, 0x0071D6AE);  // 0071D6A9 call 0x0011DB20
        c.esi = c.eax;  // 0071D6AE mov esi, eax
        c.esp = c.esp + 0x4u;  // 0071D6B0 add esp, 0x04
        if (c.esi == c.ebx) {  // 0071D6B5 jnz 0x0071D6BC
            c.esi = 0x922E94u;  // 0071D6B7 mov esi, 0x922E94
        }
        Push(c, 0x5C91D92Fu);  // 0071D6BC push 0x5C91D92F
        c.ecx = c.esi;  // 0071D6C1 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0071D6C8);  // 0071D6C3 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0071D6CA jnz 0x0071D6D9
            Push(c, c.ebx);  // 0071D6CC push ebx
            Push(c, 0x5C91D92Fu);  // 0071D6CD push 0x5C91D92F
            c.ecx = c.esi;  // 0071D6D2 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0071D6D9);  // 0071D6D4 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0071D6D9 mov eax, [eax]
        Push(c, c.eax);  // 0071D6DB push eax
        CallAt(c, R32(0x9221A0u), 0x0071D6E2);  // 0071D6DC call [0x009221A0]
        c.esp = c.esp + 0x4u;  // 0071D6E2 add esp, 0x04
    }
    Push(c, c.ebp);  // 0071D6E5 push ebp
    c.edx = c.esp + 0x24u;  // 0071D6E6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0071D6EA push edx
    c.eax = c.esp + 0x34u;  // 0071D6EB lea eax, [esp+0x34]
    Push(c, c.eax);  // 0071D6EF push eax
    Push(c, 0x1EA70556u);  // 0071D6F0 push 0x1EA70556
    Push(c, c.edi);  // 0071D6F5 push edi
    CallAt(c, R32(0x9224C0u), 0x0071D6FC);  // 0071D6F6 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 0071D6FC add esp, 0x14
    c.eax = 0x1EA70556u;  // 0071D6FF mov eax, 0x1EA70556
    Push(c, c.eax);  // 0071D704 push eax
    Push(c, c.ecx);  // 0071D705 push ecx
    c.eax = c.esp;  // 0071D706 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0071D708 mov [esp+0x50], esp
    W32(c.eax, c.edi);  // 0071D70C mov [eax], edi
    CallAt(c, 0x0011E570, 0x0071D713);  // 0071D70E call 0x0011E570
    Push(c, 0x25C145F6u);  // 0071D713 push 0x25C145F6
    Push(c, c.edi);  // 0071D718 push edi
    CallAt(c, R32(0x9221A4u), 0x0071D71F);  // 0071D719 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0071D71F add esp, 0x10
    Push(c, 0x7FB8B4u);  // 0071D722 push 0x7FB8B4
    c.ecx = c.esp + 0x4Cu;  // 0071D727 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x0071D730);  // 0071D72B call 0x0011EB50
    Push(c, c.ecx);  // 0071D730 push ecx
    c.edx = c.esp + 0x4Cu;  // 0071D731 lea edx, [esp+0x4C]
    c.ecx = c.esp;  // 0071D735 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0071D737 mov [esp+0x14], esp
    Push(c, c.edx);  // 0071D73B push edx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0071D73C mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D5E0, 0x0071D746);  // 0071D741 call 0x0011D5E0
    Push(c, c.edi);  // 0071D746 push edi
    CallAt(c, R32(0x922C44u), 0x0071D74D);  // 0071D747 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071D74D add esp, 0x08
    c.ecx = c.esp + 0x48u;  // 0071D750 lea ecx, [esp+0x48]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0071D754 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0071D75D);  // 0071D758 call 0x0011D640
    c.esi = R32(0x922EC0u);  // 0071D75D mov esi, [0x00922EC0]
    Push(c, 0x18u);  // 0071D763 push 0x18
    CallAt(c, R32(0x922928u), 0x0071D76B);  // 0071D765 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071D76B add esp, 0x04
    if (c.eax != c.ebx) {  // 0071D770 jz 0x0071D791
        c.ecx = R32(c.esp + 0x4Cu);  // 0071D772 mov ecx, [esp+0x4C]
        W32(c.eax, 0x7FFBE4u);  // 0071D776 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x70F6C0u);  // 0071D77C mov dword ptr [eax+0x04], 0x70F6C0
        W32(c.eax + 0x8u, c.edi);  // 0071D783 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0071D786 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ebx);  // 0071D789 mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.esi);  // 0071D78C mov [eax+0x14], esi
        goto loc_0071D793;  // 0071D78F jmp 0x0071D793
    }
    c.eax = 0u;  // 0071D791 xor eax, eax
loc_0071D793:
    Push(c, c.ebx);  // 0071D793 push ebx
    Push(c, c.eax);  // 0071D794 push eax
    Push(c, c.edi);  // 0071D795 push edi
    Push(c, c.ebx);  // 0071D796 push ebx
    Push(c, c.ebx);  // 0071D797 push ebx
    Push(c, c.ebx);  // 0071D798 push ebx
    CallAt(c, R32(0x92216Cu), 0x0071D79F);  // 0071D799 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071D79F add esp, 0x18
    c.ecx = c.esp + 0x50u;  // 0071D7A2 lea ecx, [esp+0x50]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0071D7A6 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0071D7B3);  // 0071D7AE call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 0071D7B3 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0071D7B7 pop edi
    c.esi = Pop(c);  // 0071D7B8 pop esi
    c.ebp = Pop(c);  // 0071D7B9 pop ebp
    W32(c.fs_base, c.ecx);  // 0071D7BA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071D7C1 pop ebx
    c.esp = c.esp + 0x34u;  // 0071D7C2 add esp, 0x34
    return Ret(c);  // 0071D7C5 ret
}

// BroLvl_mons1_Event5Battle2GateKick (0071DF70): calls the script interface's GScr_GetEntArray ("event5_battle2_gateKick"), the script interface's GScr_GetNode ("targetname", "event5_battle2_gateKick_node"), BroLvl_mons1_FenceKickOpen, the script interface's GScr_GetNode ("targetname", "event5_chain4a"), Scr_StartThread_ent_vec_f_str_MONS1, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the bytes +0x1C, +0x10 of an object it holds (the level object for a notify); threads of BroLvl_mons1_DelaneySpot; in an SEH frame, its script strings released
void BroLvl_mons1_Event5Battle2GateKick(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0071DF70 push 0xFFFFFFFF
    Push(c, 0x36389Cu);  // 0071DF72 push 0x36389C
    c.eax = R32(c.fs_base);  // 0071DF77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071DF7D push eax
    W32(c.fs_base, c.esp);  // 0071DF7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0071DF85 sub esp, 0x0C
    Push(c, c.esi);  // 0071DF88 push esi
    Push(c, c.edi);  // 0071DF89 push edi
    Push(c, 0x81C820u);  // 0071DF8A push 0x81C820
    c.ecx = c.esp + 0xCu;  // 0071DF8F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0071DF98);  // 0071DF93 call 0x0011EB50
    Push(c, 0x0u);  // 0071DF98 push 0x00
    Push(c, 0x0u);  // 0071DF9A push 0x00
    Push(c, 0x0u);  // 0071DF9C push 0x00
    c.eax = c.esp + 0x14u;  // 0071DF9E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0071DFA2 push 0xD786B4C
    Push(c, c.eax);  // 0071DFA7 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0071DFA8 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0071DFB6);  // 0071DFB0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0071DFB6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0071DFB9 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 0071DFBD mov edi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0071DFBF mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0071DFCC);  // 0071DFC7 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0071DFCC push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0071DFD1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0071DFDA);  // 0071DFD5 call 0x0011EB50
    Push(c, 0x81C800u);  // 0071DFDA push 0x81C800
    c.ecx = c.esp + 0xCu;  // 0071DFDF lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0x1u);  // 0071DFE3 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011EB50, 0x0071DFF0);  // 0071DFEB call 0x0011EB50
    Push(c, 0x0u);  // 0071DFF0 push 0x00
    Push(c, 0x0u);  // 0071DFF2 push 0x00
    c.ecx = c.esp + 0x14u;  // 0071DFF4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0071DFF8 push ecx
    c.edx = c.esp + 0x14u;  // 0071DFF9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0071DFFD push edx
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0071DFFE mov byte ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221CCu), 0x0071E009);  // 0071E003 call [0x009221CC]
    c.esi = c.eax;  // 0071E009 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0071E00B add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0071E011 jnz 0x0071E015
        c.esi = 0u;  // 0071E013 xor esi, esi
    }
    c.ecx = c.esp + 0x8u;  // 0071E015 lea ecx, [esp+0x08]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0071E019 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D640, 0x0071E023);  // 0071E01E call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0071E023 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0071E027 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0071E034);  // 0071E02F call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0071E034 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0071E03B jz 0x0071E042
        c.ecx = c.eax + 0x4u;  // 0071E03D lea ecx, [eax+0x04]
        goto loc_0071E044;  // 0071E040 jmp 0x0071E044
    }
    c.ecx = 0u;  // 0071E042 xor ecx, ecx
loc_0071E044:
    Push(c, c.ecx);  // 0071E044 push ecx
    c.eax = c.esp;  // 0071E045 mov eax, esp
    W32(c.eax, c.edi);  // 0071E047 mov [eax], edi
    c.edx = R32(0x921FDCu);  // 0071E049 mov edx, [0x00921FDC]
    c.edx = R32(c.edx + 0xA60u);  // 0071E04F mov edx, [edx+0xA60]
    W32(c.esp + 0x14u, c.esp);  // 0071E055 mov [esp+0x14], esp
    Push(c, c.esi);  // 0071E059 push esi
    Push(c, c.ecx);  // 0071E05A push ecx
    c.eax = c.esp;  // 0071E05B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0071E05D mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0071E061 push ecx
    W32(c.eax, c.edx);  // 0071E062 mov [eax], edx
    c.ecx = R32(c.ecx);  // 0071E064 mov ecx, [ecx]
    c.eax = c.esp;  // 0071E066 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0071E068 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0071E06C mov [eax], ecx
    CallAt(c, 0x0071B000, 0x0071E073);  // 0071E06E call 0x0071B000
    c.esp = c.esp + 0x10u;  // 0071E073 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0071E076 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0071E07B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0071E084);  // 0071E07F call 0x0011EB50
    Push(c, 0x81C7F0u);  // 0071E084 push 0x81C7F0
    c.ecx = c.esp + 0x10u;  // 0071E089 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0x3u);  // 0071E08D mov dword ptr [esp+0x20], 0x03
    CallAt(c, 0x0011EB50, 0x0071E09A);  // 0071E095 call 0x0011EB50
    Push(c, 0x0u);  // 0071E09A push 0x00
    Push(c, 0x0u);  // 0071E09C push 0x00
    c.edx = c.esp + 0x10u;  // 0071E09E lea edx, [esp+0x10]
    Push(c, c.edx);  // 0071E0A2 push edx
    c.eax = c.esp + 0x18u;  // 0071E0A3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0071E0A7 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 0071E0A8 mov byte ptr [esp+0x2C], 0x04
    CallAt(c, R32(0x9221CCu), 0x0071E0B3);  // 0071E0AD call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0071E0B3 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0071E0B9 mov [esp+0x10], eax
    if (ua == ub) {  // 0071E0BD jnz 0x0071E0C7
        W32(c.esp + 0x10u, 0x0u);  // 0071E0BF mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = c.esp + 0xCu;  // 0071E0C7 lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x3u));  // 0071E0CB mov byte ptr [esp+0x1C], 0x03
    CallAt(c, 0x0011D640, 0x0071E0D5);  // 0071E0D0 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0071E0D5 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0071E0D9 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0071E0E6);  // 0071E0E1 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0071E0E6 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0071E0ED jz 0x0071E0F4
        c.ecx = c.eax + 0x4u;  // 0071E0EF lea ecx, [eax+0x04]
        goto loc_0071E0F6;  // 0071E0F2 jmp 0x0071E0F6
    }
    c.ecx = 0u;  // 0071E0F4 xor ecx, ecx
loc_0071E0F6:
    c.edx = c.esp + 0x10u;  // 0071E0F6 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0071E0FA push edx
    Push(c, 0x921FFCu);  // 0071E0FB push 0x921FFC
    c.eax = c.eax + 0xA64u;  // 0071E100 add eax, 0xA64
    Push(c, c.eax);  // 0071E105 push eax
    Push(c, c.ecx);  // 0071E106 push ecx
    c.ecx = R32(c.ecx);  // 0071E107 mov ecx, [ecx]
    c.eax = c.esp;  // 0071E109 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0071E10B mov [esp+0x1C], esp
    Push(c, 0x6EB2C0u);  // 0071E10F push 0x6EB2C0
    Push(c, 0x0u);  // 0071E114 push 0x00
    Push(c, 0x0u);  // 0071E116 push 0x00
    Push(c, 0x0u);  // 0071E118 push 0x00
    Push(c, 0x0u);  // 0071E11A push 0x00
    W32(c.eax, c.ecx);  // 0071E11C mov [eax], ecx
    CallAt(c, 0x0073BEF0, 0x0071E123);  // 0071E11E call 0x0073BEF0
    c.eax = R32(0x921FDCu);  // 0071E123 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 0071E128 add esp, 0x24
    if (c.eax != 0) {  // 0071E12D jz 0x0071E134
        c.eax = c.eax + 0x4u;  // 0071E12F add eax, 0x04
        goto loc_0071E136;  // 0071E132 jmp 0x0071E136
    }
    c.eax = 0u;  // 0071E134 xor eax, eax
loc_0071E136:
    c.esi = R32(c.eax);  // 0071E136 mov esi, [eax]
    Push(c, 0x14u);  // 0071E138 push 0x14
    CallAt(c, R32(0x922928u), 0x0071E140);  // 0071E13A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071E140 add esp, 0x04
    if (c.eax != 0) {  // 0071E145 jz 0x0071E164
        W32(c.eax, 0x8023C8u);  // 0071E147 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 0071E14D mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.esi);  // 0071E154 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x5u);  // 0071E157 mov dword ptr [eax+0x0C], 0x05
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 0071E15E mov byte ptr [eax+0x10], 0x01
        goto loc_0071E166;  // 0071E162 jmp 0x0071E166
    }
    c.eax = 0u;  // 0071E164 xor eax, eax
loc_0071E166:
    Push(c, 0x0u);  // 0071E166 push 0x00
    Push(c, c.eax);  // 0071E168 push eax
    Push(c, c.esi);  // 0071E169 push esi
    Push(c, 0x0u);  // 0071E16A push 0x00
    Push(c, 0x0u);  // 0071E16C push 0x00
    Push(c, 0x0u);  // 0071E16E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071E176);  // 0071E170 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0071E176 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0071E17A add esp, 0x18
    c.edi = Pop(c);  // 0071E17D pop edi
    W32(c.fs_base, c.ecx);  // 0071E17E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0071E185 pop esi
    c.esp = c.esp + 0x18u;  // 0071E186 add esp, 0x18
    return Ret(c);  // 0071E189 ret
}

// BroLvl_mons1_Start_ShedCrashFence_Etc (007202E0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("shed_crash_trig"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's GScr_GetEntArray ("shed_fx"), ScrWait_NotifyName ("trigger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Delete, the script interface's GScr_PlaySound ("exp_bridge_bomb"), the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_Delete; threads of BroLvl_mons1_ShedCrashFence, BroLvl_mons1_HouseFence; in an SEH frame, its script strings released
void BroLvl_mons1_Start_ShedCrashFence_Etc(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007202E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007202E6 push 0xFFFFFFFF
    Push(c, 0x363B2Bu);  // 007202E8 push 0x363B2B
    Push(c, c.eax);  // 007202ED push eax
    c.eax = R32(0x921FDCu);  // 007202EE mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 007202F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 007202FA sub esp, 0x0C
    ua = c.eax;
    Push(c, c.ebx);  // 007202FF push ebx
    Push(c, c.ebp);  // 00720300 push ebp
    Push(c, c.esi);  // 00720301 push esi
    Push(c, c.edi);  // 00720302 push edi
    if (ua != 0) {  // 00720303 jz 0x0072030A
        c.eax = c.eax + 0x4u;  // 00720305 add eax, 0x04
        goto loc_0072030C;  // 00720308 jmp 0x0072030C
    }
    c.eax = 0u;  // 0072030A xor eax, eax
loc_0072030C:
    c.esi = R32(c.eax);  // 0072030C mov esi, [eax]
    Push(c, 0xCu);  // 0072030E push 0x0C
    CallAt(c, R32(0x922928u), 0x00720316);  // 00720310 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00720316 add esp, 0x04
    if (c.eax != 0) {  // 0072031B jz 0x0072032F
        W32(c.eax, 0x7F5BA0u);  // 0072031D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D3B40u);  // 00720323 mov dword ptr [eax+0x04], 0x6D3B40
        W32(c.eax + 0x8u, c.esi);  // 0072032A mov [eax+0x08], esi
        goto loc_00720331;  // 0072032D jmp 0x00720331
    }
    c.eax = 0u;  // 0072032F xor eax, eax
loc_00720331:
    Push(c, 0x0u);  // 00720331 push 0x00
    Push(c, c.eax);  // 00720333 push eax
    Push(c, c.esi);  // 00720334 push esi
    Push(c, 0x0u);  // 00720335 push 0x00
    Push(c, 0x0u);  // 00720337 push 0x00
    Push(c, 0x0u);  // 00720339 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00720341);  // 0072033B call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00720341 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00720346 add esp, 0x18
    if (c.eax != 0) {  // 0072034B jz 0x00720352
        c.eax = c.eax + 0x4u;  // 0072034D add eax, 0x04
        goto loc_00720354;  // 00720350 jmp 0x00720354
    }
    c.eax = 0u;  // 00720352 xor eax, eax
loc_00720354:
    c.esi = R32(c.eax);  // 00720354 mov esi, [eax]
    Push(c, 0xCu);  // 00720356 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072035E);  // 00720358 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072035E add esp, 0x04
    if (c.eax != 0) {  // 00720363 jz 0x00720377
        W32(c.eax, 0x7F5BA0u);  // 00720365 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D3D90u);  // 0072036B mov dword ptr [eax+0x04], 0x6D3D90
        W32(c.eax + 0x8u, c.esi);  // 00720372 mov [eax+0x08], esi
        goto loc_00720379;  // 00720375 jmp 0x00720379
    }
    c.eax = 0u;  // 00720377 xor eax, eax
loc_00720379:
    Push(c, 0x0u);  // 00720379 push 0x00
    Push(c, c.eax);  // 0072037B push eax
    Push(c, c.esi);  // 0072037C push esi
    Push(c, 0x0u);  // 0072037D push 0x00
    Push(c, 0x0u);  // 0072037F push 0x00
    Push(c, 0x0u);  // 00720381 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00720389);  // 00720383 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00720389 add esp, 0x18
    Push(c, 0x81C9D8u);  // 0072038C push 0x81C9D8
    c.ecx = c.esp + 0x14u;  // 00720391 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0072039A);  // 00720395 call 0x0011EB50
    Push(c, 0x0u);  // 0072039A push 0x00
    Push(c, 0x0u);  // 0072039C push 0x00
    Push(c, 0x0u);  // 0072039E push 0x00
    c.eax = c.esp + 0x1Cu;  // 007203A0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 007203A4 push 0xD786B4C
    Push(c, c.eax);  // 007203A9 push eax
    W32(c.esp + 0x38u, 0x0u);  // 007203AA mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x007203B8);  // 007203B2 call [0x009221C4]
    c.edi = c.eax;  // 007203B8 mov edi, eax
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 007203BA or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 007203BD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007203C0 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.edi);  // 007203C4 mov [esp+0x18], edi
    W32(c.esp + 0x24u, c.ebx);  // 007203C8 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x007203D1);  // 007203CC call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007203D1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007203D5 push ecx
    c.ecx = c.esp + 0x1Cu;  // 007203D6 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119E50, 0x007203DF);  // 007203DA call 0x00119E50
    Push(c, 0x0u);  // 007203DF push 0x00
    Push(c, 0x0u);  // 007203E1 push 0x00
    Push(c, 0x0u);  // 007203E3 push 0x00
    Push(c, 0xD786B4Cu);  // 007203E5 push 0xD786B4C
    Push(c, c.eax);  // 007203EA push eax
    W32(c.esp + 0x38u, 0x1u);  // 007203EB mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x007203F9);  // 007203F3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007203F9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007203FC lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00720400 mov ebp, eax
    W32(c.esp + 0x24u, c.ebx);  // 00720402 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x0072040B);  // 00720406 call 0x0011D640
    Push(c, 0x81C9D0u);  // 0072040B push 0x81C9D0
    c.ecx = c.esp + 0x14u;  // 00720410 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00720419);  // 00720414 call 0x0011EB50
    Push(c, 0x0u);  // 00720419 push 0x00
    Push(c, 0x0u);  // 0072041B push 0x00
    Push(c, 0x0u);  // 0072041D push 0x00
    c.edx = c.esp + 0x1Cu;  // 0072041F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00720423 push 0xD786B4C
    Push(c, c.edx);  // 00720428 push edx
    W32(c.esp + 0x38u, 0x2u);  // 00720429 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x00720437);  // 00720431 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00720437 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0072043A lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0072043E mov esi, eax
    W32(c.esp + 0x24u, c.ebx);  // 00720440 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00720449);  // 00720444 call 0x0011D640
    Push(c, 0x83AA58u);  // 00720449 push 0x83AA58
    Push(c, c.ecx);  // 0072044E push ecx
    c.eax = c.esp;  // 0072044F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00720451 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 00720455 mov [eax], edi
    CallAt(c, 0x0011E750, 0x0072045C);  // 00720457 call 0x0011E750
    c.eax = R32(0x921FDCu);  // 0072045C mov eax, [0x00921FDC]
    c.edi = R32(c.eax + 0x9A0u);  // 00720461 mov edi, [eax+0x9A0]
    Push(c, 0x10u);  // 00720467 push 0x10
    CallAt(c, R32(0x922928u), 0x0072046F);  // 00720469 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0072046F add esp, 0x0C
    if (c.eax != 0) {  // 00720474 jz 0x0072048F
        W32(c.eax, 0x7F4A1Cu);  // 00720476 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x719C70u);  // 0072047C mov dword ptr [eax+0x04], 0x719C70
        W32(c.eax + 0x8u, c.edi);  // 00720483 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x7u);  // 00720486 mov dword ptr [eax+0x0C], 0x07
        goto loc_00720491;  // 0072048D jmp 0x00720491
    }
    c.eax = 0u;  // 0072048F xor eax, eax
loc_00720491:
    Push(c, 0x0u);  // 00720491 push 0x00
    Push(c, c.eax);  // 00720493 push eax
    Push(c, c.edi);  // 00720494 push edi
    Push(c, 0x0u);  // 00720495 push 0x00
    Push(c, 0x0u);  // 00720497 push 0x00
    Push(c, 0x0u);  // 00720499 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007204A1);  // 0072049B call [0x0092216C]
    Push(c, c.ebp);  // 007204A1 push ebp
    CallAt(c, R32(0x922540u), 0x007204A8);  // 007204A2 call [0x00922540]
    c.esp = c.esp + 0x1Cu;  // 007204A8 add esp, 0x1C
    Push(c, 0x81B680u);  // 007204AB push 0x81B680
    c.ecx = c.esp + 0x14u;  // 007204B0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007204B9);  // 007204B4 call 0x0011EB50
    Push(c, 0x0u);  // 007204B9 push 0x00
    Push(c, 0x0u);  // 007204BB push 0x00
    Push(c, 0x0u);  // 007204BD push 0x00
    c.ecx = c.esp + 0x1Cu;  // 007204BF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007204C3 push ecx
    Push(c, c.esi);  // 007204C4 push esi
    W32(c.esp + 0x38u, 0x3u);  // 007204C5 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221DCu), 0x007204D3);  // 007204CD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007204D3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007204D6 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 007204DA mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x007204E3);  // 007204DE call 0x0011D640
    Push(c, 0x81C9C4u);  // 007204E3 push 0x81C9C4
    c.ecx = c.esp + 0x18u;  // 007204E8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007204F1);  // 007204EC call 0x0011EB50
    Push(c, 0x0u);  // 007204F1 push 0x00
    Push(c, 0x0u);  // 007204F3 push 0x00
    Push(c, 0x0u);  // 007204F5 push 0x00
    c.edx = c.esp + 0x20u;  // 007204F7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 007204FB push edx
    Push(c, c.esi);  // 007204FC push esi
    W32(c.esp + 0x38u, 0x4u);  // 007204FD mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221DCu), 0x0072050B);  // 00720505 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0072050B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0072050E lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebx);  // 00720512 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x0072051B);  // 00720516 call 0x0011D640
    Push(c, 0x40A00000u);  // 0072051B push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00720525);  // 00720520 call 0x0011E4F0
    Push(c, c.esi);  // 00720525 push esi
    CallAt(c, R32(0x922540u), 0x0072052C);  // 00720526 call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 0072052C mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00720530 add esp, 0x08
    c.edi = Pop(c);  // 00720533 pop edi
    c.esi = Pop(c);  // 00720534 pop esi
    c.ebp = Pop(c);  // 00720535 pop ebp
    W32(c.fs_base, c.ecx);  // 00720536 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072053D pop ebx
    c.esp = c.esp + 0x18u;  // 0072053E add esp, 0x18
    return Ret(c);  // 00720541 ret
}

// BroLvl_mons1_ScrWait_NotifyName_HashName_reached_end_node (007208F0): calls ScrWait_NotifyName ("reached_end_node"), Scr_HashName ("end of path"), the script interface's Scr_QueueNotify, ScrField_fire_sound_IsDefined_MONS1, ScrIface_Jump9E8 ("p47_start"), ScriptKeyTable_GetString, the script interface's GScr_Delete, the script interface's GScr_StopSound, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_Delete, Scr_Wait, the script interface's GScr_Delete, the script interface's GScr_StopSound, Scr_StartThread_ent_i_PROLOGUE, Scr_Wait, the script interface's GScr_Delete, Scr_StartThread_ent_i_PROLOGUE, the script interface's GScr_StopSound, Scr_Wait, the script interface's GScr_Delete, ScrField_fire_sound_IsDefined_MONS1_6DFF00 (notify hashes 0x8DC89B75, 0x41200000)
void BroLvl_mons1_ScrWait_NotifyName_HashName_reached_end_node(X86Context& c) {
    Push(c, c.ecx);  // 007208F0 push ecx
    Push(c, c.esi);  // 007208F1 push esi
    Push(c, c.edi);  // 007208F2 push edi
    c.edi = R32(c.esp + 0x10u);  // 007208F3 mov edi, [esp+0x10]
    Push(c, 0x83ABFCu);  // 007208F7 push 0x83ABFC
    Push(c, c.ecx);  // 007208FC push ecx
    c.eax = c.esp;  // 007208FD mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 007208FF mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 00720903 mov [eax], edi
    CallAt(c, 0x0011E750, 0x0072090A);  // 00720905 call 0x0011E750
    c.eax = c.esp + 0x18u;  // 0072090A lea eax, [esp+0x18]
    Push(c, 0x81A938u);  // 0072090E push 0x81A938
    Push(c, c.eax);  // 00720913 push eax
    CallAt(c, 0x0011D890, 0x00720919);  // 00720914 call 0x0011D890
    c.eax = R32(c.eax);  // 00720919 mov eax, [eax]
    Push(c, c.eax);  // 0072091B push eax
    Push(c, c.edi);  // 0072091C push edi
    CallAt(c, R32(0x9221A4u), 0x00720923);  // 0072091D call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 00720923 add esp, 0x14
    c.eax = c.esp;  // 00720926 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00720928 mov [esp+0x14], esp
    c.esi = c.esp + 0x14u;  // 0072092C lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 00720930 mov [eax], edi
    CallAt(c, 0x006DFA30, 0x00720937);  // 00720932 call 0x006DFA30
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00720937 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00720939 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0072093E jz 0x00720983
        Push(c, 0x81CA20u);  // 00720940 push 0x81CA20
        Push(c, c.edi);  // 00720945 push edi
        CallAt(c, 0x0011DB20, 0x0072094B);  // 00720946 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0072094B add esp, 0x04
        if (c.eax == 0) {  // 00720950 jnz 0x00720957
            c.eax = 0x922E94u;  // 00720952 mov eax, 0x922E94
        }
        Push(c, 0x8DC89B75u);  // 00720957 push 0x8DC89B75
        c.ecx = c.eax;  // 0072095C mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00720963);  // 0072095E call 0x00458DA0
        Push(c, c.eax);  // 00720963 push eax
        CallAt(c, 0x0011D7C0, 0x00720969);  // 00720964 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00720969 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_00720AD8;  // 0072096E jz 0x00720AD8
        Push(c, c.edi);  // 00720974 push edi
        CallAt(c, R32(0x922540u), 0x0072097B);  // 00720975 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0072097B add esp, 0x04
        goto loc_00720AD8;  // 0072097E jmp 0x00720AD8
    }
    c.eax = R32(0x921FDCu);  // 00720983 mov eax, [0x00921FDC]
    if (c.edi != R32(c.eax + 0x988u)) goto loc_007209FC;  // 0072098E jnz 0x007209FC
    c.ecx = R32(c.eax + 0xA20u);  // 00720990 mov ecx, [eax+0xA20]
    Push(c, c.ecx);  // 00720996 push ecx
    CallAt(c, R32(0x9221ECu), 0x0072099D);  // 00720997 call [0x009221EC]
    c.edx = R32(0x921FDCu);  // 0072099D mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0x988u);  // 007209A3 mov esi, [edx+0x988]
    Push(c, 0x10u);  // 007209A9 push 0x10
    CallAt(c, R32(0x922928u), 0x007209B1);  // 007209AB call [0x00922928]
    c.esp = c.esp + 0x8u;  // 007209B1 add esp, 0x08
    if (c.eax != 0) {  // 007209B6 jz 0x007209D1
        W32(c.eax, 0x7F4A1Cu);  // 007209B8 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x719C70u);  // 007209BE mov dword ptr [eax+0x04], 0x719C70
        W32(c.eax + 0x8u, c.esi);  // 007209C5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3u);  // 007209C8 mov dword ptr [eax+0x0C], 0x03
        goto loc_007209D3;  // 007209CF jmp 0x007209D3
    }
    c.eax = 0u;  // 007209D1 xor eax, eax
loc_007209D3:
    Push(c, 0x0u);  // 007209D3 push 0x00
    Push(c, c.eax);  // 007209D5 push eax
    Push(c, c.esi);  // 007209D6 push esi
    Push(c, 0x0u);  // 007209D7 push 0x00
    Push(c, 0x0u);  // 007209D9 push 0x00
    Push(c, 0x0u);  // 007209DB push 0x00
    CallAt(c, R32(0x92216Cu), 0x007209E3);  // 007209DD call [0x0092216C]
    Push(c, 0x41200000u);  // 007209E3 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x007209ED);  // 007209E8 call 0x0011E4F0
    Push(c, c.edi);  // 007209ED push edi
    CallAt(c, R32(0x922540u), 0x007209F4);  // 007209EE call [0x00922540]
    c.esp = c.esp + 0x20u;  // 007209F4 add esp, 0x20
    goto loc_00720AD8;  // 007209F7 jmp 0x00720AD8
loc_007209FC:
    if (c.edi == R32(c.eax + 0x9A0u)) {  // 00720A02 jnz 0x00720A1D
        Push(c, 0x41200000u);  // 00720A04 push 0x41200000
        CallAt(c, 0x0011E4F0, 0x00720A0E);  // 00720A09 call 0x0011E4F0
        Push(c, c.edi);  // 00720A0E push edi
        CallAt(c, R32(0x922540u), 0x00720A15);  // 00720A0F call [0x00922540]
        c.esp = c.esp + 0x8u;  // 00720A15 add esp, 0x08
        goto loc_00720AD8;  // 00720A18 jmp 0x00720AD8
    }
    if (c.edi == R32(c.eax + 0xA74u)) {  // 00720A23 jnz 0x00720A7F
        c.eax = R32(c.eax + 0x888u);  // 00720A25 mov eax, [eax+0x888]
        Push(c, c.eax);  // 00720A2B push eax
        CallAt(c, R32(0x9221ECu), 0x00720A32);  // 00720A2C call [0x009221EC]
        c.esp = c.esp + 0x4u;  // 00720A32 add esp, 0x04
        c.eax = c.esp + 0x10u;  // 00720A35 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00720A39 push eax
        Push(c, c.ecx);  // 00720A3A push ecx
        c.ecx = R32(0x921FDCu);  // 00720A3B mov ecx, [0x00921FDC]
        c.edx = R32(c.ecx + 0xA74u);  // 00720A41 mov edx, [ecx+0xA74]
        c.eax = c.esp;  // 00720A47 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 00720A49 mov [esp+0x10], esp
        Push(c, 0x719C70u);  // 00720A4D push 0x719C70
        Push(c, 0x0u);  // 00720A52 push 0x00
        Push(c, 0x0u);  // 00720A54 push 0x00
        Push(c, 0x0u);  // 00720A56 push 0x00
        Push(c, 0x0u);  // 00720A58 push 0x00
        W32(c.esp + 0x2Cu, 0x3u);  // 00720A5A mov dword ptr [esp+0x2C], 0x03
        W32(c.eax, c.edx);  // 00720A62 mov [eax], edx
        CallAt(c, 0x0045A680, 0x00720A69);  // 00720A64 call 0x0045A680
        Push(c, 0x41200000u);  // 00720A69 push 0x41200000
        CallAt(c, 0x0011E4F0, 0x00720A73);  // 00720A6E call 0x0011E4F0
        Push(c, c.edi);  // 00720A73 push edi
        CallAt(c, R32(0x922540u), 0x00720A7A);  // 00720A74 call [0x00922540]
        c.esp = c.esp + 0x24u;  // 00720A7A add esp, 0x24
        goto loc_00720AD8;  // 00720A7D jmp 0x00720AD8
    }
    c.eax = R32(c.eax + 0x8B0u);  // 00720A7F mov eax, [eax+0x8B0]
    if (c.edi != c.eax) goto loc_00720AD8;  // 00720A87 jnz 0x00720AD8
    c.ecx = c.esp + 0x10u;  // 00720A89 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00720A8D push ecx
    Push(c, c.ecx);  // 00720A8E push ecx
    c.ecx = c.esp;  // 00720A8F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00720A91 mov [esp+0x10], esp
    Push(c, 0x719C70u);  // 00720A95 push 0x719C70
    Push(c, 0x0u);  // 00720A9A push 0x00
    Push(c, 0x0u);  // 00720A9C push 0x00
    Push(c, 0x0u);  // 00720A9E push 0x00
    Push(c, 0x0u);  // 00720AA0 push 0x00
    W32(c.esp + 0x2Cu, 0x3u);  // 00720AA2 mov dword ptr [esp+0x2C], 0x03
    W32(c.ecx, c.eax);  // 00720AAA mov [ecx], eax
    CallAt(c, 0x0045A680, 0x00720AB1);  // 00720AAC call 0x0045A680
    c.edx = R32(0x921FDCu);  // 00720AB1 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA70u);  // 00720AB7 mov eax, [edx+0xA70]
    Push(c, c.eax);  // 00720ABD push eax
    CallAt(c, R32(0x9221ECu), 0x00720AC4);  // 00720ABE call [0x009221EC]
    Push(c, 0x41200000u);  // 00720AC4 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00720ACE);  // 00720AC9 call 0x0011E4F0
    Push(c, c.edi);  // 00720ACE push edi
    CallAt(c, R32(0x922540u), 0x00720AD5);  // 00720ACF call [0x00922540]
    c.esp = c.esp + 0x28u;  // 00720AD5 add esp, 0x28
loc_00720AD8:
    Push(c, c.ecx);  // 00720AD8 push ecx
    c.eax = c.esp;  // 00720AD9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00720ADB mov [esp+0x14], esp
    c.esi = c.esp + 0x14u;  // 00720ADF lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 00720AE3 mov [eax], edi
    CallAt(c, 0x006DFF00, 0x00720AEA);  // 00720AE5 call 0x006DFF00
    c.esp = c.esp + 0x4u;  // 00720AEA add esp, 0x04
    c.edi = Pop(c);  // 00720AED pop edi
    c.esi = Pop(c);  // 00720AEE pop esi
    c.ecx = Pop(c);  // 00720AEF pop ecx
    return Ret(c);  // 00720AF0 ret
}

// BroLvl_mons1_PanzerTrigger (00723710): calls the script interface's GScr_GetEntArray ("panzer_trigger", "trigger"), ScrWait_NotifyName, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's Scr_QueueNotify, the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x5191F79D, 0x44834000, 0x3F800000, 0x3F000000, 0x3DCCCCCD, 0x3FC00000); in an SEH frame, its script strings released
void BroLvl_mons1_PanzerTrigger(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00723710 push 0xFFFFFFFF
    Push(c, 0x363E1Fu);  // 00723712 push 0x363E1F
    c.eax = R32(c.fs_base);  // 00723717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072371D push eax
    W32(c.fs_base, c.esp);  // 0072371E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00723725 sub esp, 0x2C
    Push(c, c.esi);  // 00723728 push esi
    Push(c, c.edi);  // 00723729 push edi
    Push(c, 0x81CC0Cu);  // 0072372A push 0x81CC0C
    c.ecx = c.esp + 0xCu;  // 0072372F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00723738);  // 00723733 call 0x0011EB50
    Push(c, 0x83AA58u);  // 00723738 push 0x83AA58
    Push(c, c.ecx);  // 0072373D push ecx
    W32(c.esp + 0x14u, c.esp);  // 0072373E mov [esp+0x14], esp
    c.esi = c.esp;  // 00723742 mov esi, esp
    Push(c, 0x0u);  // 00723744 push 0x00
    Push(c, 0x0u);  // 00723746 push 0x00
    Push(c, 0x0u);  // 00723748 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0072374A lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0072374E push 0xD786B4C
    Push(c, c.eax);  // 00723753 push eax
    W32(c.esp + 0x58u, 0x0u);  // 00723754 mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221C4u), 0x00723762);  // 0072375C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00723762 add esp, 0x14
    W32(c.esi, c.eax);  // 00723765 mov [esi], eax
    CallAt(c, 0x0011E750, 0x0072376C);  // 00723767 call 0x0011E750
    c.edi = c.edi | 0xFFFFFFFFu;  // 0072376C or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0072376F add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00723772 lea ecx, [esp+0x08]
    W32(c.esp + 0x3Cu, c.edi);  // 00723776 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0072377F);  // 0072377A call 0x0011D640
    Push(c, 0x83AB88u);  // 0072377F push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 00723784 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0072378D);  // 00723788 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 0072378D mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x9CCu);  // 00723793 mov edx, [ecx+0x9CC]
    Push(c, c.edx);  // 00723799 push edx
    c.eax = c.esp + 0x2Cu;  // 0072379A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0072379E push eax
    W32(c.esp + 0x44u, 0x1u);  // 0072379F mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x922B20u), 0x007237AD);  // 007237A7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007237AD mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007237AF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007237B2 mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 007237B5 mov [esp+0x18], ecx
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 007237B9 movss xmm2, dword ptr [esp+0x18]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83ECF4u));  // 007237BF addss xmm2, [0x0083ECF4]
    W32(c.esp + 0x1Cu, c.edx);  // 007237C7 mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 007237CB movss xmm1, dword ptr [esp+0x1C]
    Push(c, 0x0u);  // 007237D1 push 0x00
    c.ecx = c.esp + 0x28u;  // 007237D3 lea ecx, [esp+0x28]
    W32(c.esp + 0x24u, c.eax);  // 007237D7 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 007237DB movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EEACu);  // 007237E1 subss xmm0, [0x0083EEAC]
    Push(c, c.ecx);  // 007237E9 push ecx
    c.edx = c.esp + 0x18u;  // 007237EA lea edx, [esp+0x18]
    Push(c, c.edx);  // 007237EE push edx
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 007237EF movss [esp+0x30], xmm2
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 007237F5 movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007237FB movss [esp+0x38], xmm0
    CallAt(c, R32(0x9222F0u), 0x00723807);  // 00723801 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00723807 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0072380A lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0072380E mov esi, eax
    W32(c.esp + 0x3Cu, c.edi);  // 00723810 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00723819);  // 00723814 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00723819 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00723820 jz 0x00723827
        c.eax = c.eax + 0x4u;  // 00723822 add eax, 0x04
        goto loc_00723829;  // 00723825 jmp 0x00723829
    }
    c.eax = 0u;  // 00723827 xor eax, eax
loc_00723829:
    c.eax = R32(c.eax);  // 00723829 mov eax, [eax]
    Push(c, 0x5191F79Du);  // 0072382B push 0x5191F79D
    Push(c, c.eax);  // 00723830 push eax
    CallAt(c, R32(0x9221A4u), 0x00723837);  // 00723831 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00723837 add esp, 0x08
    Push(c, 0x7F7C7Cu);  // 0072383A push 0x7F7C7C
    c.ecx = c.esp + 0xCu;  // 0072383F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00723848);  // 00723843 call 0x0011EB50
    Push(c, 0x0u);  // 00723848 push 0x00
    Push(c, 0x0u);  // 0072384A push 0x00
    Push(c, 0x0u);  // 0072384C push 0x00
    c.eax = c.esp + 0x14u;  // 0072384E lea eax, [esp+0x14]
    Push(c, c.eax);  // 00723852 push eax
    Push(c, c.esi);  // 00723853 push esi
    W32(c.esp + 0x50u, 0x2u);  // 00723854 mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221DCu), 0x00723862);  // 0072385C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00723862 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00723865 lea ecx, [esp+0x08]
    W32(c.esp + 0x3Cu, c.edi);  // 00723869 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00723872);  // 0072386D call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 00723872 mov ecx, [0x00921FDC]
    c.esi = R32(c.ecx + 0x9CCu);  // 00723878 mov esi, [ecx+0x9CC]
    Push(c, 0x10u);  // 0072387E push 0x10
    CallAt(c, R32(0x922928u), 0x00723886);  // 00723880 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00723886 add esp, 0x04
    ua = c.eax;
    c.edi = 0x720B00u;  // 0072388B mov edi, 0x720B00
    if (ua != 0) {  // 00723890 jz 0x007238A7
        W32(c.eax, 0x7F4A1Cu);  // 00723892 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00723898 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0072389B mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x8u);  // 0072389E mov dword ptr [eax+0x0C], 0x08
        goto loc_007238A9;  // 007238A5 jmp 0x007238A9
    }
    c.eax = 0u;  // 007238A7 xor eax, eax
loc_007238A9:
    Push(c, 0x0u);  // 007238A9 push 0x00
    Push(c, c.eax);  // 007238AB push eax
    Push(c, c.esi);  // 007238AC push esi
    Push(c, 0x0u);  // 007238AD push 0x00
    Push(c, 0x0u);  // 007238AF push 0x00
    Push(c, 0x0u);  // 007238B1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007238B9);  // 007238B3 call [0x0092216C]
    c.edx = R32(0x921FFCu);  // 007238B9 mov edx, [0x00921FFC]
    Push(c, c.edx);  // 007238BF push edx
    c.eax = c.esp + 0x44u;  // 007238C0 lea eax, [esp+0x44]
    Push(c, c.eax);  // 007238C4 push eax
    CallAt(c, R32(0x922B20u), 0x007238CB);  // 007238C5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007238CB mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 007238CD mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 007238D1 mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 007238D4 push 0x44834000
    c.ecx = c.esp + 0x40u;  // 007238D9 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 007238DD push ecx
    W32(c.esp + 0x48u, c.edx);  // 007238DE mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 007238E2 mov eax, [eax+0x08]
    Push(c, 0x3F800000u);  // 007238E5 push 0x3F800000
    Push(c, 0x3F000000u);  // 007238EA push 0x3F000000
    W32(c.esp + 0x54u, c.eax);  // 007238EF mov [esp+0x54], eax
    CallAt(c, R32(0x922444u), 0x007238F9);  // 007238F3 call [0x00922444]
    Push(c, 0x3DCCCCCDu);  // 007238F9 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00723903);  // 007238FE call 0x0011E4F0
    Push(c, 0x3FC00000u);  // 00723903 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0072390D);  // 00723908 call 0x0011E4F0
    c.edx = R32(0x921FDCu);  // 0072390D mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0x9CCu);  // 00723913 mov esi, [edx+0x9CC]
    Push(c, 0x10u);  // 00723919 push 0x10
    CallAt(c, R32(0x922928u), 0x00723921);  // 0072391B call [0x00922928]
    c.esp = c.esp + 0x3Cu;  // 00723921 add esp, 0x3C
    if (c.eax != 0) {  // 00723926 jz 0x0072393D
        W32(c.eax, 0x7F4A1Cu);  // 00723928 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0072392E mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00723931 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x5u);  // 00723934 mov dword ptr [eax+0x0C], 0x05
        goto loc_0072393F;  // 0072393B jmp 0x0072393F
    }
    c.eax = 0u;  // 0072393D xor eax, eax
loc_0072393F:
    Push(c, 0x0u);  // 0072393F push 0x00
    Push(c, c.eax);  // 00723941 push eax
    Push(c, c.esi);  // 00723942 push esi
    Push(c, 0x0u);  // 00723943 push 0x00
    Push(c, 0x0u);  // 00723945 push 0x00
    Push(c, 0x0u);  // 00723947 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072394F);  // 00723949 call [0x0092216C]
    c.ecx = R32(c.esp + 0x4Cu);  // 0072394F mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 00723953 add esp, 0x18
    c.edi = Pop(c);  // 00723956 pop edi
    W32(c.fs_base, c.ecx);  // 00723957 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0072395E pop esi
    c.esp = c.esp + 0x38u;  // 0072395F add esp, 0x38
    return Ret(c);  // 00723962 ret
}

// BroLvl_mons1_StartThread_ent_i_PROLOGUE_StartThreadFunctor1 (0072BA90): calls Scr_StartThread_ent_i_PROLOGUE, Scr_StartThreadFunctor1, BroLvl_mons1_StartThread_ent_vec_vec_f_TROINA_WaitTill, BroLvl_mons1_MoveToMillSpot5, Scr_WaitOnObject (2 times), BroLvl_mons1_Event5MillAssaultSetup, BroLvl_mons1_GetMillDoors, Scr_StartThreadFunctor1 (4 times), BroLvl_mons1_NotifyObjectivesComplete, BroLvl_mons1_CheckpointRailWeapons, BroLvl_mons1_SpawnMillTank, Scr_StartThreadFunctor1; threads of BroLvl_mons1_Event6MillHoles, BroLvl_mons1_Event6MillFinaleP47
void BroLvl_mons1_StartThread_ent_i_PROLOGUE_StartThreadFunctor1(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x1Cu;  // 0072BA90 sub esp, 0x1C
    LoadSS(c, 0, R32(0x81D328u));  // 0072BA93 movss xmm0, dword ptr [0x0081D328]
    c.eax = R32(0x921FDCu);  // 0072BA9B mov eax, [0x00921FDC]
    ua = c.eax;
    LoadSS(c, 1, R32(0x83F01Cu));  // 0072BAA2 movss xmm1, dword ptr [0x0083F01C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0072BAAA movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x81D324u));  // 0072BAB0 movss xmm0, dword ptr [0x0081D324]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0072BAB8 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 0072BABE movss xmm0, dword ptr [0x0083EB90]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0072BAC6 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 0072BACC xorps xmm0, xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0072BACF movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0072BAD5 movss [esp+0x08], xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0072BADB movss [esp+0x0C], xmm0
    if (ua != 0) {  // 0072BAE1 jz 0x0072BAE8
        c.ecx = c.eax + 0x4u;  // 0072BAE3 lea ecx, [eax+0x04]
        goto loc_0072BAEA;  // 0072BAE6 jmp 0x0072BAEA
    }
    c.ecx = 0u;  // 0072BAE8 xor ecx, ecx
loc_0072BAEA:
    c.eax = c.esp;  // 0072BAEA lea eax, [esp]
    Push(c, c.eax);  // 0072BAED push eax
    Push(c, c.ecx);  // 0072BAEE push ecx
    c.ecx = R32(c.ecx);  // 0072BAEF mov ecx, [ecx]
    c.eax = c.esp;  // 0072BAF1 mov eax, esp
    Push(c, 0x6FA2B0u);  // 0072BAF3 push 0x6FA2B0
    Push(c, 0x0u);  // 0072BAF8 push 0x00
    Push(c, 0x0u);  // 0072BAFA push 0x00
    Push(c, 0x0u);  // 0072BAFC push 0x00
    Push(c, 0x0u);  // 0072BAFE push 0x00
    W32(c.esp + 0x1Cu, 0x2u);  // 0072BB00 mov dword ptr [esp+0x1C], 0x02
    W32(c.eax, c.ecx);  // 0072BB08 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x0072BB0F);  // 0072BB0A call 0x0045A680
    c.eax = R32(0x921FDCu);  // 0072BB0F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 0072BB14 add esp, 0x1C
    if (c.eax != 0) {  // 0072BB19 jz 0x0072BB20
        c.ecx = c.eax + 0x4u;  // 0072BB1B lea ecx, [eax+0x04]
        goto loc_0072BB22;  // 0072BB1E jmp 0x0072BB22
    }
    c.ecx = 0u;  // 0072BB20 xor ecx, ecx
loc_0072BB22:
    c.edx = R32(c.ecx);  // 0072BB22 mov edx, [ecx]
    Push(c, c.ecx);  // 0072BB24 push ecx
    c.eax = c.esp;  // 0072BB25 mov eax, esp
    Push(c, 0x6E1790u);  // 0072BB27 push 0x6E1790
    Push(c, 0x0u);  // 0072BB2C push 0x00
    Push(c, 0x0u);  // 0072BB2E push 0x00
    Push(c, 0x0u);  // 0072BB30 push 0x00
    Push(c, 0x0u);  // 0072BB32 push 0x00
    W32(c.eax, c.edx);  // 0072BB34 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0072BB3B);  // 0072BB36 call 0x0011A910
    c.ecx = R32(c.esp + 0x1Cu);  // 0072BB3B mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0072BB3F mov edx, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 0072BB43 add esp, 0x14
    c.eax = c.esp;  // 0072BB46 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0072BB48 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 0072BB4B sub esp, 0x0C
    c.eax = c.esp;  // 0072BB4E mov eax, esp
    W32(c.eax, c.ecx);  // 0072BB50 mov [eax], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0072BB52 mov ecx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 0072BB56 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0072BB59 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x20u);  // 0072BB5C mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 0072BB60 mov ecx, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 0072BB64 sub esp, 0x0C
    c.edx = c.esp;  // 0072BB67 mov edx, esp
    W32(c.edx, c.eax);  // 0072BB69 mov [edx], eax
    c.eax = R32(c.esp + 0x34u);  // 0072BB6B mov eax, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 0072BB6F mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 0072BB72 mov [edx+0x08], eax
    CallAt(c, 0x006EF020, 0x0072BB7A);  // 0072BB75 call 0x006EF020
    CallAt(c, 0x006DD3B0, 0x0072BB7F);  // 0072BB7A call 0x006DD3B0
    c.ecx = R32(0x921FDCu);  // 0072BB7F mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x984u);  // 0072BB85 mov edx, [ecx+0x984]
    Push(c, c.edx);  // 0072BB8B push edx
    CallAt(c, 0x0011E780, 0x0072BB91);  // 0072BB8C call 0x0011E780
    c.eax = R32(0x921FDCu);  // 0072BB91 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA50u);  // 0072BB96 mov ecx, [eax+0xA50]
    Push(c, c.ecx);  // 0072BB9C push ecx
    CallAt(c, 0x0011E780, 0x0072BBA2);  // 0072BB9D call 0x0011E780
    c.esp = c.esp + 0x24u;  // 0072BBA2 add esp, 0x24
    CallAt(c, 0x006E8AA0, 0x0072BBAA);  // 0072BBA5 call 0x006E8AA0
    CallAt(c, 0x006DD740, 0x0072BBAF);  // 0072BBAA call 0x006DD740
    c.eax = R32(0x921FDCu);  // 0072BBAF mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072BBB6 jz 0x0072BBBD
        c.ecx = c.eax + 0x4u;  // 0072BBB8 lea ecx, [eax+0x04]
        goto loc_0072BBBF;  // 0072BBBB jmp 0x0072BBBF
    }
    c.ecx = 0u;  // 0072BBBD xor ecx, ecx
loc_0072BBBF:
    c.edx = R32(c.ecx);  // 0072BBBF mov edx, [ecx]
    Push(c, c.ecx);  // 0072BBC1 push ecx
    c.eax = c.esp;  // 0072BBC2 mov eax, esp
    Push(c, 0x6E8EA0u);  // 0072BBC4 push 0x6E8EA0
    Push(c, 0x0u);  // 0072BBC9 push 0x00
    Push(c, 0x0u);  // 0072BBCB push 0x00
    Push(c, 0x0u);  // 0072BBCD push 0x00
    Push(c, 0x0u);  // 0072BBCF push 0x00
    W32(c.eax, c.edx);  // 0072BBD1 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0072BBD8);  // 0072BBD3 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0072BBD8 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072BBDD add esp, 0x18
    if (c.eax != 0) {  // 0072BBE2 jz 0x0072BBE9
        c.ecx = c.eax + 0x4u;  // 0072BBE4 lea ecx, [eax+0x04]
        goto loc_0072BBEB;  // 0072BBE7 jmp 0x0072BBEB
    }
    c.ecx = 0u;  // 0072BBE9 xor ecx, ecx
loc_0072BBEB:
    Push(c, c.ecx);  // 0072BBEB push ecx
    c.ecx = R32(c.ecx);  // 0072BBEC mov ecx, [ecx]
    c.eax = c.esp;  // 0072BBEE mov eax, esp
    Push(c, 0x6EEE10u);  // 0072BBF0 push 0x6EEE10
    Push(c, 0x0u);  // 0072BBF5 push 0x00
    Push(c, 0x0u);  // 0072BBF7 push 0x00
    Push(c, 0x0u);  // 0072BBF9 push 0x00
    Push(c, 0x0u);  // 0072BBFB push 0x00
    W32(c.eax, c.ecx);  // 0072BBFD mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0072BC04);  // 0072BBFF call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0072BC04 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072BC09 add esp, 0x18
    if (c.eax != 0) {  // 0072BC0E jz 0x0072BC15
        c.ecx = c.eax + 0x4u;  // 0072BC10 lea ecx, [eax+0x04]
        goto loc_0072BC17;  // 0072BC13 jmp 0x0072BC17
    }
    c.ecx = 0u;  // 0072BC15 xor ecx, ecx
loc_0072BC17:
    c.edx = R32(c.ecx);  // 0072BC17 mov edx, [ecx]
    Push(c, c.ecx);  // 0072BC19 push ecx
    c.eax = c.esp;  // 0072BC1A mov eax, esp
    Push(c, 0x6EEF00u);  // 0072BC1C push 0x6EEF00
    Push(c, 0x0u);  // 0072BC21 push 0x00
    Push(c, 0x0u);  // 0072BC23 push 0x00
    Push(c, 0x0u);  // 0072BC25 push 0x00
    Push(c, 0x0u);  // 0072BC27 push 0x00
    W32(c.eax, c.edx);  // 0072BC29 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0072BC30);  // 0072BC2B call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0072BC30 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072BC35 add esp, 0x18
    if (c.eax != 0) {  // 0072BC3A jz 0x0072BC41
        c.ecx = c.eax + 0x4u;  // 0072BC3C lea ecx, [eax+0x04]
        goto loc_0072BC43;  // 0072BC3F jmp 0x0072BC43
    }
    c.ecx = 0u;  // 0072BC41 xor ecx, ecx
loc_0072BC43:
    Push(c, c.ecx);  // 0072BC43 push ecx
    c.ecx = R32(c.ecx);  // 0072BC44 mov ecx, [ecx]
    c.eax = c.esp;  // 0072BC46 mov eax, esp
    Push(c, 0x6F4040u);  // 0072BC48 push 0x6F4040
    Push(c, 0x0u);  // 0072BC4D push 0x00
    Push(c, 0x0u);  // 0072BC4F push 0x00
    Push(c, 0x0u);  // 0072BC51 push 0x00
    Push(c, 0x0u);  // 0072BC53 push 0x00
    W32(c.eax, c.ecx);  // 0072BC55 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0072BC5C);  // 0072BC57 call 0x0011A910
    c.eax = 0x4u;  // 0072BC5C mov eax, 0x04
    Push(c, c.eax);  // 0072BC61 push eax
    CallAt(c, 0x006DA9D0, 0x0072BC67);  // 0072BC62 call 0x006DA9D0
    CallAt(c, 0x006D6840, 0x0072BC6C);  // 0072BC67 call 0x006D6840
    CallAt(c, 0x006DD5C0, 0x0072BC71);  // 0072BC6C call 0x006DD5C0
    c.edx = R32(0x921FDCu);  // 0072BC71 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072BC77 add esp, 0x18
    c.eax = c.esp;  // 0072BC7A mov eax, esp
    Push(c, 0x72B450u);  // 0072BC7C push 0x72B450
    Push(c, 0x0u);  // 0072BC81 push 0x00
    W8(c.edx + 0x260u, uint8_t(0x0u));  // 0072BC83 mov byte ptr [edx+0x260], 0x00
    c.ecx = R32(0x921FDCu);  // 0072BC8A mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x4u);  // 0072BC90 mov edx, [ecx+0x04]
    Push(c, 0x0u);  // 0072BC93 push 0x00
    Push(c, 0x0u);  // 0072BC95 push 0x00
    Push(c, 0x0u);  // 0072BC97 push 0x00
    W32(c.eax, c.edx);  // 0072BC99 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0072BCA0);  // 0072BC9B call 0x0011A910
    c.esp = c.esp + 0x34u;  // 0072BCA0 add esp, 0x34
    return Ret(c);  // 0072BCA3 ret
}

// BroLvl_mons1_QueueNotify_SpawnerGroupParams_Init_event6_mill_wave3 (0072BCB0): calls the script interface's Scr_QueueNotify, BroScr_SpawnerGroupParams_Init, Scr_StartThread_ent_str_str_RespawnerAttributes_i_str_str_MONS1 ("event6_mill_wave3"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetCvarInt ("quick_mill"), Scr_Wait (2 times), the script interface's Scr_QueueNotify, Scr_WaitTill (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasspass_ReleaseStringB970 (notify hashes 0xFFFFFFFF, 0x3DDAC04D, 0x3F800000, 0x7B448EC9); sets to 1 the byte +0x124 of an object it holds (the level object for a notify); threads of BroScr_SpawnerGroupManager, BroLvl_mons1_BanterLines, BroLvl_mons1_Event6MillFinaleP47; in an SEH frame, its script strings released
void BroLvl_mons1_QueueNotify_SpawnerGroupParams_Init_event6_mill_wave3(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0072BCB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0072BCB6 push 0xFFFFFFFF
    Push(c, 0x3644A1u);  // 0072BCB8 push 0x3644A1
    Push(c, c.eax);  // 0072BCBD push eax
    c.eax = R32(0x921FDCu);  // 0072BCBE mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 0072BCC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xE8u;  // 0072BCCA sub esp, 0xE8
    ua = c.eax;
    Push(c, c.esi);  // 0072BCD2 push esi
    if (ua != 0) {  // 0072BCD3 jz 0x0072BCDA
        c.eax = c.eax + 0x4u;  // 0072BCD5 add eax, 0x04
        goto loc_0072BCDC;  // 0072BCD8 jmp 0x0072BCDC
    }
    c.eax = 0u;  // 0072BCDA xor eax, eax
loc_0072BCDC:
    c.eax = R32(c.eax);  // 0072BCDC mov eax, [eax]
    Push(c, 0x3DDAC04Du);  // 0072BCDE push 0x3DDAC04D
    Push(c, c.eax);  // 0072BCE3 push eax
    CallAt(c, R32(0x9221A4u), 0x0072BCEA);  // 0072BCE4 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0072BCEA add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0072BCED lea ecx, [esp+0x0C]
    CallAt(c, 0x0011BAC0, 0x0072BCF6);  // 0072BCF1 call 0x0011BAC0
    c.eax = R32(0x921FDCu);  // 0072BCF6 mov eax, [0x00921FDC]
    ua = c.eax;
    LoadSS(c, 0, R32(0x81B248u));  // 0072BCFD movss xmm0, dword ptr [0x0081B248]
    W32(c.esp + 0xF4u, 0x0u);  // 0072BD05 mov dword ptr [esp+0xF4], 0x00
    W32(c.esp + 0xBCu, 0x40u);  // 0072BD10 mov dword ptr [esp+0xBC], 0x40
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0072BD1B movss [esp+0x3C], xmm0
    if (ua != 0) {  // 0072BD21 jz 0x0072BD28
        c.esi = c.eax + 0x4u;  // 0072BD23 lea esi, [eax+0x04]
        goto loc_0072BD2A;  // 0072BD26 jmp 0x0072BD2A
    }
    c.esi = 0u;  // 0072BD28 xor esi, esi
loc_0072BD2A:
    Push(c, 0x81B24Cu);  // 0072BD2A push 0x81B24C
    c.ecx = c.esp + 0xCu;  // 0072BD2F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0072BD38);  // 0072BD33 call 0x0011EB50
    c.edx = R32(c.esi);  // 0072BD38 mov edx, [esi]
    Push(c, 0x922E90u);  // 0072BD3A push 0x922E90
    Push(c, 0x922E90u);  // 0072BD3F push 0x922E90
    Push(c, 0x922EBCu);  // 0072BD44 push 0x922EBC
    c.ecx = c.esp + 0x18u;  // 0072BD49 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0072BD4D push ecx
    Push(c, 0x922E90u);  // 0072BD4E push 0x922E90
    Push(c, c.eax);  // 0072BD53 push eax
    Push(c, c.ecx);  // 0072BD54 push ecx
    c.eax = c.esp;  // 0072BD55 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0072BD57 mov [esp+0x20], esp
    Push(c, 0x158D40u);  // 0072BD5B push 0x158D40
    Push(c, 0x0u);  // 0072BD60 push 0x00
    Push(c, 0x0u);  // 0072BD62 push 0x00
    Push(c, 0x0u);  // 0072BD64 push 0x00
    Push(c, 0x0u);  // 0072BD66 push 0x00
    W8(c.esp + 0x124u, uint8_t(0x1u));  // 0072BD68 mov byte ptr [esp+0x124], 0x01
    W32(c.eax, c.edx);  // 0072BD70 mov [eax], edx
    CallAt(c, 0x0073AEA0, 0x0072BD77);  // 0072BD72 call 0x0073AEA0
    c.esp = c.esp + 0x30u;  // 0072BD77 add esp, 0x30
    c.ecx = c.esp + 0x8u;  // 0072BD7A lea ecx, [esp+0x08]
    W8(c.esp + 0xF4u, uint8_t(0x0u));  // 0072BD7E mov byte ptr [esp+0xF4], 0x00
    CallAt(c, 0x0011D640, 0x0072BD8B);  // 0072BD86 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072BD8B mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072BD92 jz 0x0072BD99
        c.eax = c.eax + 0x4u;  // 0072BD94 add eax, 0x04
        goto loc_0072BD9B;  // 0072BD97 jmp 0x0072BD9B
    }
    c.eax = 0u;  // 0072BD99 xor eax, eax
loc_0072BD9B:
    c.esi = R32(c.eax);  // 0072BD9B mov esi, [eax]
    Push(c, 0xCu);  // 0072BD9D push 0x0C
    CallAt(c, R32(0x922928u), 0x0072BDA5);  // 0072BD9F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072BDA5 add esp, 0x04
    if (c.eax != 0) {  // 0072BDAA jz 0x0072BDBE
        W32(c.eax, 0x7F5BA0u);  // 0072BDAC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DDE90u);  // 0072BDB2 mov dword ptr [eax+0x04], 0x6DDE90
        W32(c.eax + 0x8u, c.esi);  // 0072BDB9 mov [eax+0x08], esi
        goto loc_0072BDC0;  // 0072BDBC jmp 0x0072BDC0
    }
    c.eax = 0u;  // 0072BDBE xor eax, eax
loc_0072BDC0:
    Push(c, 0x0u);  // 0072BDC0 push 0x00
    Push(c, c.eax);  // 0072BDC2 push eax
    Push(c, c.esi);  // 0072BDC3 push esi
    Push(c, 0x0u);  // 0072BDC4 push 0x00
    Push(c, 0x0u);  // 0072BDC6 push 0x00
    Push(c, 0x0u);  // 0072BDC8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072BDD0);  // 0072BDCA call [0x0092216C]
    Push(c, 0x81D03Cu);  // 0072BDD0 push 0x81D03C
    CallAt(c, R32(0x9222DCu), 0x0072BDDB);  // 0072BDD5 call [0x009222DC]
    c.esp = c.esp + 0x1Cu;  // 0072BDDB add esp, 0x1C
    if (int32_t(c.eax) <= 0) goto loc_0072BE0B;  // 0072BDE0 jle 0x0072BE0B
    c.esi = 0x5u;  // 0072BDE2 mov esi, 0x05
    goto loc_0072BDF0;  // 0072BDE7 jmp 0x0072BDF0
loc_0072BDF0:
    Push(c, 0x3F800000u);  // 0072BDF0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072BDFA);  // 0072BDF5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072BDFA add esp, 0x04
    c.esi = c.esi - 1u;  // 0072BDFD dec esi
    c.eax = 0u;  // 0072BDFE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 0072BE02 setnle al
    if (c.eax != 0) goto loc_0072BDF0;  // 0072BE07 jnz 0x0072BDF0
    goto loc_0072BE29;  // 0072BE09 jmp 0x0072BE29
loc_0072BE0B:
    c.esi = 0xFu;  // 0072BE0B mov esi, 0x0F
loc_0072BE10:
    Push(c, 0x3F800000u);  // 0072BE10 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072BE1A);  // 0072BE15 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072BE1A add esp, 0x04
    c.esi = c.esi - 1u;  // 0072BE1D dec esi
    c.eax = 0u;  // 0072BE1E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 0072BE22 setnle al
    if (c.eax != 0) goto loc_0072BE10;  // 0072BE27 jnz 0x0072BE10
loc_0072BE29:
    c.eax = R32(0x921FDCu);  // 0072BE29 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072BE30 jz 0x0072BE37
        c.eax = c.eax + 0x4u;  // 0072BE32 add eax, 0x04
        goto loc_0072BE39;  // 0072BE35 jmp 0x0072BE39
    }
    c.eax = 0u;  // 0072BE37 xor eax, eax
loc_0072BE39:
    c.eax = R32(c.eax);  // 0072BE39 mov eax, [eax]
    Push(c, 0x7B448EC9u);  // 0072BE3B push 0x7B448EC9
    Push(c, c.eax);  // 0072BE40 push eax
    CallAt(c, R32(0x9221A4u), 0x0072BE47);  // 0072BE41 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 0072BE47 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072BE4C add esp, 0x08
    if (c.eax != 0) {  // 0072BE51 jz 0x0072BE58
        c.ecx = c.eax + 0x4u;  // 0072BE53 lea ecx, [eax+0x04]
        goto loc_0072BE5A;  // 0072BE56 jmp 0x0072BE5A
    }
    c.ecx = 0u;  // 0072BE58 xor ecx, ecx
loc_0072BE5A:
    c.eax = 0xBC0731A6u;  // 0072BE5A mov eax, 0xBC0731A6
    Push(c, c.eax);  // 0072BE5F push eax
    Push(c, c.ecx);  // 0072BE60 push ecx
    c.ecx = R32(c.ecx);  // 0072BE61 mov ecx, [ecx]
    c.eax = c.esp;  // 0072BE63 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0072BE65 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0072BE69 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0072BE70);  // 0072BE6B call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072BE70 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072BE75 add esp, 0x08
    if (c.eax != 0) {  // 0072BE7A jz 0x0072BE81
        c.ecx = c.eax + 0x4u;  // 0072BE7C lea ecx, [eax+0x04]
        goto loc_0072BE83;  // 0072BE7F jmp 0x0072BE83
    }
    c.ecx = 0u;  // 0072BE81 xor ecx, ecx
loc_0072BE83:
    c.edx = R32(c.ecx);  // 0072BE83 mov edx, [ecx]
    c.eax = 0x68EC6D59u;  // 0072BE85 mov eax, 0x68EC6D59
    Push(c, c.eax);  // 0072BE8A push eax
    Push(c, c.ecx);  // 0072BE8B push ecx
    c.eax = c.esp;  // 0072BE8C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0072BE8E mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0072BE92 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0072BE99);  // 0072BE94 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072BE99 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072BE9E add esp, 0x08
    if (c.eax != 0) {  // 0072BEA3 jz 0x0072BEAA
        c.eax = c.eax + 0x4u;  // 0072BEA5 add eax, 0x04
        goto loc_0072BEAC;  // 0072BEA8 jmp 0x0072BEAC
    }
    c.eax = 0u;  // 0072BEAA xor eax, eax
loc_0072BEAC:
    c.esi = R32(c.eax);  // 0072BEAC mov esi, [eax]
    Push(c, 0xCu);  // 0072BEAE push 0x0C
    CallAt(c, R32(0x922928u), 0x0072BEB6);  // 0072BEB0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072BEB6 add esp, 0x04
    if (c.eax != 0) {  // 0072BEBB jz 0x0072BECF
        W32(c.eax, 0x7F5BA0u);  // 0072BEBD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72B450u);  // 0072BEC3 mov dword ptr [eax+0x04], 0x72B450
        W32(c.eax + 0x8u, c.esi);  // 0072BECA mov [eax+0x08], esi
        goto loc_0072BED1;  // 0072BECD jmp 0x0072BED1
    }
    c.eax = 0u;  // 0072BECF xor eax, eax
loc_0072BED1:
    Push(c, 0x0u);  // 0072BED1 push 0x00
    Push(c, c.eax);  // 0072BED3 push eax
    Push(c, c.esi);  // 0072BED4 push esi
    Push(c, 0x0u);  // 0072BED5 push 0x00
    Push(c, 0x0u);  // 0072BED7 push 0x00
    Push(c, 0x0u);  // 0072BED9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072BEE1);  // 0072BEDB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072BEE1 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0072BEE4 lea ecx, [esp+0x0C]
    W32(c.esp + 0xF4u, 0xFFFFFFFFu);  // 0072BEE8 mov dword ptr [esp+0xF4], 0xFFFFFFFF
    CallAt(c, 0x0052B970, 0x0072BEF8);  // 0072BEF3 call 0x0052B970
    c.ecx = R32(c.esp + 0xECu);  // 0072BEF8 mov ecx, [esp+0xEC]
    W32(c.fs_base, c.ecx);  // 0072BEFF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0072BF06 pop esi
    c.esp = c.esp + 0xF4u;  // 0072BF07 add esp, 0xF4
    return Ret(c);  // 0072BF0D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D3860) { decomp::BroLvl_mons1_EndOn_Client_GetVelocity(ctx); }
DECOMP_FUNC(006DBA90) { decomp::BroLvl_mons1_EndOn_GetEntArray_event4_mortarWall_failsafe(ctx); }
DECOMP_FUNC(006DCF50) { decomp::BroLvl_mons1_Event5MillP47Flyby(ctx); }
DECOMP_FUNC(006DD3B0) { decomp::BroLvl_mons1_MoveToMillSpot5(ctx); }
DECOMP_FUNC(006E4EE0) { decomp::BroLvl_mons1_EndOnString_StartThread_ent_str_str_PROLOGUE_pitch(ctx); }
DECOMP_FUNC(006E5C0D) { decomp::BroLvl_mons1_DynArray_Resize_ScrEnt_GetTarget_fire_trail(ctx); }
DECOMP_FUNC(006E84F0) { decomp::BroLvl_mons1_Event5MillMg42Shooter2(ctx); }
DECOMP_FUNC(006EC450) { decomp::BroLvl_mons1_WaitReachedWaitNode(ctx); }
DECOMP_FUNC(006EDA80) { decomp::BroLvl_mons1_Wait_DynArray_Resize_6EDA80(ctx); }
DECOMP_FUNC(006F1D10) { decomp::BroLvl_mons1_WaitTill_GetEntArray_event11_windowGuys(ctx); }
DECOMP_FUNC(006F6D6D) { decomp::BroLvl_mons1_CreateThread_Wait_MON_E03L01_CAS_WhatTheHel(ctx); }
DECOMP_FUNC(006F7960) { decomp::Bro_mons1_rail__event3_reactionDialogue(ctx); }
DECOMP_FUNC(006FCA90) { decomp::BroLvl_mons1_Event5MortarRunWall(ctx); }
DECOMP_FUNC(00706C40) { decomp::BroLvl_mons1_CheckpointRail(ctx); }
DECOMP_FUNC(0070F460) { decomp::BroLvl_mons1_DriverDead(ctx); }
DECOMP_FUNC(0071D590) { decomp::BroLvl_mons1_JeepPassengerDummies(ctx); }
DECOMP_FUNC(0071DF70) { decomp::BroLvl_mons1_Event5Battle2GateKick(ctx); }
DECOMP_FUNC(007202E0) { decomp::BroLvl_mons1_Start_ShedCrashFence_Etc(ctx); }
DECOMP_FUNC(007208F0) { decomp::BroLvl_mons1_ScrWait_NotifyName_HashName_reached_end_node(ctx); }
DECOMP_FUNC(00723710) { decomp::BroLvl_mons1_PanzerTrigger(ctx); }
DECOMP_FUNC(0072BA90) { decomp::BroLvl_mons1_StartThread_ent_i_PROLOGUE_StartThreadFunctor1(ctx); }
DECOMP_FUNC(0072BCB0) { decomp::BroLvl_mons1_QueueNotify_SpawnerGroupParams_Init_event6_mill_wave3(ctx); }
