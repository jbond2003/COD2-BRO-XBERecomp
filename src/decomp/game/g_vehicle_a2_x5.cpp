// game/g_vehicle: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// G_RunPlayerVehicleThinks (0024BB70)
// runs the think of every vehicle slot's entity (+0x170 handle) that is a vehicle (+0x297 2), with 0x0095f684 set
// meanwhile; G_RunThink gets the caller's ebx pushed as its stack word, as in the game
void G_RunPlayerVehicleThinks(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0024BB70 push ebp
    Push(c, c.edi);  // 0024BB71 push edi
    c.edi = 0u;  // 0024BB72 xor edi, edi
    c.ebp = 0u;  // 0024BB74 xor ebp, ebp
    ua = uint32_t(R16(0x986000u)); ub = (c.edi & 0xFFFF);
    W32(0x95F684u, 0x1u);  // 0024BB7D mov dword ptr [0x0095F684], 0x01
    if (ua <= ub) goto loc_0024BBF7;  // 0024BB87 jbe 0x0024BBF7
    Push(c, c.esi);  // 0024BB89 push esi
    // 0024BB8A lea ebx, [ebx] (filler)
loc_0024BB90:
    c.eax = R32(0x95F694u);  // 0024BB90 mov eax, [0x0095F694]
    c.ecx = R32(c.edi + c.eax * 1 + 0x170u);  // 0024BB95 mov ecx, [edi+eax*1+0x170]
    if (c.ecx == 0) goto loc_0024BBD7;  // 0024BB9E jz 0x0024BBD7
    c.eax = c.ecx;  // 0024BBA0 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0024BBA2 and eax, 0xFFF
    c.esi = 0u;  // 0024BBA7 xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024BBC5;  // 0024BBAE jnl 0x0024BBC5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0024BBB0 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0024BBB7 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0024BBC5;  // 0024BBBC jnz 0x0024BBC5
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0024BBBE mov esi, [eax*8+0x97A968]
loc_0024BBC5:
    if (uint32_t(R8(c.esi + 0x297u)) != 0x2u) goto loc_0024BBD7;  // 0024BBCC jnz 0x0024BBD7
    Push(c, c.ebx);  // 0024BBCE push ebx
    CallAt(c, 0x0024AC50, 0x0024BBD4);  // 0024BBCF call 0x0024AC50
    c.esp = c.esp + 0x4u;  // 0024BBD4 add esp, 0x04
loc_0024BBD7:
    c.ecx = uint32_t(R16(0x986000u));  // 0024BBD7 movzx ecx, word ptr [0x00986000]
    c.ebp = c.ebp + 1u;  // 0024BBDE inc ebp
    c.edi = c.edi + 0x340u;  // 0024BBDF add edi, 0x340
    if (int32_t(c.ebp) < int32_t(c.ecx)) goto loc_0024BB90;  // 0024BBE7 jl 0x0024BB90
    c.esi = Pop(c);  // 0024BBE9 pop esi
    c.edi = Pop(c);  // 0024BBEA pop edi
    W32(0x95F684u, 0x0u);  // 0024BBEB mov dword ptr [0x0095F684], 0x00
    c.ebp = Pop(c);  // 0024BBF5 pop ebp
    return Ret(c);  // 0024BBF6 ret
loc_0024BBF7:
    W32(0x95F684u, c.edi);  // 0024BBF7 mov [0x0095F684], edi
    c.edi = Pop(c);  // 0024BBFD pop edi
    c.ebp = Pop(c);  // 0024BBFE pop ebp
    return Ret(c);  // 0024BBFF ret
}

// Vehicle_Die (00266390)
// a vehicle's death: its +0x200 cleared, its effects stopped, its driver (+0x1a0) put out (0x00260480, edi the
// driver, esi the vehicle), and bullets and grenades push the wreck along the damage direction (arg 7)
void Vehicle_Die(X86Context& c) {
    Push(c, c.ebp);  // 00266390 push ebp
    c.ebp = c.esp;  // 00266391 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00266393 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 00266396 sub esp, 0x18
    Push(c, c.esi);  // 00266399 push esi
    c.esi = R32(c.ebp + 0x8u);  // 0026639A mov esi, [ebp+0x08]
    c.eax = R32(c.esi + 0x248u);  // 0026639D mov eax, [esi+0x248]
    W32(c.eax + 0x200u, 0x0u);  // 002663A3 mov dword ptr [eax+0x200], 0x00
    Push(c, c.edi);  // 002663AD push edi
    c.eax = c.esi;  // 002663AE mov eax, esi
    CallAt(c, 0x002511C0, 0x002663B5);  // 002663B0 call 0x002511C0
    c.ecx = R32(c.esi + 0x1A0u);  // 002663B5 mov ecx, [esi+0x1A0]
    if (c.ecx == 0) goto loc_002663E9;  // 002663BD jz 0x002663E9
    c.eax = c.ecx;  // 002663BF mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002663C1 and eax, 0xFFF
    c.edi = 0u;  // 002663C6 xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002663E4;  // 002663CD jnl 0x002663E4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002663CF mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002663D6 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002663E4;  // 002663DB jnz 0x002663E4
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002663DD mov edi, [eax*8+0x97A968]
loc_002663E4:
    CallAt(c, 0x00260480, 0x002663E9);  // 002663E4 call 0x00260480
loc_002663E9:
    c.eax = R32(c.ebp + 0x10u);  // 002663E9 mov eax, [ebp+0x10]
    if (c.eax == 0) goto loc_0026645D;  // 002663EE jz 0x0026645D
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x3u)));  // 002663F0 mov al, byte ptr [eax+0x03]
    if ((c.eax & 0xFF) == 0) goto loc_0026645D;  // 002663F5 jz 0x0026645D
    c.edx = R32(0x95F4D8u);  // 002663F7 mov edx, [0x0095F4D8]
    c.ecx = (c.eax & 0xFF);  // 002663FD movzx ecx, al
    c.eax = R32(c.edx + c.ecx * 4);  // 00266400 mov eax, [edx+ecx*4]
    c.eax = R32(c.eax + 0x94u);  // 00266403 mov eax, [eax+0x94]
    if (c.eax != 0x2u) {  // 0026640C jz 0x00266413
        if (c.eax != 0x1u) goto loc_0026645D;  // 00266411 jnz 0x0026645D
    }
    c.eax = R32(c.ebp + 0x24u);  // 00266413 mov eax, [ebp+0x24]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 00266416 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 0026641B movss xmm0, dword ptr [eax]
    Push(c, 0x0u);  // 0026641F push 0x00
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00266421 movss [esp+0x1C], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00266427 movss xmm1, dword ptr [eax+0x04]
    Push(c, 0x0u);  // 0026642C push 0x00
    Push(c, 0x3F800000u);  // 0026642E push 0x3F800000
    c.eax = c.esp + 0x1Cu;  // 00266433 lea eax, [esp+0x1C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00266437 movss [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0026643D movss [esp+0x20], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00266443 movss [esp+0x1C], xmm0
    c.xmm[0] = M128(c.esp + 0x1Cu);  // 00266449 movaps xmm0, [esp+0x1C]
    Push(c, c.eax);  // 0026644E push eax
    Push(c, c.esi);  // 0026644F push esi
    M128(c.esp + 0x24u) = c.xmm[0];  // 00266450 movaps [esp+0x24], xmm0
    CallAt(c, 0x0025A400, 0x0026645A);  // 00266455 call 0x0025A400
    c.esp = c.esp + 0x14u;  // 0026645A add esp, 0x14
loc_0026645D:
    c.edi = Pop(c);  // 0026645D pop edi
    c.esi = Pop(c);  // 0026645E pop esi
    c.esp = c.ebp;  // 0026645F mov esp, ebp
    c.ebp = Pop(c);  // 00266461 pop ebp
    return Ret(c);  // 00266462 ret
}

// Vehicle_Use (00266470)
// a vehicle used by other: a client in a vehicle (+0xc0 flag 0x100000) gets out (0x00260480), else in (0x0025bb60);
// both called on the game's stack (edi pushed)
void Vehicle_Use(X86Context& c) {
    Push(c, c.edi);  // 00266470 push edi
    c.edi = R32(c.esp + 0xCu);  // 00266471 mov edi, [esp+0x0C]
    c.eax = R32(c.edi + 0x23Cu);  // 00266475 mov eax, [edi+0x23C]
    if (c.eax != 0) {  // 0026647D jz 0x0026649B
        if ((R32(c.eax + 0xC0u) & 0x100000u) != 0) {  // 00266489 jz 0x00266492
            CallAt(c, 0x00260480, 0x00266490);  // 0026648B call 0x00260480
            c.edi = Pop(c);  // 00266490 pop edi
            return Ret(c);  // 00266491 ret
        }
        c.eax = R32(c.esp + 0x8u);  // 00266492 mov eax, [esp+0x08]
        CallAt(c, 0x0025BB60, 0x0026649B);  // 00266496 call 0x0025BB60
    }
    c.edi = Pop(c);  // 0026649B pop edi
    return Ret(c);  // 0026649C ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0024BB70) { decomp::exact::G_RunPlayerVehicleThinks(ctx); }
DECOMP_FUNC(00266390) { decomp::exact::Vehicle_Die(ctx); }
DECOMP_FUNC(00266470) { decomp::exact::Vehicle_Use(ctx); }
