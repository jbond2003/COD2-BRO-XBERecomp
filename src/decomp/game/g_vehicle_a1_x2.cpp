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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void DivPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] / b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Vehicle_GetHandle950230 (00248B50): the word at 0x950230 + eax*4 (in: EAX)
void Vehicle_GetHandle950230(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x950230u);  // 00248B50 mov eax, [eax*4+0x950230]
    return Ret(c);  // 00248B57 ret
}

// Vehicle_ClearHandles (00248B60): the 0x100 words at 0x950230 cleared and the first set to 1
void Vehicle_ClearHandles(X86Context& c) {
    Push(c, c.edi);  // 00248B60 push edi
    c.ecx = 0x100u;  // 00248B61 mov ecx, 0x100
    c.eax = 0u;  // 00248B66 xor eax, eax
    c.edi = 0x950230u;  // 00248B68 mov edi, 0x950230
    x86_rep_stos(c, kernel::g_base, 4);  // 00248B6D rep stosd
    W32(0x950230u, 0x1u);  // 00248B6F mov dword ptr [0x00950230], 0x01
    c.edi = Pop(c);  // 00248B79 pop edi
    return Ret(c);  // 00248B7A ret
}

// Vehicle_GetDef95C0B0 (00248C30): the word at 0x95C0B0 + eax*4 (in: EAX)
void Vehicle_GetDef95C0B0(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x95C0B0u);  // 00248C30 mov eax, [eax*4+0x95C0B0]
    return Ret(c);  // 00248C37 ret
}

// Vehicle_GetPartPtr (00248EC0): eax + 0x198 (in: EAX)
void Vehicle_GetPartPtr(X86Context& c) {
    c.eax = c.eax + 0x198u;  // 00248EC0 add eax, 0x198
    return Ret(c);  // 00248EC5 ret
}

// Vehicle_EmptyUnused_248ED0 (00248ED0): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_248ED0(X86Context& c) {
    return Ret(c);  // 00248ED0 ret
}

// Vehicle_ClearByte01 (00248F40): the byte at eax+1 cleared (in: EAX)
void Vehicle_ClearByte01(X86Context& c) {
    W8(c.eax + 0x1u, uint8_t(0x0u));  // 00248F40 mov byte ptr [eax+0x01], 0x00
    return Ret(c);  // 00248F44 ret
}

// Vehicle_EmptyUnused_248F50 (00248F50): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_248F50(X86Context& c) {
    return Ret(c);  // 00248F50 ret
}

// Vehicle_EmptyUnused_248F60 (00248F60): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_248F60(X86Context& c) {
    return Ret(c);  // 00248F60 ret
}

// Vehicle_FreeTables (00249E10): the tables at 0x95F694 (its count at 0x986000 cleared) and 0x95F690 freed and
// cleared
void Vehicle_FreeTables(X86Context& c) {
    c.eax = R32(0x95F694u);  // 00249E10 mov eax, [0x0095F694]
    if (c.eax != 0) {  // 00249E17 jz 0x00249E35
        Push(c, c.eax);  // 00249E19 push eax
        CallAt(c, 0x000428D0, 0x00249E1F);  // 00249E1A call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00249E1F add esp, 0x04
        W32(0x95F694u, 0x0u);  // 00249E22 mov dword ptr [0x0095F694], 0x00
        W16(0x986000u, uint16_t(0x0u));  // 00249E2C mov word ptr [0x00986000], 0x00
    }
    c.eax = R32(0x95F690u);  // 00249E35 mov eax, [0x0095F690]
    if (c.eax != 0) {  // 00249E3C jz 0x00249E51
        Push(c, c.eax);  // 00249E3E push eax
        CallAt(c, 0x000428D0, 0x00249E44);  // 00249E3F call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00249E44 add esp, 0x04
        W32(0x95F690u, 0x0u);  // 00249E47 mov dword ptr [0x0095F690], 0x00
    }
    return Ret(c);  // 00249E51 ret
}

// Vehicle_FindDefIndexThunk (00249E60): a jump to Vehicle_FindDefIndex
void Vehicle_FindDefIndexThunk(X86Context& c) {
    return Jump(c, 0x002487D0);  // 00249E60 jmp 0x002487D0
}

// Vehicle_GetBodyRock (00249EB0)
// Vehicle_GetBodyRock: with a rock amplitude (+0x1f0 of the vehicle record at +0x248) above 0, sin(phase +0x1f4
// in degrees) times the amplitude squared, times the direction (+0x1e8, +0x1ec), added to x and z of the angles in
// ecx (on the x87). eax is the record, xmm0 its amplitude
void Vehicle_GetBodyRock(X86Context& c) {
    c.eax = R32(c.eax + 0x248u);  // 00249EB0 mov eax, [eax+0x248]
    LoadSS(c, 0, R32(c.eax + 0x1F0u));  // 00249EB6 movss xmm0, dword ptr [eax+0x1F0]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 00249EC5 jbe 0x00249EFF
        x87_push(c, double(F(c.eax + 0x1F4u)));  // 00249EC7 fld [eax+0x1F4]
        { uint32_t ea = (uint32_t)(0x83ED00u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00249ECD fmul [0x0083ED00]
        { uint32_t ea = (uint32_t)(0x83ECFCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00249ED3 fmul [0x0083ECFC]
        { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 00249ED9 fsin
        { uint32_t ea = (uint32_t)(c.eax + 0x1F0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00249EDB fmul [eax+0x1F0]
        { uint32_t ea = (uint32_t)(c.eax + 0x1F0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00249EE1 fmul [eax+0x1F0]
        { double v = ST(c, 0); x87_push(c, v); }  // 00249EE7 fld st0
        { uint32_t ea = (uint32_t)(c.eax + 0x1E8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00249EE9 fmul [eax+0x1E8]
        { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00249EEF fadd [ecx]
        FstpF(c, c.ecx);  // 00249EF1 fstp [ecx]
        { uint32_t ea = (uint32_t)(c.eax + 0x1ECu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00249EF3 fmul [eax+0x1EC]
        { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00249EF9 fadd [ecx+0x08]
        FstpF(c, c.ecx + 0x8u);  // 00249EFC fstp [ecx+0x08]
    }
    return Ret(c);  // 00249EFF ret
}

// Vehicle_ApproachProportional (00249F00)
// Vehicle_ApproachProportional: the value in xmm0 moved toward the goal in xmm3 by the difference times the
// frame time (stack 1, ms, times 0.001) times the rate (stack 0); xmm0 left alone when the difference is within
// 0.001 or the step is the longer. The step is left in the frame time's slot, the difference in ecx (the game's
// pop of its scratch slot), xmm1 and xmm2 as the game leaves them
void Vehicle_ApproachProportional(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);  // 00249F00 push ecx
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0xCu)));  // 00249F01 cvtsi2ss xmm1, [esp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB4Cu));  // 00249F07 mulss xmm1, [0x0083EB4C]
    c.xmm[2] = c.xmm[0];  // 00249F0F movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00249F12 subss xmm2, xmm3
    W32(c.esp, c.xmm[2].u[0]);  // 00249F16 movss [esp], xmm2
    x87_push(c, double(F(c.esp)));  // 00249F1B fld [esp]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00249F1E mulss xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x8u));  // 00249F22 mulss xmm1, [esp+0x08]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00249F28 fabs
    x87_push(c, double(F(0x83EB88u)));  // 00249F2A fld [0x0083EB88]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00249F30 movss [esp+0x0C], xmm1
    { double v = ST(c, 1); x87_push(c, v); }  // 00249F36 fld st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00249F38 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00249F3A fstp st0
    if (da > db) {  // 00249F3C jbe 0x00249F53
        x87_push(c, double(F(c.esp + 0xCu)));  // 00249F3E fld [esp+0x0C]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00249F42 fabs
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00249F44 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00249F46 fstp st0
        if (da > db) goto loc_00249F55;  // 00249F48 jnbe 0x00249F55
        c.xmm[0] = c.xmm[1];  // 00249F4A movaps xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00249F4D addss xmm0, xmm3
        c.ecx = Pop(c);  // 00249F51 pop ecx
        return Ret(c);  // 00249F52 ret
    }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00249F53 fstp st0
loc_00249F55:
    c.ecx = Pop(c);  // 00249F55 pop ecx
    return Ret(c);  // 00249F56 ret
}

// Turret_IsUsableBy (00258A10)
// whether the player can use the turret: its def (+0x24c) allows it (flag 0x10 of byte +3), it is no vehicle
// (+0x297 0), it has a use target (+0x29c), the player is in its arc (0x00254bd0, esi turret, edi player) and the
// player's client is free (+0x3c 0) with +0x60 set
void Turret_IsUsableBy(X86Context& c) {
    Push(c, c.esi);  // 00258A10 push esi
    Push(c, c.edi);  // 00258A11 push edi
    c.esi = c.ecx;  // 00258A12 mov esi, ecx
    c.edi = c.eax;  // 00258A14 mov edi, eax
    c.eax = R32(c.esi + 0x24Cu);  // 00258A16 mov eax, [esi+0x24C]
    if ((uint32_t(R8(c.eax + 0x3u)) & 0x10u) == 0) goto loc_00258A5F;  // 00258A20 jz 0x00258A5F
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x297u)));  // 00258A22 mov cl, byte ptr [esi+0x297]
    if ((c.ecx & 0xFF) != 0) goto loc_00258A5F;  // 00258A2A jnz 0x00258A5F
    if (c.eax == 0) goto loc_00258A5F;  // 00258A2E jz 0x00258A5F
    c.eax = R32(c.esi + 0x29Cu);  // 00258A30 mov eax, [esi+0x29C]
    if (c.eax == 0) goto loc_00258A5F;  // 00258A38 jz 0x00258A5F
    CallAt(c, 0x00254BD0, 0x00258A3F);  // 00258A3A call 0x00254BD0
    if (c.eax == 0) goto loc_00258A5F;  // 00258A41 jz 0x00258A5F
    c.eax = R32(c.edi + 0x23Cu);  // 00258A43 mov eax, [edi+0x23C]
    c.ecx = R32(c.eax + 0x3Cu);  // 00258A49 mov ecx, [eax+0x3C]
    if (c.ecx != 0) goto loc_00258A5F;  // 00258A4E jnz 0x00258A5F
    c.eax = R32(c.eax + 0x60u);  // 00258A50 mov eax, [eax+0x60]
    c.ecx = 0u;  // 00258A53 xor ecx, ecx
    SetLow8(c.ecx, (c.eax != 0) ? 1u : 0u);  // 00258A57 setnz cl
    c.edi = Pop(c);  // 00258A5A pop edi
    c.esi = Pop(c);  // 00258A5B pop esi
    c.eax = c.ecx;  // 00258A5C mov eax, ecx
    return Ret(c);  // 00258A5E ret
loc_00258A5F:
    c.edi = Pop(c);  // 00258A5F pop edi
    c.eax = 0u;  // 00258A60 xor eax, eax
    c.esi = Pop(c);  // 00258A62 pop esi
    return Ret(c);  // 00258A63 ret
}

// Turret_PlacePlayerBehind (00258A70): the player placed behind the turret from its yaw and linked again (in: ESI,
// ECX, EAX)
void Turret_PlacePlayerBehind(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 00258A70 sub esp, 0x1C
    LoadSS(c, 0, R32(c.esi + 0x150u));  // 00258A73 movss xmm0, dword ptr [esi+0x150]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x90u));  // 00258A7B addss xmm0, [esi+0x90]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00258A83 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esi + 0x154u));  // 00258A89 movss xmm0, dword ptr [esi+0x154]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x94u));  // 00258A91 addss xmm0, [esi+0x94]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 00258A99 mulss xmm0, [0x0083EDD8]
    Push(c, c.edi);  // 00258AA1 push edi
    Push(c, c.ecx);  // 00258AA2 push ecx
    c.edi = c.eax;  // 00258AA3 mov edi, eax
    c.ecx = c.esp + 0xCu;  // 00258AA5 lea ecx, [esp+0x0C]
    c.eax = c.esp + 0x10u;  // 00258AA9 lea eax, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 00258AAD movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x00258AB7);  // 00258AB2 call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00258AB7 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 00258ABD mulss xmm0, [0x0083EDD8]
    c.ecx = c.esp + 0x8u;  // 00258AC5 lea ecx, [esp+0x08]
    c.eax = c.esp + 0x14u;  // 00258AC9 lea eax, [esp+0x14]
    W32(c.esp, c.xmm[0].u[0]);  // 00258ACD movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x00258AD7);  // 00258AD2 call 0x000110F0
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 00258AD7 movss xmm1, dword ptr [esp+0x08]
    LoadSS(c, 3, R32(0x830660u));  // 00258ADD movss xmm3, dword ptr [0x00830660]
    LoadSS(c, 2, R32(c.esi + 0x140u));  // 00258AE5 movss xmm2, dword ptr [esi+0x140]
    c.xmm[0] = c.xmm[1];  // 00258AED movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 00258AF0 mulss xmm0, [esp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x10u));  // 00258AF6 mulss xmm1, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00258AFC mulss xmm0, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00258B00 subss xmm2, xmm0
    LoadSS(c, 0, R32(c.esi + 0x144u));  // 00258B04 movss xmm0, dword ptr [esi+0x144]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00258B0C mulss xmm1, xmm3
    c.eax = c.edi + 0xD0u;  // 00258B10 lea eax, [edi+0xD0]
    c.esp = c.esp + 0x4u;  // 00258B16 add esp, 0x04
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00258B19 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.edi + 0x148u));  // 00258B1D movss xmm1, dword ptr [edi+0x148]
    W32(c.eax, 0x0u);  // 00258B25 mov dword ptr [eax], 0x00
    CallAt(c, 0x002AACB0, 0x00258B30);  // 00258B2B call 0x002AACB0
    c.eax = R32(c.edi + 0x23Cu);  // 00258B30 mov eax, [edi+0x23C]
    W32(c.eax, c.xmm[2].u[0]);  // 00258B36 movss [eax], xmm2
    c.ecx = R32(c.edi + 0x23Cu);  // 00258B3A mov ecx, [edi+0x23C]
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00258B40 movss [ecx+0x04], xmm0
    c.edx = R32(c.edi + 0x23Cu);  // 00258B45 mov edx, [edi+0x23C]
    W32(c.edx + 0x8u, c.xmm[1].u[0]);  // 00258B4B movss [edx+0x08], xmm1
    c.ecx = R32(c.edi + 0x23Cu);  // 00258B50 mov ecx, [edi+0x23C]
    c.eax = c.edi;  // 00258B56 mov eax, edi
    CallAt(c, 0x002BCF90, 0x00258B5D);  // 00258B58 call 0x002BCF90
    c.eax = R32(c.edi + 0x23Cu);  // 00258B5D mov eax, [edi+0x23C]
    c.ecx = R32(c.eax);  // 00258B63 mov ecx, [eax]
    W32(c.edi + 0x140u, c.ecx);  // 00258B65 mov [edi+0x140], ecx
    c.edx = R32(c.edi + 0x23Cu);  // 00258B6B mov edx, [edi+0x23C]
    c.eax = R32(c.edx + 0x4u);  // 00258B71 mov eax, [edx+0x04]
    W32(c.edi + 0x144u, c.eax);  // 00258B74 mov [edi+0x144], eax
    c.ecx = R32(c.edi + 0x23Cu);  // 00258B7A mov ecx, [edi+0x23C]
    c.edx = R32(c.ecx + 0x8u);  // 00258B80 mov edx, [ecx+0x08]
    W32(c.edi + 0x148u, c.edx);  // 00258B83 mov [edi+0x148], edx
    CallAt(c, 0x002D7FE0, 0x00258B8E);  // 00258B89 call 0x002D7FE0
    c.edi = Pop(c);  // 00258B8E pop edi
    c.esp = c.esp + 0x1Cu;  // 00258B8F add esp, 0x1C
    return Ret(c);  // 00258B92 ret
}

// Use_ToggleLink (00258BA0): use callback: toggles the link (linking clears byte +0x297).
void Use_ToggleLink(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00258BA0 push edi
    c.edi = R32(c.esp + 0x8u);  // 00258BA1 mov edi, [esp+0x08]
    c.ecx = R32(c.edi + 0xD0u);  // 00258BA5 mov ecx, [edi+0xD0]
    ua = c.ecx;
    c.eax = c.edi + 0xD0u;  // 00258BAD lea eax, [edi+0xD0]
    if (ua != 0) {  // 00258BB3 jz 0x00258BC1
        W32(c.eax, 0x0u);  // 00258BB5 mov dword ptr [eax], 0x00
        c.edi = Pop(c);  // 00258BBB pop edi
        return Jump(c, 0x002AACB0);  // 00258BBC jmp 0x002AACB0
    }
    W8(c.edi + 0x297u, uint8_t(0x0u));  // 00258BC1 mov byte ptr [edi+0x297], 0x00
    CallAt(c, 0x002D7FE0, 0x00258BCD);  // 00258BC8 call 0x002D7FE0
    c.edi = Pop(c);  // 00258BCD pop edi
    return Ret(c);  // 00258BCE ret
}

// RespawnItem (00258CE0): Q3's RespawnItem: for an item with a team ("RespawnItem: bad teammaster" without a
// master), a random member of the team chain (+0x37C) chosen with the title's rand; that item made solid again
// (contents +0x134 0x407C0008, flags +0x2A4 0x400 and +0xD4 1 cleared), linked (SV_LinkEntity) and its next think
// (+0x328) cleared
void RespawnItem(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00258CE0 push edi
    c.edi = R32(c.esp + 0x8u);  // 00258CE1 mov edi, [esp+0x08]
    c.eax = R32(c.edi + 0x2F8u);  // 00258CE5 mov eax, [edi+0x2F8]
    if (c.eax == 0) goto loc_00258D49;  // 00258CED jz 0x00258D49
    c.eax = c.eax + 0x6u;  // 00258CEF add eax, 0x06
    if (c.eax == 0) goto loc_00258D49;  // 00258CF2 jz 0x00258D49
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00258D49;  // 00258CF7 jz 0x00258D49
    c.eax = R32(c.edi + 0x380u);  // 00258CF9 mov eax, [edi+0x380]
    if (c.eax == 0) {  // 00258D01 jnz 0x00258D10
        Push(c, 0x83B6F0u);  // 00258D03 push 0x83B6F0
        CallAt(c, 0x00248AF0, 0x00258D0D);  // 00258D08 call 0x00248AF0
        c.esp = c.esp + 0x4u;  // 00258D0D add esp, 0x04
    }
    c.edi = R32(c.edi + 0x380u);  // 00258D10 mov edi, [edi+0x380]
    Push(c, c.esi);  // 00258D16 push esi
    c.esi = 0u;  // 00258D17 xor esi, esi
    ua = c.edi;
    c.eax = c.edi;  // 00258D1B mov eax, edi
    if (ua == 0) goto loc_00258D2B;  // 00258D1D jz 0x00258D2B
loc_00258D20:
    c.eax = R32(c.eax + 0x37Cu);  // 00258D20 mov eax, [eax+0x37C]
    c.esi = c.esi + 1u;  // 00258D26 inc esi
    if (c.eax != 0) goto loc_00258D20;  // 00258D29 jnz 0x00258D20
loc_00258D2B:
    CallAt(c, 0x001EFCC0, 0x00258D30);  // 00258D2B call 0x001EFCC0
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00258D30 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x258D31, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x258D31, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x258D31, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00258D31 idiv esi
    c.esi = Pop(c);  // 00258D33 pop esi
    if (int32_t(c.edx) <= 0) goto loc_00258D49;  // 00258D36 jle 0x00258D49
    goto loc_00258D40;  // 00258D38 jmp 0x00258D40
loc_00258D40:
    c.edx = c.edx - 1u;  // 00258D40 dec edx
    ua = c.edx;
    c.edi = R32(c.edi + 0x37Cu);  // 00258D41 mov edi, [edi+0x37C]
    if (ua != 0) goto loc_00258D40;  // 00258D47 jnz 0x00258D40
loc_00258D49:
    c.ecx = R32(c.edi + 0x2A4u);  // 00258D49 mov ecx, [edi+0x2A4]
    c.eax = R32(c.edi + 0xD4u);  // 00258D4F mov eax, [edi+0xD4]
    c.ecx = c.ecx & 0xFFFFFBFFu;  // 00258D55 and ecx, 0xFFFFFBFF
    c.eax = c.eax & 0xFFFFFFFEu;  // 00258D5B and eax, 0xFFFFFFFE
    W32(c.edi + 0x134u, 0x407C0008u);  // 00258D5E mov dword ptr [edi+0x134], 0x407C0008
    W32(c.edi + 0x2A4u, c.ecx);  // 00258D68 mov [edi+0x2A4], ecx
    W32(c.edi + 0xD4u, c.eax);  // 00258D6E mov [edi+0xD4], eax
    CallAt(c, 0x002D7FE0, 0x00258D79);  // 00258D74 call 0x002D7FE0
    W32(c.edi + 0x328u, 0x0u);  // 00258D79 mov dword ptr [edi+0x328], 0x00
    c.edi = Pop(c);  // 00258D83 pop edi
    return Ret(c);  // 00258D84 ret
}

// SelectSpawnPoint (00259000): (avoid point in EAX, angles out in EBX; cdecl origin out): Q3's SelectSpawnPoint.
void SelectSpawnPoint(X86Context& c) {
    Push(c, c.ebp);  // 00259000 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00259001 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 00259005 push esi
    Push(c, c.edi);  // 00259006 push edi
    c.edi = c.eax;  // 00259007 mov edi, eax
    CallAt(c, 0x0024EF50, 0x0025900E);  // 00259009 call 0x0024EF50
    c.edi = c.eax;  // 0025900E mov edi, eax
    CallAt(c, 0x00254FA0, 0x00259015);  // 00259010 call 0x00254FA0
    c.esi = c.eax;  // 00259015 mov esi, eax
    if (c.esi != c.edi) goto loc_0025902D;  // 00259019 jnz 0x0025902D
    CallAt(c, 0x00254FA0, 0x00259020);  // 0025901B call 0x00254FA0
    c.esi = c.eax;  // 00259020 mov esi, eax
    if (c.esi != c.edi) goto loc_0025902D;  // 00259024 jnz 0x0025902D
    CallAt(c, 0x00254FA0, 0x0025902B);  // 00259026 call 0x00254FA0
    c.esi = c.eax;  // 0025902B mov esi, eax
loc_0025902D:
    if (c.esi == 0) {  // 0025902F jnz 0x0025903E
        Push(c, 0x83BDD8u);  // 00259031 push 0x83BDD8
        CallAt(c, 0x00248AF0, 0x0025903B);  // 00259036 call 0x00248AF0
        c.esp = c.esp + 0x4u;  // 0025903B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x140u);  // 0025903E mov eax, [esi+0x140]
    W32(c.ebp, c.eax);  // 00259044 mov [ebp], eax
    c.ecx = R32(c.esi + 0x144u);  // 00259047 mov ecx, [esi+0x144]
    W32(c.ebp + 0x4u, c.ecx);  // 0025904D mov [ebp+0x04], ecx
    LoadSS(c, 0, R32(c.esi + 0x148u));  // 00259050 movss xmm0, dword ptr [esi+0x148]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEF8u));  // 00259058 addss xmm0, [0x0083EEF8]
    W32(c.ebp + 0x8u, c.xmm[0].u[0]);  // 00259060 movss [ebp+0x08], xmm0
    c.edx = R32(c.esi + 0x150u);  // 00259065 mov edx, [esi+0x150]
    W32(c.ebx, c.edx);  // 0025906B mov [ebx], edx
    c.eax = R32(c.esi + 0x154u);  // 0025906D mov eax, [esi+0x154]
    W32(c.ebx + 0x4u, c.eax);  // 00259073 mov [ebx+0x04], eax
    c.ecx = R32(c.esi + 0x158u);  // 00259076 mov ecx, [esi+0x158]
    c.edi = Pop(c);  // 0025907C pop edi
    c.eax = c.esi;  // 0025907D mov eax, esi
    c.esi = Pop(c);  // 0025907F pop esi
    W32(c.ebx + 0x8u, c.ecx);  // 00259080 mov [ebx+0x08], ecx
    c.ebp = Pop(c);  // 00259083 pop ebp
    return Ret(c);  // 00259084 ret
}

// BoxEntity_SetSolidity (00259180)
void BoxEntity_SetSolidity(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00259180 push edi
    c.edi = c.eax;  // 00259181 mov edi, eax
    c.edx = R32(c.edi + 0x10u);  // 00259183 mov edx, [edi+0x10]
    c.edx = c.edx | 0x2u;  // 00259186 or edx, 0x02
    ua = c.ecx;
    c.eax = 0x1u;  // 0025918B mov eax, 0x01
    W32(c.edi + 0x338u, 0xAu);  // 00259190 mov dword ptr [edi+0x338], 0x0A
    W32(c.edi + 0x134u, 0x401C0008u);  // 0025919A mov dword ptr [edi+0x134], 0x401C0008
    W32(c.edi + 0xD4u, c.eax);  // 002591A4 mov [edi+0xD4], eax
    W32(c.edi + 0x10u, c.edx);  // 002591AA mov [edi+0x10], edx
    if (ua != 0) {  // 002591AD jz 0x002591C6
        W32(c.edi + 0x2A0u, R32(c.edi + 0x2A0u) | c.eax);  // 002591AF or [edi+0x2A0], eax
        W32(c.edi + 0x134u, 0x405C0008u);  // 002591B5 mov dword ptr [edi+0x134], 0x405C0008
        CallAt(c, 0x002D7FE0, 0x002591C4);  // 002591BF call 0x002D7FE0
        c.edi = Pop(c);  // 002591C4 pop edi
        return Ret(c);  // 002591C5 ret
    }
    W32(c.edi + 0x2A0u, R32(c.edi + 0x2A0u) & 0xFFFFFFFEu);  // 002591C6 and dword ptr [edi+0x2A0], 0xFFFFFFFE
    W32(c.edi + 0x134u, 0x411C0008u);  // 002591CD mov dword ptr [edi+0x134], 0x411C0008
    CallAt(c, 0x002D7FE0, 0x002591DC);  // 002591D7 call 0x002D7FE0
    c.edi = Pop(c);  // 002591DC pop edi
    return Ret(c);  // 002591DD ret
}

// Vehicle_InitBrushModels (00259D60)
// each vehicle's collision brush model: the script_vehicle_collmap named by its def (+0x258 -> +0x48) gives the
// entity its model (+6), it is linked (0x002d87a0) and its contents set (0x800000, 0xa00000 with spawnflag 1)
void Vehicle_InitBrushModels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 00259D60 push edi
    c.edi = 0u;  // 00259D61 xor edi, edi
    if (uint32_t(R16(0x986000u)) <= (c.edi & 0xFFFF)) goto loc_00259DEA;  // 00259D6A jbe 0x00259DEA
    c.eax = 0u;  // 00259D6C xor eax, eax
    Push(c, c.esi);  // 00259D6E push esi
loc_00259D70:
    c.edx = R32(0x95F694u);  // 00259D70 mov edx, [0x0095F694]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x340u));  // 00259D76 imul eax, eax, 0x340
    c.ecx = R32(c.eax + c.edx * 1 + 0x170u);  // 00259D7C mov ecx, [eax+edx*1+0x170]
    c.eax = c.eax + c.edx;  // 00259D83 add eax, edx
    if (c.ecx == 0) goto loc_00259DDA;  // 00259D87 jz 0x00259DDA
    c.eax = c.ecx;  // 00259D89 mov eax, ecx
    Push(c, c.eax);  // 00259D8B push eax
    CallAt(c, 0x0024C330, 0x00259D91);  // 00259D8C call 0x0024C330
    c.esi = c.eax;  // 00259D91 mov esi, eax
    c.ecx = R32(c.esi + 0x258u);  // 00259D93 mov ecx, [esi+0x258]
    c.eax = R32(c.ecx + 0x48u);  // 00259D99 mov eax, [ecx+0x48]
    Push(c, c.eax);  // 00259D9C push eax
    CallAt(c, 0x0024C2C0, 0x00259DA2);  // 00259D9D call 0x0024C2C0
    c.esp = c.esp + 0x8u;  // 00259DA2 add esp, 0x08
    if (c.eax == 0) goto loc_00259DDA;  // 00259DA7 jz 0x00259DDA
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x6u)));  // 00259DA9 mov ax, word ptr [eax+0x06]
    if ((c.eax & 0xFFFF) == 0) goto loc_00259DDA;  // 00259DB0 jz 0x00259DDA
    W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 00259DB2 mov word ptr [esi+0x06], ax
    c.eax = c.esi;  // 00259DB6 mov eax, esi
    CallAt(c, 0x002D87A0, 0x00259DBD);  // 00259DB8 call 0x002D87A0
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x1u;
    W32(c.esi + 0x134u, 0x800000u);  // 00259DC4 mov dword ptr [esi+0x134], 0x800000
    if ((ua & ub) == 0) goto loc_00259DDA;  // 00259DCE jz 0x00259DDA
    W32(c.esi + 0x134u, 0xA00000u);  // 00259DD0 mov dword ptr [esi+0x134], 0xA00000
loc_00259DDA:
    c.edx = uint32_t(R16(0x986000u));  // 00259DDA movzx edx, word ptr [0x00986000]
    c.edi = c.edi + 1u;  // 00259DE1 inc edi
    c.eax = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));  // 00259DE2 movsx eax, di
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00259D70;  // 00259DE7 jl 0x00259D70
    c.esi = Pop(c);  // 00259DE9 pop esi
loc_00259DEA:
    c.edi = Pop(c);  // 00259DEA pop edi
    return Ret(c);  // 00259DEB ret
}

// Vehicle_ClipAgainstEntities (00259DF0)
// Vehicle_ClipAgainstEntities(self, triangles, brushes, entities, point, radius, out): the point (a sphere of radius)
// pushed out of what is around the vehicle, into out (first a copy of the point). Each listed entity (numbers from
// +0x30 of the entities list, its count at +0) still alive, not self, with collision data (+0xdc): the point is taken
// into the entity's space (G_GetEntityMatrix); a box (its +0x134 flag 0x800000) pushes it out to the radius when it is
// within the radius of the box (+0x10 .. +0x20) and below its top along the third axis (closer than 0x83eef8), a
// brush model pushes it out of each of its brushes (+0x04, 0x40 bytes each) it is below the top of
// (CM_PushPointOutOfBrush), and the result goes back to world space. Then the static brushes ({list +0x800, count
// +0x804}) below whose top the point is, and the triangles ({list +0x1000 of {model, triangle}, count +0x1004}) whose
// plane is not near flat (|normal z| up to 0x83ed28) and that the point is not behind
// (CM_PushSphereOutOfTriangle). Returns al: something pushed it. The frame (0x104 bytes, aligned) and its locals, the
// calls and their registers are the game's, as are the registers it leaves
void Vehicle_ClipAgainstEntities(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 00259DF0 push ebp
    c.ebp = c.esp;  // 00259DF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00259DF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x104u;  // 00259DF6 sub esp, 0x104
    c.eax = R32(c.ebp + 0x18u);  // 00259DFC mov eax, [ebp+0x18]
    c.edx = R32(c.eax);  // 00259DFF mov edx, [eax]
    Push(c, c.ebx);  // 00259E01 push ebx
    Push(c, c.esi);  // 00259E02 push esi
    c.esi = R32(c.ebp + 0x20u);  // 00259E03 mov esi, [ebp+0x20]
    c.ecx = c.esi;  // 00259E06 mov ecx, esi
    W32(c.ecx, c.edx);  // 00259E08 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00259E0A mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00259E0D mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 00259E10 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 00259E13 mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 00259E16 mov eax, [eax+0x0C]
    W32(c.ecx + 0xCu, c.eax);  // 00259E19 mov [ecx+0x0C], eax
    c.eax = R32(c.ebp + 0x14u);  // 00259E1C mov eax, [ebp+0x14]
    ua = R32(c.eax); ub = 0x0u;
    Push(c, c.edi);  // 00259E22 push edi
    W8(c.esp + 0x17u, uint8_t(0x0u));  // 00259E23 mov byte ptr [esp+0x17], 0x00
    W32(c.esp + 0x4Cu, 0x0u);  // 00259E28 mov dword ptr [esp+0x4C], 0x00
    if (int32_t(ua) <= int32_t(ub)) goto loc_0025A1D3;  // 00259E30 jle 0x0025A1D3
    c.eax = c.eax + 0x30u;  // 00259E36 add eax, 0x30
    W32(c.esp + 0x18u, c.eax);  // 00259E39 mov [esp+0x18], eax
    // 00259E3D lea ecx, [ecx] (filler)
loc_00259E40:
    c.ecx = R32(c.esp + 0x18u);  // 00259E40 mov ecx, [esp+0x18]
    c.ecx = R32(c.ecx);  // 00259E44 mov ecx, [ecx]
    c.eax = c.ecx;  // 00259E46 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00259E48 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025A1B2;  // 00259E52 jnl 0x0025A1B2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00259E58 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00259E5F shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0025A1B2;  // 00259E64 jnz 0x0025A1B2
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 00259E6A mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_0025A1B2;  // 00259E73 jz 0x0025A1B2
    if (c.ebx == R32(c.ebp + 0x8u)) goto loc_0025A1B2;  // 00259E7C jz 0x0025A1B2
    c.eax = R32(c.ebx + 0xDCu);  // 00259E82 mov eax, [ebx+0xDC]
    if (c.eax == 0) goto loc_0025A1B2;  // 00259E8A jz 0x0025A1B2
    c.edx = c.esp + 0x90u;  // 00259E90 lea edx, [esp+0x90]
    Push(c, c.edx);  // 00259E97 push edx
    Push(c, c.ebx);  // 00259E98 push ebx
    CallAt(c, 0x002DE120, 0x00259E9E);  // 00259E99 call 0x002DE120
    c.eax = R32(c.esi);  // 00259E9E mov eax, [esi]
    c.ecx = R32(c.esi + 0x4u);  // 00259EA0 mov ecx, [esi+0x04]
    c.edx = R32(c.esi + 0x8u);  // 00259EA3 mov edx, [esi+0x08]
    W32(c.esp + 0x50u, c.eax);  // 00259EA6 mov [esp+0x50], eax
    c.eax = R32(c.esi + 0xCu);  // 00259EAA mov eax, [esi+0x0C]
    W32(c.esp + 0x54u, c.ecx);  // 00259EAD mov [esp+0x54], ecx
    c.ecx = 0xCu;  // 00259EB1 mov ecx, 0x0C
    c.esi = c.esp + 0x90u;  // 00259EB6 lea esi, [esp+0x90]
    c.edi = c.esp + 0xE0u;  // 00259EBD lea edi, [esp+0xE0]
    x86_rep_movs(c, kernel::g_base, 4);  // 00259EC4 rep movsd
    c.xmm[5] = M128(c.esp + 0xF0u);  // 00259EC6 movaps xmm5, [esp+0xF0]
    c.xmm[2] = M128(c.esp + 0xE0u);  // 00259ECE movaps xmm2, [esp+0xE0]
    c.xmm[4] = M128(c.esp + 0x100u);  // 00259ED6 movaps xmm4, [esp+0x100]
    c.edi = R32(c.ebx + 0xDCu);  // 00259EDE mov edi, [ebx+0xDC]
    c.xmm[0] = c.xmm[2];  // 00259EE4 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[5], 0x44u);  // 00259EE7 shufps xmm0, xmm5, 0x44
    ShufPs(c.xmm[2], c.xmm[5], 0xEEu);  // 00259EEB shufps xmm2, xmm5, 0xEE
    c.xmm[1] = c.xmm[0];  // 00259EEF movaps xmm1, xmm0
    ShufPs(c.xmm[0], c.xmm[4], 0x5Du);  // 00259EF2 shufps xmm0, xmm4, 0x5D
    c.xmm[3] = c.xmm[0];  // 00259EF6 movaps xmm3, xmm0
    ShufPs(c.xmm[1], c.xmm[4], 0x08u);  // 00259EF9 shufps xmm1, xmm4, 0x08
    W32(c.esp + 0x5Cu, c.eax);  // 00259EFD mov [esp+0x5C], eax
    ua = R32(c.ebx + 0x134u); ub = 0x800000u;
    ShufPs(c.xmm[2], c.xmm[4], 0xA8u);  // 00259F0B shufps xmm2, xmm4, 0xA8
    c.xmm[4] = M128(c.esp + 0xC0u);  // 00259F0F movaps xmm4, [esp+0xC0]
    W32(c.esp + 0x58u, c.edx);  // 00259F17 mov [esp+0x58], edx
    c.xmm[0] = M128(c.esp + 0x50u);  // 00259F1B movaps xmm0, [esp+0x50]
    SubPs(c.xmm[0], c.xmm[4]);  // 00259F20 subps xmm0, xmm4
    c.xmm[5] = c.xmm[0];  // 00259F23 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0xAAu);  // 00259F26 shufps xmm5, xmm0, 0xAA
    MulPs(c.xmm[2], c.xmm[5]);  // 00259F2A mulps xmm2, xmm5
    c.xmm[5] = c.xmm[0];  // 00259F2D movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 00259F30 shufps xmm5, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[5]);  // 00259F34 mulps xmm3, xmm5
    c.xmm[5] = c.xmm[0];  // 00259F37 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x00u);  // 00259F3A shufps xmm5, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[5]);  // 00259F3E mulps xmm1, xmm5
    AddPs(c.xmm[1], c.xmm[3]);  // 00259F41 addps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 00259F44 movaps xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[2]);  // 00259F47 addps xmm0, xmm2
    M128(c.esp + 0x60u) = c.xmm[0];  // 00259F4A movaps [esp+0x60], xmm0
    if ((ua & ub) != 0) {  // 00259F4F jz 0x0025A089
        c.xmm[2] = M128(c.edi + 0x20u);  // 00259F55 movaps xmm2, [edi+0x20]
        c.xmm[3] = M128(c.esp + 0xB0u);  // 00259F59 movaps xmm3, [esp+0xB0]
        c.xmm[1] = c.xmm[0];  // 00259F61 movaps xmm1, xmm0
        SubPs(c.xmm[1], c.xmm[2]);  // 00259F64 subps xmm1, xmm2
        MulPs(c.xmm[1], c.xmm[3]);  // 00259F67 mulps xmm1, xmm3
        c.xmm[5] = c.xmm[1];  // 00259F6A movaps xmm5, xmm1
        c.xmm[6] = c.xmm[1];  // 00259F6D movaps xmm6, xmm1
        ShufPs(c.xmm[5], c.xmm[1], 0xAAu);  // 00259F70 shufps xmm5, xmm1, 0xAA
        ShufPs(c.xmm[6], c.xmm[1], 0x55u);  // 00259F74 shufps xmm6, xmm1, 0x55
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 00259F78 addss xmm1, xmm6
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00259F7C addss xmm1, xmm5
        M128(c.esp + 0xD0u) = c.xmm[1];  // 00259F80 movaps [esp+0xD0], xmm1
        LoadSS(c, 1, R32(0x83EEF8u));  // 00259F88 movss xmm1, dword ptr [0x0083EEF8]
        if (!(c.xmm[1].f[0] > F(c.esp + 0xD0u))) goto loc_0025A1AF;  // 00259F98 jbe 0x0025A1AF
        c.xmm[1] = M128(c.edi + 0x10u);  // 00259F9E movaps xmm1, [edi+0x10]
        c.xmm[5] = c.xmm[0];  // 00259FA2 movaps xmm5, xmm0
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = sse_max(a, b); } }  // 00259FA5 maxps xmm5, xmm1
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = sse_min(a, b); } }  // 00259FA8 minps xmm5, xmm2
        c.xmm[2] = c.xmm[0];  // 00259FAB movaps xmm2, xmm0
        SubPs(c.xmm[2], c.xmm[5]);  // 00259FAE subps xmm2, xmm5
        c.xmm[1] = c.xmm[2];  // 00259FB1 movaps xmm1, xmm2
        MulPs(c.xmm[1], c.xmm[2]);  // 00259FB4 mulps xmm1, xmm2
        c.xmm[5] = c.xmm[1];  // 00259FB7 movaps xmm5, xmm1
        ShufPs(c.xmm[5], c.xmm[1], 0xAAu);  // 00259FBA shufps xmm5, xmm1, 0xAA
        c.xmm[6] = c.xmm[1];  // 00259FBE movaps xmm6, xmm1
        ShufPs(c.xmm[6], c.xmm[1], 0x55u);  // 00259FC1 shufps xmm6, xmm1, 0x55
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 00259FC5 addss xmm1, xmm6
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00259FC9 addss xmm1, xmm5
        M128(c.esp + 0x80u) = c.xmm[1];  // 00259FCD movaps [esp+0x80], xmm1
        LoadSS(c, 1, R32(c.ebp + 0x1Cu));  // 00259FD5 movss xmm1, dword ptr [ebp+0x1C]
        c.xmm[5] = c.xmm[1];  // 00259FDA movaps xmm5, xmm1
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 00259FDD mulss xmm5, xmm1
        LoadSS(c, 1, R32(c.esp + 0x80u));  // 00259FE1 movss xmm1, dword ptr [esp+0x80]
        if (!(c.xmm[5].f[0] > c.xmm[1].f[0])) goto loc_0025A1AF;  // 00259FED jbe 0x0025A1AF
        if (!(c.xmm[1].f[0] > F(0x83EB4Cu))) goto loc_0025A1AF;  // 00259FFA jbe 0x0025A1AF
        x87_push(c, double(F(c.esp + 0x80u)));  // 0025A000 fld [esp+0x80]
        c.ecx = R32(c.ebp + 0x20u);  // 0025A007 mov ecx, [ebp+0x20]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0025A00A fsqrt
        W8(c.esp + 0x17u, uint8_t(0x1u));  // 0025A00C mov byte ptr [esp+0x17], 0x01
        { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0025A011 fst [esp+0x1C]
        x87_push(c, double(F(c.ebp + 0x1Cu)));  // 0025A015 fld [ebp+0x1C]
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s)); }  // 0025A018 fsub st0, st1
        LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0025A01A movss xmm1, dword ptr [esp+0x1C]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 0025A020 shufps xmm1, xmm1, 0x00
        c.xmm[5] = c.xmm[1];  // 0025A024 movaps xmm5, xmm1
        ShufPs(c.xmm[5], c.xmm[1], 0x00u);  // 0025A027 shufps xmm5, xmm1, 0x00
        { uint32_t ea = (uint32_t)(0x83EB94u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0025A02B fadd [0x0083EB94]
        DivPs(c.xmm[2], c.xmm[5]);  // 0025A031 divps xmm2, xmm5
        FstpF(c, c.esp + 0x1Cu);  // 0025A034 fstp [esp+0x1C]
        LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0025A038 movss xmm1, dword ptr [esp+0x1C]
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 0025A03E shufps xmm1, xmm1, 0x00
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025A042 fstp st0
        MulPs(c.xmm[1], c.xmm[2]);  // 0025A044 mulps xmm1, xmm2
        c.xmm[2] = M128(c.esp + 0xA0u);  // 0025A047 movaps xmm2, [esp+0xA0]
        AddPs(c.xmm[0], c.xmm[1]);  // 0025A04F addps xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 0025A052 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0025A055 shufps xmm1, xmm0, 0xAA
        MulPs(c.xmm[3], c.xmm[1]);  // 0025A059 mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 0025A05C movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 0025A05F shufps xmm1, xmm0, 0x55
        MulPs(c.xmm[2], c.xmm[1]);  // 0025A063 mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 0025A066 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 0025A069 shufps xmm1, xmm0, 0x00
        c.xmm[0] = M128(c.esp + 0x90u);  // 0025A06D movaps xmm0, [esp+0x90]
        MulPs(c.xmm[0], c.xmm[1]);  // 0025A075 mulps xmm0, xmm1
        AddPs(c.xmm[4], c.xmm[0]);  // 0025A078 addps xmm4, xmm0
        AddPs(c.xmm[4], c.xmm[2]);  // 0025A07B addps xmm4, xmm2
        AddPs(c.xmm[4], c.xmm[3]);  // 0025A07E addps xmm4, xmm3
        M128(c.ecx) = c.xmm[4];  // 0025A081 movaps [ecx], xmm4
        goto loc_0025A1AF;  // 0025A084 jmp 0x0025A1AF
    }
    c.eax = R32(c.edi);  // 0025A089 mov eax, [edi]
    c.ebx = 0u;  // 0025A08B xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, c.ebx);  // 0025A08F mov [esp+0x1C], ebx
    if (ua <= ub) goto loc_0025A167;  // 0025A093 jbe 0x0025A167
    // 0025A099 lea esp, [esp] (filler)
loc_0025A0A0:
    c.eax = R32(c.edi + 0x4u);  // 0025A0A0 mov eax, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0025A0A3 add eax, ebx
    c.edx = c.eax + 0x20u;  // 0025A0A5 lea edx, [eax+0x20]
    c.ecx = R32(c.edx);  // 0025A0A8 mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 0025A0AA mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0025A0AE mov ecx, [edx+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0025A0B1 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0025A0B5 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0025A0B8 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 0025A0BB mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0025A0BF mov [esp+0x3C], edx
    c.xmm[1] = M128(c.esp + 0x30u);  // 0025A0C3 movaps xmm1, [esp+0x30]
    c.ecx = c.eax + 0x10u;  // 0025A0C8 lea ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 0025A0CB mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 0025A0CD mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 0025A0D1 mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0025A0D4 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 0025A0D8 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0025A0DB mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 0025A0DE mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 0025A0E2 mov [esp+0x2C], ecx
    c.xmm[2] = M128(c.esp + 0x20u);  // 0025A0E6 movaps xmm2, [esp+0x20]
    AddPs(c.xmm[2], c.xmm[1]);  // 0025A0EB addps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0025A0EE movaps xmm1, xmm0
    SubPs(c.xmm[1], c.xmm[2]);  // 0025A0F1 subps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); MulPS(c.xmm[1], kernel::G<X86Xmm>(ea)); }  // 0025A0F4 mulps xmm1, [esp+0xB0]
    c.xmm[2] = c.xmm[1];  // 0025A0FC movaps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 0025A0FF movaps xmm3, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 0025A102 shufps xmm2, xmm1, 0xAA
    ShufPs(c.xmm[3], c.xmm[1], 0x55u);  // 0025A106 shufps xmm3, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0025A10A addss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0025A10E addss xmm1, xmm2
    M128(c.esp + 0x70u) = c.xmm[1];  // 0025A112 movaps [esp+0x70], xmm1
    LoadSS(c, 1, R32(0x83EEF8u));  // 0025A117 movss xmm1, dword ptr [0x0083EEF8]
    if (c.xmm[1].f[0] > F(c.esp + 0x70u)) {  // 0025A124 jbe 0x0025A151
        LoadSS(c, 2, R32(c.ebp + 0x1Cu));  // 0025A126 movss xmm2, dword ptr [ebp+0x1C]
        c.edx = c.esp + 0x60u;  // 0025A12B lea edx, [esp+0x60]
        Push(c, c.edx);  // 0025A12F push edx
        c.esi = c.edx;  // 0025A130 mov esi, edx
        CallAt(c, 0x002C6400, 0x0025A137);  // 0025A132 call 0x002C6400
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Bu)));  // 0025A137 mov cl, byte ptr [esp+0x1B]
        c.xmm[0] = M128(c.esp + 0x64u);  // 0025A13B movaps xmm0, [esp+0x64]
        c.xmm[4] = M128(c.esp + 0xC4u);  // 0025A140 movaps xmm4, [esp+0xC4]
        c.esp = c.esp + 0x4u;  // 0025A148 add esp, 0x04
        SetLow8(c.ecx, (c.ecx & 0xFF) | (c.eax & 0xFF));  // 0025A14B or cl, al
        W8(c.esp + 0x17u, uint8_t((c.ecx & 0xFF)));  // 0025A14D mov byte ptr [esp+0x17], cl
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0025A151 mov eax, [esp+0x1C]
    c.ecx = R32(c.edi);  // 0025A155 mov ecx, [edi]
    c.eax = c.eax + 1u;  // 0025A157 inc eax
    c.ebx = c.ebx + 0x40u;  // 0025A158 add ebx, 0x40
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.eax);  // 0025A15D mov [esp+0x1C], eax
    if (ua < ub) goto loc_0025A0A0;  // 0025A161 jb 0x0025A0A0
loc_0025A167:
    c.xmm[3] = M128(c.esp + 0xA0u);  // 0025A167 movaps xmm3, [esp+0xA0]
    c.eax = R32(c.ebp + 0x20u);  // 0025A16F mov eax, [ebp+0x20]
    c.xmm[1] = c.xmm[0];  // 0025A172 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0025A175 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[1];  // 0025A179 movaps xmm2, xmm1
    c.xmm[1] = M128(c.esp + 0xB0u);  // 0025A17C movaps xmm1, [esp+0xB0]
    MulPs(c.xmm[1], c.xmm[2]);  // 0025A184 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0025A187 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 0025A18A shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 0025A18E mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0025A191 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x00u);  // 0025A194 shufps xmm2, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x90u);  // 0025A198 movaps xmm0, [esp+0x90]
    MulPs(c.xmm[0], c.xmm[2]);  // 0025A1A0 mulps xmm0, xmm2
    AddPs(c.xmm[4], c.xmm[0]);  // 0025A1A3 addps xmm4, xmm0
    AddPs(c.xmm[4], c.xmm[3]);  // 0025A1A6 addps xmm4, xmm3
    AddPs(c.xmm[4], c.xmm[1]);  // 0025A1A9 addps xmm4, xmm1
    M128(c.eax) = c.xmm[4];  // 0025A1AC movaps [eax], xmm4
loc_0025A1AF:
    c.esi = R32(c.ebp + 0x20u);  // 0025A1AF mov esi, [ebp+0x20]
loc_0025A1B2:
    c.eax = R32(c.esp + 0x4Cu);  // 0025A1B2 mov eax, [esp+0x4C]
    c.edi = R32(c.esp + 0x18u);  // 0025A1B6 mov edi, [esp+0x18]
    c.ecx = R32(c.ebp + 0x14u);  // 0025A1BA mov ecx, [ebp+0x14]
    c.edx = R32(c.ecx);  // 0025A1BD mov edx, [ecx]
    c.eax = c.eax + 1u;  // 0025A1BF inc eax
    c.edi = c.edi + 0x4u;  // 0025A1C0 add edi, 0x04
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x4Cu, c.eax);  // 0025A1C5 mov [esp+0x4C], eax
    W32(c.esp + 0x18u, c.edi);  // 0025A1C9 mov [esp+0x18], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00259E40;  // 0025A1CD jl 0x00259E40
loc_0025A1D3:
    c.ebx = R32(c.ebp + 0x10u);  // 0025A1D3 mov ebx, [ebp+0x10]
    c.eax = R32(c.ebx + 0x804u);  // 0025A1D6 mov eax, [ebx+0x804]
    c.edi = 0u;  // 0025A1DC xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0025A1E0 mov [esp+0x18], eax
    if (int32_t(ua) <= 0) goto loc_0025A283;  // 0025A1E4 jle 0x0025A283
    // 0025A1EA lea ebx, [ebx] (filler)
loc_0025A1F0:
    c.edx = R32(c.ebx + 0x800u);  // 0025A1F0 mov edx, [ebx+0x800]
    c.eax = R32(c.edx + c.edi * 4);  // 0025A1F6 mov eax, [edx+edi*4]
    c.ecx = c.eax + 0x20u;  // 0025A1F9 lea ecx, [eax+0x20]
    c.edx = R32(c.ecx);  // 0025A1FC mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 0025A1FE mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 0025A202 mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0025A205 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 0025A209 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0025A20C mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 0025A20F mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 0025A213 mov [esp+0x2C], ecx
    c.xmm[0] = M128(c.esp + 0x20u);  // 0025A217 movaps xmm0, [esp+0x20]
    c.edx = c.eax + 0x10u;  // 0025A21C lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 0025A21F mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 0025A221 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0025A225 mov ecx, [edx+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0025A228 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0025A22C mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0025A22F mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 0025A232 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0025A236 mov [esp+0x3C], edx
    c.xmm[1] = M128(c.esp + 0x30u);  // 0025A23A movaps xmm1, [esp+0x30]
    AddPs(c.xmm[1], c.xmm[0]);  // 0025A23F addps xmm1, xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0025A242 movss xmm0, dword ptr [esi+0x08]
    M128(c.esp + 0x70u) = c.xmm[1];  // 0025A247 movaps [esp+0x70], xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x78u);  // 0025A24C subss xmm0, [esp+0x78]
    LoadSS(c, 1, R32(0x83EEF8u));  // 0025A252 movss xmm1, dword ptr [0x0083EEF8]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0025A276;  // 0025A25D jbe 0x0025A276
    LoadSS(c, 2, R32(c.ebp + 0x1Cu));  // 0025A25F movss xmm2, dword ptr [ebp+0x1C]
    Push(c, c.esi);  // 0025A264 push esi
    CallAt(c, 0x002C6400, 0x0025A26A);  // 0025A265 call 0x002C6400
    c.esp = c.esp + 0x4u;  // 0025A26A add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0025A276;  // 0025A26F jz 0x0025A276
    W8(c.esp + 0x17u, uint8_t(0x1u));  // 0025A271 mov byte ptr [esp+0x17], 0x01
loc_0025A276:
    c.eax = R32(c.esp + 0x18u);  // 0025A276 mov eax, [esp+0x18]
    c.edi = c.edi + 1u;  // 0025A27A inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0025A1F0;  // 0025A27D jl 0x0025A1F0
loc_0025A283:
    c.eax = R32(c.ebp + 0xCu);  // 0025A283 mov eax, [ebp+0x0C]
    c.eax = R32(c.eax + 0x1004u);  // 0025A286 mov eax, [eax+0x1004]
    c.edi = 0u;  // 0025A28C xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0025A290 mov [esp+0x18], eax
    if (int32_t(ua) <= 0) goto loc_0025A3E7;  // 0025A294 jle 0x0025A3E7
    // 0025A29A lea ebx, [ebx] (filler)
loc_0025A2A0:
    c.ecx = R32(c.ebp + 0xCu);  // 0025A2A0 mov ecx, [ebp+0x0C]
    c.edx = R32(c.ecx + 0x1000u);  // 0025A2A3 mov edx, [ecx+0x1000]
    c.ecx = R32(c.edx + c.edi * 8);  // 0025A2A9 mov ecx, [edx+edi*8]
    c.ebx = R32(c.ecx + 0x44u);  // 0025A2AC mov ebx, [ecx+0x44]
    c.eax = c.edx + c.edi * 8;  // 0025A2AF lea eax, [edx+edi*8]
    c.eax = R32(c.eax + 0x4u);  // 0025A2B2 mov eax, [eax+0x04]
    c.edx = c.eax;  // 0025A2B5 mov edx, eax
    c.edx = c.edx << 4u;  // 0025A2B7 shl edx, 0x04
    c.edx = c.edx + c.ebx;  // 0025A2BA add edx, ebx
    c.ebx = R32(c.edx);  // 0025A2BC mov ebx, [edx]
    W32(c.esp + 0x50u, c.ebx);  // 0025A2BE mov [esp+0x50], ebx
    c.ebx = R32(c.edx + 0x4u);  // 0025A2C2 mov ebx, [edx+0x04]
    W32(c.esp + 0x54u, c.ebx);  // 0025A2C5 mov [esp+0x54], ebx
    c.ebx = R32(c.edx + 0x8u);  // 0025A2C9 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0025A2CC mov edx, [edx+0x0C]
    W32(c.esp + 0x58u, c.ebx);  // 0025A2CF mov [esp+0x58], ebx
    x87_push(c, double(F(c.esp + 0x58u)));  // 0025A2D3 fld [esp+0x58]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0025A2D7 fabs
    W32(c.esp + 0x5Cu, c.edx);  // 0025A2D9 mov [esp+0x5C], edx
    x87_push(c, double(F(0x83ED28u)));  // 0025A2DD fld [0x0083ED28]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0025A2E3 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0025A2E5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025A2E7 fstp st0
    if (da > db) goto loc_0025A3DA;  // 0025A2E9 jnbe 0x0025A3DA
    c.xmm[1] = M128(c.esp + 0x50u);  // 0025A2EF movaps xmm1, [esp+0x50]
    c.xmm[2] = M128(c.esi);  // 0025A2F4 movaps xmm2, [esi]
    c.xmm[0] = c.xmm[1];  // 0025A2F7 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[2]);  // 0025A2FA mulps xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 0025A2FD movaps xmm2, xmm1
    c.xmm[3] = c.xmm[0];  // 0025A300 movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 0025A303 shufps xmm2, xmm1, 0xFF
    c.xmm[1] = c.xmm[0];  // 0025A307 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0025A30A shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 0025A30E shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0025A312 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0025A316 addss xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[2]);  // 0025A31A addps xmm0, xmm2
    M128(c.esp + 0x70u) = c.xmm[0];  // 0025A31D movaps [esp+0x70], xmm0
    c.xmm[0] = X86Xmm{};  // 0025A322 xorps xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.esp + 0x70u)) goto loc_0025A3DA;  // 0025A32A jnbe 0x0025A3DA
    c.edx = R32(c.ecx + 0x3Cu);  // 0025A330 mov edx, [ecx+0x3C]
    c.eax = R32(c.edx + c.eax * 4);  // 0025A333 mov eax, [edx+eax*4]
    c.ecx = R32(c.ecx + 0x34u);  // 0025A336 mov ecx, [ecx+0x34]
    c.edx = c.eax;  // 0025A339 mov edx, eax
    c.edx = c.edx & 0x3Fu;  // 0025A33B and edx, 0x3F
    c.edx = c.edx << 4u;  // 0025A33E shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 0025A341 add edx, ecx
    c.ebx = R32(c.edx);  // 0025A343 mov ebx, [edx]
    W32(c.esp + 0x60u, c.ebx);  // 0025A345 mov [esp+0x60], ebx
    c.ebx = R32(c.edx + 0x4u);  // 0025A349 mov ebx, [edx+0x04]
    W32(c.esp + 0x64u, c.ebx);  // 0025A34C mov [esp+0x64], ebx
    c.ebx = R32(c.edx + 0x8u);  // 0025A350 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0025A353 mov edx, [edx+0x0C]
    W32(c.esp + 0x6Cu, c.edx);  // 0025A356 mov [esp+0x6C], edx
    c.edx = c.eax;  // 0025A35A mov edx, eax
    c.edx = c.edx >> 6u;  // 0025A35C shr edx, 0x06
    c.edx = c.edx & 0x3Fu;  // 0025A35F and edx, 0x3F
    c.edx = c.edx << 4u;  // 0025A362 shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 0025A365 add edx, ecx
    c.eax = c.eax >> 12u;  // 0025A367 shr eax, 0x0C
    c.eax = c.eax & 0x3Fu;  // 0025A36A and eax, 0x3F
    W32(c.esp + 0x68u, c.ebx);  // 0025A36D mov [esp+0x68], ebx
    c.ebx = R32(c.edx);  // 0025A371 mov ebx, [edx]
    c.eax = c.eax << 4u;  // 0025A373 shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 0025A376 add eax, ecx
    c.ecx = R32(c.eax);  // 0025A378 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ebx);  // 0025A37A mov [esp+0x30], ebx
    c.ebx = R32(c.edx + 0x4u);  // 0025A37E mov ebx, [edx+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 0025A381 mov [esp+0x34], ebx
    c.ebx = R32(c.edx + 0x8u);  // 0025A385 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0025A388 mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 0025A38B mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x4u);  // 0025A38F mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0025A392 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0025A396 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 0025A399 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 0025A39D mov edx, [eax+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 0025A3A0 mov [esp+0x28], ecx
    c.eax = c.esp + 0x50u;  // 0025A3A4 lea eax, [esp+0x50]
    Push(c, c.eax);  // 0025A3A8 push eax
    c.ecx = c.esp + 0x24u;  // 0025A3A9 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0025A3AD push ecx
    c.ecx = R32(c.ebp + 0x1Cu);  // 0025A3AE mov ecx, [ebp+0x1C]
    W32(c.esp + 0x34u, c.edx);  // 0025A3B1 mov [esp+0x34], edx
    c.edx = c.esp + 0x38u;  // 0025A3B5 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0025A3B9 push edx
    c.eax = c.esp + 0x6Cu;  // 0025A3BA lea eax, [esp+0x6C]
    Push(c, c.eax);  // 0025A3BE push eax
    Push(c, c.ecx);  // 0025A3BF push ecx
    c.ecx = c.esi;  // 0025A3C0 mov ecx, esi
    c.eax = c.esi;  // 0025A3C2 mov eax, esi
    W32(c.esp + 0x4Cu, c.ebx);  // 0025A3C4 mov [esp+0x4C], ebx
    CallAt(c, 0x002D1F30, 0x0025A3CD);  // 0025A3C8 call 0x002D1F30
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x2Bu)));  // 0025A3CD mov cl, byte ptr [esp+0x2B]
    c.esp = c.esp + 0x14u;  // 0025A3D1 add esp, 0x14
    SetLow8(c.ecx, (c.ecx & 0xFF) | (c.eax & 0xFF));  // 0025A3D4 or cl, al
    W8(c.esp + 0x17u, uint8_t((c.ecx & 0xFF)));  // 0025A3D6 mov byte ptr [esp+0x17], cl
loc_0025A3DA:
    c.eax = R32(c.esp + 0x18u);  // 0025A3DA mov eax, [esp+0x18]
    c.edi = c.edi + 1u;  // 0025A3DE inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0025A2A0;  // 0025A3E1 jl 0x0025A2A0
loc_0025A3E7:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x17u)));  // 0025A3E7 mov al, byte ptr [esp+0x17]
    c.edi = Pop(c);  // 0025A3EB pop edi
    c.esi = Pop(c);  // 0025A3EC pop esi
    c.ebx = Pop(c);  // 0025A3ED pop ebx
    c.esp = c.ebp;  // 0025A3EE mov esp, ebp
    c.ebp = Pop(c);  // 0025A3F0 pop ebp
    return Ret(c);  // 0025A3F1 ret
}

// Vehicle_ApplyPush (0025A400)
// a push on a vehicle entity (+0x248): the push against its forward and right axes (from its angles +0xe0) into
// +0x1e8 / +0x1ec (normalised unless 0), +0x1f0 = 1, +0x1f4 = 0, then scaled by its def's +0x54 / +0x58 and by
// scale (kept from 0 to 1, in its argument slot, slot); +0x1f8 = the entity's +0x2fc * a3, +0x1fc = a4
void Vehicle_ApplyPush(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.eax = R32(c.esp + 0x4u);  // 0025A400 mov eax, [esp+0x04]
    c.esp = c.esp - 0x38u;  // 0025A404 sub esp, 0x38
    Push(c, c.ebx);  // 0025A407 push ebx
    c.ebx = R32(c.eax + 0x248u);  // 0025A408 mov ebx, [eax+0x248]
    ua = c.ebx;
    Push(c, c.ebp);  // 0025A410 push ebp
    c.ebp = R32(c.esp + 0x48u);  // 0025A411 mov ebp, [esp+0x48]
    if (ua == 0) goto loc_0025A5EE;  // 0025A415 jz 0x0025A5EE
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x178u)))));  // 0025A41B movsx ecx, word ptr [ebx+0x178]
    c.edx = R32(c.ecx * 4 + 0x950A28u);  // 0025A422 mov edx, [ecx*4+0x950A28]
    c.xmm[1] = X86Xmm{};  // 0025A429 xorps xmm1, xmm1
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0025A42C movss xmm0, dword ptr [esp+0x4C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xCu, c.edx);  // 0025A435 mov [esp+0x0C], edx
    if (!(fa > fb)) {  // 0025A439 jnbe 0x0025A448
        LoadSS(c, 1, R32(0x83EB20u));  // 0025A43B movss xmm1, dword ptr [0x0083EB20]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0025A44E;  // 0025A446 jbe 0x0025A44E
    }
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0025A448 movss [esp+0x4C], xmm1
loc_0025A44E:
    Push(c, c.esi);  // 0025A44E push esi
    Push(c, c.edi);  // 0025A44F push edi
    c.eax = c.esp + 0x24u;  // 0025A450 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0025A454 push eax
    c.ecx = c.ebx + 0xE0u;  // 0025A455 lea ecx, [ebx+0xE0]
    Push(c, c.ecx);  // 0025A45B push ecx
    c.esi = c.esp + 0x44u;  // 0025A45C lea esi, [esp+0x44]
    c.edi = c.esp + 0x20u;  // 0025A460 lea edi, [esp+0x20]
    CallAt(c, 0x002A2AF0, 0x0025A469);  // 0025A464 call 0x002A2AF0
    LoadSS(c, 4, R32(c.ebp + 0x8u));  // 0025A469 movss xmm4, dword ptr [ebp+0x08]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x34u));  // 0025A46E mulss xmm4, [esp+0x34]
    LoadSS(c, 5, R32(c.ebp + 0x4u));  // 0025A474 movss xmm5, dword ptr [ebp+0x04]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x30u));  // 0025A479 mulss xmm5, [esp+0x30]
    c.xmm[0] = X86Xmm{};  // 0025A47F xorps xmm0, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 0025A482 addss xmm4, xmm5
    LoadSS(c, 5, R32(c.ebp));  // 0025A486 movss xmm5, dword ptr [ebp]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x2Cu));  // 0025A48B mulss xmm5, [esp+0x2C]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 0025A491 addss xmm4, xmm5
    W32(c.ebx + 0x1E8u, c.xmm[4].u[0]);  // 0025A495 movss [ebx+0x1E8], xmm4
    LoadSS(c, 4, R32(c.ebp + 0x8u));  // 0025A49D movss xmm4, dword ptr [ebp+0x08]
    c.xmm[3] = c.xmm[0];  // 0025A4A2 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x28u);  // 0025A4A5 subss xmm3, [esp+0x28]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0025A4AB mulss xmm4, xmm3
    LoadSS(c, 3, R32(c.ebp + 0x4u));  // 0025A4AF movss xmm3, dword ptr [ebp+0x04]
    c.xmm[2] = c.xmm[0];  // 0025A4B4 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x24u);  // 0025A4B7 subss xmm2, [esp+0x24]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0025A4BD mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.ebp));  // 0025A4C1 movss xmm2, dword ptr [ebp]
    c.xmm[1] = c.xmm[0];  // 0025A4C6 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 0025A4C9 subss xmm1, [esp+0x20]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0025A4CF mulss xmm2, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0025A4D3 addss xmm4, xmm3
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0025A4D7 addss xmm4, xmm2
    c.xmm[1] = c.xmm[0];  // 0025A4DB movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 0025A4DE subss xmm1, xmm4
    W32(c.ebx + 0x1ECu, c.xmm[1].u[0]);  // 0025A4E2 movss [ebx+0x1EC], xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 0025A4EA movss xmm1, dword ptr [0x0083EB20]
    W32(c.ebx + 0x1F0u, c.xmm[1].u[0]);  // 0025A4F2 movss [ebx+0x1F0], xmm1
    W32(c.ebx + 0x1F4u, c.xmm[0].u[0]);  // 0025A4FA movss [ebx+0x1F4], xmm0
    LoadSS(c, 1, R32(c.ebx + 0x1E8u));  // 0025A502 movss xmm1, dword ptr [ebx+0x1E8]
    LoadSS(c, 0, R32(c.ebx + 0x1ECu));  // 0025A50A movss xmm0, dword ptr [ebx+0x1EC]
    c.xmm[2] = c.xmm[1];  // 0025A512 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0025A515 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0025A519 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0025A51C mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0025A520 addss xmm2, xmm1
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0025A524 movss [esp+0x18], xmm2
    x87_push(c, double(F(c.esp + 0x18u)));  // 0025A52A fld [esp+0x18]
    c.esp = c.esp + 0x8u;  // 0025A52E add esp, 0x08
    CallAt(c, 0x0033ACF4, 0x0025A536);  // 0025A531 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 0025A536 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0025A53A fld [esp+0x10]
    c.edi = Pop(c);  // 0025A53E pop edi
    FstpF(c, c.esp + 0xCu);  // 0025A53F fstp [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 0025A543 fld [0x0083EAFC]
    c.esi = Pop(c);  // 0025A549 pop esi
    x87_push(c, double(F(c.esp + 0x8u)));  // 0025A54A fld [esp+0x08]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0025A54E fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025A550 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0025A552 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0025A556 jnp 0x0025A58A
        LoadSS(c, 0, R32(0x83EB20u));  // 0025A558 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x8u);  // 0025A560 divss xmm0, [esp+0x08]
        LoadSS(c, 1, R32(c.ebx + 0x1E8u));  // 0025A566 movss xmm1, dword ptr [ebx+0x1E8]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0025A56E mulss xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx + 0x1ECu));  // 0025A572 mulss xmm0, [ebx+0x1EC]
        W32(c.ebx + 0x1E8u, c.xmm[1].u[0]);  // 0025A57A movss [ebx+0x1E8], xmm1
        W32(c.ebx + 0x1ECu, c.xmm[0].u[0]);  // 0025A582 movss [ebx+0x1EC], xmm0
    }
    c.eax = R32(c.esp + 0xCu);  // 0025A58A mov eax, [esp+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x54u));  // 0025A58E movss xmm1, dword ptr [eax+0x54]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebx + 0x1E8u));  // 0025A593 mulss xmm1, [ebx+0x1E8]
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0025A59B movss xmm0, dword ptr [esp+0x4C]
    c.edx = R32(c.esp + 0x44u);  // 0025A5A1 mov edx, [esp+0x44]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0025A5A5 mulss xmm1, xmm0
    W32(c.ebx + 0x1E8u, c.xmm[1].u[0]);  // 0025A5A9 movss [ebx+0x1E8], xmm1
    LoadSS(c, 1, R32(c.eax + 0x58u));  // 0025A5B1 movss xmm1, dword ptr [eax+0x58]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebx + 0x1ECu));  // 0025A5B6 mulss xmm1, [ebx+0x1EC]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0025A5BE mulss xmm1, xmm0
    W32(c.ebx + 0x1ECu, c.xmm[1].u[0]);  // 0025A5C2 movss [ebx+0x1EC], xmm1
    LoadSS(c, 0, R32(c.edx + 0x2FCu));  // 0025A5CA movss xmm0, dword ptr [edx+0x2FC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x50u));  // 0025A5D2 mulss xmm0, [esp+0x50]
    W32(c.ebx + 0x1F8u, c.xmm[0].u[0]);  // 0025A5D8 movss [ebx+0x1F8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0025A5E0 movss xmm0, dword ptr [esp+0x54]
    W32(c.ebx + 0x1FCu, c.xmm[0].u[0]);  // 0025A5E6 movss [ebx+0x1FC], xmm0
loc_0025A5EE:
    c.ebp = Pop(c);  // 0025A5EE pop ebp
    c.ebx = Pop(c);  // 0025A5EF pop ebx
    c.esp = c.esp + 0x38u;  // 0025A5F0 add esp, 0x38
    return Ret(c);  // 0025A5F3 ret
}

// Vehicle_InitRecord (0025A600): a vehicle's recorded path set up (in: ECX, EAX)
void Vehicle_InitRecord(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0025A600 push ebp
    c.ebp = c.esp;  // 0025A601 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0025A603 and esp, 0xFFFFFFF0
    Push(c, c.ecx);  // 0025A606 push ecx
    Push(c, c.ebx);  // 0025A607 push ebx
    Push(c, c.esi);  // 0025A608 push esi
    Push(c, c.edi);  // 0025A609 push edi
    c.edi = c.eax;  // 0025A60A mov edi, eax
    c.esi = c.ecx;  // 0025A60C mov esi, ecx
    CallAt(c, 0x002492F0, 0x0025A613);  // 0025A60E call 0x002492F0
    c.ecx = c.esi;  // 0025A613 mov ecx, esi
    CallAt(c, 0x0024BFD0, 0x0025A61A);  // 0025A615 call 0x0024BFD0
    c.eax = R32(c.esi + 0x224u);  // 0025A61A mov eax, [esi+0x224]
    LoadSS(c, 0, R32(0x83EB34u));  // 0025A620 movss xmm0, dword ptr [0x0083EB34]
    LoadSS(c, 1, R32(0x83EF10u));  // 0025A628 movss xmm1, dword ptr [0x0083EF10]
    c.ebx = 0u;  // 0025A630 xor ebx, ebx
    W32(c.edi + 0x170u, c.eax);  // 0025A632 mov [edi+0x170], eax
    SetLow16(c.eax, uint32_t(R16(c.ebp + 0x8u)));  // 0025A638 mov ax, word ptr [ebp+0x08]
    W16(c.edi + 0x178u, uint16_t((c.eax & 0xFFFF)));  // 0025A63C mov word ptr [edi+0x178], ax
    c.eax = 0xFFFFFFFFu;  // 0025A643 mov eax, 0xFFFFFFFF
    W32(c.edi + 0x17Cu, c.xmm[0].u[0]);  // 0025A648 movss [edi+0x17C], xmm0
    c.xmm[0] = X86Xmm{};  // 0025A650 xorps xmm0, xmm0
    W16(c.edi + 0x17Au, uint16_t((c.eax & 0xFFFF)));  // 0025A653 mov word ptr [edi+0x17A], ax
    W32(c.edi + 0x180u, c.ebx);  // 0025A65A mov [edi+0x180], ebx
    W32(c.edi + 0x188u, c.ebx);  // 0025A660 mov [edi+0x188], ebx
    W32(c.edi + 0x18Cu, c.ebx);  // 0025A666 mov [edi+0x18C], ebx
    W32(c.edi + 0x190u, c.ebx);  // 0025A66C mov [edi+0x190], ebx
    W32(c.edi + 0x194u, c.ebx);  // 0025A672 mov [edi+0x194], ebx
    W32(c.edi + 0x1A8u, c.xmm[0].u[0]);  // 0025A678 movss [edi+0x1A8], xmm0
    W32(c.edi + 0x1ACu, c.ebx);  // 0025A680 mov [edi+0x1AC], ebx
    W32(c.edi + 0x1B0u, c.ebx);  // 0025A686 mov [edi+0x1B0], ebx
    W32(c.edi + 0x1B4u, c.xmm[0].u[0]);  // 0025A68C movss [edi+0x1B4], xmm0
    W32(c.edi + 0x1B8u, c.xmm[0].u[0]);  // 0025A694 movss [edi+0x1B8], xmm0
    W32(c.edi + 0x1BCu, c.xmm[0].u[0]);  // 0025A69C movss [edi+0x1BC], xmm0
    W32(c.edi + 0x1C4u, c.xmm[0].u[0]);  // 0025A6A4 movss [edi+0x1C4], xmm0
    W32(c.edi + 0x1C0u, c.xmm[1].u[0]);  // 0025A6AC movss [edi+0x1C0], xmm1
    W32(c.edi + 0x1C8u, c.ebx);  // 0025A6B4 mov [edi+0x1C8], ebx
    W32(c.edi + 0x1CCu, c.ebx);  // 0025A6BA mov [edi+0x1CC], ebx
    W32(c.edi + 0x1D0u, c.xmm[0].u[0]);  // 0025A6C0 movss [edi+0x1D0], xmm0
    W32(c.edi + 0x1D4u, c.xmm[0].u[0]);  // 0025A6C8 movss [edi+0x1D4], xmm0
    W32(c.edi + 0x1D8u, c.xmm[0].u[0]);  // 0025A6D0 movss [edi+0x1D8], xmm0
    W32(c.edi + 0x1DCu, c.xmm[0].u[0]);  // 0025A6D8 movss [edi+0x1DC], xmm0
    W32(c.edi + 0x1E0u, c.xmm[0].u[0]);  // 0025A6E0 movss [edi+0x1E0], xmm0
    W32(c.edi + 0x1E4u, c.xmm[0].u[0]);  // 0025A6E8 movss [edi+0x1E4], xmm0
    W32(c.edi + 0x1E8u, c.xmm[0].u[0]);  // 0025A6F0 movss [edi+0x1E8], xmm0
    W32(c.edi + 0x1ECu, c.xmm[0].u[0]);  // 0025A6F8 movss [edi+0x1EC], xmm0
    W32(c.edi + 0x1F0u, c.xmm[0].u[0]);  // 0025A700 movss [edi+0x1F0], xmm0
    W32(c.edi + 0x1F4u, c.xmm[0].u[0]);  // 0025A708 movss [edi+0x1F4], xmm0
    W32(c.edi + 0x1F8u, c.xmm[0].u[0]);  // 0025A710 movss [edi+0x1F8], xmm0
    W32(c.edi + 0x1FCu, c.xmm[0].u[0]);  // 0025A718 movss [edi+0x1FC], xmm0
    W32(c.edi + 0x204u, c.ebx);  // 0025A720 mov [edi+0x204], ebx
    W32(c.edi + 0x208u, c.ebx);  // 0025A726 mov [edi+0x208], ebx
    c.ecx = c.esi + 0x150u;  // 0025A72C lea ecx, [esi+0x150]
    Push(c, c.ecx);  // 0025A732 push ecx
    c.edx = c.esi + 0x140u;  // 0025A733 lea edx, [esi+0x140]
    W32(c.edi + 0x21Cu, c.eax);  // 0025A739 mov [edi+0x21C], eax
    W32(c.edi + 0x220u, c.eax);  // 0025A73F mov [edi+0x220], eax
    W32(c.edi + 0x224u, c.eax);  // 0025A745 mov [edi+0x224], eax
    W32(c.edi + 0x228u, c.eax);  // 0025A74B mov [edi+0x228], eax
    W32(c.edi + 0x20Cu, c.eax);  // 0025A751 mov [edi+0x20C], eax
    W32(c.edi + 0x210u, c.eax);  // 0025A757 mov [edi+0x210], eax
    W32(c.edi + 0x214u, c.eax);  // 0025A75D mov [edi+0x214], eax
    W32(c.edi + 0x218u, c.eax);  // 0025A763 mov [edi+0x218], eax
    W32(c.edi + 0x234u, c.eax);  // 0025A769 mov [edi+0x234], eax
    Push(c, c.edx);  // 0025A76F push edx
    c.eax = c.esi;  // 0025A770 mov eax, esi
    W32(c.edi + 0x23Cu, c.xmm[0].u[0]);  // 0025A772 movss [edi+0x23C], xmm0
    W32(c.edi + 0x240u, c.xmm[0].u[0]);  // 0025A77A movss [edi+0x240], xmm0
    W32(c.edi + 0x2F4u, c.ebx);  // 0025A782 mov [edi+0x2F4], ebx
    W32(c.edi + 0x2FCu, c.ebx);  // 0025A788 mov [edi+0x2FC], ebx
    W8(c.edi + 0x238u, uint8_t((c.ebx & 0xFF)));  // 0025A78E mov byte ptr [edi+0x238], bl
    W32(c.edi + 0x300u, c.ebx);  // 0025A794 mov [edi+0x300], ebx
    CallAt(c, 0x00255220, 0x0025A79F);  // 0025A79A call 0x00255220
    c.esi = R32(c.esi + 0x22Cu);  // 0025A79F mov esi, [esi+0x22C]
    c.esp = c.esp + 0x8u;  // 0025A7A5 add esp, 0x08
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0xCu, c.esi);  // 0025A7AA mov [esp+0x0C], esi
    if (ua == ub) goto loc_0025A808;  // 0025A7AE jz 0x0025A808
    if (R32(c.esi + 0x20u) == c.ebx) goto loc_0025A808;  // 0025A7B3 jz 0x0025A808
    SetLow8(c.ecx, uint32_t(R8(0x98E904u)));  // 0025A7B5 mov cl, byte ptr [0x0098E904]
    c.eax = 0x1u;  // 0025A7BB mov eax, 0x01
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 0025A7C2 jnz 0x0025A7E1
        c.ecx = R32(0x98E904u);  // 0025A7C4 mov ecx, [0x0098E904]
        c.ecx = c.ecx | c.eax;  // 0025A7CA or ecx, eax
        c.edx = 0x83A444u;  // 0025A7CC mov edx, 0x83A444
        W32(0x98E904u, c.ecx);  // 0025A7D1 mov [0x0098E904], ecx
        CallAt(c, 0x00292FE0, 0x0025A7DC);  // 0025A7D7 call 0x00292FE0
        W32(0x98E900u, c.eax);  // 0025A7DC mov [0x0098E900], eax
    }
    c.esi = R32(0x98E900u);  // 0025A7E1 mov esi, [0x0098E900]
    c.eax = R32(c.esp + 0xCu);  // 0025A7E7 mov eax, [esp+0x0C]
    CallAt(c, 0x0023AEA0, 0x0025A7F0);  // 0025A7EB call 0x0023AEA0
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0025A808;  // 0025A7F2 jl 0x0025A808
    c.ecx = R32(c.esp + 0xCu);  // 0025A7F4 mov ecx, [esp+0x0C]
    c.edx = R32(c.ecx + 0x20u);  // 0025A7F8 mov edx, [ecx+0x20]
    c.eax = c.eax << 6u;  // 0025A7FB shl eax, 0x06
    c.eax = R32(c.eax + c.edx * 1 + 0x68u);  // 0025A7FE mov eax, [eax+edx*1+0x68]
    W32(c.edi + 0x1C0u, c.eax);  // 0025A802 mov [edi+0x1C0], eax
loc_0025A808:
    c.edi = Pop(c);  // 0025A808 pop edi
    c.esi = Pop(c);  // 0025A809 pop esi
    c.ebx = Pop(c);  // 0025A80A pop ebx
    c.esp = c.ebp;  // 0025A80B mov esp, ebp
    c.ebp = Pop(c);  // 0025A80D pop ebp
    return Ret(c);  // 0025A80E ret
}

// SP_func_pendulum (0025ABE0): the func_pendulum spawn function: speed (default 30), dmg (2) and phase spawn keys,
// the brush model set, the swing period from the length (at least 8) and g_gravity, the trajectory set from the
// angles
void SP_func_pendulum(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x8u;  // 0025ABE0 sub esp, 0x08
    Push(c, c.ebx);  // 0025ABE3 push ebx
    c.ebx = R32(0x98E920u);  // 0025ABE4 mov ebx, [0x0098E920]
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);  // 0025ABED push esi
    Push(c, c.edi);  // 0025ABEE push edi
    if ((ua & ub) == 0) {  // 0025ABEF jnz 0x0025AC09
        c.ebx = c.ebx | 0x1u;  // 0025ABF1 or ebx, 0x01
        c.edx = 0x833A44u;  // 0025ABF4 mov edx, 0x833A44
        W32(0x98E920u, c.ebx);  // 0025ABF9 mov [0x0098E920], ebx
        CallAt(c, 0x00292FE0, 0x0025AC04);  // 0025ABFF call 0x00292FE0
        W32(0x98E91Cu, c.eax);  // 0025AC04 mov [0x0098E91C], eax
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {  // 0025AC0C jnz 0x0025AC26
        c.ebx = c.ebx | 0x2u;  // 0025AC0E or ebx, 0x02
        c.edx = 0x83B060u;  // 0025AC11 mov edx, 0x83B060
        W32(0x98E920u, c.ebx);  // 0025AC16 mov [0x0098E920], ebx
        CallAt(c, 0x00292FE0, 0x0025AC21);  // 0025AC1C call 0x00292FE0
        W32(0x98E918u, c.eax);  // 0025AC21 mov [0x0098E918], eax
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 0025AC29 jnz 0x0025AC43
        c.ebx = c.ebx | 0x4u;  // 0025AC2B or ebx, 0x04
        c.edx = 0x83B050u;  // 0025AC2E mov edx, 0x83B050
        W32(0x98E920u, c.ebx);  // 0025AC33 mov [0x0098E920], ebx
        CallAt(c, 0x00292FE0, 0x0025AC3E);  // 0025AC39 call 0x00292FE0
        W32(0x98E914u, c.eax);  // 0025AC3E mov [0x0098E914], eax
    }
    c.edx = R32(0x98E91Cu);  // 0025AC43 mov edx, [0x0098E91C]
    c.eax = c.esp + 0x10u;  // 0025AC49 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0025AC4D push eax
    Push(c, 0x41F00000u);  // 0025AC4E push 0x41F00000
    CallAt(c, 0x00249DA0, 0x0025AC58);  // 0025AC53 call 0x00249DA0
    c.esi = R32(c.esp + 0x20u);  // 0025AC58 mov esi, [esp+0x20]
    c.edx = R32(0x98E918u);  // 0025AC5C mov edx, [0x0098E918]
    c.edi = c.esi + 0x358u;  // 0025AC62 lea edi, [esi+0x358]
    Push(c, 0x2u);  // 0025AC68 push 0x02
    CallAt(c, 0x00249D40, 0x0025AC6F);  // 0025AC6A call 0x00249D40
    c.edx = R32(0x98E914u);  // 0025AC6F mov edx, [0x0098E914]
    c.ecx = c.esp + 0x18u;  // 0025AC75 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0025AC79 push ecx
    Push(c, 0x0u);  // 0025AC7A push 0x00
    CallAt(c, 0x00249DA0, 0x0025AC81);  // 0025AC7C call 0x00249DA0
    c.esp = c.esp + 0x14u;  // 0025AC81 add esp, 0x14
    c.eax = c.esi;  // 0025AC84 mov eax, esi
    CallAt(c, 0x002D87A0, 0x0025AC8B);  // 0025AC86 call 0x002D87A0
    x87_push(c, double(F(c.esi + 0xE8u)));  // 0025AC8B fld [esi+0xE8]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0025AC91 fabs
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0025AC93 fst [esp+0x18]
    x87_push(c, double(F(0x83ED78u)));  // 0025AC97 fld [0x0083ED78]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0025AC9D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025AC9F fstp st0
    if (da > db) {  // 0025ACA1 jbe 0x0025ACB1
        LoadSS(c, 0, R32(0x83ED78u));  // 0025ACA3 movss xmm0, dword ptr [0x0083ED78]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025ACAB movss [esp+0x18], xmm0
    }
    x87_push(c, double(F(c.esp + 0x18u)));  // 0025ACB1 fld [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0025ACB5 fmul [0x0083EC9C]
    { uint32_t ea = (uint32_t)(0x94D450u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0025ACBB fdivr [0x0094D450]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0025ACC1 fsqrt
    { uint32_t ea = (uint32_t)(0x83F118u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0025ACC3 fmul [0x0083F118]
    x87_push(c, double(F(0x83EB9Cu)));  // 0025ACC9 fld [0x0083EB9C]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s)); }  // 0025ACCF fdiv st0, st1
    CallAt(c, 0x001F0BF4, 0x0025ACD6);  // 0025ACD1 call 0x001F0BF4
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025ACD6 fstp st0
    c.edi = c.eax;  // 0025ACD8 mov edi, eax
    W32(c.esi + 0x1Cu, c.edi);  // 0025ACDA mov [esi+0x1C], edi
    CallAt(c, 0x002583F0, 0x0025ACE2);  // 0025ACDD call 0x002583F0
    c.edx = R32(c.esi + 0x140u);  // 0025ACE2 mov edx, [esi+0x140]
    c.ecx = R32(c.esi + 0x148u);  // 0025ACE8 mov ecx, [esi+0x148]
    W32(c.esi + 0x20u, c.edx);  // 0025ACEE mov [esi+0x20], edx
    c.eax = R32(c.esi + 0x144u);  // 0025ACF1 mov eax, [esi+0x144]
    W32(c.esi + 0x28u, c.ecx);  // 0025ACF7 mov [esi+0x28], ecx
    c.ecx = R32(c.esi + 0x158u);  // 0025ACFA mov ecx, [esi+0x158]
    W32(c.esi + 0x24u, c.eax);  // 0025AD00 mov [esi+0x24], eax
    c.edx = R32(c.esi + 0x150u);  // 0025AD03 mov edx, [esi+0x150]
    W32(c.esi + 0x44u, c.edx);  // 0025AD09 mov [esi+0x44], edx
    c.eax = R32(c.esi + 0x154u);  // 0025AD0C mov eax, [esi+0x154]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0025AD12 cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 0025AD16 mulss xmm0, [esp+0x0C]
    W32(c.esi + 0x40u, c.edi);  // 0025AD1C mov [esi+0x40], edi
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0025AD1F cvttss2si edx, xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0025AD23 movss xmm0, dword ptr [esp+0x10]
    c.edi = Pop(c);  // 0025AD29 pop edi
    W32(c.esi + 0x48u, c.eax);  // 0025AD2A mov [esi+0x48], eax
    W32(c.esi + 0x4Cu, c.ecx);  // 0025AD2D mov [esi+0x4C], ecx
    W32(c.esi + 0x3Cu, c.edx);  // 0025AD30 mov [esi+0x3C], edx
    W32(c.esi + 0x38u, 0x4u);  // 0025AD33 mov dword ptr [esi+0x38], 0x04
    W32(c.esi + 0x58u, c.xmm[0].u[0]);  // 0025AD3A movss [esi+0x58], xmm0
    c.esi = Pop(c);  // 0025AD3F pop esi
    c.ebx = Pop(c);  // 0025AD40 pop ebx
    c.esp = c.esp + 0x8u;  // 0025AD41 add esp, 0x08
    return Ret(c);  // 0025AD44 ret
}

// SP_func_bobbing (0025AD50): spawn of func_bobbing: its height, speed and phase (in: ECX)
void SP_func_bobbing(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0025AD50 push ecx
    Push(c, c.ebx);  // 0025AD51 push ebx
    c.ebx = R32(0x98E934u);  // 0025AD52 mov ebx, [0x0098E934]
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);  // 0025AD5B push esi
    Push(c, c.edi);  // 0025AD5C push edi
    if ((ua & ub) == 0) {  // 0025AD5D jnz 0x0025AD77
        c.ebx = c.ebx | 0x1u;  // 0025AD5F or ebx, 0x01
        c.edx = 0x833A44u;  // 0025AD62 mov edx, 0x833A44
        W32(0x98E934u, c.ebx);  // 0025AD67 mov [0x0098E934], ebx
        CallAt(c, 0x00292FE0, 0x0025AD72);  // 0025AD6D call 0x00292FE0
        W32(0x98E930u, c.eax);  // 0025AD72 mov [0x0098E930], eax
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {  // 0025AD7A jnz 0x0025AD94
        c.ebx = c.ebx | 0x2u;  // 0025AD7C or ebx, 0x02
        c.edx = 0x83B058u;  // 0025AD7F mov edx, 0x83B058
        W32(0x98E934u, c.ebx);  // 0025AD84 mov [0x0098E934], ebx
        CallAt(c, 0x00292FE0, 0x0025AD8F);  // 0025AD8A call 0x00292FE0
        W32(0x98E92Cu, c.eax);  // 0025AD8F mov [0x0098E92C], eax
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 0025AD97 jnz 0x0025ADB1
        c.ebx = c.ebx | 0x4u;  // 0025AD99 or ebx, 0x04
        c.edx = 0x83B050u;  // 0025AD9C mov edx, 0x83B050
        W32(0x98E934u, c.ebx);  // 0025ADA1 mov [0x0098E934], ebx
        CallAt(c, 0x00292FE0, 0x0025ADAC);  // 0025ADA7 call 0x00292FE0
        W32(0x98E928u, c.eax);  // 0025ADAC mov [0x0098E928], eax
    }
    c.esi = R32(c.esp + 0x14u);  // 0025ADB1 mov esi, [esp+0x14]
    c.edx = R32(0x98E930u);  // 0025ADB5 mov edx, [0x0098E930]
    c.ebx = c.esi + 0x2FCu;  // 0025ADBB lea ebx, [esi+0x2FC]
    Push(c, c.ebx);  // 0025ADC1 push ebx
    Push(c, 0x40800000u);  // 0025ADC2 push 0x40800000
    CallAt(c, 0x00249DA0, 0x0025ADCC);  // 0025ADC7 call 0x00249DA0
    c.edx = R32(0x98E92Cu);  // 0025ADCC mov edx, [0x0098E92C]
    c.eax = c.esp + 0x1Cu;  // 0025ADD2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0025ADD6 push eax
    Push(c, 0x42000000u);  // 0025ADD7 push 0x42000000
    CallAt(c, 0x00249DA0, 0x0025ADE1);  // 0025ADDC call 0x00249DA0
    SetLow8(c.ecx, uint32_t(R8(0x98E934u)));  // 0025ADE1 mov cl, byte ptr [0x0098E934]
    c.eax = 0x8u;  // 0025ADE7 mov eax, 0x08
    c.esp = c.esp + 0x10u;  // 0025ADEC add esp, 0x10
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 0025ADF1 jnz 0x0025AE10
        c.ecx = R32(0x98E934u);  // 0025ADF3 mov ecx, [0x0098E934]
        c.ecx = c.ecx | c.eax;  // 0025ADF9 or ecx, eax
        c.edx = 0x83B060u;  // 0025ADFB mov edx, 0x83B060
        W32(0x98E934u, c.ecx);  // 0025AE00 mov [0x0098E934], ecx
        CallAt(c, 0x00292FE0, 0x0025AE0B);  // 0025AE06 call 0x00292FE0
        W32(0x98E924u, c.eax);  // 0025AE0B mov [0x0098E924], eax
    }
    c.edx = R32(0x98E924u);  // 0025AE10 mov edx, [0x0098E924]
    c.edi = c.esi + 0x358u;  // 0025AE16 lea edi, [esi+0x358]
    Push(c, 0x2u);  // 0025AE1C push 0x02
    CallAt(c, 0x00249D40, 0x0025AE23);  // 0025AE1E call 0x00249D40
    c.edx = R32(0x98E928u);  // 0025AE23 mov edx, [0x0098E928]
    c.ecx = c.esp + 0x10u;  // 0025AE29 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0025AE2D push ecx
    Push(c, 0x0u);  // 0025AE2E push 0x00
    CallAt(c, 0x00249DA0, 0x0025AE35);  // 0025AE30 call 0x00249DA0
    c.esp = c.esp + 0xCu;  // 0025AE35 add esp, 0x0C
    c.eax = c.esi;  // 0025AE38 mov eax, esi
    CallAt(c, 0x002D87A0, 0x0025AE3F);  // 0025AE3A call 0x002D87A0
    CallAt(c, 0x002583F0, 0x0025AE44);  // 0025AE3F call 0x002583F0
    c.edx = R32(c.esi + 0x140u);  // 0025AE44 mov edx, [esi+0x140]
    LoadSS(c, 0, R32(c.ebx));  // 0025AE4A movss xmm0, dword ptr [ebx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 0025AE4E mulss xmm0, [0x0083EB9C]
    W32(c.esi + 0x20u, c.edx);  // 0025AE56 mov [esi+0x20], edx
    c.eax = R32(c.esi + 0x144u);  // 0025AE59 mov eax, [esi+0x144]
    W32(c.esi + 0x24u, c.eax);  // 0025AE5F mov [esi+0x24], eax
    c.ecx = R32(c.esi + 0x148u);  // 0025AE62 mov ecx, [esi+0x148]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0025AE68 cvttss2si eax, xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0025AE6C cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 0025AE70 mulss xmm0, [esp+0x0C]
    W32(c.esi + 0x1Cu, c.eax);  // 0025AE76 mov [esi+0x1C], eax
    c.eax = R32(c.esi + 0x2A0u);  // 0025AE79 mov eax, [esi+0x2A0]
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0025AE81 cvttss2si edx, xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0025AE85 movss xmm0, dword ptr [esp+0x14]
    W32(c.esi + 0x28u, c.ecx);  // 0025AE8B mov [esi+0x28], ecx
    W32(c.esi + 0x18u, c.edx);  // 0025AE8E mov [esi+0x18], edx
    W32(c.esi + 0x14u, 0x4u);  // 0025AE91 mov dword ptr [esi+0x14], 0x04
    if ((ua & ub) != 0) {  // 0025AE98 jz 0x0025AEA4
        c.edi = Pop(c);  // 0025AE9A pop edi
        W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 0025AE9B movss [esi+0x2C], xmm0
        c.esi = Pop(c);  // 0025AEA0 pop esi
        c.ebx = Pop(c);  // 0025AEA1 pop ebx
        c.ecx = Pop(c);  // 0025AEA2 pop ecx
        return Ret(c);  // 0025AEA3 ret
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 0025AEA6 jz 0x0025AEB2
        c.edi = Pop(c);  // 0025AEA8 pop edi
        W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 0025AEA9 movss [esi+0x30], xmm0
        c.esi = Pop(c);  // 0025AEAE pop esi
        c.ebx = Pop(c);  // 0025AEAF pop ebx
        c.ecx = Pop(c);  // 0025AEB0 pop ecx
        return Ret(c);  // 0025AEB1 ret
    }
    c.edi = Pop(c);  // 0025AEB2 pop edi
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 0025AEB3 movss [esi+0x34], xmm0
    c.esi = Pop(c);  // 0025AEB8 pop esi
    c.ebx = Pop(c);  // 0025AEB9 pop ebx
    c.ecx = Pop(c);  // 0025AEBA pop ecx
    return Ret(c);  // 0025AEBB ret
}

// SP_func_rotating (0025AEC0): a rotating mover spawned (Q3's SP_func_rotating): its speed (+0x2FC, 100 when 0) on
// the axis its spawn flags pick (4 roll +0x58, 8 pitch +0x50, else yaw +0x54), the move type 2, its brush model set
// (SV_SetBrushModel) and mover made (0x2583F0), its position kept, and linked (SV_LinkEntity), or with flag 2 made
// not solid and unlinked
void SP_func_rotating(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0025AEC0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0025AEC1 mov esi, [esp+0x08]
    LoadSS(c, 0, R32(c.esi + 0x2FCu));  // 0025AEC5 movss xmm0, dword ptr [esi+0x2FC]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0025AED4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0025AED8 jp 0x0025AEEA
        LoadSS(c, 0, R32(0x83EB90u));  // 0025AEDA movss xmm0, dword ptr [0x0083EB90]
        W32(c.esi + 0x2FCu, c.xmm[0].u[0]);  // 0025AEE2 movss [esi+0x2FC], xmm0
    }
    c.eax = R32(c.esi + 0x2A0u);  // 0025AEEA mov eax, [esi+0x2A0]
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esi + 0x38u, 0x2u);  // 0025AEF2 mov dword ptr [esi+0x38], 0x02
    if ((ua & ub) == 0) goto loc_0025AF22;  // 0025AEF9 jz 0x0025AF22
    if (((c.eax & 0xFF) & 0x4u) != 0) {  // 0025AEFD jz 0x0025AF0A
        c.eax = R32(c.esi + 0x2FCu);  // 0025AEFF mov eax, [esi+0x2FC]
        W32(c.esi + 0x58u, c.eax);  // 0025AF05 mov [esi+0x58], eax
        goto loc_0025AF22;  // 0025AF08 jmp 0x0025AF22
    }
    if (((c.eax & 0xFF) & 0x8u) != 0) {  // 0025AF0C jz 0x0025AF19
        c.ecx = R32(c.esi + 0x2FCu);  // 0025AF0E mov ecx, [esi+0x2FC]
        W32(c.esi + 0x50u, c.ecx);  // 0025AF14 mov [esi+0x50], ecx
        goto loc_0025AF22;  // 0025AF17 jmp 0x0025AF22
    }
    c.edx = R32(c.esi + 0x2FCu);  // 0025AF19 mov edx, [esi+0x2FC]
    W32(c.esi + 0x54u, c.edx);  // 0025AF1F mov [esi+0x54], edx
loc_0025AF22:
    c.eax = R32(c.esi + 0x358u);  // 0025AF22 mov eax, [esi+0x358]
    if (c.eax == 0) {  // 0025AF2A jnz 0x0025AF36
        W32(c.esi + 0x358u, 0x2u);  // 0025AF2C mov dword ptr [esi+0x358], 0x02
    }
    c.eax = c.esi;  // 0025AF36 mov eax, esi
    CallAt(c, 0x002D87A0, 0x0025AF3D);  // 0025AF38 call 0x002D87A0
    CallAt(c, 0x002583F0, 0x0025AF42);  // 0025AF3D call 0x002583F0
    c.eax = R32(c.esi + 0x140u);  // 0025AF42 mov eax, [esi+0x140]
    W32(c.esi + 0x20u, c.eax);  // 0025AF48 mov [esi+0x20], eax
    c.ecx = R32(c.esi + 0x144u);  // 0025AF4B mov ecx, [esi+0x144]
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x2u;
    W32(c.esi + 0x24u, c.ecx);  // 0025AF58 mov [esi+0x24], ecx
    c.edx = R32(c.esi + 0x148u);  // 0025AF5B mov edx, [esi+0x148]
    W32(c.esi + 0x28u, c.edx);  // 0025AF61 mov [esi+0x28], edx
    if ((ua & ub) != 0) {  // 0025AF64 jz 0x0025AF7F
        W32(c.esi + 0x2A4u, R32(c.esi + 0x2A4u) | 0x10u);  // 0025AF66 or dword ptr [esi+0x2A4], 0x10
        c.eax = c.esi + 0xD0u;  // 0025AF6D lea eax, [esi+0xD0]
        W32(c.eax, 0x0u);  // 0025AF73 mov dword ptr [eax], 0x00
        c.esi = Pop(c);  // 0025AF79 pop esi
        return Jump(c, 0x002AACB0);  // 0025AF7A jmp 0x002AACB0
    }
    Push(c, c.edi);  // 0025AF7F push edi
    c.edi = c.esi;  // 0025AF80 mov edi, esi
    CallAt(c, 0x002D7FE0, 0x0025AF87);  // 0025AF82 call 0x002D7FE0
    c.edi = Pop(c);  // 0025AF87 pop edi
    c.esi = Pop(c);  // 0025AF88 pop esi
    return Ret(c);  // 0025AF89 ret
}

// SP_func_static (0025AF90): the func_static spawn function: the brush model set and the entity initialised
// (0x2583F0), its origin kept as the base position; spawnflag 1 unlinks it; a health key (unless spawnflag 0x10)
// makes it take damage (+0x29C); spawnflags 2 or 4 make it damageable with 9999 health, the scale +0x38C times 1000
// (1000 when unset) and +0x370 4 when unset
void SP_func_static(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0025AF90 push ebx
    Push(c, c.esi);  // 0025AF91 push esi
    c.esi = R32(c.esp + 0xCu);  // 0025AF92 mov esi, [esp+0x0C]
    c.eax = c.esi;  // 0025AF96 mov eax, esi
    CallAt(c, 0x002D87A0, 0x0025AF9D);  // 0025AF98 call 0x002D87A0
    CallAt(c, 0x002583F0, 0x0025AFA2);  // 0025AF9D call 0x002583F0
    c.eax = R32(c.esi + 0x140u);  // 0025AFA2 mov eax, [esi+0x140]
    W32(c.esi + 0x20u, c.eax);  // 0025AFA8 mov [esi+0x20], eax
    c.ecx = R32(c.esi + 0x144u);  // 0025AFAB mov ecx, [esi+0x144]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x2A0u)));  // 0025AFB1 mov al, byte ptr [esi+0x2A0]
    W32(c.esi + 0x24u, c.ecx);  // 0025AFB7 mov [esi+0x24], ecx
    c.edx = R32(c.esi + 0x148u);  // 0025AFBA mov edx, [esi+0x148]
    c.ebx = 0x1u;  // 0025AFC0 mov ebx, 0x01
    ua = (c.ebx & 0xFF); ub = (c.eax & 0xFF);
    W32(c.esi + 0x28u, c.edx);  // 0025AFC7 mov [esi+0x28], edx
    W32(c.esi + 0x33Cu, 0xBu);  // 0025AFCA mov dword ptr [esi+0x33C], 0x0B
    if ((ua & ub) != 0) {  // 0025AFD4 jz 0x0025AFE7
        c.eax = c.esi + 0xD0u;  // 0025AFD6 lea eax, [esi+0xD0]
        W32(c.eax, 0x0u);  // 0025AFDC mov dword ptr [eax], 0x00
        CallAt(c, 0x002AACB0, 0x0025AFE7);  // 0025AFE2 call 0x002AACB0
    }
    if ((uint32_t(R8(c.esi + 0x2A4u)) & 0x10u) != 0) goto loc_0025B037;  // 0025AFEE jnz 0x0025B037
    if ((uint32_t(R8(0x98E93Cu)) & (c.ebx & 0xFF)) == 0) {  // 0025AFF6 jnz 0x0025B013
        c.eax = R32(0x98E93Cu);  // 0025AFF8 mov eax, [0x0098E93C]
        c.eax = c.eax | c.ebx;  // 0025AFFD or eax, ebx
        c.edx = 0x8367C8u;  // 0025AFFF mov edx, 0x8367C8
        W32(0x98E93Cu, c.eax);  // 0025B004 mov [0x0098E93C], eax
        CallAt(c, 0x00292FE0, 0x0025B00E);  // 0025B009 call 0x00292FE0
        W32(0x98E938u, c.eax);  // 0025B00E mov [0x0098E938], eax
    }
    c.edx = R32(0x98E938u);  // 0025B013 mov edx, [0x0098E938]
    Push(c, c.edi);  // 0025B019 push edi
    Push(c, 0x0u);  // 0025B01A push 0x00
    c.edi = c.esp + 0x14u;  // 0025B01C lea edi, [esp+0x14]
    CallAt(c, 0x00249D40, 0x0025B025);  // 0025B020 call 0x00249D40
    c.eax = R32(c.esp + 0x14u);  // 0025B025 mov eax, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0025B029 add esp, 0x04
    ua = c.eax;
    c.edi = Pop(c);  // 0025B02E pop edi
    if (ua == 0) goto loc_0025B037;  // 0025B02F jz 0x0025B037
    W32(c.esi + 0x29Cu, c.ebx);  // 0025B031 mov [esi+0x29C], ebx
loc_0025B037:
    if ((uint32_t(R8(c.esi + 0x2A0u)) & 0x6u) == 0) goto loc_0025B09B;  // 0025B03E jz 0x0025B09B
    LoadSS(c, 0, R32(c.esi + 0x38Cu));  // 0025B040 movss xmm0, dword ptr [esi+0x38C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0025B04F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0025B053 jp 0x0025B05F
        LoadSS(c, 0, R32(0x83EB9Cu));  // 0025B055 movss xmm0, dword ptr [0x0083EB9C]
        goto loc_0025B06F;  // 0025B05D jmp 0x0025B06F
    }
    LoadSS(c, 0, R32(c.esi + 0x38Cu));  // 0025B05F movss xmm0, dword ptr [esi+0x38C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 0025B067 mulss xmm0, [0x0083EB9C]
loc_0025B06F:
    c.eax = R32(c.esi + 0x370u);  // 0025B06F mov eax, [esi+0x370]
    ua = c.eax;
    W32(c.esi + 0x38Cu, c.xmm[0].u[0]);  // 0025B077 movss [esi+0x38C], xmm0
    W32(c.esi + 0x29Cu, c.ebx);  // 0025B07F mov [esi+0x29C], ebx
    W32(c.esi + 0x350u, 0x270Fu);  // 0025B085 mov dword ptr [esi+0x350], 0x270F
    if (ua != 0) goto loc_0025B09B;  // 0025B08F jnz 0x0025B09B
    W32(c.esi + 0x370u, 0x4u);  // 0025B091 mov dword ptr [esi+0x370], 0x04
loc_0025B09B:
    c.esi = Pop(c);  // 0025B09B pop esi
    c.ebx = Pop(c);  // 0025B09C pop ebx
    return Ret(c);  // 0025B09D ret
}

// Use_Item (0025B520): use callback: RespawnItem.
void Use_Item(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0025B520 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 0025B524 push 0x00
    Push(c, c.eax);  // 0025B526 push eax
    CallAt(c, 0x00258CE0, 0x0025B52C);  // 0025B527 call 0x00258CE0
    c.esp = c.esp + 0x8u;  // 0025B52C add esp, 0x08
    return Ret(c);  // 0025B52F ret
}

// SelectInitialSpawnPoint (0025B6B0): the first spawn point that would not telefrag, else any (in: EAX)
void SelectInitialSpawnPoint(X86Context& c) {
    c.edx = R32(0x97D36Cu);  // 0025B6B0 mov edx, [0x0097D36C]
    Push(c, c.ebx);  // 0025B6B6 push ebx
    Push(c, c.ebp);  // 0025B6B7 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0025B6B8 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0025B6BC push esi
    Push(c, c.edi);  // 0025B6BD push edi
    c.edi = R32(0x97A700u);  // 0025B6BE mov edi, [0x0097A700]
    c.ebx = c.eax;  // 0025B6C4 mov ebx, eax
    c.esi = 0u;  // 0025B6C6 xor esi, esi
    c.edx = c.edx * 4 + 0x97D370u;  // 0025B6C8 lea edx, [edx*4+0x97D370]
    c.eax = 0x97D370u;  // 0025B6CF mov eax, 0x97D370
loc_0025B6D4:
    if (c.eax == c.edx) goto loc_0025B709;  // 0025B6D6 jz 0x0025B709
loc_0025B6D8:
    c.ecx = R32(c.eax);  // 0025B6D8 mov ecx, [eax]
    if (c.ecx == 0) goto loc_0025B6EC;  // 0025B6DC jz 0x0025B6EC
    c.ecx = R32(c.ecx + 0x260u);  // 0025B6DE mov ecx, [ecx+0x260]
    if (c.ecx == 0) goto loc_0025B6EC;  // 0025B6E6 jz 0x0025B6EC
    if (c.ecx == c.edi) goto loc_0025B6F5;  // 0025B6EA jz 0x0025B6F5
loc_0025B6EC:
    c.eax = c.eax + 0x4u;  // 0025B6EC add eax, 0x04
    if (c.eax != c.edx) goto loc_0025B6D8;  // 0025B6F1 jnz 0x0025B6D8
    goto loc_0025B709;  // 0025B6F3 jmp 0x0025B709
loc_0025B6F5:
    if (c.eax == c.edx) goto loc_0025B709;  // 0025B6F7 jz 0x0025B709
    c.esi = R32(c.eax);  // 0025B6F9 mov esi, [eax]
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x2A0u)));  // 0025B6FB mov cl, byte ptr [esi+0x2A0]
    c.eax = c.eax + 0x4u;  // 0025B701 add eax, 0x04
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_0025B6D4;  // 0025B707 jz 0x0025B6D4
loc_0025B709:
    if (c.esi == 0) goto loc_0025B762;  // 0025B70B jz 0x0025B762
    c.edi = c.esi + 0x140u;  // 0025B70D lea edi, [esi+0x140]
    c.edx = c.edi;  // 0025B713 mov edx, edi
    CallAt(c, 0x00253A10, 0x0025B71A);  // 0025B715 call 0x00253A10
    if ((c.eax & 0xFF) != 0) goto loc_0025B762;  // 0025B71C jnz 0x0025B762
    c.eax = R32(c.edi);  // 0025B71E mov eax, [edi]
    W32(c.ebx, c.eax);  // 0025B720 mov [ebx], eax
    c.ecx = R32(c.esi + 0x144u);  // 0025B722 mov ecx, [esi+0x144]
    W32(c.ebx + 0x4u, c.ecx);  // 0025B728 mov [ebx+0x04], ecx
    LoadSS(c, 0, R32(c.esi + 0x148u));  // 0025B72B movss xmm0, dword ptr [esi+0x148]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEF8u));  // 0025B733 addss xmm0, [0x0083EEF8]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 0025B73B movss [ebx+0x08], xmm0
    c.edx = R32(c.esi + 0x150u);  // 0025B740 mov edx, [esi+0x150]
    W32(c.ebp, c.edx);  // 0025B746 mov [ebp], edx
    c.eax = R32(c.esi + 0x154u);  // 0025B749 mov eax, [esi+0x154]
    W32(c.ebp + 0x4u, c.eax);  // 0025B74F mov [ebp+0x04], eax
    c.ecx = R32(c.esi + 0x158u);  // 0025B752 mov ecx, [esi+0x158]
    c.edi = Pop(c);  // 0025B758 pop edi
    c.eax = c.esi;  // 0025B759 mov eax, esi
    c.esi = Pop(c);  // 0025B75B pop esi
    W32(c.ebp + 0x8u, c.ecx);  // 0025B75C mov [ebp+0x08], ecx
    c.ebp = Pop(c);  // 0025B75F pop ebp
    c.ebx = Pop(c);  // 0025B760 pop ebx
    return Ret(c);  // 0025B761 ret
loc_0025B762:
    Push(c, c.ebx);  // 0025B762 push ebx
    c.ebx = c.ebp;  // 0025B763 mov ebx, ebp
    c.eax = 0x82EEC0u;  // 0025B765 mov eax, 0x82EEC0
    CallAt(c, 0x00259000, 0x0025B76F);  // 0025B76A call 0x00259000
    c.esp = c.esp + 0x4u;  // 0025B76F add esp, 0x04
    c.edi = Pop(c);  // 0025B772 pop edi
    c.esi = Pop(c);  // 0025B773 pop esi
    c.ebp = Pop(c);  // 0025B774 pop ebp
    c.ebx = Pop(c);  // 0025B775 pop ebx
    return Ret(c);  // 0025B776 ret
}

// Vehicle_Pain (0025B810)
// a vehicle's pain: bullets and grenades push it along the damage direction (arg 5)
void Vehicle_Pain(X86Context& c) {
    Push(c, c.ebp);  // 0025B810 push ebp
    c.ebp = c.esp;  // 0025B811 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0025B813 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 0025B816 sub esp, 0x10
    c.eax = R32(c.ebp + 0xCu);  // 0025B819 mov eax, [ebp+0x0C]
    if (c.eax == 0) goto loc_0025B890;  // 0025B81E jz 0x0025B890
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x3u)));  // 0025B820 mov al, byte ptr [eax+0x03]
    if ((c.eax & 0xFF) == 0) goto loc_0025B890;  // 0025B825 jz 0x0025B890
    c.ecx = R32(0x95F4D8u);  // 0025B827 mov ecx, [0x0095F4D8]
    c.eax = (c.eax & 0xFF);  // 0025B82D movzx eax, al
    c.eax = R32(c.ecx + c.eax * 4);  // 0025B830 mov eax, [ecx+eax*4]
    c.eax = R32(c.eax + 0x94u);  // 0025B833 mov eax, [eax+0x94]
    if (c.eax != 0x2u) {  // 0025B83C jz 0x0025B843
        if (c.eax != 0x1u) goto loc_0025B890;  // 0025B841 jnz 0x0025B890
    }
    c.eax = R32(c.ebp + 0x1Cu);  // 0025B843 mov eax, [ebp+0x1C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0025B846 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 0025B84B movss xmm0, dword ptr [eax]
    Push(c, 0x0u);  // 0025B84F push 0x00
    Push(c, 0x0u);  // 0025B851 push 0x00
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0025B853 movss [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0025B859 movss xmm1, dword ptr [eax+0x04]
    c.eax = R32(c.ebp + 0x8u);  // 0025B85E mov eax, [ebp+0x08]
    Push(c, 0x3F800000u);  // 0025B861 push 0x3F800000
    c.edx = c.esp + 0xCu;  // 0025B866 lea edx, [esp+0x0C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025B86A movss [esp+0x18], xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0025B870 movss [esp+0x10], xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0025B876 movss [esp+0x0C], xmm0
    c.xmm[0] = M128(c.esp + 0xCu);  // 0025B87C movaps xmm0, [esp+0x0C]
    Push(c, c.edx);  // 0025B881 push edx
    Push(c, c.eax);  // 0025B882 push eax
    M128(c.esp + 0x14u) = c.xmm[0];  // 0025B883 movaps [esp+0x14], xmm0
    CallAt(c, 0x0025A400, 0x0025B88D);  // 0025B888 call 0x0025A400
    c.esp = c.esp + 0x14u;  // 0025B88D add esp, 0x14
loc_0025B890:
    c.esp = c.ebp;  // 0025B890 mov esp, ebp
    c.ebp = Pop(c);  // 0025B892 pop ebp
    return Ret(c);  // 0025B893 ret
}

// Vehicle_EnterPlayer (0025BB60): the player enters a vehicle (in: EDI, EAX)
void Vehicle_EnterPlayer(X86Context& c) {
    c.esp = c.esp - 0x90u;  // 0025BB60 sub esp, 0x90
    Push(c, c.ebx);  // 0025BB66 push ebx
    c.ebx = R32(c.edi + 0x23Cu);  // 0025BB67 mov ebx, [edi+0x23C]
    Push(c, c.ebp);  // 0025BB6D push ebp
    Push(c, c.esi);  // 0025BB6E push esi
    c.esi = c.eax;  // 0025BB6F mov esi, eax
    c.ebp = R32(c.esi + 0x248u);  // 0025BB71 mov ebp, [esi+0x248]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x178u)))));  // 0025BB77 movsx eax, word ptr [ebp+0x178]
    c.ecx = R32(c.eax * 4 + 0x950A28u);  // 0025BB7E mov ecx, [eax*4+0x950A28]
    c.eax = R32(c.ebp + 0x2B0u);  // 0025BB85 mov eax, [ebp+0x2B0]
    c.edx = c.esp + 0x5Cu;  // 0025BB8B lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0025BB8F push edx
    Push(c, c.eax);  // 0025BB90 push eax
    Push(c, c.esi);  // 0025BB91 push esi
    W32(c.esp + 0x18u, c.ecx);  // 0025BB92 mov [esp+0x18], ecx
    CallAt(c, 0x002E3780, 0x0025BB9B);  // 0025BB96 call 0x002E3780
    c.edx = R32(c.ebp + 0x2C4u);  // 0025BB9B mov edx, [ebp+0x2C4]
    c.ecx = c.esp + 0x28u;  // 0025BBA1 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0025BBA5 push ecx
    Push(c, c.edx);  // 0025BBA6 push edx
    Push(c, c.esi);  // 0025BBA7 push esi
    CallAt(c, 0x002E3780, 0x0025BBAD);  // 0025BBA8 call 0x002E3780
    c.eax = c.esp + 0x28u;  // 0025BBAD lea eax, [esp+0x28]
    c.ecx = c.esp + 0x34u;  // 0025BBB1 lea ecx, [esp+0x34]
    CallAt(c, 0x002A26A0, 0x0025BBBA);  // 0025BBB5 call 0x002A26A0
    c.xmm[0] = X86Xmm{};  // 0025BBBA xorps xmm0, xmm0
    c.ecx = c.esp + 0xA4u;  // 0025BBBD lea ecx, [esp+0xA4]
    c.eax = c.edi;  // 0025BBC4 mov eax, edi
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0025BBC6 movss [esp+0x30], xmm0
    CallAt(c, 0x0024EEC0, 0x0025BBD1);  // 0025BBCC call 0x0024EEC0
    c.eax = c.esp + 0x28u;  // 0025BBD1 lea eax, [esp+0x28]
    c.edx = c.edi;  // 0025BBD5 mov edx, edi
    CallAt(c, 0x0024EBF0, 0x0025BBDC);  // 0025BBD7 call 0x0024EBF0
    Push(c, 0x82EEC0u);  // 0025BBDC push 0x82EEC0
    Push(c, 0x82EEC0u);  // 0025BBE1 push 0x82EEC0
    Push(c, c.esi);  // 0025BBE6 push esi
    SetLow8(c.eax, 0u);  // 0025BBE7 xor al, al
    c.ecx = 0x838A54u;  // 0025BBE9 mov ecx, 0x838A54
    CallAt(c, 0x002E44B0, 0x0025BBF3);  // 0025BBEE call 0x002E44B0
    c.esp = c.esp + 0x24u;  // 0025BBF3 add esp, 0x24
    if (c.eax == 0) {  // 0025BBF8 jnz 0x0025BC09
        Push(c, 0x83A064u);  // 0025BBFA push 0x83A064
        Push(c, 0x1u);  // 0025BBFF push 0x01
        CallAt(c, 0x002938F0, 0x0025BC06);  // 0025BC01 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 0025BC06 add esp, 0x08
    }
    c.eax = R32(c.edi + 0x224u);  // 0025BC09 mov eax, [edi+0x224]
    c.ecx = R32(c.ebp + 0x1CCu);  // 0025BC0F mov ecx, [ebp+0x1CC]
    if (c.ecx == c.eax) {  // 0025BC17 jnz 0x0025BC27
        c.eax = 0u;  // 0025BC19 xor eax, eax
        W32(c.ebp + 0x1C8u, c.eax);  // 0025BC1B mov [ebp+0x1C8], eax
        W32(c.ebp + 0x1CCu, c.eax);  // 0025BC21 mov [ebp+0x1CC], eax
    }
    c.ebp = R32(c.esp + 0xCu);  // 0025BC27 mov ebp, [esp+0x0C]
    c.eax = R32(c.ebp + 0x3Cu);  // 0025BC2B mov eax, [ebp+0x3C]
    if (c.eax == 0) {  // 0025BC30 jnz 0x0025BC40
        W8(c.esi + 0x297u, uint8_t(0x2u));  // 0025BC32 mov byte ptr [esi+0x297], 0x02
        c.ecx = 0x1u;  // 0025BC39 mov ecx, 0x01
        goto loc_0025BC50;  // 0025BC3E jmp 0x0025BC50
    }
    c.eax = R32(c.esi + 0x10u);  // 0025BC40 mov eax, [esi+0x10]
    c.eax = c.eax | 0x400u;  // 0025BC43 or eax, 0x400
    c.ecx = 0x2u;  // 0025BC48 mov ecx, 0x02
    W32(c.esi + 0x10u, c.eax);  // 0025BC4D mov [esi+0x10], eax
loc_0025BC50:
    c.edx = R32(c.esi + 0x10u);  // 0025BC50 mov edx, [esi+0x10]
    c.eax = R32(c.esi + 0x224u);  // 0025BC53 mov eax, [esi+0x224]
    c.edx = c.edx | 0x100000u;  // 0025BC59 or edx, 0x100000
    W32(c.esi + 0x10u, c.edx);  // 0025BC5F mov [esi+0x10], edx
    c.edx = R32(0x95F534u);  // 0025BC62 mov edx, [0x0095F534]
    W32(c.edi + 0x1A0u, c.eax);  // 0025BC68 mov [edi+0x1A0], eax
    c.eax = R32(c.edi + 0x224u);  // 0025BC6E mov eax, [edi+0x224]
    W32(c.esi + 0x1A0u, c.eax);  // 0025BC74 mov [esi+0x1A0], eax
    W32(c.ebx + 0x4E4u, c.ecx);  // 0025BC7A mov [ebx+0x4E4], ecx
    c.ecx = R32(c.ebx + 0xC0u);  // 0025BC80 mov ecx, [ebx+0xC0]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x20u)))));  // 0025BC86 movsx eax, word ptr [ebp+0x20]
    c.ecx = c.ecx & 0xFFBFFFFFu;  // 0025BC8A and ecx, 0xFFBFFFFF
    c.ecx = c.ecx | 0x300000u;  // 0025BC90 or ecx, 0x300000
    W32(c.ebx + 0x4E8u, c.eax);  // 0025BC96 mov [ebx+0x4E8], eax
    W32(c.ebx + 0xC0u, c.ecx);  // 0025BC9C mov [ebx+0xC0], ecx
    if (c.edi == R32(c.edx + 0x4u)) {  // 0025BCA5 jnz 0x0025BCC2
        Push(c, 0x1u);  // 0025BCA7 push 0x01
        Push(c, 0x82E058u);  // 0025BCA9 push 0x82E058
        Push(c, 0x82C538u);  // 0025BCAE push 0x82C538
        W8(0x95F91Fu, uint8_t(0x0u));  // 0025BCB3 mov byte ptr [0x0095F91F], 0x00
        CallAt(c, 0x0029C030, 0x0025BCBF);  // 0025BCBA call 0x0029C030
        c.esp = c.esp + 0xCu;  // 0025BCBF add esp, 0x0C
    }
    if (uint32_t(R16(c.ebp + 0x20u)) == 0x5u) {  // 0025BCC7 jnz 0x0025BCD5
        W32(c.ebx + 0x468u, 0x0u);  // 0025BCC9 mov dword ptr [ebx+0x468], 0x00
        goto loc_0025BCE1;  // 0025BCD3 jmp 0x0025BCE1
    }
    c.eax = R32(c.esi + 0x224u);  // 0025BCD5 mov eax, [esi+0x224]
    W32(c.ebx + 0x468u, c.eax);  // 0025BCDB mov [ebx+0x468], eax
loc_0025BCE1:
    c.eax = R32(c.esi + 0x248u);  // 0025BCE1 mov eax, [esi+0x248]
    W8(c.eax + 0x238u, uint8_t(0x1u));  // 0025BCE7 mov byte ptr [eax+0x238], 0x01
    c.ecx = R32(0x97A83Cu);  // 0025BCEE mov ecx, [0x0097A83C]
    Push(c, c.ecx);  // 0025BCF4 push ecx
    CallAt(c, 0x002B75C0, 0x0025BCFA);  // 0025BCF5 call 0x002B75C0
    c.esi = Pop(c);  // 0025BCFA pop esi
    c.ebp = Pop(c);  // 0025BCFB pop ebp
    c.ebx = Pop(c);  // 0025BCFC pop ebx
    c.esp = c.esp + 0x90u;  // 0025BCFD add esp, 0x90
    return Ret(c);  // 0025BD03 ret
}

// Vehicle_SlideMove (0025BD10)
// Vehicle_SlideMove(ent in ebx, msec, move, force): the vehicle slot's (ent +0x248) position (+0xc0) moved by its
// velocity (+0x100) over msec when move is set, then kept off the entities within 200 units (gathered into two lists
// in the frame, the static clip list at 0x98e960). Three probes go out from the position along the vehicle's axes (the
// tag matrix of its +0x2bc: forward plus side, side minus forward, side), each as long as the def's (+0x70 scaled less
// +0x68; the last scaled again); the next one starts where a probe stopped, pulled back along it by its length (plus
// one after a hit), and a hit starts the probes over from the second; at most three hits. With move set the new
// position is kept when fewer than three probes hit (or force is set) and its height changed by less than 0x83f01c;
// after a hit a vehicle faster than 0x83ec84 whose +0x304 time is over a second old takes a push (Vehicle_ApplyPush)
// along the last hit's normal, as strong as its speed less 0x83eb5c over 0x83ed04, times one less the velocity's
// direction along that normal (clamped to 0..1), kept in +0x334 with +0x330 set. Returns the hits. The frame (an
// aligned 0x1908 bytes), its locals, the calls and their registers sit where the game's do: the clip keeps pointers
// into the frame
void Vehicle_SlideMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0025BD10 push ebp
    c.ebp = c.esp;  // 0025BD11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0025BD13 and esp, 0xFFFFFFF0
    c.eax = 0x1908u;  // 0025BD16 mov eax, 0x1908
    CallAt(c, 0x001F0FB0, 0x0025BD20);  // 0025BD1B call 0x001F0FB0
    c.eax = R32(c.ebx + 0x248u);  // 0025BD20 mov eax, [ebx+0x248]
    c.ecx = R32(c.ebp + 0xCu);  // 0025BD26 mov ecx, [ebp+0x0C]
    c.xmm[0].f[0] = float(int32_t(R32(c.ebp + 0x8u)));  // 0025BD29 cvtsi2ss xmm0, [ebp+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 0025BD2E mulss xmm0, [0x0083EB4C]
    W32(c.esp + 0x10u, c.eax);  // 0025BD36 mov [esp+0x10], eax
    c.edx = c.eax + 0xC0u;  // 0025BD3A lea edx, [eax+0xC0]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));  // 0025BD40 movsx eax, word ptr [eax+0x178]
    Push(c, c.esi);  // 0025BD47 push esi
    c.esi = R32(c.eax * 4 + 0x950A28u);  // 0025BD48 mov esi, [eax*4+0x950A28]
    c.eax = 0u;  // 0025BD4F xor eax, eax
    ua = c.ecx; ub = c.eax;
    Push(c, c.edi);  // 0025BD53 push edi
    if (ua != ub) {  // 0025BD54 jz 0x0025BD93
        LoadSS(c, 1, R32(c.edx + 0x40u));  // 0025BD56 movss xmm1, dword ptr [edx+0x40]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0025BD5B mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edx));  // 0025BD5F addss xmm1, [edx]
        W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0025BD63 movss [esp+0x40], xmm1
        LoadSS(c, 1, R32(c.edx + 0x44u));  // 0025BD69 movss xmm1, dword ptr [edx+0x44]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0025BD6E mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edx + 0x4u));  // 0025BD72 addss xmm1, [edx+0x04]
        W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0025BD77 movss [esp+0x44], xmm1
        LoadSS(c, 1, R32(c.edx + 0x48u));  // 0025BD7D movss xmm1, dword ptr [edx+0x48]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0025BD82 mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edx + 0x8u));  // 0025BD86 addss xmm1, [edx+0x08]
        W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0025BD8B movss [esp+0x48], xmm1
        goto loc_0025BDB3;  // 0025BD91 jmp 0x0025BDB3
    }
    LoadSS(c, 0, R32(c.edx));  // 0025BD93 movss xmm0, dword ptr [edx]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0025BD97 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 0025BD9D movss xmm0, dword ptr [edx+0x04]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0025BDA2 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.edx + 0x8u));  // 0025BDA8 movss xmm0, dword ptr [edx+0x08]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0025BDAD movss [esp+0x48], xmm0
loc_0025BDB3:
    c.ecx = c.esp + 0x900u;  // 0025BDB3 lea ecx, [esp+0x900]
    W32(c.esp + 0x1904u, c.eax);  // 0025BDBA mov [esp+0x1904], eax
    W32(c.esp + 0x8F4u, c.eax);  // 0025BDC1 mov [esp+0x8F4], eax
    ua = uint32_t(R8(0x98EB90u)); ub = 0x1u;
    W32(c.esp + 0x1900u, c.ecx);  // 0025BDCF mov [esp+0x1900], ecx
    c.ecx = c.esp + 0xF0u;  // 0025BDD6 lea ecx, [esp+0xF0]
    W32(c.esp + 0x8F0u, c.ecx);  // 0025BDDD mov [esp+0x8F0], ecx
    if ((ua & ub) == 0) {  // 0025BDE4 jnz 0x0025BDFB
        W32(0x98EB90u, R32(0x98EB90u) | 0x1u);  // 0025BDE6 or dword ptr [0x0098EB90], 0x01
        c.ecx = 0x80u;  // 0025BDED mov ecx, 0x80
        c.eax = 0u;  // 0025BDF2 xor eax, eax
        c.edi = 0x98E990u;  // 0025BDF4 mov edi, 0x98E990
        x86_rep_stos(c, kernel::g_base, 4);  // 0025BDF9 rep stosd
    }
    Push(c, 0x98E960u);  // 0025BDFB push 0x98E960
    c.eax = c.esp + 0xF4u;  // 0025BE00 lea eax, [esp+0xF4]
    Push(c, c.eax);  // 0025BE07 push eax
    c.eax = R32(c.ebx + 0x2A8u);  // 0025BE08 mov eax, [ebx+0x2A8]
    c.ecx = c.esp + 0x908u;  // 0025BE0E lea ecx, [esp+0x908]
    Push(c, c.ecx);  // 0025BE15 push ecx
    Push(c, c.eax);  // 0025BE16 push eax
    Push(c, 0x43480000u);  // 0025BE17 push 0x43480000
    Push(c, c.ebx);  // 0025BE1C push ebx
    c.eax = c.edx;  // 0025BE1D mov eax, edx
    c.ecx = c.edx;  // 0025BE1F mov ecx, edx
    CallAt(c, 0x002529C0, 0x0025BE26);  // 0025BE21 call 0x002529C0
    c.edx = R32(c.esp + 0x30u);  // 0025BE26 mov edx, [esp+0x30]
    c.eax = R32(c.edx + 0x2BCu);  // 0025BE2A mov eax, [edx+0x2BC]
    c.ecx = c.esp + 0xC8u;  // 0025BE30 lea ecx, [esp+0xC8]
    Push(c, c.ecx);  // 0025BE37 push ecx
    Push(c, c.eax);  // 0025BE38 push eax
    Push(c, c.ebx);  // 0025BE39 push ebx
    CallAt(c, 0x002E3780, 0x0025BE3F);  // 0025BE3A call 0x002E3780
    LoadSS(c, 0, R32(c.esp + 0xD4u));  // 0025BE3F movss xmm0, dword ptr [esp+0xD4]
    LoadSS(c, 1, R32(c.esi + 0x70u));  // 0025BE48 movss xmm1, dword ptr [esi+0x70]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 0025BE4D mulss xmm1, [0x0083EB24]
    LoadSS(c, 4, R32(0x8FF000u));  // 0025BE55 movss xmm4, dword ptr [0x008FF000]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0025BE5D movss [esp+0x84], xmm0
    LoadSS(c, 0, R32(c.esp + 0xD8u));  // 0025BE66 movss xmm0, dword ptr [esp+0xD8]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0025BE6F movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(c.esp + 0xDCu));  // 0025BE78 movss xmm0, dword ptr [esp+0xDC]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0025BE81 movss [esp+0x8C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xF4u));  // 0025BE8A movss xmm0, dword ptr [esp+0xF4]
    c.xmm[3] = M128(c.esp + 0x84u);  // 0025BE93 movaps xmm3, [esp+0x84]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0025BE9B movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.esp + 0xF8u));  // 0025BEA1 movss xmm0, dword ptr [esp+0xF8]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0025BEAA movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.esp + 0xFCu));  // 0025BEB0 movss xmm0, dword ptr [esp+0xFC]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0025BEB9 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x68u));  // 0025BEBF movss xmm0, dword ptr [esi+0x68]
    c.xmm[2] = M128(c.esp + 0x54u);  // 0025BEC4 movaps xmm2, [esp+0x54]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0025BEC9 subss xmm1, xmm0
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0025BECD movss [esp+0x50], xmm1
    LoadSS(c, 1, R32(0x8FEFFCu));  // 0025BED3 movss xmm1, dword ptr [0x008FEFFC]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 0025BEDB shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[1], c.xmm[2]);  // 0025BEDF mulps xmm1, xmm2
    c.xmm[2].u[0] = c.xmm[4].u[0];  // 0025BEE2 movss xmm2, xmm4
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 0025BEE6 shufps xmm2, xmm2, 0x00
    MulPs(c.xmm[2], c.xmm[3]);  // 0025BEEA mulps xmm2, xmm3
    AddPs(c.xmm[2], c.xmm[1]);  // 0025BEED addps xmm2, xmm1
    M128(c.esp + 0xD4u) = c.xmm[2];  // 0025BEF0 movaps [esp+0xD4], xmm2
    c.xmm[2] = X86Xmm{};  // 0025BEF8 xorps xmm2, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 0025BEFB subss xmm2, xmm4
    c.xmm[2].u[0] = c.xmm[2].u[0];  // 0025BEFF movss xmm2, xmm2
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 0025BF03 shufps xmm2, xmm2, 0x00
    c.esi = 0u;  // 0025BF07 xor esi, esi
    MulPs(c.xmm[2], c.xmm[3]);  // 0025BF09 mulps xmm2, xmm3
    AddPs(c.xmm[2], c.xmm[1]);  // 0025BF0C addps xmm2, xmm1
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0025BF0F movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0025BF15 movss [esp+0x7C], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F008u));  // 0025BF1B mulss xmm0, [0x0083F008]
    c.esp = c.esp + 0x24u;  // 0025BF23 add esp, 0x24
    M128(c.esp + 0xD0u) = c.xmm[1];  // 0025BF26 movaps [esp+0xD0], xmm1
    c.xmm[1] = M128(c.esp + 0x40u);  // 0025BF2E movaps xmm1, [esp+0x40]
    W32(c.esp + 0x50u, c.esi);  // 0025BF33 mov [esp+0x50], esi
    M128(c.esp + 0xC0u) = c.xmm[2];  // 0025BF37 movaps [esp+0xC0], xmm2
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0025BF3F movss [esp+0x5C], xmm0
    c.edi = 0u;  // 0025BF45 xor edi, edi
loc_0025BF47:
    if (int32_t(c.esi) >= int32_t(0x3u)) goto loc_0025C1C0;  // 0025BF4A jnl 0x0025C1C0
    LoadSS(c, 0, R32(c.esp + c.edi * 4 + 0x54u));  // 0025BF50 movss xmm0, dword ptr [esp+edi*4+0x54]
    c.ecx = c.edi;  // 0025BF56 mov ecx, edi
    c.ecx = c.ecx << 4u;  // 0025BF58 shl ecx, 0x04
    c.edx = c.esp + c.ecx * 1 + 0xB0u;  // 0025BF5B lea edx, [esp+ecx*1+0xB0]
    c.eax = R32(c.edx);  // 0025BF62 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0025BF64 mov ecx, [edx+0x04]
    W32(c.esp + 0x70u, c.eax);  // 0025BF67 mov [esp+0x70], eax
    c.eax = R32(c.edx + 0x8u);  // 0025BF6B mov eax, [edx+0x08]
    W32(c.esp + 0x74u, c.ecx);  // 0025BF6E mov [esp+0x74], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0025BF72 mov ecx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0025BF75 movss [esp+0x1C], xmm0
    W32(c.esp + 0x78u, c.eax);  // 0025BF7B mov [esp+0x78], eax
    W32(c.esp + 0x7Cu, c.ecx);  // 0025BF7F mov [esp+0x7C], ecx
    c.xmm[2] = M128(c.esp + 0x70u);  // 0025BF83 movaps xmm2, [esp+0x70]
    c.xmm[0] = c.xmm[2];  // 0025BF88 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 0025BF8B mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 0025BF8E movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 0025BF91 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 0025BF94 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0025BF98 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0025BF9C addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0025BFA0 addss xmm0, xmm3
    c.xmm[3] = M128(0x82E680u);  // 0025BFA4 movaps xmm3, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    M128(c.esp + 0xA0u) = c.xmm[0];  // 0025BFAE movaps [esp+0xA0], xmm0
    if (!((fa < fb || fa > fb))) {  // 0025BFB6 jnz 0x0025BFFA
        c.edx = R32(c.esp + 0xA0u);  // 0025BFB8 mov edx, [esp+0xA0]
        c.eax = R32(c.esp + 0xA4u);  // 0025BFBF mov eax, [esp+0xA4]
        c.ecx = R32(c.esp + 0xA8u);  // 0025BFC6 mov ecx, [esp+0xA8]
        W32(c.esp + 0x80u, c.edx);  // 0025BFCD mov [esp+0x80], edx
        c.edx = R32(c.esp + 0xACu);  // 0025BFD4 mov edx, [esp+0xAC]
        W32(c.esp + 0x84u, c.eax);  // 0025BFDB mov [esp+0x84], eax
        W32(c.esp + 0x88u, c.ecx);  // 0025BFE2 mov [esp+0x88], ecx
        W32(c.esp + 0x8Cu, c.edx);  // 0025BFE9 mov [esp+0x8C], edx
        c.xmm[0] = M128(c.esp + 0x80u);  // 0025BFF0 movaps xmm0, [esp+0x80]
        goto loc_0025C047;  // 0025BFF8 jmp 0x0025C047
    }
    c.xmm[4] = M128(0x82E670u);  // 0025BFFA movaps xmm4, [0x0082E670]
    M128(c.esp + 0x90u) = c.xmm[0];  // 0025C001 movaps [esp+0x90], xmm0
    { float a = c.xmm[3].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 0025C009 rsqrtss xmm3, xmm0
    W32(c.esp + 0x90u, c.xmm[3].u[0]);  // 0025C00D movss [esp+0x90], xmm3
    c.xmm[3] = M128(c.esp + 0x90u);  // 0025C016 movaps xmm3, [esp+0x90]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0025C01E mulss xmm0, xmm3
    c.xmm[5] = c.xmm[0];  // 0025C022 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 0025C025 mulss xmm5, xmm3
    c.xmm[3] = M128(0x82E660u);  // 0025C029 movaps xmm3, [0x0082E660]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[5].f[0];  // 0025C030 subss xmm3, xmm5
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0025C034 mulss xmm3, xmm0
    c.xmm[0] = c.xmm[3];  // 0025C038 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0025C03B mulss xmm0, xmm4
    M128(c.esp + 0x80u) = c.xmm[0];  // 0025C03F movaps [esp+0x80], xmm0
loc_0025C047:
    ua = c.edi; ub = 0x2u;
    c.xmm[3] = c.xmm[0];  // 0025C04A movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 0025C04D shufps xmm3, xmm0, 0x00
    LoadSS(c, 0, R32(0x83EB20u));  // 0025C051 movss xmm0, dword ptr [0x0083EB20]
    DivPs(c.xmm[2], c.xmm[3]);  // 0025C059 divps xmm2, xmm3
    M128(c.esp + 0x70u) = c.xmm[2];  // 0025C05C movaps [esp+0x70], xmm2
    if (ua == ub) {  // 0025C061 jnz 0x0025C06B
        LoadSS(c, 0, R32(0x83ED28u));  // 0025C063 movss xmm0, dword ptr [0x0083ED28]
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0025C06B mov ecx, [esp+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0025C06F mulss xmm0, [esp+0x2C]
    c.eax = c.esp + 0x30u;  // 0025C075 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0025C079 push eax
    Push(c, c.ecx);  // 0025C07A push ecx
    c.edx = c.esp + 0x68u;  // 0025C07B lea edx, [esp+0x68]
    Push(c, c.edx);  // 0025C07F push edx
    Push(c, 0x98E960u);  // 0025C080 push 0x98E960
    c.eax = c.esp + 0x100u;  // 0025C085 lea eax, [esp+0x100]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0025C08C movss [esp+0x20], xmm0
    Push(c, c.eax);  // 0025C092 push eax
    c.ecx = c.esp + 0x914u;  // 0025C093 lea ecx, [esp+0x914]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 0025C09A movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0025C09E shufps xmm0, xmm0, 0x00
    Push(c, c.ecx);  // 0025C0A2 push ecx
    MulPs(c.xmm[2], c.xmm[0]);  // 0025C0A3 mulps xmm2, xmm0
    AddPs(c.xmm[1], c.xmm[2]);  // 0025C0A6 addps xmm1, xmm2
    Push(c, c.ebx);  // 0025C0A9 push ebx
    M128(c.esp + 0x7Cu) = c.xmm[1];  // 0025C0AA movaps [esp+0x7C], xmm1
    CallAt(c, 0x00259DF0, 0x0025C0B4);  // 0025C0AF call 0x00259DF0
    c.esp = c.esp + 0x1Cu;  // 0025C0B4 add esp, 0x1C
    if ((c.eax & 0xFF) != 0) {  // 0025C0B9 jz 0x0025C18A
        LoadSS(c, 2, R32(c.esp + 0x38u));  // 0025C0BF movss xmm2, dword ptr [esp+0x38]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x68u);  // 0025C0C5 subss xmm2, [esp+0x68]
        LoadSS(c, 1, R32(c.esp + 0x34u));  // 0025C0CB movss xmm1, dword ptr [esp+0x34]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x64u);  // 0025C0D1 subss xmm1, [esp+0x64]
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 0025C0D7 movss xmm0, dword ptr [esp+0x30]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x60u);  // 0025C0DD subss xmm0, [esp+0x60]
        c.xmm[3] = c.xmm[2];  // 0025C0E3 movaps xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0025C0E6 mulss xmm3, xmm2
        W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0025C0EA movss [esp+0x28], xmm2
        c.xmm[2] = c.xmm[1];  // 0025C0F0 movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0025C0F3 mulss xmm2, xmm1
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0025C0F7 movss [esp+0x24], xmm1
        c.xmm[1] = c.xmm[0];  // 0025C0FD movaps xmm1, xmm0
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0025C100 addss xmm3, xmm2
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0025C104 mulss xmm1, xmm0
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0025C108 addss xmm3, xmm1
        W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0025C10C movss [esp+0x14], xmm3
        x87_push(c, double(F(c.esp + 0x14u)));  // 0025C112 fld [esp+0x14]
        c.esi = c.esi + 1u;  // 0025C116 inc esi
        W32(c.esp + 0x50u, c.esi);  // 0025C117 mov [esp+0x50], esi
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0025C11B movss [esp+0x20], xmm0
        CallAt(c, 0x0033ACF4, 0x0025C126);  // 0025C121 call 0x0033ACF4
        FstpF(c, c.esp + 0x14u);  // 0025C126 fstp [esp+0x14]
        x87_push(c, double(F(c.esp + 0x14u)));  // 0025C12A fld [esp+0x14]
        FstpF(c, c.esp + 0x14u);  // 0025C12E fstp [esp+0x14]
        x87_push(c, double(F(0x83EAFCu)));  // 0025C132 fld [0x0083EAFC]
        x87_push(c, double(F(c.esp + 0x14u)));  // 0025C138 fld [esp+0x14]
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0025C13C fucomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025C13E fstp st0
        SetHigh8(c.eax, LahfOf(da, db));  // 0025C140 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0025C144 jnp 0x0025C17E
            LoadSS(c, 0, R32(0x83EB20u));  // 0025C146 movss xmm0, dword ptr [0x0083EB20]
            c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x14u);  // 0025C14E divss xmm0, [esp+0x14]
            c.xmm[1] = c.xmm[0];  // 0025C154 movaps xmm1, xmm0
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x20u));  // 0025C157 mulss xmm1, [esp+0x20]
            W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0025C15D movss [esp+0x20], xmm1
            c.xmm[1] = c.xmm[0];  // 0025C163 movaps xmm1, xmm0
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 0025C166 mulss xmm1, [esp+0x24]
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 0025C16C mulss xmm0, [esp+0x28]
            W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0025C172 movss [esp+0x24], xmm1
            W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0025C178 movss [esp+0x28], xmm0
        }
        LoadSS(c, 1, R32(0x83EB20u));  // 0025C17E movss xmm1, dword ptr [0x0083EB20]
        c.edi = 0u;  // 0025C186 xor edi, edi
        goto loc_0025C18D;  // 0025C188 jmp 0x0025C18D
    }
    c.xmm[1] = X86Xmm{};  // 0025C18A xorps xmm1, xmm1
loc_0025C18D:
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x10u));  // 0025C18D addss xmm1, [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 0025C193 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0025C196 subss xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x70u);  // 0025C19A movaps xmm1, [esp+0x70]
    c.edi = c.edi + 1u;  // 0025C19F inc edi
    ua = c.edi; ub = 0x3u;
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0025C1A3 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 0025C1A7 mulps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0025C1AA movaps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x30u);  // 0025C1AD movaps xmm1, [esp+0x30]
    AddPs(c.xmm[1], c.xmm[0]);  // 0025C1B2 addps xmm1, xmm0
    M128(c.esp + 0x40u) = c.xmm[1];  // 0025C1B5 movaps [esp+0x40], xmm1
    if (int32_t(ua) < int32_t(ub)) goto loc_0025BF47;  // 0025C1BA jl 0x0025BF47
loc_0025C1C0:
    c.eax = R32(c.ebp + 0xCu);  // 0025C1C0 mov eax, [ebp+0x0C]
    if (c.eax == 0) goto loc_0025C3BB;  // 0025C1C5 jz 0x0025C3BB
    if (int32_t(c.esi) >= int32_t(0x3u)) {  // 0025C1CE jl 0x0025C1D7
        c.eax = R32(c.ebp + 0x10u);  // 0025C1D0 mov eax, [ebp+0x10]
        if (c.eax == 0) goto loc_0025C22C;  // 0025C1D5 jz 0x0025C22C
    }
    c.eax = R32(c.esp + 0x18u);  // 0025C1D7 mov eax, [esp+0x18]
    LoadSS(c, 0, R32(c.eax + 0xC8u));  // 0025C1DB movss xmm0, dword ptr [eax+0xC8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 0025C1E3 subss xmm0, [esp+0x48]
    c.eax = c.eax + 0xC0u;  // 0025C1E9 add eax, 0xC0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025C1EE movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 0025C1F4 mov edx, [esp+0x10]
    LoadSS(c, 0, R32(0x83F01Cu));  // 0025C1F8 movss xmm0, dword ptr [0x0083F01C]
    c.edx = c.edx & 0x7FFFFFFFu;  // 0025C200 and edx, 0x7FFFFFFF
    W32(c.esp + 0x10u, c.edx);  // 0025C206 mov [esp+0x10], edx
    if (!(c.xmm[0].f[0] > F(c.esp + 0x10u))) goto loc_0025C22C;  // 0025C20F jbe 0x0025C22C
    c.ecx = R32(c.esp + 0x40u);  // 0025C211 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0025C215 mov edx, [esp+0x44]
    W32(c.eax, c.ecx);  // 0025C219 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 0025C21B mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 0025C21F mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x4Cu);  // 0025C222 mov edx, [esp+0x4C]
    W32(c.eax + 0x8u, c.ecx);  // 0025C226 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0025C229 mov [eax+0x0C], edx
loc_0025C22C:
    if (c.esi == 0) goto loc_0025C3BB;  // 0025C22E jz 0x0025C3BB
    c.eax = R32(c.esp + 0x18u);  // 0025C234 mov eax, [esp+0x18]
    LoadSS(c, 1, R32(c.eax + 0x104u));  // 0025C238 movss xmm1, dword ptr [eax+0x104]
    LoadSS(c, 0, R32(c.eax + 0x108u));  // 0025C240 movss xmm0, dword ptr [eax+0x108]
    c.eax = c.eax + 0xC0u;  // 0025C248 add eax, 0xC0
    LoadSS(c, 2, R32(c.eax + 0x40u));  // 0025C24D movss xmm2, dword ptr [eax+0x40]
    c.eax = c.eax + 0x40u;  // 0025C252 add eax, 0x40
    c.xmm[3] = c.xmm[1];  // 0025C255 movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0025C258 mulss xmm3, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0025C25C mulss xmm0, xmm0
    c.xmm[1] = c.xmm[2];  // 0025C260 movaps xmm1, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0025C263 addss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0025C267 mulss xmm1, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0025C26B addss xmm0, xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025C26F movss [esp+0x10], xmm0
    x87_push(c, double(F(c.esp + 0x10u)));  // 0025C275 fld [esp+0x10]
    W32(c.esp + 0x2Cu, c.eax);  // 0025C279 mov [esp+0x2C], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0025C27D movss [esp+0x1C], xmm0
    CallAt(c, 0x0033ACF4, 0x0025C288);  // 0025C283 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 0025C288 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0025C28C fld [esp+0x10]
    x87_push(c, double(F(0x83EC84u)));  // 0025C290 fld [0x0083EC84]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0025C296 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0025C298 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025C29A fstp st0
    if (!(da > db)) goto loc_0025C3BB;  // 0025C29C jbe 0x0025C3BB
    c.eax = R32(0x98540Cu);  // 0025C2A2 mov eax, [0x0098540C]
    c.ecx = R32(c.esp + 0x18u);  // 0025C2A7 mov ecx, [esp+0x18]
    c.edx = R32(c.ecx + 0x304u);  // 0025C2AB mov edx, [ecx+0x304]
    c.eax = c.eax + 0xFFFFFC18u;  // 0025C2B1 add eax, 0xFFFFFC18
    if (int32_t(c.edx) >= int32_t(c.eax)) goto loc_0025C3BB;  // 0025C2B8 jnl 0x0025C3BB
    c.edx = R32(c.esp + 0x1Cu);  // 0025C2BE mov edx, [esp+0x1C]
    W32(c.esp + 0x10u, c.edx);  // 0025C2C2 mov [esp+0x10], edx
    x87_push(c, double(F(c.esp + 0x10u)));  // 0025C2C6 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x0025C2CF);  // 0025C2CA call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 0025C2CF fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0025C2D3 fld [esp+0x10]
    c.esi = R32(c.esp + 0x2Cu);  // 0025C2D7 mov esi, [esp+0x2C]
    { uint32_t ea = (uint32_t)(0x83EB5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0025C2DB fsub [0x0083EB5C]
    c.edi = c.esp + 0x54u;  // 0025C2E1 lea edi, [esp+0x54]
    { uint32_t ea = (uint32_t)(0x83ED04u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0025C2E5 fdiv [0x0083ED04]
    FstpF(c, c.esp + 0x14u);  // 0025C2EB fstp [esp+0x14]
    CallAt(c, 0x002975C0, 0x0025C2F4);  // 0025C2EF call 0x002975C0
    LoadSS(c, 3, R32(c.esp + 0x5Cu));  // 0025C2F4 movss xmm3, dword ptr [esp+0x5C]
    LoadSS(c, 5, R32(c.esp + 0x28u));  // 0025C2FA movss xmm5, dword ptr [esp+0x28]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0025C300 movss xmm0, dword ptr [esp+0x58]
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 0025C306 movss xmm4, dword ptr [esp+0x24]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0025C30C movss xmm1, dword ptr [esp+0x20]
    LoadSS(c, 2, R32(0x83EB20u));  // 0025C312 movss xmm2, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0025C31A mulss xmm0, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 0025C31E mulss xmm3, xmm5
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0025C322 addss xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0025C326 movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0025C32C mulss xmm0, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0025C330 addss xmm3, xmm0
    c.xmm[0] = c.xmm[2];  // 0025C334 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0025C337 subss xmm0, xmm3
    c.xmm[3] = X86Xmm{};  // 0025C33B xorps xmm3, xmm3
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) {  // 0025C341 jbe 0x0025C348
        c.xmm[0] = c.xmm[3];  // 0025C343 movaps xmm0, xmm3
        goto loc_0025C350;  // 0025C346 jmp 0x0025C350
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_0025C350;  // 0025C34B jbe 0x0025C350
    c.xmm[0] = c.xmm[2];  // 0025C34D movaps xmm0, xmm2
loc_0025C350:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0025C350 mulss xmm0, [esp+0x14]
    c.esi = R32(c.esp + 0x18u);  // 0025C356 mov esi, [esp+0x18]
    Push(c, 0x0u);  // 0025C35A push 0x00
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025C35C movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 0025C362 mov eax, [esp+0x18]
    Push(c, 0x0u);  // 0025C366 push 0x00
    Push(c, c.eax);  // 0025C368 push eax
    c.ecx = c.esp + 0x9Cu;  // 0025C369 lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0025C370 push ecx
    W32(c.esi + 0x334u, c.xmm[0].u[0]);  // 0025C371 movss [esi+0x334], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0025C379 movss [esp+0x4C], xmm1
    W32(c.esp + 0x48u, c.xmm[5].u[0]);  // 0025C37F movss [esp+0x48], xmm5
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 0025C385 movss [esp+0x44], xmm4
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0025C38B movss [esp+0x40], xmm1
    c.xmm[0] = M128(c.esp + 0x40u);  // 0025C391 movaps xmm0, [esp+0x40]
    Push(c, c.ebx);  // 0025C396 push ebx
    M128(c.esp + 0xA4u) = c.xmm[0];  // 0025C397 movaps [esp+0xA4], xmm0
    CallAt(c, 0x0025A400, 0x0025C3A4);  // 0025C39F call 0x0025A400
    c.eax = R32(c.esp + 0x64u);  // 0025C3A4 mov eax, [esp+0x64]
    c.esp = c.esp + 0x14u;  // 0025C3A8 add esp, 0x14
    W32(c.esi + 0x330u, 0x1u);  // 0025C3AB mov dword ptr [esi+0x330], 0x01
    c.edi = Pop(c);  // 0025C3B5 pop edi
    c.esi = Pop(c);  // 0025C3B6 pop esi
    c.esp = c.ebp;  // 0025C3B7 mov esp, ebp
    c.ebp = Pop(c);  // 0025C3B9 pop ebp
    return Ret(c);  // 0025C3BA ret
loc_0025C3BB:
    c.edi = Pop(c);  // 0025C3BB pop edi
    c.eax = c.esi;  // 0025C3BC mov eax, esi
    c.esi = Pop(c);  // 0025C3BE pop esi
    c.esp = c.ebp;  // 0025C3BF mov esp, ebp
    c.ebp = Pop(c);  // 0025C3C1 pop ebp
    return Ret(c);  // 0025C3C2 ret
}

// turret_controller (0025C6A0): the turret aimed by its user's view
void turret_controller(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;  // 0025C6A0 sub esp, 0x18
    Push(c, c.ebx);  // 0025C6A3 push ebx
    c.ebx = R32(0x98EBA4u);  // 0025C6A4 mov ebx, [0x0098EBA4]
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);  // 0025C6AD push esi
    Push(c, c.edi);  // 0025C6AE push edi
    c.edi = R32(c.esp + 0x28u);  // 0025C6AF mov edi, [esp+0x28]
    LoadSS(c, 0, R32(c.edi + 0x94u));  // 0025C6B3 movss xmm0, dword ptr [edi+0x94]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0025C6BB movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x90u));  // 0025C6C1 movss xmm0, dword ptr [edi+0x90]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025C6C9 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 0025C6CF xorps xmm0, xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0025C6D2 movss [esp+0x20], xmm0
    if ((ua & ub) == 0) {  // 0025C6D8 jnz 0x0025C6F2
        c.ebx = c.ebx | 0x1u;  // 0025C6DA or ebx, 0x01
        c.edx = 0x839A18u;  // 0025C6DD mov edx, 0x839A18
        W32(0x98EBA4u, c.ebx);  // 0025C6E2 mov [0x0098EBA4], ebx
        CallAt(c, 0x00292FE0, 0x0025C6ED);  // 0025C6E8 call 0x00292FE0
        W32(0x98EBA0u, c.eax);  // 0025C6ED mov [0x0098EBA0], eax
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {  // 0025C6F5 jnz 0x0025C70F
        c.ebx = c.ebx | 0x2u;  // 0025C6F7 or ebx, 0x02
        c.edx = 0x839A04u;  // 0025C6FA mov edx, 0x839A04
        W32(0x98EBA4u, c.ebx);  // 0025C6FF mov [0x0098EBA4], ebx
        CallAt(c, 0x00292FE0, 0x0025C70A);  // 0025C705 call 0x00292FE0
        W32(0x98EB9Cu, c.eax);  // 0025C70A mov [0x0098EB9C], eax
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 0025C712 jnz 0x0025C72C
        c.ebx = c.ebx | 0x4u;  // 0025C714 or ebx, 0x04
        c.edx = 0x8399F0u;  // 0025C717 mov edx, 0x8399F0
        W32(0x98EBA4u, c.ebx);  // 0025C71C mov [0x0098EBA4], ebx
        CallAt(c, 0x00292FE0, 0x0025C727);  // 0025C722 call 0x00292FE0
        W32(0x98EB98u, c.eax);  // 0025C727 mov [0x0098EB98], eax
    }
    if (((c.ebx & 0xFF) & 0x8u) == 0) {  // 0025C72F jnz 0x0025C749
        c.ebx = c.ebx | 0x8u;  // 0025C731 or ebx, 0x08
        c.edx = 0x8399DCu;  // 0025C734 mov edx, 0x8399DC
        W32(0x98EBA4u, c.ebx);  // 0025C739 mov [0x0098EBA4], ebx
        CallAt(c, 0x00292FE0, 0x0025C744);  // 0025C73F call 0x00292FE0
        W32(0x98EB94u, c.eax);  // 0025C744 mov [0x0098EB94], eax
    }
    c.eax = R32(c.edi + 0x22Cu);  // 0025C749 mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_0025C77B;  // 0025C751 jz 0x0025C77B
    c.esi = R32(0x98EBA0u);  // 0025C753 mov esi, [0x0098EBA0]
    CallAt(c, 0x0023AEA0, 0x0025C75E);  // 0025C759 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_0025C77B;  // 0025C760 jl 0x0025C77B
    Push(c, 0x0u);  // 0025C762 push 0x00
    Push(c, c.eax);  // 0025C764 push eax
    c.eax = c.esp + 0x20u;  // 0025C765 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0025C769 push eax
    Push(c, 0x82EEC0u);  // 0025C76A push 0x82EEC0
    Push(c, c.edi);  // 0025C76F push edi
    CallAt(c, 0x002DE420, 0x0025C775);  // 0025C770 call 0x002DE420
    c.xmm[0] = X86Xmm{};  // 0025C775 xorps xmm0, xmm0
    c.esp = c.esp + 0x14u;  // 0025C778 add esp, 0x14
loc_0025C77B:
    c.eax = R32(c.edi + 0x22Cu);  // 0025C77B mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_0025C7AD;  // 0025C783 jz 0x0025C7AD
    c.esi = R32(0x98EB9Cu);  // 0025C785 mov esi, [0x0098EB9C]
    CallAt(c, 0x0023AEA0, 0x0025C790);  // 0025C78B call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_0025C7AD;  // 0025C792 jl 0x0025C7AD
    Push(c, 0x0u);  // 0025C794 push 0x00
    Push(c, c.eax);  // 0025C796 push eax
    c.ecx = c.esp + 0x20u;  // 0025C797 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0025C79B push ecx
    Push(c, 0x82EEC0u);  // 0025C79C push 0x82EEC0
    Push(c, c.edi);  // 0025C7A1 push edi
    CallAt(c, 0x002DE420, 0x0025C7A7);  // 0025C7A2 call 0x002DE420
    c.xmm[0] = X86Xmm{};  // 0025C7A7 xorps xmm0, xmm0
    c.esp = c.esp + 0x14u;  // 0025C7AA add esp, 0x14
loc_0025C7AD:
    c.eax = R32(c.edi + 0x22Cu);  // 0025C7AD mov eax, [edi+0x22C]
    ua = c.eax;
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0025C7B5 movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0025C7BB movss [esp+0x10], xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0025C7C1 movss [esp+0x0C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0025C7C7 movss [esp+0x14], xmm0
    if (ua == 0) goto loc_0025C7F7;  // 0025C7CD jz 0x0025C7F7
    c.esi = R32(0x98EB98u);  // 0025C7CF mov esi, [0x0098EB98]
    CallAt(c, 0x0023AEA0, 0x0025C7DA);  // 0025C7D5 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_0025C7F7;  // 0025C7DC jl 0x0025C7F7
    Push(c, 0x0u);  // 0025C7DE push 0x00
    Push(c, c.eax);  // 0025C7E0 push eax
    c.edx = c.esp + 0x14u;  // 0025C7E1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0025C7E5 push edx
    Push(c, 0x82EEC0u);  // 0025C7E6 push 0x82EEC0
    Push(c, c.edi);  // 0025C7EB push edi
    CallAt(c, 0x002DE420, 0x0025C7F1);  // 0025C7EC call 0x002DE420
    c.xmm[0] = X86Xmm{};  // 0025C7F1 xorps xmm0, xmm0
    c.esp = c.esp + 0x14u;  // 0025C7F4 add esp, 0x14
loc_0025C7F7:
    c.eax = R32(c.edi + 0x22Cu);  // 0025C7F7 mov eax, [edi+0x22C]
    ua = c.eax;
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0025C7FF movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0025C805 movss [esp+0x0C], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025C80B movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0025C811 movss [esp+0x14], xmm0
    if (ua == 0) goto loc_0025C83E;  // 0025C817 jz 0x0025C83E
    c.esi = R32(0x98EB94u);  // 0025C819 mov esi, [0x0098EB94]
    CallAt(c, 0x0023AEA0, 0x0025C824);  // 0025C81F call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_0025C83E;  // 0025C826 jl 0x0025C83E
    Push(c, 0x0u);  // 0025C828 push 0x00
    Push(c, c.eax);  // 0025C82A push eax
    c.eax = c.esp + 0x14u;  // 0025C82B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0025C82F push eax
    Push(c, 0x82EEC0u);  // 0025C830 push 0x82EEC0
    Push(c, c.edi);  // 0025C835 push edi
    CallAt(c, 0x002DE420, 0x0025C83B);  // 0025C836 call 0x002DE420
    c.esp = c.esp + 0x14u;  // 0025C83B add esp, 0x14
loc_0025C83E:
    c.edi = Pop(c);  // 0025C83E pop edi
    c.esi = Pop(c);  // 0025C83F pop esi
    c.ebx = Pop(c);  // 0025C840 pop ebx
    c.esp = c.esp + 0x18u;  // 0025C841 add esp, 0x18
    return Ret(c);  // 0025C844 ret
}

// Vehicle_UpdateTurretBones (0025C8D0): the vehicle's turret bones turned to its aim (in: EDI)
void Vehicle_UpdateTurretBones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x248u);  // 0025C8D0 mov eax, [edi+0x248]
    c.esp = c.esp - 0x24u;  // 0025C8D6 sub esp, 0x24
    Push(c, c.ebp);  // 0025C8D9 push ebp
    c.ebp = R32(c.edi + 0x22Cu);  // 0025C8DA mov ebp, [edi+0x22C]
    if (c.ebp == 0) goto loc_0025CA54;  // 0025C8E2 jz 0x0025CA54
    c.ecx = R32(c.ebp + 0x20u);  // 0025C8E8 mov ecx, [ebp+0x20]
    if (c.ecx == 0) goto loc_0025CA54;  // 0025C8ED jz 0x0025CA54
    ua = c.eax;
    c.xmm[0] = X86Xmm{};  // 0025C8F5 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025C8F8 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0025C8FE movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025C904 movss [esp+0x10], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0025C90A movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0025C910 movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0025C916 movss [esp+0x1C], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0025C91C movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0025C922 movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0025C928 movss [esp+0x04], xmm0
    if (ua != 0) {  // 0025C92E jz 0x0025C973
        LoadSS(c, 0, R32(c.eax + 0x250u));  // 0025C930 movss xmm0, dword ptr [eax+0x250]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0025C938 movss [esp+0x04], xmm0
        LoadSS(c, 0, R32(c.eax + 0x258u));  // 0025C93E movss xmm0, dword ptr [eax+0x258]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0025C946 movss [esp+0x0C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x260u));  // 0025C94C movss xmm0, dword ptr [eax+0x260]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0025C954 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x264u));  // 0025C95A movss xmm0, dword ptr [eax+0x264]
        c.ecx = c.esp + 0x4u;  // 0025C962 lea ecx, [esp+0x04]
        c.eax = c.edi;  // 0025C966 mov eax, edi
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0025C968 movss [esp+0x14], xmm0
        CallAt(c, 0x00249EB0, 0x0025C973);  // 0025C96E call 0x00249EB0
    }
    Push(c, c.ebx);  // 0025C973 push ebx
    c.ebx = R32(0x98EBC4u);  // 0025C974 mov ebx, [0x0098EBC4]
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);  // 0025C97D push esi
    if ((ua & ub) == 0) {  // 0025C97E jnz 0x0025C998
        c.ebx = c.ebx | 0x1u;  // 0025C980 or ebx, 0x01
        c.edx = 0x83A0E0u;  // 0025C983 mov edx, 0x83A0E0
        W32(0x98EBC4u, c.ebx);  // 0025C988 mov [0x0098EBC4], ebx
        CallAt(c, 0x00292FE0, 0x0025C993);  // 0025C98E call 0x00292FE0
        W32(0x98EBC0u, c.eax);  // 0025C993 mov [0x0098EBC0], eax
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {  // 0025C99B jnz 0x0025C9B5
        c.ebx = c.ebx | 0x2u;  // 0025C99D or ebx, 0x02
        c.edx = 0x838A48u;  // 0025C9A0 mov edx, 0x838A48
        W32(0x98EBC4u, c.ebx);  // 0025C9A5 mov [0x0098EBC4], ebx
        CallAt(c, 0x00292FE0, 0x0025C9B0);  // 0025C9AB call 0x00292FE0
        W32(0x98EBBCu, c.eax);  // 0025C9B0 mov [0x0098EBBC], eax
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 0025C9B8 jnz 0x0025C9D2
        c.ebx = c.ebx | 0x4u;  // 0025C9BA or ebx, 0x04
        c.edx = 0x838A28u;  // 0025C9BD mov edx, 0x838A28
        W32(0x98EBC4u, c.ebx);  // 0025C9C2 mov [0x0098EBC4], ebx
        CallAt(c, 0x00292FE0, 0x0025C9CD);  // 0025C9C8 call 0x00292FE0
        W32(0x98EBB8u, c.eax);  // 0025C9CD mov [0x0098EBB8], eax
    }
    if (c.ebp == 0) goto loc_0025C9FA;  // 0025C9D4 jz 0x0025C9FA
    c.esi = R32(0x98EBC0u);  // 0025C9D6 mov esi, [0x0098EBC0]
    c.eax = c.ebp;  // 0025C9DC mov eax, ebp
    CallAt(c, 0x0023AEA0, 0x0025C9E3);  // 0025C9DE call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_0025C9FA;  // 0025C9E5 jl 0x0025C9FA
    Push(c, 0x1u);  // 0025C9E7 push 0x01
    Push(c, c.eax);  // 0025C9E9 push eax
    c.eax = c.esp + 0x14u;  // 0025C9EA lea eax, [esp+0x14]
    Push(c, c.eax);  // 0025C9EE push eax
    Push(c, 0x0u);  // 0025C9EF push 0x00
    Push(c, c.edi);  // 0025C9F1 push edi
    CallAt(c, 0x002DE420, 0x0025C9F7);  // 0025C9F2 call 0x002DE420
    c.esp = c.esp + 0x14u;  // 0025C9F7 add esp, 0x14
loc_0025C9FA:
    c.eax = R32(c.edi + 0x22Cu);  // 0025C9FA mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_0025CA26;  // 0025CA02 jz 0x0025CA26
    c.esi = R32(0x98EBBCu);  // 0025CA04 mov esi, [0x0098EBBC]
    CallAt(c, 0x0023AEA0, 0x0025CA0F);  // 0025CA0A call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_0025CA26;  // 0025CA11 jl 0x0025CA26
    Push(c, 0x0u);  // 0025CA13 push 0x00
    Push(c, c.eax);  // 0025CA15 push eax
    c.ecx = c.esp + 0x20u;  // 0025CA16 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0025CA1A push ecx
    Push(c, 0x0u);  // 0025CA1B push 0x00
    Push(c, c.edi);  // 0025CA1D push edi
    CallAt(c, 0x002DE420, 0x0025CA23);  // 0025CA1E call 0x002DE420
    c.esp = c.esp + 0x14u;  // 0025CA23 add esp, 0x14
loc_0025CA26:
    c.eax = R32(c.edi + 0x22Cu);  // 0025CA26 mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_0025CA52;  // 0025CA2E jz 0x0025CA52
    c.esi = R32(0x98EBB8u);  // 0025CA30 mov esi, [0x0098EBB8]
    CallAt(c, 0x0023AEA0, 0x0025CA3B);  // 0025CA36 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_0025CA52;  // 0025CA3D jl 0x0025CA52
    Push(c, 0x0u);  // 0025CA3F push 0x00
    Push(c, c.eax);  // 0025CA41 push eax
    c.edx = c.esp + 0x2Cu;  // 0025CA42 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0025CA46 push edx
    Push(c, 0x0u);  // 0025CA47 push 0x00
    Push(c, c.edi);  // 0025CA49 push edi
    CallAt(c, 0x002DE420, 0x0025CA4F);  // 0025CA4A call 0x002DE420
    c.esp = c.esp + 0x14u;  // 0025CA4F add esp, 0x14
loc_0025CA52:
    c.esi = Pop(c);  // 0025CA52 pop esi
    c.ebx = Pop(c);  // 0025CA53 pop ebx
loc_0025CA54:
    c.ebp = Pop(c);  // 0025CA54 pop ebp
    c.esp = c.esp + 0x24u;  // 0025CA55 add esp, 0x24
    return Ret(c);  // 0025CA58 ret
}

// G_ReleaseTurretUser (0025CC60)
// the turret's user (+0x1a0) stops using it: a client through 0x0025b3f0 (eax the turret), an actor (+0x240)
// through 0x00205ef0 (esi the actor); then the turret is free (+0x297 0, its info byte and pointer +0x24c cleared)
void G_ReleaseTurretUser(X86Context& c) {
    c.ecx = R32(c.edi + 0x1A0u);  // 0025CC60 mov ecx, [edi+0x1A0]
    c.eax = c.ecx;  // 0025CC66 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0025CC68 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025CCB3;  // 0025CC72 jnl 0x0025CCB3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0025CC74 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0025CC7B shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0025CCB3;  // 0025CC80 jnz 0x0025CCB3
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0025CC82 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0025CCB3;  // 0025CC8B jz 0x0025CCB3
    c.ecx = R32(c.eax + 0x23Cu);  // 0025CC8D mov ecx, [eax+0x23C]
    if (c.ecx != 0) {  // 0025CC95 jz 0x0025CCA0
        c.eax = c.edi;  // 0025CC97 mov eax, edi
        CallAt(c, 0x0025B3F0, 0x0025CC9E);  // 0025CC99 call 0x0025B3F0
        goto loc_0025CCB3;  // 0025CC9E jmp 0x0025CCB3
    }
    c.eax = R32(c.eax + 0x240u);  // 0025CCA0 mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0025CCB3;  // 0025CCA8 jz 0x0025CCB3
    Push(c, c.esi);  // 0025CCAA push esi
    c.esi = c.eax;  // 0025CCAB mov esi, eax
    CallAt(c, 0x00205EF0, 0x0025CCB2);  // 0025CCAD call 0x00205EF0
    c.esi = Pop(c);  // 0025CCB2 pop esi
loc_0025CCB3:
    c.eax = R32(c.edi + 0x24Cu);  // 0025CCB3 mov eax, [edi+0x24C]
    W8(c.edi + 0x297u, uint8_t(0x0u));  // 0025CCB9 mov byte ptr [edi+0x297], 0x00
    W8(c.eax, uint8_t(0x0u));  // 0025CCC0 mov byte ptr [eax], 0x00
    W32(c.edi + 0x24Cu, 0x0u);  // 0025CCC3 mov dword ptr [edi+0x24C], 0x00
    return Ret(c);  // 0025CCCD ret
}

// AnimTree_GetRootDeltaThunk (0025D000): AnimTree_GetTreeRootDelta of the short argument (in: EDI, ESI)
void AnimTree_GetRootDeltaThunk(X86Context& c) {
    c.ecx = uint32_t(R16(c.esp + 0x4u));  // 0025D000 movzx ecx, word ptr [esp+0x04]
    goto loc_002E7520;  // 0025D005 jmp 0x002E7520
loc_002E7520:
    Push(c, c.ebp);  // 002E7520 push ebp
    c.ebp = c.esp;  // 002E7521 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E7523 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x60u;  // 002E7526 sub esp, 0x60
    LoadSS(c, 0, R32(0x83EB20u));  // 002E7529 movss xmm0, dword ptr [0x0083EB20]
    c.eax = 0x1u;  // 002E7531 mov eax, 0x01
    Push(c, 0x0u);  // 002E7536 push 0x00
    Push(c, c.eax);  // 002E7538 push eax
    W8(0x929CC8u, uint8_t((c.eax & 0xFF)));  // 002E7539 mov byte ptr [0x00929CC8], al
    W32(0x92980Cu, c.eax);  // 002E753E mov [0x0092980C], eax
    c.eax = c.esp + 0x8u;  // 002E7543 lea eax, [esp+0x08]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002E7547 movss [esp+0x14], xmm0
    c.xmm[0] = X86Xmm{};  // 002E754D xorps xmm0, xmm0
    Push(c, c.eax);  // 002E7550 push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002E7551 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002E7557 movss [esp+0x10], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002E755D movss [esp+0x0C], xmm0
    c.xmm[1] = M128(c.esp + 0xCu);  // 002E7563 movaps xmm1, [esp+0x0C]
    Push(c, c.ecx);  // 002E7568 push ecx
    Push(c, c.edx);  // 002E7569 push edx
    M128(c.esp + 0x14u) = c.xmm[1];  // 002E756A movaps [esp+0x14], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002E756F movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002E7575 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002E757B movss [esp+0x2C], xmm0
    CallAt(c, 0x002E67D0, 0x002E7586);  // 002E7581 call 0x002E67D0
    c.esp = c.esp + 0x14u;  // 002E7586 add esp, 0x14
    c.eax = c.esp;  // 002E7589 lea eax, [esp]
    Push(c, c.eax);  // 002E758C push eax
    c.ecx = c.esp + 0x24u;  // 002E758D lea ecx, [esp+0x24]
    CallAt(c, 0x0001C890, 0x002E7596);  // 002E7591 call 0x0001C890
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002E7596 movss xmm0, dword ptr [esp+0x20]
    W32(c.edi, c.xmm[0].u[0]);  // 002E759C movss [edi], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002E75A0 movss xmm0, dword ptr [esp+0x24]
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 002E75A6 movss [edi+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002E75AB movss xmm0, dword ptr [esp+0x10]
    W32(c.esi, c.xmm[0].u[0]);  // 002E75B1 movss [esi], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002E75B5 movss xmm0, dword ptr [esp+0x14]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 002E75BB movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002E75C0 movss xmm0, dword ptr [esp+0x18]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002E75C6 movss [esi+0x08], xmm0
    c.esp = c.ebp;  // 002E75CB mov esp, ebp
    c.ebp = Pop(c);  // 002E75CD pop ebp
    return Ret(c);  // 002E75CE ret
}

// Turret_TryAimAtTarget (0025D1E0): (turret in EAX, angles out in EDI; point, aiming on the stack): aims at the
// point when Turret_CanTargetPoint allows it (Turret_UpdateAimState), else clears info +2 bit 0x40.
void Turret_TryAimAtTarget(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0025D1E0 sub esp, 0x0C
    Push(c, c.ebx);  // 0025D1E3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0025D1E4 mov ebx, [esp+0x14]
    Push(c, c.esi);  // 0025D1E8 push esi
    c.esi = c.eax;  // 0025D1E9 mov esi, eax
    Push(c, c.edi);  // 0025D1EB push edi
    c.eax = c.esp + 0xCu;  // 0025D1EC lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0025D1F0 push eax
    Push(c, c.ebx);  // 0025D1F1 push ebx
    Push(c, c.esi);  // 0025D1F2 push esi
    CallAt(c, 0x0025CCD0, 0x0025D1F8);  // 0025D1F3 call 0x0025CCD0
    c.esp = c.esp + 0x10u;  // 0025D1F8 add esp, 0x10
    if (c.eax == 0) {  // 0025D1FD jnz 0x0025D20F
        c.esi = R32(c.esi + 0x24Cu);  // 0025D1FF mov esi, [esi+0x24C]
        W8(c.esi + 0x2u, uint8_t(uint32_t(R8(c.esi + 0x2u)) & 0xBFu));  // 0025D205 and byte ptr [esi+0x02], 0xBF
        c.esi = Pop(c);  // 0025D209 pop esi
        c.ebx = Pop(c);  // 0025D20A pop ebx
        c.esp = c.esp + 0xCu;  // 0025D20B add esp, 0x0C
        return Ret(c);  // 0025D20E ret
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0025D20F mov eax, [esp+0x1C]
    Push(c, c.edi);  // 0025D213 push edi
    Push(c, c.ebx);  // 0025D214 push ebx
    c.ecx = c.esi;  // 0025D215 mov ecx, esi
    CallAt(c, 0x0024FB10, 0x0025D21C);  // 0025D217 call 0x0024FB10
    c.esp = c.esp + 0x8u;  // 0025D21C add esp, 0x08
    c.esi = Pop(c);  // 0025D21F pop esi
    c.eax = 0x1u;  // 0025D220 mov eax, 0x01
    c.ebx = Pop(c);  // 0025D225 pop ebx
    c.esp = c.esp + 0xCu;  // 0025D226 add esp, 0x0C
    return Ret(c);  // 0025D229 ret
}

// SP_script_model (0025DEB0): spawn of script_model: DObj updated, made a script mover, brush model set, linked,
// paths cut
void SP_script_model(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0025DEB0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0025DEB1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 0025DEB5 push esi
    CallAt(c, 0x002E8BE0, 0x0025DEBB);  // 0025DEB6 call 0x002E8BE0
    c.esp = c.esp + 0x4u;  // 0025DEBB add esp, 0x04
    CallAt(c, 0x0024C3B0, 0x0025DEC3);  // 0025DEBE call 0x0024C3B0
    c.ecx = R32(c.esi + 0xD4u);  // 0025DEC3 mov ecx, [esi+0xD4]
    c.ecx = c.ecx | 0x10u;  // 0025DEC9 or ecx, 0x10
    ua = uint32_t(R16(c.esi + 0x6u)); ub = 0x0u;
    W32(c.esi + 0xD4u, c.ecx);  // 0025DED1 mov [esi+0xD4], ecx
    W32(c.esi + 0x134u, 0x2080u);  // 0025DED7 mov dword ptr [esi+0x134], 0x2080
    if (ua > ub) {  // 0025DEE1 jbe 0x0025DF03
        c.eax = c.esi;  // 0025DEE3 mov eax, esi
        CallAt(c, 0x002D87A0, 0x0025DEEA);  // 0025DEE5 call 0x002D87A0
        c.eax = R32(c.esi + 0x2A0u);  // 0025DEEA mov eax, [esi+0x2A0]
        c.eax = c.eax | 0x1u;  // 0025DEF0 or eax, 0x01
        W32(c.esi + 0x134u, 0x1u);  // 0025DEF3 mov dword ptr [esi+0x134], 0x01
        W32(c.esi + 0x2A0u, c.eax);  // 0025DEFD mov [esi+0x2A0], eax
    }
    Push(c, c.edi);  // 0025DF03 push edi
    c.edi = c.esi;  // 0025DF04 mov edi, esi
    CallAt(c, 0x002D7FE0, 0x0025DF0B);  // 0025DF06 call 0x002D7FE0
    c.edx = R32(c.esi + 0x2A4u);  // 0025DF0B mov edx, [esi+0x2A4]
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x2A0u)));  // 0025DF11 mov cl, byte ptr [esi+0x2A0]
    c.edx = c.edx | 0x20000u;  // 0025DF17 or edx, 0x20000
    ua = (c.ecx & 0xFF); ub = 0x1u;
    W32(c.esi + 0x2A4u, c.edx);  // 0025DF20 mov [esi+0x2A4], edx
    c.eax = c.edx;  // 0025DF26 mov eax, edx
    c.edi = Pop(c);  // 0025DF28 pop edi
    if ((ua & ub) == 0) goto loc_0025DF4B;  // 0025DF29 jz 0x0025DF4B
    c.eax = c.eax | 0x3000u;  // 0025DF2B or eax, 0x3000
    W32(c.esi + 0x2A4u, c.eax);  // 0025DF30 mov [esi+0x2A4], eax
    c.eax = R32(0x95BF0Cu);  // 0025DF36 mov eax, [0x0095BF0C]
    if (c.eax != 0) goto loc_0025DF4B;  // 0025DF3D jnz 0x0025DF4B
    c.eax = R32(0x95F4F4u);  // 0025DF3F mov eax, [0x0095F4F4]
    Push(c, c.esi);  // 0025DF44 push esi
    Push(c, c.eax);  // 0025DF45 push eax
    CallAt(c, 0x002E8EF0, 0x0025DF4B);  // 0025DF46 call 0x002E8EF0
loc_0025DF4B:
    W32(c.esi + 0x348u, 0x2u);  // 0025DF4B mov dword ptr [esi+0x348], 0x02
    c.esi = Pop(c);  // 0025DF55 pop esi
    return Ret(c);  // 0025DF56 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00248B50) { decomp::exact::Vehicle_GetHandle950230(ctx); }
DECOMP_FUNC(00248B60) { decomp::exact::Vehicle_ClearHandles(ctx); }
DECOMP_FUNC(00248C30) { decomp::exact::Vehicle_GetDef95C0B0(ctx); }
DECOMP_FUNC(00248EC0) { decomp::exact::Vehicle_GetPartPtr(ctx); }
DECOMP_FUNC(00248ED0) { decomp::exact::Vehicle_EmptyUnused_248ED0(ctx); }
DECOMP_FUNC(00248F40) { decomp::exact::Vehicle_ClearByte01(ctx); }
DECOMP_FUNC(00248F50) { decomp::exact::Vehicle_EmptyUnused_248F50(ctx); }
DECOMP_FUNC(00248F60) { decomp::exact::Vehicle_EmptyUnused_248F60(ctx); }
DECOMP_FUNC(00249E10) { decomp::exact::Vehicle_FreeTables(ctx); }
DECOMP_FUNC(00249E60) { decomp::exact::Vehicle_FindDefIndexThunk(ctx); }
DECOMP_FUNC(00249EB0) { decomp::exact::Vehicle_GetBodyRock(ctx); }
DECOMP_FUNC(00249F00) { decomp::exact::Vehicle_ApproachProportional(ctx); }
DECOMP_FUNC(00258A10) { decomp::exact::Turret_IsUsableBy(ctx); }
DECOMP_FUNC(00258A70) { decomp::exact::Turret_PlacePlayerBehind(ctx); }
DECOMP_FUNC(00258BA0) { decomp::exact::Use_ToggleLink(ctx); }
DECOMP_FUNC(00258CE0) { decomp::exact::RespawnItem(ctx); }
DECOMP_FUNC(00259000) { decomp::exact::SelectSpawnPoint(ctx); }
DECOMP_FUNC(00259180) { decomp::exact::BoxEntity_SetSolidity(ctx); }
DECOMP_FUNC(00259D60) { decomp::exact::Vehicle_InitBrushModels(ctx); }
DECOMP_FUNC(00259DF0) { decomp::exact::Vehicle_ClipAgainstEntities(ctx); }
DECOMP_FUNC(0025A400) { decomp::exact::Vehicle_ApplyPush(ctx); }
DECOMP_FUNC(0025A600) { decomp::exact::Vehicle_InitRecord(ctx); }
DECOMP_FUNC(0025ABE0) { decomp::exact::SP_func_pendulum(ctx); }
DECOMP_FUNC(0025AD50) { decomp::exact::SP_func_bobbing(ctx); }
DECOMP_FUNC(0025AEC0) { decomp::exact::SP_func_rotating(ctx); }
DECOMP_FUNC(0025AF90) { decomp::exact::SP_func_static(ctx); }
DECOMP_FUNC(0025B520) { decomp::exact::Use_Item(ctx); }
DECOMP_FUNC(0025B6B0) { decomp::exact::SelectInitialSpawnPoint(ctx); }
DECOMP_FUNC(0025B810) { decomp::exact::Vehicle_Pain(ctx); }
DECOMP_FUNC(0025BB60) { decomp::exact::Vehicle_EnterPlayer(ctx); }
DECOMP_FUNC(0025BD10) { decomp::exact::Vehicle_SlideMove(ctx); }
DECOMP_FUNC(0025C6A0) { decomp::exact::turret_controller(ctx); }
DECOMP_FUNC(0025C8D0) { decomp::exact::Vehicle_UpdateTurretBones(ctx); }
DECOMP_FUNC(0025CC60) { decomp::exact::G_ReleaseTurretUser(ctx); }
DECOMP_FUNC(0025D000) { decomp::exact::AnimTree_GetRootDeltaThunk(ctx); }
DECOMP_FUNC(0025D1E0) { decomp::exact::Turret_TryAimAtTarget(ctx); }
DECOMP_FUNC(0025DEB0) { decomp::exact::SP_script_model(ctx); }
