// game/g_vehicle: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// Vehicle_HasDefType1 (00248850)
// Vehicle_HasDefType1: 1 when the entity is a vehicle (+0x248) whose def is of type 1; ecx the def's index and edx
// the def as the game leaves them
void Vehicle_HasDefType1(X86Context& c) {
    c.eax = R32(c.eax + 0x248u);  // 00248850 mov eax, [eax+0x248]
    if (c.eax != 0) {  // 00248858 jz 0x00248873
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));  // 0024885A movsx ecx, word ptr [eax+0x178]
        c.edx = R32(c.ecx * 4 + 0x950A28u);  // 00248861 mov edx, [ecx*4+0x950A28]
        c.eax = 0x1u;  // 00248868 mov eax, 0x01
        if (uint32_t(R16(c.edx + 0x20u)) == (c.eax & 0xFFFF)) goto loc_00248875;  // 00248871 jz 0x00248875
    }
    c.eax = 0u;  // 00248873 xor eax, eax
loc_00248875:
    return Ret(c);  // 00248875 ret
}

// G_CheckOtherClientField100 (00247AD0)
// G_CheckOtherClientField100: 1 when ent (+0x29c set) is not other, both are clients (+0x23c) and ent's client has
// +0x100 above 0; ecx and edx as the game leaves them
void G_CheckOtherClientField100(X86Context& c) {
    c.edx = R32(c.eax + 0x29Cu);  // 00247AD0 mov edx, [eax+0x29C]
    if (c.edx != 0) goto loc_00247ADD;  // 00247AD8 jnz 0x00247ADD
loc_00247ADA:
    c.eax = 0u;  // 00247ADA xor eax, eax
    return Ret(c);  // 00247ADC ret
loc_00247ADD:
    if (c.eax == c.ecx) goto loc_00247ADA;  // 00247ADF jz 0x00247ADA
    c.eax = R32(c.eax + 0x23Cu);  // 00247AE1 mov eax, [eax+0x23C]
    if (c.eax == 0) goto loc_00247ADA;  // 00247AE9 jz 0x00247ADA
    c.edx = R32(c.ecx + 0x23Cu);  // 00247AEB mov edx, [ecx+0x23C]
    if (c.edx == 0) goto loc_00247ADA;  // 00247AF3 jz 0x00247ADA
    c.edx = R32(c.eax + 0x100u);  // 00247AF5 mov edx, [eax+0x100]
    c.ecx = 0u;  // 00247AFB xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edx) > 0) ? 1u : 0u);  // 00247AFF setnle cl
    c.eax = c.ecx;  // 00247B02 mov eax, ecx
    return Ret(c);  // 00247B04 ret
}

// VehPath_GetFlagBlend (00247D50)
// VehPath_GetFlagBlend: how much of a path node's flag (0x30000000 of +0x3c) applies along the segment at edi (its
// node a short at +0, the fraction at +4) to the next node (the low 14 bits of +0x3c, signed): with no next node
// (bit 13) 1 when the node has the flag, else 0; 1 when both have it, the fraction when only the next has it (the
// node's two flag bits 0), 1 - fraction when only the node has it, else 0. In xmm0; eax, ecx, edx as the game leaves
void VehPath_GetFlagBlend(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi)))));  // 00247D50 movsx eax, word ptr [edi]
    c.eax = R32(c.eax * 4 + 0x95C228u);  // 00247D53 mov eax, [eax*4+0x95C228]
    c.edx = R32(c.eax + 0x3Cu);  // 00247D5A mov edx, [eax+0x3C]
    c.ecx = c.edx;  // 00247D5D mov ecx, edx
    c.ecx = c.ecx << 18u;  // 00247D5F shl ecx, 0x12
    if (int32_t(c.ecx) >= 0) goto loc_00247D7A;  // 00247D64 jnl 0x00247D7A
    ua = c.edx; ub = 0x30000000u;
    LoadSS(c, 0, R32(0x83EB20u));  // 00247D6C movss xmm0, dword ptr [0x0083EB20]
    if ((ua & ub) != 0) goto loc_00247D79;  // 00247D74 jnz 0x00247D79
loc_00247D76:
    c.xmm[0] = X86Xmm{};  // 00247D76 xorps xmm0, xmm0
loc_00247D79:
    return Ret(c);  // 00247D79 ret
loc_00247D7A:
    c.eax = R32(c.eax + 0x3Cu);  // 00247D7A mov eax, [eax+0x3C]
    c.ecx = c.eax;  // 00247D7D mov ecx, eax
    c.ecx = c.ecx << 18u;  // 00247D7F shl ecx, 0x12
    c.ecx = uint32_t(int32_t(c.ecx) >> 18u);  // 00247D82 sar ecx, 0x12
    ua = c.eax; ub = 0x30000000u;
    c.ecx = R32(c.ecx * 4 + 0x95C228u);  // 00247D8A mov ecx, [ecx*4+0x95C228]
    if ((ua & ub) == 0) goto loc_00247DA5;  // 00247D91 jz 0x00247DA5
    if ((R32(c.ecx + 0x3Cu) & 0x30000000u) == 0) goto loc_00247DA5;  // 00247D9A jz 0x00247DA5
    LoadSS(c, 0, R32(0x83EB20u));  // 00247D9C movss xmm0, dword ptr [0x0083EB20]
    return Ret(c);  // 00247DA4 ret
loc_00247DA5:
    c.eax = c.edx * 4;  // 00247DA5 lea eax, [edx*4]
    c.eax = uint32_t(int32_t(c.eax) >> 30u);  // 00247DAC sar eax, 0x1E
    if (c.eax == 0) {  // 00247DB1 jnz 0x00247DC6
        if ((R32(c.ecx + 0x3Cu) & 0x30000000u) != 0) {  // 00247DBA jz 0x00247DC2
            LoadSS(c, 0, R32(c.edi + 0x4u));  // 00247DBC movss xmm0, dword ptr [edi+0x04]
            return Ret(c);  // 00247DC1 ret
        }
        if (c.eax == 0) goto loc_00247D76;  // 00247DC4 jz 0x00247D76
    }
    if ((R32(c.ecx + 0x3Cu) & 0x30000000u) != 0) goto loc_00247D76;  // 00247DCD jnz 0x00247D76
    LoadSS(c, 0, R32(0x83EB20u));  // 00247DCF movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x4u);  // 00247DD7 subss xmm0, [edi+0x04]
    return Ret(c);  // 00247DDC ret
}

// Vehicle_TakesDamageFromMod (00248620)
// Vehicle_TakesDamageFromMod: whether a vehicle takes damage from a means of death (1..0x1b, through the game's
// byte table at 0x0024868c into its jump table at 0x00248678): 1 for a mod outside them, 0 for those the table says,
// else 1 when the def's word +0x30, +0x34 or +0x38 is 0. ecx the def and edx as the game leaves them
void Vehicle_TakesDamageFromMod(X86Context& c) {
    c.ecx = R32(c.eax + 0x248u);  // 00248620 mov ecx, [eax+0x248]
    c.eax = R32(c.esp + 0x4u);  // 00248626 mov eax, [esp+0x04]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x178u)))));  // 0024862A movsx edx, word ptr [ecx+0x178]
    c.ecx = R32(c.edx * 4 + 0x950A28u);  // 00248631 mov ecx, [edx*4+0x950A28]
    c.eax = c.eax - 1u;  // 00248638 dec eax
    if (c.eax > 0x1Au) goto loc_00248670;  // 0024863C jnbe 0x00248670
    c.eax = uint32_t(R8(c.eax + 0x24868Cu));  // 0024863E movzx eax, byte ptr [eax+0x24868C]
    switch (R32(c.eax * 4 + 0x248678u)) {  // 00248645 jmp [eax*4+0x248678]
    case 0x24864Cu: goto loc_0024864C;
    case 0x248657u: goto loc_00248657;
    case 0x248662u: goto loc_00248662;
    case 0x24866Du: goto loc_0024866D;
    case 0x248670u: goto loc_00248670;
    default: return Jump(c, R32(c.eax * 4 + 0x248678u));
    }
loc_0024864C:
    c.edx = R32(c.ecx + 0x30u);  // 0024864C mov edx, [ecx+0x30]
    c.eax = 0u;  // 0024864F xor eax, eax
    SetLow8(c.eax, (c.edx == 0) ? 1u : 0u);  // 00248653 setz al
    return Ret(c);  // 00248656 ret
loc_00248657:
    c.edx = R32(c.ecx + 0x34u);  // 00248657 mov edx, [ecx+0x34]
    c.eax = 0u;  // 0024865A xor eax, eax
    SetLow8(c.eax, (c.edx == 0) ? 1u : 0u);  // 0024865E setz al
    return Ret(c);  // 00248661 ret
loc_00248662:
    c.edx = R32(c.ecx + 0x38u);  // 00248662 mov edx, [ecx+0x38]
    c.eax = 0u;  // 00248665 xor eax, eax
    SetLow8(c.eax, (c.edx == 0) ? 1u : 0u);  // 00248669 setz al
    return Ret(c);  // 0024866C ret
loc_0024866D:
    c.eax = 0u;  // 0024866D xor eax, eax
    return Ret(c);  // 0024866F ret
loc_00248670:
    c.eax = 0x1u;  // 00248670 mov eax, 0x01
    return Ret(c);  // 00248675 ret
}

// Vehicle_DecayTurnRate (00248730): the vehicle's +0x1F0 lowered by the argument's milliseconds and +0x1F4 raised by
// 450 times it (2.5 times more while +0x1F4 is 0..90 and +0x1F0 above 0.6), when +0x1F0 is positive (in: EAX)
void Vehicle_DecayTurnRate(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(c.eax + 0x248u);  // 00248730 mov eax, [eax+0x248]
    LoadSS(c, 0, R32(c.eax + 0x1F0u));  // 00248736 movss xmm0, dword ptr [eax+0x1F0]
    c.xmm[2] = X86Xmm{};  // 0024873E xorps xmm2, xmm2
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_002487C0;  // 00248744 jbe 0x002487C0
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x4u)));  // 00248746 cvtsi2ss xmm0, [esp+0x04]
    LoadSS(c, 1, R32(c.eax + 0x1F0u));  // 0024874C movss xmm1, dword ptr [eax+0x1F0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 00248754 mulss xmm0, [0x0083EB4C]
    LoadSS(c, 3, R32(c.eax + 0x1F4u));  // 0024875C movss xmm3, dword ptr [eax+0x1F4]
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00248767 subss xmm1, xmm0
    W32(c.eax + 0x1F0u, c.xmm[1].u[0]);  // 0024876B movss [eax+0x1F0], xmm1
    if (!(fa >= fb)) goto loc_002487A8;  // 00248773 jb 0x002487A8
    LoadSS(c, 2, R32(0x83EB64u));  // 00248775 movss xmm2, dword ptr [0x0083EB64]
    if (!(c.xmm[2].f[0] >= c.xmm[3].f[0])) goto loc_002487A8;  // 00248780 jb 0x002487A8
    if (!(c.xmm[1].f[0] > F(0x83EBA4u))) goto loc_002487A8;  // 00248789 jbe 0x002487A8
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA0u));  // 0024878B mulss xmm0, [0x0083EBA0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EAF8u));  // 00248793 mulss xmm0, [0x0083EAF8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0024879B addss xmm0, xmm3
    W32(c.eax + 0x1F4u, c.xmm[0].u[0]);  // 0024879F movss [eax+0x1F4], xmm0
    return Ret(c);  // 002487A7 ret
loc_002487A8:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA0u));  // 002487A8 mulss xmm0, [0x0083EBA0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x1F4u));  // 002487B0 addss xmm0, [eax+0x1F4]
    W32(c.eax + 0x1F4u, c.xmm[0].u[0]);  // 002487B8 movss [eax+0x1F4], xmm0
loc_002487C0:
    return Ret(c);  // 002487C0 ret
}

// Vehicle_FindDefIndex (002487D0)
// the index of the vehicle def named name (_stricmp) in ax, -1 when none (or no name); eax is what the game leaves
// there: its upper half from before (or the last _stricmp)
void Vehicle_FindDefIndex(X86Context& c) {
    if (c.edi == 0) goto loc_00248812;  // 002487D2 jz 0x00248812
    if (uint32_t(R8(c.edi)) == 0x0u) goto loc_00248812;  // 002487D7 jz 0x00248812
    Push(c, c.esi);  // 002487D9 push esi
    c.esi = 0u;  // 002487DA xor esi, esi
    if (int16_t(uint32_t(R16(0x95E228u))) <= int16_t((c.esi & 0xFFFF))) goto loc_00248807;  // 002487E3 jle 0x00248807
loc_002487E5:
    c.eax = uint32_t(int32_t(int16_t((c.esi & 0xFFFF))));  // 002487E5 movsx eax, si
    c.eax = R32(c.eax * 4 + 0x950A28u);  // 002487E8 mov eax, [eax*4+0x950A28]
    Push(c, c.eax);  // 002487EF push eax
    Push(c, c.edi);  // 002487F0 push edi
    CallAt(c, 0x001F1443, 0x002487F6);  // 002487F1 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002487F6 add esp, 0x08
    if (c.eax == 0) goto loc_0024880D;  // 002487FB jz 0x0024880D
    c.esi = c.esi + 1u;  // 002487FD inc esi
    if (int16_t((c.esi & 0xFFFF)) < int16_t(uint32_t(R16(0x95E228u)))) goto loc_002487E5;  // 00248805 jl 0x002487E5
loc_00248807:
    SetLow16(c.eax, (c.eax & 0xFFFF) | 0xFFFFu);  // 00248807 or ax, 0xFFFF
    c.esi = Pop(c);  // 0024880B pop esi
    return Ret(c);  // 0024880C ret
loc_0024880D:
    SetLow16(c.eax, (c.esi & 0xFFFF));  // 0024880D mov ax, si
    c.esi = Pop(c);  // 00248810 pop esi
    return Ret(c);  // 00248811 ret
loc_00248812:
    SetLow16(c.eax, (c.eax & 0xFFFF) | 0xFFFFu);  // 00248812 or ax, 0xFFFF
    return Ret(c);  // 00248816 ret
}

// Vehicle_EmptyUnused_248820 (00248820): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_248820(X86Context& c) {
    return Ret(c);  // 00248820 ret
}

// Vehicle_GetDefTable (00248A70): returns 0x950E00
void Vehicle_GetDefTable(X86Context& c) {
    c.eax = 0x950E00u;  // 00248A70 mov eax, 0x950E00
    return Ret(c);  // 00248A75 ret
}

// Vehicle_PlayerInputToMove (00254060)
// Vehicle_PlayerInputToMove(eax vehicle entity; cmd, msec). The stick (the command's forward and right bytes, each
// -1..1 past the dead zone) asks for a heading and a speed. With direct steering ([0x95BBA4] set) the right stick
// turns at the def's top turn rate (+0x4c) and forward drives at its top speed (+0x44). Otherwise the heading is the
// stick's direction from the driver's view yaw (the entity of the handle at +0x1a0, its client's +0xa0), the turn the
// difference from the vehicle's yaw (slot +0xe4) wrapped to -180..180; beyond 50 * forward + 105 degrees the vehicle
// backs (the turn reversed by 180, the speed negated); the speed asked is the top speed times the stick's length,
// cut while below 0.7 of the top speed and turning hard. The steering rate ([0x95F680]) moves toward the turn by at
// most the def's +0x50 per second and stays within +-0x4c; the yaw (+0xe4) and +0x294 step by it, as shorts; the
// speed along the new heading (the old velocity's, signed) moves toward the one asked by at most +0x48 per second;
// the velocity (+0x100, +0x104) is that speed along the yaw.
void Vehicle_PlayerInputToMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x18u;  // 00254060 sub esp, 0x18
    c.xmm[0] = X86Xmm{};  // 00254063 xorps xmm0, xmm0
    Push(c, c.ebx);  // 00254066 push ebx
    Push(c, c.ebp);  // 00254067 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 00254068 mov ebp, [esp+0x24]
    Push(c, c.esi);  // 0025406C push esi
    c.esi = R32(c.eax + 0x248u);  // 0025406D mov esi, [eax+0x248]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x178u)))));  // 00254073 movsx ecx, word ptr [esi+0x178]
    Push(c, c.edi);  // 0025407A push edi
    c.edi = R32(c.ecx * 4 + 0x950A28u);  // 0025407B mov edi, [ecx*4+0x950A28]
    c.ecx = R32(c.eax + 0x1A0u);  // 00254082 mov ecx, [eax+0x1A0]
    c.eax = c.ecx;  // 00254088 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0025408A and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00254094 movss [esp+0x10], xmm0
    if (int32_t(ua) >= int32_t(ub)) goto loc_002540F0;  // 0025409A jnl 0x002540F0
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 0025409C mov ebx, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 002540A3 mov edx, ecx
    c.edx = c.edx >> 12u;  // 002540A5 shr edx, 0x0C
    if (c.edx != c.ebx) goto loc_002540F0;  // 002540AA jnz 0x002540F0
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002540AC mov edx, [eax*8+0x97A968]
    if (c.edx == 0) goto loc_002540F0;  // 002540B5 jz 0x002540F0
    c.eax = c.ecx;  // 002540B7 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002540B9 and eax, 0xFFF
    c.edx = 0u;  // 002540BE xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002540DC;  // 002540C5 jnl 0x002540DC
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 002540C7 mov ebx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002540CE shr ecx, 0x0C
    if (c.ecx != c.ebx) goto loc_002540DC;  // 002540D3 jnz 0x002540DC
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002540D5 mov edx, [eax*8+0x97A968]
loc_002540DC:
    c.eax = R32(c.edx + 0x23Cu);  // 002540DC mov eax, [edx+0x23C]
    LoadSS(c, 1, R32(c.eax + 0xA0u));  // 002540E2 movss xmm1, dword ptr [eax+0xA0]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002540EA movss [esp+0x10], xmm1
loc_002540F0:
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x1u)));  // 002540F0 mov al, byte ptr [ebp+0x01]
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002540F3 movsx ecx, al
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 002540F6 cvtsi2ss xmm1, ecx
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002540FA movss [esp+0x2C], xmm1
    SetLow8(c.ebx, 0u);  // 00254100 xor bl, bl
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00254102 fld [esp+0x2C]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00254106 movss [esp+0x14], xmm1
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0025410C fabs
    FstpF(c, c.esp + 0x2Cu);  // 0025410E fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00254112 fld [esp+0x2C]
    x87_push(c, double(F(0x8FF004u)));  // 00254116 fld [0x008FF004]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0025411C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025411E fstp st0
    if (da > db) {  // 00254120 jbe 0x0025412A
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00254122 movss [esp+0x20], xmm0
        goto loc_0025417E;  // 00254128 jmp 0x0025417E
    }
    if (int8_t((c.eax & 0xFF)) > 0) {  // 0025412C jle 0x00254138
        W32(c.esp + 0x2Cu, 0x1u);  // 0025412E mov dword ptr [esp+0x2C], 0x01
        goto loc_00254144;  // 00254136 jmp 0x00254144
    }
    c.edx = 0u;  // 00254138 xor edx, edx
    SetLow8(c.edx, (int8_t((c.eax & 0xFF)) >= 0) ? 1u : 0u);  // 0025413C setnl dl
    c.edx = c.edx - 1u;  // 0025413F dec edx
    W32(c.esp + 0x2Cu, c.edx);  // 00254140 mov [esp+0x2C], edx
loc_00254144:
    c.eax = R32(c.esp + 0x14u);  // 00254144 mov eax, [esp+0x14]
    W32(c.esp + 0x14u, c.eax);  // 00254148 mov [esp+0x14], eax
    x87_push(c, double(F(c.esp + 0x14u)));  // 0025414C fld [esp+0x14]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00254150 fabs
    FstpF(c, c.esp + 0x14u);  // 00254152 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 00254156 fld [esp+0x14]
    { uint32_t ea = (uint32_t)(0x8FF004u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0025415A fsub [0x008FF004]
    x87_push(c, double(F(0x83EBE8u)));  // 00254160 fld [0x0083EBE8]
    { uint32_t ea = (uint32_t)(0x8FF004u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00254166 fsub [0x008FF004]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Div(d, s)); x87_pop(c); }  // 0025416C fdivp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0025416E fild [esp+0x2C]
    FstpF(c, c.esp + 0x2Cu);  // 00254172 fstp [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00254176 fmul [esp+0x2C]
    FstpF(c, c.esp + 0x20u);  // 0025417A fstp [esp+0x20]
loc_0025417E:
    SetLow8(c.eax, uint32_t(R8(c.ebp)));  // 0025417E mov al, byte ptr [ebp]
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 00254181 movsx ecx, al
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 00254184 cvtsi2ss xmm1, ecx
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00254188 movss [esp+0x2C], xmm1
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0025418E movss [esp+0x14], xmm1
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00254194 fld [esp+0x2C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00254198 fabs
    FstpF(c, c.esp + 0x2Cu);  // 0025419A fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 0025419E fld [esp+0x2C]
    x87_push(c, double(F(0x8FF004u)));  // 002541A2 fld [0x008FF004]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002541A8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002541AA fstp st0
    if (da > db) {  // 002541AC jbe 0x002541B6
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002541AE movss [esp+0x24], xmm0
        goto loc_0025420A;  // 002541B4 jmp 0x0025420A
    }
    if (int8_t((c.eax & 0xFF)) > 0) {  // 002541B8 jle 0x002541C4
        W32(c.esp + 0x2Cu, 0x1u);  // 002541BA mov dword ptr [esp+0x2C], 0x01
        goto loc_002541D0;  // 002541C2 jmp 0x002541D0
    }
    c.edx = 0u;  // 002541C4 xor edx, edx
    SetLow8(c.edx, (int8_t((c.eax & 0xFF)) >= 0) ? 1u : 0u);  // 002541C8 setnl dl
    c.edx = c.edx - 1u;  // 002541CB dec edx
    W32(c.esp + 0x2Cu, c.edx);  // 002541CC mov [esp+0x2C], edx
loc_002541D0:
    c.eax = R32(c.esp + 0x14u);  // 002541D0 mov eax, [esp+0x14]
    W32(c.esp + 0x14u, c.eax);  // 002541D4 mov [esp+0x14], eax
    x87_push(c, double(F(c.esp + 0x14u)));  // 002541D8 fld [esp+0x14]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002541DC fabs
    FstpF(c, c.esp + 0x14u);  // 002541DE fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002541E2 fld [esp+0x14]
    { uint32_t ea = (uint32_t)(0x8FF004u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002541E6 fsub [0x008FF004]
    x87_push(c, double(F(0x83EBE8u)));  // 002541EC fld [0x0083EBE8]
    { uint32_t ea = (uint32_t)(0x8FF004u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002541F2 fsub [0x008FF004]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Div(d, s)); x87_pop(c); }  // 002541F8 fdivp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002541FA fild [esp+0x2C]
    FstpF(c, c.esp + 0x2Cu);  // 002541FE fstp [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00254202 fmul [esp+0x2C]
    FstpF(c, c.esp + 0x24u);  // 00254206 fstp [esp+0x24]
loc_0025420A:
    x87_push(c, double(F(c.esp + 0x24u)));  // 0025420A fld [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0025420E fmul [esp+0x24]
    x87_push(c, double(F(c.esp + 0x20u)));  // 00254212 fld [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00254216 fmul [esp+0x20]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0025421A faddp st1, st0
    FstpF(c, c.esp + 0x2Cu);  // 0025421C fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00254220 fld [esp+0x2C]
    CallAt(c, 0x0033ACF4, 0x00254229);  // 00254224 call 0x0033ACF4
    FstpF(c, c.esp + 0x2Cu);  // 00254229 fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 0025422D fld [esp+0x2C]
    c.ecx = c.esp + 0x20u;  // 00254231 lea ecx, [esp+0x20]
    FstpF(c, c.esp + 0x14u);  // 00254235 fstp [esp+0x14]
    CallAt(c, 0x002A1830, 0x0025423E);  // 00254239 call 0x002A1830
    c.eax = R32(0x95BBA4u);  // 0025423E mov eax, [0x0095BBA4]
    ua = c.eax;
    c.xmm[4] = X86Xmm{};  // 00254245 xorps xmm4, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00254248 addss xmm0, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB64u);  // 0025424E subss xmm0, [0x0083EB64]
    LoadSS(c, 3, R32(0x83EB60u));  // 00254256 movss xmm3, dword ptr [0x0083EB60]
    c.xmm[1] = c.xmm[4];  // 0025425E movaps xmm1, xmm4
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00254261 movss [esp+0x2C], xmm1
    if (ua != 0) {  // 00254267 jz 0x0025427A
        LoadSS(c, 0, R32(c.edi + 0x4Cu));  // 00254269 movss xmm0, dword ptr [edi+0x4C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 0025426E mulss xmm0, [esp+0x20]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00254274 subss xmm1, xmm0
        goto loc_002542D9;  // 00254278 jmp 0x002542D9
    }
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0025427A movss xmm2, dword ptr [esp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[4].f[0]));  // 00254283 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002542DF;  // 00254287 jnp 0x002542DF
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0xE4u);  // 00254289 subss xmm0, [esi+0xE4]
    c.xmm[1] = c.xmm[0];  // 00254291 movaps xmm1, xmm0
    LoadSS(c, 0, R32(0x83EBD0u));  // 00254294 movss xmm0, dword ptr [0x0083EBD0]
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_002542BB;  // 0025429F jb 0x002542BB
    LoadSS(c, 2, R32(0x83EBCCu));  // 002542A1 movss xmm2, dword ptr [0x0083EBCC]
    // 002542A9 lea esp, [esp] (filler)
loc_002542B0:
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002542B0 addss xmm1, xmm2
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_002542B0;  // 002542B7 jnb 0x002542B0
    goto loc_002542D9;  // 002542B9 jmp 0x002542D9
loc_002542BB:
    if (!(c.xmm[1].f[0] > c.xmm[3].f[0])) goto loc_002542D9;  // 002542BE jbe 0x002542D9
    LoadSS(c, 0, R32(0x83EBCCu));  // 002542C0 movss xmm0, dword ptr [0x0083EBCC]
    goto loc_002542D0;  // 002542C8 jmp 0x002542D0
loc_002542D0:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002542D0 subss xmm1, xmm0
    if (c.xmm[1].f[0] > c.xmm[3].f[0]) goto loc_002542D0;  // 002542D7 jnbe 0x002542D0
loc_002542D9:
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002542D9 movss [esp+0x2C], xmm1
loc_002542DF:
    x87_push(c, double(F(c.esp + 0x24u)));  // 002542DF fld [esp+0x24]
    { uint32_t ea = (uint32_t)(0x83EC30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002542E3 fmul [0x0083EC30]
    { uint32_t ea = (uint32_t)(0x83F04Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002542E9 fadd [0x0083F04C]
    FstpF(c, c.esp + 0x18u);  // 002542EF fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 002542F3 fld [esp+0x2C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002542F7 fabs
    FstpF(c, c.esp + 0x10u);  // 002542F9 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002542FD fld [esp+0x10]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00254301 fld [esp+0x18]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00254305 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00254307 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00254309 fstp st0
    if (!(da > db)) goto loc_00254339;  // 0025430B jbe 0x00254339
    if (c.xmm[1].f[0] > c.xmm[4].f[0]) {  // 00254310 jbe 0x00254319
        c.eax = 0x1u;  // 00254312 mov eax, 0x01
        goto loc_00254325;  // 00254317 jmp 0x00254325
    }
    if (c.xmm[4].f[0] > c.xmm[1].f[0]) {  // 0025431C jbe 0x00254323
        c.eax = c.eax | 0xFFFFFFFFu;  // 0025431E or eax, 0xFFFFFFFF
        goto loc_00254325;  // 00254321 jmp 0x00254325
    }
    c.eax = 0u;  // 00254323 xor eax, eax
loc_00254325:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00254325 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00254329 mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0025432D subss xmm1, xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00254331 movss [esp+0x2C], xmm1
    SetLow8(c.ebx, 0x1u);  // 00254337 mov bl, 0x01
loc_00254339:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x30u)));  // 00254339 cvtsi2ss xmm0, [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 0025433F mulss xmm0, [0x0083EB4C]
    LoadSS(c, 2, R32(c.edi + 0x50u));  // 00254347 movss xmm2, dword ptr [edi+0x50]
    LoadSS(c, 5, R32(0x95F680u));  // 0025434C movss xmm5, dword ptr [0x0095F680]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00254354 mulss xmm2, xmm0
    c.xmm[3] = c.xmm[4];  // 00254358 movaps xmm3, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 0025435B subss xmm1, xmm5
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 0025435F subss xmm3, xmm2
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00254366 movss [esp+0x1C], xmm0
    if (fa > fb) {  // 0025436C jbe 0x00254373
        c.xmm[1] = c.xmm[3];  // 0025436E movaps xmm1, xmm3
        goto loc_0025437B;  // 00254371 jmp 0x0025437B
    }
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_0025437B;  // 00254376 jbe 0x0025437B
    c.xmm[1] = c.xmm[2];  // 00254378 movaps xmm1, xmm2
loc_0025437B:
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0025437B addss xmm1, xmm5
    c.xmm[2] = c.xmm[4];  // 0025437F movaps xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x4Cu);  // 00254382 subss xmm2, [edi+0x4C]
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    W32(0x95F680u, c.xmm[1].u[0]);  // 0025438A movss [0x0095F680], xmm1
    if (fa > fb) {  // 00254392 jbe 0x00254399
        c.xmm[1] = c.xmm[2];  // 00254394 movaps xmm1, xmm2
        goto loc_002543A4;  // 00254397 jmp 0x002543A4
    }
    if (!(c.xmm[1].f[0] > F(c.edi + 0x4Cu))) goto loc_002543AC;  // 0025439D jbe 0x002543AC
    LoadSS(c, 1, R32(c.edi + 0x4Cu));  // 0025439F movss xmm1, dword ptr [edi+0x4C]
loc_002543A4:
    W32(0x95F680u, c.xmm[1].u[0]);  // 002543A4 movss [0x0095F680], xmm1
loc_002543AC:
    LoadSS(c, 2, R32(c.esi + 0xE4u));  // 002543AC movss xmm2, dword ptr [esi+0xE4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002543B4 mulss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EBD8u));  // 002543B8 movss xmm1, dword ptr [0x0083EBD8]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002543C0 addss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002543C4 mulss xmm2, xmm1
    c.ecx = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 002543C8 cvttss2si ecx, xmm2
    LoadSS(c, 2, R32(0x83EBD4u));  // 002543CC movss xmm2, dword ptr [0x0083EBD4]
    c.ecx = c.ecx & 0xFFFFu;  // 002543D4 and ecx, 0xFFFF
    c.xmm[3].f[0] = float(int32_t(c.ecx));  // 002543DA cvtsi2ss xmm3, ecx
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002543DE mulss xmm3, xmm2
    W32(c.esi + 0xE4u, c.xmm[3].u[0]);  // 002543E2 movss [esi+0xE4], xmm3
    W32(c.esi + 0xE0u, c.xmm[4].u[0]);  // 002543EA movss [esi+0xE0], xmm4
    W32(c.esi + 0xE8u, c.xmm[4].u[0]);  // 002543F2 movss [esi+0xE8], xmm4
    LoadSS(c, 3, R32(c.esi + 0x294u));  // 002543FA movss xmm3, dword ptr [esi+0x294]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 00254402 subss xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00254406 mulss xmm3, xmm1
    c.edx = uint32_t(sse_cvtt(c.xmm[3].f[0]));  // 0025440A cvttss2si edx, xmm3
    c.edx = c.edx & 0xFFFFu;  // 0025440E and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00254414 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00254418 mulss xmm0, xmm2
    W32(c.esi + 0x294u, c.xmm[0].u[0]);  // 0025441C movss [esi+0x294], xmm0
    LoadSS(c, 0, R32(c.esi + 0xE4u));  // 00254424 movss xmm0, dword ptr [esi+0xE4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 0025442C mulss xmm0, [0x0083EDD8]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00254434 movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 0025443A mov eax, [esp+0x30]
    Push(c, c.eax);  // 0025443E push eax
    c.ecx = c.esp + 0x14u;  // 0025443F lea ecx, [esp+0x14]
    c.eax = c.esp + 0x1Cu;  // 00254443 lea eax, [esp+0x1C]
    CallAt(c, 0x000110F0, 0x0025444C);  // 00254447 call 0x000110F0
    LoadSS(c, 1, R32(c.esi + 0x100u));  // 0025444C movss xmm1, dword ptr [esi+0x100]
    LoadSS(c, 0, R32(c.esi + 0x104u));  // 00254454 movss xmm0, dword ptr [esi+0x104]
    c.xmm[2] = c.xmm[1];  // 0025445C movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0025445F mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00254463 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00254466 mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0025446A addss xmm2, xmm1
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 0025446E movss [esp+0x34], xmm2
    x87_push(c, double(F(c.esp + 0x34u)));  // 00254474 fld [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00254478 add esp, 0x04
    CallAt(c, 0x0033ACF4, 0x00254480);  // 0025447B call 0x0033ACF4
    FstpF(c, c.esp + 0x30u);  // 00254480 fstp [esp+0x30]
    x87_push(c, double(F(c.esp + 0x30u)));  // 00254484 fld [esp+0x30]
    LoadSS(c, 0, R32(c.esi + 0x104u));  // 00254488 movss xmm0, dword ptr [esi+0x104]
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 00254490 movss xmm4, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esi + 0x100u));  // 00254496 movss xmm1, dword ptr [esi+0x100]
    LoadSS(c, 5, R32(c.esp + 0x10u));  // 0025449E movss xmm5, dword ptr [esp+0x10]
    LoadSS(c, 2, R32(c.esi + 0x108u));  // 002544A4 movss xmm2, dword ptr [esi+0x108]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002544AC mulss xmm0, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002544B0 mulss xmm1, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002544B4 addss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 002544B8 xorps xmm1, xmm1
    FstpF(c, c.esp + 0x30u);  // 002544BB fstp [esp+0x30]
    LoadSS(c, 6, R32(c.esp + 0x30u));  // 002544BF movss xmm6, dword ptr [esp+0x30]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002544C5 mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002544C9 addss xmm0, xmm2
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002544D0 jbe 0x002544E0
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(0x83EB34u));  // 002544D2 mulss xmm6, [0x0083EB34]
        W32(c.esp + 0x30u, c.xmm[6].u[0]);  // 002544DA movss [esp+0x30], xmm6
    }
    c.eax = R32(0x95BBA4u);  // 002544E0 mov eax, [0x0095BBA4]
    if (c.eax != 0) {  // 002544E7 jz 0x002544F9
        LoadSS(c, 0, R32(c.edi + 0x44u));  // 002544E9 movss xmm0, dword ptr [edi+0x44]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 002544EE mulss xmm0, [esp+0x24]
        goto loc_0025458F;  // 002544F4 jmp 0x0025458F
    }
    ua = (c.ebx & 0xFF);
    LoadSS(c, 2, R32(c.edi + 0x44u));  // 002544FB movss xmm2, dword ptr [edi+0x44]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00254500 movss [esp+0x18], xmm2
    if (ua != 0) {  // 00254506 jz 0x00254511
        c.xmm[0] = c.xmm[1];  // 00254508 movaps xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0025450B subss xmm0, xmm2
        goto loc_00254514;  // 0025450F jmp 0x00254514
    }
    c.xmm[0] = c.xmm[2];  // 00254511 movaps xmm0, xmm2
loc_00254514:
    x87_push(c, double(F(c.esp + 0x30u)));  // 00254514 fld [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00254518 mulss xmm0, [esp+0x14]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0025451E fabs
    FstpF(c, c.esp + 0x30u);  // 00254520 fstp [esp+0x30]
    x87_push(c, double(F(c.esp + 0x30u)));  // 00254524 fld [esp+0x30]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00254528 fld [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83ED28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0025452C fmul [0x0083ED28]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00254532 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00254534 fstp st0
    if (!(da > db)) goto loc_0025458F;  // 00254536 jbe 0x0025458F
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00254538 fld [esp+0x2C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0025453C fabs
    FstpF(c, c.esp + 0x2Cu);  // 0025453E fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00254542 fld [esp+0x2C]
    x87_push(c, double(F(0x83F048u)));  // 00254546 fld [0x0083F048]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0025454C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025454E fstp st0
    if (da > db) {  // 00254550 jbe 0x00254587
        LoadSS(c, 3, R32(0x83F048u));  // 00254552 movss xmm3, dword ptr [0x0083F048]
        c.xmm[2] = c.xmm[3];  // 0025455A movaps xmm2, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x2Cu);  // 0025455D subss xmm2, [esp+0x2C]
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];  // 00254563 divss xmm2, xmm3
        c.xmm[3] = c.xmm[2];  // 00254567 movaps xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0025456A mulss xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EBC0u));  // 0025456E mulss xmm3, [0x0083EBC0]
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(0x83EBF8u));  // 00254576 addss xmm3, [0x0083EBF8]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0025457E mulss xmm3, xmm0
        c.xmm[0] = c.xmm[3];  // 00254582 movaps xmm0, xmm3
        goto loc_0025458F;  // 00254585 jmp 0x0025458F
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBF8u));  // 00254587 mulss xmm0, [0x0083EBF8]
loc_0025458F:
    LoadSS(c, 3, R32(c.edi + 0x48u));  // 0025458F movss xmm3, dword ptr [edi+0x48]
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00254594 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0025459A mulss xmm2, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 0025459E subss xmm0, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002545A2 subss xmm1, xmm2
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002545A9 jbe 0x002545B0
        c.xmm[0] = c.xmm[1];  // 002545AB movaps xmm0, xmm1
        goto loc_002545B8;  // 002545AE jmp 0x002545B8
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_002545B8;  // 002545B3 jbe 0x002545B8
    c.xmm[0] = c.xmm[2];  // 002545B5 movaps xmm0, xmm2
loc_002545B8:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002545B8 addss xmm0, xmm6
    c.edi = Pop(c);  // 002545BC pop edi
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 002545BD mulss xmm5, xmm0
    W32(c.esi + 0x100u, c.xmm[5].u[0]);  // 002545C1 movss [esi+0x100], xmm5
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002545C9 mulss xmm4, xmm0
    W32(c.esi + 0x104u, c.xmm[4].u[0]);  // 002545CD movss [esi+0x104], xmm4
    c.esi = Pop(c);  // 002545D5 pop esi
    c.ebp = Pop(c);  // 002545D6 pop ebp
    c.ebx = Pop(c);  // 002545D7 pop ebx
    c.esp = c.esp + 0x18u;  // 002545D8 add esp, 0x18
    return Ret(c);  // 002545DB ret
}

// Vehicle_SetCollmap (002551D0): the vehicle's collision map (by its +0x258 name +0x48) as the entity's brush model,
// contents 0x800000 (0xA00000 with bit 0 of +0x2A0) (in: ESI)
void Vehicle_SetCollmap(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x258u);  // 002551D0 mov eax, [esi+0x258]
    c.eax = R32(c.eax + 0x48u);  // 002551D6 mov eax, [eax+0x48]
    Push(c, c.eax);  // 002551D9 push eax
    CallAt(c, 0x0024C2C0, 0x002551DF);  // 002551DA call 0x0024C2C0
    c.esp = c.esp + 0x4u;  // 002551DF add esp, 0x04
    if (c.eax == 0) goto loc_00255217;  // 002551E4 jz 0x00255217
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x6u)));  // 002551E6 mov ax, word ptr [eax+0x06]
    if ((c.eax & 0xFFFF) == 0) goto loc_00255217;  // 002551ED jz 0x00255217
    W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 002551EF mov word ptr [esi+0x06], ax
    c.eax = c.esi;  // 002551F3 mov eax, esi
    CallAt(c, 0x002D87A0, 0x002551FA);  // 002551F5 call 0x002D87A0
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x1u;
    W32(c.esi + 0x134u, 0x800000u);  // 00255201 mov dword ptr [esi+0x134], 0x800000
    if ((ua & ub) == 0) goto loc_00255217;  // 0025520B jz 0x00255217
    W32(c.esi + 0x134u, 0xA00000u);  // 0025520D mov dword ptr [esi+0x134], 0xA00000
loc_00255217:
    return Ret(c);  // 00255217 ret
}

// Use_Func_Rotate (002581A0): func_rotate use callback: starts the rotation, linked.
void Use_Func_Rotate(X86Context& c) {
    Push(c, c.edi);  // 002581A0 push edi
    c.edi = R32(c.esp + 0x8u);  // 002581A1 mov edi, [esp+0x08]
    c.eax = R32(c.edi + 0x2A0u);  // 002581A5 mov eax, [edi+0x2A0]
    if (((c.eax & 0xFF) & 0x4u) != 0) {  // 002581AD jz 0x002581BA
        c.ecx = R32(c.edi + 0x2FCu);  // 002581AF mov ecx, [edi+0x2FC]
        W32(c.edi + 0x58u, c.ecx);  // 002581B5 mov [edi+0x58], ecx
        goto loc_002581D2;  // 002581B8 jmp 0x002581D2
    }
    if (((c.eax & 0xFF) & 0x8u) != 0) {  // 002581BC jz 0x002581C9
        c.edx = R32(c.edi + 0x2FCu);  // 002581BE mov edx, [edi+0x2FC]
        W32(c.edi + 0x50u, c.edx);  // 002581C4 mov [edi+0x50], edx
        goto loc_002581D2;  // 002581C7 jmp 0x002581D2
    }
    c.ecx = R32(c.edi + 0x2FCu);  // 002581C9 mov ecx, [edi+0x2FC]
    W32(c.edi + 0x54u, c.ecx);  // 002581CF mov [edi+0x54], ecx
loc_002581D2:
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 002581D4 jz 0x002581DD
        W32(c.edi + 0x2A4u, R32(c.edi + 0x2A4u) & 0xFFFFFFEFu);  // 002581D6 and dword ptr [edi+0x2A4], 0xFFFFFFEF
    }
    CallAt(c, 0x002D7FE0, 0x002581E2);  // 002581DD call 0x002D7FE0
    c.edi = Pop(c);  // 002581E2 pop edi
    return Ret(c);  // 002581E3 ret
}

// Use_Static (002581F0): use callback: toggles the link.
void Use_Static(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 002581F0 push edi
    c.edi = R32(c.esp + 0x8u);  // 002581F1 mov edi, [esp+0x08]
    c.ecx = R32(c.edi + 0xD0u);  // 002581F5 mov ecx, [edi+0xD0]
    ua = c.ecx;
    c.eax = c.edi + 0xD0u;  // 002581FD lea eax, [edi+0xD0]
    if (ua != 0) {  // 00258203 jz 0x00258211
        W32(c.eax, 0x0u);  // 00258205 mov dword ptr [eax], 0x00
        c.edi = Pop(c);  // 0025820B pop edi
        return Jump(c, 0x002AACB0);  // 0025820C jmp 0x002AACB0
    }
    CallAt(c, 0x002D7FE0, 0x00258216);  // 00258211 call 0x002D7FE0
    c.edi = Pop(c);  // 00258216 pop edi
    return Ret(c);  // 00258217 ret
}

// Use_DropNamedItem (002589E0): use callback: think 0x11 next frame.
void Use_DropNamedItem(X86Context& c) {
    Push(c, c.edi);  // 002589E0 push edi
    c.edi = R32(c.esp + 0x8u);  // 002589E1 mov edi, [esp+0x08]
    W32(c.edi + 0x32Cu, 0x11u);  // 002589E5 mov dword ptr [edi+0x32C], 0x11
    c.eax = R32(0x98540Cu);  // 002589EF mov eax, [0x0098540C]
    c.eax = c.eax + 1u;  // 002589F4 inc eax
    W32(c.edi + 0x328u, c.eax);  // 002589F5 mov [edi+0x328], eax
    CallAt(c, 0x002D7FE0, 0x00258A00);  // 002589FB call 0x002D7FE0
    c.edi = Pop(c);  // 00258A00 pop edi
    return Ret(c);  // 00258A01 ret
}

// BG_RemoveWeaponFromSlot (002B5530)
// a weapon taken from the player (BG_RemoveWeaponFromSlot): 0 when not owned; else its slot (BG_GetWeaponSlot) given
// the first owned weapon with no slot of its own when its def has +0xa0, else emptied; the weapon and its chain of
// alternates (+0x718) no longer owned; 1
void BG_RemoveWeaponFromSlot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 002B5530 sub esp, 0x0C
    Push(c, c.ebx);  // 002B5533 push ebx
    Push(c, c.esi);  // 002B5534 push esi
    Push(c, c.edi);  // 002B5535 push edi
    c.edi = c.ecx;  // 002B5536 mov edi, ecx
    c.ecx = c.eax;  // 002B5538 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002B553A and ecx, 0x1F
    c.esi = 0x1u;  // 002B553D mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 002B5542 shl esi, cl
    c.ebx = c.eax;  // 002B5544 mov ebx, eax
    c.ebx = uint32_t(int32_t(c.ebx) >> 5u);  // 002B5546 sar ebx, 0x05
    ua = R32(c.edi + c.ebx * 4 + 0x3F0u); ub = c.esi;
    W32(c.esp + 0x10u, c.ebx);  // 002B5550 mov [esp+0x10], ebx
    if ((ua & ub) == 0) {  // 002B5554 jnz 0x002B555F
        c.edi = Pop(c);  // 002B5556 pop edi
        c.esi = Pop(c);  // 002B5557 pop esi
        c.eax = 0u;  // 002B5558 xor eax, eax
        c.ebx = Pop(c);  // 002B555A pop ebx
        c.esp = c.esp + 0xCu;  // 002B555B add esp, 0x0C
        return Ret(c);  // 002B555E ret
    }
    c.ecx = R32(0x95F4D8u);  // 002B555F mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002B5565 mov edx, [ecx+eax*4]
    Push(c, c.ebp);  // 002B5568 push ebp
    Push(c, 0x1u);  // 002B5569 push 0x01
    Push(c, c.eax);  // 002B556B push eax
    W32(c.esp + 0x18u, c.edx);  // 002B556C mov [esp+0x18], edx
    CallAt(c, 0x002B5400, 0x002B5575);  // 002B5570 call 0x002B5400
    c.ebp = c.eax;  // 002B5575 mov ebp, eax
    c.esp = c.esp + 0x8u;  // 002B5577 add esp, 0x08
    if (c.ebp == 0) goto loc_002B5619;  // 002B557C jz 0x002B5619
    c.eax = R32(c.esp + 0x10u);  // 002B5582 mov eax, [esp+0x10]
    c.ecx = R32(c.eax + 0xA0u);  // 002B5586 mov ecx, [eax+0xA0]
    if (c.ecx == 0) goto loc_002B5686;  // 002B558E jz 0x002B5686
    c.eax = R32(0x95F4D4u);  // 002B5594 mov eax, [0x0095F4D4]
    c.ebx = 0x1u;  // 002B5599 mov ebx, 0x01
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_002B560D;  // 002B55A0 jl 0x002B560D
    c.eax = R32(c.esp + 0x10u);  // 002B55A2 mov eax, [esp+0x10]
    c.ecx = R32(c.eax + 0xA0u);  // 002B55A6 mov ecx, [eax+0xA0]
    W32(c.esp + 0x18u, c.ecx);  // 002B55AC mov [esp+0x18], ecx
loc_002B55B0:
    c.ecx = R32(c.esp + 0x18u);  // 002B55B0 mov ecx, [esp+0x18]
    if (c.ecx == 0) goto loc_002B55F1;  // 002B55B6 jz 0x002B55F1
    c.edx = R32(c.eax + 0x9Cu);  // 002B55B8 mov edx, [eax+0x9C]
    c.ecx = c.edx;  // 002B55BE mov ecx, edx
    if (c.edx != c.ecx) goto loc_002B55F1;  // 002B55C2 jnz 0x002B55F1
    c.ecx = c.ebx;  // 002B55C4 mov ecx, ebx
    c.ecx = c.ecx & 0x1Fu;  // 002B55C6 and ecx, 0x1F
    c.edx = 0x1u;  // 002B55C9 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002B55CE shl edx, cl
    c.ecx = c.ebx;  // 002B55D0 mov ecx, ebx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002B55D2 sar ecx, 0x05
    if ((R32(c.edi + c.ecx * 4 + 0x3F0u) & c.edx) == 0) goto loc_002B55F1;  // 002B55DC jz 0x002B55F1
    Push(c, 0x1u);  // 002B55DE push 0x01
    Push(c, c.ebx);  // 002B55E0 push ebx
    CallAt(c, 0x002B5400, 0x002B55E6);  // 002B55E1 call 0x002B5400
    c.esp = c.esp + 0x8u;  // 002B55E6 add esp, 0x08
    if (c.eax == 0) goto loc_002B55FE;  // 002B55EB jz 0x002B55FE
    c.eax = R32(c.esp + 0x10u);  // 002B55ED mov eax, [esp+0x10]
loc_002B55F1:
    c.ecx = R32(0x95F4D4u);  // 002B55F1 mov ecx, [0x0095F4D4]
    c.ebx = c.ebx + 1u;  // 002B55F7 inc ebx
    if (int32_t(c.ebx) <= int32_t(c.ecx)) goto loc_002B55B0;  // 002B55FA jle 0x002B55B0
    goto loc_002B560D;  // 002B55FC jmp 0x002B560D
loc_002B55FE:
    ua = c.ebx; ub = R32(0x95F4D4u);
    W8(c.edi + c.ebp * 1 + 0x3F8u, uint8_t((c.ebx & 0xFF)));  // 002B5604 mov byte ptr [edi+ebp*1+0x3F8], bl
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B5615;  // 002B560B jle 0x002B5615
loc_002B560D:
    W8(c.edi + c.ebp * 1 + 0x3F8u, uint8_t(0x0u));  // 002B560D mov byte ptr [edi+ebp*1+0x3F8], 0x00
loc_002B5615:
    c.ebx = R32(c.esp + 0x14u);  // 002B5615 mov ebx, [esp+0x14]
loc_002B5619:
    c.edx = R32(c.edi + c.ebx * 4 + 0x3F0u);  // 002B5619 mov edx, [edi+ebx*4+0x3F0]
    c.esi = ~c.esi;  // 002B5620 not esi
    c.edx = c.edx & c.esi;  // 002B5622 and edx, esi
    W32(c.edi + c.ebx * 4 + 0x3F0u, c.edx);  // 002B5624 mov [edi+ebx*4+0x3F0], edx
    c.edx = R32(c.esp + 0x10u);  // 002B562B mov edx, [esp+0x10]
    c.eax = R32(c.edx + 0x718u);  // 002B562F mov eax, [edx+0x718]
    ua = c.eax;
    c.ebp = Pop(c);  // 002B5637 pop ebp
    if (ua == 0) goto loc_002B567A;  // 002B5638 jz 0x002B567A
    // 002B563A lea ebx, [ebx] (filler)
loc_002B5640:
    c.ecx = c.eax;  // 002B5640 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002B5642 and ecx, 0x1F
    c.edx = 0x1u;  // 002B5645 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002B564A shl edx, cl
    c.ecx = c.eax;  // 002B564C mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002B564E sar ecx, 0x05
    c.esi = R32(c.edi + c.ecx * 4 + 0x3F0u);  // 002B5651 mov esi, [edi+ecx*4+0x3F0]
    if ((c.edx & c.esi) == 0) goto loc_002B567A;  // 002B565A jz 0x002B567A
    c.edx = ~c.edx;  // 002B565C not edx
    c.esi = c.esi & c.edx;  // 002B565E and esi, edx
    W32(c.edi + c.ecx * 4 + 0x3F0u, c.esi);  // 002B5660 mov [edi+ecx*4+0x3F0], esi
    c.ecx = R32(0x95F4D8u);  // 002B5667 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002B566D mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x718u);  // 002B5670 mov eax, [edx+0x718]
    if (c.eax != 0) goto loc_002B5640;  // 002B5678 jnz 0x002B5640
loc_002B567A:
    c.edi = Pop(c);  // 002B567A pop edi
    c.esi = Pop(c);  // 002B567B pop esi
    c.eax = 0x1u;  // 002B567C mov eax, 0x01
    c.ebx = Pop(c);  // 002B5681 pop ebx
    c.esp = c.esp + 0xCu;  // 002B5682 add esp, 0x0C
    return Ret(c);  // 002B5685 ret
loc_002B5686:
    W8(c.edi + c.ebp * 1 + 0x3F8u, uint8_t(0x0u));  // 002B5686 mov byte ptr [edi+ebp*1+0x3F8], 0x00
    goto loc_002B5619;  // 002B568E jmp 0x002B5619
}

// BG_GivePlayerWeapon (002B5690)
// gives the player state the weapon and its alternates (+0x718 chain, until one it has): each registered
// (G_RegisterWeapon, precache), its bit set in +0x3f0 and the weapon's own bit cleared in +0x400, the weapon into a
// free slot by its slot type (the game's jump table); false when it has it or it is a turret or class 9
void BG_GivePlayerWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002B5690 sub esp, 0x08
    Push(c, c.ebx);  // 002B5693 push ebx
    c.ebx = c.eax;  // 002B5694 mov ebx, eax
    Push(c, c.ebp);  // 002B5696 push ebp
    Push(c, c.edi);  // 002B5697 push edi
    c.ecx = c.ebx;  // 002B5698 mov ecx, ebx
    c.ecx = c.ecx & 0x1Fu;  // 002B569A and ecx, 0x1F
    c.edi = 0x1u;  // 002B569D mov edi, 0x01
    c.ebp = c.ebx;  // 002B56A2 mov ebp, ebx
    c.edi = c.edi << (c.ecx & 31);  // 002B56A4 shl edi, cl
    c.ebp = uint32_t(int32_t(c.ebp) >> 5u);  // 002B56A6 sar ebp, 0x05
    if ((R32(c.esi + c.ebp * 4 + 0x3F0u) & c.edi) != 0) goto loc_002B56CE;  // 002B56B0 jnz 0x002B56CE
    c.eax = R32(0x95F4D8u);  // 002B56B2 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.ebx * 4);  // 002B56B7 mov eax, [eax+ebx*4]
    W32(c.esp + 0xCu, c.eax);  // 002B56BA mov [esp+0x0C], eax
    c.eax = R32(c.eax + 0x98u);  // 002B56BE mov eax, [eax+0x98]
    if (c.eax == 0x7u) goto loc_002B56CE;  // 002B56C7 jz 0x002B56CE
    if (c.eax != 0x9u) goto loc_002B56D7;  // 002B56CC jnz 0x002B56D7
loc_002B56CE:
    c.edi = Pop(c);  // 002B56CE pop edi
    c.ebp = Pop(c);  // 002B56CF pop ebp
    c.eax = 0u;  // 002B56D0 xor eax, eax
    c.ebx = Pop(c);  // 002B56D2 pop ebx
    c.esp = c.esp + 0x8u;  // 002B56D3 add esp, 0x08
    return Ret(c);  // 002B56D6 ret
loc_002B56D7:
    Push(c, 0x1u);  // 002B56D7 push 0x01
    c.ecx = c.ebx;  // 002B56D9 mov ecx, ebx
    CallAt(c, 0x0024ACC0, 0x002B56E0);  // 002B56DB call 0x0024ACC0
    c.ebp = c.ebp << 2u;  // 002B56E0 shl ebp, 0x02
    W32(c.esi + c.ebp * 1 + 0x3F0u, R32(c.esi + c.ebp * 1 + 0x3F0u) | c.edi);  // 002B56E3 or [esi+ebp*1+0x3F0], edi
    c.eax = R32(c.esi + c.ebp * 1 + 0x400u);  // 002B56EA mov eax, [esi+ebp*1+0x400]
    c.edx = R32(c.esp + 0x10u);  // 002B56F1 mov edx, [esp+0x10]
    c.edi = ~c.edi;  // 002B56F5 not edi
    c.eax = c.eax & c.edi;  // 002B56F7 and eax, edi
    W32(c.esi + c.ebp * 1 + 0x400u, c.eax);  // 002B56F9 mov [esi+ebp*1+0x400], eax
    c.eax = R32(c.edx + 0x9Cu);  // 002B5700 mov eax, [edx+0x9C]
    c.ecx = c.eax - 0x1u;  // 002B5706 lea ecx, [eax-0x01]
    c.esp = c.esp + 0x4u;  // 002B5709 add esp, 0x04
    ua = c.ecx; ub = 0x5u;
    W32(c.esp + 0x10u, c.edi);  // 002B570F mov [esp+0x10], edi
    if (ua > ub) goto loc_002B5752;  // 002B5713 jnbe 0x002B5752
    switch (R32(c.ecx * 4 + 0x2B57D0u)) {  // 002B5715 jmp [ecx*4+0x2B57D0]
    case 0x2B571Cu: goto loc_002B571C;
    case 0x2B5740u: goto loc_002B5740;
    default: return Jump(c, R32(c.ecx * 4 + 0x2B57D0u));
    }
loc_002B571C:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3F9u)));  // 002B571C mov al, byte ptr [esi+0x3F9]
    if ((c.eax & 0xFF) == 0) {  // 002B5724 jnz 0x002B572E
        W8(c.esi + 0x3F9u, uint8_t((c.ebx & 0xFF)));  // 002B5726 mov byte ptr [esi+0x3F9], bl
        goto loc_002B5752;  // 002B572C jmp 0x002B5752
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3FAu)));  // 002B572E mov al, byte ptr [esi+0x3FA]
    if ((c.eax & 0xFF) != 0) goto loc_002B5752;  // 002B5736 jnz 0x002B5752
    W8(c.esi + 0x3FAu, uint8_t((c.ebx & 0xFF)));  // 002B5738 mov byte ptr [esi+0x3FA], bl
    goto loc_002B5752;  // 002B573E jmp 0x002B5752
loc_002B5740:
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 + 0x3F8u)));  // 002B5740 mov cl, byte ptr [eax+esi*1+0x3F8]
    if ((c.ecx & 0xFF) != 0) goto loc_002B5752;  // 002B5749 jnz 0x002B5752
    W8(c.eax + c.esi * 1 + 0x3F8u, uint8_t((c.ebx & 0xFF)));  // 002B574B mov byte ptr [eax+esi*1+0x3F8], bl
loc_002B5752:
    c.edi = R32(c.edx + 0x718u);  // 002B5752 mov edi, [edx+0x718]
    if (c.edi == 0) goto loc_002B57C4;  // 002B575A jz 0x002B57C4
    // 002B575C lea esp, [esp] (filler)
loc_002B5760:
    c.ecx = c.edi;  // 002B5760 mov ecx, edi
    c.ecx = c.ecx & 0x1Fu;  // 002B5762 and ecx, 0x1F
    c.eax = 0x1u;  // 002B5765 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 002B576A shl eax, cl
    c.ebx = c.edi;  // 002B576C mov ebx, edi
    c.ebx = uint32_t(int32_t(c.ebx) >> 5u);  // 002B576E sar ebx, 0x05
    ua = R32(c.esi + c.ebx * 4 + 0x3F0u); ub = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 002B5778 mov [esp+0x0C], eax
    if ((ua & ub) != 0) goto loc_002B57C4;  // 002B577C jnz 0x002B57C4
    Push(c, 0x1u);  // 002B577E push 0x01
    c.ecx = c.edi;  // 002B5780 mov ecx, edi
    CallAt(c, 0x0024ACC0, 0x002B5787);  // 002B5782 call 0x0024ACC0
    c.edx = R32(c.esi + c.ebx * 4 + 0x3F0u);  // 002B5787 mov edx, [esi+ebx*4+0x3F0]
    c.ecx = R32(c.esp + 0x10u);  // 002B578E mov ecx, [esp+0x10]
    c.eax = R32(0x95F4D8u);  // 002B5792 mov eax, [0x0095F4D8]
    c.edx = c.edx | c.ecx;  // 002B5797 or edx, ecx
    W32(c.esi + c.ebx * 4 + 0x3F0u, c.edx);  // 002B5799 mov [esi+ebx*4+0x3F0], edx
    c.ecx = R32(c.esi + c.ebp * 1 + 0x400u);  // 002B57A0 mov ecx, [esi+ebp*1+0x400]
    c.edx = R32(c.esp + 0x14u);  // 002B57A7 mov edx, [esp+0x14]
    c.ecx = c.ecx & c.edx;  // 002B57AB and ecx, edx
    W32(c.esi + c.ebp * 1 + 0x400u, c.ecx);  // 002B57AD mov [esi+ebp*1+0x400], ecx
    c.ecx = R32(c.eax + c.edi * 4);  // 002B57B4 mov ecx, [eax+edi*4]
    c.edi = R32(c.ecx + 0x718u);  // 002B57B7 mov edi, [ecx+0x718]
    c.esp = c.esp + 0x4u;  // 002B57BD add esp, 0x04
    if (c.edi != 0) goto loc_002B5760;  // 002B57C2 jnz 0x002B5760
loc_002B57C4:
    c.edi = Pop(c);  // 002B57C4 pop edi
    c.ebp = Pop(c);  // 002B57C5 pop ebp
    c.eax = 0x1u;  // 002B57C6 mov eax, 0x01
    c.ebx = Pop(c);  // 002B57CB pop ebx
    c.esp = c.esp + 0x8u;  // 002B57CC add esp, 0x08
    return Ret(c);  // 002B57CF ret
}

// BG_AllocWeaponDef (002B5DF0)
// a new weapon def at index (0x870 bytes, zeroed) in bg_weaponDefs: its index (+0), name hash of 0x0082dfeb (+4) and
// name (+8) "", and each string field (fields of 12 bytes: +4 offset, +8 type 0) set to ""; returns it
void BG_AllocWeaponDef(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002B5DF0 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002B5DF1 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002B5DF5 push esi
    Push(c, 0x870u);  // 002B5DF6 push 0x870
    CallAt(c, 0x00042C10, 0x002B5E00);  // 002B5DFB call 0x00042C10
    c.esi = 0u;  // 002B5E00 xor esi, esi
    c.esp = c.esp + 0x4u;  // 002B5E02 add esp, 0x04
    if (c.eax != c.esi) {  // 002B5E07 jz 0x002B5E23
        W32(c.eax + 0xACu, c.esi);  // 002B5E09 mov [eax+0xAC], esi
        W32(c.eax + 0x1B0u, c.esi);  // 002B5E0F mov [eax+0x1B0], esi
        W32(c.eax + 0x2B4u, c.esi);  // 002B5E15 mov [eax+0x2B4], esi
        W32(c.eax + 0x3B8u, c.esi);  // 002B5E1B mov [eax+0x3B8], esi
        c.esi = c.eax;  // 002B5E21 mov esi, eax
    }
    Push(c, c.edi);  // 002B5E23 push edi
    c.eax = 0u;  // 002B5E24 xor eax, eax
    c.ecx = 0x21Cu;  // 002B5E26 mov ecx, 0x21C
    c.edi = c.esi;  // 002B5E2B mov edi, esi
    x86_rep_stos(c, kernel::g_base, 4);  // 002B5E2D rep stosd
    c.eax = R32(0x95F4D8u);  // 002B5E2F mov eax, [0x0095F4D8]
    W32(c.eax + c.ebx * 4, c.esi);  // 002B5E34 mov [eax+ebx*4], esi
    W32(c.esi, c.ebx);  // 002B5E37 mov [esi], ebx
    c.edx = 0x82DFEBu;  // 002B5E39 mov edx, 0x82DFEB
    W32(c.esi + 0x8u, 0x95F4DDu);  // 002B5E3E mov dword ptr [esi+0x08], 0x95F4DD
    CallAt(c, 0x00292FE0, 0x002B5E4A);  // 002B5E45 call 0x00292FE0
    ua = c.ebp;
    W32(c.esi + 0x4u, c.eax);  // 002B5E4C mov [esi+0x04], eax
    c.edi = Pop(c);  // 002B5E4F pop edi
    if (int32_t(ua) <= 0) goto loc_002B5E77;  // 002B5E50 jle 0x002B5E77
    c.ecx = R32(c.esp + 0xCu);  // 002B5E52 mov ecx, [esp+0x0C]
    c.ecx = c.ecx + 0x4u;  // 002B5E56 add ecx, 0x04
    // 002B5E59 lea esp, [esp] (filler)
loc_002B5E60:
    c.eax = R32(c.ecx + 0x4u);  // 002B5E60 mov eax, [ecx+0x04]
    if (c.eax == 0) {  // 002B5E65 jnz 0x002B5E71
        c.eax = R32(c.ecx);  // 002B5E67 mov eax, [ecx]
        c.eax = c.eax + c.esi;  // 002B5E69 add eax, esi
        W32(c.eax, 0x95F4DDu);  // 002B5E6B mov dword ptr [eax], 0x95F4DD
    }
    c.ecx = c.ecx + 0xCu;  // 002B5E71 add ecx, 0x0C
    c.ebp = c.ebp - 1u;  // 002B5E74 dec ebp
    if (c.ebp != 0) goto loc_002B5E60;  // 002B5E75 jnz 0x002B5E60
loc_002B5E77:
    c.eax = c.esi;  // 002B5E77 mov eax, esi
    c.esi = Pop(c);  // 002B5E79 pop esi
    c.ebp = Pop(c);  // 002B5E7A pop ebp
    return Ret(c);  // 002B5E7B ret
}

// PM_FootstepStanceScale (002B5EA0)
// the footstep scale's stance test, which comes out 1 whatever the stance (the game compares and drops the result)
void PM_FootstepStanceScale(X86Context& c) {
    c.eax = R32(0x92EFF4u);  // 002B5EA0 mov eax, [0x0092EFF4]
    c.eax = R32(c.eax);  // 002B5EA5 mov eax, [eax]
    c.ecx = R32(c.eax + 0xA8u);  // 002B5EA7 mov ecx, [eax+0xA8]
    if (c.ecx != R32(c.eax + 0x424u)) {  // 002B5EB3 jz 0x002B5EBB
        c.edx = R32(c.eax + 0x420u);  // 002B5EB5 mov edx, [eax+0x420]
    }
    c.eax = 0x1u;  // 002B5EBB mov eax, 0x01
    return Ret(c);  // 002B5EC0 ret
}

// PM_ViewHeightLerpFrac (002B5ED0)
// how far the view is through its change of height (ps +0xb0 the start time, +0xb4 the height it heads for, +0xb8
// fast), by the command's time, 0 to 1 (by PM_ViewHeightLerpTime); 0 with no change under way, and for a and b (-1
// for any) that do not match the change as the branches below test it; whole: the answer fills all of xmm0
void PM_ViewHeightLerpFrac(X86Context& c) {
    Push(c, c.esi);  // 002B5ED0 push esi
    Push(c, c.edi);  // 002B5ED1 push edi
    c.edi = R32(0x92EFF4u);  // 002B5ED2 mov edi, [0x0092EFF4]
    c.esi = c.eax;  // 002B5ED8 mov esi, eax
    c.eax = R32(c.edi);  // 002B5EDA mov eax, [edi]
    c.edx = R32(c.eax + 0xB0u);  // 002B5EDC mov edx, [eax+0xB0]
    if (c.edx == 0) {  // 002B5EE4 jnz 0x002B5EEC
        c.xmm[0] = X86Xmm{};  // 002B5EE6 xorps xmm0, xmm0
        c.edi = Pop(c);  // 002B5EE9 pop edi
        c.esi = Pop(c);  // 002B5EEA pop esi
        return Ret(c);  // 002B5EEB ret
    }
    if (c.esi == 0xFFFFFFFFu) goto loc_002B5F30;  // 002B5EEF jz 0x002B5F30
    if (c.ecx == 0xFFFFFFFFu) goto loc_002B5F30;  // 002B5EF4 jz 0x002B5F30
    if (c.ecx != R32(c.eax + 0xB4u)) goto loc_002B5F2A;  // 002B5EFC jnz 0x002B5F2A
    if (c.ecx != R32(c.eax + 0x424u)) goto loc_002B5F30;  // 002B5F04 jnz 0x002B5F30
    if (c.esi == R32(c.eax + 0x420u)) {  // 002B5F0C jnz 0x002B5F18
        c.ecx = R32(c.eax + 0xB8u);  // 002B5F0E mov ecx, [eax+0xB8]
        if (c.ecx == 0) goto loc_002B5F30;  // 002B5F16 jz 0x002B5F30
    }
    if (c.esi != R32(c.eax + 0x428u)) goto loc_002B5F2A;  // 002B5F1E jnz 0x002B5F2A
    c.ecx = R32(c.eax + 0xB8u);  // 002B5F20 mov ecx, [eax+0xB8]
    if (c.ecx != 0) goto loc_002B5F30;  // 002B5F28 jnz 0x002B5F30
loc_002B5F2A:
    c.xmm[0] = X86Xmm{};  // 002B5F2A xorps xmm0, xmm0
    c.edi = Pop(c);  // 002B5F2D pop edi
    c.esi = Pop(c);  // 002B5F2E pop esi
    return Ret(c);  // 002B5F2F ret
loc_002B5F30:
    c.ecx = R32(c.eax + 0xB4u);  // 002B5F30 mov ecx, [eax+0xB4]
    if (c.ecx == R32(c.eax + 0x420u)) {  // 002B5F3C jnz 0x002B5F45
        c.eax = 0x190u;  // 002B5F3E mov eax, 0x190
        goto loc_002B5F68;  // 002B5F43 jmp 0x002B5F68
    }
    if (c.ecx == R32(c.eax + 0x424u)) {  // 002B5F4B jnz 0x002B5F63
        c.eax = R32(c.eax + 0xB8u);  // 002B5F4D mov eax, [eax+0xB8]
        c.eax = 0u - c.eax;  // 002B5F53 neg eax
        c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 002B5F55 sbb eax, eax
        c.eax = c.eax & 0xFFFFFF38u;  // 002B5F57 and eax, 0xFFFFFF38
        c.eax = c.eax + 0x190u;  // 002B5F5C add eax, 0x190
        goto loc_002B5F68;  // 002B5F61 jmp 0x002B5F68
    }
    c.eax = 0xC8u;  // 002B5F63 mov eax, 0xC8
loc_002B5F68:
    c.ecx = R32(c.edi + 0x4u);  // 002B5F68 mov ecx, [edi+0x04]
    c.ecx = c.ecx - c.edx;  // 002B5F6B sub ecx, edx
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 002B5F6D cvtsi2ss xmm1, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002B5F71 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002B5F75 divss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 002B5F79 xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 002B5F7F jnbe 0x002B5F8E
        LoadSS(c, 1, R32(0x83EB20u));  // 002B5F81 movss xmm1, dword ptr [0x0083EB20]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002B5F91;  // 002B5F8C jbe 0x002B5F91
    }
    c.xmm[0] = c.xmm[1];  // 002B5F8E movaps xmm0, xmm1
loc_002B5F91:
    c.edi = Pop(c);  // 002B5F91 pop edi
    c.esi = Pop(c);  // 002B5F92 pop esi
    return Ret(c);  // 002B5F93 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00248850) { decomp::exact::Vehicle_HasDefType1(ctx); }
DECOMP_FUNC(00247AD0) { decomp::exact::G_CheckOtherClientField100(ctx); }
DECOMP_FUNC(00247D50) { decomp::exact::VehPath_GetFlagBlend(ctx); }
DECOMP_FUNC(00248620) { decomp::exact::Vehicle_TakesDamageFromMod(ctx); }
DECOMP_FUNC(00248730) { decomp::exact::Vehicle_DecayTurnRate(ctx); }
DECOMP_FUNC(002487D0) { decomp::exact::Vehicle_FindDefIndex(ctx); }
DECOMP_FUNC(00248820) { decomp::exact::Vehicle_EmptyUnused_248820(ctx); }
DECOMP_FUNC(00248A70) { decomp::exact::Vehicle_GetDefTable(ctx); }
DECOMP_FUNC(00254060) { decomp::exact::Vehicle_PlayerInputToMove(ctx); }
DECOMP_FUNC(002551D0) { decomp::exact::Vehicle_SetCollmap(ctx); }
DECOMP_FUNC(002581A0) { decomp::exact::Use_Func_Rotate(ctx); }
DECOMP_FUNC(002581F0) { decomp::exact::Use_Static(ctx); }
DECOMP_FUNC(002589E0) { decomp::exact::Use_DropNamedItem(ctx); }
DECOMP_FUNC(002B5530) { decomp::exact::BG_RemoveWeaponFromSlot(ctx); }
DECOMP_FUNC(002B5690) { decomp::exact::BG_GivePlayerWeapon(ctx); }
DECOMP_FUNC(002B5DF0) { decomp::exact::BG_AllocWeaponDef(ctx); }
DECOMP_FUNC(002B5EA0) { decomp::exact::PM_FootstepStanceScale(ctx); }
DECOMP_FUNC(002B5ED0) { decomp::exact::PM_ViewHeightLerpFrac(ctx); }
