// game/actor: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

// Actor_GrenadeAnim (00204320)
// Actor_Grenade_Recover / Actor_Grenade_Cower (eax actor): the stationary anim (esi the anim's record), the actor's
// +0x12c set to 1, then 0x203de0
void Actor_GrenadeAnim(X86Context& c) {
    Push(c, c.esi);  // 00204320 push esi
    c.esi = 0x987BD8u;  // 00204321 mov esi, 0x987BD8
    W32(c.eax + 0x12Cu, 0x1u);  // 00204326 mov dword ptr [eax+0x12C], 0x01
    CallAt(c, 0x00203DE0, 0x00204335);  // 00204330 call 0x00203DE0
    c.esi = Pop(c);  // 00204335 pop esi
    return Ret(c);  // 00204336 ret
}

// Actor_GrenadeAnim_00204340 (00204340)
// Actor_Grenade_Recover / Actor_Grenade_Cower (eax actor): the stationary anim (esi the anim's record), the actor's
// +0x12c set to 1, then 0x203de0
void Actor_GrenadeAnim_00204340(X86Context& c) {
    Push(c, c.esi);  // 00204340 push esi
    c.esi = 0x987BC8u;  // 00204341 mov esi, 0x987BC8
    W32(c.eax + 0x12Cu, 0x1u);  // 00204346 mov dword ptr [eax+0x12C], 0x01
    CallAt(c, 0x00203DE0, 0x00204355);  // 00204350 call 0x00203DE0
    c.esi = Pop(c);  // 00204355 pop esi
    return Ret(c);  // 00204356 ret
}

// Actor_ShotAtEvent (00204360): events 0x10 and 0x11 (edx) passed on as Actor_ShotAt with quiet set or clear; others
// ignored (ret 0x10) (in: EDX)
void Actor_ShotAtEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.edx; ub = 0x10u;
    c.edx = c.edx - 0x10u;  // 00204360 sub edx, 0x10
    Push(c, c.edi);  // 00204363 push edi
    c.edi = R32(c.esp + 0x8u);  // 00204364 mov edi, [esp+0x08]
    if (ua != ub) {  // 00204368 jz 0x00204379
        c.edx = c.edx - 1u;  // 0020436A dec edx
        if (c.edx != 0) goto loc_00204381;  // 0020436B jnz 0x00204381
        Push(c, 0x1u);  // 0020436D push 0x01
        Push(c, c.esi);  // 0020436F push esi
        CallAt(c, 0x00203780, 0x00204375);  // 00204370 call 0x00203780
        c.edi = Pop(c);  // 00204375 pop edi
        return Ret(c, 0x10);  // 00204376 ret 0x10
    }
    Push(c, 0x0u);  // 00204379 push 0x00
    Push(c, c.esi);  // 0020437B push esi
    CallAt(c, 0x00203780, 0x00204381);  // 0020437C call 0x00203780
loc_00204381:
    c.edi = Pop(c);  // 00204381 pop edi
    return Ret(c, 0x10);  // 00204382 ret 0x10
}

// Actor_SetOrientFromDir (00204850)
// the orientation from a direction (vectoangles, 0x002a0850): out +4 = the pitch, out +8 and +0xc = the yaw plus the
// offset, each through a 16-bit angle (ANGLE2SHORT and back); xmm0..xmm3 and eax, ecx as the game leaves them
void Actor_SetOrientFromDir(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00204850 sub esp, 0x0C
    Push(c, c.edi);  // 00204853 push edi
    c.edi = c.esp + 0x4u;  // 00204854 lea edi, [esp+0x04]
    CallAt(c, 0x002A0850, 0x0020485D);  // 00204858 call 0x002A0850
    LoadSS(c, 1, R32(0x83EBD8u));  // 0020485D movss xmm1, dword ptr [0x0083EBD8]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00204865 movss xmm0, dword ptr [esp+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0020486B addss xmm0, [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x4u));  // 00204871 movss xmm2, dword ptr [esp+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00204877 mulss xmm2, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0020487B mulss xmm0, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 0020487F cvttss2si eax, xmm2
    LoadSS(c, 2, R32(0x83EBD4u));  // 00204883 movss xmm2, dword ptr [0x0083EBD4]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0020488B cvttss2si ecx, xmm0
    c.eax = c.eax & 0xFFFFu;  // 0020488F and eax, 0xFFFF
    c.ecx = c.ecx & 0xFFFFu;  // 00204894 and ecx, 0xFFFF
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 0020489A cvtsi2ss xmm3, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0020489E cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002048A2 mulss xmm0, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002048A6 mulss xmm3, xmm2
    W32(c.ebx + 0x4u, c.xmm[3].u[0]);  // 002048AA movss [ebx+0x04], xmm3
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 002048AF movss [ebx+0x08], xmm0
    W32(c.ebx + 0xCu, c.xmm[0].u[0]);  // 002048B4 movss [ebx+0x0C], xmm0
    c.edi = Pop(c);  // 002048B9 pop edi
    c.esp = c.esp + 0xCu;  // 002048BA add esp, 0x0C
    return Ret(c, 0x4);  // 002048BD ret 0x04
}

// Sentient_TakeNodeClaim (002048C0): EAX other sentient, EBX sentient: claims the other's node (+0x48).
void Sentient_TakeNodeClaim(X86Context& c) {
    uint32_t ua = 0;
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x48u)));  // 002048C0 mov ax, word ptr [eax+0x48]
    if ((c.eax & 0xFFFF) == 0) goto loc_0020492F;  // 002048C7 jz 0x0020492F
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_0020492F;  // 002048CD jz 0x0020492F
    c.edx = R32(0x95F4F4u);  // 002048CF mov edx, [0x0095F4F4]
    c.ecx = 0u;  // 002048D5 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002048D7 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002048DA shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002048DE dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002048DF movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 002048E2 mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == 0) goto loc_0020492F;  // 002048E8 jz 0x0020492F
    c.edx = R32(c.ecx + 0x10u);  // 002048EA mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002048ED and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002048F2 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 002048F5 add eax, edx
    ua = c.eax;
    Push(c, c.esi);  // 002048F7 push esi
    c.esi = c.eax;  // 002048F8 mov esi, eax
    if (ua != 0) {  // 002048FA jz 0x0020492E
        Push(c, c.edi);  // 002048FC push edi
        c.edi = c.ebx + 0x48u;  // 002048FD lea edi, [ebx+0x48]
        c.eax = c.edi;  // 00204900 mov eax, edi
        CallAt(c, 0x00014480, 0x00204907);  // 00204902 call 0x00014480
        if ((c.eax & 0xFF) != 0) {  // 00204909 jz 0x00204919
            c.eax = c.edi;  // 0020490B mov eax, edi
            CallAt(c, 0x002BA010, 0x00204912);  // 0020490D call 0x002BA010
            c.edx = c.eax;  // 00204912 mov edx, eax
            CallAt(c, 0x002BA2A0, 0x00204919);  // 00204914 call 0x002BA2A0
        }
        c.eax = c.ebx;  // 00204919 mov eax, ebx
        CallAt(c, 0x002CABF0, 0x00204920);  // 0020491B call 0x002CABF0
        SetLow16(c.eax, uint32_t(R16(c.esi)));  // 00204920 mov ax, word ptr [esi]
        W16(c.edi, uint16_t((c.eax & 0xFFFF)));  // 00204923 mov word ptr [edi], ax
        SetLow16(c.ecx, uint32_t(R16(c.esi)));  // 00204926 mov cx, word ptr [esi]
        W16(c.ebx + 0x50u, uint16_t((c.ecx & 0xFFFF)));  // 00204929 mov word ptr [ebx+0x50], cx
        c.edi = Pop(c);  // 0020492D pop edi
    }
    c.esi = Pop(c);  // 0020492E pop esi
loc_0020492F:
    return Ret(c);  // 0020492F ret
}

// Actor_Pain (00204930): the actor's pain: the attacker remembered, the yaw to it, and the pain state pushed through
// its state table
void Actor_Pain(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00204930 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 00204934 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00204935 mov ebx, [esp+0x0C]
    W32(c.eax + 0x374u, c.ebx);  // 00204939 mov [eax+0x374], ebx
    c.ecx = R32(c.ebx + 0x224u);  // 0020493F mov ecx, [ebx+0x224]
    Push(c, c.esi);  // 00204945 push esi
    c.esi = R32(c.eax + 0x240u);  // 00204946 mov esi, [eax+0x240]
    c.eax = c.ecx;  // 0020494C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0020494E and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00204984;  // 00204958 jnl 0x00204984
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0020495A mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00204961 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00204984;  // 00204966 jnz 0x00204984
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00204968 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00204984;  // 00204971 jz 0x00204984
    c.eax = R32(c.ebx + 0x244u);  // 00204973 mov eax, [ebx+0x244]
    if (c.eax == 0) goto loc_00204984;  // 0020497B jz 0x00204984
    c.ecx = c.esi;  // 0020497D mov ecx, esi
    CallAt(c, 0x001FB3F0, 0x00204984);  // 0020497F call 0x001FB3F0
loc_00204984:
    c.eax = R32(c.esi + 0x4u);  // 00204984 mov eax, [esi+0x04]
    if (R32(c.eax + 0x34u) != 0x1u) {  // 0020498B jz 0x00204A4F
        c.ecx = R32(c.esp + 0x14u);  // 00204991 mov ecx, [esp+0x14]
        Push(c, c.ebp);  // 00204995 push ebp
        c.ebp = R32(c.esp + 0x20u);  // 00204996 mov ebp, [esp+0x20]
        Push(c, c.edi);  // 0020499A push edi
        c.edi = R32(c.esp + 0x28u);  // 0020499B mov edi, [esp+0x28]
        W32(c.esi + 0x22Cu, c.ecx);  // 0020499F mov [esi+0x22C], ecx
        c.ecx = c.edi;  // 002049A5 mov ecx, edi
        W32(c.esi + 0x228u, c.ebp);  // 002049A7 mov [esi+0x228], ebp
        CallAt(c, 0x002A1830, 0x002049B2);  // 002049AD call 0x002A1830
        c.edx = R32(c.esp + 0x14u);  // 002049B2 mov edx, [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + 0x154u);  // 002049B6 subss xmm0, [edx+0x154]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 002049BE mulss xmm0, [0x0083EBD8]
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002049C6 cvttss2si eax, xmm0
        c.eax = c.eax & 0xFFFFu;  // 002049CA and eax, 0xFFFF
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 002049CF cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 002049D3 mulss xmm0, [0x0083EBD4]
        if (c.xmm[0].f[0] > F(0x83EB60u)) {  // 002049E2 jbe 0x002049EC
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 002049E4 subss xmm0, [0x0083EBCC]
        }
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002049EC cvttss2si ecx, xmm0
        W32(c.esi + 0x230u, c.ecx);  // 002049F0 mov [esi+0x230], ecx
        c.edx = R32(c.edi);  // 002049F6 mov edx, [edi]
        W32(c.esi + 0x234u, c.edx);  // 002049F8 mov [esi+0x234], edx
        c.eax = R32(c.edi + 0x4u);  // 002049FE mov eax, [edi+0x04]
        W32(c.esi + 0x238u, c.eax);  // 00204A01 mov [esi+0x238], eax
        c.ecx = R32(c.edi + 0x8u);  // 00204A07 mov ecx, [edi+0x08]
        c.eax = R32(c.esi + 0x20u);  // 00204A0A mov eax, [esi+0x20]
        W32(c.esi + 0x23Cu, c.ecx);  // 00204A0D mov [esi+0x23C], ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 00204A13 mov ecx, [esp+0x2C]
        c.edx = R32(c.ecx * 4 + 0x95C0B0u);  // 00204A17 mov edx, [ecx*4+0x95C0B0]
        Push(c, c.ecx);  // 00204A1E push ecx
        c.ecx = R32(c.esp + 0x24u);  // 00204A1F mov ecx, [esp+0x24]
        Push(c, c.edi);  // 00204A23 push edi
        W32(c.esi + 0x240u, c.edx);  // 00204A24 mov [esi+0x240], edx
        c.edx = R32(c.esp + 0x24u);  // 00204A2A mov edx, [esp+0x24]
        c.eax = R32(c.esi + c.eax * 4 + 0x8u);  // 00204A2E mov eax, [esi+eax*4+0x08]
        Push(c, c.ebp);  // 00204A32 push ebp
        Push(c, c.ecx);  // 00204A33 push ecx
        Push(c, c.edx);  // 00204A34 push edx
        c.eax = c.eax + c.eax * 8;  // 00204A35 lea eax, [eax+eax*8]
        c.edx = c.ebx;  // 00204A38 mov edx, ebx
        c.ecx = c.esi;  // 00204A3A mov ecx, esi
        CallAt(c, R32(c.eax * 4 + 0x830C44u), 0x00204A43);  // 00204A3C call [eax*4+0x830C44]
        c.edi = 0x8u;  // 00204A43 mov edi, 0x08
        CallAt(c, 0x00202770, 0x00204A4D);  // 00204A48 call 0x00202770
        c.edi = Pop(c);  // 00204A4D pop edi
        c.ebp = Pop(c);  // 00204A4E pop ebp
    }
    c.esi = Pop(c);  // 00204A4F pop esi
    c.ebx = Pop(c);  // 00204A50 pop ebx
    return Ret(c);  // 00204A51 ret
}

// Path_GetNegotiationNodeInfo (00204E10): a negotiation node's script name hashed (no case) and inserted in the name
// map (in: EAX)
void Path_GetNegotiationNodeInfo(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x386u)))));  // 00204E10 movsx ecx, word ptr [eax+0x386]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 00204E17 imul ecx, ecx, 0x1C
    Push(c, c.ebp);  // 00204E1A push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00204E1B mov ebp, [esp+0x08]
    c.eax = c.ecx + c.eax * 1 + 0x18u;  // 00204E1F lea eax, [ecx+eax*1+0x18]
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 00204E23 mov ax, word ptr [eax]
    ua = (c.eax & 0xFFFF);
    Push(c, c.esi);  // 00204E29 push esi
    Push(c, c.edi);  // 00204E2A push edi
    if (ua != 0) {  // 00204E2B jz 0x00204E33
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_00204E37;  // 00204E31 jnz 0x00204E37
    }
    c.esi = 0u;  // 00204E33 xor esi, esi
    goto loc_00204E65;  // 00204E35 jmp 0x00204E65
loc_00204E37:
    c.edx = 0u;  // 00204E37 xor edx, edx
    SetLow16(c.edx, (c.eax & 0xFFFF));  // 00204E39 mov dx, ax
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);  // 00204E3C shr dx, 0x09
    c.edx = c.edx - 1u;  // 00204E40 dec edx
    c.ecx = (c.edx & 0xFFFF);  // 00204E41 movzx ecx, dx
    c.edx = R32(0x95F4F4u);  // 00204E44 mov edx, [0x0095F4F4]
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 00204E4A mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == 0) {  // 00204E50 jnz 0x00204E56
        c.esi = 0u;  // 00204E52 xor esi, esi
        goto loc_00204E65;  // 00204E54 jmp 0x00204E65
    }
    c.edx = R32(c.ecx + 0x10u);  // 00204E56 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 00204E59 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00204E5E shl eax, 0x07
    c.eax = c.eax + c.edx;  // 00204E61 add eax, edx
    c.esi = c.eax;  // 00204E63 mov esi, eax
loc_00204E65:
    c.eax = R32(c.esi + 0x40u);  // 00204E65 mov eax, [esi+0x40]
    W32(c.ebp + 0x8u, c.eax);  // 00204E68 mov [ebp+0x08], eax
    W32(c.ebp + 0xCu, 0x0u);  // 00204E6B mov dword ptr [ebp+0x0C], 0x00
    c.eax = R32(c.esi + 0x3Cu);  // 00204E72 mov eax, [esi+0x3C]
    if (c.eax == 0) goto loc_00204EA9;  // 00204E77 jz 0x00204EA9
    c.edi = c.eax + 0x6u;  // 00204E79 lea edi, [eax+0x06]
    if (c.edi == 0) goto loc_00204EA9;  // 00204E7E jz 0x00204EA9
    Push(c, c.ebx);  // 00204E80 push ebx
    Push(c, c.edi);  // 00204E81 push edi
    CallAt(c, 0x002F5470, 0x00204E87);  // 00204E82 call 0x002F5470
    c.ebx = c.eax;  // 00204E87 mov ebx, eax
    Push(c, c.edi);  // 00204E89 push edi
    Push(c, c.ebx);  // 00204E8A push ebx
    CallAt(c, 0x00300B30, 0x00204E90);  // 00204E8B call 0x00300B30
    c.edx = R32(c.esp + 0x24u);  // 00204E90 mov edx, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 00204E94 add esp, 0x0C
    c.eax = c.ebx;  // 00204E97 mov eax, ebx
    c.ebx = Pop(c);  // 00204E99 pop ebx
    W16(c.ebp + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 00204E9A mov word ptr [ebp+0x04], ax
    c.ecx = R32(c.esi + 0x50u);  // 00204E9E mov ecx, [esi+0x50]
    c.edi = Pop(c);  // 00204EA1 pop edi
    c.esi = Pop(c);  // 00204EA2 pop esi
    W32(c.edx, c.ecx);  // 00204EA3 mov [edx], ecx
    c.ebp = Pop(c);  // 00204EA5 pop ebp
    return Ret(c, 0x8);  // 00204EA6 ret 0x08
loc_00204EA9:
    c.edx = R32(c.esp + 0x14u);  // 00204EA9 mov edx, [esp+0x14]
    c.eax = 0u;  // 00204EAD xor eax, eax
    W16(c.ebp + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 00204EAF mov word ptr [ebp+0x04], ax
    c.ecx = R32(c.esi + 0x50u);  // 00204EB3 mov ecx, [esi+0x50]
    c.edi = Pop(c);  // 00204EB6 pop edi
    c.esi = Pop(c);  // 00204EB7 pop esi
    W32(c.edx, c.ecx);  // 00204EB8 mov [edx], ecx
    c.ebp = Pop(c);  // 00204EBA pop ebp
    return Ret(c, 0x8);  // 00204EBB ret 0x08
}

// Actor_Grenade_CoverAttack (00204F80): (actor in EAX): grenade state: cower without an enemy, else the cover
// attack anim.
void Actor_Grenade_CoverAttack(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x4u);  // 00204F80 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 00204F83 mov edx, [ecx+0x3C]
    if (c.edx == 0) {  // 00204F88 jnz 0x00204FC1
        W32(c.eax + 0x28u, 0x25Au);  // 00204F8A mov dword ptr [eax+0x28], 0x25A
        c.edx = R32(0x98540Cu);  // 00204F91 mov edx, [0x0098540C]
        c.edx = c.edx + 1u;  // 00204F97 inc edx
        W32(c.eax + 0x2Cu, c.edx);  // 00204F98 mov [eax+0x2C], edx
        c.ecx = R32(0x98540Cu);  // 00204F9B mov ecx, [0x0098540C]
        Push(c, c.esi);  // 00204FA1 push esi
        c.ecx = c.ecx + 0x1F5u;  // 00204FA2 add ecx, 0x1F5
        c.esi = 0x987BC8u;  // 00204FA8 mov esi, 0x987BC8
        W32(c.eax + 0x34u, c.ecx);  // 00204FAD mov [eax+0x34], ecx
        W32(c.eax + 0x12Cu, 0x1u);  // 00204FB0 mov dword ptr [eax+0x12C], 0x01
        CallAt(c, 0x00203DE0, 0x00204FBF);  // 00204FBA call 0x00203DE0
        c.esi = Pop(c);  // 00204FBF pop esi
        return Ret(c);  // 00204FC0 ret
    }
    c.ecx = R32(c.eax + 0x280u);  // 00204FC1 mov ecx, [eax+0x280]
    ua = c.ecx;
    c.edx = R32(c.eax + 0x820u);  // 00204FC9 mov edx, [eax+0x820]
    W32(c.eax + 0x12Cu, 0x3u);  // 00204FCF mov dword ptr [eax+0x12C], 0x03
    W32(c.eax + 0x254u, c.edx);  // 00204FD9 mov [eax+0x254], edx
    if (ua != 0) {  // 00204FDF jz 0x00204FEF
        W32(c.eax + 0x27Cu, c.ecx);  // 00204FE1 mov [eax+0x27C], ecx
        W8(c.eax + 0x285u, uint8_t(0x1u));  // 00204FE7 mov byte ptr [eax+0x285], 0x01
        return Ret(c);  // 00204FEE ret
    }
    W32(c.eax + 0x27Cu, 0x4u);  // 00204FEF mov dword ptr [eax+0x27C], 0x04
    W8(c.eax + 0x285u, uint8_t(0x1u));  // 00204FF9 mov byte ptr [eax+0x285], 0x01
    return Ret(c);  // 00205000 ret
}

// BadPlace_OnPathEvent (00205130): a type-1 record (ecx) linked into the world tree (0x2D0DB0); then bad place
// crossing paths cleared when esi is positive (in: ECX, ESI)
void BadPlace_OnPathEvent(X86Context& c) {
    c.eax = uint32_t(R8(c.ecx + 0x8u));  // 00205130 movzx eax, byte ptr [ecx+0x08]
    c.eax = c.eax - 1u;  // 00205134 dec eax
    if (c.eax == 0) {  // 00205135 jnz 0x0020514D
        c.eax = uint32_t(R8(c.ecx + 0x9u));  // 00205137 movzx eax, byte ptr [ecx+0x09]
        Push(c, c.esi);  // 0020513B push esi
        Push(c, c.eax);  // 0020513C push eax
        c.ecx = c.ecx + 0xCu;  // 0020513D add ecx, 0x0C
        Push(c, c.ecx);  // 00205140 push ecx
        c.ecx = R32(0x95F4F4u);  // 00205141 mov ecx, [0x0095F4F4]
        Push(c, c.ecx);  // 00205147 push ecx
        CallAt(c, 0x002D0DB0, 0x0020514D);  // 00205148 call 0x002D0DB0
    }
    if (int32_t(c.esi) > 0) {  // 0020514F jle 0x00205156
        return Jump(c, 0x00201E00);  // 00205151 jmp 0x00201E00
    }
    return Ret(c);  // 00205156 ret
}

// Actor_TurnToMoveHistory (002052C0): an actor (ecx) with a path, in state 1 (with bit 0 of +0x77C set, only once
// +0x770 reaches 60) or 7, turned (Actor_SetOrientFromDir) towards its summed move history (Actor_SumMoveHistory)
// when that is not zero, in state 7 only when it is more than about 25 degrees from the yaw at ebx+0xC (cosine 0.9)
// (in: ECX, EAX)
void Actor_TurnToMoveHistory(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 002052C0 sub esp, 0x14
    ua = uint32_t(R16(c.ecx + 0x740u)); ub = 0x0u;
    Push(c, c.ebx);  // 002052CB push ebx
    c.ebx = c.eax;  // 002052CC mov ebx, eax
    if (int16_t(ua) <= int16_t(ub)) goto loc_0020539D;  // 002052CE jle 0x0020539D
    Push(c, c.esi);  // 002052D4 push esi
    c.esi = R32(c.ecx + 0x278u);  // 002052D5 mov esi, [ecx+0x278]
    if (c.esi != 0x1u) {  // 002052DE jz 0x002052EE
        if (c.esi != 0x7u) goto loc_0020539C;  // 002052E3 jnz 0x0020539C
        if (c.esi != 0x1u) goto loc_0020530C;  // 002052EC jnz 0x0020530C
    }
    if ((uint32_t(R8(c.ecx + 0x77Cu)) & 0x1u) == 0) goto loc_0020530C;  // 002052F5 jz 0x0020530C
    LoadSS(c, 0, R32(0x83EB3Cu));  // 002052F7 movss xmm0, dword ptr [0x0083EB3C]
    if (c.xmm[0].f[0] > F(c.ecx + 0x770u)) goto loc_0020539C;  // 00205306 jnbe 0x0020539C
loc_0020530C:
    c.eax = c.esp + 0x10u;  // 0020530C lea eax, [esp+0x10]
    CallAt(c, 0x001FBAF0, 0x00205315);  // 00205310 call 0x001FBAF0
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00205315 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 0020531B xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00205321 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00205325 jp 0x00205336
        LoadSS(c, 1, R32(c.esp + 0x14u));  // 00205327 movss xmm1, dword ptr [esp+0x14]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00205330 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020539C;  // 00205334 jnp 0x0020539C
    }
    if (c.esi == 0x7u) {  // 00205339 jnz 0x00205391
        c.esi = c.esp + 0x10u;  // 0020533B lea esi, [esp+0x10]
        CallAt(c, 0x00297700, 0x00205344);  // 0020533F call 0x00297700
        LoadSS(c, 0, R32(c.ebx + 0xCu));  // 00205344 movss xmm0, dword ptr [ebx+0x0C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 00205349 mulss xmm0, [0x0083EDD8]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00205351 movss [esp+0x08], xmm0
        c.eax = R32(c.esp + 0x8u);  // 00205357 mov eax, [esp+0x08]
        Push(c, c.eax);  // 0020535B push eax
        c.ecx = c.esp + 0x10u;  // 0020535C lea ecx, [esp+0x10]
        c.eax = c.esp + 0xCu;  // 00205360 lea eax, [esp+0x0C]
        CallAt(c, 0x000110F0, 0x00205369);  // 00205364 call 0x000110F0
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 00205369 movss xmm0, dword ptr [esp+0x0C]
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 0020536F movss xmm1, dword ptr [esp+0x10]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 00205375 mulss xmm0, [esp+0x18]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 0020537B mulss xmm1, [esp+0x14]
        c.esp = c.esp + 0x4u;  // 00205381 add esp, 0x04
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00205384 addss xmm0, xmm1
        if (c.xmm[0].f[0] >= F(0x83EC18u)) goto loc_0020539C;  // 0020538F jnb 0x0020539C
    }
    Push(c, 0x0u);  // 00205391 push 0x00
    c.esi = c.esp + 0x14u;  // 00205393 lea esi, [esp+0x14]
    CallAt(c, 0x00204850, 0x0020539C);  // 00205397 call 0x00204850
loc_0020539C:
    c.esi = Pop(c);  // 0020539C pop esi
loc_0020539D:
    c.ebx = Pop(c);  // 0020539D pop ebx
    c.esp = c.esp + 0x14u;  // 0020539E add esp, 0x14
    return Ret(c);  // 002053A1 ret
}

// Actor_SetDesiredAngles (002053B0)
// the desired angles (+0x100 pitch, +0x104 yaw) through 16-bit angles, then the turn toward them (0x002a2af0: the
// angles {pitch, yaw, 0}, +0x108; esi +0x120, edi +0x114); eax as the game leaves it
void Actor_SetDesiredAngles(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 002053B0 sub esp, 0x0C
    LoadSS(c, 1, R32(0x83EBD8u));  // 002053B3 movss xmm1, dword ptr [0x0083EBD8]
    LoadSS(c, 2, R32(0x83EBD4u));  // 002053BB movss xmm2, dword ptr [0x0083EBD4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002053C3 mulss xmm0, xmm1
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002053C7 cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 002053CB and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002053D1 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002053D5 mulss xmm0, xmm2
    W32(c.eax + 0x100u, c.xmm[0].u[0]);  // 002053D9 movss [eax+0x100], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 002053E1 movss [esp], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002053E6 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002053EC mulss xmm0, xmm1
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002053F0 cvttss2si edx, xmm0
    Push(c, c.esi);  // 002053F4 push esi
    c.edx = c.edx & 0xFFFFu;  // 002053F5 and edx, 0xFFFF
    Push(c, c.edi);  // 002053FB push edi
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002053FC cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00205400 mulss xmm0, xmm2
    W32(c.eax + 0x104u, c.xmm[0].u[0]);  // 00205404 movss [eax+0x104], xmm0
    c.esi = c.eax + 0x120u;  // 0020540C lea esi, [eax+0x120]
    c.edi = c.eax + 0x114u;  // 00205412 lea edi, [eax+0x114]
    c.eax = c.eax + 0x108u;  // 00205418 add eax, 0x108
    Push(c, c.eax);  // 0020541D push eax
    c.eax = c.esp + 0xCu;  // 0020541E lea eax, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00205422 movss [esp+0x10], xmm0
    c.xmm[0] = X86Xmm{};  // 00205428 xorps xmm0, xmm0
    Push(c, c.eax);  // 0020542B push eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0020542C movss [esp+0x18], xmm0
    CallAt(c, 0x002A2AF0, 0x00205437);  // 00205432 call 0x002A2AF0
    c.esp = c.esp + 0x8u;  // 00205437 add esp, 0x08
    c.edi = Pop(c);  // 0020543A pop edi
    c.esi = Pop(c);  // 0020543B pop esi
    c.esp = c.esp + 0xCu;  // 0020543C add esp, 0x0C
    return Ret(c, 0x4);  // 0020543F ret 0x04
}

// BadPlace_FreeAt (00205760)
// the bad place of index eax freed: its nodes released (0x2d0db0) while it is of type 1, its type cleared, then on
// into 0x11d660 with its name (ecx)
void BadPlace_FreeAt(X86Context& c) {
    if (int32_t(c.eax) >= 0) {  // 00205762 jl 0x002057A5
        Push(c, c.esi);  // 00205764 push esi
        c.esi = c.eax + c.eax * 4;  // 00205765 lea esi, [eax+eax*4]
        c.esi = c.esi << 3u;  // 00205768 shl esi, 0x03
        c.eax = uint32_t(R8(c.esi + 0x98A578u));  // 0020576B movzx eax, byte ptr [esi+0x98A578]
        c.eax = c.eax - 1u;  // 00205772 dec eax
        if (c.eax == 0) {  // 00205773 jnz 0x00205792
            c.eax = uint32_t(R8(c.esi + 0x98A579u));  // 00205775 movzx eax, byte ptr [esi+0x98A579]
            c.edx = R32(0x95F4F4u);  // 0020577C mov edx, [0x0095F4F4]
            Push(c, 0xFFFFFFFFu);  // 00205782 push 0xFFFFFFFF
            Push(c, c.eax);  // 00205784 push eax
            c.ecx = c.esi + 0x98A57Cu;  // 00205785 lea ecx, [esi+0x98A57C]
            Push(c, c.ecx);  // 0020578B push ecx
            Push(c, c.edx);  // 0020578C push edx
            CallAt(c, 0x002D0DB0, 0x00205792);  // 0020578D call 0x002D0DB0
        }
        W8(c.esi + 0x98A578u, uint8_t(0x0u));  // 00205792 mov byte ptr [esi+0x98A578], 0x00
        c.ecx = c.esi + 0x98A574u;  // 00205799 lea ecx, [esi+0x98A574]
        c.esi = Pop(c);  // 0020579F pop esi
        return Jump(c, 0x0011D660);  // 002057A0 jmp 0x0011D660
    }
    return Ret(c);  // 002057A5 ret
}

// Actor_TurnTowardAnglesClamped (002057B0): the actor's (esi) desired yaw and pitch turned toward the target angles
// (+0x140, or +0x12C when that is clear), each difference wrapped to [-180, 180] (fmod) and clamped to 0.8 of the
// turn limit argument, then set through 0x2053B0 (in: ESI)
void Actor_TurnTowardAnglesClamped(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.ecx = R32(c.esi + 0x140u);  // 002057B0 mov ecx, [esi+0x140]
    c.eax = c.esi + 0x140u;  // 002057B6 lea eax, [esi+0x140]
    c.esp = c.esp - 0x10u;  // 002057BC sub esp, 0x10
    ua = c.ecx;
    Push(c, c.edi);  // 002057C1 push edi
    c.edi = c.eax;  // 002057C2 mov edi, eax
    if (ua == 0) {  // 002057C4 jnz 0x002057CC
        c.edi = c.esi + 0x12Cu;  // 002057C6 lea edi, [esi+0x12C]
    }
    c.ecx = R32(c.edi + 0x4u);  // 002057CC mov ecx, [edi+0x04]
    c.eax = R32(c.esi + 0x100u);  // 002057CF mov eax, [esi+0x100]
    W32(c.esp + 0x4u, c.ecx);  // 002057D5 mov [esp+0x04], ecx
    x87_push(c, double(F(c.esp + 0x4u)));  // 002057D9 fld [esp+0x04]
    W32(c.esp + 0x8u, c.eax);  // 002057DD mov [esp+0x08], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002057E1 fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 002057E5 fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x002057F0);  // 002057EB call 0x0033ACDA
    FstpF(c, c.esp + 0x8u);  // 002057F0 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002057F4 fld [esp+0x08]
    FstpF(c, c.esp + 0x4u);  // 002057F8 fstp [esp+0x04]
    x87_push(c, double(F(0x83EB60u)));  // 002057FC fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00205802 movss xmm0, dword ptr [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00205808 fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0020580C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0020580E fstp st0
    if (da > db) {  // 00205810 jbe 0x0020581A
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 00205812 subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 0020581A movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00205825 jbe 0x0020582F
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 00205827 addss xmm0, [0x0083EBCC]
    }
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 0020582F cvtsi2ss xmm1, [esp+0x18]
    c.xmm[2] = c.xmm[1];  // 00205835 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBC0u));  // 00205838 mulss xmm2, [0x0083EBC0]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00205843 movss [esp+0x0C], xmm1
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 00205849 movss [esp+0x04], xmm2
    if (fa > fb) {  // 0020584F jbe 0x00205856
        c.xmm[0] = c.xmm[2];  // 00205851 movaps xmm0, xmm2
        goto loc_00205866;  // 00205854 jmp 0x00205866
    }
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83F0C4u));  // 00205856 mulss xmm1, [0x0083F0C4]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00205866;  // 00205861 jbe 0x00205866
    c.xmm[0] = c.xmm[1];  // 00205863 movaps xmm0, xmm1
loc_00205866:
    c.eax = R32(c.edi + 0x8u);  // 00205866 mov eax, [edi+0x08]
    c.edx = R32(c.esi + 0x104u);  // 00205869 mov edx, [esi+0x104]
    LoadSS(c, 1, R32(c.esi + 0x100u));  // 0020586F movss xmm1, dword ptr [esi+0x100]
    W32(c.esp + 0x18u, c.eax);  // 00205877 mov [esp+0x18], eax
    x87_push(c, double(F(c.esp + 0x18u)));  // 0020587B fld [esp+0x18]
    W32(c.esp + 0x8u, c.edx);  // 0020587F mov [esp+0x08], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00205883 fsub [esp+0x08]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00205887 addss xmm1, xmm0
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 0020588B fld [0x0083ED40]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00205891 movss [esp+0x10], xmm1
    CallAt(c, 0x0033ACDA, 0x0020589C);  // 00205897 call 0x0033ACDA
    FstpF(c, c.esp + 0x18u);  // 0020589C fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002058A0 fld [esp+0x18]
    c.edi = Pop(c);  // 002058A4 pop edi
    FstpF(c, c.esp + 0x14u);  // 002058A5 fstp [esp+0x14]
    x87_push(c, double(F(0x83EB60u)));  // 002058A9 fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002058AF movss xmm0, dword ptr [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002058B5 fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002058B9 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002058BB fstp st0
    if (da > db) {  // 002058BD jbe 0x002058C7
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 002058BF subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 002058C7 movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002058D2 jbe 0x002058DC
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 002058D4 addss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(c.esp));  // 002058DC movss xmm1, dword ptr [esp]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002058E4 movss [esp+0x14], xmm0
    if (!(fa > fb)) {  // 002058EA jnbe 0x002058FF
        LoadSS(c, 1, R32(c.esp + 0x8u));  // 002058EC movss xmm1, dword ptr [esp+0x08]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83F0C4u));  // 002058F2 mulss xmm1, [0x0083F0C4]
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00205905;  // 002058FD jbe 0x00205905
    }
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002058FF movss [esp+0x14], xmm1
loc_00205905:
    x87_push(c, double(F(c.esp + 0x14u)));  // 00205905 fld [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00205909 movss xmm0, dword ptr [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esi + 0x104u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0020590F fadd [esi+0x104]
    FstpF(c, c.esp + 0x14u);  // 00205915 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 00205919 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0020591D add esp, 0x10
    W32(c.esp + 0x4u, c.ecx);  // 00205920 mov [esp+0x04], ecx
    c.eax = c.esi;  // 00205924 mov eax, esi
    return Jump(c, 0x002053B0);  // 00205926 jmp 0x002053B0
}

// Actor_RotateOrient (00205930)
// turns the actor by the deltas (xmm4 yaw, xmm5 pitch): its orientation pairs (+0x130/+0x138, +0x144/+0x14c), its
// entity's angles (+0x154, the others 0) and the desired angles (Actor_SetDesiredAngles); eax as the game leaves it
void Actor_RotateOrient(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x138u));  // 00205930 movss xmm0, dword ptr [eax+0x138]
    LoadSS(c, 1, R32(c.eax + 0x130u));  // 00205938 movss xmm1, dword ptr [eax+0x130]
    LoadSS(c, 2, R32(0x83EBD8u));  // 00205940 movss xmm2, dword ptr [0x0083EBD8]
    LoadSS(c, 3, R32(0x83EBD4u));  // 00205948 movss xmm3, dword ptr [0x0083EBD4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00205950 addss xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00205954 mulss xmm0, xmm2
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00205958 cvttss2si edx, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0020595C addss xmm1, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00205960 mulss xmm1, xmm2
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00205964 cvttss2si ecx, xmm1
    c.edx = c.edx & 0xFFFFu;  // 00205968 and edx, 0xFFFF
    c.ecx = c.ecx & 0xFFFFu;  // 0020596E and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00205974 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00205978 mulss xmm0, xmm3
    W32(c.eax + 0x134u, c.xmm[0].u[0]);  // 0020597C movss [eax+0x134], xmm0
    W32(c.eax + 0x138u, c.xmm[0].u[0]);  // 00205984 movss [eax+0x138], xmm0
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0020598C cvtsi2ss xmm1, ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00205990 mulss xmm1, xmm3
    W32(c.eax + 0x130u, c.xmm[1].u[0]);  // 00205994 movss [eax+0x130], xmm1
    LoadSS(c, 0, R32(c.eax + 0x14Cu));  // 0020599C movss xmm0, dword ptr [eax+0x14C]
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 002059A4 movss xmm1, dword ptr [eax+0x144]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002059AC addss xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002059B0 mulss xmm0, xmm2
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002059B4 cvttss2si edx, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002059B8 addss xmm1, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002059BC mulss xmm1, xmm2
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002059C0 cvttss2si ecx, xmm1
    c.edx = c.edx & 0xFFFFu;  // 002059C4 and edx, 0xFFFF
    c.ecx = c.ecx & 0xFFFFu;  // 002059CA and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002059D0 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002059D4 mulss xmm0, xmm3
    W32(c.eax + 0x148u, c.xmm[0].u[0]);  // 002059D8 movss [eax+0x148], xmm0
    W32(c.eax + 0x14Cu, c.xmm[0].u[0]);  // 002059E0 movss [eax+0x14C], xmm0
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 002059E8 cvtsi2ss xmm1, ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002059EC mulss xmm1, xmm3
    W32(c.eax + 0x144u, c.xmm[1].u[0]);  // 002059F0 movss [eax+0x144], xmm1
    c.ecx = R32(c.eax);  // 002059F8 mov ecx, [eax]
    LoadSS(c, 0, R32(c.ecx + 0x154u));  // 002059FA movss xmm0, dword ptr [ecx+0x154]
    c.xmm[1] = X86Xmm{};  // 00205A02 xorps xmm1, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00205A05 addss xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00205A09 mulss xmm0, xmm2
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00205A0D cvttss2si edx, xmm0
    W32(c.ecx + 0x150u, c.xmm[1].u[0]);  // 00205A11 movss [ecx+0x150], xmm1
    c.edx = c.edx & 0xFFFFu;  // 00205A19 and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00205A1F cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00205A23 mulss xmm0, xmm3
    W32(c.ecx + 0x154u, c.xmm[0].u[0]);  // 00205A27 movss [ecx+0x154], xmm0
    W32(c.ecx + 0x158u, c.xmm[1].u[0]);  // 00205A2F movss [ecx+0x158], xmm1
    LoadSS(c, 0, R32(c.eax + 0x104u));  // 00205A37 movss xmm0, dword ptr [eax+0x104]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00205A3F addss xmm0, xmm4
    Push(c, c.ecx);  // 00205A43 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00205A44 movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x100u));  // 00205A49 movss xmm0, dword ptr [eax+0x100]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 00205A51 addss xmm0, xmm5
    CallAt(c, 0x002053B0, 0x00205A5A);  // 00205A55 call 0x002053B0
    return Ret(c);  // 00205A5A ret
}

// Actor_GetRootAnimDelta (00205A60): the actor's DObj (+0x22C of the entity's first word) root animation delta
// (DObj_GetRootAnimDelta) (in: EAX)
void Actor_GetRootAnimDelta(X86Context& c) {
    c.ecx = R32(c.eax);  // 00205A60 mov ecx, [eax]
    c.eax = R32(c.ecx + 0x22Cu);  // 00205A62 mov eax, [ecx+0x22C]
    return Jump(c, 0x002D7E30);  // 00205A68 jmp 0x002D7E30
}

// G_ExpireBadPlaces (00205A70)
// the bad places (32 of 0x28 bytes from 0x0098a570: +4 expiry time, +8 kind byte, +9 team byte, +0xc the area)
// whose time has come: an area kind (1) is taken out of the path nodes (0x002d0db0), the kind cleared and the name
// (+4, a script string) released (0x0011d660); eax as the game's loop leaves it
void G_ExpireBadPlaces(X86Context& c) {
    Push(c, c.esi);  // 00205A70 push esi
    Push(c, c.edi);  // 00205A71 push edi
    c.esi = 0x98A579u;  // 00205A72 mov esi, 0x98A579
    c.edi = 0x20u;  // 00205A77 mov edi, 0x20
    // 00205A7C lea esp, [esp] (filler)
loc_00205A80:
    SetLow8(c.eax, uint32_t(R8(c.esi - 0x1u)));  // 00205A80 mov al, byte ptr [esi-0x01]
    if ((c.eax & 0xFF) == 0) goto loc_00205AC1;  // 00205A85 jz 0x00205AC1
    c.eax = R32(0x98540Cu);  // 00205A87 mov eax, [0x0098540C]
    if (int32_t(c.eax) < int32_t(R32(c.esi - 0x9u))) goto loc_00205AC1;  // 00205A8F jl 0x00205AC1
    if (int32_t(c.esi) < int32_t(0x98A579u)) goto loc_00205AC1;  // 00205A97 jl 0x00205AC1
    c.eax = uint32_t(R8(c.esi - 0x1u));  // 00205A99 movzx eax, byte ptr [esi-0x01]
    c.eax = c.eax - 1u;  // 00205A9D dec eax
    if (c.eax == 0) {  // 00205A9E jnz 0x00205AB5
        c.ecx = uint32_t(R8(c.esi));  // 00205AA0 movzx ecx, byte ptr [esi]
        c.eax = R32(0x95F4F4u);  // 00205AA3 mov eax, [0x0095F4F4]
        Push(c, 0xFFFFFFFFu);  // 00205AA8 push 0xFFFFFFFF
        Push(c, c.ecx);  // 00205AAA push ecx
        c.edx = c.esi + 0x3u;  // 00205AAB lea edx, [esi+0x03]
        Push(c, c.edx);  // 00205AAE push edx
        Push(c, c.eax);  // 00205AAF push eax
        CallAt(c, 0x002D0DB0, 0x00205AB5);  // 00205AB0 call 0x002D0DB0
    }
    c.ecx = c.esi - 0x5u;  // 00205AB5 lea ecx, [esi-0x05]
    W8(c.esi - 0x1u, uint8_t(0x0u));  // 00205AB8 mov byte ptr [esi-0x01], 0x00
    CallAt(c, 0x0011D660, 0x00205AC1);  // 00205ABC call 0x0011D660
loc_00205AC1:
    c.esi = c.esi + 0x28u;  // 00205AC1 add esi, 0x28
    c.edi = c.edi - 1u;  // 00205AC4 dec edi
    if (c.edi != 0) goto loc_00205A80;  // 00205AC5 jnz 0x00205A80
    c.edi = Pop(c);  // 00205AC7 pop edi
    c.esi = Pop(c);  // 00205AC8 pop esi
    return Ret(c);  // 00205AC9 ret
}

// BadPlace_Delete (00205AD0)
// BadPlace_Delete (ebx name): the bad place of that name (0x1fb4e0) freed
void BadPlace_Delete(X86Context& c) {
    CallAt(c, 0x001FB4E0, 0x00205AD5);  // 00205AD0 call 0x001FB4E0
    if (int32_t(c.eax) >= 0) {  // 00205AD7 jl 0x00205B1A
        Push(c, c.esi);  // 00205AD9 push esi
        c.esi = c.eax + c.eax * 4;  // 00205ADA lea esi, [eax+eax*4]
        c.esi = c.esi << 3u;  // 00205ADD shl esi, 0x03
        c.eax = uint32_t(R8(c.esi + 0x98A578u));  // 00205AE0 movzx eax, byte ptr [esi+0x98A578]
        c.eax = c.eax - 1u;  // 00205AE7 dec eax
        if (c.eax == 0) {  // 00205AE8 jnz 0x00205B07
            c.eax = uint32_t(R8(c.esi + 0x98A579u));  // 00205AEA movzx eax, byte ptr [esi+0x98A579]
            c.edx = R32(0x95F4F4u);  // 00205AF1 mov edx, [0x0095F4F4]
            Push(c, 0xFFFFFFFFu);  // 00205AF7 push 0xFFFFFFFF
            Push(c, c.eax);  // 00205AF9 push eax
            c.ecx = c.esi + 0x98A57Cu;  // 00205AFA lea ecx, [esi+0x98A57C]
            Push(c, c.ecx);  // 00205B00 push ecx
            Push(c, c.edx);  // 00205B01 push edx
            CallAt(c, 0x002D0DB0, 0x00205B07);  // 00205B02 call 0x002D0DB0
        }
        W8(c.esi + 0x98A578u, uint8_t(0x0u));  // 00205B07 mov byte ptr [esi+0x98A578], 0x00
        c.ecx = c.esi + 0x98A574u;  // 00205B0E lea ecx, [esi+0x98A574]
        c.esi = Pop(c);  // 00205B14 pop esi
        return Jump(c, 0x0011D660);  // 00205B15 jmp 0x0011D660
    }
    return Ret(c);  // 00205B1A ret
}

// Actor_AdvanceAnimTime (00205BC0): the actor's DObj animation tree advanced by the frame time (level time 0x8DDA9C
// in ms times 0.001) (in: EAX)
void Actor_AdvanceAnimTime(X86Context& c) {
    c.eax = R32(c.eax);  // 00205BC0 mov eax, [eax]
    c.eax = R32(c.eax + 0x22Cu);  // 00205BC2 mov eax, [eax+0x22C]
    if (c.eax != 0) {  // 00205BCA jz 0x00205BF1
        c.xmm[0].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 00205BCC cvtsi2ss xmm0, [0x008DDA9C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 00205BD4 mulss xmm0, [0x0083EB4C]
        Push(c, c.esi);  // 00205BDC push esi
        Push(c, 0x0u);  // 00205BDD push 0x00
        Push(c, c.ecx);  // 00205BDF push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00205BE0 movss [esp], xmm0
        Push(c, c.eax);  // 00205BE5 push eax
        c.esi = 0u;  // 00205BE6 xor esi, esi
        CallAt(c, 0x002D7F20, 0x00205BED);  // 00205BE8 call 0x002D7F20
        c.esp = c.esp + 0xCu;  // 00205BED add esp, 0x0C
        c.esi = Pop(c);  // 00205BF0 pop esi
    }
    return Ret(c);  // 00205BF1 ret
}

// Actor_ReleaseTurret (00205C00): the actor leaves its turret: script notifies, the turret entity unlinked and linked
// back at its tag offset
void Actor_ReleaseTurret(X86Context& c) {
    Push(c, c.ebp);  // 00205C00 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00205C01 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 00205C05 push esi
    Push(c, c.edi);  // 00205C06 push edi
    c.edi = R32(c.ebp + 0x136Cu);  // 00205C07 mov edi, [ebp+0x136C]
    W8(c.edi + 0x297u, uint8_t(0x0u));  // 00205C0D mov byte ptr [edi+0x297], 0x00
    W32(c.edi + 0x1A0u, 0x0u);  // 00205C14 mov dword ptr [edi+0x1A0], 0x00
    c.eax = R32(0x97A864u);  // 00205C1E mov eax, [0x0097A864]
    Push(c, c.eax);  // 00205C23 push eax
    c.esi = c.edi;  // 00205C24 mov esi, edi
    CallAt(c, 0x002B75C0, 0x00205C2B);  // 00205C26 call 0x002B75C0
    c.ecx = R32(0x97A864u);  // 00205C2B mov ecx, [0x0097A864]
    c.esi = R32(c.ebp);  // 00205C31 mov esi, [ebp]
    Push(c, c.ecx);  // 00205C34 push ecx
    CallAt(c, 0x002B75C0, 0x00205C3A);  // 00205C35 call 0x002B75C0
    c.ebp = R32(c.ebp);  // 00205C3A mov ebp, [ebp]
    c.eax = R32(c.ebp + 0x3CCu);  // 00205C3D mov eax, [ebp+0x3CC]
    if (c.eax == 0) goto loc_00205CA0;  // 00205C45 jz 0x00205CA0
    if (R32(c.eax) != c.edi) goto loc_00205CA0;  // 00205C49 jnz 0x00205CA0
    c.esi = R32(c.edi + 0x3CCu);  // 00205C4B mov esi, [edi+0x3CC]
    if (c.esi == 0) {  // 00205C53 jnz 0x00205C6A
        c.eax = c.ebp;  // 00205C55 mov eax, ebp
        CallAt(c, 0x002B7900, 0x00205C5C);  // 00205C57 call 0x002B7900
        c.edi = R32(c.edi + 0x24Cu);  // 00205C5C mov edi, [edi+0x24C]
        W8(c.edi + 0x3u, uint8_t(uint32_t(R8(c.edi + 0x3u)) & 0xFDu));  // 00205C62 and byte ptr [edi+0x03], 0xFD
        c.edi = Pop(c);  // 00205C66 pop edi
        c.esi = Pop(c);  // 00205C67 pop esi
        c.ebp = Pop(c);  // 00205C68 pop ebp
        return Ret(c);  // 00205C69 ret
    }
    c.eax = R32(c.esi + 0x8u);  // 00205C6A mov eax, [esi+0x08]
    if (c.eax != 0) {  // 00205C6F jz 0x00205C7C
        Push(c, c.eax);  // 00205C71 push eax
        CallAt(c, 0x002F6320, 0x00205C77);  // 00205C72 call 0x002F6320
        c.esp = c.esp + 0x4u;  // 00205C77 add esp, 0x04
        goto loc_00205C81;  // 00205C7A jmp 0x00205C81
    }
    c.eax = 0x82DFEBu;  // 00205C7C mov eax, 0x82DFEB
loc_00205C81:
    c.esi = R32(c.esi);  // 00205C81 mov esi, [esi]
    Push(c, 0x0u);  // 00205C83 push 0x00
    Push(c, c.eax);  // 00205C85 push eax
    Push(c, c.ebp);  // 00205C86 push ebp
    c.eax = c.esi;  // 00205C87 mov eax, esi
    CallAt(c, 0x002DF740, 0x00205C8E);  // 00205C89 call 0x002DF740
    c.esp = c.esp + 0xCu;  // 00205C8E add esp, 0x0C
    if (c.eax == 0) goto loc_00205CA0;  // 00205C93 jz 0x00205CA0
    Push(c, 0x0u);  // 00205C95 push 0x00
    Push(c, c.ebp);  // 00205C97 push ebp
    CallAt(c, 0x002E3F10, 0x00205C9D);  // 00205C98 call 0x002E3F10
    c.esp = c.esp + 0x8u;  // 00205C9D add esp, 0x08
loc_00205CA0:
    c.edi = R32(c.edi + 0x24Cu);  // 00205CA0 mov edi, [edi+0x24C]
    W8(c.edi + 0x3u, uint8_t(uint32_t(R8(c.edi + 0x3u)) & 0xFDu));  // 00205CA6 and byte ptr [edi+0x03], 0xFD
    c.edi = Pop(c);  // 00205CAA pop edi
    c.esi = Pop(c);  // 00205CAB pop esi
    c.ebp = Pop(c);  // 00205CAC pop ebp
    return Ret(c);  // 00205CAD ret
}

// BadPlace_AddFromArgs (00205D80): a bad place made (BadPlace_Alloc) with its kind and team from the arguments and
// seven words copied in from esi; linked into the world tree (0x2D0DB0) when the kind is 1; then on to
// BadPlace_ClearCrossingPaths (in: EBX)
void BadPlace_AddFromArgs(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00205D80 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xCu)));  // 00205D81 mov bl, byte ptr [esp+0x0C]
    CallAt(c, 0x00205B20, 0x00205D8A);  // 00205D85 call 0x00205B20
    if (c.eax != 0) {  // 00205D8C jz 0x00205DCD
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 00205D8E mov cl, byte ptr [esp+0x08]
        Push(c, c.esi);  // 00205D92 push esi
        c.esi = R32(c.esp + 0x14u);  // 00205D93 mov esi, [esp+0x14]
        Push(c, c.edi);  // 00205D97 push edi
        W8(c.eax + 0x9u, uint8_t((c.ecx & 0xFF)));  // 00205D98 mov byte ptr [eax+0x09], cl
        c.edx = c.eax + 0xCu;  // 00205D9B lea edx, [eax+0x0C]
        W8(c.eax + 0x8u, uint8_t((c.ebx & 0xFF)));  // 00205D9E mov byte ptr [eax+0x08], bl
        c.ecx = 0x7u;  // 00205DA1 mov ecx, 0x07
        c.edi = c.edx;  // 00205DA6 mov edi, edx
        c.eax = (c.ebx & 0xFF);  // 00205DA8 movzx eax, bl
        c.eax = c.eax - 1u;  // 00205DAB dec eax
        ua = c.eax;
        x86_rep_movs(c, kernel::g_base, 4);  // 00205DAC rep movsd
        c.edi = Pop(c);  // 00205DAE pop edi
        c.esi = Pop(c);  // 00205DAF pop esi
        if (ua == 0) {  // 00205DB0 jnz 0x00205DC7
            c.eax = uint32_t(R8(c.esp + 0x8u));  // 00205DB2 movzx eax, byte ptr [esp+0x08]
            c.ecx = R32(0x95F4F4u);  // 00205DB7 mov ecx, [0x0095F4F4]
            Push(c, 0x1u);  // 00205DBD push 0x01
            Push(c, c.eax);  // 00205DBF push eax
            Push(c, c.edx);  // 00205DC0 push edx
            Push(c, c.ecx);  // 00205DC1 push ecx
            CallAt(c, 0x002D0DB0, 0x00205DC7);  // 00205DC2 call 0x002D0DB0
        }
        c.ebx = Pop(c);  // 00205DC7 pop ebx
        return Jump(c, 0x00201E00);  // 00205DC8 jmp 0x00201E00
    }
    c.ebx = Pop(c);  // 00205DCD pop ebx
    return Ret(c);  // 00205DCE ret
}

// Actor_UpdateAnimScript (00205DD0): the actor's anim script run for the frame through its state's function; state
// transitions merged, anims advanced (in: ESI)
void Actor_UpdateAnimScript(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x27Cu);  // 00205DD0 mov eax, [esi+0x27C]
    ua = R32(c.esi + 0x278u); ub = c.eax;
    Push(c, c.ebx);  // 00205DDC push ebx
    Push(c, c.edi);  // 00205DDD push edi
    if (ua == ub) goto loc_00205DFB;  // 00205DDE jz 0x00205DFB
    ua = c.eax; ub = 0x1u;
    W32(c.esi + 0x278u, c.eax);  // 00205DE3 mov [esi+0x278], eax
    if (ua != ub) goto loc_00205DFB;  // 00205DE9 jnz 0x00205DFB
    c.eax = c.esi;  // 00205DEB mov eax, esi
    CallAt(c, 0x001FBC50, 0x00205DF2);  // 00205DED call 0x001FBC50
    c.eax = R32(c.esi);  // 00205DF2 mov eax, [esi]
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFFFFFFF3u);  // 00205DF4 and dword ptr [eax+0x2A4], 0xFFFFFFF3
loc_00205DFB:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x285u)));  // 00205DFB mov al, byte ptr [esi+0x285]
    W8(c.esi + 0x284u, uint8_t((c.eax & 0xFF)));  // 00205E01 mov byte ptr [esi+0x284], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x26Cu)));  // 00205E07 mov al, byte ptr [esi+0x26C]
    c.ebx = 0u;  // 00205E0D xor ebx, ebx
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) {  // 00205E11 jnz 0x00205E25
        c.ecx = R32(c.esi + 0x250u);  // 00205E13 mov ecx, [esi+0x250]
        if (c.ecx == R32(c.esi + 0x254u)) goto loc_00205EC9;  // 00205E1F jz 0x00205EC9
    }
    c.eax = R32(c.esi);  // 00205E25 mov eax, [esi]
    W8(c.esi + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 00205E27 mov byte ptr [esi+0x26C], bl
    W32(c.esi + 0x140u, c.ebx);  // 00205E2D mov [esi+0x140], ebx
    W32(c.esi + 0x1324u, c.ebx);  // 00205E33 mov [esi+0x1324], ebx
    W32(c.esi + 0x280u, c.ebx);  // 00205E39 mov [esi+0x280], ebx
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFFFEFFFFu);  // 00205E3F and dword ptr [eax+0x2A4], 0xFFFEFFFF
    c.edx = R32(c.esi + 0xBCu);  // 00205E49 mov edx, [esi+0xBC]
    if (R32(c.esi + c.edx * 4 + 0xA4u) == 0x9u) {  // 00205E57 jnz 0x00205E8B
        c.eax = R32(c.esi + 0xA0u);  // 00205E59 mov eax, [esi+0xA0]
        W32(c.esi + c.eax * 8 + 0x38u, 0x3u);  // 00205E5F mov dword ptr [esi+eax*8+0x38], 0x03
        c.ecx = R32(c.esi + 0xA0u);  // 00205E67 mov ecx, [esi+0xA0]
        W32(c.esi + c.ecx * 8 + 0x3Cu, c.ebx);  // 00205E6D mov [esi+ecx*8+0x3C], ebx
        c.ecx = R32(c.esi + 0xA0u);  // 00205E71 mov ecx, [esi+0xA0]
        c.ecx = c.ecx + 1u;  // 00205E77 inc ecx
        c.eax = c.esi;  // 00205E78 mov eax, esi
        W32(c.esi + 0xA0u, c.ecx);  // 00205E7A mov [esi+0xA0], ecx
        CallAt(c, 0x001FD860, 0x00205E85);  // 00205E80 call 0x001FD860
        W32(c.esi + 0xBCu, R32(c.esi + 0xBCu) - 1u);  // 00205E85 dec [esi+0xBC]
    }
    c.edi = c.esi;  // 00205E8B mov edi, esi
    CallAt(c, 0x00202C40, 0x00205E92);  // 00205E8D call 0x00202C40
    c.eax = R32(c.esi + 0x254u);  // 00205E92 mov eax, [esi+0x254]
    W32(c.esi + 0x250u, c.eax);  // 00205E98 mov [esi+0x250], eax
    if (R32(c.eax + 0x8u) != c.ebx) {  // 00205EA1 jz 0x00205EC2
        c.edx = R32(c.esi);  // 00205EA3 mov edx, [esi]
        Push(c, c.ecx);  // 00205EA5 push ecx
        c.ecx = R32(c.edx + 0x224u);  // 00205EA6 mov ecx, [edx+0x224]
        c.eax = c.esp;  // 00205EAC mov eax, esp
        W32(c.eax, c.ecx);  // 00205EAE mov [eax], ecx
        c.edx = R32(c.esi + 0x254u);  // 00205EB0 mov edx, [esi+0x254]
        CallAt(c, R32(c.edx + 0x8u), 0x00205EB9);  // 00205EB6 call [edx+0x08]
        c.esp = c.esp + 0x4u;  // 00205EB9 add esp, 0x04
        W32(c.esi + 0x24Cu, c.eax);  // 00205EBC mov [esi+0x24C], eax
    }
    c.edi = R32(c.esi);  // 00205EC2 mov edi, [esi]
    CallAt(c, 0x0025B4D0, 0x00205EC9);  // 00205EC4 call 0x0025B4D0
loc_00205EC9:
    c.eax = R32(c.esi + 0x254u);  // 00205EC9 mov eax, [esi+0x254]
    c.ecx = R32(c.esi + 0x27Cu);  // 00205ECF mov ecx, [esi+0x27C]
    c.edi = Pop(c);  // 00205ED5 pop edi
    W32(c.esi + 0x254u, c.ebx);  // 00205ED6 mov [esi+0x254], ebx
    W32(c.esi + 0x27Cu, c.ebx);  // 00205EDC mov [esi+0x27C], ebx
    W32(c.esi + 0x270u, c.eax);  // 00205EE2 mov [esi+0x270], eax
    W32(c.esi + 0x274u, c.ecx);  // 00205EE8 mov [esi+0x274], ecx
    c.ebx = Pop(c);  // 00205EEE pop ebx
    return Ret(c);  // 00205EEF ret
}

// Actor_LeaveTurret (00205EF0)
// Actor_LeaveTurret (esi actor): the turret (+0x136c) released (0x205c00) when the actor is its user, the pointer
// cleared
void Actor_LeaveTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x136Cu);  // 00205EF0 mov eax, [esi+0x136C]
    if (c.eax == 0) goto loc_00205F34;  // 00205EF8 jz 0x00205F34
    c.ecx = R32(c.eax + 0x1A0u);  // 00205EFA mov ecx, [eax+0x1A0]
    c.eax = c.ecx;  // 00205F00 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00205F02 and eax, 0xFFF
    c.edx = 0u;  // 00205F07 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00205F27;  // 00205F0E jnl 0x00205F27
    Push(c, c.ebx);  // 00205F10 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 00205F11 mov ebx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00205F18 shr ecx, 0x0C
    ua = c.ecx; ub = c.ebx;
    c.ebx = Pop(c);  // 00205F1D pop ebx
    if (ua != ub) goto loc_00205F27;  // 00205F1E jnz 0x00205F27
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00205F20 mov edx, [eax*8+0x97A968]
loc_00205F27:
    if (c.edx != R32(c.esi)) goto loc_00205F34;  // 00205F29 jnz 0x00205F34
    Push(c, c.esi);  // 00205F2B push esi
    CallAt(c, 0x00205C00, 0x00205F31);  // 00205F2C call 0x00205C00
    c.esp = c.esp + 0x4u;  // 00205F31 add esp, 0x04
loc_00205F34:
    W32(c.esi + 0x136Cu, 0x0u);  // 00205F34 mov dword ptr [esi+0x136C], 0x00
    return Ret(c);  // 00205F3E ret
}

// Actor_Turret_Pain (00205F40): pain while on a turret: the actor leaves it when it is using one (in: EDX, ECX)
void Actor_Turret_Pain(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x14u;  // 00205F40 sub esp, 0x14
    Push(c, c.ebp);  // 00205F43 push ebp
    Push(c, c.esi);  // 00205F44 push esi
    c.ebp = c.edx;  // 00205F45 mov ebp, edx
    Push(c, c.edi);  // 00205F47 push edi
    c.edi = R32(c.ebp + 0x244u);  // 00205F48 mov edi, [ebp+0x244]
    ua = c.edi;
    c.esi = c.ecx;  // 00205F50 mov esi, ecx
    if (ua == 0) goto loc_00205FC5;  // 00205F52 jz 0x00205FC5
    Push(c, c.ebx);  // 00205F54 push ebx
    c.ebx = R32(c.esi + 0x4u);  // 00205F55 mov ebx, [esi+0x04]
    if (R32(c.ebx + 0x30u) == 0x1u) goto loc_00205FC4;  // 00205F5C jz 0x00205FC4
    CallAt(c, 0x001FE0C0, 0x00205F63);  // 00205F5E call 0x001FE0C0
    if (c.eax == 0) goto loc_00205FC4;  // 00205F65 jz 0x00205FC4
    c.ecx = R32(c.edi + 0x4u);  // 00205F67 mov ecx, [edi+0x04]
    c.eax = 0u;  // 00205F6A xor eax, eax
    W32(c.esp + 0x10u, c.eax);  // 00205F6C mov [esp+0x10], eax
    W32(c.esp + 0x1Cu, c.eax);  // 00205F70 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.eax);  // 00205F74 mov [esp+0x20], eax
    c.eax = R32(c.ebx + 0x4u);  // 00205F78 mov eax, [ebx+0x04]
    W32(c.esp + 0x14u, 0x2u);  // 00205F7B mov dword ptr [esp+0x14], 0x02
    W32(c.esp + 0x18u, 0x1u);  // 00205F83 mov dword ptr [esp+0x18], 0x01
    if (c.ecx != R32(c.esp + c.eax * 4 + 0x10u)) goto loc_00205FC4;  // 00205F8F jnz 0x00205FC4
    c.edx = R32(c.esi + 0x136Cu);  // 00205F91 mov edx, [esi+0x136C]
    c.ecx = R32(c.edx + 0x24Cu);  // 00205F97 mov ecx, [edx+0x24C]
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x2u)));  // 00205F9D mov ax, word ptr [ecx+0x02]
    if (((c.eax & 0xFF) & 0x10u) != 0) {  // 00205FA3 jz 0x00205FB4
        CallAt(c, 0x00205EF0, 0x00205FAA);  // 00205FA5 call 0x00205EF0
        c.ebx = Pop(c);  // 00205FAA pop ebx
        c.edi = Pop(c);  // 00205FAB pop edi
        c.esi = Pop(c);  // 00205FAC pop esi
        c.ebp = Pop(c);  // 00205FAD pop ebp
        c.esp = c.esp + 0x14u;  // 00205FAE add esp, 0x14
        return Ret(c, 0x14);  // 00205FB1 ret 0x14
    }
    c.eax = c.eax | 0x10u;  // 00205FB4 or eax, 0x10
    W16(c.ecx + 0x2u, uint16_t((c.eax & 0xFFFF)));  // 00205FB7 mov word ptr [ecx+0x02], ax
    c.eax = R32(c.ebp + 0x244u);  // 00205FBB mov eax, [ebp+0x244]
    W32(c.ecx + 0x4Cu, c.eax);  // 00205FC1 mov [ecx+0x4C], eax
loc_00205FC4:
    c.ebx = Pop(c);  // 00205FC4 pop ebx
loc_00205FC5:
    c.edi = Pop(c);  // 00205FC5 pop edi
    c.esi = Pop(c);  // 00205FC6 pop esi
    c.ebp = Pop(c);  // 00205FC7 pop ebp
    c.esp = c.esp + 0x14u;  // 00205FC8 add esp, 0x14
    return Ret(c, 0x14);  // 00205FCB ret 0x14
}

// Actor_Turret_Finish (00205FD0)
// Actor_Turret_Finish (ecx actor): the turret released when the actor is its user
void Actor_Turret_Finish(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x136Cu);  // 00205FD0 mov eax, [ecx+0x136C]
    if (c.eax == 0) goto loc_00206014;  // 00205FD8 jz 0x00206014
    c.edx = R32(c.eax + 0x1A0u);  // 00205FDA mov edx, [eax+0x1A0]
    c.eax = c.edx;  // 00205FE0 mov eax, edx
    Push(c, c.esi);  // 00205FE2 push esi
    c.eax = c.eax & 0xFFFu;  // 00205FE3 and eax, 0xFFF
    c.esi = 0u;  // 00205FE8 xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00206008;  // 00205FEF jnl 0x00206008
    Push(c, c.edi);  // 00205FF1 push edi
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 00205FF2 mov edi, [eax*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 00205FF9 shr edx, 0x0C
    ua = c.edx; ub = c.edi;
    c.edi = Pop(c);  // 00205FFE pop edi
    if (ua != ub) goto loc_00206008;  // 00205FFF jnz 0x00206008
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00206001 mov esi, [eax*8+0x97A968]
loc_00206008:
    ua = c.esi; ub = R32(c.ecx);
    c.esi = Pop(c);  // 0020600A pop esi
    if (ua != ub) goto loc_00206014;  // 0020600B jnz 0x00206014
    Push(c, c.ecx);  // 0020600D push ecx
    CallAt(c, 0x00205C00, 0x00206013);  // 0020600E call 0x00205C00
    c.ecx = Pop(c);  // 00206013 pop ecx
loc_00206014:
    return Ret(c);  // 00206014 ret
}

// BadPlace_AddRecord (00206020): a type-1 bad place made (BadPlace_Alloc) from the seven words at edx and the team
// argument, linked into the world tree (0x2D0DB0) and crossing paths cleared (in: EBX, EDX)
void BadPlace_AddRecord(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 00206020 sub esp, 0x1C
    Push(c, c.ebx);  // 00206023 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x28u)));  // 00206024 mov bl, byte ptr [esp+0x28]
    Push(c, c.esi);  // 00206028 push esi
    Push(c, c.edi);  // 00206029 push edi
    c.esi = c.edx;  // 0020602A mov esi, edx
    c.ecx = 0x7u;  // 0020602C mov ecx, 0x07
    c.edi = c.esp + 0xCu;  // 00206031 lea edi, [esp+0x0C]
    x86_rep_movs(c, kernel::g_base, 4);  // 00206035 rep movsd
    c.ecx = R32(c.esp + 0x2Cu);  // 00206037 mov ecx, [esp+0x2C]
    CallAt(c, 0x00205B20, 0x00206040);  // 0020603B call 0x00205B20
    if (c.eax != 0) {  // 00206042 jz 0x00206073
        c.edx = R32(0x95F4F4u);  // 00206044 mov edx, [0x0095F4F4]
        W8(c.eax + 0x9u, uint8_t((c.ebx & 0xFF)));  // 0020604A mov byte ptr [eax+0x09], bl
        W8(c.eax + 0x8u, uint8_t(0x1u));  // 0020604D mov byte ptr [eax+0x08], 0x01
        c.eax = c.eax + 0xCu;  // 00206051 add eax, 0x0C
        c.edi = c.eax;  // 00206054 mov edi, eax
        c.ecx = 0x7u;  // 00206056 mov ecx, 0x07
        c.esi = c.esp + 0xCu;  // 0020605B lea esi, [esp+0x0C]
        x86_rep_movs(c, kernel::g_base, 4);  // 0020605F rep movsd
        Push(c, 0x1u);  // 00206061 push 0x01
        c.ecx = (c.ebx & 0xFF);  // 00206063 movzx ecx, bl
        Push(c, c.ecx);  // 00206066 push ecx
        Push(c, c.eax);  // 00206067 push eax
        Push(c, c.edx);  // 00206068 push edx
        CallAt(c, 0x002D0DB0, 0x0020606E);  // 00206069 call 0x002D0DB0
        CallAt(c, 0x00201E00, 0x00206073);  // 0020606E call 0x00201E00
    }
    c.edi = Pop(c);  // 00206073 pop edi
    c.esi = Pop(c);  // 00206074 pop esi
    c.ebx = Pop(c);  // 00206075 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00206076 add esp, 0x1C
    return Ret(c);  // 00206079 ret
}

// Actor_GetMuzzleInfo (00206080): the actor's weapon muzzle tag ("tag_flash") looked up in its DObj and its world
// matrix read (in: EDI)
void Actor_GetMuzzleInfo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x1CCu);  // 00206080 mov eax, [edi+0x1CC]
    c.ecx = R32(0x98540Cu);  // 00206086 mov ecx, [0x0098540C]
    c.esp = c.esp - 0x40u;  // 0020608C sub esp, 0x40
    ua = c.eax; ub = c.ecx;
    Push(c, c.ebx);  // 00206091 push ebx
    Push(c, c.ebp);  // 00206092 push ebp
    c.ebp = R32(c.esp + 0x4Cu);  // 00206093 mov ebp, [esp+0x4C]
    if (ua != ub) {  // 00206097 jz 0x00206156
        if ((uint32_t(R8(0x98EBACu)) & 0x1u) == 0) {  // 002060A4 jnz 0x002060C2
            c.eax = R32(0x98EBACu);  // 002060A6 mov eax, [0x0098EBAC]
            c.eax = c.eax | 0x1u;  // 002060AB or eax, 0x01
            c.edx = 0x8389C0u;  // 002060AE mov edx, 0x8389C0
            W32(0x98EBACu, c.eax);  // 002060B3 mov [0x0098EBAC], eax
            CallAt(c, 0x00292FE0, 0x002060BD);  // 002060B8 call 0x00292FE0
            W32(0x98EBA8u, c.eax);  // 002060BD mov [0x0098EBA8], eax
        }
        c.ebx = R32(c.edi);  // 002060C2 mov ebx, [edi]
        c.eax = R32(c.ebx + 0x22Cu);  // 002060C4 mov eax, [ebx+0x22C]
        if (c.eax == 0) goto loc_002061A0;  // 002060CC jz 0x002061A0
        Push(c, c.esi);  // 002060D2 push esi
        c.esi = R32(0x98EBA8u);  // 002060D3 mov esi, [0x0098EBA8]
        CallAt(c, 0x0023AEA0, 0x002060DE);  // 002060D9 call 0x0023AEA0
        ua = c.eax;
        c.esi = Pop(c);  // 002060E0 pop esi
        if (int32_t(ua) < 0) goto loc_002061A0;  // 002060E1 jl 0x002061A0
        c.ecx = c.esp + 0x8u;  // 002060E7 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 002060EB push ecx
        Push(c, c.eax);  // 002060EC push eax
        Push(c, c.ebx);  // 002060ED push ebx
        CallAt(c, 0x002E3780, 0x002060F3);  // 002060EE call 0x002E3780
        c.edx = R32(0x98540Cu);  // 002060F3 mov edx, [0x0098540C]
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 002060F9 movss xmm0, dword ptr [esp+0x44]
        W32(c.edi + 0x1D0u, c.xmm[0].u[0]);  // 002060FF movss [edi+0x1D0], xmm0
        LoadSS(c, 0, R32(c.esp + 0x48u));  // 00206107 movss xmm0, dword ptr [esp+0x48]
        W32(c.edi + 0x1D4u, c.xmm[0].u[0]);  // 0020610D movss [edi+0x1D4], xmm0
        LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00206115 movss xmm0, dword ptr [esp+0x4C]
        W32(c.edi + 0x1D8u, c.xmm[0].u[0]);  // 0020611B movss [edi+0x1D8], xmm0
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 00206123 movss xmm0, dword ptr [esp+0x14]
        W32(c.edi + 0x1DCu, c.xmm[0].u[0]);  // 00206129 movss [edi+0x1DC], xmm0
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 00206131 movss xmm0, dword ptr [esp+0x18]
        W32(c.edi + 0x1E0u, c.xmm[0].u[0]);  // 00206137 movss [edi+0x1E0], xmm0
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0020613F movss xmm0, dword ptr [esp+0x1C]
        c.esp = c.esp + 0xCu;  // 00206145 add esp, 0x0C
        W32(c.edi + 0x1CCu, c.edx);  // 00206148 mov [edi+0x1CC], edx
        W32(c.edi + 0x1E4u, c.xmm[0].u[0]);  // 0020614E movss [edi+0x1E4], xmm0
    }
    c.eax = R32(c.edi + 0x1D0u);  // 00206156 mov eax, [edi+0x1D0]
    W32(c.ebp, c.eax);  // 0020615C mov [ebp], eax
    c.ecx = R32(c.edi + 0x1D4u);  // 0020615F mov ecx, [edi+0x1D4]
    c.eax = R32(c.esp + 0x50u);  // 00206165 mov eax, [esp+0x50]
    ua = c.eax;
    W32(c.ebp + 0x4u, c.ecx);  // 0020616B mov [ebp+0x04], ecx
    c.edx = R32(c.edi + 0x1D8u);  // 0020616E mov edx, [edi+0x1D8]
    W32(c.ebp + 0x8u, c.edx);  // 00206174 mov [ebp+0x08], edx
    if (ua != 0) {  // 00206177 jz 0x00206193
        c.ecx = R32(c.edi + 0x1DCu);  // 00206179 mov ecx, [edi+0x1DC]
        W32(c.eax, c.ecx);  // 0020617F mov [eax], ecx
        c.edx = R32(c.edi + 0x1E0u);  // 00206181 mov edx, [edi+0x1E0]
        W32(c.eax + 0x4u, c.edx);  // 00206187 mov [eax+0x04], edx
        c.ecx = R32(c.edi + 0x1E4u);  // 0020618A mov ecx, [edi+0x1E4]
        W32(c.eax + 0x8u, c.ecx);  // 00206190 mov [eax+0x08], ecx
    }
    c.ebp = Pop(c);  // 00206193 pop ebp
    c.eax = 0x1u;  // 00206194 mov eax, 0x01
    c.ebx = Pop(c);  // 00206199 pop ebx
    c.esp = c.esp + 0x40u;  // 0020619A add esp, 0x40
    return Ret(c, 0x8);  // 0020619D ret 0x08
loc_002061A0:
    c.ebp = Pop(c);  // 002061A0 pop ebp
    c.eax = 0u;  // 002061A1 xor eax, eax
    c.ebx = Pop(c);  // 002061A3 pop ebx
    c.esp = c.esp + 0x40u;  // 002061A4 add esp, 0x40
    return Ret(c, 0x8);  // 002061A7 ret 0x08
}

// Actor_RefreshEyeOrigin (002061B0): the actor's eye tag world position and its 2D look direction, refreshed once a
// frame (in: EDI)
void Actor_RefreshEyeOrigin(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x98540Cu);  // 002061B0 mov eax, [0x0098540C]
    c.ecx = R32(c.edi + 0x1B0u);  // 002061B5 mov ecx, [edi+0x1B0]
    c.esp = c.esp - 0x40u;  // 002061BB sub esp, 0x40
    if (c.ecx == c.eax) goto loc_002062F9;  // 002061C0 jz 0x002062F9
    Push(c, c.ebx);  // 002061C6 push ebx
    c.ebx = R32(c.edi);  // 002061C7 mov ebx, [edi]
    W32(c.edi + 0x1B0u, c.eax);  // 002061C9 mov [edi+0x1B0], eax
    c.eax = R32(c.ebx + 0x22Cu);  // 002061CF mov eax, [ebx+0x22C]
    ua = c.eax;
    c.ecx = 0x1u;  // 002061D7 mov ecx, 0x01
    if (ua == 0) goto loc_002061EA;  // 002061DC jz 0x002061EA
    if ((uint32_t(R8(c.eax + 0x9Cu)) & (c.ecx & 0xFF)) != 0) goto loc_002061EA;  // 002061E4 jnz 0x002061EA
    SetLow8(c.eax, (c.ecx & 0xFF));  // 002061E6 mov al, cl
    goto loc_002061EC;  // 002061E8 jmp 0x002061EC
loc_002061EA:
    SetLow8(c.eax, 0u);  // 002061EA xor al, al
loc_002061EC:
    Push(c, c.esi);  // 002061EC push esi
    c.esi = (c.eax & 0xFF);  // 002061ED movzx esi, al
    if ((uint32_t(R8(0x98EBB4u)) & (c.ecx & 0xFF)) == 0) {  // 002061F6 jnz 0x00206213
        c.eax = R32(0x98EBB4u);  // 002061F8 mov eax, [0x0098EBB4]
        c.eax = c.eax | c.ecx;  // 002061FD or eax, ecx
        c.edx = 0x83D3E8u;  // 002061FF mov edx, 0x83D3E8
        W32(0x98EBB4u, c.eax);  // 00206204 mov [0x0098EBB4], eax
        CallAt(c, 0x00292FE0, 0x0020620E);  // 00206209 call 0x00292FE0
        W32(0x98EBB0u, c.eax);  // 0020620E mov [0x0098EBB0], eax
    }
    if (c.esi == 0) goto loc_002062A1;  // 00206215 jz 0x002062A1
    c.eax = R32(c.ebx + 0x22Cu);  // 0020621B mov eax, [ebx+0x22C]
    if (c.eax == 0) goto loc_002062A1;  // 00206223 jz 0x002062A1
    c.esi = R32(0x98EBB0u);  // 00206225 mov esi, [0x0098EBB0]
    CallAt(c, 0x0023AEA0, 0x00206230);  // 0020622B call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_002062A1;  // 00206232 jl 0x002062A1
    c.ecx = c.esp + 0x8u;  // 00206234 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00206238 push ecx
    Push(c, c.eax);  // 00206239 push eax
    Push(c, c.ebx);  // 0020623A push ebx
    CallAt(c, 0x002E3780, 0x00206240);  // 0020623B call 0x002E3780
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00206240 movss xmm0, dword ptr [esp+0x44]
    W32(c.edi + 0x1B4u, c.xmm[0].u[0]);  // 00206246 movss [edi+0x1B4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0020624E movss xmm0, dword ptr [esp+0x48]
    W32(c.edi + 0x1B8u, c.xmm[0].u[0]);  // 00206254 movss [edi+0x1B8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0020625C movss xmm0, dword ptr [esp+0x4C]
    W32(c.edi + 0x1BCu, c.xmm[0].u[0]);  // 00206262 movss [edi+0x1BC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0020626A movss xmm0, dword ptr [esp+0x24]
    c.esi = c.edi + 0x1C0u;  // 00206270 lea esi, [edi+0x1C0]
    W32(c.esi, c.xmm[0].u[0]);  // 00206276 movss [esi], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0020627A movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0xCu;  // 00206280 add esp, 0x0C
    W32(c.edi + 0x1C4u, c.xmm[0].u[0]);  // 00206283 movss [edi+0x1C4], xmm0
    CallAt(c, 0x00297700, 0x00206290);  // 0020628B call 0x00297700
    c.xmm[0] = X86Xmm{};  // 00206290 xorps xmm0, xmm0
    c.esi = Pop(c);  // 00206293 pop esi
    W32(c.edi + 0x1C8u, c.xmm[0].u[0]);  // 00206294 movss [edi+0x1C8], xmm0
    c.ebx = Pop(c);  // 0020629C pop ebx
    c.esp = c.esp + 0x40u;  // 0020629D add esp, 0x40
    return Ret(c);  // 002062A0 ret
loc_002062A1:
    c.eax = R32(c.edi);  // 002062A1 mov eax, [edi]
    c.edx = R32(c.eax + 0x140u);  // 002062A3 mov edx, [eax+0x140]
    W32(c.edi + 0x1B4u, c.edx);  // 002062A9 mov [edi+0x1B4], edx
    c.ecx = R32(c.eax + 0x144u);  // 002062AF mov ecx, [eax+0x144]
    c.edx = R32(c.edi + 0x108u);  // 002062B5 mov edx, [edi+0x108]
    W32(c.edi + 0x1B8u, c.ecx);  // 002062BB mov [edi+0x1B8], ecx
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 002062C1 movss xmm0, dword ptr [eax+0x148]
    c.eax = R32(c.edi + 0x10Cu);  // 002062C9 mov eax, [edi+0x10C]
    c.ecx = R32(c.edi + 0x110u);  // 002062CF mov ecx, [edi+0x110]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x830C1Cu));  // 002062D5 addss xmm0, [0x00830C1C]
    c.esi = Pop(c);  // 002062DD pop esi
    W32(c.edi + 0x1BCu, c.xmm[0].u[0]);  // 002062DE movss [edi+0x1BC], xmm0
    W32(c.edi + 0x1C0u, c.edx);  // 002062E6 mov [edi+0x1C0], edx
    W32(c.edi + 0x1C4u, c.eax);  // 002062EC mov [edi+0x1C4], eax
    W32(c.edi + 0x1C8u, c.ecx);  // 002062F2 mov [edi+0x1C8], ecx
    c.ebx = Pop(c);  // 002062F8 pop ebx
loc_002062F9:
    c.esp = c.esp + 0x40u;  // 002062F9 add esp, 0x40
    return Ret(c);  // 002062FC ret
}

// Actor_ThinkLinked (00206300)
// Actor_ThinkLinked (entity): +0x328 the next level time; on into 0x2e6490 when the entity has its +0x3cc
void Actor_ThinkLinked(X86Context& c) {
    c.eax = R32(0x98540Cu);  // 00206300 mov eax, [0x0098540C]
    c.ecx = c.eax + 0x1u;  // 00206305 lea ecx, [eax+0x01]
    c.eax = R32(c.esp + 0x4u);  // 00206308 mov eax, [esp+0x04]
    W32(c.eax + 0x328u, c.ecx);  // 0020630C mov [eax+0x328], ecx
    c.ecx = R32(c.eax + 0x3CCu);  // 00206312 mov ecx, [eax+0x3CC]
    if (c.ecx != 0) {  // 0020631A jz 0x00206321
        return Jump(c, 0x002E6490);  // 0020631C jmp 0x002E6490
    }
    return Ret(c);  // 00206321 ret
}

// Actor_ForgetEntity (00206330): an entity (edi) dropped from the actor's turret (leaving it) and its +0x1310 slot
// (in: EAX, EDI)
void Actor_ForgetEntity(X86Context& c) {
    Push(c, c.esi);  // 00206330 push esi
    c.esi = c.eax;  // 00206331 mov esi, eax
    if (R32(c.esi + 0x136Cu) == c.edi) {  // 00206339 jnz 0x00206340
        CallAt(c, 0x00205EF0, 0x00206340);  // 0020633B call 0x00205EF0
    }
    if (R32(c.esi + 0x1310u) == c.edi) {  // 00206346 jnz 0x00206352
        W32(c.esi + 0x1310u, 0x0u);  // 00206348 mov dword ptr [esi+0x1310], 0x00
    }
    c.esi = Pop(c);  // 00206352 pop esi
    return Ret(c);  // 00206353 ret
}

// Actor_Free (00206360): an actor freed: its claims, path, anims, turret and sentient released and its slot cleared
// (in: EAX)
void Actor_Free(X86Context& c) {
    Push(c, c.ebx);  // 00206360 push ebx
    Push(c, c.esi);  // 00206361 push esi
    c.esi = c.eax;  // 00206362 mov esi, eax
    c.ebx = R32(c.esi);  // 00206364 mov ebx, [esi]
    Push(c, c.edi);  // 00206366 push edi
    CallAt(c, 0x00205EF0, 0x0020636C);  // 00206367 call 0x00205EF0
    c.edi = c.esi;  // 0020636C mov edi, esi
    CallAt(c, 0x00202C40, 0x00206373);  // 0020636E call 0x00202C40
    c.eax = R32(c.esi + 0x1310u);  // 00206373 mov eax, [esi+0x1310]
    c.edi = 0u;  // 00206379 xor edi, edi
    if (c.eax == c.edi) goto loc_002063A0;  // 0020637D jz 0x002063A0
    if (R32(c.eax + 0x378u) != c.ebx) goto loc_002063A0;  // 00206385 jnz 0x002063A0
    if ((uint32_t(R8(c.eax + 0xD4u)) & 0x1u) == 0) goto loc_002063A0;  // 0020638E jz 0x002063A0
    Push(c, c.edi);  // 00206390 push edi
    Push(c, c.eax);  // 00206391 push eax
    CallAt(c, 0x002BE420, 0x00206397);  // 00206392 call 0x002BE420
    c.esp = c.esp + 0x8u;  // 00206397 add esp, 0x08
    W32(c.esi + 0x1310u, c.edi);  // 0020639A mov [esi+0x1310], edi
loc_002063A0:
    c.edx = R32(c.ebx + 0x224u);  // 002063A0 mov edx, [ebx+0x224]
    c.ecx = 0x985384u;  // 002063A6 mov ecx, 0x985384
    Push(c, c.ebp);  // 002063AB push ebp
    // 002063AC lea esp, [esp] (filler)
loc_002063B0:
    c.eax = R32(c.ecx);  // 002063B0 mov eax, [ecx]
    if (c.eax == c.edi) goto loc_002063FC;  // 002063B4 jz 0x002063FC
    if (int32_t(R32(c.eax + 0x1360u)) < int32_t(c.edi)) goto loc_002063FC;  // 002063BC jl 0x002063FC
    if (R32(c.eax + 0x74Cu) == c.edx) {  // 002063C4 jnz 0x002063CC
        W32(c.eax + 0x74Cu, c.edi);  // 002063C6 mov [eax+0x74C], edi
    }
    if (R32(c.eax + 0x39Cu) == c.edx) {  // 002063D2 jnz 0x002063DA
        W32(c.eax + 0x39Cu, c.edi);  // 002063D4 mov [eax+0x39C], edi
    }
    if (R32(c.eax + 0x1390u) == c.ebx) {  // 002063E0 jnz 0x002063E8
        W32(c.eax + 0x1390u, c.edi);  // 002063E2 mov [eax+0x1390], edi
    }
    if (R32(c.eax + 0x7C8u) != c.esi) goto loc_002063FC;  // 002063EE jnz 0x002063FC
    W32(c.eax + 0x7C8u, c.edi);  // 002063F0 mov [eax+0x7C8], edi
    W32(c.eax + 0x7CCu, c.edi);  // 002063F6 mov [eax+0x7CC], edi
loc_002063FC:
    c.ecx = c.ecx + 0x4u;  // 002063FC add ecx, 0x04
    if (int32_t(c.ecx) < int32_t(0x985404u)) goto loc_002063B0;  // 00206405 jl 0x002063B0
    c.eax = R32(c.esi + 0x4u);  // 00206407 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0020640A push eax
    CallAt(c, 0x00200B50, 0x00206410);  // 0020640B call 0x00200B50
    W32(c.ebx + 0x240u, c.edi);  // 00206410 mov [ebx+0x240], edi
    c.ebp = R32(c.esi + 0x4u);  // 00206416 mov ebp, [esi+0x04]
    c.edx = R32(c.ebp);  // 00206419 mov edx, [ebp]
    CallAt(c, 0x002B7780, 0x00206421);  // 0020641C call 0x002B7780
    Push(c, c.ebp);  // 00206421 push ebp
    CallAt(c, 0x00200B50, 0x00206427);  // 00206422 call 0x00200B50
    c.ecx = R32(c.ebp);  // 00206427 mov ecx, [ebp]
    c.esp = c.esp + 0x8u;  // 0020642A add esp, 0x08
    W32(c.ecx + 0x244u, c.edi);  // 0020642D mov [ecx+0x244], edi
    c.ebx = 0x82FDC4u;  // 00206433 mov ebx, 0x82FDC4
loc_00206438:
    if (R32(c.ebx) == 0x10u) {  // 0020643B jnz 0x00206456
        c.edi = R32(c.ebx - 0x4u);  // 0020643D mov edi, [ebx-0x04]
        c.ecx = R32(c.edi + c.ebp * 1);  // 00206440 mov ecx, [edi+ebp*1]
        c.edi = c.edi + c.ebp;  // 00206443 add edi, ebp
        if (c.ecx != 0) {  // 00206447 jz 0x00206454
            CallAt(c, 0x0011D5B0, 0x0020644E);  // 00206449 call 0x0011D5B0
            W32(c.edi, 0x0u);  // 0020644E mov dword ptr [edi], 0x00
        }
        c.edi = 0u;  // 00206454 xor edi, edi
    }
    c.eax = R32(c.ebx + 0x8u);  // 00206456 mov eax, [ebx+0x08]
    c.ebx = c.ebx + 0x8u;  // 00206459 add ebx, 0x08
    if (c.eax != c.edi) goto loc_00206438;  // 0020645E jnz 0x00206438
    c.eax = R32(0x95F420u);  // 00206460 mov eax, [0x0095F420]
    c.eax = c.eax - 1u;  // 00206465 dec eax
    W32(c.ebp + 0x5Cu, c.eax);  // 00206466 mov [ebp+0x5C], eax
    W32(0x95F420u, c.eax);  // 00206469 mov [0x0095F420], eax
    W32(c.esi + 0x4u, c.edi);  // 0020646E mov [esi+0x04], edi
    c.ebx = 0x82FB74u;  // 00206471 mov ebx, 0x82FB74
    c.ebp = Pop(c);  // 00206476 pop ebp
loc_00206477:
    if (R32(c.ebx) == 0x10u) {  // 0020647A jnz 0x00206495
        c.edi = R32(c.ebx - 0x4u);  // 0020647C mov edi, [ebx-0x04]
        c.ecx = R32(c.edi + c.esi * 1);  // 0020647F mov ecx, [edi+esi*1]
        c.edi = c.edi + c.esi;  // 00206482 add edi, esi
        if (c.ecx != 0) {  // 00206486 jz 0x00206493
            CallAt(c, 0x0011D5B0, 0x0020648D);  // 00206488 call 0x0011D5B0
            W32(c.edi, 0x0u);  // 0020648D mov dword ptr [edi], 0x00
        }
        c.edi = 0u;  // 00206493 xor edi, edi
    }
    c.eax = R32(c.ebx + 0x8u);  // 00206495 mov eax, [ebx+0x08]
    c.ebx = c.ebx + 0x8u;  // 00206498 add ebx, 0x08
    if (c.eax != c.edi) goto loc_00206477;  // 0020649D jnz 0x00206477
    c.ecx = c.esi + 0x138Cu;  // 0020649F lea ecx, [esi+0x138C]
    CallAt(c, 0x0011D640, 0x002064AA);  // 002064A5 call 0x0011D640
    c.ecx = c.esi + 0x1388u;  // 002064AA lea ecx, [esi+0x1388]
    CallAt(c, 0x0011D640, 0x002064B5);  // 002064B0 call 0x0011D640
    c.ecx = c.esi + 0x1384u;  // 002064B5 lea ecx, [esi+0x1384]
    CallAt(c, 0x0011D640, 0x002064C0);  // 002064BB call 0x0011D640
    c.ecx = c.esi + 0x1320u;  // 002064C0 lea ecx, [esi+0x1320]
    CallAt(c, 0x0011D640, 0x002064CB);  // 002064C6 call 0x0011D640
    c.ecx = c.esi + 0xF8u;  // 002064CB lea ecx, [esi+0xF8]
    CallAt(c, 0x0011D640, 0x002064D6);  // 002064D1 call 0x0011D640
    c.ecx = c.esi + 0xECu;  // 002064D6 lea ecx, [esi+0xEC]
    CallAt(c, 0x0011D640, 0x002064E1);  // 002064DC call 0x0011D640
    c.ecx = c.esi + 0xC8u;  // 002064E1 lea ecx, [esi+0xC8]
    CallAt(c, 0x0011D640, 0x002064EC);  // 002064E7 call 0x0011D640
    c.eax = R32(0x95F44Cu);  // 002064EC mov eax, [0x0095F44C]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x1382u)))));  // 002064F1 movsx edx, word ptr [esi+0x1382]
    c.ecx = R32(0x95F638u);  // 002064F8 mov ecx, [0x0095F638]
    c.eax = c.eax - 1u;  // 002064FE dec eax
    W32(c.esi + 0x1360u, c.eax);  // 002064FF mov [esi+0x1360], eax
    W32(0x95F44Cu, c.eax);  // 00206505 mov [0x0095F44C], eax
    W32(c.edx * 4 + 0x985384u, c.edi);  // 0020650A mov [edx*4+0x985384], edi
    c.eax = R32(c.esi);  // 00206511 mov eax, [esi]
    c.eax = R32(c.eax + 0x220u);  // 00206513 mov eax, [eax+0x220]
    if (c.eax == 0xFFFFFFFFu) {  // 0020651C jnz 0x00206526
        c.eax = R32(c.ecx + 0x34u);  // 0020651E mov eax, [ecx+0x34]
        if (c.eax == 0xFFFFFFFFu) goto loc_00206543;  // 00206524 jz 0x00206543
    }
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00206535;  // 00206528 jl 0x00206535
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_00206535;  // 0020652D jnl 0x00206535
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 0020652F mov eax, [ecx+eax*4+0x38]
    goto loc_00206537;  // 00206533 jmp 0x00206537
loc_00206535:
    c.eax = 0u;  // 00206535 xor eax, eax
loc_00206537:
    Push(c, c.esi);  // 00206537 push esi
    c.ecx = c.eax;  // 00206538 mov ecx, eax
    CallAt(c, 0x0028BFC0, 0x0020653F);  // 0020653A call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_0020654C;  // 00206541 jnz 0x0020654C
loc_00206543:
    Push(c, c.esi);  // 00206543 push esi
    CallAt(c, 0x000428D0, 0x00206549);  // 00206544 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00206549 add esp, 0x04
loc_0020654C:
    c.edi = Pop(c);  // 0020654C pop edi
    c.esi = Pop(c);  // 0020654D pop esi
    c.ebx = Pop(c);  // 0020654E pop ebx
    return Ret(c);  // 0020654F ret
}

// Actor_CopyEye (00206550)
// Actor_CopyEyeDirection / Actor_GetEyePosition (eax actor, esi out): the eye refreshed (0x2061b0), then the
// three words at `off` copied out
void Actor_CopyEye(X86Context& c) {
    Push(c, c.edi);  // 00206550 push edi
    c.edi = c.eax;  // 00206551 mov edi, eax
    CallAt(c, 0x002061B0, 0x00206558);  // 00206553 call 0x002061B0
    c.eax = R32(c.edi + 0x1C0u);  // 00206558 mov eax, [edi+0x1C0]
    W32(c.esi, c.eax);  // 0020655E mov [esi], eax
    c.ecx = R32(c.edi + 0x1C4u);  // 00206560 mov ecx, [edi+0x1C4]
    W32(c.esi + 0x4u, c.ecx);  // 00206566 mov [esi+0x04], ecx
    c.edx = R32(c.edi + 0x1C8u);  // 00206569 mov edx, [edi+0x1C8]
    W32(c.esi + 0x8u, c.edx);  // 0020656F mov [esi+0x08], edx
    c.edi = Pop(c);  // 00206572 pop edi
    return Ret(c);  // 00206573 ret
}

// Actor_CopyEye_00206580 (00206580)
// Actor_CopyEyeDirection / Actor_GetEyePosition (eax actor, esi out): the eye refreshed (0x2061b0), then the
// three words at `off` copied out
void Actor_CopyEye_00206580(X86Context& c) {
    Push(c, c.edi);  // 00206580 push edi
    c.edi = c.eax;  // 00206581 mov edi, eax
    CallAt(c, 0x002061B0, 0x00206588);  // 00206583 call 0x002061B0
    c.eax = R32(c.edi + 0x1B4u);  // 00206588 mov eax, [edi+0x1B4]
    W32(c.esi, c.eax);  // 0020658E mov [esi], eax
    c.ecx = R32(c.edi + 0x1B8u);  // 00206590 mov ecx, [edi+0x1B8]
    W32(c.esi + 0x4u, c.ecx);  // 00206596 mov [esi+0x04], ecx
    c.edx = R32(c.edi + 0x1BCu);  // 00206599 mov edx, [edi+0x1BC]
    W32(c.esi + 0x8u, c.edx);  // 0020659F mov [esi+0x08], edx
    c.edi = Pop(c);  // 002065A2 pop edi
    return Ret(c);  // 002065A3 ret
}

// Sentient_EyeOrigin (002066E0): a sentient's eye position: the actor's refreshed eye tag, or the player's view
// origin plus lean (in: ECX, EAX)
void Sentient_EyeOrigin(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002066E0 push esi
    c.esi = c.ecx;  // 002066E1 mov esi, ecx
    c.ecx = R32(c.eax);  // 002066E3 mov ecx, [eax]
    c.edx = R32(c.ecx + 0x22Cu);  // 002066E5 mov edx, [ecx+0x22C]
    ua = c.edx;
    Push(c, c.edi);  // 002066ED push edi
    if (ua == 0) goto loc_002066FD;  // 002066EE jz 0x002066FD
    if ((uint32_t(R8(c.edx + 0x9Cu)) & 0x1u) != 0) goto loc_002066FD;  // 002066F7 jnz 0x002066FD
    SetLow8(c.edx, 0x1u);  // 002066F9 mov dl, 0x01
    goto loc_002066FF;  // 002066FB jmp 0x002066FF
loc_002066FD:
    SetLow8(c.edx, 0u);  // 002066FD xor dl, dl
loc_002066FF:
    c.edi = R32(c.ecx + 0x240u);  // 002066FF mov edi, [ecx+0x240]
    if (c.edi == 0) goto loc_0020672F;  // 00206707 jz 0x0020672F
    if ((c.edx & 0xFF) == 0) goto loc_0020672F;  // 0020670B jz 0x0020672F
    CallAt(c, 0x002061B0, 0x00206712);  // 0020670D call 0x002061B0
    c.eax = R32(c.edi + 0x1B4u);  // 00206712 mov eax, [edi+0x1B4]
    W32(c.esi, c.eax);  // 00206718 mov [esi], eax
    c.ecx = R32(c.edi + 0x1B8u);  // 0020671A mov ecx, [edi+0x1B8]
    W32(c.esi + 0x4u, c.ecx);  // 00206720 mov [esi+0x04], ecx
    c.edx = R32(c.edi + 0x1BCu);  // 00206723 mov edx, [edi+0x1BC]
    c.edi = Pop(c);  // 00206729 pop edi
    W32(c.esi + 0x8u, c.edx);  // 0020672A mov [esi+0x08], edx
    c.esi = Pop(c);  // 0020672D pop esi
    return Ret(c);  // 0020672E ret
loc_0020672F:
    c.ecx = R32(c.ecx + 0x140u);  // 0020672F mov ecx, [ecx+0x140]
    W32(c.esi, c.ecx);  // 00206735 mov [esi], ecx
    c.edx = R32(c.eax);  // 00206737 mov edx, [eax]
    c.ecx = R32(c.edx + 0x144u);  // 00206739 mov ecx, [edx+0x144]
    W32(c.esi + 0x4u, c.ecx);  // 0020673F mov [esi+0x04], ecx
    c.edx = R32(c.eax);  // 00206742 mov edx, [eax]
    LoadSS(c, 0, R32(c.edx + 0x148u));  // 00206744 movss xmm0, dword ptr [edx+0x148]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0020674C movss [esi+0x08], xmm0
    c.ecx = R32(c.eax);  // 00206751 mov ecx, [eax]
    c.ecx = R32(c.ecx + 0x23Cu);  // 00206753 mov ecx, [ecx+0x23C]
    if (c.ecx != 0) {  // 0020675B jz 0x00206797
        LoadSS(c, 1, R32(c.ecx + 0xACu));  // 0020675D movss xmm1, dword ptr [ecx+0xAC]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00206765 addss xmm1, xmm0
        W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 00206769 movss [esi+0x08], xmm1
        c.eax = R32(c.eax);  // 0020676E mov eax, [eax]
        c.eax = R32(c.eax + 0x23Cu);  // 00206770 mov eax, [eax+0x23C]
        c.edx = R32(c.eax + 0xA0u);  // 00206776 mov edx, [eax+0xA0]
        LoadSS(c, 1, R32(c.eax + 0x4Cu));  // 0020677C movss xmm1, dword ptr [eax+0x4C]
        Push(c, 0x41A00000u);  // 00206781 push 0x41A00000
        Push(c, 0x41800000u);  // 00206786 push 0x41800000
        Push(c, c.edx);  // 0020678B push edx
        CallAt(c, 0x002D9CC0, 0x00206791);  // 0020678C call 0x002D9CC0
        c.esp = c.esp + 0xCu;  // 00206791 add esp, 0x0C
        c.edi = Pop(c);  // 00206794 pop edi
        c.esi = Pop(c);  // 00206795 pop esi
        return Ret(c);  // 00206796 ret
    }
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x830C1Cu));  // 00206797 addss xmm0, [0x00830C1C]
    c.edi = Pop(c);  // 0020679F pop edi
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002067A0 movss [esi+0x08], xmm0
    c.esi = Pop(c);  // 002067A5 pop esi
    return Ret(c);  // 002067A6 ret
}

// Actor_GetWeaponFireOrigin (002076E0): where the actor's shots start: the muzzle, or the eye when the muzzle is not
// known (in: EAX, ESI)
void Actor_GetWeaponFireOrigin(X86Context& c) {
    Push(c, c.ebx);  // 002076E0 push ebx
    Push(c, c.ebp);  // 002076E1 push ebp
    Push(c, c.edi);  // 002076E2 push edi
    c.edi = c.eax;  // 002076E3 mov edi, eax
    c.eax = R32(c.edi + 0x108u);  // 002076E5 mov eax, [edi+0x108]
    W32(c.esi, c.eax);  // 002076EB mov [esi], eax
    c.ecx = R32(c.edi + 0x10Cu);  // 002076ED mov ecx, [edi+0x10C]
    W32(c.esi + 0x4u, c.ecx);  // 002076F3 mov [esi+0x04], ecx
    c.edx = R32(c.edi + 0x110u);  // 002076F6 mov edx, [edi+0x110]
    W32(c.esi + 0x8u, c.edx);  // 002076FC mov [esi+0x08], edx
    c.eax = R32(c.edi + 0x114u);  // 002076FF mov eax, [edi+0x114]
    W32(c.esi + 0xCu, c.eax);  // 00207705 mov [esi+0x0C], eax
    c.ecx = R32(c.edi + 0x118u);  // 00207708 mov ecx, [edi+0x118]
    W32(c.esi + 0x10u, c.ecx);  // 0020770E mov [esi+0x10], ecx
    c.edx = R32(c.edi + 0x11Cu);  // 00207711 mov edx, [edi+0x11C]
    W32(c.esi + 0x14u, c.edx);  // 00207717 mov [esi+0x14], edx
    c.eax = R32(c.edi + 0x120u);  // 0020771A mov eax, [edi+0x120]
    W32(c.esi + 0x18u, c.eax);  // 00207720 mov [esi+0x18], eax
    c.ecx = R32(c.edi + 0x124u);  // 00207723 mov ecx, [edi+0x124]
    c.ebp = c.esi + 0x30u;  // 00207729 lea ebp, [esi+0x30]
    W32(c.esi + 0x1Cu, c.ecx);  // 0020772C mov [esi+0x1C], ecx
    c.edx = R32(c.edi + 0x128u);  // 0020772F mov edx, [edi+0x128]
    Push(c, c.ebp);  // 00207735 push ebp
    c.ebx = c.esi + 0x24u;  // 00207736 lea ebx, [esi+0x24]
    Push(c, c.ebx);  // 00207739 push ebx
    W32(c.esi + 0x20u, c.edx);  // 0020773A mov [esi+0x20], edx
    CallAt(c, 0x00206080, 0x00207742);  // 0020773D call 0x00206080
    if (c.eax == 0) {  // 00207744 jnz 0x00207776
        CallAt(c, 0x002061B0, 0x0020774B);  // 00207746 call 0x002061B0
        c.eax = R32(c.edi + 0x1B4u);  // 0020774B mov eax, [edi+0x1B4]
        W32(c.ebx, c.eax);  // 00207751 mov [ebx], eax
        c.ecx = R32(c.edi + 0x1B8u);  // 00207753 mov ecx, [edi+0x1B8]
        W32(c.ebx + 0x4u, c.ecx);  // 00207759 mov [ebx+0x04], ecx
        c.edx = R32(c.edi + 0x1BCu);  // 0020775C mov edx, [edi+0x1BC]
        W32(c.ebx + 0x8u, c.edx);  // 00207762 mov [ebx+0x08], edx
        c.eax = R32(c.esi);  // 00207765 mov eax, [esi]
        c.ecx = R32(c.esi + 0x4u);  // 00207767 mov ecx, [esi+0x04]
        c.edx = R32(c.esi + 0x8u);  // 0020776A mov edx, [esi+0x08]
        W32(c.ebp, c.eax);  // 0020776D mov [ebp], eax
        W32(c.esi + 0x34u, c.ecx);  // 00207770 mov [esi+0x34], ecx
        W32(c.esi + 0x38u, c.edx);  // 00207773 mov [esi+0x38], edx
    }
    c.edi = Pop(c);  // 00207776 pop edi
    c.ebp = Pop(c);  // 00207777 pop ebp
    c.ebx = Pop(c);  // 00207778 pop ebx
    return Ret(c);  // 00207779 ret
}

// Sentient_GetLaggedEyeOrigin (00207C00): EAX sentient, ECX out, ESI out time: a player's eye one frame back, else
// the eye now.
void Sentient_GetLaggedEyeOrigin(X86Context& c) {
    c.edx = R32(c.eax);  // 00207C00 mov edx, [eax]
    Push(c, c.edi);  // 00207C02 push edi
    c.edi = R32(c.edx + 0x23Cu);  // 00207C03 mov edi, [edx+0x23C]
    if (c.edi != 0) {  // 00207C0B jz 0x00207C46
        c.edx = R32(0x95F428u);  // 00207C0D mov edx, [0x0095F428]
        c.edx = c.edx - 1u;  // 00207C13 dec edx
        if (int32_t(c.edx) < 0) {  // 00207C14 jns 0x00207C1B
            c.edx = 0x1u;  // 00207C16 mov edx, 0x01
        }
        c.eax = c.edx + c.edx * 2;  // 00207C1B lea eax, [edx+edx*2]
        c.eax = c.eax << 2u;  // 00207C1E shl eax, 0x02
        c.edi = R32(c.eax + 0x95F42Cu);  // 00207C21 mov edi, [eax+0x95F42C]
        W32(c.ecx, c.edi);  // 00207C27 mov [ecx], edi
        c.edi = R32(c.eax + 0x95F430u);  // 00207C29 mov edi, [eax+0x95F430]
        W32(c.ecx + 0x4u, c.edi);  // 00207C2F mov [ecx+0x04], edi
        c.eax = R32(c.eax + 0x95F434u);  // 00207C32 mov eax, [eax+0x95F434]
        W32(c.ecx + 0x8u, c.eax);  // 00207C38 mov [ecx+0x08], eax
        c.ecx = R32(c.edx * 4 + 0x95F444u);  // 00207C3B mov ecx, [edx*4+0x95F444]
        W32(c.esi, c.ecx);  // 00207C42 mov [esi], ecx
        c.edi = Pop(c);  // 00207C44 pop edi
        return Ret(c);  // 00207C45 ret
    }
    CallAt(c, 0x002066E0, 0x00207C4B);  // 00207C46 call 0x002066E0
    c.edx = R32(0x98540Cu);  // 00207C4B mov edx, [0x0098540C]
    W32(c.esi, c.edx);  // 00207C51 mov [esi], edx
    c.edi = Pop(c);  // 00207C53 pop edi
    return Ret(c);  // 00207C54 ret
}

// Sentient_EyeOrigin_2 (00207D40)
// Sentient_EyeOrigin_2 (eax sentient, esi out): Sentient_EyeOrigin (0x2066e0) into a stack copy, then copied out
void Sentient_EyeOrigin_2(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00207D40 sub esp, 0x0C
    c.ecx = c.esp;  // 00207D43 lea ecx, [esp]
    CallAt(c, 0x002066E0, 0x00207D4B);  // 00207D46 call 0x002066E0
    LoadSS(c, 0, R32(c.esp));  // 00207D4B movss xmm0, dword ptr [esp]
    W32(c.esi, c.xmm[0].u[0]);  // 00207D50 movss [esi], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00207D54 movss xmm0, dword ptr [esp+0x04]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00207D5A movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00207D5F movss xmm0, dword ptr [esp+0x08]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00207D65 movss [esi+0x08], xmm0
    c.esp = c.esp + 0xCu;  // 00207D6A add esp, 0x0C
    return Ret(c);  // 00207D6D ret
}

// Actor_Grenade_AttachToTag (00209070): the grenade the actor holds attached to its hand tag, placed at the tag's
// world matrix (in: EDI)
void Actor_Grenade_AttachToTag(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x1310u);  // 00209070 mov eax, [edi+0x1310]
    c.ecx = uint32_t(R8(c.eax + 0x3u));  // 00209076 movzx ecx, byte ptr [eax+0x03]
    c.edx = R32(0x95F4D8u);  // 0020907A mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ecx * 4);  // 00209080 mov eax, [edx+ecx*4]
    c.ecx = R32(c.eax + 0x57Cu);  // 00209083 mov ecx, [eax+0x57C]
    c.edx = R32(c.edi);  // 00209089 mov edx, [edi]
    c.esp = c.esp - 0x40u;  // 0020908B sub esp, 0x40
    Push(c, 0x831E14u);  // 0020908E push 0x831E14
    Push(c, c.ecx);  // 00209093 push ecx
    Push(c, c.edx);  // 00209094 push edx
    CallAt(c, 0x002E9230, 0x0020909A);  // 00209095 call 0x002E9230
    SetLow8(c.ecx, uint32_t(R8(0x98EEE4u)));  // 0020909A mov cl, byte ptr [0x0098EEE4]
    c.eax = 0x1u;  // 002090A0 mov eax, 0x01
    c.esp = c.esp + 0xCu;  // 002090A5 add esp, 0x0C
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 002090AA jnz 0x002090C9
        c.ecx = R32(0x98EEE4u);  // 002090AC mov ecx, [0x0098EEE4]
        c.ecx = c.ecx | c.eax;  // 002090B2 or ecx, eax
        c.edx = 0x831E14u;  // 002090B4 mov edx, 0x831E14
        W32(0x98EEE4u, c.ecx);  // 002090B9 mov [0x0098EEE4], ecx
        CallAt(c, 0x00292FE0, 0x002090C4);  // 002090BF call 0x00292FE0
        W32(0x98EEE0u, c.eax);  // 002090C4 mov [0x0098EEE0], eax
    }
    Push(c, c.ebx);  // 002090C9 push ebx
    c.ebx = R32(c.edi);  // 002090CA mov ebx, [edi]
    c.eax = R32(c.ebx + 0x22Cu);  // 002090CC mov eax, [ebx+0x22C]
    if (c.eax == 0) goto loc_002090F6;  // 002090D4 jz 0x002090F6
    Push(c, c.esi);  // 002090D6 push esi
    c.esi = R32(0x98EEE0u);  // 002090D7 mov esi, [0x0098EEE0]
    CallAt(c, 0x0023AEA0, 0x002090E2);  // 002090DD call 0x0023AEA0
    ua = c.eax;
    c.esi = Pop(c);  // 002090E4 pop esi
    if (int32_t(ua) < 0) goto loc_002090F6;  // 002090E5 jl 0x002090F6
    c.ecx = c.esp + 0x4u;  // 002090E7 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 002090EB push ecx
    Push(c, c.eax);  // 002090EC push eax
    Push(c, c.ebx);  // 002090ED push ebx
    CallAt(c, 0x002E3780, 0x002090F3);  // 002090EE call 0x002E3780
    c.esp = c.esp + 0xCu;  // 002090F3 add esp, 0x0C
loc_002090F6:
    c.edx = R32(c.edi + 0x1310u);  // 002090F6 mov edx, [edi+0x1310]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002090FC movss xmm0, dword ptr [esp+0x34]
    W32(c.edx + 0x140u, c.xmm[0].u[0]);  // 00209102 movss [edx+0x140], xmm0
    c.eax = R32(c.edi + 0x1310u);  // 0020910A mov eax, [edi+0x1310]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 00209110 movss xmm1, dword ptr [esp+0x38]
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 00209116 movss xmm2, dword ptr [esp+0x3C]
    W32(c.eax + 0x144u, c.xmm[1].u[0]);  // 0020911C movss [eax+0x144], xmm1
    c.ecx = R32(c.edi + 0x1310u);  // 00209124 mov ecx, [edi+0x1310]
    W32(c.ecx + 0x148u, c.xmm[2].u[0]);  // 0020912A movss [ecx+0x148], xmm2
    c.edx = R32(c.edi + 0x1310u);  // 00209132 mov edx, [edi+0x1310]
    W32(c.edx + 0x20u, c.xmm[0].u[0]);  // 00209138 movss [edx+0x20], xmm0
    c.eax = R32(c.edi + 0x1310u);  // 0020913D mov eax, [edi+0x1310]
    c.xmm[0] = X86Xmm{};  // 00209143 xorps xmm0, xmm0
    W32(c.eax + 0x24u, c.xmm[1].u[0]);  // 00209146 movss [eax+0x24], xmm1
    c.ecx = R32(c.edi + 0x1310u);  // 0020914B mov ecx, [edi+0x1310]
    W32(c.ecx + 0x28u, c.xmm[2].u[0]);  // 00209151 movss [ecx+0x28], xmm2
    c.edx = R32(c.edi + 0x1310u);  // 00209156 mov edx, [edi+0x1310]
    W32(c.edx + 0x34u, c.xmm[0].u[0]);  // 0020915C movss [edx+0x34], xmm0
    c.eax = R32(c.edi + 0x1310u);  // 00209161 mov eax, [edi+0x1310]
    W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 00209167 movss [eax+0x30], xmm0
    c.ecx = R32(c.edi + 0x1310u);  // 0020916C mov ecx, [edi+0x1310]
    W32(c.ecx + 0x2Cu, c.xmm[0].u[0]);  // 00209172 movss [ecx+0x2C], xmm0
    c.edx = R32(c.edi + 0x1310u);  // 00209177 mov edx, [edi+0x1310]
    c.eax = R32(0x98540Cu);  // 0020917D mov eax, [0x0098540C]
    W32(c.edx + 0x18u, c.eax);  // 00209182 mov [edx+0x18], eax
    c.ecx = R32(c.edi + 0x1310u);  // 00209185 mov ecx, [edi+0x1310]
    W32(c.ecx + 0x14u, 0x5u);  // 0020918B mov dword ptr [ecx+0x14], 0x05
    c.eax = R32(c.edi + 0x1310u);  // 00209192 mov eax, [edi+0x1310]
    W32(c.eax + 0xD4u, R32(c.eax + 0xD4u) & 0xFFFFFFFEu);  // 00209198 and dword ptr [eax+0xD4], 0xFFFFFFFE
    c.edx = R32(c.edi + 0x1310u);  // 0020919F mov edx, [edi+0x1310]
    W32(c.edx + 0x378u, 0x0u);  // 002091A5 mov dword ptr [edx+0x378], 0x00
    c.eax = R32(c.edi + 0x1310u);  // 002091AF mov eax, [edi+0x1310]
    W32(c.eax + 0x2C8u, c.xmm[0].u[0]);  // 002091B5 movss [eax+0x2C8], xmm0
    c.ecx = R32(c.edi + 0x1310u);  // 002091BD mov ecx, [edi+0x1310]
    W32(c.ecx + 0x2C4u, c.xmm[0].u[0]);  // 002091C3 movss [ecx+0x2C4], xmm0
    c.edx = R32(c.edi + 0x1310u);  // 002091CB mov edx, [edi+0x1310]
    W32(c.edx + 0x2C0u, c.xmm[0].u[0]);  // 002091D1 movss [edx+0x2C0], xmm0
    c.ebx = Pop(c);  // 002091D9 pop ebx
    c.esp = c.esp + 0x40u;  // 002091DA add esp, 0x40
    return Ret(c);  // 002091DD ret
}

// Actor_Grenade_Grab (002091E0): ESI actor: grabs a grenade (attach / detach the model, the grenade stops, owner
// set).
void Actor_Grenade_Grab(X86Context& c) {
    c.eax = R32(c.esi + 0x1310u);  // 002091E0 mov eax, [esi+0x1310]
    c.ecx = uint32_t(R8(c.eax + 0x3u));  // 002091E6 movzx ecx, byte ptr [eax+0x03]
    c.edx = R32(0x95F4D8u);  // 002091EA mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ecx * 4);  // 002091F0 mov eax, [edx+ecx*4]
    c.ecx = R32(c.esi);  // 002091F3 mov ecx, [esi]
    Push(c, c.edi);  // 002091F5 push edi
    c.edi = R32(c.eax + 0x57Cu);  // 002091F6 mov edi, [eax+0x57C]
    Push(c, 0x831E14u);  // 002091FC push 0x831E14
    Push(c, c.edi);  // 00209201 push edi
    Push(c, c.ecx);  // 00209202 push ecx
    CallAt(c, 0x002E9230, 0x00209208);  // 00209203 call 0x002E9230
    Push(c, 0x0u);  // 00209208 push 0x00
    Push(c, 0x831E14u);  // 0020920A push 0x831E14
    Push(c, c.edi);  // 0020920F push edi
    c.edi = R32(c.esi);  // 00209210 mov edi, [esi]
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 00209212 or ecx, 0xFFFFFFFF
    CallAt(c, 0x002E9370, 0x0020921A);  // 00209215 call 0x002E9370
    c.edx = R32(c.esi + 0x1310u);  // 0020921A mov edx, [esi+0x1310]
    W32(c.esi + 0x12Cu, 0x3u);  // 00209220 mov dword ptr [esi+0x12C], 0x03
    W32(c.edx + 0x14u, 0x0u);  // 0020922A mov dword ptr [edx+0x14], 0x00
    c.eax = R32(c.esi + 0x1310u);  // 00209231 mov eax, [esi+0x1310]
    W32(c.eax + 0xD4u, R32(c.eax + 0xD4u) | 0x1u);  // 00209237 or dword ptr [eax+0xD4], 0x01
    c.eax = R32(c.esi);  // 0020923E mov eax, [esi]
    c.eax = R32(c.eax + 0x224u);  // 00209240 mov eax, [eax+0x224]
    c.ecx = R32(c.esi + 0x1310u);  // 00209246 mov ecx, [esi+0x1310]
    c.esp = c.esp + 0x18u;  // 0020924C add esp, 0x18
    W32(c.ecx + 0x2B0u, c.eax);  // 0020924F mov [ecx+0x2B0], eax
    c.edi = Pop(c);  // 00209255 pop edi
    return Ret(c);  // 00209256 ret
}

// Actor_PushBlockedAndUpdate (00209260): the counter at +0xDC raised and the entity's update (0x206DC0) run on its
// +0x3C object (in: EAX)
void Actor_PushBlockedAndUpdate(X86Context& c) {
    W32(c.eax + 0xDCu, R32(c.eax + 0xDCu) + 1u);  // 00209260 inc [eax+0xDC]
    c.eax = R32(c.eax + 0x4u);  // 00209266 mov eax, [eax+0x04]
    Push(c, c.edi);  // 00209269 push edi
    c.edi = R32(c.eax + 0x3Cu);  // 0020926A mov edi, [eax+0x3C]
    CallAt(c, 0x00206DC0, 0x00209272);  // 0020926D call 0x00206DC0
    c.edi = Pop(c);  // 00209272 pop edi
    return Ret(c);  // 00209273 ret
}

// Actor_ClearBlockedAndUpdate (00209280): the counter at +0xDC cleared and the entity's other update (0x2072D0) run
// on its +0x3C object (in: EAX)
void Actor_ClearBlockedAndUpdate(X86Context& c) {
    W32(c.eax + 0xDCu, 0x0u);  // 00209280 mov dword ptr [eax+0xDC], 0x00
    c.eax = R32(c.eax + 0x4u);  // 0020928A mov eax, [eax+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 0020928D mov eax, [eax+0x3C]
    return Jump(c, 0x002072D0);  // 00209290 jmp 0x002072D0
}

// Sentient_CachedNearestNode (002095C0): the sentient's nearest path node, found again only when it has moved or the
// cache is old (in: EDI, EAX)
void Sentient_CachedNearestNode(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x5Au)));  // 002095C0 mov al, byte ptr [edi+0x5A]
    c.esp = c.esp - 0x210u;  // 002095C3 sub esp, 0x210
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 002095CB push ebx
    c.ebx = R32(c.esp + 0x224u);  // 002095CC mov ebx, [esp+0x224]
    Push(c, c.esi);  // 002095D3 push esi
    if (ua == 0) goto loc_002095F6;  // 002095D4 jz 0x002095F6
    c.esi = c.edi + 0x58u;  // 002095D6 lea esi, [edi+0x58]
    c.eax = c.esi;  // 002095D9 mov eax, esi
    CallAt(c, 0x00014480, 0x002095E0);  // 002095DB call 0x00014480
    if ((c.eax & 0xFF) == 0) goto loc_002095F6;  // 002095E2 jz 0x002095F6
    c.eax = c.esi;  // 002095E4 mov eax, esi
    CallAt(c, 0x002B9F90, 0x002095EB);  // 002095E6 call 0x002B9F90
    if (uint32_t(R16(c.eax + 0x24u)) != 0x0u) goto loc_002096AA;  // 002095F0 jnz 0x002096AA
loc_002095F6:
    c.eax = R32(c.edi);  // 002095F6 mov eax, [edi]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 002095F8 movss xmm0, dword ptr [eax+0x140]
    c.ecx = R32(c.esp + 0x230u);  // 00209600 mov ecx, [esp+0x230]
    ua = c.ecx;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00209609 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 0020960F movss xmm0, dword ptr [eax+0x144]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00209617 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 0020961D movss xmm0, dword ptr [eax+0x148]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00209625 movss [esp+0x14], xmm0
    c.eax = 0xFFFFFFFEu;  // 0020962B mov eax, 0xFFFFFFFE
    if (ua != 0) {  // 00209630 jz 0x00209637
        c.eax = 0xFFFEFFFEu;  // 00209632 mov eax, 0xFFFEFFFE
    }
    c.edx = R32(c.esp + 0x224u);  // 00209637 mov edx, [esp+0x224]
    c.ecx = c.esp + 0x8u;  // 0020963E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00209642 push ecx
    c.ecx = R32(c.esp + 0x224u);  // 00209643 mov ecx, [esp+0x224]
    Push(c, c.edx);  // 0020964A push edx
    c.edx = R32(c.esp + 0x224u);  // 0020964B mov edx, [esp+0x224]
    Push(c, c.ecx);  // 00209652 push ecx
    c.ecx = R32(c.esp + 0x238u);  // 00209653 mov ecx, [esp+0x238]
    Push(c, c.edx);  // 0020965A push edx
    Push(c, c.ecx);  // 0020965B push ecx
    c.edx = c.esp + 0x2Cu;  // 0020965C lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00209660 push edx
    c.ecx = 0x40u;  // 00209661 mov ecx, 0x40
    c.esi = c.esp + 0x24u;  // 00209666 lea esi, [esp+0x24]
    W32(0x8DB4A0u, c.ebx);  // 0020966A mov [0x008DB4A0], ebx
    CallAt(c, 0x002EA820, 0x00209675);  // 00209670 call 0x002EA820
    c.esp = c.esp + 0x18u;  // 00209675 add esp, 0x18
    ua = c.eax;
    W32(0x8DB4A0u, c.ebx);  // 0020967A mov [0x008DB4A0], ebx
    SetLow8(c.ecx, 0x1u);  // 00209680 mov cl, 0x01
    if (ua != 0) {  // 00209682 jz 0x00209691
        SetLow16(c.eax, uint32_t(R16(c.eax)));  // 00209684 mov ax, word ptr [eax]
        W16(c.edi + 0x58u, uint16_t((c.eax & 0xFFFF)));  // 00209687 mov word ptr [edi+0x58], ax
        W8(c.edi + 0x5Bu, uint8_t(0x0u));  // 0020968B mov byte ptr [edi+0x5B], 0x00
        goto loc_002096A7;  // 0020968F jmp 0x002096A7
    }
    c.eax = R32(c.esp + 0x8u);  // 00209691 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00209697 jz 0x002096A4
        c.edx = R32(c.esp + 0x18u);  // 00209699 mov edx, [esp+0x18]
        SetLow16(c.eax, uint32_t(R16(c.edx)));  // 0020969D mov ax, word ptr [edx]
        W16(c.edi + 0x58u, uint16_t((c.eax & 0xFFFF)));  // 002096A0 mov word ptr [edi+0x58], ax
    }
    W8(c.edi + 0x5Bu, uint8_t((c.ecx & 0xFF)));  // 002096A4 mov byte ptr [edi+0x5B], cl
loc_002096A7:
    W8(c.edi + 0x5Au, uint8_t((c.ecx & 0xFF)));  // 002096A7 mov byte ptr [edi+0x5A], cl
loc_002096AA:
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x58u)));  // 002096AA mov ax, word ptr [edi+0x58]
    ua = (c.eax & 0xFFFF);
    c.esi = Pop(c);  // 002096B1 pop esi
    c.ebx = Pop(c);  // 002096B2 pop ebx
    if (ua == 0) goto loc_002096D6;  // 002096B3 jz 0x002096D6
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002096D6;  // 002096B9 jz 0x002096D6
    c.edx = R32(0x95F4F4u);  // 002096BB mov edx, [0x0095F4F4]
    c.ecx = 0u;  // 002096C1 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002096C3 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002096C6 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002096CA dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002096CB movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 002096CE mov ecx, [edx+ecx*4+0x08]
    if (c.ecx != 0) goto loc_002096E1;  // 002096D4 jnz 0x002096E1
loc_002096D6:
    c.eax = 0u;  // 002096D6 xor eax, eax
    c.esp = c.esp + 0x210u;  // 002096D8 add esp, 0x210
    return Ret(c, 0x18);  // 002096DE ret 0x18
loc_002096E1:
    c.edx = R32(c.ecx + 0x10u);  // 002096E1 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002096E4 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002096E9 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 002096EC add eax, edx
    c.esp = c.esp + 0x210u;  // 002096EE add esp, 0x210
    return Ret(c, 0x18);  // 002096F4 ret 0x18
}

// LiveMgr_PadInput (002227F0)
// LiveMgr_PadInput (ecx manager, pad, input; ret 8): on into 0x2220e0 when the Live UI is up (+8) and the pad is
// its pad (+0x44d0) or it takes any (-1); al 0 otherwise
void LiveMgr_PadInput(X86Context& c) {
    c.eax = R32(c.ecx + 0x8u);  // 002227F0 mov eax, [ecx+0x08]
    if (c.eax != 0) {  // 002227F5 jz 0x0022280A
        c.eax = R32(c.ecx + 0x44D0u);  // 002227F7 mov eax, [ecx+0x44D0]
        c.edx = R32(c.esp + 0x4u);  // 002227FD mov edx, [esp+0x04]
        if (c.edx == c.eax) goto loc_0022280F;  // 00222803 jz 0x0022280F
        if (c.eax == 0xFFFFFFFFu) goto loc_0022280F;  // 00222808 jz 0x0022280F
    }
    SetLow8(c.eax, 0u);  // 0022280A xor al, al
    return Ret(c, 0x8);  // 0022280C ret 0x08
loc_0022280F:
    W32(c.esp + 0x4u, c.edx);  // 0022280F mov [esp+0x04], edx
    return Jump(c, 0x002220E0);  // 00222813 jmp 0x002220E0
}

// multi_trigger (00249A40): (activator in EAX, trigger in ESI): fires a multiple trigger: stores the activator
// (+0x378); unless waiting or blocked (+0x32c 0x1c, +0x328 set) schedules the next think: after wait (+0x384) +
// random spread (+0x388) ...
void multi_trigger(X86Context& c) {
    W32(c.esi + 0x378u, c.eax);  // 00249A40 mov [esi+0x378], eax
    if (R32(c.esi + 0x32Cu) == 0x1Cu) goto loc_00249ADC;  // 00249A4D jz 0x00249ADC
    c.eax = R32(c.esi + 0x328u);  // 00249A53 mov eax, [esi+0x328]
    if (c.eax != 0) goto loc_00249ADC;  // 00249A5B jnz 0x00249ADC
    LoadSS(c, 0, R32(c.esi + 0x384u));  // 00249A5D movss xmm0, dword ptr [esi+0x384]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 00249A6C jbe 0x00249ABC
        W32(c.esi + 0x32Cu, 0x12u);  // 00249A6E mov dword ptr [esi+0x32C], 0x12
        CallAt(c, 0x001EFCC0, 0x00249A7D);  // 00249A78 call 0x001EFCC0
        c.edx = R32(0x98540Cu);  // 00249A7D mov edx, [0x0098540C]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 00249A83 cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECF8u));  // 00249A87 mulss xmm0, [0x0083ECF8]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 00249A8F subss xmm0, [0x0083EB20]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x388u));  // 00249A97 mulss xmm0, [esi+0x388]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x384u));  // 00249A9F addss xmm0, [esi+0x384]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC74u));  // 00249AA7 mulss xmm0, [0x0083EC74]
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00249AAF cvttss2si ecx, xmm0
        c.edx = c.edx - c.ecx;  // 00249AB3 sub edx, ecx
        W32(c.esi + 0x328u, c.edx);  // 00249AB5 mov [esi+0x328], edx
        return Ret(c);  // 00249ABB ret
    }
    W32(c.esi + 0x338u, 0x0u);  // 00249ABC mov dword ptr [esi+0x338], 0x00
    c.eax = R32(0x98540Cu);  // 00249AC6 mov eax, [0x0098540C]
    c.eax = c.eax + 1u;  // 00249ACB inc eax
    W32(c.esi + 0x328u, c.eax);  // 00249ACC mov [esi+0x328], eax
    W32(c.esi + 0x32Cu, 0xCu);  // 00249AD2 mov dword ptr [esi+0x32C], 0x0C
loc_00249ADC:
    return Ret(c);  // 00249ADC ret
}

// SP_trigger_mount (002591E0): spawn for trigger_mount.
void SP_trigger_mount(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002591E0 push ebx
    Push(c, c.edi);  // 002591E1 push edi
    c.edi = R32(c.esp + 0xCu);  // 002591E2 mov edi, [esp+0x0C]
    c.ebx = c.edi;  // 002591E6 mov ebx, edi
    W32(c.edi + 0x338u, 0xAu);  // 002591E8 mov dword ptr [edi+0x338], 0x0A
    CallAt(c, 0x00255150, 0x002591F7);  // 002591F2 call 0x00255150
    ua = uint32_t(R8(c.edi + 0x2A0u)); ub = 0x1u;
    c.eax = R32(c.edi + 0x134u);  // 002591FE mov eax, [edi+0x134]
    if ((ua & ub) != 0) {  // 00259204 jz 0x00259219
        c.eax = c.eax | 0x400000u;  // 00259206 or eax, 0x400000
        W32(c.edi + 0x134u, c.eax);  // 0025920B mov [edi+0x134], eax
        CallAt(c, 0x002D7FE0, 0x00259216);  // 00259211 call 0x002D7FE0
        c.edi = Pop(c);  // 00259216 pop edi
        c.ebx = Pop(c);  // 00259217 pop ebx
        return Ret(c);  // 00259218 ret
    }
    c.eax = c.eax | 0x1000000u;  // 00259219 or eax, 0x1000000
    W32(c.edi + 0x134u, c.eax);  // 0025921E mov [edi+0x134], eax
    CallAt(c, 0x002D7FE0, 0x00259229);  // 00259224 call 0x002D7FE0
    c.edi = Pop(c);  // 00259229 pop edi
    c.ebx = Pop(c);  // 0025922A pop ebx
    return Ret(c);  // 0025922B ret
}

// SP_trigger_lookat (00259230): spawn for trigger_lookat.
void SP_trigger_lookat(X86Context& c) {
    Push(c, c.edi);  // 00259230 push edi
    c.edi = R32(c.esp + 0x8u);  // 00259231 mov edi, [esp+0x08]
    c.eax = c.edi;  // 00259235 mov eax, edi
    CallAt(c, 0x002D87A0, 0x0025923C);  // 00259237 call 0x002D87A0
    c.eax = R32(c.edi + 0x10u);  // 0025923C mov eax, [edi+0x10]
    c.eax = c.eax | 0x2u;  // 0025923F or eax, 0x02
    W32(c.edi + 0x134u, 0x20000000u);  // 00259242 mov dword ptr [edi+0x134], 0x20000000
    W32(c.edi + 0xD4u, 0x1u);  // 0025924C mov dword ptr [edi+0xD4], 0x01
    W32(c.edi + 0x10u, c.eax);  // 00259256 mov [edi+0x10], eax
    CallAt(c, 0x002D7FE0, 0x0025925E);  // 00259259 call 0x002D7FE0
    c.edi = Pop(c);  // 0025925E pop edi
    return Ret(c);  // 0025925F ret
}

// SP_trigger_once (002593B0): spawn for trigger_once.
void SP_trigger_once(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB34u));  // 002593B0 movss xmm0, dword ptr [0x0083EB34]
    Push(c, c.ebx);  // 002593B8 push ebx
    Push(c, c.edi);  // 002593B9 push edi
    c.edi = R32(c.esp + 0xCu);  // 002593BA mov edi, [esp+0x0C]
    c.eax = 0x9u;  // 002593BE mov eax, 0x09
    c.ebx = c.edi;  // 002593C3 mov ebx, edi
    W32(c.edi + 0x384u, c.xmm[0].u[0]);  // 002593C5 movss [edi+0x384], xmm0
    W32(c.edi + 0x338u, c.eax);  // 002593CD mov [edi+0x338], eax
    W32(c.edi + 0x33Cu, c.eax);  // 002593D3 mov [edi+0x33C], eax
    CallAt(c, 0x00255150, 0x002593DE);  // 002593D9 call 0x00255150
    c.eax = c.edi;  // 002593DE mov eax, edi
    CallAt(c, 0x002482F0, 0x002593E5);  // 002593E0 call 0x002482F0
    CallAt(c, 0x002D7FE0, 0x002593EA);  // 002593E5 call 0x002D7FE0
    c.edi = Pop(c);  // 002593EA pop edi
    c.ebx = Pop(c);  // 002593EB pop ebx
    return Ret(c);  // 002593EC ret
}

// SP_trigger_friendlychain (002594E0): spawn for trigger_friendlychain.
void SP_trigger_friendlychain(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 002594E0 push ebx
    Push(c, c.edi);  // 002594E1 push edi
    c.edi = R32(c.esp + 0xCu);  // 002594E2 mov edi, [esp+0x0C]
    c.eax = R32(c.edi + 0x26Cu);  // 002594E6 mov eax, [edi+0x26C]
    ua = c.eax;
    W32(c.edi + 0x338u, 0x5u);  // 002594EE mov dword ptr [edi+0x338], 0x05
    if (ua == 0) goto loc_00259508;  // 002594F8 jz 0x00259508
    if (c.eax == 0) goto loc_00259508;  // 002594FC jz 0x00259508
    c.eax = c.eax + 0x6u;  // 002594FE add eax, 0x06
    if (c.eax == 0) goto loc_00259508;  // 00259501 jz 0x00259508
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00259515;  // 00259506 jnz 0x00259515
loc_00259508:
    Push(c, 0x839CC0u);  // 00259508 push 0x839CC0
    CallAt(c, 0x00248AF0, 0x00259512);  // 0025950D call 0x00248AF0
    c.esp = c.esp + 0x4u;  // 00259512 add esp, 0x04
loc_00259515:
    c.ebx = c.edi;  // 00259515 mov ebx, edi
    CallAt(c, 0x00255150, 0x0025951C);  // 00259517 call 0x00255150
    c.eax = c.edi;  // 0025951C mov eax, edi
    CallAt(c, 0x002482F0, 0x00259523);  // 0025951E call 0x002482F0
    CallAt(c, 0x002D7FE0, 0x00259528);  // 00259523 call 0x002D7FE0
    c.edi = Pop(c);  // 00259528 pop edi
    c.ebx = Pop(c);  // 00259529 pop ebx
    return Ret(c);  // 0025952A ret
}

// Actor_GetProneBlend (002AD770): the actor's blend into or out of prone at a time, from its prone timers (in: ESI,
// ECX)
void Actor_GetProneBlend(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esi + 0x4u);  // 002AD770 mov edx, [esi+0x04]
    if (c.edx != 0) {  // 002AD775 jz 0x002AD7E7
        c.eax = R32(c.esi + 0x8u);  // 002AD777 mov eax, [esi+0x08]
        ua = c.eax;
        if (c.eax != 0) {  // 002AD77C jz 0x002AD7DE
            Push(c, c.ebx);  // 002AD77E push ebx
            if (int32_t(ua) < 0) {  // 002AD77F jnl 0x002AD7B6
                c.ebx = c.edx;  // 002AD781 mov ebx, edx
                c.ebx = c.ebx - c.eax;  // 002AD783 sub ebx, eax
                if (int32_t(c.ebx) < int32_t(c.ecx)) {  // 002AD787 jnl 0x002AD795
                    c.xmm[0] = X86Xmm{};  // 002AD789 xorps xmm0, xmm0
                    W32(c.esi + 0x4u, 0x0u);  // 002AD78C mov dword ptr [esi+0x04], 0x00
                    c.ebx = Pop(c);  // 002AD793 pop ebx
                    return Ret(c);  // 002AD794 ret
                }
                c.ecx = c.ecx - c.edx;  // 002AD795 sub ecx, edx
                c.eax = 0u - c.eax;  // 002AD797 neg eax
                c.xmm[1].f[0] = float(int32_t(c.eax));  // 002AD799 cvtsi2ss xmm1, eax
                c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002AD79D cvtsi2ss xmm0, ecx
                c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002AD7A1 divss xmm0, xmm1
                LoadSS(c, 1, R32(0x83EB20u));  // 002AD7A5 movss xmm1, dword ptr [0x0083EB20]
                c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002AD7AD subss xmm1, xmm0
                c.xmm[0] = c.xmm[1];  // 002AD7B1 movaps xmm0, xmm1
                c.ebx = Pop(c);  // 002AD7B4 pop ebx
                return Ret(c);  // 002AD7B5 ret
            }
            c.ebx = c.eax + c.edx * 1;  // 002AD7B6 lea ebx, [eax+edx*1]
            if (int32_t(c.ebx) < int32_t(c.ecx)) {  // 002AD7BB jnl 0x002AD7CE
                LoadSS(c, 0, R32(0x83EB20u));  // 002AD7BD movss xmm0, dword ptr [0x0083EB20]
                W32(c.esi + 0x8u, 0x0u);  // 002AD7C5 mov dword ptr [esi+0x08], 0x00
                c.ebx = Pop(c);  // 002AD7CC pop ebx
                return Ret(c);  // 002AD7CD ret
            }
            c.ecx = c.ecx - c.edx;  // 002AD7CE sub ecx, edx
            c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002AD7D0 cvtsi2ss xmm0, ecx
            c.xmm[1].f[0] = float(int32_t(c.eax));  // 002AD7D4 cvtsi2ss xmm1, eax
            c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002AD7D8 divss xmm0, xmm1
            c.ebx = Pop(c);  // 002AD7DC pop ebx
            return Ret(c);  // 002AD7DD ret
        }
        LoadSS(c, 0, R32(0x83EB20u));  // 002AD7DE movss xmm0, dword ptr [0x0083EB20]
        return Ret(c);  // 002AD7E6 ret
    }
    c.xmm[0] = X86Xmm{};  // 002AD7E7 xorps xmm0, xmm0
    return Ret(c);  // 002AD7EA ret
}

// PathNodeTree_ScanAvailableInDepthRange (002B9290): the available path nodes of the tree in a depth range (in: EAX)
void PathNodeTree_ScanAvailableInDepthRange(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 002B9290 sub esp, 0x10
    c.ecx = R32(c.esp + 0x14u);  // 002B9293 mov ecx, [esp+0x14]
    c.ecx = R32(c.ecx + 0x194u);  // 002B9297 mov ecx, [ecx+0x194]
    c.edx = R32(c.ecx + 0x8u);  // 002B929D mov edx, [ecx+0x08]
    Push(c, c.ebp);  // 002B92A0 push ebp
    Push(c, c.esi);  // 002B92A1 push esi
    c.esi = 0u;  // 002B92A2 xor esi, esi
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x8u, c.esi);  // 002B92A6 mov [esp+0x08], esi
    c.ebp = 0x7FFFFFFFu;  // 002B92AA mov ebp, 0x7FFFFFFF
    W32(c.esp + 0xCu, c.eax);  // 002B92AF mov [esp+0x0C], eax
    W32(c.esp + 0x14u, c.edx);  // 002B92B3 mov [esp+0x14], edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002B9374;  // 002B92B7 jnl 0x002B9374
    c.ecx = R32(c.ecx + 0x14u);  // 002B92BD mov ecx, [ecx+0x14]
    c.eax = c.ecx + c.eax * 2;  // 002B92C0 lea eax, [ecx+eax*2]
    Push(c, c.ebx);  // 002B92C3 push ebx
    W32(c.esp + 0x14u, c.eax);  // 002B92C4 mov [esp+0x14], eax
    Push(c, c.edi);  // 002B92C8 push edi
    // 002B92C9 lea esp, [esp] (filler)
loc_002B92D0:
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 002B92D0 mov ax, word ptr [eax]
    c.esi = R32(c.esp + 0x24u);  // 002B92D3 mov esi, [esp+0x24]
    c.ecx = 0u;  // 002B92D7 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002B92D9 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002B92DC shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002B92E0 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002B92E1 movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 002B92E4 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == 0) goto loc_002B934A;  // 002B92EA jz 0x002B934A
    c.edi = R32(c.ecx + 0x10u);  // 002B92EC mov edi, [ecx+0x10]
    c.ecx = R32(c.esp + 0x30u);  // 002B92EF mov ecx, [esp+0x30]
    c.eax = c.eax & 0x1FFu;  // 002B92F3 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002B92F8 shl eax, 0x07
    c.eax = c.eax + c.edi;  // 002B92FB add eax, edi
    c.ebx = c.eax;  // 002B92FD mov ebx, eax
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x5Cu)));  // 002B92FF mov ax, word ptr [ebx+0x5C]
    if ((c.eax & 0xFFFF) != uint32_t(R16(c.ecx + 0x5Cu))) goto loc_002B9366;  // 002B9307 jnz 0x002B9366
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));  // 002B9309 movsx edi, word ptr [ebx+0x5E]
    c.esi = R32(c.esp + 0x28u);  // 002B930D mov esi, [esp+0x28]
    if (int32_t(c.edi) < int32_t(c.esi)) {  // 002B9313 jnl 0x002B9319
        c.esi = c.esi - c.edi;  // 002B9315 sub esi, edi
        goto loc_002B9325;  // 002B9317 jmp 0x002B9325
    }
    c.eax = R32(c.esp + 0x2Cu);  // 002B9319 mov eax, [esp+0x2C]
    if (int32_t(c.edi) <= int32_t(c.eax)) goto loc_002B934A;  // 002B931F jle 0x002B934A
    c.esi = c.edi;  // 002B9321 mov esi, edi
    c.esi = c.esi - c.eax;  // 002B9323 sub esi, eax
loc_002B9325:
    if (int32_t(c.esi) > int32_t(c.ebp)) goto loc_002B934A;  // 002B9327 jnle 0x002B934A
    c.edx = R32(c.esp + 0x34u);  // 002B9329 mov edx, [esp+0x34]
    Push(c, c.edx);  // 002B932D push edx
    CallAt(c, 0x002B1240, 0x002B9333);  // 002B932E call 0x002B1240
    c.esp = c.esp + 0x4u;  // 002B9333 add esp, 0x04
    if (c.eax != 0) {  // 002B9338 jz 0x002B9346
        ua = R32(c.esp + 0x2Cu); ub = c.edi;
        c.ebp = c.esi;  // 002B933E mov ebp, esi
        W32(c.esp + 0x10u, c.ebx);  // 002B9340 mov [esp+0x10], ebx
        if (int32_t(ua) < int32_t(ub)) goto loc_002B9366;  // 002B9344 jl 0x002B9366
    }
    c.edx = R32(c.esp + 0x1Cu);  // 002B9346 mov edx, [esp+0x1C]
loc_002B934A:
    c.ecx = R32(c.esp + 0x14u);  // 002B934A mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 002B934E mov eax, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 002B9352 inc ecx
    c.eax = c.eax + 0x2u;  // 002B9353 add eax, 0x02
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x14u, c.ecx);  // 002B9358 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.eax);  // 002B935C mov [esp+0x18], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002B92D0;  // 002B9360 jl 0x002B92D0
loc_002B9366:
    c.eax = R32(c.esp + 0x10u);  // 002B9366 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 002B936A pop edi
    c.ebx = Pop(c);  // 002B936B pop ebx
    c.esi = Pop(c);  // 002B936C pop esi
    c.ebp = Pop(c);  // 002B936D pop ebp
    c.esp = c.esp + 0x10u;  // 002B936E add esp, 0x10
    return Ret(c, 0x14);  // 002B9371 ret 0x14
loc_002B9374:
    c.eax = c.esi;  // 002B9374 mov eax, esi
    c.esi = Pop(c);  // 002B9376 pop esi
    c.ebp = Pop(c);  // 002B9377 pop ebp
    c.esp = c.esp + 0x10u;  // 002B9378 add esp, 0x10
    return Ret(c, 0x14);  // 002B937B ret 0x14
}

// PathNodeTree_FindAvailableAncestor (002B9380): the nearest available ancestor of a path node in the tree (in: EAX,
// EDX, EDI)
void PathNodeTree_FindAvailableAncestor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 002B9380 push ebx
    c.ebx = c.eax;  // 002B9381 mov ebx, eax
    ua = c.ebx;
    Push(c, c.ebp);  // 002B9385 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002B9386 mov ebp, [esp+0x0C]
    if (ua == 0) goto loc_002B945E;  // 002B938A jz 0x002B945E
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));  // 002B9390 movsx eax, word ptr [ebx+0x5E]
    if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_002B93F7;  // 002B9396 jle 0x002B93F7
    c.ecx = R32(0x95F4F4u);  // 002B9398 mov ecx, [0x0095F4F4]
    // 002B939E mov edi, edi (filler)
loc_002B93A0:
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x60u)));  // 002B93A0 mov ax, word ptr [ebx+0x60]
    if ((c.eax & 0xFFFF) == 0) goto loc_002B945E;  // 002B93A7 jz 0x002B945E
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002B945E;  // 002B93B1 jz 0x002B945E
    SetLow16(c.ebx, (c.eax & 0xFFFF));  // 002B93B7 mov bx, ax
    if ((c.ebx & 0xFFFF) != 0) {  // 002B93BD jz 0x002B93C6
        if ((c.ebx & 0xFFFF) != 0xFFFFu) goto loc_002B93CA;  // 002B93C4 jnz 0x002B93CA
    }
    c.ebx = 0u;  // 002B93C6 xor ebx, ebx
    goto loc_002B93EF;  // 002B93C8 jmp 0x002B93EF
loc_002B93CA:
    c.eax = 0u;  // 002B93CA xor eax, eax
    SetLow16(c.eax, (c.ebx & 0xFFFF));  // 002B93CC mov ax, bx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 002B93CF shr ax, 0x09
    c.eax = c.eax - 1u;  // 002B93D3 dec eax
    c.eax = (c.eax & 0xFFFF);  // 002B93D4 movzx eax, ax
    c.eax = R32(c.ecx + c.eax * 4 + 0x8u);  // 002B93D7 mov eax, [ecx+eax*4+0x08]
    if (c.eax == 0) {  // 002B93DD jnz 0x002B93E3
        c.ebx = 0u;  // 002B93DF xor ebx, ebx
        goto loc_002B93EF;  // 002B93E1 jmp 0x002B93EF
    }
    c.ebx = c.ebx & 0x1FFu;  // 002B93E3 and ebx, 0x1FF
    c.ebx = c.ebx << 7u;  // 002B93E9 shl ebx, 0x07
    c.ebx = c.ebx + R32(c.eax + 0x10u);  // 002B93EC add ebx, [eax+0x10]
loc_002B93EF:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));  // 002B93EF movsx eax, word ptr [ebx+0x5E]
    if (int32_t(c.eax) > int32_t(c.edx)) goto loc_002B93A0;  // 002B93F5 jnle 0x002B93A0
loc_002B93F7:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));  // 002B93F7 movsx ecx, word ptr [ebx+0x5E]
    if (int32_t(c.ecx) < int32_t(c.edi)) goto loc_002B945E;  // 002B93FD jl 0x002B945E
loc_002B9400:
    Push(c, c.ebp);  // 002B9400 push ebp
    CallAt(c, 0x002B1240, 0x002B9406);  // 002B9401 call 0x002B1240
    c.esp = c.esp + 0x4u;  // 002B9406 add esp, 0x04
    if (c.eax != 0) goto loc_002B9465;  // 002B940B jnz 0x002B9465
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x60u)));  // 002B940D mov ax, word ptr [ebx+0x60]
    if ((c.eax & 0xFFFF) == 0) goto loc_002B945E;  // 002B9414 jz 0x002B945E
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002B945E;  // 002B941A jz 0x002B945E
    SetLow16(c.ebx, (c.eax & 0xFFFF));  // 002B941C mov bx, ax
    if ((c.ebx & 0xFFFF) != 0) {  // 002B9422 jz 0x002B942B
        if ((c.ebx & 0xFFFF) != 0xFFFFu) goto loc_002B942F;  // 002B9429 jnz 0x002B942F
    }
    c.ebx = 0u;  // 002B942B xor ebx, ebx
    goto loc_002B9456;  // 002B942D jmp 0x002B9456
loc_002B942F:
    c.edx = 0u;  // 002B942F xor edx, edx
    SetLow16(c.edx, (c.ebx & 0xFFFF));  // 002B9431 mov dx, bx
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);  // 002B9434 shr dx, 0x09
    c.edx = c.edx - 1u;  // 002B9438 dec edx
    c.eax = (c.edx & 0xFFFF);  // 002B9439 movzx eax, dx
    c.eax = R32(c.esi + c.eax * 4 + 0x8u);  // 002B943C mov eax, [esi+eax*4+0x08]
    if (c.eax == 0) {  // 002B9442 jnz 0x002B9448
        c.ebx = 0u;  // 002B9444 xor ebx, ebx
        goto loc_002B9456;  // 002B9446 jmp 0x002B9456
    }
    c.ecx = R32(c.eax + 0x10u);  // 002B9448 mov ecx, [eax+0x10]
    c.ebx = c.ebx & 0x1FFu;  // 002B944B and ebx, 0x1FF
    c.ebx = c.ebx << 7u;  // 002B9451 shl ebx, 0x07
    c.ebx = c.ebx + c.ecx;  // 002B9454 add ebx, ecx
loc_002B9456:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));  // 002B9456 movsx eax, word ptr [ebx+0x5E]
    if (int32_t(c.eax) >= int32_t(c.edi)) goto loc_002B9400;  // 002B945C jnl 0x002B9400
loc_002B945E:
    c.ebp = Pop(c);  // 002B945E pop ebp
    c.eax = 0u;  // 002B945F xor eax, eax
    c.ebx = Pop(c);  // 002B9461 pop ebx
    return Ret(c, 0x4);  // 002B9462 ret 0x04
loc_002B9465:
    c.ebp = Pop(c);  // 002B9465 pop ebp
    c.eax = c.ebx;  // 002B9466 mov eax, ebx
    c.ebx = Pop(c);  // 002B9468 pop ebx
    return Ret(c, 0x4);  // 002B9469 ret 0x04
}

// PathNodeTree_PickAvailableDescendant_r (002B9530): an available descendant of a path node in the tree (in: ECX)
void PathNodeTree_PickAvailableDescendant_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x20u;  // 002B9530 sub esp, 0x20
    Push(c, c.ebp);  // 002B9533 push ebp
    Push(c, c.esi);  // 002B9534 push esi
    c.esi = R32(c.esp + 0x34u);  // 002B9535 mov esi, [esp+0x34]
    Push(c, c.edi);  // 002B9539 push edi
    c.edi = c.ecx;  // 002B953A mov edi, ecx
    c.edx = R32(c.edi + 0x194u);  // 002B953C mov edx, [edi+0x194]
    c.eax = R32(c.edx + 0x14u);  // 002B9542 mov eax, [edx+0x14]
    c.eax = uint32_t(R16(c.eax + c.esi * 2));  // 002B9545 movzx eax, word ptr [eax+esi*2]
    c.ecx = 0u;  // 002B9549 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002B954B mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002B954E shr cx, 0x09
    c.ebp = 0u;  // 002B9552 xor ebp, ebp
    W32(c.esp + 0x18u, c.edi);  // 002B9554 mov [esp+0x18], edi
    W32(c.esp + 0x24u, c.eax);  // 002B9558 mov [esp+0x24], eax
    c.ecx = c.ecx - 1u;  // 002B955C dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002B955D movzx ecx, cx
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);  // 002B9560 mov ecx, [edi+ecx*4+0x08]
    if (c.ecx == c.ebp) {  // 002B9566 jnz 0x002B9573
        c.edi = Pop(c);  // 002B9568 pop edi
        c.esi = Pop(c);  // 002B9569 pop esi
        c.eax = 0u;  // 002B956A xor eax, eax
        c.ebp = Pop(c);  // 002B956C pop ebp
        c.esp = c.esp + 0x20u;  // 002B956D add esp, 0x20
        return Ret(c, 0x10);  // 002B9570 ret 0x10
    }
    c.eax = c.eax & 0x1FFu;  // 002B9573 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002B9578 shl eax, 0x07
    Push(c, c.ebx);  // 002B957B push ebx
    c.ebx = R32(c.ecx + 0x10u);  // 002B957C mov ebx, [ecx+0x10]
    SetLow16(c.ecx, uint32_t(R16(c.eax + c.ebx * 1 + 0x5Cu)));  // 002B957F mov cx, word ptr [eax+ebx*1+0x5C]
    c.eax = c.eax + c.ebx;  // 002B9584 add eax, ebx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x5Eu)))));  // 002B9586 movsx eax, word ptr [eax+0x5E]
    c.ebx = R32(c.esp + 0x38u);  // 002B958A mov ebx, [esp+0x38]
    c.eax = c.eax + 1u;  // 002B958E inc eax
    ua = c.ebx; ub = c.eax;
    W16(c.esp + 0x24u, uint16_t((c.ecx & 0xFFFF)));  // 002B9591 mov word ptr [esp+0x24], cx
    W32(c.esp + 0x14u, c.ebx);  // 002B9596 mov [esp+0x14], ebx
    if (int32_t(ua) >= int32_t(ub)) {  // 002B959A jl 0x002B95A0
        W32(c.esp + 0x14u, c.eax);  // 002B959C mov [esp+0x14], eax
    }
    c.edx = R32(c.edx + 0x8u);  // 002B95A0 mov edx, [edx+0x08]
    c.esi = c.esi + 1u;  // 002B95A3 inc esi
    ua = c.esi; ub = c.edx;
    W32(c.esp + 0x18u, c.ebp);  // 002B95A6 mov [esp+0x18], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 002B95AA mov [esp+0x3C], ebp
    W32(c.esp + 0x2Cu, c.edx);  // 002B95AE mov [esp+0x2C], edx
    W32(c.esp + 0x10u, c.esi);  // 002B95B2 mov [esp+0x10], esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002B96AB;  // 002B95B6 jnl 0x002B96AB
    // 002B95BC lea esp, [esp] (filler)
loc_002B95C0:
    c.edx = R32(c.edi + 0x194u);  // 002B95C0 mov edx, [edi+0x194]
    c.eax = R32(c.edx + 0x14u);  // 002B95C6 mov eax, [edx+0x14]
    c.eax = uint32_t(R16(c.eax + c.esi * 2));  // 002B95C9 movzx eax, word ptr [eax+esi*2]
    W16(c.esp + 0x20u, uint16_t((c.eax & 0xFFFF)));  // 002B95CD mov word ptr [esp+0x20], ax
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 002B95D2 shr ax, 0x09
    c.eax = c.eax - 1u;  // 002B95D6 dec eax
    c.ecx = (c.eax & 0xFFFF);  // 002B95D7 movzx ecx, ax
    c.eax = R32(c.edi + c.ecx * 4 + 0x8u);  // 002B95DA mov eax, [edi+ecx*4+0x08]
    if (c.eax == 0) goto loc_002B969A;  // 002B95E0 jz 0x002B969A
    c.ebp = R32(c.esp + 0x20u);  // 002B95E6 mov ebp, [esp+0x20]
    c.ecx = R32(c.eax + 0x10u);  // 002B95EA mov ecx, [eax+0x10]
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x24u)));  // 002B95ED mov dx, word ptr [esp+0x24]
    c.ebp = c.ebp & 0x1FFu;  // 002B95F2 and ebp, 0x1FF
    c.ebp = c.ebp << 7u;  // 002B95F8 shl ebp, 0x07
    c.ebp = c.ebp + c.ecx;  // 002B95FB add ebp, ecx
    if (uint32_t(R16(c.ebp + 0x5Cu)) != (c.edx & 0xFFFF)) goto loc_002B96AB;  // 002B9601 jnz 0x002B96AB
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x5Eu)))));  // 002B9607 movsx eax, word ptr [ebp+0x5E]
    if (int32_t(c.eax) > int32_t(R32(c.esp + 0x14u))) goto loc_002B96AB;  // 002B960F jnle 0x002B96AB
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x28u)));  // 002B9615 mov cx, word ptr [esp+0x28]
    if ((c.ecx & 0xFFFF) != uint32_t(R16(c.ebp + 0x60u))) goto loc_002B969A;  // 002B961E jnz 0x002B969A
    if (int32_t(c.eax) >= int32_t(c.ebx)) goto loc_002B9656;  // 002B9622 jnl 0x002B9656
    c.edx = R32(c.esp + 0x40u);  // 002B9624 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x34u);  // 002B9628 mov eax, [esp+0x34]
    Push(c, c.edx);  // 002B962C push edx
    Push(c, c.esi);  // 002B962D push esi
    Push(c, c.ebx);  // 002B962E push ebx
    Push(c, c.eax);  // 002B962F push eax
    c.ecx = c.edi;  // 002B9630 mov ecx, edi
    CallAt(c, 0x002B9530, 0x002B9637);  // 002B9632 call 0x002B9530
    if (c.eax == 0) goto loc_002B9656;  // 002B9639 jz 0x002B9656
    c.ebx = c.esp + 0x18u;  // 002B963B lea ebx, [esp+0x18]
    c.edi = c.esp + 0x3Cu;  // 002B963F lea edi, [esp+0x3C]
    c.esi = c.eax;  // 002B9643 mov esi, eax
    CallAt(c, 0x002A9D70, 0x002B964A);  // 002B9645 call 0x002A9D70
    c.edi = R32(c.esp + 0x1Cu);  // 002B964A mov edi, [esp+0x1C]
    c.esi = R32(c.esp + 0x10u);  // 002B964E mov esi, [esp+0x10]
    c.ebx = R32(c.esp + 0x38u);  // 002B9652 mov ebx, [esp+0x38]
loc_002B9656:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x5Eu)))));  // 002B9656 movsx eax, word ptr [ebp+0x5E]
    if (c.eax != c.ebx) {  // 002B965C jz 0x002B966C
        c.ecx = R32(c.esp + 0x3Cu);  // 002B965E mov ecx, [esp+0x3C]
        if (c.ecx != 0) goto loc_002B969A;  // 002B9664 jnz 0x002B969A
        if (int32_t(c.eax) < int32_t(R32(c.esp + 0x34u))) goto loc_002B969A;  // 002B966A jl 0x002B969A
    }
    c.ecx = R32(c.esp + 0x40u);  // 002B966C mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 002B9670 push ecx
    c.ebx = c.ebp;  // 002B9671 mov ebx, ebp
    CallAt(c, 0x002B1240, 0x002B9678);  // 002B9673 call 0x002B1240
    c.esp = c.esp + 0x4u;  // 002B9678 add esp, 0x04
    if (c.eax != 0) {  // 002B967D jz 0x002B9696
        c.ebx = c.esp + 0x18u;  // 002B967F lea ebx, [esp+0x18]
        c.edi = c.esp + 0x3Cu;  // 002B9683 lea edi, [esp+0x3C]
        c.esi = c.ebp;  // 002B9687 mov esi, ebp
        CallAt(c, 0x002A9D70, 0x002B968E);  // 002B9689 call 0x002A9D70
        c.edi = R32(c.esp + 0x1Cu);  // 002B968E mov edi, [esp+0x1C]
        c.esi = R32(c.esp + 0x10u);  // 002B9692 mov esi, [esp+0x10]
    }
    c.ebx = R32(c.esp + 0x38u);  // 002B9696 mov ebx, [esp+0x38]
loc_002B969A:
    c.eax = R32(c.esp + 0x2Cu);  // 002B969A mov eax, [esp+0x2C]
    c.esi = c.esi + 1u;  // 002B969E inc esi
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, c.esi);  // 002B96A1 mov [esp+0x10], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_002B95C0;  // 002B96A5 jl 0x002B95C0
loc_002B96AB:
    c.eax = R32(c.esp + 0x3Cu);  // 002B96AB mov eax, [esp+0x3C]
    c.ebx = Pop(c);  // 002B96AF pop ebx
    c.edi = Pop(c);  // 002B96B0 pop edi
    c.esi = Pop(c);  // 002B96B1 pop esi
    c.ebp = Pop(c);  // 002B96B2 pop ebp
    c.esp = c.esp + 0x20u;  // 002B96B3 add esp, 0x20
    return Ret(c, 0x10);  // 002B96B6 ret 0x10
}

// Path_RecordDisconnectedLink (002B9740): a disconnected link between two path nodes recorded and disabled both ways
// (in: EAX, EDI)
void Path_RecordDisconnectedLink(X86Context& c) {
    Push(c, c.ebx);  // 002B9740 push ebx
    Push(c, c.ebp);  // 002B9741 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002B9742 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002B9746 push esi
    c.esi = c.eax;  // 002B9747 mov esi, eax
    c.eax = R32(c.esi + 0x194u);  // 002B9749 mov eax, [esi+0x194]
    c.edx = R32(c.eax + 0x10u);  // 002B974F mov edx, [eax+0x10]
    Push(c, c.edi);  // 002B9752 push edi
    SetLow16(c.edi, uint32_t(R16(c.edx + 0x6u)));  // 002B9753 mov di, word ptr [edx+0x06]
    if ((c.edi & 0xFFFF) == 0) {  // 002B975A jnz 0x002B976B
        Push(c, 0x8339ACu);  // 002B975C push 0x8339AC
        Push(c, 0x1u);  // 002B9761 push 0x01
        CallAt(c, 0x002938F0, 0x002B9768);  // 002B9763 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002B9768 add esp, 0x08
    }
    c.eax = R32(c.esi + 0x194u);  // 002B976B mov eax, [esi+0x194]
    c.ebx = R32(c.eax + 0x10u);  // 002B9771 mov ebx, [eax+0x10]
    c.edx = (c.edi & 0xFFFF);  // 002B9774 movzx edx, di
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.edx * 8 + 0x6u)));  // 002B9777 mov ax, word ptr [ebx+edx*8+0x06]
    c.edx = c.ebx + c.edx * 8;  // 002B977C lea edx, [ebx+edx*8]
    W16(c.ebx + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 002B977F mov word ptr [ebx+0x06], ax
    c.ebx = R32(c.esi + 0x194u);  // 002B9783 mov ebx, [esi+0x194]
    c.ebx = R32(c.ebx + 0x10u);  // 002B9789 mov ebx, [ebx+0x10]
    c.eax = uint32_t(R16(c.edx + 0x6u));  // 002B978C movzx eax, word ptr [edx+0x06]
    W16(c.ebx + c.eax * 8 + 0x4u, uint16_t(0x0u));  // 002B9790 mov word ptr [ebx+eax*8+0x04], 0x00
    c.eax = R32(c.esp + 0x18u);  // 002B9797 mov eax, [esp+0x18]
    SetLow16(c.ebx, uint32_t(R16(c.eax)));  // 002B979B mov bx, word ptr [eax]
    W16(c.edx, uint16_t((c.ebx & 0xFFFF)));  // 002B979E mov word ptr [edx], bx
    SetLow16(c.ebx, uint32_t(R16(c.ecx)));  // 002B97A1 mov bx, word ptr [ecx]
    W16(c.edx + 0x2u, uint16_t((c.ebx & 0xFFFF)));  // 002B97A4 mov word ptr [edx+0x02], bx
    SetLow16(c.ebx, uint32_t(R16(c.ebp + 0x410u)));  // 002B97A8 mov bx, word ptr [ebp+0x410]
    if ((c.ebx & 0xFFFF) == 0) {  // 002B97B2 jnz 0x002B97CF
        W16(c.ebp + 0x410u, uint16_t((c.edi & 0xFFFF)));  // 002B97B4 mov word ptr [ebp+0x410], di
        W16(c.edx + 0x6u, uint16_t((c.edi & 0xFFFF)));  // 002B97BB mov word ptr [edx+0x06], di
        W16(c.edx + 0x4u, uint16_t((c.edi & 0xFFFF)));  // 002B97BF mov word ptr [edx+0x04], di
        CallAt(c, 0x002B0C10, 0x002B97C8);  // 002B97C3 call 0x002B0C10
        c.edi = Pop(c);  // 002B97C8 pop edi
        c.esi = Pop(c);  // 002B97C9 pop esi
        c.ebp = Pop(c);  // 002B97CA pop ebp
        c.ebx = Pop(c);  // 002B97CB pop ebx
        return Ret(c, 0x8);  // 002B97CC ret 0x08
    }
    W16(c.edx + 0x4u, uint16_t((c.ebx & 0xFFFF)));  // 002B97CF mov word ptr [edx+0x04], bx
    c.ebx = uint32_t(R16(c.ebp + 0x410u));  // 002B97D3 movzx ebx, word ptr [ebp+0x410]
    c.ebp = R32(c.esi + 0x194u);  // 002B97DA mov ebp, [esi+0x194]
    c.ebp = R32(c.ebp + 0x10u);  // 002B97E0 mov ebp, [ebp+0x10]
    SetLow16(c.ebx, uint32_t(R16(c.ebp + c.ebx * 8 + 0x6u)));  // 002B97E3 mov bx, word ptr [ebp+ebx*8+0x06]
    W16(c.edx + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 002B97E8 mov word ptr [edx+0x06], bx
    c.ebp = R32(c.esi + 0x194u);  // 002B97EC mov ebp, [esi+0x194]
    c.ebp = R32(c.ebp + 0x10u);  // 002B97F2 mov ebp, [ebp+0x10]
    c.ebx = (c.ebx & 0xFFFF);  // 002B97F5 movzx ebx, bx
    W16(c.ebp + c.ebx * 8 + 0x4u, uint16_t((c.edi & 0xFFFF)));  // 002B97F8 mov word ptr [ebp+ebx*8+0x04], di
    c.esi = R32(c.esi + 0x194u);  // 002B97FD mov esi, [esi+0x194]
    c.edx = uint32_t(R16(c.edx + 0x4u));  // 002B9803 movzx edx, word ptr [edx+0x04]
    c.esi = R32(c.esi + 0x10u);  // 002B9807 mov esi, [esi+0x10]
    W16(c.esi + c.edx * 8 + 0x6u, uint16_t((c.edi & 0xFFFF)));  // 002B980A mov word ptr [esi+edx*8+0x06], di
    CallAt(c, 0x002B0C10, 0x002B9814);  // 002B980F call 0x002B0C10
    c.edi = Pop(c);  // 002B9814 pop edi
    c.esi = Pop(c);  // 002B9815 pop esi
    c.ebp = Pop(c);  // 002B9816 pop ebp
    c.ebx = Pop(c);  // 002B9817 pop ebx
    return Ret(c, 0x8);  // 002B9818 ret 0x08
}

// Path_ReleaseNode (002B9820): the node's use count (ecx+2) lowered; at zero its six bytes swapped into the free
// slot (+0x24) of the list +0x64, which is raised (in: ECX, EAX)
void Path_ReleaseNode(X86Context& c) {
    W8(c.ecx + 0x2u, uint8_t(uint32_t(R8(c.ecx + 0x2u)) - 1u));  // 002B9820 dec byte ptr [ecx+0x02]
    if (uint32_t(R8(c.ecx + 0x2u)) == 0) {  // 002B9823 jnz 0x002B986E
        Push(c, c.ebx);  // 002B9825 push ebx
        Push(c, c.ebp);  // 002B9826 push ebp
        c.ebp = R32(c.eax + 0x64u);  // 002B9827 mov ebp, [eax+0x64]
        c.edx = c.ecx;  // 002B982A mov edx, ecx
        Push(c, c.esi);  // 002B982C push esi
        c.esi = R32(c.edx);  // 002B982D mov esi, [edx]
        Push(c, c.edi);  // 002B982F push edi
        c.edi = R32(c.edx + 0x4u);  // 002B9830 mov edi, [edx+0x04]
        c.ebx = R32(c.edx + 0x8u);  // 002B9833 mov ebx, [edx+0x08]
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));  // 002B9836 movsx edx, word ptr [eax+0x24]
        c.edx = c.edx + c.edx * 2;  // 002B983A lea edx, [edx+edx*2]
        c.edx = c.ebp + c.edx * 4;  // 002B983D lea edx, [ebp+edx*4]
        c.ebp = R32(c.edx);  // 002B9841 mov ebp, [edx]
        W32(c.ecx, c.ebp);  // 002B9843 mov [ecx], ebp
        c.ebp = R32(c.edx + 0x4u);  // 002B9845 mov ebp, [edx+0x04]
        W32(c.ecx + 0x4u, c.ebp);  // 002B9848 mov [ecx+0x04], ebp
        c.edx = R32(c.edx + 0x8u);  // 002B984B mov edx, [edx+0x08]
        W32(c.ecx + 0x8u, c.edx);  // 002B984E mov [ecx+0x08], edx
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));  // 002B9851 movsx ecx, word ptr [eax+0x24]
        c.edx = R32(c.eax + 0x64u);  // 002B9855 mov edx, [eax+0x64]
        c.ecx = c.ecx + c.ecx * 2;  // 002B9858 lea ecx, [ecx+ecx*2]
        c.ecx = c.edx + c.ecx * 4;  // 002B985B lea ecx, [edx+ecx*4]
        W32(c.ecx, c.esi);  // 002B985E mov [ecx], esi
        W32(c.ecx + 0x4u, c.edi);  // 002B9860 mov [ecx+0x04], edi
        c.edi = Pop(c);  // 002B9863 pop edi
        c.esi = Pop(c);  // 002B9864 pop esi
        W32(c.ecx + 0x8u, c.ebx);  // 002B9865 mov [ecx+0x08], ebx
        W16(c.eax + 0x24u, uint16_t(uint32_t(R16(c.eax + 0x24u)) + 1u));  // 002B9868 inc word ptr [eax+0x24]
        c.ebp = Pop(c);  // 002B986C pop ebp
        c.ebx = Pop(c);  // 002B986D pop ebx
    }
    return Ret(c);  // 002B986E ret
}

// Path_ResetLinkList2048 (002B9870): the list of 2048 disconnected links reset (in: ECX)
void Path_ResetLinkList2048(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x194u);  // 002B9870 mov eax, [ecx+0x194]
    Push(c, c.edi);  // 002B9876 push edi
    c.edi = 0u;  // 002B9877 xor edi, edi
    if (c.eax == c.edi) goto loc_002B99DF;  // 002B987B jz 0x002B99DF
    Push(c, c.ebx);  // 002B9881 push ebx
    c.eax = 0u;  // 002B9882 xor eax, eax
    Push(c, c.esi);  // 002B9884 push esi
loc_002B9885:
    ua = c.eax; ub = c.edi;
    c.edx = R32(c.ecx + 0x194u);  // 002B9887 mov edx, [ecx+0x194]
    c.edx = R32(c.edx + 0x10u);  // 002B988D mov edx, [edx+0x10]
    W16(c.edx + c.eax * 8 + 0x2u, uint16_t((c.edi & 0xFFFF)));  // 002B9890 mov word ptr [edx+eax*8+0x02], di
    c.edx = R32(c.ecx + 0x194u);  // 002B9895 mov edx, [ecx+0x194]
    c.edx = R32(c.edx + 0x10u);  // 002B989B mov edx, [edx+0x10]
    W16(c.edx + c.eax * 8, uint16_t((c.edi & 0xFFFF)));  // 002B989E mov word ptr [edx+eax*8], di
    c.edx = c.eax - 0x1u;  // 002B98A2 lea edx, [eax-0x01]
    if (ua == ub) {  // 002B98A5 jnz 0x002B98AC
        c.edx = 0x7FFu;  // 002B98A7 mov edx, 0x7FF
    }
    ua = c.eax; ub = 0x7FFu;
    c.esi = R32(c.ecx + 0x194u);  // 002B98B1 mov esi, [ecx+0x194]
    c.esi = R32(c.esi + 0x10u);  // 002B98B7 mov esi, [esi+0x10]
    W16(c.esi + c.eax * 8 + 0x4u, uint16_t((c.edx & 0xFFFF)));  // 002B98BA mov word ptr [esi+eax*8+0x04], dx
    if (ua != ub) {  // 002B98BF jz 0x002B98C6
        c.edx = c.eax + 0x1u;  // 002B98C1 lea edx, [eax+0x01]
        goto loc_002B98C8;  // 002B98C4 jmp 0x002B98C8
    }
    c.edx = 0u;  // 002B98C6 xor edx, edx
loc_002B98C8:
    c.esi = R32(c.ecx + 0x194u);  // 002B98C8 mov esi, [ecx+0x194]
    c.esi = R32(c.esi + 0x10u);  // 002B98CE mov esi, [esi+0x10]
    W16(c.esi + c.eax * 8 + 0x6u, uint16_t((c.edx & 0xFFFF)));  // 002B98D1 mov word ptr [esi+eax*8+0x06], dx
    c.edx = R32(c.ecx + 0x194u);  // 002B98D6 mov edx, [ecx+0x194]
    c.edx = R32(c.edx + 0x10u);  // 002B98DC mov edx, [edx+0x10]
    W16(c.edx + c.eax * 8 + 0xAu, uint16_t((c.edi & 0xFFFF)));  // 002B98DF mov word ptr [edx+eax*8+0x0A], di
    c.edx = R32(c.ecx + 0x194u);  // 002B98E4 mov edx, [ecx+0x194]
    c.edx = R32(c.edx + 0x10u);  // 002B98EA mov edx, [edx+0x10]
    W16(c.edx + c.eax * 8 + 0x8u, uint16_t((c.edi & 0xFFFF)));  // 002B98ED mov word ptr [edx+eax*8+0x08], di
    c.edx = c.eax + 0x1u;  // 002B98F2 lea edx, [eax+0x01]
    ua = c.edx; ub = c.edi;
    c.esi = c.eax;  // 002B98F7 mov esi, eax
    if (ua == ub) {  // 002B98F9 jnz 0x002B9900
        c.esi = 0x7FFu;  // 002B98FB mov esi, 0x7FF
    }
    ua = c.edx; ub = 0x7FFu;
    c.ebx = R32(c.ecx + 0x194u);  // 002B9906 mov ebx, [ecx+0x194]
    c.ebx = R32(c.ebx + 0x10u);  // 002B990C mov ebx, [ebx+0x10]
    W16(c.ebx + c.eax * 8 + 0xCu, uint16_t((c.esi & 0xFFFF)));  // 002B990F mov word ptr [ebx+eax*8+0x0C], si
    if (ua != ub) {  // 002B9914 jz 0x002B991B
        c.esi = c.eax + 0x2u;  // 002B9916 lea esi, [eax+0x02]
        goto loc_002B991D;  // 002B9919 jmp 0x002B991D
    }
    c.esi = 0u;  // 002B991B xor esi, esi
loc_002B991D:
    c.ebx = R32(c.ecx + 0x194u);  // 002B991D mov ebx, [ecx+0x194]
    c.ebx = R32(c.ebx + 0x10u);  // 002B9923 mov ebx, [ebx+0x10]
    W16(c.ebx + c.eax * 8 + 0xEu, uint16_t((c.esi & 0xFFFF)));  // 002B9926 mov word ptr [ebx+eax*8+0x0E], si
    c.esi = R32(c.ecx + 0x194u);  // 002B992B mov esi, [ecx+0x194]
    c.esi = R32(c.esi + 0x10u);  // 002B9931 mov esi, [esi+0x10]
    W16(c.esi + c.eax * 8 + 0x12u, uint16_t((c.edi & 0xFFFF)));  // 002B9934 mov word ptr [esi+eax*8+0x12], di
    c.ebx = R32(c.ecx + 0x194u);  // 002B9939 mov ebx, [ecx+0x194]
    c.ebx = R32(c.ebx + 0x10u);  // 002B993F mov ebx, [ebx+0x10]
    c.esi = c.eax + 0x2u;  // 002B9942 lea esi, [eax+0x02]
    ua = c.esi; ub = c.edi;
    W16(c.ebx + c.esi * 8, uint16_t((c.edi & 0xFFFF)));  // 002B9947 mov word ptr [ebx+esi*8], di
    if (ua == ub) {  // 002B994B jnz 0x002B9952
        c.edx = 0x7FFu;  // 002B994D mov edx, 0x7FF
    }
    ua = c.esi; ub = 0x7FFu;
    c.ebx = R32(c.ecx + 0x194u);  // 002B9958 mov ebx, [ecx+0x194]
    c.ebx = R32(c.ebx + 0x10u);  // 002B995E mov ebx, [ebx+0x10]
    W16(c.ebx + c.eax * 8 + 0x14u, uint16_t((c.edx & 0xFFFF)));  // 002B9961 mov word ptr [ebx+eax*8+0x14], dx
    if (ua != ub) {  // 002B9966 jz 0x002B996D
        c.edx = c.eax + 0x3u;  // 002B9968 lea edx, [eax+0x03]
        goto loc_002B996F;  // 002B996B jmp 0x002B996F
    }
    c.edx = 0u;  // 002B996D xor edx, edx
loc_002B996F:
    c.ebx = R32(c.ecx + 0x194u);  // 002B996F mov ebx, [ecx+0x194]
    c.ebx = R32(c.ebx + 0x10u);  // 002B9975 mov ebx, [ebx+0x10]
    W16(c.ebx + c.eax * 8 + 0x16u, uint16_t((c.edx & 0xFFFF)));  // 002B9978 mov word ptr [ebx+eax*8+0x16], dx
    c.edx = R32(c.ecx + 0x194u);  // 002B997D mov edx, [ecx+0x194]
    c.edx = R32(c.edx + 0x10u);  // 002B9983 mov edx, [edx+0x10]
    W16(c.edx + c.eax * 8 + 0x1Au, uint16_t((c.edi & 0xFFFF)));  // 002B9986 mov word ptr [edx+eax*8+0x1A], di
    c.ebx = R32(c.ecx + 0x194u);  // 002B998B mov ebx, [ecx+0x194]
    c.ebx = R32(c.ebx + 0x10u);  // 002B9991 mov ebx, [ebx+0x10]
    c.edx = c.eax + 0x3u;  // 002B9994 lea edx, [eax+0x03]
    ua = c.edx; ub = c.edi;
    W16(c.ebx + c.edx * 8, uint16_t((c.edi & 0xFFFF)));  // 002B9999 mov word ptr [ebx+edx*8], di
    if (ua == ub) {  // 002B999D jnz 0x002B99A4
        c.esi = 0x7FFu;  // 002B999F mov esi, 0x7FF
    }
    ua = c.edx; ub = 0x7FFu;
    c.ebx = R32(c.ecx + 0x194u);  // 002B99AA mov ebx, [ecx+0x194]
    c.ebx = R32(c.ebx + 0x10u);  // 002B99B0 mov ebx, [ebx+0x10]
    W16(c.ebx + c.eax * 8 + 0x1Cu, uint16_t((c.esi & 0xFFFF)));  // 002B99B3 mov word ptr [ebx+eax*8+0x1C], si
    if (ua != ub) {  // 002B99B8 jz 0x002B99BF
        c.edx = c.eax + 0x4u;  // 002B99BA lea edx, [eax+0x04]
        goto loc_002B99C1;  // 002B99BD jmp 0x002B99C1
    }
    c.edx = 0u;  // 002B99BF xor edx, edx
loc_002B99C1:
    c.esi = R32(c.ecx + 0x194u);  // 002B99C1 mov esi, [ecx+0x194]
    c.esi = R32(c.esi + 0x10u);  // 002B99C7 mov esi, [esi+0x10]
    W16(c.esi + c.eax * 8 + 0x1Eu, uint16_t((c.edx & 0xFFFF)));  // 002B99CA mov word ptr [esi+eax*8+0x1E], dx
    c.eax = c.eax + 0x4u;  // 002B99CF add eax, 0x04
    if (int32_t(c.eax) < int32_t(0x800u)) goto loc_002B9885;  // 002B99D7 jl 0x002B9885
    c.esi = Pop(c);  // 002B99DD pop esi
    c.ebx = Pop(c);  // 002B99DE pop ebx
loc_002B99DF:
    c.edi = Pop(c);  // 002B99DF pop edi
    return Ret(c);  // 002B99E0 ret
}

// PathNode_GetData (002B9F50): the 128-byte record of node reference eax (9-bit offset into its group of 0x95F4F4),
// 0 for none (in: EAX)
void PathNode_GetData(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 002B9F50 mov ax, word ptr [eax]
    if ((c.eax & 0xFFFF) == 0) goto loc_002B9F79;  // 002B9F56 jz 0x002B9F79
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002B9F79;  // 002B9F5C jz 0x002B9F79
    c.edx = R32(0x95F4F4u);  // 002B9F5E mov edx, [0x0095F4F4]
    c.ecx = 0u;  // 002B9F64 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002B9F66 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002B9F69 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002B9F6D dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002B9F6E movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 002B9F71 mov ecx, [edx+ecx*4+0x08]
    if (c.ecx != 0) goto loc_002B9F7C;  // 002B9F77 jnz 0x002B9F7C
loc_002B9F79:
    c.eax = 0u;  // 002B9F79 xor eax, eax
    return Ret(c);  // 002B9F7B ret
loc_002B9F7C:
    c.edx = R32(c.ecx + 0x10u);  // 002B9F7C mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002B9F7F and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002B9F84 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 002B9F87 add eax, edx
    return Ret(c);  // 002B9F89 ret
}

// PathNode_FromHandleInTable (002B9F90)
// the path node of a 16-bit handle (block in the high 7 bits, from 1; node in the low 9) in a block table, 0 for
// none (0 or 0xffff) or a missing block
void PathNode_FromHandleInTable(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 002B9F90 mov ax, word ptr [eax]
    if ((c.eax & 0xFFFF) == 0) goto loc_002B9FB9;  // 002B9F96 jz 0x002B9FB9
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002B9FB9;  // 002B9F9C jz 0x002B9FB9
    c.edx = R32(0x95F4F4u);  // 002B9F9E mov edx, [0x0095F4F4]
    c.ecx = 0u;  // 002B9FA4 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002B9FA6 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002B9FA9 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002B9FAD dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002B9FAE movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 002B9FB1 mov ecx, [edx+ecx*4+0x08]
    if (c.ecx != 0) goto loc_002B9FBC;  // 002B9FB7 jnz 0x002B9FBC
loc_002B9FB9:
    c.eax = 0u;  // 002B9FB9 xor eax, eax
    return Ret(c);  // 002B9FBB ret
loc_002B9FBC:
    c.edx = R32(c.ecx + 0x10u);  // 002B9FBC mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002B9FBF and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002B9FC4 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 002B9FC7 add eax, edx
    return Ret(c);  // 002B9FC9 ret
}

// PathNode_GetData2 (002B9FD0): the same (a second copy) (in: EAX)
void PathNode_GetData2(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 002B9FD0 mov ax, word ptr [eax]
    if ((c.eax & 0xFFFF) == 0) goto loc_002B9FF9;  // 002B9FD6 jz 0x002B9FF9
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002B9FF9;  // 002B9FDC jz 0x002B9FF9
    c.edx = R32(0x95F4F4u);  // 002B9FDE mov edx, [0x0095F4F4]
    c.ecx = 0u;  // 002B9FE4 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002B9FE6 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002B9FE9 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002B9FED dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002B9FEE movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 002B9FF1 mov ecx, [edx+ecx*4+0x08]
    if (c.ecx != 0) goto loc_002B9FFC;  // 002B9FF7 jnz 0x002B9FFC
loc_002B9FF9:
    c.eax = 0u;  // 002B9FF9 xor eax, eax
    return Ret(c);  // 002B9FFB ret
loc_002B9FFC:
    c.edx = R32(c.ecx + 0x10u);  // 002B9FFC mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002B9FFF and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002BA004 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 002BA007 add eax, edx
    return Ret(c);  // 002BA009 ret
}

// PathNode_FromHandleInTable_002BA010 (002BA010)
// the path node of a 16-bit handle (block in the high 7 bits, from 1; node in the low 9) in a block table, 0 for
// none (0 or 0xffff) or a missing block
void PathNode_FromHandleInTable_002BA010(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 002BA010 mov ax, word ptr [eax]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BA039;  // 002BA016 jz 0x002BA039
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA039;  // 002BA01C jz 0x002BA039
    c.edx = R32(0x95F4F4u);  // 002BA01E mov edx, [0x0095F4F4]
    c.ecx = 0u;  // 002BA024 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002BA026 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002BA029 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002BA02D dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002BA02E movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 002BA031 mov ecx, [edx+ecx*4+0x08]
    if (c.ecx != 0) goto loc_002BA03C;  // 002BA037 jnz 0x002BA03C
loc_002BA039:
    c.eax = 0u;  // 002BA039 xor eax, eax
    return Ret(c);  // 002BA03B ret
loc_002BA03C:
    c.edx = R32(c.ecx + 0x10u);  // 002BA03C mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002BA03F and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002BA044 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 002BA047 add eax, edx
    return Ret(c);  // 002BA049 ret
}

// Actor_SetStanceLimitsFromNode (002BA050): the actor's allowed stances taken from its path node's spawn flags (in:
// EAX, EDX, EBX)
void Actor_SetStanceLimitsFromNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x18u)));  // 002BA050 mov ax, word ptr [eax+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BA0C3;  // 002BA057 jz 0x002BA0C3
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA0C3;  // 002BA05D jz 0x002BA0C3
    c.ecx = 0u;  // 002BA05F xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002BA061 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002BA064 shr cx, 0x09
    Push(c, c.esi);  // 002BA068 push esi
    c.esi = R32(0x95F4F4u);  // 002BA069 mov esi, [0x0095F4F4]
    c.ecx = c.ecx - 1u;  // 002BA06F dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002BA070 movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 002BA073 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == 0) goto loc_002BA0C2;  // 002BA079 jz 0x002BA0C2
    c.esi = R32(c.ecx + 0x10u);  // 002BA07B mov esi, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002BA07E and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002BA083 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 002BA086 add eax, esi
    if (c.eax == 0) goto loc_002BA0C2;  // 002BA088 jz 0x002BA0C2
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x10u) != 0) {  // 002BA08E jz 0x002BA096
        W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) | 0x1u));  // 002BA090 or byte ptr [edx+0x46], 0x01
        goto loc_002BA09A;  // 002BA094 jmp 0x002BA09A
    }
    W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) & 0xFEu));  // 002BA096 and byte ptr [edx+0x46], 0xFE
loc_002BA09A:
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x8u) != 0) {  // 002BA09E jz 0x002BA0A6
        W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) | 0x2u));  // 002BA0A0 or byte ptr [edx+0x46], 0x02
        goto loc_002BA0AA;  // 002BA0A4 jmp 0x002BA0AA
    }
    W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) & 0xFDu));  // 002BA0A6 and byte ptr [edx+0x46], 0xFD
loc_002BA0AA:
    Push(c, c.ebx);  // 002BA0AA push ebx
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x2Cu)));  // 002BA0AB mov bl, byte ptr [eax+0x2C]
    c.ecx = 0x4u;  // 002BA0AE mov ecx, 0x04
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 002BA0B5 pop ebx
    if ((ua & ub) != 0) {  // 002BA0B6 jz 0x002BA0BE
        W16(c.edx + 0x46u, uint16_t(uint32_t(R16(c.edx + 0x46u)) | (c.ecx & 0xFFFF)));  // 002BA0B8 or word ptr [edx+0x46], cx
        c.esi = Pop(c);  // 002BA0BC pop esi
        return Ret(c);  // 002BA0BD ret
    }
    W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) & 0xFBu));  // 002BA0BE and byte ptr [edx+0x46], 0xFB
loc_002BA0C2:
    c.esi = Pop(c);  // 002BA0C2 pop esi
loc_002BA0C3:
    return Ret(c);  // 002BA0C3 ret
}

// PathNode_RevokeClaim (002BA0D0): a path node's claim taken from the sentient that holds it (in: ESI)
void PathNode_RevokeClaim(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x4u);  // 002BA0D0 mov eax, [esi+0x04]
    Push(c, c.ebp);  // 002BA0D3 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002BA0D4 mov ebp, [esp+0x08]
    Push(c, c.edi);  // 002BA0D8 push edi
    c.edi = 0u;  // 002BA0D9 xor edi, edi
    if (c.eax == c.edi) goto loc_002BA0E7;  // 002BA0DD jz 0x002BA0E7
    if (R32(c.eax + 0x4u) != c.ebp) goto loc_002BA0E7;  // 002BA0E2 jnz 0x002BA0E7
    W32(c.esi + 0x4u, c.edi);  // 002BA0E4 mov [esi+0x04], edi
loc_002BA0E7:
    c.eax = R32(0x98540Cu);  // 002BA0E7 mov eax, [0x0098540C]
    c.eax = c.eax + 0x1388u;  // 002BA0EC add eax, 0x1388
    W32(c.esi + c.ebp * 4 + 0x8u, c.eax);  // 002BA0F1 mov [esi+ebp*4+0x08], eax
    if (uint32_t(R16(c.esi + 0x26u)) != (c.edi & 0xFFFF)) goto loc_002BA1B0;  // 002BA0F9 jnz 0x002BA1B0
    W32(c.esi + 0x8u, c.edi);  // 002BA0FF mov [esi+0x08], edi
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x58u)));  // 002BA102 mov ax, word ptr [esi+0x58]
    if ((c.eax & 0xFFFF) == (c.edi & 0xFFFF)) goto loc_002BA1B0;  // 002BA109 jz 0x002BA1B0
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA1B0;  // 002BA113 jz 0x002BA1B0
    ua = (c.eax & 0xFFFF); ub = (c.edi & 0xFFFF);
    c.edx = R32(0x95F4F4u);  // 002BA11C mov edx, [0x0095F4F4]
    if (ua != ub) {  // 002BA122 jz 0x002BA12A
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002BA12E;  // 002BA128 jnz 0x002BA12E
    }
    c.eax = 0u;  // 002BA12A xor eax, eax
    goto loc_002BA156;  // 002BA12C jmp 0x002BA156
loc_002BA12E:
    c.ecx = 0u;  // 002BA12E xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002BA130 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002BA133 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002BA137 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002BA138 movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 002BA13B mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == c.edi) {  // 002BA141 jnz 0x002BA147
        c.eax = 0u;  // 002BA143 xor eax, eax
        goto loc_002BA156;  // 002BA145 jmp 0x002BA156
    }
    c.eax = c.eax & 0x1FFu;  // 002BA147 and eax, 0x1FF
    Push(c, c.ebx);  // 002BA14C push ebx
    c.ebx = R32(c.ecx + 0x10u);  // 002BA14D mov ebx, [ecx+0x10]
    c.eax = c.eax << 7u;  // 002BA150 shl eax, 0x07
    c.eax = c.eax + c.ebx;  // 002BA153 add eax, ebx
    c.ebx = Pop(c);  // 002BA155 pop ebx
loc_002BA156:
    if (uint32_t(R16(c.eax + 0x26u)) != (c.edi & 0xFFFF)) goto loc_002BA177;  // 002BA15A jnz 0x002BA177
    if (int32_t(R32(c.eax + 0x8u)) >= int32_t(0x7FFFFFFFu)) goto loc_002BA177;  // 002BA163 jnl 0x002BA177
    c.ecx = R32(c.eax + 0x4u);  // 002BA165 mov ecx, [eax+0x04]
    if (c.ecx == c.edi) goto loc_002BA174;  // 002BA16A jz 0x002BA174
    if (R32(c.ecx + 0x4u) != c.ebp) goto loc_002BA174;  // 002BA16F jnz 0x002BA174
    W32(c.eax + 0x4u, c.edi);  // 002BA171 mov [eax+0x04], edi
loc_002BA174:
    W32(c.eax + 0x8u, c.edi);  // 002BA174 mov [eax+0x08], edi
loc_002BA177:
    SetLow16(c.ecx, uint32_t(R16(c.esi + 0x5Au)));  // 002BA177 mov cx, word ptr [esi+0x5A]
    ua = (c.ecx & 0xFFFF); ub = (c.edi & 0xFFFF);
    c.eax = c.esi + 0x5Au;  // 002BA17E lea eax, [esi+0x5A]
    if (ua == ub) goto loc_002BA1B0;  // 002BA181 jz 0x002BA1B0
    if ((c.ecx & 0xFFFF) == 0xFFFFu) goto loc_002BA1B0;  // 002BA188 jz 0x002BA1B0
    CallAt(c, 0x000145D0, 0x002BA18F);  // 002BA18A call 0x000145D0
    if (uint32_t(R16(c.eax + 0x26u)) != (c.edi & 0xFFFF)) goto loc_002BA1B0;  // 002BA193 jnz 0x002BA1B0
    if (int32_t(R32(c.eax + 0x8u)) >= int32_t(0x7FFFFFFFu)) goto loc_002BA1B0;  // 002BA19C jnl 0x002BA1B0
    c.ecx = R32(c.eax + 0x4u);  // 002BA19E mov ecx, [eax+0x04]
    if (c.ecx == c.edi) goto loc_002BA1AD;  // 002BA1A3 jz 0x002BA1AD
    if (R32(c.ecx + 0x4u) != c.ebp) goto loc_002BA1AD;  // 002BA1A8 jnz 0x002BA1AD
    W32(c.eax + 0x4u, c.edi);  // 002BA1AA mov [eax+0x04], edi
loc_002BA1AD:
    W32(c.eax + 0x8u, c.edi);  // 002BA1AD mov [eax+0x08], edi
loc_002BA1B0:
    c.edi = Pop(c);  // 002BA1B0 pop edi
    c.ebp = Pop(c);  // 002BA1B1 pop ebp
    return Ret(c);  // 002BA1B2 ret
}

// Sentient_ClaimNodeTimed (002BA1C0)
// a timed node claim: +8 = level time + 5 s; the linked nodes' claim counts (+0x26) drop, a node at 0 taking this
// node's claim (+4, +8)
void Sentient_ClaimNodeTimed(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x98540Cu);  // 002BA1C0 mov eax, [0x0098540C]
    c.eax = c.eax + 0x1388u;  // 002BA1C5 add eax, 0x1388
    W32(c.edx + 0x8u, c.eax);  // 002BA1CA mov [edx+0x08], eax
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x58u)));  // 002BA1CD mov ax, word ptr [edx+0x58]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BA295;  // 002BA1D4 jz 0x002BA295
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA295;  // 002BA1DE jz 0x002BA295
    ua = (c.eax & 0xFFFF);
    Push(c, c.esi);  // 002BA1E7 push esi
    c.esi = R32(0x95F4F4u);  // 002BA1E8 mov esi, [0x0095F4F4]
    if (ua != 0) {  // 002BA1EE jz 0x002BA1F6
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002BA1FA;  // 002BA1F4 jnz 0x002BA1FA
    }
    c.eax = 0u;  // 002BA1F6 xor eax, eax
    goto loc_002BA222;  // 002BA1F8 jmp 0x002BA222
loc_002BA1FA:
    c.ecx = 0u;  // 002BA1FA xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002BA1FC mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002BA1FF shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002BA203 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002BA204 movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 002BA207 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == 0) {  // 002BA20D jnz 0x002BA213
        c.eax = 0u;  // 002BA20F xor eax, eax
        goto loc_002BA222;  // 002BA211 jmp 0x002BA222
    }
    c.eax = c.eax & 0x1FFu;  // 002BA213 and eax, 0x1FF
    Push(c, c.edi);  // 002BA218 push edi
    c.edi = R32(c.ecx + 0x10u);  // 002BA219 mov edi, [ecx+0x10]
    c.eax = c.eax << 7u;  // 002BA21C shl eax, 0x07
    c.eax = c.eax + c.edi;  // 002BA21F add eax, edi
    c.edi = Pop(c);  // 002BA221 pop edi
loc_002BA222:
    W16(c.eax + 0x26u, uint16_t(uint32_t(R16(c.eax + 0x26u)) - 1u));  // 002BA222 dec word ptr [eax+0x26]
    if (uint32_t(R16(c.eax + 0x26u)) == 0x0u) {  // 002BA22B jnz 0x002BA239
        c.ecx = R32(c.edx + 0x4u);  // 002BA22D mov ecx, [edx+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 002BA230 mov [eax+0x04], ecx
        c.ecx = R32(c.edx + 0x8u);  // 002BA233 mov ecx, [edx+0x08]
        W32(c.eax + 0x8u, c.ecx);  // 002BA236 mov [eax+0x08], ecx
    }
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x5Au)));  // 002BA239 mov ax, word ptr [edx+0x5A]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BA294;  // 002BA240 jz 0x002BA294
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA294;  // 002BA246 jz 0x002BA294
    if ((c.eax & 0xFFFF) != 0) {  // 002BA24B jz 0x002BA253
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002BA257;  // 002BA251 jnz 0x002BA257
    }
    c.eax = 0u;  // 002BA253 xor eax, eax
    goto loc_002BA27D;  // 002BA255 jmp 0x002BA27D
loc_002BA257:
    c.ecx = 0u;  // 002BA257 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002BA259 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002BA25C shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002BA260 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002BA261 movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 002BA264 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == 0) {  // 002BA26A jnz 0x002BA270
        c.eax = 0u;  // 002BA26C xor eax, eax
        goto loc_002BA27D;  // 002BA26E jmp 0x002BA27D
    }
    c.esi = R32(c.ecx + 0x10u);  // 002BA270 mov esi, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002BA273 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002BA278 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 002BA27B add eax, esi
loc_002BA27D:
    W16(c.eax + 0x26u, uint16_t(uint32_t(R16(c.eax + 0x26u)) - 1u));  // 002BA27D dec word ptr [eax+0x26]
    if (uint32_t(R16(c.eax + 0x26u)) != 0x0u) goto loc_002BA294;  // 002BA286 jnz 0x002BA294
    c.ecx = R32(c.edx + 0x4u);  // 002BA288 mov ecx, [edx+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 002BA28B mov [eax+0x04], ecx
    c.edx = R32(c.edx + 0x8u);  // 002BA28E mov edx, [edx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 002BA291 mov [eax+0x08], edx
loc_002BA294:
    c.esi = Pop(c);  // 002BA294 pop esi
loc_002BA295:
    return Ret(c);  // 002BA295 ret
}

// Sentient_ClearNodeClaim (002BA2A0)
// a node claim lets go: +4 and +8 cleared; the linked nodes' claim counts (+0x26) drop, a node at 0 losing its time
void Sentient_ClearNodeClaim(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 002BA2A0 push edi
    c.edi = 0u;  // 002BA2A1 xor edi, edi
    W32(c.edx + 0x4u, c.edi);  // 002BA2A3 mov [edx+0x04], edi
    W32(c.edx + 0x8u, c.edi);  // 002BA2A6 mov [edx+0x08], edi
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x58u)));  // 002BA2A9 mov ax, word ptr [edx+0x58]
    if ((c.eax & 0xFFFF) == (c.edi & 0xFFFF)) goto loc_002BA35D;  // 002BA2B0 jz 0x002BA35D
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA35D;  // 002BA2BA jz 0x002BA35D
    ua = (c.eax & 0xFFFF); ub = (c.edi & 0xFFFF);
    Push(c, c.esi);  // 002BA2C3 push esi
    c.esi = R32(0x95F4F4u);  // 002BA2C4 mov esi, [0x0095F4F4]
    if (ua != ub) {  // 002BA2CA jz 0x002BA2D2
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002BA2D6;  // 002BA2D0 jnz 0x002BA2D6
    }
    c.eax = 0u;  // 002BA2D2 xor eax, eax
    goto loc_002BA2FE;  // 002BA2D4 jmp 0x002BA2FE
loc_002BA2D6:
    c.ecx = 0u;  // 002BA2D6 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002BA2D8 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002BA2DB shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002BA2DF dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002BA2E0 movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 002BA2E3 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == c.edi) {  // 002BA2E9 jnz 0x002BA2EF
        c.eax = 0u;  // 002BA2EB xor eax, eax
        goto loc_002BA2FE;  // 002BA2ED jmp 0x002BA2FE
    }
    c.eax = c.eax & 0x1FFu;  // 002BA2EF and eax, 0x1FF
    Push(c, c.ebx);  // 002BA2F4 push ebx
    c.ebx = R32(c.ecx + 0x10u);  // 002BA2F5 mov ebx, [ecx+0x10]
    c.eax = c.eax << 7u;  // 002BA2F8 shl eax, 0x07
    c.eax = c.eax + c.ebx;  // 002BA2FB add eax, ebx
    c.ebx = Pop(c);  // 002BA2FD pop ebx
loc_002BA2FE:
    W16(c.eax + 0x26u, uint16_t(uint32_t(R16(c.eax + 0x26u)) - 1u));  // 002BA2FE dec word ptr [eax+0x26]
    if (uint32_t(R16(c.eax + 0x26u)) == (c.edi & 0xFFFF)) {  // 002BA306 jnz 0x002BA30B
        W32(c.eax + 0x8u, c.edi);  // 002BA308 mov [eax+0x08], edi
    }
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x5Au)));  // 002BA30B mov ax, word ptr [edx+0x5A]
    if ((c.eax & 0xFFFF) == (c.edi & 0xFFFF)) goto loc_002BA35C;  // 002BA312 jz 0x002BA35C
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA35C;  // 002BA318 jz 0x002BA35C
    if ((c.eax & 0xFFFF) != (c.edi & 0xFFFF)) {  // 002BA31D jz 0x002BA325
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002BA329;  // 002BA323 jnz 0x002BA329
    }
    c.eax = 0u;  // 002BA325 xor eax, eax
    goto loc_002BA34F;  // 002BA327 jmp 0x002BA34F
loc_002BA329:
    c.edx = 0u;  // 002BA329 xor edx, edx
    SetLow16(c.edx, (c.eax & 0xFFFF));  // 002BA32B mov dx, ax
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);  // 002BA32E shr dx, 0x09
    c.edx = c.edx - 1u;  // 002BA332 dec edx
    c.ecx = (c.edx & 0xFFFF);  // 002BA333 movzx ecx, dx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 002BA336 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == c.edi) {  // 002BA33C jnz 0x002BA342
        c.eax = 0u;  // 002BA33E xor eax, eax
        goto loc_002BA34F;  // 002BA340 jmp 0x002BA34F
    }
    c.edx = R32(c.ecx + 0x10u);  // 002BA342 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002BA345 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002BA34A shl eax, 0x07
    c.eax = c.eax + c.edx;  // 002BA34D add eax, edx
loc_002BA34F:
    W16(c.eax + 0x26u, uint16_t(uint32_t(R16(c.eax + 0x26u)) - 1u));  // 002BA34F dec word ptr [eax+0x26]
    if (uint32_t(R16(c.eax + 0x26u)) != (c.edi & 0xFFFF)) goto loc_002BA35C;  // 002BA357 jnz 0x002BA35C
    W32(c.eax + 0x8u, c.edi);  // 002BA359 mov [eax+0x08], edi
loc_002BA35C:
    c.esi = Pop(c);  // 002BA35C pop esi
loc_002BA35D:
    c.edi = Pop(c);  // 002BA35D pop edi
    return Ret(c);  // 002BA35E ret
}

// Path_FinishLoad (002CABC0): the path nodes' script keys and anim scripts resolved and, when 0x95BF0C is set, the
// link list reset; the flags at 0x986015 and 0x986016 set (in: EAX)
void Path_FinishLoad(X86Context& c) {
    Push(c, c.edi);  // 002CABC0 push edi
    c.edi = c.eax;  // 002CABC1 mov edi, eax
    CallAt(c, 0x002B99F0, 0x002CABC8);  // 002CABC3 call 0x002B99F0
    CallAt(c, 0x002C5FF0, 0x002CABCD);  // 002CABC8 call 0x002C5FF0
    c.eax = R32(0x95BF0Cu);  // 002CABCD mov eax, [0x0095BF0C]
    if (c.eax != 0) {  // 002CABD4 jz 0x002CABDD
        c.ecx = c.edi;  // 002CABD6 mov ecx, edi
        CallAt(c, 0x002B9870, 0x002CABDD);  // 002CABD8 call 0x002B9870
    }
    SetLow8(c.eax, 0x1u);  // 002CABDD mov al, 0x01
    W8(0x986015u, uint8_t((c.eax & 0xFF)));  // 002CABDF mov byte ptr [0x00986015], al
    W8(0x986016u, uint8_t((c.eax & 0xFF)));  // 002CABE4 mov byte ptr [0x00986016], al
    c.edi = Pop(c);  // 002CABE9 pop edi
    return Ret(c);  // 002CABEA ret
}

// Checkpoint_Init (002CDCA0): the checkpoint data set up (in: ESI)
void Checkpoint_Init(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 002CDCA0 sub esp, 0x08
    Push(c, c.ebx);  // 002CDCA3 push ebx
    Push(c, c.ebp);  // 002CDCA4 push ebp
    Push(c, c.edi);  // 002CDCA5 push edi
    c.edi = c.esi + 0x8u;  // 002CDCA6 lea edi, [esi+0x08]
    c.ebp = 0x6u;  // 002CDCA9 mov ebp, 0x06
    c.ebx = 0u;  // 002CDCAE xor ebx, ebx
loc_002CDCB0:
    Push(c, c.ebx);  // 002CDCB0 push ebx
    c.ecx = c.edi;  // 002CDCB1 mov ecx, edi
    CallAt(c, 0x0011D5D0, 0x002CDCB8);  // 002CDCB3 call 0x0011D5D0
    c.edi = c.edi + 0x4u;  // 002CDCB8 add edi, 0x04
    c.ebp = c.ebp - 1u;  // 002CDCBB dec ebp
    if (c.ebp != 0) goto loc_002CDCB0;  // 002CDCBC jnz 0x002CDCB0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 002CDCBE mov al, byte ptr [esp+0x0F]
    W8(c.esi + 0x350u, uint8_t((c.eax & 0xFF)));  // 002CDCC2 mov byte ptr [esi+0x350], al
    CallAt(c, 0x000215E0, 0x002CDCCD);  // 002CDCC8 call 0x000215E0
    c.ecx = c.eax;  // 002CDCCD mov ecx, eax
    c.edx = c.esp + 0x10u;  // 002CDCCF lea edx, [esp+0x10]
    W32(c.esi + 0x358u, c.eax);  // 002CDCD3 mov [esi+0x358], eax
    Push(c, c.edx);  // 002CDCD9 push edx
    c.eax = c.esi + 0x360u;  // 002CDCDA lea eax, [esi+0x360]
    W32(c.esp + 0x14u, c.ecx);  // 002CDCE0 mov [esp+0x14], ecx
    Push(c, c.eax);  // 002CDCE4 push eax
    c.ecx = 0x9u;  // 002CDCE5 mov ecx, 0x09
    W32(c.esi + 0x35Cu, c.ebx);  // 002CDCEA mov [esi+0x35C], ebx
    CallAt(c, 0x00015650, 0x002CDCF5);  // 002CDCF0 call 0x00015650
    c.eax = 0x1u;  // 002CDCF5 mov eax, 0x01
    W32(c.esi + 0x370u, c.eax);  // 002CDCFA mov [esi+0x370], eax
    W32(c.esi + 0x374u, c.eax);  // 002CDD00 mov [esi+0x374], eax
    c.edi = c.esi + 0x394u;  // 002CDD06 lea edi, [esi+0x394]
    c.ebp = 0x10u;  // 002CDD0C mov ebp, 0x10
loc_002CDD11:
    Push(c, c.ebx);  // 002CDD11 push ebx
    c.ecx = c.edi;  // 002CDD12 mov ecx, edi
    CallAt(c, 0x0011D5D0, 0x002CDD19);  // 002CDD14 call 0x0011D5D0
    c.xmm[0] = X86Xmm{};  // 002CDD19 xorps xmm0, xmm0
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 002CDD1C movss [edi+0x04], xmm0
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002CDD21 movss [edi+0x08], xmm0
    W32(c.edi + 0xCu, c.xmm[0].u[0]);  // 002CDD26 movss [edi+0x0C], xmm0
    W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 002CDD2B movss [edi+0x10], xmm0
    W32(c.edi + 0x14u, c.xmm[0].u[0]);  // 002CDD30 movss [edi+0x14], xmm0
    W32(c.edi + 0x18u, c.xmm[0].u[0]);  // 002CDD35 movss [edi+0x18], xmm0
    c.edi = c.edi + 0x1Cu;  // 002CDD3A add edi, 0x1C
    c.ebp = c.ebp - 1u;  // 002CDD3D dec ebp
    if (c.ebp != 0) goto loc_002CDD11;  // 002CDD3E jnz 0x002CDD11
    Push(c, c.ebx);  // 002CDD40 push ebx
    c.ecx = c.esi + 0x558u;  // 002CDD41 lea ecx, [esi+0x558]
    CallAt(c, 0x0011D5D0, 0x002CDD4C);  // 002CDD47 call 0x0011D5D0
    Push(c, c.ebx);  // 002CDD4C push ebx
    c.ecx = c.esi + 0x55Cu;  // 002CDD4D lea ecx, [esi+0x55C]
    CallAt(c, 0x0011D5D0, 0x002CDD58);  // 002CDD53 call 0x0011D5D0
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0xFu)));  // 002CDD58 mov cl, byte ptr [esp+0x0F]
    W32(c.esi + 0x560u, c.ebx);  // 002CDD5C mov [esi+0x560], ebx
    W32(c.esi + 0x564u, c.ebx);  // 002CDD62 mov [esi+0x564], ebx
    W32(c.esi + 0x568u, c.ebx);  // 002CDD68 mov [esi+0x568], ebx
    W8(c.esi + 0x56Cu, uint8_t((c.ecx & 0xFF)));  // 002CDD6E mov byte ptr [esi+0x56C], cl
    CallAt(c, 0x000215E0, 0x002CDD79);  // 002CDD74 call 0x000215E0
    c.edx = c.eax;  // 002CDD79 mov edx, eax
    W32(c.esi + 0x574u, c.eax);  // 002CDD7B mov [esi+0x574], eax
    c.eax = c.esp + 0x10u;  // 002CDD81 lea eax, [esp+0x10]
    Push(c, c.eax);  // 002CDD85 push eax
    c.ecx = c.esi + 0x57Cu;  // 002CDD86 lea ecx, [esi+0x57C]
    Push(c, c.ecx);  // 002CDD8C push ecx
    c.ecx = 0x9u;  // 002CDD8D mov ecx, 0x09
    W32(c.esi + 0x578u, c.ebx);  // 002CDD92 mov [esi+0x578], ebx
    W32(c.esp + 0x18u, c.edx);  // 002CDD98 mov [esp+0x18], edx
    CallAt(c, 0x00015650, 0x002CDDA1);  // 002CDD9C call 0x00015650
    c.xmm[0] = X86Xmm{};  // 002CDDA1 xorps xmm0, xmm0
    c.eax = 0x1u;  // 002CDDA4 mov eax, 0x01
    Push(c, c.eax);  // 002CDDA9 push eax
    W32(c.esi + 0x58Cu, c.eax);  // 002CDDAA mov [esi+0x58C], eax
    W32(c.esi + 0x590u, c.eax);  // 002CDDB0 mov [esi+0x590], eax
    Push(c, 0x82E098u);  // 002CDDB6 push 0x82E098
    Push(c, 0x8353B8u);  // 002CDDBB push 0x8353B8
    W8(c.esi + 0x390u, uint8_t((c.ebx & 0xFF)));  // 002CDDC0 mov byte ptr [esi+0x390], bl
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 002CDDC6 mov byte ptr [esi], bl
    W32(c.esi + 0x554u, c.ebx);  // 002CDDC8 mov [esi+0x554], ebx
    W32(c.esi + 0x34Cu, c.xmm[0].u[0]);  // 002CDDCE movss [esi+0x34C], xmm0
    W32(c.esi + 0x594u, c.ebx);  // 002CDDD6 mov [esi+0x594], ebx
    CallAt(c, 0x0029C030, 0x002CDDE1);  // 002CDDDC call 0x0029C030
    W32(c.esi + 0x4u, c.ebx);  // 002CDDE1 mov [esi+0x04], ebx
    c.edx = 0u;  // 002CDDE4 xor edx, edx
    c.eax = c.esi + 0x20u;  // 002CDDE6 lea eax, [esi+0x20]
    W32(c.eax, c.edx);  // 002CDDE9 mov [eax], edx
    W32(c.eax + 0x4u, c.edx);  // 002CDDEB mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.edx);  // 002CDDEE mov [eax+0x08], edx
    W32(c.eax + 0xCu, c.edx);  // 002CDDF1 mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edx);  // 002CDDF4 mov [eax+0x10], edx
    W32(c.eax + 0x14u, c.edx);  // 002CDDF7 mov [eax+0x14], edx
    c.esp = c.esp + 0xCu;  // 002CDDFA add esp, 0x0C
    c.ecx = 0u;  // 002CDDFD xor ecx, ecx
    c.edx = c.esi + 0x38u;  // 002CDDFF lea edx, [esi+0x38]
    W32(c.edx, c.ecx);  // 002CDE02 mov [edx], ecx
    W32(c.edx + 0x4u, c.ecx);  // 002CDE04 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.ecx);  // 002CDE07 mov [edx+0x08], ecx
    W32(c.edx + 0xCu, c.ecx);  // 002CDE0A mov [edx+0x0C], ecx
    c.edi = Pop(c);  // 002CDE0D pop edi
    W32(c.edx + 0x10u, c.ecx);  // 002CDE0E mov [edx+0x10], ecx
    c.ebp = Pop(c);  // 002CDE11 pop ebp
    W32(c.edx + 0x14u, c.ecx);  // 002CDE12 mov [edx+0x14], ecx
    c.eax = c.esi;  // 002CDE15 mov eax, esi
    c.ebx = Pop(c);  // 002CDE17 pop ebx
    c.esp = c.esp + 0x8u;  // 002CDE18 add esp, 0x08
    return Ret(c);  // 002CDE1B ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00204320) { decomp::exact::Actor_GrenadeAnim(ctx); }
DECOMP_FUNC(00204340) { decomp::exact::Actor_GrenadeAnim_00204340(ctx); }
DECOMP_FUNC(00204360) { decomp::exact::Actor_ShotAtEvent(ctx); }
DECOMP_FUNC(00204850) { decomp::exact::Actor_SetOrientFromDir(ctx); }
DECOMP_FUNC(002048C0) { decomp::exact::Sentient_TakeNodeClaim(ctx); }
DECOMP_FUNC(00204930) { decomp::exact::Actor_Pain(ctx); }
DECOMP_FUNC(00204E10) { decomp::exact::Path_GetNegotiationNodeInfo(ctx); }
DECOMP_FUNC(00204F80) { decomp::exact::Actor_Grenade_CoverAttack(ctx); }
DECOMP_FUNC(00205130) { decomp::exact::BadPlace_OnPathEvent(ctx); }
DECOMP_FUNC(002052C0) { decomp::exact::Actor_TurnToMoveHistory(ctx); }
DECOMP_FUNC(002053B0) { decomp::exact::Actor_SetDesiredAngles(ctx); }
DECOMP_FUNC(00205760) { decomp::exact::BadPlace_FreeAt(ctx); }
DECOMP_FUNC(002057B0) { decomp::exact::Actor_TurnTowardAnglesClamped(ctx); }
DECOMP_FUNC(00205930) { decomp::exact::Actor_RotateOrient(ctx); }
DECOMP_FUNC(00205A60) { decomp::exact::Actor_GetRootAnimDelta(ctx); }
DECOMP_FUNC(00205A70) { decomp::exact::G_ExpireBadPlaces(ctx); }
DECOMP_FUNC(00205AD0) { decomp::exact::BadPlace_Delete(ctx); }
DECOMP_FUNC(00205BC0) { decomp::exact::Actor_AdvanceAnimTime(ctx); }
DECOMP_FUNC(00205C00) { decomp::exact::Actor_ReleaseTurret(ctx); }
DECOMP_FUNC(00205D80) { decomp::exact::BadPlace_AddFromArgs(ctx); }
DECOMP_FUNC(00205DD0) { decomp::exact::Actor_UpdateAnimScript(ctx); }
DECOMP_FUNC(00205EF0) { decomp::exact::Actor_LeaveTurret(ctx); }
DECOMP_FUNC(00205F40) { decomp::exact::Actor_Turret_Pain(ctx); }
DECOMP_FUNC(00205FD0) { decomp::exact::Actor_Turret_Finish(ctx); }
DECOMP_FUNC(00206020) { decomp::exact::BadPlace_AddRecord(ctx); }
DECOMP_FUNC(00206080) { decomp::exact::Actor_GetMuzzleInfo(ctx); }
DECOMP_FUNC(002061B0) { decomp::exact::Actor_RefreshEyeOrigin(ctx); }
DECOMP_FUNC(00206300) { decomp::exact::Actor_ThinkLinked(ctx); }
DECOMP_FUNC(00206330) { decomp::exact::Actor_ForgetEntity(ctx); }
DECOMP_FUNC(00206360) { decomp::exact::Actor_Free(ctx); }
DECOMP_FUNC(00206550) { decomp::exact::Actor_CopyEye(ctx); }
DECOMP_FUNC(00206580) { decomp::exact::Actor_CopyEye_00206580(ctx); }
DECOMP_FUNC(002066E0) { decomp::exact::Sentient_EyeOrigin(ctx); }
DECOMP_FUNC(002076E0) { decomp::exact::Actor_GetWeaponFireOrigin(ctx); }
DECOMP_FUNC(00207C00) { decomp::exact::Sentient_GetLaggedEyeOrigin(ctx); }
DECOMP_FUNC(00207D40) { decomp::exact::Sentient_EyeOrigin_2(ctx); }
DECOMP_FUNC(00209070) { decomp::exact::Actor_Grenade_AttachToTag(ctx); }
DECOMP_FUNC(002091E0) { decomp::exact::Actor_Grenade_Grab(ctx); }
DECOMP_FUNC(00209260) { decomp::exact::Actor_PushBlockedAndUpdate(ctx); }
DECOMP_FUNC(00209280) { decomp::exact::Actor_ClearBlockedAndUpdate(ctx); }
DECOMP_FUNC(002095C0) { decomp::exact::Sentient_CachedNearestNode(ctx); }
DECOMP_FUNC(002227F0) { decomp::exact::LiveMgr_PadInput(ctx); }
DECOMP_FUNC(00249A40) { decomp::exact::multi_trigger(ctx); }
DECOMP_FUNC(002591E0) { decomp::exact::SP_trigger_mount(ctx); }
DECOMP_FUNC(00259230) { decomp::exact::SP_trigger_lookat(ctx); }
DECOMP_FUNC(002593B0) { decomp::exact::SP_trigger_once(ctx); }
DECOMP_FUNC(002594E0) { decomp::exact::SP_trigger_friendlychain(ctx); }
DECOMP_FUNC(002AD770) { decomp::exact::Actor_GetProneBlend(ctx); }
DECOMP_FUNC(002B9290) { decomp::exact::PathNodeTree_ScanAvailableInDepthRange(ctx); }
DECOMP_FUNC(002B9380) { decomp::exact::PathNodeTree_FindAvailableAncestor(ctx); }
DECOMP_FUNC(002B9530) { decomp::exact::PathNodeTree_PickAvailableDescendant_r(ctx); }
DECOMP_FUNC(002B9740) { decomp::exact::Path_RecordDisconnectedLink(ctx); }
DECOMP_FUNC(002B9820) { decomp::exact::Path_ReleaseNode(ctx); }
DECOMP_FUNC(002B9870) { decomp::exact::Path_ResetLinkList2048(ctx); }
DECOMP_FUNC(002B9F50) { decomp::exact::PathNode_GetData(ctx); }
DECOMP_FUNC(002B9F90) { decomp::exact::PathNode_FromHandleInTable(ctx); }
DECOMP_FUNC(002B9FD0) { decomp::exact::PathNode_GetData2(ctx); }
DECOMP_FUNC(002BA010) { decomp::exact::PathNode_FromHandleInTable_002BA010(ctx); }
DECOMP_FUNC(002BA050) { decomp::exact::Actor_SetStanceLimitsFromNode(ctx); }
DECOMP_FUNC(002BA0D0) { decomp::exact::PathNode_RevokeClaim(ctx); }
DECOMP_FUNC(002BA1C0) { decomp::exact::Sentient_ClaimNodeTimed(ctx); }
DECOMP_FUNC(002BA2A0) { decomp::exact::Sentient_ClearNodeClaim(ctx); }
DECOMP_FUNC(002CABC0) { decomp::exact::Path_FinishLoad(ctx); }
DECOMP_FUNC(002CDCA0) { decomp::exact::Checkpoint_Init(ctx); }
