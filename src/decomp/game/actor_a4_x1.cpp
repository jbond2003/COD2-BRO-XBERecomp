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

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Path_Copy (001FBDA0)
// copies a path's points (int16 count at +0x382 of the 0x1c-byte points) and its 0x5c-byte tail (+0x380) from src to
// dst (the actor's path at +0x3c0, or the reverse)
void Path_Copy(X86Context& c) {
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x742u)))));  // 001FBDA0 movsx ecx, word ptr [eax+0x742]
    c.eax = c.eax + 0x3C0u;  // 001FBDA7 add eax, 0x3C0
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 001FBDAC imul ecx, ecx, 0x1C
    Push(c, c.ebx);  // 001FBDAF push ebx
    Push(c, c.esi);  // 001FBDB0 push esi
    c.ebx = c.ecx;  // 001FBDB1 mov ebx, ecx
    Push(c, c.edi);  // 001FBDB3 push edi
    c.ecx = c.ecx >> 2u;  // 001FBDB4 shr ecx, 0x02
    c.esi = c.eax;  // 001FBDB7 mov esi, eax
    c.edi = c.edx;  // 001FBDB9 mov edi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 001FBDBB rep movsd
    c.ecx = c.ebx;  // 001FBDBD mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 001FBDBF and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 001FBDC2 rep movsb
    c.esi = c.eax + 0x380u;  // 001FBDC4 lea esi, [eax+0x380]
    c.edi = c.edx + 0x380u;  // 001FBDCA lea edi, [edx+0x380]
    c.ecx = 0x17u;  // 001FBDD0 mov ecx, 0x17
    x86_rep_movs(c, kernel::g_base, 4);  // 001FBDD5 rep movsd
    c.edi = Pop(c);  // 001FBDD7 pop edi
    c.esi = Pop(c);  // 001FBDD8 pop esi
    c.ebx = Pop(c);  // 001FBDD9 pop ebx
    return Ret(c);  // 001FBDDA ret
}

// Actor_IsStatePushAllowed (001FBF10)
// the state may be pushed: none of the five states its row of 0x00830e40 lists (from state 8) is on the stack
// above the bottom slot
void Actor_IsStatePushAllowed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 001FBF10 push ebx
    Push(c, c.ebp);  // 001FBF11 push ebp
    c.ebp = R32(c.ecx + 0xBCu);  // 001FBF12 mov ebp, [ecx+0xBC]
    c.ebx = 0x1u;  // 001FBF18 mov ebx, 0x01
    ua = c.ebp; ub = c.ebx;
    Push(c, c.esi);  // 001FBF1F push esi
    Push(c, c.edi);  // 001FBF20 push edi
    if (int32_t(ua) < int32_t(ub)) goto loc_001FBF55;  // 001FBF21 jl 0x001FBF55
    c.eax = c.eax + c.eax * 4 - 0x28u;  // 001FBF23 lea eax, [eax+eax*4-0x28]
    c.edi = c.eax * 4 + 0x830E40u;  // 001FBF27 lea edi, [eax*4+0x830E40]
    c.esi = c.ecx + 0xA8u;  // 001FBF2E lea esi, [ecx+0xA8]
loc_001FBF34:
    c.edx = R32(c.esi);  // 001FBF34 mov edx, [esi]
    c.eax = 0u;  // 001FBF36 xor eax, eax
    c.ecx = c.edi;  // 001FBF38 mov ecx, edi
    // 001FBF3A lea ebx, [ebx] (filler)
loc_001FBF40:
    if (c.edx == R32(c.ecx)) goto loc_001FBF5F;  // 001FBF42 jz 0x001FBF5F
    c.eax = c.eax + 1u;  // 001FBF44 inc eax
    c.ecx = c.ecx + 0x4u;  // 001FBF45 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x5u)) goto loc_001FBF40;  // 001FBF4B jl 0x001FBF40
    c.ebx = c.ebx + 1u;  // 001FBF4D inc ebx
    c.esi = c.esi + 0x4u;  // 001FBF4E add esi, 0x04
    if (int32_t(c.ebx) <= int32_t(c.ebp)) goto loc_001FBF34;  // 001FBF53 jle 0x001FBF34
loc_001FBF55:
    c.edi = Pop(c);  // 001FBF55 pop edi
    c.esi = Pop(c);  // 001FBF56 pop esi
    c.ebp = Pop(c);  // 001FBF57 pop ebp
    c.eax = 0x1u;  // 001FBF58 mov eax, 0x01
    c.ebx = Pop(c);  // 001FBF5D pop ebx
    return Ret(c);  // 001FBF5E ret
loc_001FBF5F:
    c.edi = Pop(c);  // 001FBF5F pop edi
    c.esi = Pop(c);  // 001FBF60 pop esi
    c.ebp = Pop(c);  // 001FBF61 pop ebp
    c.eax = 0u;  // 001FBF62 xor eax, eax
    c.ebx = Pop(c);  // 001FBF64 pop ebx
    return Ret(c);  // 001FBF65 ret
}

// Actor_Negotiation_Start (001FC520)
// the negotiation state's Start: +0x12c = 1, +0x268 = 2; 0
void Actor_Negotiation_Start(X86Context& c) {
    W32(c.ecx + 0x12Cu, 0x1u);  // 001FC520 mov dword ptr [ecx+0x12C], 0x01
    W32(c.ecx + 0x268u, 0x2u);  // 001FC52A mov dword ptr [ecx+0x268], 0x02
    c.eax = 0u;  // 001FC534 xor eax, eax
    return Ret(c);  // 001FC536 ret
}

// Vec2_DirectionTo (001FD020)
// out = the 2D direction from b to a, made unit (1 / the x87 length as a float); the length on the x87 stack, ecx its
// float bits (the game's scratch slot)
void Vec2_DirectionTo(X86Context& c) {
    Push(c, c.ecx);  // 001FD020 push ecx
    LoadSS(c, 0, R32(c.ecx));  // 001FD021 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx);  // 001FD025 subss xmm0, [edx]
    W32(c.eax, c.xmm[0].u[0]);  // 001FD029 movss [eax], xmm0
    x87_push(c, double(F(c.eax)));  // 001FD02D fld [eax]
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 001FD02F movss xmm0, dword ptr [ecx+0x04]
    { double v = ST(c, 0); x87_push(c, v); }  // 001FD034 fld st0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + 0x4u);  // 001FD036 subss xmm0, [edx+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 001FD03B fmulp st1, st0
    W32(c.esp, c.xmm[0].u[0]);  // 001FD03D movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 001FD042 fld [esp]
    LoadSS(c, 1, R32(c.eax));  // 001FD045 movss xmm1, dword ptr [eax]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001FD049 fmul [esp]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 001FD04C movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001FD051 movss xmm0, dword ptr [0x0083EB20]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 001FD059 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 001FD05B fsqrt
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<float>(ea) = (float)ST(c, 0); }  // 001FD05D fst [esp]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);  // 001FD060 divss xmm0, [esp]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 001FD065 mulss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 001FD069 movss [eax], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 001FD06D movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 001FD072 mulss xmm1, xmm0
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 001FD076 movss [eax+0x04], xmm1
    c.ecx = Pop(c);  // 001FD07B pop ecx
    return Ret(c);  // 001FD07C ret
}

// AI_SetLookAnglesOverTime (001FD080)
// new look angles (xmm1, xmm2) for the controller at ecx, reached over the time given (seconds, on the stack): the
// current angles (+0x208, +0x20c) are what is left of the last change at its rates (+0x220, +0x224) for the time to
// its end (+0x21c), each kept in 0..0x0083eb60; the new ones stored, the end time is now plus the time in ms
// (0x0083ec74), and the rates are the differences times 0x0083eb4c over the time (0x0083ece4 for a time of 0).
// Nothing changes for the same angles. xmm0 to xmm5 and eax as the game leaves them
void AI_SetLookAnglesOverTime(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(c.ecx + 0x208u)));  // 001FD087 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001FD08B jp 0x001FD09E
        SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], F(c.ecx + 0x20Cu)));  // 001FD094 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001FD1A4;  // 001FD098 jnp 0x001FD1A4
    }
    c.edx = R32(c.ecx + 0x21Cu);  // 001FD09E mov edx, [ecx+0x21C]
    Push(c, c.esi);  // 001FD0A4 push esi
    c.esi = R32(0x98540Cu);  // 001FD0A5 mov esi, [0x0098540C]
    c.eax = c.edx;  // 001FD0AB mov eax, edx
    ua = c.eax; ub = c.esi;
    c.eax = c.eax - c.esi;  // 001FD0AD sub eax, esi
    c.esi = Pop(c);  // 001FD0AF pop esi
    if (int32_t(ua - ub) < 0) {  // 001FD0B0 jns 0x001FD0B4
        c.eax = 0u;  // 001FD0B2 xor eax, eax
    }
    LoadSS(c, 0, R32(c.ecx + 0x208u));  // 001FD0B4 movss xmm0, dword ptr [ecx+0x208]
    c.xmm[5] = X86Xmm{};  // 001FD0BC xorps xmm5, xmm5
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 001FD0BF cvtsi2ss xmm3, eax
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx + 0x220u));  // 001FD0C3 mulss xmm3, [ecx+0x220]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 001FD0CB subss xmm0, xmm3
    fa = c.xmm[5].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 3, R32(0x83EB60u));  // 001FD0D2 movss xmm3, dword ptr [0x0083EB60]
    if (fa > fb) {  // 001FD0DA jbe 0x001FD0E1
        c.xmm[0] = c.xmm[5];  // 001FD0DC movaps xmm0, xmm5
        goto loc_001FD0E9;  // 001FD0DF jmp 0x001FD0E9
    }
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_001FD0E9;  // 001FD0E4 jbe 0x001FD0E9
    c.xmm[0] = c.xmm[3];  // 001FD0E6 movaps xmm0, xmm3
loc_001FD0E9:
    W32(c.ecx + 0x208u, c.xmm[1].u[0]);  // 001FD0E9 movss [ecx+0x208], xmm1
    ua = c.edx; ub = R32(0x98540Cu);
    c.edx = c.edx - R32(0x98540Cu);  // 001FD0F1 sub edx, [0x0098540C]
    c.xmm[4] = c.xmm[1];  // 001FD0F7 movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 001FD0FA subss xmm4, xmm0
    if (int32_t(ua - ub) < 0) {  // 001FD0FE jns 0x001FD102
        c.edx = 0u;  // 001FD100 xor edx, edx
    }
    LoadSS(c, 1, R32(c.ecx + 0x20Cu));  // 001FD102 movss xmm1, dword ptr [ecx+0x20C]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 001FD10A cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x224u));  // 001FD10E mulss xmm0, [ecx+0x224]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 001FD116 subss xmm1, xmm0
    if (c.xmm[5].f[0] > c.xmm[1].f[0]) {  // 001FD11D jbe 0x001FD124
        c.xmm[1] = c.xmm[5];  // 001FD11F movaps xmm1, xmm5
        goto loc_001FD12C;  // 001FD122 jmp 0x001FD12C
    }
    if (!(c.xmm[1].f[0] > c.xmm[3].f[0])) goto loc_001FD12C;  // 001FD127 jbe 0x001FD12C
    c.xmm[1] = c.xmm[3];  // 001FD129 movaps xmm1, xmm3
loc_001FD12C:
    LoadSS(c, 3, R32(c.esp + 0x4u));  // 001FD12C movss xmm3, dword ptr [esp+0x04]
    W32(c.ecx + 0x20Cu, c.xmm[2].u[0]);  // 001FD132 movss [ecx+0x20C], xmm2
    c.edx = R32(0x98540Cu);  // 001FD13A mov edx, [0x0098540C]
    c.xmm[0] = c.xmm[3];  // 001FD140 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC74u));  // 001FD143 mulss xmm0, [0x0083EC74]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001FD14B cvttss2si eax, xmm0
    c.edx = c.edx - c.eax;  // 001FD14F sub edx, eax
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[5].f[0]));  // 001FD154 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.ecx + 0x21Cu, c.edx);  // 001FD158 mov [ecx+0x21C], edx
    if (!EvenParity(ua & ub)) {  // 001FD15E jp 0x001FD179
        LoadSS(c, 0, R32(0x83ECE4u));  // 001FD160 movss xmm0, dword ptr [0x0083ECE4]
        W32(c.ecx + 0x220u, c.xmm[0].u[0]);  // 001FD168 movss [ecx+0x220], xmm0
        W32(c.ecx + 0x224u, c.xmm[0].u[0]);  // 001FD170 movss [ecx+0x224], xmm0
        return Ret(c);  // 001FD178 ret
    }
    LoadSS(c, 0, R32(0x83EB4Cu));  // 001FD179 movss xmm0, dword ptr [0x0083EB4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 001FD181 divss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 001FD185 movaps xmm3, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 001FD188 subss xmm2, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 001FD18C mulss xmm3, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001FD190 mulss xmm2, xmm0
    W32(c.ecx + 0x220u, c.xmm[3].u[0]);  // 001FD194 movss [ecx+0x220], xmm3
    W32(c.ecx + 0x224u, c.xmm[2].u[0]);  // 001FD19C movss [ecx+0x224], xmm2
loc_001FD1A4:
    return Ret(c);  // 001FD1A4 ret
}

// Actor_WeaponIsClass3 (001FD1B0)
// the actor's weapon (+0xf0, its index by 0x2acb00) is of class 3 (+0x98 of the def); 0 without an actor or entity
void Actor_WeaponIsClass3(X86Context& c) {
    uint32_t ua = 0;
    if (c.eax == 0) goto loc_001FD1E5;  // 001FD1B2 jz 0x001FD1E5
    if (R32(c.eax) == 0x0u) goto loc_001FD1E5;  // 001FD1B7 jz 0x001FD1E5
    Push(c, c.esi);  // 001FD1B9 push esi
    c.esi = R32(c.eax + 0xF0u);  // 001FD1BA mov esi, [eax+0xF0]
    CallAt(c, 0x002ACB00, 0x001FD1C5);  // 001FD1C0 call 0x002ACB00
    c.ecx = R32(0x95F4D8u);  // 001FD1C5 mov ecx, [0x0095F4D8]
    c.eax = (c.eax & 0xFF);  // 001FD1CB movzx eax, al
    c.eax = R32(c.ecx + c.eax * 4);  // 001FD1CE mov eax, [ecx+eax*4]
    ua = c.eax;
    c.esi = Pop(c);  // 001FD1D3 pop esi
    if (ua == 0) goto loc_001FD1E5;  // 001FD1D4 jz 0x001FD1E5
    if (R32(c.eax + 0x98u) != 0x3u) goto loc_001FD1E5;  // 001FD1DD jnz 0x001FD1E5
    c.eax = 0x1u;  // 001FD1DF mov eax, 0x01
    return Ret(c);  // 001FD1E4 ret
loc_001FD1E5:
    c.eax = 0u;  // 001FD1E5 xor eax, eax
    return Ret(c);  // 001FD1E7 ret
}

// Actor_Lmg_Start (001FD1F0)
// the lmg state's Start: with an lmg (weapon def class 3, +0x98) in hand the substate becomes 0x2bc (unless it is
// 0x2be) with its times; 0, else the state to go to (2 with an enemy, +0x3c of the sentient, else 5)
void Actor_Lmg_Start(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 001FD1F0 push edi
    c.edi = c.ecx;  // 001FD1F1 mov edi, ecx
    if (c.edi == 0) goto loc_001FD222;  // 001FD1F5 jz 0x001FD222
    if (R32(c.edi) == 0x0u) goto loc_001FD222;  // 001FD1FA jz 0x001FD222
    Push(c, c.esi);  // 001FD1FC push esi
    c.esi = R32(c.edi + 0xF0u);  // 001FD1FD mov esi, [edi+0xF0]
    CallAt(c, 0x002ACB00, 0x001FD208);  // 001FD203 call 0x002ACB00
    c.ecx = R32(0x95F4D8u);  // 001FD208 mov ecx, [0x0095F4D8]
    c.eax = (c.eax & 0xFF);  // 001FD20E movzx eax, al
    c.eax = R32(c.ecx + c.eax * 4);  // 001FD211 mov eax, [ecx+eax*4]
    ua = c.eax;
    c.esi = Pop(c);  // 001FD216 pop esi
    if (ua == 0) goto loc_001FD222;  // 001FD217 jz 0x001FD222
    if (R32(c.eax + 0x98u) == 0x3u) goto loc_001FD234;  // 001FD220 jz 0x001FD234
loc_001FD222:
    c.edx = R32(c.edi + 0x4u);  // 001FD222 mov edx, [edi+0x04]
    c.eax = R32(c.edx + 0x3Cu);  // 001FD225 mov eax, [edx+0x3C]
    c.eax = 0u - c.eax;  // 001FD228 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 001FD22A sbb eax, eax
    c.eax = c.eax & 0xFFFFFFFDu;  // 001FD22C and eax, 0xFFFFFFFD
    c.eax = c.eax + 0x5u;  // 001FD22F add eax, 0x05
    c.edi = Pop(c);  // 001FD232 pop edi
    return Ret(c);  // 001FD233 ret
loc_001FD234:
    if (R32(c.edi + 0x28u) != 0x2BEu) {  // 001FD23B jz 0x001FD25C
        W32(c.edi + 0x28u, 0x2BCu);  // 001FD23D mov dword ptr [edi+0x28], 0x2BC
        c.eax = R32(0x98540Cu);  // 001FD244 mov eax, [0x0098540C]
        c.eax = c.eax + 1u;  // 001FD249 inc eax
        W32(c.edi + 0x2Cu, c.eax);  // 001FD24A mov [edi+0x2C], eax
        c.ecx = R32(0x98540Cu);  // 001FD24D mov ecx, [0x0098540C]
        c.ecx = c.ecx + 0x1F5u;  // 001FD253 add ecx, 0x1F5
        W32(c.edi + 0x34u, c.ecx);  // 001FD259 mov [edi+0x34], ecx
    }
    c.eax = 0u;  // 001FD25C xor eax, eax
    c.edi = Pop(c);  // 001FD25E pop edi
    return Ret(c);  // 001FD25F ret
}

// Actor_ForgetGrenade (001FD260)
// every actor forgets the grenade as its grenade (+0x1310); the grenade's +0x378 cleared
void Actor_ForgetGrenade(X86Context& c) {
    Push(c, c.ebx);  // 001FD260 push ebx
    Push(c, c.esi);  // 001FD261 push esi
    c.esi = c.esi | 0xFFFFFFFFu;  // 001FD262 or esi, 0xFFFFFFFF
    CallAt(c, 0x001FC0C0, 0x001FD26A);  // 001FD265 call 0x001FC0C0
    c.ebx = 0u;  // 001FD26A xor ebx, ebx
    if (c.eax == c.ebx) goto loc_001FD28A;  // 001FD26E jz 0x001FD28A
loc_001FD270:
    if (R32(c.eax + 0x1310u) == c.edi) {  // 001FD276 jnz 0x001FD27E
        W32(c.eax + 0x1310u, c.ebx);  // 001FD278 mov [eax+0x1310], ebx
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 001FD27E or esi, 0xFFFFFFFF
    CallAt(c, 0x001FC060, 0x001FD286);  // 001FD281 call 0x001FC060
    if (c.eax != c.ebx) goto loc_001FD270;  // 001FD288 jnz 0x001FD270
loc_001FD28A:
    c.esi = Pop(c);  // 001FD28A pop esi
    W32(c.edi + 0x378u, c.ebx);  // 001FD28B mov [edi+0x378], ebx
    c.ebx = Pop(c);  // 001FD291 pop ebx
    return Ret(c);  // 001FD292 ret
}

// Actor_NodeDistanceSquared (001FD2B0)
// the squared distance from the entity's origin to the node's (+0x44), as the game's x87 code computes it (the
// differences kept as floats)
void Actor_NodeDistanceSquared(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 001FD2B0 sub esp, 0x0C
    c.eax = R32(c.ecx);  // 001FD2B3 mov eax, [ecx]
    x87_push(c, double(F(c.eax + 0x140u)));  // 001FD2B5 fld [eax+0x140]
    c.eax = c.eax + 0x140u;  // 001FD2BB add eax, 0x140
    { uint32_t ea = (uint32_t)(c.edx + 0x44u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001FD2C0 fsub [edx+0x44]
    FstpF(c, c.esp);  // 001FD2C3 fstp [esp]
    x87_push(c, double(F(c.eax + 0x4u)));  // 001FD2C6 fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.edx + 0x48u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001FD2C9 fsub [edx+0x48]
    FstpF(c, c.esp + 0x4u);  // 001FD2CC fstp [esp+0x04]
    x87_push(c, double(F(c.eax + 0x8u)));  // 001FD2D0 fld [eax+0x08]
    { uint32_t ea = (uint32_t)(c.edx + 0x4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001FD2D3 fsub [edx+0x4C]
    FstpF(c, c.esp + 0x8u);  // 001FD2D6 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 001FD2DA fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001FD2DE fmul [esp+0x08]
    x87_push(c, double(F(c.esp + 0x4u)));  // 001FD2E2 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001FD2E6 fmul [esp+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 001FD2EA faddp st1, st0
    x87_push(c, double(F(c.esp)));  // 001FD2EC fld [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001FD2EF fmul [esp]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 001FD2F2 faddp st1, st0
    c.esp = c.esp + 0xCu;  // 001FD2F4 add esp, 0x0C
    return Ret(c);  // 001FD2F7 ret
}

// Timer_Bump (001FD300)
// a counter bumped (+0x28), +0x2c = the next millisecond and +0x34 = half a second on (0x1f5)
void Timer_Bump(X86Context& c) {
    W32(c.eax + 0x28u, R32(c.eax + 0x28u) + 1u);  // 001FD300 inc [eax+0x28]
    c.ecx = R32(0x98540Cu);  // 001FD303 mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 001FD309 inc ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 001FD30A mov [eax+0x2C], ecx
    c.edx = R32(0x98540Cu);  // 001FD30D mov edx, [0x0098540C]
    c.edx = c.edx + 0x1F5u;  // 001FD313 add edx, 0x1F5
    W32(c.eax + 0x34u, c.edx);  // 001FD319 mov [eax+0x34], edx
    return Ret(c);  // 001FD31C ret
}

// Entity_HandleObject (001FD350)
// the slot (0x8dd228, 8 bytes each: the object and its use count) of the entity's handle (+0x24c: slot in the low
// byte, the count above), 0 when stale; ecx and edx as the game leaves them
void Entity_HandleObject(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.eax + 0x24Cu);  // 001FD350 mov ecx, [eax+0x24C]
    c.eax = c.ecx;  // 001FD356 mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 001FD358 and eax, 0xFF
    c.edx = 0u;  // 001FD35D xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_001FD37D;  // 001FD364 jnl 0x001FD37D
    Push(c, c.esi);  // 001FD366 push esi
    c.esi = R32(c.eax * 8 + 0x8DD22Cu);  // 001FD367 mov esi, [eax*8+0x8DD22C]
    c.ecx = c.ecx >> 8u;  // 001FD36E shr ecx, 0x08
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);  // 001FD373 pop esi
    if (ua != ub) goto loc_001FD37D;  // 001FD374 jnz 0x001FD37D
    c.edx = R32(c.eax * 8 + 0x8DD228u);  // 001FD376 mov edx, [eax*8+0x8DD228]
loc_001FD37D:
    c.eax = 0u;  // 001FD37D xor eax, eax
    SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);  // 001FD381 setnz al
    return Ret(c);  // 001FD384 ret
}

// Entity_HandleObject_001FD390 (001FD390)
// the slot (0x8dd228, 8 bytes each: the object and its use count) of the entity's handle (+0x24c: slot in the low
// byte, the count above), 0 when stale; ecx and edx as the game leaves them
void Entity_HandleObject_001FD390(X86Context& c) {
    c.ecx = R32(c.eax + 0x24Cu);  // 001FD390 mov ecx, [eax+0x24C]
    c.eax = c.ecx;  // 001FD396 mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 001FD398 and eax, 0xFF
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_001FD3C9;  // 001FD3A2 jnl 0x001FD3C9
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);  // 001FD3A4 mov edx, [eax*8+0x8DD22C]
    c.ecx = c.ecx >> 8u;  // 001FD3AB shr ecx, 0x08
    if (c.ecx != c.edx) goto loc_001FD3C9;  // 001FD3B0 jnz 0x001FD3C9
    c.eax = R32(c.eax * 8 + 0x8DD228u);  // 001FD3B2 mov eax, [eax*8+0x8DD228]
    if (c.eax == 0) goto loc_001FD3C9;  // 001FD3BB jz 0x001FD3C9
    c.eax = R32(c.eax + 0x10u);  // 001FD3BD mov eax, [eax+0x10]
    c.eax = c.eax >> 3u;  // 001FD3C0 shr eax, 0x03
    SetLow8(c.eax, ~(c.eax & 0xFF));  // 001FD3C3 not al
    c.eax = c.eax & 0x1u;  // 001FD3C5 and eax, 0x01
    return Ret(c);  // 001FD3C8 ret
loc_001FD3C9:
    c.eax = 0u;  // 001FD3C9 xor eax, eax
    return Ret(c);  // 001FD3CB ret
}

// Actor_InitDefaults (001FD990)
// the actor's defaults: the ranges and times its fields start with, states 5 in slot 0 and on the stack; xmm0 zeroed
void Actor_InitDefaults(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB94u));  // 001FD990 movss xmm0, dword ptr [0x0083EB94]
    W32(c.eax + 0x828u, c.xmm[0].u[0]);  // 001FD998 movss [eax+0x828], xmm0
    LoadSS(c, 0, R32(0x83ECECu));  // 001FD9A0 movss xmm0, dword ptr [0x0083ECEC]
    W32(c.eax + 0x82Cu, c.xmm[0].u[0]);  // 001FD9A8 movss [eax+0x82C], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 001FD9B0 movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax + 0x824u, c.xmm[0].u[0]);  // 001FD9B8 movss [eax+0x824], xmm0
    LoadSS(c, 0, R32(0x83EBE8u));  // 001FD9C0 movss xmm0, dword ptr [0x0083EBE8]
    W32(c.eax + 0x7A4u, c.xmm[0].u[0]);  // 001FD9C8 movss [eax+0x7A4], xmm0
    LoadSS(c, 0, R32(0x830BF0u));  // 001FD9D0 movss xmm0, dword ptr [0x00830BF0]
    W32(c.eax + 0x7B8u, c.xmm[0].u[0]);  // 001FD9D8 movss [eax+0x7B8], xmm0
    LoadSS(c, 0, R32(0x83EC84u));  // 001FD9E0 movss xmm0, dword ptr [0x0083EC84]
    c.ecx = 0x5u;  // 001FD9E8 mov ecx, 0x05
    W32(c.eax + 0x7BCu, c.xmm[0].u[0]);  // 001FD9ED movss [eax+0x7BC], xmm0
    LoadSS(c, 0, R32(0x83ECA4u));  // 001FD9F5 movss xmm0, dword ptr [0x0083ECA4]
    W32(c.eax + 0x8u, c.ecx);  // 001FD9FD mov [eax+0x08], ecx
    W32(c.eax + 0xA4u, c.ecx);  // 001FDA00 mov [eax+0xA4], ecx
    c.ecx = 0u;  // 001FDA06 xor ecx, ecx
    W32(c.eax + 0x130Cu, c.xmm[0].u[0]);  // 001FDA08 movss [eax+0x130C], xmm0
    c.xmm[0] = X86Xmm{};  // 001FDA10 xorps xmm0, xmm0
    W32(c.eax + 0x830u, 0x7D0u);  // 001FDA13 mov dword ptr [eax+0x830], 0x7D0
    W32(c.eax + 0x268u, 0x2u);  // 001FDA1D mov dword ptr [eax+0x268], 0x02
    W32(c.eax + 0x12Cu, 0x1u);  // 001FDA27 mov dword ptr [eax+0x12C], 0x01
    W32(c.eax + 0x140u, c.ecx);  // 001FDA31 mov [eax+0x140], ecx
    W32(c.eax + 0x7ECu, 0x4E20u);  // 001FDA37 mov dword ptr [eax+0x7EC], 0x4E20
    W32(c.eax + 0x1308u, 0x1388u);  // 001FDA41 mov dword ptr [eax+0x1308], 0x1388
    W32(c.eax + 0x7B0u, 0xFFFFFFFBu);  // 001FDA4B mov dword ptr [eax+0x7B0], 0xFFFFFFFB
    W32(c.eax + 0x7B4u, 0xFFFFFFFFu);  // 001FDA55 mov dword ptr [eax+0x7B4], 0xFFFFFFFF
    W32(c.eax + 0x15Cu, c.ecx);  // 001FDA5F mov [eax+0x15C], ecx
    W32(c.eax + 0x158u, c.xmm[0].u[0]);  // 001FDA65 movss [eax+0x158], xmm0
    return Ret(c);  // 001FDA6D ret
}

// Sentient_GetVelocity (001FDFD0)
// the sentient's velocity into out: its actor's (+0x2a0) or else its client's (+0x10 of the entity's +0x23c); ecx
// and edx as the game leaves them
void Sentient_GetVelocity(X86Context& c) {
    c.edx = R32(c.ecx);  // 001FDFD0 mov edx, [ecx]
    Push(c, c.esi);  // 001FDFD2 push esi
    c.esi = R32(c.edx + 0x240u);  // 001FDFD3 mov esi, [edx+0x240]
    if (c.esi != 0) {  // 001FDFDB jz 0x001FE009
        c.edx = R32(c.esi + 0x2A0u);  // 001FDFDD mov edx, [esi+0x2A0]
        W32(c.eax, c.edx);  // 001FDFE3 mov [eax], edx
        c.edx = R32(c.ecx);  // 001FDFE5 mov edx, [ecx]
        c.edx = R32(c.edx + 0x240u);  // 001FDFE7 mov edx, [edx+0x240]
        c.edx = R32(c.edx + 0x2A4u);  // 001FDFED mov edx, [edx+0x2A4]
        W32(c.eax + 0x4u, c.edx);  // 001FDFF3 mov [eax+0x04], edx
        c.ecx = R32(c.ecx);  // 001FDFF6 mov ecx, [ecx]
        c.edx = R32(c.ecx + 0x240u);  // 001FDFF8 mov edx, [ecx+0x240]
        c.ecx = R32(c.edx + 0x2A8u);  // 001FDFFE mov ecx, [edx+0x2A8]
        W32(c.eax + 0x8u, c.ecx);  // 001FE004 mov [eax+0x08], ecx
        c.esi = Pop(c);  // 001FE007 pop esi
        return Ret(c);  // 001FE008 ret
    }
    c.edx = R32(c.edx + 0x23Cu);  // 001FE009 mov edx, [edx+0x23C]
    c.edx = R32(c.edx + 0x10u);  // 001FE00F mov edx, [edx+0x10]
    W32(c.eax, c.edx);  // 001FE012 mov [eax], edx
    c.edx = R32(c.ecx);  // 001FE014 mov edx, [ecx]
    c.edx = R32(c.edx + 0x23Cu);  // 001FE016 mov edx, [edx+0x23C]
    c.edx = R32(c.edx + 0x14u);  // 001FE01C mov edx, [edx+0x14]
    W32(c.eax + 0x4u, c.edx);  // 001FE01F mov [eax+0x04], edx
    c.ecx = R32(c.ecx);  // 001FE022 mov ecx, [ecx]
    c.edx = R32(c.ecx + 0x23Cu);  // 001FE024 mov edx, [ecx+0x23C]
    c.ecx = R32(c.edx + 0x18u);  // 001FE02A mov ecx, [edx+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 001FE02D mov [eax+0x08], ecx
    c.esi = Pop(c);  // 001FE030 pop esi
    return Ret(c);  // 001FE031 ret
}

// Sentient_ForgetRemoved (001FE070)
// another sentient (other) forgets a sentient being removed: its actor forgets it (0x1fd920), a held entity (+8)
// whose sentient it is passes to the sentient's (+8) when other's +4 is team, else is dropped, and its enemy (+0x3c)
// is cleared when it is that one; eax the held entity as it was
void Sentient_ForgetRemoved(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001FE070 push esi
    Push(c, c.edi);  // 001FE071 push edi
    c.edi = c.eax;  // 001FE072 mov edi, eax
    c.eax = R32(c.ebx);  // 001FE074 mov eax, [ebx]
    c.esi = R32(c.eax + 0x240u);  // 001FE076 mov esi, [eax+0x240]
    if (c.esi != 0) {  // 001FE07E jz 0x001FE085
        CallAt(c, 0x001FD920, 0x001FE085);  // 001FE080 call 0x001FD920
    }
    c.eax = R32(c.ebx + 0x8u);  // 001FE085 mov eax, [ebx+0x08]
    if (c.eax == 0) goto loc_001FE0AC;  // 001FE08A jz 0x001FE0AC
    if (R32(c.eax + 0x244u) != c.edi) goto loc_001FE0AC;  // 001FE092 jnz 0x001FE0AC
    c.ecx = R32(c.ebx + 0x4u);  // 001FE094 mov ecx, [ebx+0x04]
    if (c.ecx == R32(c.esp + 0xCu)) {  // 001FE09B jnz 0x001FE0A5
        c.edx = R32(c.edi + 0x8u);  // 001FE09D mov edx, [edi+0x08]
        W32(c.ebx + 0x8u, c.edx);  // 001FE0A0 mov [ebx+0x08], edx
        goto loc_001FE0AC;  // 001FE0A3 jmp 0x001FE0AC
    }
    W32(c.ebx + 0x8u, 0x0u);  // 001FE0A5 mov dword ptr [ebx+0x08], 0x00
loc_001FE0AC:
    ua = R32(c.ebx + 0x3Cu); ub = c.edi;
    c.edi = Pop(c);  // 001FE0AF pop edi
    c.esi = Pop(c);  // 001FE0B0 pop esi
    if (ua == ub) {  // 001FE0B1 jnz 0x001FE0BA
        W32(c.ebx + 0x3Cu, 0x0u);  // 001FE0B3 mov dword ptr [ebx+0x3C], 0x00
    }
    return Ret(c);  // 001FE0BA ret
}

// Actor_IgnoreEnemyFor (001FE1A0)
// the actor ignores its enemy until now + msec (+0x1c of its record of the enemy) and forgets it (0x1fd920)
void Actor_IgnoreEnemyFor(X86Context& c) {
    Push(c, c.esi);  // 001FE1A0 push esi
    c.esi = c.ecx;  // 001FE1A1 mov esi, ecx
    c.ecx = R32(0x98540Cu);  // 001FE1A3 mov ecx, [0x0098540C]
    c.edx = R32(c.esi + 0x4u);  // 001FE1A9 mov edx, [esi+0x04]
    Push(c, c.edi);  // 001FE1AC push edi
    c.edi = c.ecx + c.eax * 1;  // 001FE1AD lea edi, [ecx+eax*1]
    c.ecx = R32(c.edx + 0x3Cu);  // 001FE1B0 mov ecx, [edx+0x3C]
    c.ecx = c.ecx - R32(0x985378u);  // 001FE1B3 sub ecx, [0x00985378]
    c.eax = 0x2AAAAAABu;  // 001FE1B9 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 001FE1BE imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 001FE1C0 sar edx, 0x04
    c.eax = c.edx;  // 001FE1C3 mov eax, edx
    c.eax = c.eax >> 31u;  // 001FE1C5 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 001FE1C8 add eax, edx
    c.eax = c.eax + c.eax * 4;  // 001FE1CA lea eax, [eax+eax*4]
    c.eax = c.eax << 4u;  // 001FE1CD shl eax, 0x04
    W32(c.eax + c.esi * 1 + 0x86Cu, c.edi);  // 001FE1D0 mov [eax+esi*1+0x86C], edi
    c.ecx = R32(c.esi + 0x4u);  // 001FE1D7 mov ecx, [esi+0x04]
    c.edi = R32(c.ecx + 0x3Cu);  // 001FE1DA mov edi, [ecx+0x3C]
    CallAt(c, 0x001FD920, 0x001FE1E2);  // 001FE1DD call 0x001FD920
    c.edi = Pop(c);  // 001FE1E2 pop edi
    c.esi = Pop(c);  // 001FE1E3 pop esi
    return Ret(c);  // 001FE1E4 ret
}

// Actor_FromHandle (001FE1F0)
// the actor of an entity handle (+0x240 of its entity), 0 when the handle is stale or the entity missing
void Actor_FromHandle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 001FE1F0 mov edx, [esp+0x04]
    c.ecx = c.edx;  // 001FE1F4 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 001FE1F6 and ecx, 0xFFF
    c.eax = 0u;  // 001FE1FC xor eax, eax
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_001FE227;  // 001FE204 jnl 0x001FE227
    Push(c, c.esi);  // 001FE206 push esi
    c.esi = R32(c.ecx * 8 + 0x97A96Cu);  // 001FE207 mov esi, [ecx*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 001FE20E shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 001FE213 pop esi
    if (ua != ub) goto loc_001FE227;  // 001FE214 jnz 0x001FE227
    c.ecx = R32(c.ecx * 8 + 0x97A968u);  // 001FE216 mov ecx, [ecx*8+0x97A968]
    if (c.ecx == 0) goto loc_001FE227;  // 001FE21F jz 0x001FE227
    c.eax = R32(c.ecx + 0x240u);  // 001FE221 mov eax, [ecx+0x240]
loc_001FE227:
    return Ret(c, 0x4);  // 001FE227 ret 0x04
}

// Global_AddVelocity (001FE230)
// the global at 0x95f450 moves by its velocity: +0 += +0x34 (three floats); eax the object
void Global_AddVelocity(X86Context& c) {
    c.eax = R32(0x95F450u);  // 001FE230 mov eax, [0x0095F450]
    LoadSS(c, 0, R32(c.eax + 0x34u));  // 001FE235 movss xmm0, dword ptr [eax+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax));  // 001FE23A addss xmm0, [eax]
    W32(c.eax, c.xmm[0].u[0]);  // 001FE23E movss [eax], xmm0
    LoadSS(c, 0, R32(c.eax + 0x38u));  // 001FE242 movss xmm0, dword ptr [eax+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 001FE247 addss xmm0, [eax+0x04]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 001FE24C movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x3Cu));  // 001FE251 movss xmm0, dword ptr [eax+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 001FE256 addss xmm0, [eax+0x08]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 001FE25B movss [eax+0x08], xmm0
    return Ret(c);  // 001FE260 ret
}

// Path_GetNegotiationEndNode (001FE3C0)
// the node at the other end of the path's current negotiation: the node of the current corner (+0x386, 0x1c
// bytes each, handle at +0x18) has a name (+0x38, compared from its 7th byte); the first linked node of type 0x11
// whose target name (+0x30, also from its 7th byte) is the same; 0 for none
void Path_GetNegotiationEndNode(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0;
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x386u)))));  // 001FE3C0 movsx ecx, word ptr [eax+0x386]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 001FE3C7 imul ecx, ecx, 0x1C
    c.eax = c.ecx + c.eax * 1 + 0x18u;  // 001FE3CA lea eax, [ecx+eax*1+0x18]
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 001FE3CE mov ax, word ptr [eax]
    c.esp = c.esp - 0x8u;  // 001FE3D1 sub esp, 0x08
    if ((c.eax & 0xFFFF) != 0) {  // 001FE3D7 jz 0x001FE3DF
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_001FE3E3;  // 001FE3DD jnz 0x001FE3E3
    }
    c.eax = 0u;  // 001FE3DF xor eax, eax
    goto loc_001FE40F;  // 001FE3E1 jmp 0x001FE40F
loc_001FE3E3:
    c.edx = 0u;  // 001FE3E3 xor edx, edx
    SetLow16(c.edx, (c.eax & 0xFFFF));  // 001FE3E5 mov dx, ax
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);  // 001FE3E8 shr dx, 0x09
    c.edx = c.edx - 1u;  // 001FE3EC dec edx
    c.ecx = (c.edx & 0xFFFF);  // 001FE3ED movzx ecx, dx
    c.edx = R32(0x95F4F4u);  // 001FE3F0 mov edx, [0x0095F4F4]
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 001FE3F6 mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == 0) {  // 001FE3FC jnz 0x001FE402
        c.eax = 0u;  // 001FE3FE xor eax, eax
        goto loc_001FE40F;  // 001FE400 jmp 0x001FE40F
    }
    c.edx = R32(c.ecx + 0x10u);  // 001FE402 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 001FE405 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 001FE40A shl eax, 0x07
    c.eax = c.eax + c.edx;  // 001FE40D add eax, edx
loc_001FE40F:
    c.ecx = R32(c.eax + 0x38u);  // 001FE40F mov ecx, [eax+0x38]
    ua = c.ecx;
    Push(c, c.ebx);  // 001FE414 push ebx
    Push(c, c.ebp);  // 001FE415 push ebp
    Push(c, c.esi);  // 001FE416 push esi
    Push(c, c.edi);  // 001FE417 push edi
    if (ua == 0) goto loc_001FE4CF;  // 001FE418 jz 0x001FE4CF
    c.ecx = c.ecx + 0x6u;  // 001FE41E add ecx, 0x06
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 001FE421 mov [esp+0x10], ecx
    if (ua == 0) goto loc_001FE4CF;  // 001FE425 jz 0x001FE4CF
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x62u)))));  // 001FE42B movsx edx, word ptr [eax+0x62]
    c.ebp = 0u;  // 001FE42F xor ebp, ebp
    ua = c.edx;
    W32(c.esp + 0x14u, c.edx);  // 001FE433 mov [esp+0x14], edx
    if (int32_t(ua) <= 0) goto loc_001FE4CF;  // 001FE437 jle 0x001FE4CF
    c.ebx = R32(c.eax + 0x64u);  // 001FE43D mov ebx, [eax+0x64]
loc_001FE440:
    SetLow16(c.eax, uint32_t(R16(c.ebx)));  // 001FE440 mov ax, word ptr [ebx]
    if ((c.eax & 0xFFFF) == 0) goto loc_001FE4C3;  // 001FE446 jz 0x001FE4C3
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_001FE4C3;  // 001FE44C jz 0x001FE4C3
    c.esi = R32(0x95F4F4u);  // 001FE44E mov esi, [0x0095F4F4]
    c.ecx = 0u;  // 001FE454 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 001FE456 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 001FE459 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 001FE45D dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 001FE45E movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 001FE461 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == 0) goto loc_001FE4C3;  // 001FE467 jz 0x001FE4C3
    c.esi = R32(c.ecx + 0x10u);  // 001FE469 mov esi, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 001FE46C and eax, 0x1FF
    c.eax = c.eax << 7u;  // 001FE471 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 001FE474 add eax, esi
    ua = c.eax;
    c.edi = c.eax;  // 001FE476 mov edi, eax
    if (ua == 0) goto loc_001FE4C3;  // 001FE478 jz 0x001FE4C3
    if (R32(c.edi + 0x28u) != 0x11u) goto loc_001FE4C3;  // 001FE47E jnz 0x001FE4C3
    c.ecx = R32(c.edi + 0x30u);  // 001FE480 mov ecx, [edi+0x30]
    if (c.ecx == 0) goto loc_001FE4C3;  // 001FE485 jz 0x001FE4C3
    c.esi = c.ecx + 0x6u;  // 001FE487 lea esi, [ecx+0x06]
    if (c.esi == 0) goto loc_001FE4C3;  // 001FE48C jz 0x001FE4C3
    c.ecx = R32(c.esp + 0x10u);  // 001FE48E mov ecx, [esp+0x10]
loc_001FE492:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 001FE492 mov al, byte ptr [ecx]
    SetLow8(c.edx, (c.eax & 0xFF));  // 001FE494 mov dl, al
    fa = (c.eax & 0xFF); fb = uint32_t(R8(c.esi));  // 001FE496 cmp al, byte ptr [esi]
    if ((c.eax & 0xFF) != uint32_t(R8(c.esi))) goto loc_001FE4B6;  // 001FE498 jnz 0x001FE4B6
    if ((c.edx & 0xFF) != 0) {  // 001FE49C jz 0x001FE4B2
        SetLow8(c.eax, uint32_t(R8(c.ecx + 0x1u)));  // 001FE49E mov al, byte ptr [ecx+0x01]
        SetLow8(c.edx, (c.eax & 0xFF));  // 001FE4A1 mov dl, al
        fa = (c.eax & 0xFF); fb = uint32_t(R8(c.esi + 0x1u));  // 001FE4A3 cmp al, byte ptr [esi+0x01]
        if ((c.eax & 0xFF) != uint32_t(R8(c.esi + 0x1u))) goto loc_001FE4B6;  // 001FE4A6 jnz 0x001FE4B6
        c.ecx = c.ecx + 0x2u;  // 001FE4A8 add ecx, 0x02
        c.esi = c.esi + 0x2u;  // 001FE4AB add esi, 0x02
        if ((c.edx & 0xFF) != 0) goto loc_001FE492;  // 001FE4B0 jnz 0x001FE492
    }
    c.ecx = 0u;  // 001FE4B2 xor ecx, ecx
    goto loc_001FE4BB;  // 001FE4B4 jmp 0x001FE4BB
loc_001FE4B6:
    c.ecx = fa < fb ? 0xFFFFFFFFu : 0u;  // 001FE4B6 sbb ecx, ecx
    c.ecx = c.ecx != 0 ? 0xFFFFFFFFu : 1u;  // 001FE4B8 sbb ecx, 0xFFFFFFFF
loc_001FE4BB:
    if (c.ecx == 0) goto loc_001FE4D9;  // 001FE4BD jz 0x001FE4D9
    c.edx = R32(c.esp + 0x14u);  // 001FE4BF mov edx, [esp+0x14]
loc_001FE4C3:
    c.ebp = c.ebp + 1u;  // 001FE4C3 inc ebp
    c.ebx = c.ebx + 0xCu;  // 001FE4C4 add ebx, 0x0C
    if (int32_t(c.ebp) < int32_t(c.edx)) goto loc_001FE440;  // 001FE4C9 jl 0x001FE440
loc_001FE4CF:
    c.edi = Pop(c);  // 001FE4CF pop edi
    c.esi = Pop(c);  // 001FE4D0 pop esi
    c.ebp = Pop(c);  // 001FE4D1 pop ebp
    c.eax = 0u;  // 001FE4D2 xor eax, eax
    c.ebx = Pop(c);  // 001FE4D4 pop ebx
    c.esp = c.esp + 0x8u;  // 001FE4D5 add esp, 0x08
    return Ret(c);  // 001FE4D8 ret
loc_001FE4D9:
    c.eax = c.edi;  // 001FE4D9 mov eax, edi
    c.edi = Pop(c);  // 001FE4DB pop edi
    c.esi = Pop(c);  // 001FE4DC pop esi
    c.ebp = Pop(c);  // 001FE4DD pop ebp
    c.ebx = Pop(c);  // 001FE4DE pop ebx
    c.esp = c.esp + 0x8u;  // 001FE4DF add esp, 0x08
    return Ret(c);  // 001FE4E2 ret
}

// AI_PointList_Add (001FE4F0)
// adds the points a (+0) and b (+0xc) with the level time as a float (+0x18) to the list (a counter +0, a count +4,
// at most 15 entries of 0x1c bytes from +8): into the next free entry, or once full over the entry whose time is
// farthest from now (by the x87, the first of equals; each distance goes through the game's argument slot of a,
// which keeps the last). The counter is counted up. eax (the entry) and xmm0 as the game leaves them
void AI_PointList_Add(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.ecx = 0u;  // 001FE4F0 xor ecx, ecx
    SetLow16(c.ecx, uint32_t(R16(c.esi + 0x4u)));  // 001FE4F2 mov cx, word ptr [esi+0x04]
    c.esp = c.esp - 0x8u;  // 001FE4F6 sub esp, 0x08
    ua = (c.ecx & 0xFFFF); ub = 0xFu;
    Push(c, c.ebx);  // 001FE4FD push ebx
    c.ebx = R32(c.esp + 0x10u);  // 001FE4FE mov ebx, [esp+0x10]
    if (int16_t(ua) < int16_t(ub)) {  // 001FE502 jnl 0x001FE518
        c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 001FE504 movsx eax, cx
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 001FE507 imul eax, eax, 0x1C
        c.ecx = c.ecx + 1u;  // 001FE50A inc ecx
        c.eax = c.eax + c.esi * 1 + 0x8u;  // 001FE50B lea eax, [eax+esi*1+0x08]
        W16(c.esi + 0x4u, uint16_t((c.ecx & 0xFFFF)));  // 001FE50F mov word ptr [esi+0x04], cx
        goto loc_001FE62D;  // 001FE513 jmp 0x001FE62D
    }
    c.xmm[0] = X86Xmm{};  // 001FE518 xorps xmm0, xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 001FE51B movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(0x98540Cu)));  // 001FE521 cvtsi2ss xmm0, [0x0098540C]
    c.ecx = 0u;  // 001FE529 xor ecx, ecx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 001FE52B movss [esp+0x08], xmm0
    c.eax = 0x2u;  // 001FE531 mov eax, 0x02
    c.edx = c.esi + 0x3Cu;  // 001FE536 lea edx, [esi+0x3C]
    Push(c, c.ebp);  // 001FE539 push ebp
    // 001FE53A lea ebx, [ebx] (filler)
loc_001FE540:
    x87_push(c, double(F(c.esp + 0xCu)));  // 001FE540 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx + 0xFFFFFFE4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001FE544 fsub [edx-0x1C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 001FE547 fabs
    FstpF(c, c.esp + 0x14u);  // 001FE549 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x8u)));  // 001FE54D fld [esp+0x08]
    x87_push(c, double(F(c.esp + 0x14u)));  // 001FE551 fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001FE555 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001FE557 fstp st0
    if (da > db) {  // 001FE559 jbe 0x001FE56A
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 001FE55B movss xmm0, dword ptr [esp+0x14]
        c.ecx = c.eax - 0x2u;  // 001FE561 lea ecx, [eax-0x02]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 001FE564 movss [esp+0x08], xmm0
    }
    x87_push(c, double(F(c.esp + 0xCu)));  // 001FE56A fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001FE56E fsub [edx]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 001FE570 fabs
    FstpF(c, c.esp + 0x14u);  // 001FE572 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x8u)));  // 001FE576 fld [esp+0x08]
    x87_push(c, double(F(c.esp + 0x14u)));  // 001FE57A fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001FE57E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001FE580 fstp st0
    if (da > db) {  // 001FE582 jbe 0x001FE593
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 001FE584 movss xmm0, dword ptr [esp+0x14]
        c.ecx = c.eax - 0x1u;  // 001FE58A lea ecx, [eax-0x01]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 001FE58D movss [esp+0x08], xmm0
    }
    x87_push(c, double(F(c.esp + 0xCu)));  // 001FE593 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001FE597 fsub [edx+0x1C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 001FE59A fabs
    FstpF(c, c.esp + 0x14u);  // 001FE59C fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x8u)));  // 001FE5A0 fld [esp+0x08]
    x87_push(c, double(F(c.esp + 0x14u)));  // 001FE5A4 fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001FE5A8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001FE5AA fstp st0
    if (da > db) {  // 001FE5AC jbe 0x001FE5BC
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 001FE5AE movss xmm0, dword ptr [esp+0x14]
        c.ecx = c.eax;  // 001FE5B4 mov ecx, eax
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 001FE5B6 movss [esp+0x08], xmm0
    }
    x87_push(c, double(F(c.esp + 0xCu)));  // 001FE5BC fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001FE5C0 fsub [edx+0x38]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 001FE5C3 fabs
    FstpF(c, c.esp + 0x14u);  // 001FE5C5 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x8u)));  // 001FE5C9 fld [esp+0x08]
    x87_push(c, double(F(c.esp + 0x14u)));  // 001FE5CD fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001FE5D1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001FE5D3 fstp st0
    if (da > db) {  // 001FE5D5 jbe 0x001FE5E6
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 001FE5D7 movss xmm0, dword ptr [esp+0x14]
        c.ecx = c.eax + 0x1u;  // 001FE5DD lea ecx, [eax+0x01]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 001FE5E0 movss [esp+0x08], xmm0
    }
    x87_push(c, double(F(c.esp + 0xCu)));  // 001FE5E6 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx + 0x54u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001FE5EA fsub [edx+0x54]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 001FE5ED fabs
    FstpF(c, c.esp + 0x14u);  // 001FE5EF fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x8u)));  // 001FE5F3 fld [esp+0x08]
    x87_push(c, double(F(c.esp + 0x14u)));  // 001FE5F7 fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001FE5FB fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001FE5FD fstp st0
    if (da > db) {  // 001FE5FF jbe 0x001FE610
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 001FE601 movss xmm0, dword ptr [esp+0x14]
        c.ecx = c.eax + 0x2u;  // 001FE607 lea ecx, [eax+0x02]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 001FE60A movss [esp+0x08], xmm0
    }
    c.eax = c.eax + 0x5u;  // 001FE610 add eax, 0x05
    c.ebp = c.eax - 0x2u;  // 001FE613 lea ebp, [eax-0x02]
    c.edx = c.edx + 0x8Cu;  // 001FE616 add edx, 0x8C
    if (int32_t(c.ebp) < int32_t(0xFu)) goto loc_001FE540;  // 001FE61F jl 0x001FE540
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 001FE625 imul ecx, ecx, 0x1C
    c.eax = c.ecx + c.esi * 1 + 0x8u;  // 001FE628 lea eax, [ecx+esi*1+0x08]
    c.ebp = Pop(c);  // 001FE62C pop ebp
loc_001FE62D:
    c.ecx = R32(c.ebx);  // 001FE62D mov ecx, [ebx]
    W32(c.eax, c.ecx);  // 001FE62F mov [eax], ecx
    c.edx = R32(c.ebx + 0x4u);  // 001FE631 mov edx, [ebx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 001FE634 mov [eax+0x04], edx
    c.ecx = R32(c.ebx + 0x8u);  // 001FE637 mov ecx, [ebx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 001FE63A mov [eax+0x08], ecx
    c.edx = R32(c.edi);  // 001FE63D mov edx, [edi]
    W32(c.eax + 0xCu, c.edx);  // 001FE63F mov [eax+0x0C], edx
    c.ecx = R32(c.edi + 0x4u);  // 001FE642 mov ecx, [edi+0x04]
    W32(c.eax + 0x10u, c.ecx);  // 001FE645 mov [eax+0x10], ecx
    c.edx = R32(c.edi + 0x8u);  // 001FE648 mov edx, [edi+0x08]
    W32(c.eax + 0x14u, c.edx);  // 001FE64B mov [eax+0x14], edx
    c.xmm[0].f[0] = float(int32_t(R32(0x98540Cu)));  // 001FE64E cvtsi2ss xmm0, [0x0098540C]
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 001FE656 movss [eax+0x18], xmm0
    W32(c.esi, R32(c.esi) + 1u);  // 001FE65B inc [esi]
    c.ebx = Pop(c);  // 001FE65D pop ebx
    c.esp = c.esp + 0x8u;  // 001FE65E add esp, 0x08
    return Ret(c, 0x4);  // 001FE661 ret 0x04
}

// Path_Reset (001FECF0)
// a path (0xf7 words) cleared, its lookahead (+0x3b4) back to the default and +0x38c 0
void Path_Reset(X86Context& c) {
    LoadSS(c, 0, R32(0x83EBC8u));  // 001FECF0 movss xmm0, dword ptr [0x0083EBC8]
    Push(c, c.edi);  // 001FECF8 push edi
    c.eax = 0u;  // 001FECF9 xor eax, eax
    c.ecx = 0xF7u;  // 001FECFB mov ecx, 0xF7
    c.edi = c.edx;  // 001FED00 mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 001FED02 rep stosd
    W32(c.edx + 0x3B4u, c.xmm[0].u[0]);  // 001FED04 movss [edx+0x3B4], xmm0
    W32(c.edx + 0x38Cu, c.eax);  // 001FED0C mov [edx+0x38C], eax
    c.edi = Pop(c);  // 001FED12 pop edi
    return Ret(c);  // 001FED13 ret
}

// Actor_GrenadeTargetClear (001FF030)
// no sentient but the actor's enemies is within the weapon's grenade radius (+0x724 times 0x00830f60, squared) of
// the point; xmm0..xmm4 as the game leaves them
void Actor_GrenadeTargetClear(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 001FF030 sub esp, 0x14
    c.eax = R32(0x95F4D8u);  // 001FF033 mov eax, [0x0095F4D8]
    c.edx = R32(c.eax + c.ecx * 4);  // 001FF038 mov edx, [eax+ecx*4]
    c.eax = R32(c.esp + 0x18u);  // 001FF03B mov eax, [esp+0x18]
    c.ecx = R32(c.eax + 0x4u);  // 001FF03F mov ecx, [eax+0x04]
    c.xmm[4].f[0] = float(int32_t(R32(c.edx + 0x724u)));  // 001FF042 cvtsi2ss xmm4, [edx+0x724]
    c.edx = R32(c.ecx + 0x4u);  // 001FF04A mov edx, [ecx+0x04]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x830F60u));  // 001FF04D mulss xmm4, [0x00830F60]
    Push(c, c.esi);  // 001FF055 push esi
    c.esi = 0x1u;  // 001FF056 mov esi, 0x01
    W32(c.esp + 0xCu, c.esi);  // 001FF05B mov [esp+0x0C], esi
    W32(c.esp + 0x4u, 0x0u);  // 001FF05F mov dword ptr [esp+0x04], 0x00
    W32(c.esp + 0x8u, 0x2u);  // 001FF067 mov dword ptr [esp+0x08], 0x02
    W32(c.esp + 0x10u, 0x0u);  // 001FF06F mov dword ptr [esp+0x10], 0x00
    W32(c.esp + 0x14u, 0x0u);  // 001FF077 mov dword ptr [esp+0x14], 0x00
    c.ecx = R32(c.esp + c.edx * 4 + 0x4u);  // 001FF07F mov ecx, [esp+edx*4+0x04]
    c.esi = c.esi << (c.ecx & 31);  // 001FF083 shl esi, cl
    Push(c, c.edi);  // 001FF085 push edi
    c.esi = ~c.esi;  // 001FF086 not esi
    CallAt(c, 0x001FA570, 0x001FF08D);  // 001FF088 call 0x001FA570
    if (c.eax == 0) goto loc_001FF0F2;  // 001FF08F jz 0x001FF0F2
loc_001FF091:
    c.ecx = R32(c.eax);  // 001FF091 mov ecx, [eax]
    LoadSS(c, 1, R32(c.ecx + 0x140u));  // 001FF093 movss xmm1, dword ptr [ecx+0x140]
    LoadSS(c, 0, R32(c.ebx));  // 001FF09B movss xmm0, dword ptr [ebx]
    LoadSS(c, 2, R32(c.ecx + 0x144u));  // 001FF09F movss xmm2, dword ptr [ecx+0x144]
    LoadSS(c, 3, R32(c.ecx + 0x148u));  // 001FF0A7 movss xmm3, dword ptr [ecx+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001FF0AF subss xmm0, xmm1
    LoadSS(c, 1, R32(c.ebx + 0x4u));  // 001FF0B3 movss xmm1, dword ptr [ebx+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 001FF0B8 subss xmm1, xmm2
    LoadSS(c, 2, R32(c.ebx + 0x8u));  // 001FF0BC movss xmm2, dword ptr [ebx+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 001FF0C1 subss xmm2, xmm3
    c.xmm[3] = c.xmm[2];  // 001FF0C5 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FF0C8 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 001FF0CC movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FF0CF mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 001FF0D3 movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FF0D6 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 001FF0DA mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 001FF0DE addss xmm3, xmm1
    if (c.xmm[4].f[0] >= c.xmm[3].f[0]) goto loc_001FF0FF;  // 001FF0E5 jnb 0x001FF0FF
    c.edi = c.esi;  // 001FF0E7 mov edi, esi
    CallAt(c, 0x001FA510, 0x001FF0EE);  // 001FF0E9 call 0x001FA510
    if (c.eax != 0) goto loc_001FF091;  // 001FF0F0 jnz 0x001FF091
loc_001FF0F2:
    c.edi = Pop(c);  // 001FF0F2 pop edi
    c.eax = 0x1u;  // 001FF0F3 mov eax, 0x01
    c.esi = Pop(c);  // 001FF0F8 pop esi
    c.esp = c.esp + 0x14u;  // 001FF0F9 add esp, 0x14
    return Ret(c, 0x4);  // 001FF0FC ret 0x04
loc_001FF0FF:
    c.edi = Pop(c);  // 001FF0FF pop edi
    c.eax = 0u;  // 001FF100 xor eax, eax
    c.esi = Pop(c);  // 001FF102 pop esi
    c.esp = c.esp + 0x14u;  // 001FF103 add esp, 0x14
    return Ret(c, 0x4);  // 001FF106 ret 0x04
}

// AI_OffsetInFacingFrame (001FF110)
// a point offset from p (on the stack) in the frame facing from a to p on the ground: out = p + the offset (ebx)
// turned to the direction p - a (unit length unless its length is 0x0083eafc; the length goes to p's argument slot,
// as the game leaves it), z added as is; out2 (on the stack) = out moved toward a by 0x0083eb58 of the way. xmm0 to
// xmm3 as the game leaves them
void AI_OffsetInFacingFrame(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x8u;  // 001FF110 sub esp, 0x08
    Push(c, c.ebp);  // 001FF113 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 001FF114 mov ebp, [esp+0x10]
    LoadSS(c, 1, R32(c.ebp + 0x4u));  // 001FF118 movss xmm1, dword ptr [ebp+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x4u);  // 001FF11D subss xmm1, [edi+0x04]
    LoadSS(c, 0, R32(c.ebp));  // 001FF122 movss xmm0, dword ptr [ebp]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 001FF127 subss xmm0, [edi]
    c.xmm[2] = c.xmm[1];  // 001FF12B movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FF12E mulss xmm2, xmm1
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 001FF132 movss [esp+0x08], xmm1
    c.xmm[1] = c.xmm[0];  // 001FF138 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 001FF13B mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FF13F addss xmm2, xmm1
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 001FF143 movss [esp+0x10], xmm2
    x87_push(c, double(F(c.esp + 0x10u)));  // 001FF149 fld [esp+0x10]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 001FF14D movss [esp+0x04], xmm0
    CallAt(c, 0x0033ACF4, 0x001FF158);  // 001FF153 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 001FF158 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 001FF15C fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 001FF160 fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 001FF164 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x10u)));  // 001FF16A fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001FF16E fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001FF170 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 001FF172 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001FF176 jnp 0x001FF197
        LoadSS(c, 1, R32(0x83EB20u));  // 001FF178 movss xmm1, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x10u);  // 001FF180 divss xmm1, [esp+0x10]
        c.xmm[0] = c.xmm[1];  // 001FF186 movaps xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4u));  // 001FF189 mulss xmm0, [esp+0x04]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x8u));  // 001FF18F mulss xmm1, [esp+0x08]
        goto loc_001FF1A3;  // 001FF195 jmp 0x001FF1A3
    }
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 001FF197 movss xmm1, dword ptr [esp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 001FF19D movss xmm0, dword ptr [esp+0x04]
loc_001FF1A3:
    LoadSS(c, 2, R32(c.ebx));  // 001FF1A3 movss xmm2, dword ptr [ebx]
    LoadSS(c, 3, R32(c.ebx + 0x4u));  // 001FF1A7 movss xmm3, dword ptr [ebx+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001FF1AC mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebp));  // 001FF1B0 addss xmm2, [ebp]
    c.eax = R32(c.esp + 0x14u);  // 001FF1B5 mov eax, [esp+0x14]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 001FF1B9 mulss xmm3, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 001FF1BD subss xmm2, xmm3
    W32(c.esi, c.xmm[2].u[0]);  // 001FF1C1 movss [esi], xmm2
    LoadSS(c, 2, R32(c.ebx + 0x4u));  // 001FF1C5 movss xmm2, dword ptr [ebx+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001FF1CA mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.ebx));  // 001FF1CE movss xmm0, dword ptr [ebx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FF1D2 mulss xmm0, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001FF1D6 addss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebp + 0x4u));  // 001FF1DA addss xmm2, [ebp+0x04]
    W32(c.esi + 0x4u, c.xmm[2].u[0]);  // 001FF1DF movss [esi+0x04], xmm2
    LoadSS(c, 3, R32(c.ebp + 0x8u));  // 001FF1E4 movss xmm3, dword ptr [ebp+0x08]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.ebx + 0x8u));  // 001FF1E9 addss xmm3, [ebx+0x08]
    W32(c.esi + 0x8u, c.xmm[3].u[0]);  // 001FF1EE movss [esi+0x08], xmm3
    LoadSS(c, 1, R32(c.edi + 0x4u));  // 001FF1F3 movss xmm1, dword ptr [edi+0x04]
    LoadSS(c, 0, R32(c.edi));  // 001FF1F8 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 001FF1FC subss xmm0, [esi]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 001FF200 subss xmm1, xmm2
    LoadSS(c, 2, R32(c.edi + 0x8u));  // 001FF204 movss xmm2, dword ptr [edi+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 001FF209 subss xmm2, xmm3
    LoadSS(c, 3, R32(0x83EB58u));  // 001FF20D movss xmm3, dword ptr [0x0083EB58]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 001FF215 mulss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 001FF219 mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 001FF21D mulss xmm2, xmm3
    LoadSS(c, 3, R32(c.esi));  // 001FF221 movss xmm3, dword ptr [esi]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 001FF225 addss xmm3, xmm0
    W32(c.eax, c.xmm[3].u[0]);  // 001FF229 movss [eax], xmm3
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 001FF22D movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FF232 addss xmm0, xmm1
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 001FF236 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 001FF23B movss xmm0, dword ptr [esi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 001FF240 addss xmm0, xmm2
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 001FF244 movss [eax+0x08], xmm0
    c.ebp = Pop(c);  // 001FF249 pop ebp
    c.esp = c.esp + 0x8u;  // 001FF24A add esp, 0x08
    return Ret(c, 0x8);  // 001FF24D ret 0x08
}

// Actor_NameIndex (001FF250)
// the index of a name in the 19 {name, value} pairs at 0x8fedb0 (Q_stricmpn, 99999 characters), 0 when none
void Actor_NameIndex(X86Context& c) {
    Push(c, c.esi);  // 001FF250 push esi
    c.esi = 0u;  // 001FF251 xor esi, esi
loc_001FF253:
    c.eax = R32(c.esi * 8 + 0x8FEDB0u);  // 001FF253 mov eax, [esi*8+0x8FEDB0]
    if (c.eax == 0) goto loc_001FF275;  // 001FF25C jz 0x001FF275
    if (c.edi == 0) goto loc_001FF275;  // 001FF260 jz 0x001FF275
    Push(c, 0x1869Fu);  // 001FF262 push 0x1869F
    Push(c, c.eax);  // 001FF267 push eax
    Push(c, c.edi);  // 001FF268 push edi
    CallAt(c, 0x000441C0, 0x001FF26E);  // 001FF269 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 001FF26E add esp, 0x0C
    if (c.eax == 0) goto loc_001FF27F;  // 001FF273 jz 0x001FF27F
loc_001FF275:
    c.esi = c.esi + 1u;  // 001FF275 inc esi
    if (c.esi < 0x13u) goto loc_001FF253;  // 001FF279 jb 0x001FF253
    c.eax = 0u;  // 001FF27B xor eax, eax
    c.esi = Pop(c);  // 001FF27D pop esi
    return Ret(c);  // 001FF27E ret
loc_001FF27F:
    c.eax = c.esi;  // 001FF27F mov eax, esi
    c.esi = Pop(c);  // 001FF281 pop esi
    return Ret(c);  // 001FF282 ret
}

// Actor_SetMoveThink (001FF290)
// the entity's next think (+0x254) is the one in ecx while its velocity (+0x2a0) is under 1 across, else 0x987be8;
// +0x27c = 7, byte +0x285 = 0; ecx as stored
void Actor_SetMoveThink(X86Context& c) {
    LoadSS(c, 1, R32(c.eax + 0x2A0u));  // 001FF290 movss xmm1, dword ptr [eax+0x2A0]
    LoadSS(c, 0, R32(c.eax + 0x2A4u));  // 001FF298 movss xmm0, dword ptr [eax+0x2A4]
    c.xmm[2] = c.xmm[1];  // 001FF2A0 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FF2A3 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 001FF2A7 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 001FF2AA mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001FF2AE movss xmm0, dword ptr [0x0083EB20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FF2B6 addss xmm2, xmm1
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) {  // 001FF2BD jnbe 0x001FF2C4
        c.ecx = 0x987BE8u;  // 001FF2BF mov ecx, 0x987BE8
    }
    W32(c.eax + 0x254u, c.ecx);  // 001FF2C4 mov [eax+0x254], ecx
    W32(c.eax + 0x27Cu, 0x7u);  // 001FF2CA mov dword ptr [eax+0x27C], 0x07
    W8(c.eax + 0x285u, uint8_t(0x0u));  // 001FF2D4 mov byte ptr [eax+0x285], 0x00
    return Ret(c);  // 001FF2DB ret
}

// Actor_MainCharacterPriority (001FFAC0)
// how much the entity matters to the AI: 5000 for an actor whose name (after its last 0x0082d6e4 separator) is in
// the main characters list (0x008db468), +1000 for flag +0x7df, +1000 without +0x29c, +600 for an axis sentient,
// -1000 for its +0x5b, minus its +0x18 (truncated)
void Actor_MainCharacterPriority(X86Context& c) {
    Push(c, c.ebx);  // 001FFAC0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 001FFAC1 mov ebx, [esp+0x08]
    if (c.ebx == 0) {  // 001FFAC7 jnz 0x001FFACD
        c.eax = 0u;  // 001FFAC9 xor eax, eax
        c.ebx = Pop(c);  // 001FFACB pop ebx
        return Ret(c);  // 001FFACC ret
    }
    c.eax = R32(c.ebx + 0x240u);  // 001FFACD mov eax, [ebx+0x240]
    Push(c, c.ebp);  // 001FFAD3 push ebp
    c.ebp = 0u;  // 001FFAD4 xor ebp, ebp
    if (c.eax == 0) goto loc_001FFB5F;  // 001FFAD8 jz 0x001FFB5F
    c.ecx = R32(c.eax + 0xECu);  // 001FFADE mov ecx, [eax+0xEC]
    if (c.ecx == 0) goto loc_001FFB49;  // 001FFAE6 jz 0x001FFB49
    c.ecx = c.ecx + 0x6u;  // 001FFAE8 add ecx, 0x06
    if (c.ecx == 0) goto loc_001FFB49;  // 001FFAEB jz 0x001FFB49
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_001FFB49;  // 001FFAF0 jz 0x001FFB49
    c.eax = R32(c.eax + 0xECu);  // 001FFAF2 mov eax, [eax+0xEC]
    if (c.eax == 0) goto loc_001FFB49;  // 001FFAFA jz 0x001FFB49
    Push(c, c.edi);  // 001FFAFC push edi
    c.edi = c.eax + 0x6u;  // 001FFAFD lea edi, [eax+0x06]
    if (c.edi == 0) goto loc_001FFB48;  // 001FFB02 jz 0x001FFB48
    Push(c, 0x82D6E4u);  // 001FFB04 push 0x82D6E4
    Push(c, c.edi);  // 001FFB09 push edi
    CallAt(c, 0x001EFB10, 0x001FFB0F);  // 001FFB0A call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 001FFB0F add esp, 0x08
    if (c.eax != 0) {  // 001FFB14 jz 0x001FFB19
        c.edi = c.eax + 0x1u;  // 001FFB16 lea edi, [eax+0x01]
    }
    c.eax = R32(0x8DB468u);  // 001FFB19 mov eax, [0x008DB468]
    if (c.eax == 0) goto loc_001FFB48;  // 001FFB20 jz 0x001FFB48
    Push(c, c.esi);  // 001FFB22 push esi
    c.esi = 0x8DB468u;  // 001FFB23 mov esi, 0x8DB468
loc_001FFB28:
    Push(c, c.edi);  // 001FFB28 push edi
    Push(c, c.eax);  // 001FFB29 push eax
    CallAt(c, 0x001F1443, 0x001FFB2F);  // 001FFB2A call 0x001F1443
    c.esp = c.esp + 0x8u;  // 001FFB2F add esp, 0x08
    if (c.eax != 0) {  // 001FFB34 jz 0x001FFB42
        c.eax = R32(c.esi + 0x4u);  // 001FFB36 mov eax, [esi+0x04]
        c.esi = c.esi + 0x4u;  // 001FFB39 add esi, 0x04
        if (c.eax != 0) goto loc_001FFB28;  // 001FFB3E jnz 0x001FFB28
        goto loc_001FFB47;  // 001FFB40 jmp 0x001FFB47
    }
    c.ebp = 0x1388u;  // 001FFB42 mov ebp, 0x1388
loc_001FFB47:
    c.esi = Pop(c);  // 001FFB47 pop esi
loc_001FFB48:
    c.edi = Pop(c);  // 001FFB48 pop edi
loc_001FFB49:
    c.eax = R32(c.ebx + 0x240u);  // 001FFB49 mov eax, [ebx+0x240]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x7DFu)));  // 001FFB4F mov cl, byte ptr [eax+0x7DF]
    if ((c.ecx & 0xFF) == 0) goto loc_001FFB5F;  // 001FFB57 jz 0x001FFB5F
    c.ebp = c.ebp + 0x3E8u;  // 001FFB59 add ebp, 0x3E8
loc_001FFB5F:
    c.eax = R32(c.ebx + 0x29Cu);  // 001FFB5F mov eax, [ebx+0x29C]
    if (c.eax == 0) {  // 001FFB67 jnz 0x001FFB6F
        c.ebp = c.ebp + 0x3E8u;  // 001FFB69 add ebp, 0x3E8
    }
    c.eax = R32(c.ebx + 0x244u);  // 001FFB6F mov eax, [ebx+0x244]
    if (c.eax != 0) {  // 001FFB77 jz 0x001FFB99
        if (R32(c.eax + 0x4u) == 0x2u) {  // 001FFB7D jnz 0x001FFB85
            c.ebp = c.ebp + 0x258u;  // 001FFB7F add ebp, 0x258
        }
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x5Bu)));  // 001FFB85 mov cl, byte ptr [eax+0x5B]
        if ((c.ecx & 0xFF) != 0) {  // 001FFB8A jz 0x001FFB92
            c.ebp = c.ebp - 0x3E8u;  // 001FFB8C sub ebp, 0x3E8
        }
        c.ecx = uint32_t(sse_cvtt(F(c.eax + 0x18u)));  // 001FFB92 cvttss2si ecx, [eax+0x18]
        c.ebp = c.ebp - c.ecx;  // 001FFB97 sub ebp, ecx
    }
    c.eax = c.ebp;  // 001FFB99 mov eax, ebp
    c.ebp = Pop(c);  // 001FFB9B pop ebp
    c.ebx = Pop(c);  // 001FFB9C pop ebx
    return Ret(c);  // 001FFB9D ret
}

// Actor_SetEntityYaw (001FFD10)
// the entity's angles (+0x150) set to the yaw alone, through a short; xmm0 zero, xmm1 the yaw
void Actor_SetEntityYaw(X86Context& c) {
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBD8u));  // 001FFD10 mulss xmm1, [0x0083EBD8]
    c.eax = R32(c.eax);  // 001FFD18 mov eax, [eax]
    c.xmm[0] = X86Xmm{};  // 001FFD1A xorps xmm0, xmm0
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 001FFD1D cvttss2si ecx, xmm1
    c.ecx = c.ecx & 0xFFFFu;  // 001FFD21 and ecx, 0xFFFF
    W32(c.eax + 0x150u, c.xmm[0].u[0]);  // 001FFD27 movss [eax+0x150], xmm0
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 001FFD2F cvtsi2ss xmm1, ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBD4u));  // 001FFD33 mulss xmm1, [0x0083EBD4]
    W32(c.eax + 0x154u, c.xmm[1].u[0]);  // 001FFD3B movss [eax+0x154], xmm1
    W32(c.eax + 0x158u, c.xmm[0].u[0]);  // 001FFD43 movss [eax+0x158], xmm0
    return Ret(c);  // 001FFD4B ret
}

// Actor_SetAnglesThroughShort (001FFD50)
// angles +4 (a) and +8, +0xc (both b) through a short each
void Actor_SetAnglesThroughShort(X86Context& c) {
    LoadSS(c, 0, R32(0x83EBD8u));  // 001FFD50 movss xmm0, dword ptr [0x0083EBD8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 001FFD58 mulss xmm1, xmm0
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 001FFD5C cvttss2si ecx, xmm1
    LoadSS(c, 1, R32(0x83EBD4u));  // 001FFD60 movss xmm1, dword ptr [0x0083EBD4]
    c.ecx = c.ecx & 0xFFFFu;  // 001FFD68 and ecx, 0xFFFF
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 001FFD6E cvtsi2ss xmm2, ecx
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FFD72 mulss xmm2, xmm1
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 001FFD76 movss [eax+0x04], xmm2
    LoadSS(c, 2, R32(c.esp + 0x4u));  // 001FFD7B movss xmm2, dword ptr [esp+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001FFD81 mulss xmm2, xmm0
    c.edx = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 001FFD85 cvttss2si edx, xmm2
    c.edx = c.edx & 0xFFFFu;  // 001FFD89 and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 001FFD8F cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FFD93 mulss xmm0, xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 001FFD97 movss [eax+0x08], xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 001FFD9C movss [eax+0x0C], xmm0
    return Ret(c, 0x4);  // 001FFDA1 ret 0x04
}

// PathNode_Next (002B0670): the next path node of a type after one (in: ECX, EAX)
void PathNode_Next(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002B0670 push ecx
    c.eax = uint32_t(R16(c.eax));  // 002B0671 movzx eax, word ptr [eax]
    c.ecx = 0u;  // 002B0674 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002B0676 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002B0679 shr cx, 0x09
    Push(c, c.ebx);  // 002B067D push ebx
    c.ebx = R32(c.esp + 0xCu);  // 002B067E mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 002B0682 push ebp
    Push(c, c.esi);  // 002B0683 push esi
    Push(c, c.edi);  // 002B0684 push edi
    c.eax = c.eax & 0x1FFu;  // 002B0685 and eax, 0x1FF
    c.ecx = c.ecx - 1u;  // 002B068A dec ecx
    c.edi = (c.ecx & 0xFFFF);  // 002B068B movzx edi, cx
    c.ecx = R32(c.ebx + c.edi * 4 + 0x8u);  // 002B068E mov ecx, [ebx+edi*4+0x08]
    c.esi = R32(c.ecx + 0x4u);  // 002B0692 mov esi, [ecx+0x04]
    c.eax = c.eax + 1u;  // 002B0695 inc eax
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_002B06C4;  // 002B0698 jnl 0x002B06C4
    c.ebx = R32(c.ecx + 0x10u);  // 002B069A mov ebx, [ecx+0x10]
    c.edx = c.eax;  // 002B069D mov edx, eax
    c.edx = c.edx << 7u;  // 002B069F shl edx, 0x07
    c.edx = c.edx + c.ebx * 1 + 0x28u;  // 002B06A2 lea edx, [edx+ebx*1+0x28]
loc_002B06A6:
    c.ecx = R32(c.edx);  // 002B06A6 mov ecx, [edx]
    c.ebp = 0x1u;  // 002B06A8 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 002B06AD shl ebp, cl
    if ((R32(c.esp + 0x1Cu) & c.ebp) != 0) goto loc_002B0732;  // 002B06B3 jnz 0x002B0732
    c.eax = c.eax + 1u;  // 002B06B5 inc eax
    c.edx = c.edx + 0x80u;  // 002B06B6 add edx, 0x80
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002B06A6;  // 002B06BE jl 0x002B06A6
    c.ebx = R32(c.esp + 0x18u);  // 002B06C0 mov ebx, [esp+0x18]
loc_002B06C4:
    c.eax = R32(c.ebx + 0x194u);  // 002B06C4 mov eax, [ebx+0x194]
    c.edx = R32(c.eax + 0xCu);  // 002B06CA mov edx, [eax+0x0C]
    c.edi = c.edi + 1u;  // 002B06CD inc edi
    ua = c.edi; ub = c.edx;
    W32(c.esp + 0x10u, c.edx);  // 002B06D0 mov [esp+0x10], edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002B0728;  // 002B06D4 jnl 0x002B0728
    c.ebx = c.ebx + c.edi * 4 + 0x8u;  // 002B06D6 lea ebx, [ebx+edi*4+0x08]
    // 002B06DA lea ebx, [ebx] (filler)
loc_002B06E0:
    c.ecx = R32(c.ebx);  // 002B06E0 mov ecx, [ebx]
    if (c.ecx == 0) goto loc_002B0720;  // 002B06E4 jz 0x002B0720
    c.eax = R32(c.ecx + 0x4u);  // 002B06E6 mov eax, [ecx+0x04]
    if (c.eax == 0) goto loc_002B0720;  // 002B06EB jz 0x002B0720
    c.eax = 0u;  // 002B06ED xor eax, eax
    if (int32_t(c.esi) <= 0) goto loc_002B0720;  // 002B06F1 jle 0x002B0720
    c.edx = R32(c.ecx + 0x10u);  // 002B06F3 mov edx, [ecx+0x10]
    c.edx = c.edx + 0x28u;  // 002B06F6 add edx, 0x28
    // 002B06F9 lea esp, [esp] (filler)
loc_002B0700:
    c.ecx = R32(c.edx);  // 002B0700 mov ecx, [edx]
    c.ebp = 0x1u;  // 002B0702 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 002B0707 shl ebp, cl
    c.ecx = R32(c.esp + 0x1Cu);  // 002B0709 mov ecx, [esp+0x1C]
    if ((c.ecx & c.ebp) != 0) goto loc_002B073F;  // 002B070F jnz 0x002B073F
    c.eax = c.eax + 1u;  // 002B0711 inc eax
    c.edx = c.edx + 0x80u;  // 002B0712 add edx, 0x80
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002B0700;  // 002B071A jl 0x002B0700
    c.edx = R32(c.esp + 0x10u);  // 002B071C mov edx, [esp+0x10]
loc_002B0720:
    c.edi = c.edi + 1u;  // 002B0720 inc edi
    c.ebx = c.ebx + 0x4u;  // 002B0721 add ebx, 0x04
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_002B06E0;  // 002B0726 jl 0x002B06E0
loc_002B0728:
    c.edi = Pop(c);  // 002B0728 pop edi
    c.esi = Pop(c);  // 002B0729 pop esi
    c.ebp = Pop(c);  // 002B072A pop ebp
    c.eax = 0u;  // 002B072B xor eax, eax
    c.ebx = Pop(c);  // 002B072D pop ebx
    c.ecx = Pop(c);  // 002B072E pop ecx
    return Ret(c, 0x8);  // 002B072F ret 0x08
loc_002B0732:
    c.edi = Pop(c);  // 002B0732 pop edi
    c.esi = Pop(c);  // 002B0733 pop esi
    c.eax = c.eax << 7u;  // 002B0734 shl eax, 0x07
    c.ebp = Pop(c);  // 002B0737 pop ebp
    c.eax = c.eax + c.ebx;  // 002B0738 add eax, ebx
    c.ebx = Pop(c);  // 002B073A pop ebx
    c.ecx = Pop(c);  // 002B073B pop ecx
    return Ret(c, 0x8);  // 002B073C ret 0x08
loc_002B073F:
    c.edx = R32(c.esp + 0x18u);  // 002B073F mov edx, [esp+0x18]
    c.ecx = R32(c.edx + c.edi * 4 + 0x8u);  // 002B0743 mov ecx, [edx+edi*4+0x08]
    c.edx = R32(c.ecx + 0x10u);  // 002B0747 mov edx, [ecx+0x10]
    c.edi = Pop(c);  // 002B074A pop edi
    c.esi = Pop(c);  // 002B074B pop esi
    c.eax = c.eax << 7u;  // 002B074C shl eax, 0x07
    c.ebp = Pop(c);  // 002B074F pop ebp
    c.eax = c.eax + c.edx;  // 002B0750 add eax, edx
    c.ebx = Pop(c);  // 002B0752 pop ebx
    c.ecx = Pop(c);  // 002B0753 pop ecx
    return Ret(c, 0x8);  // 002B0754 ret 0x08
}

// PathNode_First (002B0760): the first path node of a type (in: ECX)
void PathNode_First(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 002B0760 push ecx
    Push(c, c.ebx);  // 002B0761 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 002B0762 mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx + 0x194u);  // 002B0766 mov eax, [ebx+0x194]
    c.edx = R32(c.eax + 0xCu);  // 002B076C mov edx, [eax+0x0C]
    Push(c, c.ebp);  // 002B076F push ebp
    Push(c, c.esi);  // 002B0770 push esi
    Push(c, c.edi);  // 002B0771 push edi
    c.edi = 0u;  // 002B0772 xor edi, edi
    ua = c.edx;
    W32(c.esp + 0x10u, c.edx);  // 002B0776 mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_002B07BD;  // 002B077A jle 0x002B07BD
    c.ebx = c.ebx + 0x8u;  // 002B077C add ebx, 0x08
loc_002B0780:
    c.ecx = R32(c.ebx);  // 002B0780 mov ecx, [ebx]
    if (c.ecx == 0) goto loc_002B07B5;  // 002B0784 jz 0x002B07B5
    c.esi = R32(c.ecx + 0x4u);  // 002B0786 mov esi, [ecx+0x04]
    c.eax = 0u;  // 002B0789 xor eax, eax
    if (int32_t(c.esi) <= 0) goto loc_002B07B5;  // 002B078D jle 0x002B07B5
    c.edx = R32(c.ecx + 0x10u);  // 002B078F mov edx, [ecx+0x10]
    c.edx = c.edx + 0x28u;  // 002B0792 add edx, 0x28
loc_002B0795:
    c.ecx = R32(c.edx);  // 002B0795 mov ecx, [edx]
    c.ebp = 0x1u;  // 002B0797 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 002B079C shl ebp, cl
    c.ecx = R32(c.esp + 0x1Cu);  // 002B079E mov ecx, [esp+0x1C]
    if ((c.ecx & c.ebp) != 0) goto loc_002B07C7;  // 002B07A4 jnz 0x002B07C7
    c.eax = c.eax + 1u;  // 002B07A6 inc eax
    c.edx = c.edx + 0x80u;  // 002B07A7 add edx, 0x80
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002B0795;  // 002B07AF jl 0x002B0795
    c.edx = R32(c.esp + 0x10u);  // 002B07B1 mov edx, [esp+0x10]
loc_002B07B5:
    c.edi = c.edi + 1u;  // 002B07B5 inc edi
    c.ebx = c.ebx + 0x4u;  // 002B07B6 add ebx, 0x04
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_002B0780;  // 002B07BB jl 0x002B0780
loc_002B07BD:
    c.edi = Pop(c);  // 002B07BD pop edi
    c.esi = Pop(c);  // 002B07BE pop esi
    c.ebp = Pop(c);  // 002B07BF pop ebp
    c.eax = 0u;  // 002B07C0 xor eax, eax
    c.ebx = Pop(c);  // 002B07C2 pop ebx
    c.ecx = Pop(c);  // 002B07C3 pop ecx
    return Ret(c, 0x8);  // 002B07C4 ret 0x08
loc_002B07C7:
    c.edx = R32(c.esp + 0x18u);  // 002B07C7 mov edx, [esp+0x18]
    c.ecx = R32(c.edx + c.edi * 4 + 0x8u);  // 002B07CB mov ecx, [edx+edi*4+0x08]
    c.edx = R32(c.ecx + 0x10u);  // 002B07CF mov edx, [ecx+0x10]
    c.edi = Pop(c);  // 002B07D2 pop edi
    c.esi = Pop(c);  // 002B07D3 pop esi
    c.eax = c.eax << 7u;  // 002B07D4 shl eax, 0x07
    c.ebp = Pop(c);  // 002B07D7 pop ebp
    c.eax = c.eax + c.edx;  // 002B07D8 add eax, edx
    c.ebx = Pop(c);  // 002B07DA pop ebx
    c.ecx = Pop(c);  // 002B07DB pop ecx
    return Ret(c, 0x8);  // 002B07DC ret 0x08
}

// PathNode_FindSortedIndex (002B07E0): a path node's index in the sorted list (in: ECX, EBX)
void PathNode_FindSortedIndex(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.ecx + 0x194u);  // 002B07E0 mov ecx, [ecx+0x194]
    c.edx = R32(c.ecx + 0x8u);  // 002B07E6 mov edx, [ecx+0x08]
    c.eax = 0u;  // 002B07E9 xor eax, eax
    ua = c.edx;
    Push(c, c.esi);  // 002B07ED push esi
    if (int32_t(ua) <= 0) goto loc_002B080D;  // 002B07EE jle 0x002B080D
    c.esi = R32(c.esp + 0x8u);  // 002B07F0 mov esi, [esp+0x08]
    SetLow16(c.esi, uint32_t(R16(c.esi)));  // 002B07F4 mov si, word ptr [esi]
    c.ecx = R32(c.ecx + 0x14u);  // 002B07F7 mov ecx, [ecx+0x14]
    // 002B07FA lea ebx, [ebx] (filler)
loc_002B0800:
    if ((c.esi & 0xFFFF) == uint32_t(R16(c.ecx))) goto loc_002B0810;  // 002B0803 jz 0x002B0810
    c.eax = c.eax + 1u;  // 002B0805 inc eax
    c.ecx = c.ecx + 0x2u;  // 002B0806 add ecx, 0x02
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002B0800;  // 002B080B jl 0x002B0800
loc_002B080D:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002B080D or eax, 0xFFFFFFFF
loc_002B0810:
    c.esi = Pop(c);  // 002B0810 pop esi
    return Ret(c, 0x4);  // 002B0811 ret 0x04
}

// PathNode_ResetAllRuntimeState (002B0B90): every path node's runtime state reset (in: ECX)
void PathNode_ResetAllRuntimeState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002B0B90 push ecx
    c.eax = R32(c.esp + 0x8u);  // 002B0B91 mov eax, [esp+0x08]
    c.ecx = R32(c.eax + 0x194u);  // 002B0B95 mov ecx, [eax+0x194]
    c.edx = R32(c.ecx + 0xCu);  // 002B0B9B mov edx, [ecx+0x0C]
    Push(c, c.edi);  // 002B0B9E push edi
    c.edi = 0u;  // 002B0B9F xor edi, edi
    ua = c.edx; ub = c.edi;
    W32(c.esp + 0x4u, c.edi);  // 002B0BA3 mov [esp+0x04], edi
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B0BFF;  // 002B0BA7 jle 0x002B0BFF
    Push(c, c.ebx);  // 002B0BA9 push ebx
    Push(c, c.ebp);  // 002B0BAA push ebp
    Push(c, c.esi);  // 002B0BAB push esi
    c.ebp = c.eax + 0x8u;  // 002B0BAC lea ebp, [eax+0x08]
    c.ebx = 0xFFFFFFFEu;  // 002B0BAF mov ebx, 0xFFFFFFFE
loc_002B0BB4:
    c.ecx = R32(c.ebp);  // 002B0BB4 mov ecx, [ebp]
    if (c.ecx == c.edi) goto loc_002B0BE3;  // 002B0BB9 jz 0x002B0BE3
    c.esi = R32(c.ecx + 0x4u);  // 002B0BBB mov esi, [ecx+0x04]
    c.edx = 0u;  // 002B0BBE xor edx, edx
    if (int32_t(c.esi) <= int32_t(c.edi)) goto loc_002B0BE3;  // 002B0BC2 jle 0x002B0BE3
    c.esi = 0u;  // 002B0BC4 xor esi, esi
loc_002B0BC6:
    c.eax = R32(c.ecx + 0x10u);  // 002B0BC6 mov eax, [ecx+0x10]
    c.eax = c.eax + c.esi;  // 002B0BC9 add eax, esi
    W32(c.eax + 0x8u, c.edi);  // 002B0BCB mov [eax+0x08], edi
    W32(c.eax + 0x68u, c.ebx);  // 002B0BCE mov [eax+0x68], ebx
    c.eax = R32(c.ecx + 0x4u);  // 002B0BD1 mov eax, [ecx+0x04]
    c.edx = c.edx + 1u;  // 002B0BD4 inc edx
    c.esi = c.esi + 0x80u;  // 002B0BD5 add esi, 0x80
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_002B0BC6;  // 002B0BDD jl 0x002B0BC6
    c.eax = R32(c.esp + 0x18u);  // 002B0BDF mov eax, [esp+0x18]
loc_002B0BE3:
    c.ecx = R32(c.esp + 0x10u);  // 002B0BE3 mov ecx, [esp+0x10]
    c.edx = R32(c.eax + 0x194u);  // 002B0BE7 mov edx, [eax+0x194]
    c.esi = R32(c.edx + 0xCu);  // 002B0BED mov esi, [edx+0x0C]
    c.ecx = c.ecx + 1u;  // 002B0BF0 inc ecx
    c.ebp = c.ebp + 0x4u;  // 002B0BF1 add ebp, 0x04
    ua = c.ecx; ub = c.esi;
    W32(c.esp + 0x10u, c.ecx);  // 002B0BF6 mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002B0BB4;  // 002B0BFA jl 0x002B0BB4
    c.esi = Pop(c);  // 002B0BFC pop esi
    c.ebp = Pop(c);  // 002B0BFD pop ebp
    c.ebx = Pop(c);  // 002B0BFE pop ebx
loc_002B0BFF:
    c.edi = Pop(c);  // 002B0BFF pop edi
    c.ecx = Pop(c);  // 002B0C00 pop ecx
    return Ret(c, 0x4);  // 002B0C01 ret 0x04
}

// PathNodeTree_ScanUnclaimedInDepthRange (002B9190): the unclaimed path nodes of the tree in a depth range (in: EAX)
void PathNodeTree_ScanUnclaimedInDepthRange(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 002B9190 sub esp, 0x10
    c.ecx = R32(c.esp + 0x14u);  // 002B9193 mov ecx, [esp+0x14]
    c.ecx = R32(c.ecx + 0x194u);  // 002B9197 mov ecx, [ecx+0x194]
    c.edx = R32(c.ecx + 0x8u);  // 002B919D mov edx, [ecx+0x08]
    Push(c, c.ebp);  // 002B91A0 push ebp
    Push(c, c.esi);  // 002B91A1 push esi
    c.esi = 0u;  // 002B91A2 xor esi, esi
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x8u, c.esi);  // 002B91A6 mov [esp+0x08], esi
    c.ebp = 0x7FFFFFFFu;  // 002B91AA mov ebp, 0x7FFFFFFF
    W32(c.esp + 0xCu, c.eax);  // 002B91AF mov [esp+0x0C], eax
    W32(c.esp + 0x14u, c.edx);  // 002B91B3 mov [esp+0x14], edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002B927E;  // 002B91B7 jnl 0x002B927E
    c.ecx = R32(c.ecx + 0x14u);  // 002B91BD mov ecx, [ecx+0x14]
    c.eax = c.ecx + c.eax * 2;  // 002B91C0 lea eax, [ecx+eax*2]
    Push(c, c.ebx);  // 002B91C3 push ebx
    W32(c.esp + 0x14u, c.eax);  // 002B91C4 mov [esp+0x14], eax
    Push(c, c.edi);  // 002B91C8 push edi
    // 002B91C9 lea esp, [esp] (filler)
loc_002B91D0:
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 002B91D0 mov ax, word ptr [eax]
    c.esi = R32(c.esp + 0x24u);  // 002B91D3 mov esi, [esp+0x24]
    c.ecx = 0u;  // 002B91D7 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002B91D9 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002B91DC shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002B91E0 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002B91E1 movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 002B91E4 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == 0) goto loc_002B9254;  // 002B91EA jz 0x002B9254
    c.edi = R32(c.ecx + 0x10u);  // 002B91EC mov edi, [ecx+0x10]
    c.ecx = R32(c.esp + 0x30u);  // 002B91EF mov ecx, [esp+0x30]
    c.eax = c.eax & 0x1FFu;  // 002B91F3 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002B91F8 shl eax, 0x07
    c.eax = c.eax + c.edi;  // 002B91FB add eax, edi
    c.ebx = c.eax;  // 002B91FD mov ebx, eax
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x5Cu)));  // 002B91FF mov ax, word ptr [ebx+0x5C]
    if ((c.eax & 0xFFFF) != uint32_t(R16(c.ecx + 0x5Cu))) goto loc_002B9270;  // 002B9207 jnz 0x002B9270
    c.eax = R32(0x98540Cu);  // 002B9209 mov eax, [0x0098540C]
    if (int32_t(c.eax) > int32_t(R32(c.ebx + 0x8u))) goto loc_002B9254;  // 002B9211 jnle 0x002B9254
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));  // 002B9213 movsx edi, word ptr [ebx+0x5E]
    c.esi = R32(c.esp + 0x28u);  // 002B9217 mov esi, [esp+0x28]
    if (int32_t(c.edi) < int32_t(c.esi)) {  // 002B921D jnl 0x002B9223
        c.esi = c.esi - c.edi;  // 002B921F sub esi, edi
        goto loc_002B9233;  // 002B9221 jmp 0x002B9233
    }
    c.eax = R32(c.esp + 0x2Cu);  // 002B9223 mov eax, [esp+0x2C]
    if (int32_t(c.edi) > int32_t(c.eax)) {  // 002B9229 jle 0x002B9231
        c.esi = c.edi;  // 002B922B mov esi, edi
        c.esi = c.esi - c.eax;  // 002B922D sub esi, eax
        goto loc_002B9233;  // 002B922F jmp 0x002B9233
    }
    c.esi = 0u;  // 002B9231 xor esi, esi
loc_002B9233:
    if (int32_t(c.esi) > int32_t(c.ebp)) goto loc_002B9254;  // 002B9235 jnle 0x002B9254
    Push(c, c.ebx);  // 002B9237 push ebx
    CallAt(c, 0x002B12A0, 0x002B923D);  // 002B9238 call 0x002B12A0
    c.esp = c.esp + 0x4u;  // 002B923D add esp, 0x04
    if (c.eax == 0) {  // 002B9242 jnz 0x002B9250
        ua = R32(c.esp + 0x2Cu); ub = c.edi;
        c.ebp = c.esi;  // 002B9248 mov ebp, esi
        W32(c.esp + 0x10u, c.ebx);  // 002B924A mov [esp+0x10], ebx
        if (int32_t(ua) < int32_t(ub)) goto loc_002B9270;  // 002B924E jl 0x002B9270
    }
    c.edx = R32(c.esp + 0x1Cu);  // 002B9250 mov edx, [esp+0x1C]
loc_002B9254:
    c.ecx = R32(c.esp + 0x14u);  // 002B9254 mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 002B9258 mov eax, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 002B925C inc ecx
    c.eax = c.eax + 0x2u;  // 002B925D add eax, 0x02
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x14u, c.ecx);  // 002B9262 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.eax);  // 002B9266 mov [esp+0x18], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002B91D0;  // 002B926A jl 0x002B91D0
loc_002B9270:
    c.eax = R32(c.esp + 0x10u);  // 002B9270 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 002B9274 pop edi
    c.ebx = Pop(c);  // 002B9275 pop ebx
    c.esi = Pop(c);  // 002B9276 pop esi
    c.ebp = Pop(c);  // 002B9277 pop ebp
    c.esp = c.esp + 0x10u;  // 002B9278 add esp, 0x10
    return Ret(c, 0x10);  // 002B927B ret 0x10
loc_002B927E:
    c.eax = c.esi;  // 002B927E mov eax, esi
    c.esi = Pop(c);  // 002B9280 pop esi
    c.ebp = Pop(c);  // 002B9281 pop ebp
    c.esp = c.esp + 0x10u;  // 002B9282 add esp, 0x10
    return Ret(c, 0x10);  // 002B9285 ret 0x10
}

// PathNode_IsLinkInBadPlace (002B96C0)
// the link from the node (handle at handle, block table) to the other node (handle at other) is in the bad place
// (a byte per bad place from +4 of the 0xc-byte link); eax as the game leaves it
void PathNode_IsLinkInBadPlace(X86Context& c) {
    uint32_t ua = 0;
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 002B96C0 mov ax, word ptr [eax]
    if ((c.eax & 0xFFFF) != 0) {  // 002B96C6 jz 0x002B96CE
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002B96D2;  // 002B96CC jnz 0x002B96D2
    }
    c.eax = 0u;  // 002B96CE xor eax, eax
    goto loc_002B96F8;  // 002B96D0 jmp 0x002B96F8
loc_002B96D2:
    c.ecx = 0u;  // 002B96D2 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002B96D4 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002B96D7 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002B96DB dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002B96DC movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 002B96DF mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == 0) {  // 002B96E5 jnz 0x002B96EB
        c.eax = 0u;  // 002B96E7 xor eax, eax
        goto loc_002B96F8;  // 002B96E9 jmp 0x002B96F8
    }
    c.edx = R32(c.ecx + 0x10u);  // 002B96EB mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002B96EE and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002B96F3 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 002B96F6 add eax, edx
loc_002B96F8:
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x62u)))));  // 002B96F8 movsx edx, word ptr [eax+0x62]
    Push(c, c.esi);  // 002B96FC push esi
    c.ecx = 0u;  // 002B96FD xor ecx, ecx
    ua = c.edx;
    Push(c, c.edi);  // 002B9701 push edi
    if (int32_t(ua) <= 0) goto loc_002B971D;  // 002B9702 jle 0x002B971D
    c.esi = R32(c.eax + 0x64u);  // 002B9704 mov esi, [eax+0x64]
    c.eax = R32(c.esp + 0xCu);  // 002B9707 mov eax, [esp+0x0C]
    SetLow16(c.edi, uint32_t(R16(c.eax)));  // 002B970B mov di, word ptr [eax]
    c.eax = c.esi;  // 002B970E mov eax, esi
loc_002B9710:
    if ((c.edi & 0xFFFF) == uint32_t(R16(c.eax))) goto loc_002B9724;  // 002B9713 jz 0x002B9724
    c.ecx = c.ecx + 1u;  // 002B9715 inc ecx
    c.eax = c.eax + 0xCu;  // 002B9716 add eax, 0x0C
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_002B9710;  // 002B971B jl 0x002B9710
loc_002B971D:
    c.edi = Pop(c);  // 002B971D pop edi
    SetLow8(c.eax, 0u);  // 002B971E xor al, al
    c.esi = Pop(c);  // 002B9720 pop esi
    return Ret(c, 0x8);  // 002B9721 ret 0x08
loc_002B9724:
    c.ecx = c.ecx + c.ecx * 2;  // 002B9724 lea ecx, [ecx+ecx*2]
    c.edx = c.esi + c.ecx * 4;  // 002B9727 lea edx, [esi+ecx*4]
    c.ecx = R32(c.esp + 0x10u);  // 002B972A mov ecx, [esp+0x10]
    Push(c, c.ebx);  // 002B972E push ebx
    SetLow8(c.ebx, uint32_t(R8(c.edx + c.ecx * 1 + 0x4u)));  // 002B972F mov bl, byte ptr [edx+ecx*1+0x04]
    c.eax = 0u;  // 002B9733 xor eax, eax
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 002B9737 pop ebx
    c.edi = Pop(c);  // 002B9738 pop edi
    SetLow8(c.eax, (ua != 0) ? 1u : 0u);  // 002B9739 setnz al
    c.esi = Pop(c);  // 002B973C pop esi
    return Ret(c, 0x8);  // 002B973D ret 0x08
}

// PathNode_ParseAllScriptKeys (002B99F0): every path node's script keys parsed (in: EDI)
void PathNode_ParseAllScriptKeys(X86Context& c) {
    c.eax = R32(c.edi + 0x194u);  // 002B99F0 mov eax, [edi+0x194]
    if (c.eax == 0) goto loc_002B9A29;  // 002B99F8 jz 0x002B9A29
    c.ecx = R32(c.eax + 0xCu);  // 002B99FA mov ecx, [eax+0x0C]
    Push(c, c.esi);  // 002B99FD push esi
    c.esi = 0u;  // 002B99FE xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_002B9A28;  // 002B9A02 jle 0x002B9A28
    Push(c, c.ebx);  // 002B9A04 push ebx
    c.ebx = c.edi + 0x8u;  // 002B9A05 lea ebx, [edi+0x08]
loc_002B9A08:
    if (R32(c.ebx) != 0x0u) {  // 002B9A0B jz 0x002B9A16
        c.ecx = c.esi;  // 002B9A0D mov ecx, esi
        c.eax = c.edi;  // 002B9A0F mov eax, edi
        CallAt(c, 0x002B0E80, 0x002B9A16);  // 002B9A11 call 0x002B0E80
    }
    c.eax = R32(c.edi + 0x194u);  // 002B9A16 mov eax, [edi+0x194]
    c.ecx = R32(c.eax + 0xCu);  // 002B9A1C mov ecx, [eax+0x0C]
    c.esi = c.esi + 1u;  // 002B9A1F inc esi
    c.ebx = c.ebx + 0x4u;  // 002B9A20 add ebx, 0x04
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_002B9A08;  // 002B9A25 jl 0x002B9A08
    c.ebx = Pop(c);  // 002B9A27 pop ebx
loc_002B9A28:
    c.esi = Pop(c);  // 002B9A28 pop esi
loc_002B9A29:
    return Ret(c);  // 002B9A29 ret
}

// PathNode_HandleIsValid (00014480)
// the handle (a word at ptr) names a path node
void PathNode_HandleIsValid(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00014480 push ecx
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 00014481 mov ax, word ptr [eax]
    if ((c.eax & 0xFFFF) == 0) goto loc_000144C3;  // 00014487 jz 0x000144C3
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_000144C3;  // 0001448D jz 0x000144C3
    c.edx = R32(0x95F4F4u);  // 0001448F mov edx, [0x0095F4F4]
    c.ecx = 0u;  // 00014495 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 00014497 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 0001449A shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 0001449E dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 0001449F movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 000144A2 mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == 0) goto loc_000144C3;  // 000144A8 jz 0x000144C3
    c.edx = R32(c.ecx + 0x10u);  // 000144AA mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 000144AD and eax, 0x1FF
    c.eax = c.eax << 7u;  // 000144B2 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 000144B5 add eax, edx
    ua = c.eax;
    W32(c.esp, c.eax);  // 000144B7 mov [esp], eax
    if (ua == 0) goto loc_000144C3;  // 000144BA jz 0x000144C3
    c.eax = 0x1u;  // 000144BC mov eax, 0x01
    c.ecx = Pop(c);  // 000144C1 pop ecx
    return Ret(c);  // 000144C2 ret
loc_000144C3:
    c.eax = 0u;  // 000144C3 xor eax, eax
    c.ecx = Pop(c);  // 000144C5 pop ecx
    return Ret(c);  // 000144C6 ret
}

// PathNode_FromHandleInTable (000145D0)
// the path node of a 16-bit handle (block in the high 7 bits, from 1; node in the low 9) in a block table, 0 for
// none (0 or 0xffff) or a missing block
void PathNode_FromHandleInTable(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 000145D0 mov ax, word ptr [eax]
    if ((c.eax & 0xFFFF) == 0) goto loc_000145F3;  // 000145D6 jz 0x000145F3
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_000145F3;  // 000145DC jz 0x000145F3
    c.ecx = 0u;  // 000145DE xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 000145E0 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 000145E3 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 000145E7 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 000145E8 movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 000145EB mov ecx, [edx+ecx*4+0x08]
    if (c.ecx != 0) goto loc_000145F6;  // 000145F1 jnz 0x000145F6
loc_000145F3:
    c.eax = 0u;  // 000145F3 xor eax, eax
    return Ret(c);  // 000145F5 ret
loc_000145F6:
    c.edx = R32(c.ecx + 0x10u);  // 000145F6 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 000145F9 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 000145FE shl eax, 0x07
    c.eax = c.eax + c.edx;  // 00014601 add eax, edx
    return Ret(c);  // 00014603 ret
}

// EntBits_IterNext (00014BD0)
// the next set bit of an entity bit set iterator {bits, word left, word index (to 0x29, -1 when done), result}: the
// bit's number in +0xc and eax (-1 at the end)
void EntBits_IterNext(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edx + 0x8u);  // 00014BD0 mov eax, [edx+0x08]
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 00014BD3 or ecx, 0xFFFFFFFF
    c.esp = c.esp - 0x8u;  // 00014BD6 sub esp, 0x08
    if (c.eax == c.ecx) goto loc_00014C41;  // 00014BDB jz 0x00014C41
    c.eax = R32(c.edx + 0x4u);  // 00014BDD mov eax, [edx+0x04]
    ua = c.eax;
    Push(c, c.esi);  // 00014BE2 push esi
    if (ua != 0) goto loc_00014BFD;  // 00014BE3 jnz 0x00014BFD
loc_00014BE5:
    c.eax = R32(c.edx + 0x8u);  // 00014BE5 mov eax, [edx+0x08]
    if (int32_t(c.eax) >= int32_t(0x29u)) goto loc_00014BFD;  // 00014BEB jnl 0x00014BFD
    c.esi = R32(c.edx);  // 00014BED mov esi, [edx]
    c.eax = c.eax + 1u;  // 00014BEF inc eax
    W32(c.edx + 0x8u, c.eax);  // 00014BF0 mov [edx+0x08], eax
    c.eax = R32(c.esi + c.eax * 4);  // 00014BF3 mov eax, [esi+eax*4]
    ua = c.eax;
    W32(c.edx + 0x4u, c.eax);  // 00014BF8 mov [edx+0x04], eax
    if (ua == 0) goto loc_00014BE5;  // 00014BFB jz 0x00014BE5
loc_00014BFD:
    c.eax = R32(c.edx + 0x4u);  // 00014BFD mov eax, [edx+0x04]
    if (c.eax != 0) {  // 00014C02 jz 0x00014C3A
        Push(c, c.ebx);  // 00014C04 push ebx
        W32(c.esp + 0x8u, c.eax);  // 00014C05 mov [esp+0x08], eax
        c.eax = R32(c.esp + 0x8u);  // 00014C09 mov eax, [esp+0x08]
        { uint32_t s = (uint32_t)c.eax; if (s) { c.ebx = (uint32_t)(__builtin_ctz(s)); } }  // 00014C0D bsf ebx, eax
        W32(c.esp + 0xCu, c.ebx);  // 00014C10 mov [esp+0x0C], ebx
        c.ecx = R32(c.esp + 0xCu);  // 00014C14 mov ecx, [esp+0x0C]
        c.esi = R32(c.edx + 0x4u);  // 00014C18 mov esi, [edx+0x04]
        c.eax = 0x1u;  // 00014C1B mov eax, 0x01
        c.eax = c.eax << (c.ecx & 31);  // 00014C20 shl eax, cl
        c.ebx = Pop(c);  // 00014C22 pop ebx
        c.eax = ~c.eax;  // 00014C23 not eax
        c.esi = c.esi & c.eax;  // 00014C25 and esi, eax
        c.eax = R32(c.edx + 0x8u);  // 00014C27 mov eax, [edx+0x08]
        c.eax = c.eax << 5u;  // 00014C2A shl eax, 0x05
        c.eax = c.eax + c.ecx;  // 00014C2D add eax, ecx
        W32(c.edx + 0x4u, c.esi);  // 00014C2F mov [edx+0x04], esi
        W32(c.edx + 0xCu, c.eax);  // 00014C32 mov [edx+0x0C], eax
        c.esi = Pop(c);  // 00014C35 pop esi
        c.esp = c.esp + 0x8u;  // 00014C36 add esp, 0x08
        return Ret(c);  // 00014C39 ret
    }
    W32(c.edx + 0xCu, c.ecx);  // 00014C3A mov [edx+0x0C], ecx
    W32(c.edx + 0x8u, c.ecx);  // 00014C3D mov [edx+0x08], ecx
    c.esi = Pop(c);  // 00014C40 pop esi
loc_00014C41:
    c.esp = c.esp + 0x8u;  // 00014C41 add esp, 0x08
    return Ret(c);  // 00014C44 ret
}

// Actor_RecordSentientPosition_ReadOwnZ (002000D2): a run-on part of Actor_RecordSentientPosition: the actor's own z
// (+0x148) read into ecx (in: ESI)
void Actor_RecordSentientPosition_ReadOwnZ(X86Context& c) {
    c.edx = R32(c.esi);  // 002000D2 mov edx, [esi]
    c.ecx = R32(c.edx + 0x148u);  // 002000D4 mov ecx, [edx+0x148]
    return Jump(c, 0x002000DA);  // 002000D4 runs on into 002000DA
}

// Actor_RecordSentientPosition_StoreOwnZ (002000DA): the last run-on part of Actor_RecordSentientPosition: the
// actor's own z stored at +0x48, and the return (in: EAX, ECX)
void Actor_RecordSentientPosition_StoreOwnZ(X86Context& c) {
    W32(c.eax + 0x48u, c.ecx);  // 002000DA mov [eax+0x48], ecx
    return Ret(c);  // 002000DD ret
}

// Actor_PopState (002000E0)
// queues a pop transition (3), merges, drops the top state (+0xbc)
void Actor_PopState(X86Context& c) {
    c.ecx = R32(c.eax + 0xA0u);  // 002000E0 mov ecx, [eax+0xA0]
    W32(c.eax + c.ecx * 8 + 0x38u, 0x3u);  // 002000E6 mov dword ptr [eax+ecx*8+0x38], 0x03
    c.edx = R32(c.eax + 0xA0u);  // 002000EE mov edx, [eax+0xA0]
    W32(c.eax + c.edx * 8 + 0x3Cu, 0x0u);  // 002000F4 mov dword ptr [eax+edx*8+0x3C], 0x00
    W32(c.eax + 0xA0u, R32(c.eax + 0xA0u) + 1u);  // 002000FC inc [eax+0xA0]
    CallAt(c, 0x001FD860, 0x00200107);  // 00200102 call 0x001FD860
    W32(c.eax + 0xBCu, R32(c.eax + 0xBCu) - 1u);  // 00200107 dec [eax+0xBC]
    return Ret(c);  // 0020010D ret
}

// Actor_SetState (00200110)
// queues a set transition (1, state), merges, and puts the state in the top slot of the stack (+0xa4, top +0xbc)
void Actor_SetState(X86Context& c) {
    c.ecx = R32(c.eax + 0xA0u);  // 00200110 mov ecx, [eax+0xA0]
    W32(c.eax + c.ecx * 8 + 0x38u, 0x1u);  // 00200116 mov dword ptr [eax+ecx*8+0x38], 0x01
    c.edx = R32(c.eax + 0xA0u);  // 0020011E mov edx, [eax+0xA0]
    W32(c.eax + c.edx * 8 + 0x3Cu, c.esi);  // 00200124 mov [eax+edx*8+0x3C], esi
    W32(c.eax + 0xA0u, R32(c.eax + 0xA0u) + 1u);  // 00200128 inc [eax+0xA0]
    CallAt(c, 0x001FD860, 0x00200133);  // 0020012E call 0x001FD860
    c.ecx = R32(c.eax + 0xBCu);  // 00200133 mov ecx, [eax+0xBC]
    W32(c.eax + c.ecx * 4 + 0xA4u, c.esi);  // 00200139 mov [eax+ecx*4+0xA4], esi
    return Ret(c);  // 00200140 ret
}

// Actor_PopBlockingStates (00200150)
// pops every state from the first (above the bottom) that the state's row of 0x00830ea8 lists as blocking it
void Actor_PopBlockingStates(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0xBCu);  // 00200150 mov edx, [eax+0xBC]
    Push(c, c.ebx);  // 00200156 push ebx
    c.ebx = 0x1u;  // 00200157 mov ebx, 0x01
    if (int32_t(c.edx) < int32_t(c.ebx)) goto loc_002001E9;  // 0020015E jl 0x002001E9
    Push(c, c.ebp);  // 00200164 push ebp
    Push(c, c.edi);  // 00200165 push edi
    c.ecx = c.ecx + c.ecx * 4 - 0x28u;  // 00200166 lea ecx, [ecx+ecx*4-0x28]
    c.ebp = c.ecx * 4 + 0x830EA8u;  // 0020016A lea ebp, [ecx*4+0x830EA8]
    c.edi = c.eax + 0xA8u;  // 00200171 lea edi, [eax+0xA8]
    Push(c, c.esi);  // 00200177 push esi
loc_00200178:
    c.esi = R32(c.edi);  // 00200178 mov esi, [edi]
    c.ecx = 0u;  // 0020017A xor ecx, ecx
    c.edx = c.ebp;  // 0020017C mov edx, ebp
    // 0020017E mov edi, edi (filler)
loc_00200180:
    if (c.esi != R32(c.edx)) {  // 00200182 jz 0x002001A0
        c.ecx = c.ecx + 1u;  // 00200184 inc ecx
        c.edx = c.edx + 0x4u;  // 00200185 add edx, 0x04
        if (int32_t(c.ecx) < int32_t(0x5u)) goto loc_00200180;  // 0020018B jl 0x00200180
        c.ecx = R32(c.eax + 0xBCu);  // 0020018D mov ecx, [eax+0xBC]
        c.ebx = c.ebx + 1u;  // 00200193 inc ebx
        c.edi = c.edi + 0x4u;  // 00200194 add edi, 0x04
        if (int32_t(c.ebx) <= int32_t(c.ecx)) goto loc_00200178;  // 00200199 jle 0x00200178
        c.esi = Pop(c);  // 0020019B pop esi
        c.edi = Pop(c);  // 0020019C pop edi
        c.ebp = Pop(c);  // 0020019D pop ebp
        c.ebx = Pop(c);  // 0020019E pop ebx
        return Ret(c);  // 0020019F ret
    }
    c.esi = 0x3u;  // 002001A0 mov esi, 0x03
    goto loc_002001B0;  // 002001A5 jmp 0x002001B0
loc_002001B0:
    c.ecx = R32(c.eax + 0xA0u);  // 002001B0 mov ecx, [eax+0xA0]
    W32(c.eax + c.ecx * 8 + 0x38u, c.esi);  // 002001B6 mov [eax+ecx*8+0x38], esi
    c.edx = R32(c.eax + 0xA0u);  // 002001BA mov edx, [eax+0xA0]
    W32(c.eax + c.edx * 8 + 0x3Cu, 0x0u);  // 002001C0 mov dword ptr [eax+edx*8+0x3C], 0x00
    W32(c.eax + 0xA0u, R32(c.eax + 0xA0u) + 1u);  // 002001C8 inc [eax+0xA0]
    CallAt(c, 0x001FD860, 0x002001D3);  // 002001CE call 0x001FD860
    c.edx = R32(c.eax + 0xBCu);  // 002001D3 mov edx, [eax+0xBC]
    c.edx = c.edx - 1u;  // 002001D9 dec edx
    c.ecx = c.edx;  // 002001DA mov ecx, edx
    ua = c.ebx; ub = c.ecx;
    W32(c.eax + 0xBCu, c.edx);  // 002001DE mov [eax+0xBC], edx
    if (int32_t(ua) <= int32_t(ub)) goto loc_002001B0;  // 002001E4 jle 0x002001B0
    c.esi = Pop(c);  // 002001E6 pop esi
    c.edi = Pop(c);  // 002001E7 pop edi
    c.ebp = Pop(c);  // 002001E8 pop ebp
loc_002001E9:
    c.ebx = Pop(c);  // 002001E9 pop ebx
    return Ret(c);  // 002001EA ret
}

// Actor_ApplyStateTransitions (002001F0)
// runs the queued state transitions (+0xa0, {kind, state} from +0x38): 1 sets (Finish of the top, then
// Actor_StartState), 2 pushes (Suspend, a new top, Actor_StartState), 3 pops (Finish, the slot below Resumes, and
// when that names a state, its Finish and Actor_StartState of it); then the queue emptied and the stack (+0xa4,
// top +0xbc) made the slots' copy; eax as the game leaves it
void Actor_ApplyStateTransitions(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002001F0 push ebp
    Push(c, c.esi);  // 002001F1 push esi
    c.esi = c.eax;  // 002001F2 mov esi, eax
    c.eax = R32(c.esi + 0xA0u);  // 002001F4 mov eax, [esi+0xA0]
    c.ebp = 0u;  // 002001FA xor ebp, ebp
    if (int32_t(c.eax) <= 0) goto loc_002002BD;  // 002001FE jle 0x002002BD
    Push(c, c.ebx);  // 00200204 push ebx
    Push(c, c.edi);  // 00200205 push edi
    c.ebx = c.esi + 0x3Cu;  // 00200206 lea ebx, [esi+0x3C]
    // 00200209 lea esp, [esp] (filler)
loc_00200210:
    c.eax = R32(c.ebx - 0x4u);  // 00200210 mov eax, [ebx-0x04]
    c.eax = c.eax - 1u;  // 00200213 dec eax
    if (c.eax != 0) {  // 00200214 jz 0x0020028C
        c.eax = c.eax - 1u;  // 00200216 dec eax
        if (c.eax != 0) {  // 00200217 jz 0x00200272
            c.eax = c.eax - 1u;  // 00200219 dec eax
            if (c.eax != 0) goto loc_002002A9;  // 0020021A jnz 0x002002A9
            c.eax = R32(c.esi + 0x20u);  // 00200220 mov eax, [esi+0x20]
            c.ecx = R32(c.esi + c.eax * 4 + 0x8u);  // 00200223 mov ecx, [esi+eax*4+0x08]
            c.edx = R32(c.esi + c.eax * 4 + 0x4u);  // 00200227 mov edx, [esi+eax*4+0x04]
            c.edi = c.ecx + c.ecx * 8;  // 0020022B lea edi, [ecx+ecx*8]
            c.ecx = c.esi;  // 0020022E mov ecx, esi
            CallAt(c, R32(c.edi * 4 + 0x830C2Cu), 0x00200237);  // 00200230 call [edi*4+0x830C2C]
            c.ecx = R32(c.esi + 0x20u);  // 00200237 mov ecx, [esi+0x20]
            c.ecx = c.ecx - 1u;  // 0020023A dec ecx
            c.eax = c.ecx;  // 0020023B mov eax, ecx
            W32(c.esi + 0x20u, c.ecx);  // 0020023D mov [esi+0x20], ecx
            c.edx = R32(c.esi + c.eax * 4 + 0xCu);  // 00200240 mov edx, [esi+eax*4+0x0C]
            c.eax = R32(c.esi + c.eax * 4 + 0x8u);  // 00200244 mov eax, [esi+eax*4+0x08]
            c.eax = c.eax + c.eax * 8;  // 00200248 lea eax, [eax+eax*8]
            c.ecx = c.esi;  // 0020024B mov ecx, esi
            CallAt(c, R32(c.eax * 4 + 0x830C34u), 0x00200254);  // 0020024D call [eax*4+0x830C34]
            c.edi = c.eax;  // 00200254 mov edi, eax
            if (c.edi == 0) goto loc_002002A9;  // 00200258 jz 0x002002A9
            c.ecx = R32(c.esi + 0x20u);  // 0020025A mov ecx, [esi+0x20]
            c.eax = R32(c.esi + c.ecx * 4 + 0x8u);  // 0020025D mov eax, [esi+ecx*4+0x08]
            c.eax = c.eax + c.eax * 8;  // 00200261 lea eax, [eax+eax*8]
            c.edx = c.edi;  // 00200264 mov edx, edi
            c.ecx = c.esi;  // 00200266 mov ecx, esi
            CallAt(c, R32(c.eax * 4 + 0x830C2Cu), 0x0020026F);  // 00200268 call [eax*4+0x830C2C]
            Push(c, c.edi);  // 0020026F push edi
            goto loc_002002A4;  // 00200270 jmp 0x002002A4
        }
        c.ecx = R32(c.esi + 0x20u);  // 00200272 mov ecx, [esi+0x20]
        c.eax = R32(c.esi + c.ecx * 4 + 0x8u);  // 00200275 mov eax, [esi+ecx*4+0x08]
        c.edx = R32(c.ebx);  // 00200279 mov edx, [ebx]
        c.eax = c.eax + c.eax * 8;  // 0020027B lea eax, [eax+eax*8]
        c.ecx = c.esi;  // 0020027E mov ecx, esi
        CallAt(c, R32(c.eax * 4 + 0x830C30u), 0x00200287);  // 00200280 call [eax*4+0x830C30]
        W32(c.esi + 0x20u, R32(c.esi + 0x20u) + 1u);  // 00200287 inc [esi+0x20]
        goto loc_002002A1;  // 0020028A jmp 0x002002A1
    }
    c.edx = R32(c.esi + 0x20u);  // 0020028C mov edx, [esi+0x20]
    c.eax = R32(c.esi + c.edx * 4 + 0x8u);  // 0020028F mov eax, [esi+edx*4+0x08]
    c.edx = R32(c.ebx);  // 00200293 mov edx, [ebx]
    c.eax = c.eax + c.eax * 8;  // 00200295 lea eax, [eax+eax*8]
    c.ecx = c.esi;  // 00200298 mov ecx, esi
    CallAt(c, R32(c.eax * 4 + 0x830C2Cu), 0x002002A1);  // 0020029A call [eax*4+0x830C2C]
loc_002002A1:
    c.ecx = R32(c.ebx);  // 002002A1 mov ecx, [ebx]
    Push(c, c.ecx);  // 002002A3 push ecx
loc_002002A4:
    CallAt(c, 0x001FC020, 0x002002A9);  // 002002A4 call 0x001FC020
loc_002002A9:
    c.eax = R32(c.esi + 0xA0u);  // 002002A9 mov eax, [esi+0xA0]
    c.ebp = c.ebp + 1u;  // 002002AF inc ebp
    c.ebx = c.ebx + 0x8u;  // 002002B0 add ebx, 0x08
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_00200210;  // 002002B5 jl 0x00200210
    c.edi = Pop(c);  // 002002BB pop edi
    c.ebx = Pop(c);  // 002002BC pop ebx
loc_002002BD:
    c.eax = R32(c.esi + 0x20u);  // 002002BD mov eax, [esi+0x20]
    c.ecx = 0u;  // 002002C0 xor ecx, ecx
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0xA0u, c.ecx);  // 002002C4 mov [esi+0xA0], ecx
    W32(c.esi + 0xBCu, c.eax);  // 002002CA mov [esi+0xBC], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002002F3;  // 002002D0 jl 0x002002F3
    c.eax = c.esi + 0xA4u;  // 002002D2 lea eax, [esi+0xA4]
    goto loc_002002E0;  // 002002D8 jmp 0x002002E0
loc_002002E0:
    c.edx = R32(c.eax - 0x9Cu);  // 002002E0 mov edx, [eax-0x9C]
    W32(c.eax, c.edx);  // 002002E6 mov [eax], edx
    c.edx = R32(c.esi + 0x20u);  // 002002E8 mov edx, [esi+0x20]
    c.ecx = c.ecx + 1u;  // 002002EB inc ecx
    c.eax = c.eax + 0x4u;  // 002002EC add eax, 0x04
    if (int32_t(c.ecx) <= int32_t(c.edx)) goto loc_002002E0;  // 002002F1 jle 0x002002E0
loc_002002F3:
    c.esi = Pop(c);  // 002002F3 pop esi
    c.ebp = Pop(c);  // 002002F4 pop ebp
    return Ret(c);  // 002002F5 ret
}

// Actor_Alloc (00200360)
// a new actor (0x1400 bytes) from the spawner's pool (0x0028c0f0 on the spawner 0x0095f638 +0x38 of index, 0..98)
// or Z_Malloc (0x00042c50), cleared, put in the first free actor slot (its index +0x1382, else -1), +0x1360 = level
// time, Actor_InitDefaults; 0 when none
void Actor_Alloc(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0020038E;  // 00200363 jz 0x0020038E
    if (int32_t(c.eax) < 0) goto loc_0020037A;  // 00200367 jl 0x0020037A
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_0020037A;  // 0020036C jnl 0x0020037A
    c.ecx = R32(0x95F638u);  // 0020036E mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 00200374 mov eax, [ecx+eax*4+0x38]
    goto loc_0020037C;  // 00200378 jmp 0x0020037C
loc_0020037A:
    c.eax = 0u;  // 0020037A xor eax, eax
loc_0020037C:
    Push(c, 0x1400u);  // 0020037C push 0x1400
    Push(c, 0x10u);  // 00200381 push 0x10
    c.ecx = c.eax;  // 00200383 mov ecx, eax
    CallAt(c, 0x0028C0F0, 0x0020038A);  // 00200385 call 0x0028C0F0
    if (c.eax != 0) goto loc_0020039D;  // 0020038C jnz 0x0020039D
loc_0020038E:
    Push(c, 0x1400u);  // 0020038E push 0x1400
    Push(c, 0x10u);  // 00200393 push 0x10
    CallAt(c, 0x00042C50, 0x0020039A);  // 00200395 call 0x00042C50
    c.esp = c.esp + 0x8u;  // 0020039A add esp, 0x08
loc_0020039D:
    c.edx = c.eax;  // 0020039D mov edx, eax
    c.eax = 0u;  // 0020039F xor eax, eax
    if (c.edx == 0) goto loc_002003F3;  // 002003A3 jz 0x002003F3
    Push(c, c.edi);  // 002003A5 push edi
    c.ecx = 0x500u;  // 002003A6 mov ecx, 0x500
    c.edi = c.edx;  // 002003AB mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 002003AD rep stosd
    W16(c.edx + 0x1382u, uint16_t(0xFFFFu));  // 002003AF mov word ptr [edx+0x1382], 0xFFFF
    c.edi = Pop(c);  // 002003B8 pop edi
    // 002003B9 lea esp, [esp] (filler)
loc_002003C0:
    c.ecx = R32(c.eax * 4 + 0x985384u);  // 002003C0 mov ecx, [eax*4+0x985384]
    if (c.ecx != 0) {  // 002003C9 jz 0x002003D3
        c.eax = c.eax + 1u;  // 002003CB inc eax
        if (int32_t(c.eax) < int32_t(0x20u)) goto loc_002003C0;  // 002003CF jl 0x002003C0
        goto loc_002003E1;  // 002003D1 jmp 0x002003E1
    }
    W32(c.eax * 4 + 0x985384u, c.edx);  // 002003D3 mov [eax*4+0x985384], edx
    W16(c.edx + 0x1382u, uint16_t((c.eax & 0xFFFF)));  // 002003DA mov word ptr [edx+0x1382], ax
loc_002003E1:
    c.eax = R32(0x98540Cu);  // 002003E1 mov eax, [0x0098540C]
    W32(c.edx + 0x1360u, c.eax);  // 002003E6 mov [edx+0x1360], eax
    c.eax = c.edx;  // 002003EC mov eax, edx
    CallAt(c, 0x001FD990, 0x002003F3);  // 002003EE call 0x001FD990
loc_002003F3:
    return Ret(c);  // 002003F3 ret
}

// Sentient_SetClaimedNode (00200960)
// the sentient's claimed node (+0x48) becomes the handle (its low word): the old node is unclaimed (0x002ba1c0),
// the new one claimed (0x002ba360); eax as the game leaves it
void Sentient_SetClaimedNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00200960 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00200961 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 00200965 push esi
    Push(c, c.edi);  // 00200966 push edi
    SetLow16(c.edi, uint32_t(R16(c.esp + 0x14u)));  // 00200967 mov di, word ptr [esp+0x14]
    ua = (c.edi & 0xFFFF); ub = uint32_t(R16(c.ebx + 0x48u));
    c.esi = c.ebx + 0x48u;  // 00200970 lea esi, [ebx+0x48]
    if (ua == ub) goto loc_002009AC;  // 00200973 jz 0x002009AC
    c.eax = c.esi;  // 00200975 mov eax, esi
    CallAt(c, 0x00014480, 0x0020097C);  // 00200977 call 0x00014480
    if ((c.eax & 0xFF) != 0) {  // 0020097E jz 0x0020098E
        c.eax = c.esi;  // 00200980 mov eax, esi
        CallAt(c, 0x002BA010, 0x00200987);  // 00200982 call 0x002BA010
        c.edx = c.eax;  // 00200987 mov edx, eax
        CallAt(c, 0x002BA1C0, 0x0020098E);  // 00200989 call 0x002BA1C0
    }
    c.eax = c.esi;  // 0020098E mov eax, esi
    W16(c.esi, uint16_t((c.edi & 0xFFFF)));  // 00200990 mov word ptr [esi], di
    CallAt(c, 0x00014480, 0x00200998);  // 00200993 call 0x00014480
    if ((c.eax & 0xFF) == 0) goto loc_002009AC;  // 0020099A jz 0x002009AC
    c.eax = c.esi;  // 0020099C mov eax, esi
    CallAt(c, 0x002BA010, 0x002009A3);  // 0020099E call 0x002BA010
    c.ecx = c.eax;  // 002009A3 mov ecx, eax
    c.eax = c.ebx;  // 002009A5 mov eax, ebx
    CallAt(c, 0x002BA360, 0x002009AC);  // 002009A7 call 0x002BA360
loc_002009AC:
    c.edi = Pop(c);  // 002009AC pop edi
    c.esi = Pop(c);  // 002009AD pop esi
    c.ebx = Pop(c);  // 002009AE pop ebx
    return Ret(c, 0x8);  // 002009AF ret 0x08
}

// Sentient_ClaimGoalNode (002009C0)
// the sentient claims its goal node (+0x50) when it differs from the claimed one and is available; eax as the game
// leaves it
void Sentient_ClaimGoalNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x48u)));  // 002009C0 mov ax, word ptr [edi+0x48]
    ua = (c.eax & 0xFFFF); ub = uint32_t(R16(c.edi + 0x50u));
    Push(c, c.esi);  // 002009C8 push esi
    c.esi = c.edi + 0x50u;  // 002009C9 lea esi, [edi+0x50]
    if (ua == ub) goto loc_002009FD;  // 002009CC jz 0x002009FD
    c.eax = c.esi;  // 002009CE mov eax, esi
    CallAt(c, 0x00014480, 0x002009D5);  // 002009D0 call 0x00014480
    if ((c.eax & 0xFF) == 0) goto loc_002009FD;  // 002009D7 jz 0x002009FD
    Push(c, c.ebx);  // 002009D9 push ebx
    Push(c, c.edi);  // 002009DA push edi
    c.eax = c.esi;  // 002009DB mov eax, esi
    CallAt(c, 0x002BA010, 0x002009E2);  // 002009DD call 0x002BA010
    c.ebx = c.eax;  // 002009E2 mov ebx, eax
    CallAt(c, 0x002B1240, 0x002009E9);  // 002009E4 call 0x002B1240
    c.esp = c.esp + 0x4u;  // 002009E9 add esp, 0x04
    ua = c.eax;
    c.ebx = Pop(c);  // 002009EE pop ebx
    if (ua == 0) goto loc_002009FD;  // 002009EF jz 0x002009FD
    c.ecx = 0u;  // 002009F1 xor ecx, ecx
    SetLow16(c.ecx, uint32_t(R16(c.esi)));  // 002009F3 mov cx, word ptr [esi]
    Push(c, c.ecx);  // 002009F6 push ecx
    Push(c, c.edi);  // 002009F7 push edi
    CallAt(c, 0x00200960, 0x002009FD);  // 002009F8 call 0x00200960
loc_002009FD:
    c.esi = Pop(c);  // 002009FD pop esi
    return Ret(c);  // 002009FE ret
}

// Sentient_SetGoalNode (00200A00)
// the sentient's goal node (+0x50) becomes the handle (its low word): a goal that was the claimed node is released
// first (unless the actor is in cover, 1, or state 6); the new node's radius (+0x54, at least 0x0083100c, unless 0)
// and its square go to the entity's sentient (+0x18, +0x1c); eax as the game leaves it
void Sentient_SetGoalNode(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.esi);  // 00200A00 push esi
    c.esi = R32(c.esp + 0x8u);  // 00200A01 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00200A05 push edi
    SetLow16(c.edi, uint32_t(R16(c.ebx + 0x50u)));  // 00200A06 mov di, word ptr [ebx+0x50]
    if ((c.esi & 0xFFFF) == (c.edi & 0xFFFF)) goto loc_00200A57;  // 00200A0D jz 0x00200A57
    Push(c, c.ebp);  // 00200A0F push ebp
    c.ebp = c.ebx + 0x48u;  // 00200A10 lea ebp, [ebx+0x48]
    c.eax = c.ebp;  // 00200A13 mov eax, ebp
    CallAt(c, 0x00014480, 0x00200A1A);  // 00200A15 call 0x00014480
    if ((c.eax & 0xFF) == 0) goto loc_00200A52;  // 00200A1C jz 0x00200A52
    if ((c.edi & 0xFFFF) != uint32_t(R16(c.ebp))) goto loc_00200A52;  // 00200A22 jnz 0x00200A52
    c.eax = R32(c.ebx);  // 00200A24 mov eax, [ebx]
    c.eax = R32(c.eax + 0x240u);  // 00200A26 mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00200A52;  // 00200A2E jz 0x00200A52
    c.eax = R32(c.eax + 0xA4u);  // 00200A30 mov eax, [eax+0xA4]
    if (c.eax == 0x1u) goto loc_00200A52;  // 00200A39 jz 0x00200A52
    if (c.eax == 0x6u) goto loc_00200A52;  // 00200A3E jz 0x00200A52
    W16(c.esp + 0x10u, uint16_t(0x0u));  // 00200A40 mov word ptr [esp+0x10], 0x00
    c.ecx = R32(c.esp + 0x10u);  // 00200A47 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00200A4B push ecx
    Push(c, c.ebx);  // 00200A4C push ebx
    CallAt(c, 0x00200960, 0x00200A52);  // 00200A4D call 0x00200960
loc_00200A52:
    W16(c.ebx + 0x50u, uint16_t((c.esi & 0xFFFF)));  // 00200A52 mov word ptr [ebx+0x50], si
    c.ebp = Pop(c);  // 00200A56 pop ebp
loc_00200A57:
    if ((c.esi & 0xFFFF) == 0) goto loc_00200AC9;  // 00200A5A jz 0x00200AC9
    if ((c.esi & 0xFFFF) == 0xFFFFu) goto loc_00200AC9;  // 00200A61 jz 0x00200AC9
    c.ecx = R32(0x95F4F4u);  // 00200A63 mov ecx, [0x0095F4F4]
    c.edx = 0u;  // 00200A69 xor edx, edx
    SetLow16(c.edx, (c.esi & 0xFFFF));  // 00200A6B mov dx, si
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);  // 00200A6E shr dx, 0x09
    c.edx = c.edx - 1u;  // 00200A72 dec edx
    c.eax = (c.edx & 0xFFFF);  // 00200A73 movzx eax, dx
    c.eax = R32(c.ecx + c.eax * 4 + 0x8u);  // 00200A76 mov eax, [ecx+eax*4+0x08]
    if (c.eax == 0) goto loc_00200AC9;  // 00200A7C jz 0x00200AC9
    c.ecx = R32(c.eax + 0x10u);  // 00200A7E mov ecx, [eax+0x10]
    c.esi = c.esi & 0x1FFu;  // 00200A81 and esi, 0x1FF
    c.esi = c.esi << 7u;  // 00200A87 shl esi, 0x07
    c.esi = c.esi + c.ecx;  // 00200A8A add esi, ecx
    if (c.esi == 0) goto loc_00200AC9;  // 00200A8C jz 0x00200AC9
    LoadSS(c, 0, R32(c.esi + 0x54u));  // 00200A8E movss xmm0, dword ptr [esi+0x54]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00200A9A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00200AC9;  // 00200A9E jnp 0x00200AC9
    c.edx = R32(c.ebx);  // 00200AA0 mov edx, [ebx]
    LoadSS(c, 1, R32(0x83100Cu));  // 00200AA2 movss xmm1, dword ptr [0x0083100C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.eax = R32(c.edx + 0x244u);  // 00200AAD mov eax, [edx+0x244]
    if (fa > fb) {  // 00200AB3 jbe 0x00200AB8
        c.xmm[0] = c.xmm[1];  // 00200AB5 movaps xmm0, xmm1
    }
    c.xmm[1] = c.xmm[0];  // 00200AB8 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00200ABB mulss xmm1, xmm0
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 00200ABF movss [eax+0x18], xmm0
    W32(c.eax + 0x1Cu, c.xmm[1].u[0]);  // 00200AC4 movss [eax+0x1C], xmm1
loc_00200AC9:
    c.edi = Pop(c);  // 00200AC9 pop edi
    c.esi = Pop(c);  // 00200ACA pop esi
    return Ret(c, 0x4);  // 00200ACB ret 0x04
}

// Sentient_UpdateNearestNode (00200AD0)
// the sentient's nearest path node (+0x4a), found again once a frame (+0x4c the time) from its entity's origin: the
// node tree's search (0x2b0820) from the old node, the origin in the game's frame; with 0x986014 set the node is
// cleared. eax as the game leaves it
void Sentient_UpdateNearestNode(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x986014u)));  // 00200AD0 mov al, byte ptr [0x00986014]
    c.esp = c.esp - 0xCu;  // 00200AD5 sub esp, 0x0C
    if ((c.eax & 0xFF) != 0) {  // 00200ADA jz 0x00200AE6
        W16(c.ecx + 0x4Au, uint16_t(0x0u));  // 00200ADC mov word ptr [ecx+0x4A], 0x00
        c.esp = c.esp + 0xCu;  // 00200AE2 add esp, 0x0C
        return Ret(c);  // 00200AE5 ret
    }
    c.eax = R32(0x98540Cu);  // 00200AE6 mov eax, [0x0098540C]
    if (R32(c.ecx + 0x4Cu) != c.eax) {  // 00200AEE jz 0x00200B48
        W32(c.ecx + 0x4Cu, c.eax);  // 00200AF0 mov [ecx+0x4C], eax
        c.eax = R32(c.ecx);  // 00200AF3 mov eax, [ecx]
        LoadSS(c, 0, R32(c.eax + 0x140u));  // 00200AF5 movss xmm0, dword ptr [eax+0x140]
        Push(c, c.ebx);  // 00200AFD push ebx
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00200AFE movss [esp+0x04], xmm0
        LoadSS(c, 0, R32(c.eax + 0x144u));  // 00200B04 movss xmm0, dword ptr [eax+0x144]
        Push(c, c.esi);  // 00200B0C push esi
        c.esi = c.ecx + 0x4Au;  // 00200B0D lea esi, [ecx+0x4A]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00200B10 movss [esp+0x0C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x148u));  // 00200B16 movss xmm0, dword ptr [eax+0x148]
        c.eax = c.esi;  // 00200B1E mov eax, esi
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00200B20 movss [esp+0x10], xmm0
        CallAt(c, 0x002BA010, 0x00200B2B);  // 00200B26 call 0x002BA010
        c.ebx = R32(0x95F4F4u);  // 00200B2B mov ebx, [0x0095F4F4]
        c.edx = c.eax;  // 00200B31 mov edx, eax
        c.ecx = c.esp + 0x8u;  // 00200B33 lea ecx, [esp+0x08]
        CallAt(c, 0x002B0820, 0x00200B3C);  // 00200B37 call 0x002B0820
        if (c.eax != 0) {  // 00200B3E jz 0x00200B46
            SetLow16(c.eax, uint32_t(R16(c.eax)));  // 00200B40 mov ax, word ptr [eax]
            W16(c.esi, uint16_t((c.eax & 0xFFFF)));  // 00200B43 mov word ptr [esi], ax
        }
        c.esi = Pop(c);  // 00200B46 pop esi
        c.ebx = Pop(c);  // 00200B47 pop ebx
    }
    c.esp = c.esp + 0xCu;  // 00200B48 add esp, 0x0C
    return Ret(c);  // 00200B4B ret
}

// Sentient_Remove (00200B50)
// a sentient goes away (esp is the game's at entry; the sentient is its argument): its enemy is cleared
// (0x002184f0), its claimed node (+0x48) released (0x002ba2a0) and cleared, 0x002b0600 told; its team (+4) becomes
// 4, the old one left in the argument slot (where the claimed node went before it). Every other sentient forgets
// it: its actor's record of it (0x001fd920), the sentient it is sent to (+8, whose entity's +0x244 is this one:
// this one's +8 when of the old team, else 0), its enemy (+0x3c). eax as the game leaves it
void Sentient_Remove(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00200B50 push ebx
    Push(c, c.ebp);  // 00200B51 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00200B52 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00200B56 push esi
    Push(c, 0x0u);  // 00200B57 push 0x00
    c.edx = 0u;  // 00200B59 xor edx, edx
    c.ecx = c.ebp;  // 00200B5B mov ecx, ebp
    CallAt(c, 0x002184F0, 0x00200B62);  // 00200B5D call 0x002184F0
    SetLow16(c.eax, uint32_t(R16(c.ebp + 0x48u)));  // 00200B62 mov ax, word ptr [ebp+0x48]
    ua = (c.eax & 0xFFFF);
    c.esi = R32(0x95F4F4u);  // 00200B69 mov esi, [0x0095F4F4]
    if (ua == 0) goto loc_00200BE5;  // 00200B6F jz 0x00200BE5
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_00200BE5;  // 00200B75 jz 0x00200BE5
    c.ecx = 0u;  // 00200B77 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 00200B79 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 00200B7C shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 00200B80 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 00200B81 movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 00200B84 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == 0) goto loc_00200BE5;  // 00200B8A jz 0x00200BE5
    c.edx = R32(c.ecx + 0x10u);  // 00200B8C mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 00200B8F and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00200B94 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 00200B97 add eax, edx
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 00200B99 mov [esp+0x10], eax
    if (ua == 0) goto loc_00200BE5;  // 00200B9D jz 0x00200BE5
    SetLow16(c.eax, uint32_t(R16(c.ebp + 0x48u)));  // 00200B9F mov ax, word ptr [ebp+0x48]
    if ((c.eax & 0xFFFF) != 0) {  // 00200BA6 jz 0x00200BAE
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_00200BB2;  // 00200BAC jnz 0x00200BB2
    }
    c.eax = 0u;  // 00200BAE xor eax, eax
    goto loc_00200BD8;  // 00200BB0 jmp 0x00200BD8
loc_00200BB2:
    c.edx = 0u;  // 00200BB2 xor edx, edx
    SetLow16(c.edx, (c.eax & 0xFFFF));  // 00200BB4 mov dx, ax
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);  // 00200BB7 shr dx, 0x09
    c.edx = c.edx - 1u;  // 00200BBB dec edx
    c.ecx = (c.edx & 0xFFFF);  // 00200BBC movzx ecx, dx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 00200BBF mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == 0) {  // 00200BC5 jnz 0x00200BCB
        c.eax = 0u;  // 00200BC7 xor eax, eax
        goto loc_00200BD8;  // 00200BC9 jmp 0x00200BD8
    }
    c.edx = R32(c.ecx + 0x10u);  // 00200BCB mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 00200BCE and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00200BD3 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 00200BD6 add eax, edx
loc_00200BD8:
    c.edx = c.eax;  // 00200BD8 mov edx, eax
    CallAt(c, 0x002BA2A0, 0x00200BDF);  // 00200BDA call 0x002BA2A0
    W16(c.ebp + 0x48u, uint16_t(0x0u));  // 00200BDF mov word ptr [ebp+0x48], 0x00
loc_00200BE5:
    Push(c, c.esi);  // 00200BE5 push esi
    c.ebx = c.ebp;  // 00200BE6 mov ebx, ebp
    CallAt(c, 0x002B0600, 0x00200BED);  // 00200BE8 call 0x002B0600
    c.eax = R32(c.ebp + 0x4u);  // 00200BED mov eax, [ebp+0x04]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00200BF0 or esi, 0xFFFFFFFF
    W32(c.esp + 0x10u, c.eax);  // 00200BF3 mov [esp+0x10], eax
    W32(c.ebp + 0x4u, 0x4u);  // 00200BF7 mov dword ptr [ebp+0x04], 0x04
    CallAt(c, 0x001FA570, 0x00200C03);  // 00200BFE call 0x001FA570
    c.ebx = c.eax;  // 00200C03 mov ebx, eax
    if (c.ebx == 0) goto loc_00200C65;  // 00200C07 jz 0x00200C65
    Push(c, c.edi);  // 00200C09 push edi
    // 00200C0A lea ebx, [ebx] (filler)
loc_00200C10:
    if (c.ebx == c.ebp) goto loc_00200C54;  // 00200C12 jz 0x00200C54
    c.ecx = R32(c.ebx);  // 00200C14 mov ecx, [ebx]
    c.esi = R32(c.ecx + 0x240u);  // 00200C16 mov esi, [ecx+0x240]
    if (c.esi != 0) {  // 00200C1E jz 0x00200C27
        c.edi = c.ebp;  // 00200C20 mov edi, ebp
        CallAt(c, 0x001FD920, 0x00200C27);  // 00200C22 call 0x001FD920
    }
    c.eax = R32(c.ebx + 0x8u);  // 00200C27 mov eax, [ebx+0x08]
    c.ecx = 0u;  // 00200C2A xor ecx, ecx
    if (c.eax == c.ecx) goto loc_00200C4C;  // 00200C2E jz 0x00200C4C
    if (R32(c.eax + 0x244u) != c.ebp) goto loc_00200C4C;  // 00200C36 jnz 0x00200C4C
    c.edx = R32(c.esp + 0x14u);  // 00200C38 mov edx, [esp+0x14]
    if (R32(c.ebx + 0x4u) == c.edx) {  // 00200C3F jnz 0x00200C49
        c.eax = R32(c.ebp + 0x8u);  // 00200C41 mov eax, [ebp+0x08]
        W32(c.ebx + 0x8u, c.eax);  // 00200C44 mov [ebx+0x08], eax
        goto loc_00200C4C;  // 00200C47 jmp 0x00200C4C
    }
    W32(c.ebx + 0x8u, c.ecx);  // 00200C49 mov [ebx+0x08], ecx
loc_00200C4C:
    if (R32(c.ebx + 0x3Cu) != c.ebp) goto loc_00200C54;  // 00200C4F jnz 0x00200C54
    W32(c.ebx + 0x3Cu, c.ecx);  // 00200C51 mov [ebx+0x3C], ecx
loc_00200C54:
    c.edi = c.edi | 0xFFFFFFFFu;  // 00200C54 or edi, 0xFFFFFFFF
    c.eax = c.ebx;  // 00200C57 mov eax, ebx
    CallAt(c, 0x001FA510, 0x00200C5E);  // 00200C59 call 0x001FA510
    c.ebx = c.eax;  // 00200C5E mov ebx, eax
    if (c.ebx != 0) goto loc_00200C10;  // 00200C62 jnz 0x00200C10
    c.edi = Pop(c);  // 00200C64 pop edi
loc_00200C65:
    c.esi = Pop(c);  // 00200C65 pop esi
    c.ebp = Pop(c);  // 00200C66 pop ebp
    c.ebx = Pop(c);  // 00200C67 pop ebx
    return Ret(c);  // 00200C68 ret
}

// Actor_Pain_Start (00200C70)
// the pain state's Start: +0xc0 = level time, the path cleared, the pain script (0x00987b78, mode 4), +0x26c = 1; 0
void Actor_Pain_Start(X86Context& c) {
    c.eax = R32(0x98540Cu);  // 00200C70 mov eax, [0x0098540C]
    Push(c, c.ebx);  // 00200C75 push ebx
    Push(c, c.esi);  // 00200C76 push esi
    Push(c, c.edi);  // 00200C77 push edi
    c.edi = c.ecx;  // 00200C78 mov edi, ecx
    c.ebx = R32(c.edi);  // 00200C7A mov ebx, [edi]
    c.esi = c.edi + 0x3C0u;  // 00200C7C lea esi, [edi+0x3C0]
    c.ebx = c.ebx + 0x140u;  // 00200C82 add ebx, 0x140
    W32(c.edi + 0xC0u, c.eax);  // 00200C88 mov [edi+0xC0], eax
    CallAt(c, 0x001FEE70, 0x00200C93);  // 00200C8E call 0x001FEE70
    c.eax = 0u;  // 00200C93 xor eax, eax
    W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));  // 00200C95 mov word ptr [esi+0x380], ax
    W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));  // 00200C9C mov word ptr [esi+0x382], ax
    W32(c.edi + 0x7C4u, c.eax);  // 00200CA3 mov [edi+0x7C4], eax
    W32(c.edi + 0x254u, 0x987B78u);  // 00200CA9 mov dword ptr [edi+0x254], 0x987B78
    W32(c.edi + 0x27Cu, 0x4u);  // 00200CB3 mov dword ptr [edi+0x27C], 0x04
    W8(c.edi + 0x285u, uint8_t((c.eax & 0xFF)));  // 00200CBD mov byte ptr [edi+0x285], al
    W8(c.edi + 0x26Cu, uint8_t(0x1u));  // 00200CC3 mov byte ptr [edi+0x26C], 0x01
    c.edi = Pop(c);  // 00200CCA pop edi
    c.esi = Pop(c);  // 00200CCB pop esi
    c.ebx = Pop(c);  // 00200CCC pop ebx
    return Ret(c);  // 00200CCD ret
}

// Actor_Noncombat_NodeClaimRevoked (00200CD0)
// the noncombat state's NodeClaimRevoked: an actor with a path (+0x740) that ends at the claimed node (+0x750 is
// the node's origin +0x44) clears it; the claimed node released; 1
void Actor_Noncombat_NodeClaimRevoked(X86Context& c) {
    Push(c, c.ecx);  // 00200CD0 push ecx
    Push(c, c.edi);  // 00200CD1 push edi
    c.edi = c.ecx;  // 00200CD2 mov edi, ecx
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) <= int16_t(0x0u)) goto loc_00200D71;  // 00200CDC jle 0x00200D71
    c.eax = R32(c.edi + 0x4u);  // 00200CE2 mov eax, [edi+0x04]
    LoadSS(c, 0, R32(c.edi + 0x750u));  // 00200CE5 movss xmm0, dword ptr [edi+0x750]
    LoadSS(c, 1, R32(c.edi + 0x754u));  // 00200CED movss xmm1, dword ptr [edi+0x754]
    LoadSS(c, 2, R32(c.edi + 0x758u));  // 00200CF5 movss xmm2, dword ptr [edi+0x758]
    Push(c, c.esi);  // 00200CFD push esi
    c.esi = c.eax + 0x48u;  // 00200CFE lea esi, [eax+0x48]
    SetLow16(c.eax, uint32_t(R16(c.esi)));  // 00200D01 mov ax, word ptr [esi]
    if ((c.eax & 0xFFFF) != 0) {  // 00200D07 jz 0x00200D0F
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_00200D13;  // 00200D0D jnz 0x00200D13
    }
    c.eax = 0u;  // 00200D0F xor eax, eax
    goto loc_00200D3F;  // 00200D11 jmp 0x00200D3F
loc_00200D13:
    c.edx = R32(0x95F4F4u);  // 00200D13 mov edx, [0x0095F4F4]
    c.ecx = 0u;  // 00200D19 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 00200D1B mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 00200D1E shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 00200D22 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 00200D23 movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 00200D26 mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == 0) {  // 00200D2C jnz 0x00200D32
        c.eax = 0u;  // 00200D2E xor eax, eax
        goto loc_00200D3F;  // 00200D30 jmp 0x00200D3F
    }
    c.edx = R32(c.ecx + 0x10u);  // 00200D32 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 00200D35 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00200D3A shl eax, 0x07
    c.eax = c.eax + c.edx;  // 00200D3D add eax, edx
loc_00200D3F:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.eax + 0x44u)));  // 00200D43 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00200D70;  // 00200D47 jp 0x00200D70
    c.eax = c.esi;  // 00200D49 mov eax, esi
    CallAt(c, 0x002B9F90, 0x00200D50);  // 00200D4B call 0x002B9F90
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(c.eax + 0x48u)));  // 00200D54 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00200D70;  // 00200D58 jp 0x00200D70
    c.eax = c.esi;  // 00200D5A mov eax, esi
    CallAt(c, 0x002B9F90, 0x00200D61);  // 00200D5C call 0x002B9F90
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], F(c.eax + 0x4Cu)));  // 00200D65 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00200D70;  // 00200D69 jp 0x00200D70
    CallAt(c, 0x001FFDB0, 0x00200D70);  // 00200D6B call 0x001FFDB0
loc_00200D70:
    c.esi = Pop(c);  // 00200D70 pop esi
loc_00200D71:
    c.ecx = R32(c.edi + 0x4u);  // 00200D71 mov ecx, [edi+0x04]
    W16(c.esp + 0x4u, uint16_t(0x0u));  // 00200D74 mov word ptr [esp+0x04], 0x00
    c.eax = R32(c.esp + 0x4u);  // 00200D7B mov eax, [esp+0x04]
    Push(c, c.eax);  // 00200D7F push eax
    Push(c, c.ecx);  // 00200D80 push ecx
    CallAt(c, 0x00200960, 0x00200D86);  // 00200D81 call 0x00200960
    c.eax = 0x1u;  // 00200D86 mov eax, 0x01
    c.edi = Pop(c);  // 00200D8B pop edi
    c.ecx = Pop(c);  // 00200D8C pop ecx
    return Ret(c);  // 00200D8D ret
}

// Actor_Noncombat_Finish (00200D90)
// the noncombat state's Finish: releases the sentient's claimed node
void Actor_Noncombat_Finish(X86Context& c) {
    Push(c, c.ecx);  // 00200D90 push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 00200D91 mov ecx, [ecx+0x04]
    W16(c.esp, uint16_t(0x0u));  // 00200D94 mov word ptr [esp], 0x00
    c.eax = R32(c.esp);  // 00200D9A mov eax, [esp]
    Push(c, c.eax);  // 00200D9D push eax
    Push(c, c.ecx);  // 00200D9E push ecx
    CallAt(c, 0x00200960, 0x00200DA4);  // 00200D9F call 0x00200960
    c.ecx = Pop(c);  // 00200DA4 pop ecx
    return Ret(c);  // 00200DA5 ret
}

// Actor_Noncombat_Start (00200DB0)
// the noncombat state's Start: the path cleared, +0x28 = 500, +0x2c = level time + 1, +0x34 = level time + 2000
// (first stored as + 501); 0
void Actor_Noncombat_Start(X86Context& c) {
    Push(c, c.ebx);  // 00200DB0 push ebx
    Push(c, c.esi);  // 00200DB1 push esi
    Push(c, c.edi);  // 00200DB2 push edi
    c.edi = c.ecx;  // 00200DB3 mov edi, ecx
    c.ebx = R32(c.edi);  // 00200DB5 mov ebx, [edi]
    c.esi = c.edi + 0x3C0u;  // 00200DB7 lea esi, [edi+0x3C0]
    c.ebx = c.ebx + 0x140u;  // 00200DBD add ebx, 0x140
    CallAt(c, 0x001FEE70, 0x00200DC8);  // 00200DC3 call 0x001FEE70
    c.eax = 0u;  // 00200DC8 xor eax, eax
    W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));  // 00200DCA mov word ptr [esi+0x380], ax
    W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));  // 00200DD1 mov word ptr [esi+0x382], ax
    W32(c.edi + 0x7C4u, c.eax);  // 00200DD8 mov [edi+0x7C4], eax
    W32(c.edi + 0x28u, 0x1F4u);  // 00200DDE mov dword ptr [edi+0x28], 0x1F4
    c.eax = R32(0x98540Cu);  // 00200DE5 mov eax, [0x0098540C]
    c.eax = c.eax + 1u;  // 00200DEA inc eax
    W32(c.edi + 0x2Cu, c.eax);  // 00200DEB mov [edi+0x2C], eax
    c.ecx = R32(0x98540Cu);  // 00200DEE mov ecx, [0x0098540C]
    c.ecx = c.ecx + 0x1F5u;  // 00200DF4 add ecx, 0x1F5
    W32(c.edi + 0x34u, c.ecx);  // 00200DFA mov [edi+0x34], ecx
    c.edx = R32(0x98540Cu);  // 00200DFD mov edx, [0x0098540C]
    c.edx = c.edx + 0x7D0u;  // 00200E03 add edx, 0x7D0
    W32(c.edi + 0x34u, c.edx);  // 00200E09 mov [edi+0x34], edx
    c.edi = Pop(c);  // 00200E0C pop edi
    c.esi = Pop(c);  // 00200E0D pop esi
    c.eax = 0u;  // 00200E0E xor eax, eax
    c.ebx = Pop(c);  // 00200E10 pop ebx
    return Ret(c);  // 00200E11 ret
}

// Actor_DefaultTouch (00201280)
// a Touch: the actor's path is cleared when the toucher is the entity it is moving to (+0x39c) and that entity has
// +0x23c; eax as the game leaves it
void Actor_DefaultTouch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edx + 0x224u);  // 00201280 mov eax, [edx+0x224]
    Push(c, c.edi);  // 00201286 push edi
    c.edi = c.ecx;  // 00201287 mov edi, ecx
    c.ecx = R32(c.edi + 0x39Cu);  // 00201289 mov ecx, [edi+0x39C]
    if (c.eax != c.ecx) goto loc_002012F5;  // 00201291 jnz 0x002012F5
    c.eax = c.ecx;  // 00201293 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00201295 and eax, 0xFFF
    c.edx = 0u;  // 0020129A xor edx, edx
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002012A1 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002012B9;  // 002012A2 jnl 0x002012B9
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 002012A4 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002012AB shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_002012B9;  // 002012B0 jnz 0x002012B9
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002012B2 mov edx, [eax*8+0x97A968]
loc_002012B9:
    c.eax = R32(c.edx + 0x23Cu);  // 002012B9 mov eax, [edx+0x23C]
    if (c.eax != 0) {  // 002012C1 jz 0x002012F4
        Push(c, c.ebx);  // 002012C3 push ebx
        c.ebx = R32(c.edi);  // 002012C4 mov ebx, [edi]
        c.esi = c.edi + 0x3C0u;  // 002012C6 lea esi, [edi+0x3C0]
        c.ebx = c.ebx + 0x140u;  // 002012CC add ebx, 0x140
        CallAt(c, 0x001FEE70, 0x002012D7);  // 002012D2 call 0x001FEE70
        W16(c.esi + 0x380u, uint16_t(0x0u));  // 002012D7 mov word ptr [esi+0x380], 0x00
        W16(c.esi + 0x382u, uint16_t(0x0u));  // 002012E0 mov word ptr [esi+0x382], 0x00
        W32(c.edi + 0x7C4u, 0x0u);  // 002012E9 mov dword ptr [edi+0x7C4], 0x00
        c.ebx = Pop(c);  // 002012F3 pop ebx
    }
    c.esi = Pop(c);  // 002012F4 pop esi
loc_002012F5:
    c.edi = Pop(c);  // 002012F5 pop edi
    return Ret(c);  // 002012F6 ret
}

// Actor_Exposed_Finish (00201300)
// the exposed state's Finish: the claimed node (+0x48 of the sentient) is released, except when going to cover (1)
// from a cover node (type +0x28 in 2..12); eax as the game leaves it
void Actor_Exposed_Finish(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00201300 push ecx
    Push(c, c.edi);  // 00201301 push edi
    c.edi = R32(c.ecx + 0x4u);  // 00201302 mov edi, [ecx+0x04]
    SetLow16(c.ecx, uint32_t(R16(c.edi + 0x48u)));  // 00201305 mov cx, word ptr [edi+0x48]
    ua = (c.ecx & 0xFFFF);
    c.eax = c.edi + 0x48u;  // 0020130C lea eax, [edi+0x48]
    if (ua == 0) goto loc_00201379;  // 0020130F jz 0x00201379
    if ((c.ecx & 0xFFFF) == 0xFFFFu) goto loc_00201379;  // 00201316 jz 0x00201379
    Push(c, c.ebx);  // 00201318 push ebx
    c.ebx = R32(0x95F4F4u);  // 00201319 mov ebx, [0x0095F4F4]
    Push(c, c.esi);  // 0020131F push esi
    c.esi = 0u;  // 00201320 xor esi, esi
    SetLow16(c.esi, (c.ecx & 0xFFFF));  // 00201322 mov si, cx
    SetLow16(c.esi, (c.esi & 0xFFFF) >> 9u);  // 00201325 shr si, 0x09
    c.esi = c.esi - 1u;  // 00201329 dec esi
    c.esi = (c.esi & 0xFFFF);  // 0020132A movzx esi, si
    c.esi = R32(c.ebx + c.esi * 4 + 0x8u);  // 0020132D mov esi, [ebx+esi*4+0x08]
    if (c.esi == 0) goto loc_00201377;  // 00201333 jz 0x00201377
    c.ebx = R32(c.esi + 0x10u);  // 00201335 mov ebx, [esi+0x10]
    c.ecx = c.ecx & 0x1FFu;  // 00201338 and ecx, 0x1FF
    c.ecx = c.ecx << 7u;  // 0020133E shl ecx, 0x07
    c.ecx = c.ecx + c.ebx;  // 00201341 add ecx, ebx
    ua = c.ecx;
    W32(c.esp + 0xCu, c.ecx);  // 00201343 mov [esp+0x0C], ecx
    if (ua == 0) goto loc_00201377;  // 00201347 jz 0x00201377
    if (c.edx == 0x1u) {  // 0020134C jnz 0x00201365
        CallAt(c, 0x002B9F90, 0x00201353);  // 0020134E call 0x002B9F90
        c.ecx = R32(c.eax + 0x28u);  // 00201353 mov ecx, [eax+0x28]
        c.edx = 0x1u;  // 00201356 mov edx, 0x01
        c.edx = c.edx << (c.ecx & 31);  // 0020135B shl edx, cl
        if ((c.edx & 0x1FFCu) != 0) goto loc_00201377;  // 00201363 jnz 0x00201377
    }
    W16(c.esp + 0xCu, uint16_t(0x0u));  // 00201365 mov word ptr [esp+0x0C], 0x00
    c.eax = R32(c.esp + 0xCu);  // 0020136C mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00201370 push eax
    Push(c, c.edi);  // 00201371 push edi
    CallAt(c, 0x00200960, 0x00201377);  // 00201372 call 0x00200960
loc_00201377:
    c.esi = Pop(c);  // 00201377 pop esi
    c.ebx = Pop(c);  // 00201378 pop ebx
loc_00201379:
    c.edi = Pop(c);  // 00201379 pop edi
    c.ecx = Pop(c);  // 0020137A pop ecx
    return Ret(c);  // 0020137B ret
}

// Actor_RecordSentientPositionThunk1 (00201410): a jump to Actor_RecordSentientPosition (0x200050)
void Actor_RecordSentientPositionThunk1(X86Context& c) {
    return Jump(c, 0x00200050);  // 00201410 jmp 0x00200050
}

// Actor_RecordSentientPositionThunk2 (00201420): a jump to Actor_RecordSentientPosition (0x200050)
void Actor_RecordSentientPositionThunk2(X86Context& c) {
    return Jump(c, 0x00200050);  // 00201420 jmp 0x00200050
}

// Actor_Cover_Finish (002014F0)
// the cover state's Finish: +0x1364 = 0, +0x1368 = level time; unless the next state is 9, the claimed node is
// released; eax as the game leaves it
void Actor_Cover_Finish(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002014F0 push ecx
    c.eax = 0u;  // 002014F1 xor eax, eax
    ua = c.edx; ub = 0x9u;
    Push(c, c.esi);  // 002014F6 push esi
    W8(c.ecx + 0x1364u, uint8_t((c.eax & 0xFF)));  // 002014F7 mov byte ptr [ecx+0x1364], al
    c.esi = R32(0x98540Cu);  // 002014FD mov esi, [0x0098540C]
    W32(c.ecx + 0x1368u, c.esi);  // 00201503 mov [ecx+0x1368], esi
    c.esi = Pop(c);  // 00201509 pop esi
    if (ua != ub) {  // 0020150A jz 0x0020151D
        c.ecx = R32(c.ecx + 0x4u);  // 0020150C mov ecx, [ecx+0x04]
        W16(c.esp, uint16_t((c.eax & 0xFFFF)));  // 0020150F mov word ptr [esp], ax
        c.eax = R32(c.esp);  // 00201513 mov eax, [esp]
        Push(c, c.eax);  // 00201516 push eax
        Push(c, c.ecx);  // 00201517 push ecx
        CallAt(c, 0x00200960, 0x0020151D);  // 00201518 call 0x00200960
    }
    c.ecx = Pop(c);  // 0020151D pop ecx
    return Ret(c);  // 0020151E ret
}

// Actor_IsOnClaimedNode (00201520)
// the actor stands on its claimed node: within 0x0083eef8 (squared) of the node's origin (+0x44); xmm0..xmm3 as the
// game leaves them
void Actor_IsOnClaimedNode(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebx);  // 00201520 push ebx
    Push(c, c.esi);  // 00201521 push esi
    c.esi = c.eax;  // 00201522 mov esi, eax
    c.edx = R32(c.esi + 0x4u);  // 00201524 mov edx, [esi+0x04]
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x48u)));  // 00201527 mov ax, word ptr [edx+0x48]
    ua = (c.eax & 0xFFFF);
    Push(c, c.edi);  // 0020152E push edi
    c.edi = R32(0x95F4F4u);  // 0020152F mov edi, [0x0095F4F4]
    if (ua != 0) {  // 00201535 jz 0x0020153D
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_00201541;  // 0020153B jnz 0x00201541
    }
    c.eax = 0u;  // 0020153D xor eax, eax
    goto loc_00201567;  // 0020153F jmp 0x00201567
loc_00201541:
    c.ecx = 0u;  // 00201541 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 00201543 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 00201546 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 0020154A dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 0020154B movzx ecx, cx
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);  // 0020154E mov ecx, [edi+ecx*4+0x08]
    if (c.ecx == 0) {  // 00201554 jnz 0x0020155A
        c.eax = 0u;  // 00201556 xor eax, eax
        goto loc_00201567;  // 00201558 jmp 0x00201567
    }
    c.ebx = R32(c.ecx + 0x10u);  // 0020155A mov ebx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 0020155D and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00201562 shl eax, 0x07
    c.eax = c.eax + c.ebx;  // 00201565 add eax, ebx
loc_00201567:
    c.esi = R32(c.esi);  // 00201567 mov esi, [esi]
    LoadSS(c, 2, R32(c.esi + 0x140u));  // 00201569 movss xmm2, dword ptr [esi+0x140]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x44u);  // 00201571 subss xmm2, [eax+0x44]
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x48u)));  // 00201576 mov ax, word ptr [edx+0x48]
    if ((c.eax & 0xFFFF) != 0) {  // 0020157D jz 0x00201585
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_00201589;  // 00201583 jnz 0x00201589
    }
    c.eax = 0u;  // 00201585 xor eax, eax
    goto loc_002015AF;  // 00201587 jmp 0x002015AF
loc_00201589:
    c.ecx = 0u;  // 00201589 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 0020158B mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 0020158E shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 00201592 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 00201593 movzx ecx, cx
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);  // 00201596 mov ecx, [edi+ecx*4+0x08]
    if (c.ecx == 0) {  // 0020159C jnz 0x002015A2
        c.eax = 0u;  // 0020159E xor eax, eax
        goto loc_002015AF;  // 002015A0 jmp 0x002015AF
    }
    c.ebx = R32(c.ecx + 0x10u);  // 002015A2 mov ebx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002015A5 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002015AA shl eax, 0x07
    c.eax = c.eax + c.ebx;  // 002015AD add eax, ebx
loc_002015AF:
    LoadSS(c, 1, R32(c.esi + 0x144u));  // 002015AF movss xmm1, dword ptr [esi+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x48u);  // 002015B7 subss xmm1, [eax+0x48]
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x48u)));  // 002015BC mov ax, word ptr [edx+0x48]
    if ((c.eax & 0xFFFF) != 0) {  // 002015C3 jz 0x002015CB
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002015CF;  // 002015C9 jnz 0x002015CF
    }
    c.eax = 0u;  // 002015CB xor eax, eax
    goto loc_002015F5;  // 002015CD jmp 0x002015F5
loc_002015CF:
    c.edx = 0u;  // 002015CF xor edx, edx
    SetLow16(c.edx, (c.eax & 0xFFFF));  // 002015D1 mov dx, ax
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);  // 002015D4 shr dx, 0x09
    c.edx = c.edx - 1u;  // 002015D8 dec edx
    c.ecx = (c.edx & 0xFFFF);  // 002015D9 movzx ecx, dx
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);  // 002015DC mov ecx, [edi+ecx*4+0x08]
    if (c.ecx == 0) {  // 002015E2 jnz 0x002015E8
        c.eax = 0u;  // 002015E4 xor eax, eax
        goto loc_002015F5;  // 002015E6 jmp 0x002015F5
    }
    c.edx = R32(c.ecx + 0x10u);  // 002015E8 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002015EB and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002015F0 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 002015F3 add eax, edx
loc_002015F5:
    LoadSS(c, 0, R32(c.esi + 0x148u));  // 002015F5 movss xmm0, dword ptr [esi+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x4Cu);  // 002015FD subss xmm0, [eax+0x4C]
    c.xmm[3] = c.xmm[0];  // 00201602 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00201605 mulss xmm3, xmm0
    c.xmm[0] = c.xmm[1];  // 00201609 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0020160C mulss xmm0, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00201610 addss xmm3, xmm0
    c.xmm[0] = c.xmm[2];  // 00201614 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00201617 mulss xmm0, xmm2
    c.edi = Pop(c);  // 0020161B pop edi
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0020161C addss xmm3, xmm0
    LoadSS(c, 0, R32(0x83EEF8u));  // 00201620 movss xmm0, dword ptr [0x0083EEF8]
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    c.esi = Pop(c);  // 0020162B pop esi
    c.ebx = Pop(c);  // 0020162C pop ebx
    if (fa > fb) {  // 0020162D jbe 0x00201635
        c.eax = 0x1u;  // 0020162F mov eax, 0x01
        return Ret(c);  // 00201634 ret
    }
    c.eax = 0u;  // 00201635 xor eax, eax
    return Ret(c);  // 00201637 ret
}

// Actor_CoverNodeScore (00201640)
// the score of a cover node for the actor (lower is better): the node type's weight (types 2 to 11; any other is
// FLT_MAX), times 0.3 on the node the sentient has claimed and times 9 for each active boundary plane (+0x12a8, four
// of 0x18 bytes) the node is beyond, times the node's squared distance from the actor's cover origin (+0x1350) plus
// a penalty: 262144 while the node is held against the sentient's team, less twice its squared distance from the
// claimed node. The score on the x87 stack; eax and xmm0 as the game leaves them
void Actor_CoverNodeScore(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edx + 0x28u);  // 00201640 mov eax, [edx+0x28]
    c.eax = c.eax + 0xFFFFFFFEu;  // 00201643 add eax, 0xFFFFFFFE
    c.esp = c.esp - 0xCu;  // 00201646 sub esp, 0x0C
    if (c.eax > 0x9u) goto loc_00201951;  // 0020164C jnbe 0x00201951
    LoadSS(c, 4, R32(0x83EBA8u));  // 00201652 movss xmm4, dword ptr [0x0083EBA8]
    switch (R32(c.eax * 4 + 0x20195Cu)) {  // 0020165A jmp [eax*4+0x20195C]
    case 0x201661u: goto loc_00201661;
    case 0x20166Bu: goto loc_0020166B;
    case 0x201675u: goto loc_00201675;
    case 0x20167Fu: goto loc_0020167F;
    case 0x201689u: goto loc_00201689;
    case 0x201693u: goto loc_00201693;
    default: return Jump(c, R32(c.eax * 4 + 0x20195Cu));
    }
loc_00201661:
    LoadSS(c, 0, R32(0x83EB20u));  // 00201661 movss xmm0, dword ptr [0x0083EB20]
    goto loc_00201696;  // 00201669 jmp 0x00201696
loc_0020166B:
    LoadSS(c, 0, R32(0x83EC44u));  // 0020166B movss xmm0, dword ptr [0x0083EC44]
    goto loc_00201696;  // 00201673 jmp 0x00201696
loc_00201675:
    LoadSS(c, 0, R32(0x83EB24u));  // 00201675 movss xmm0, dword ptr [0x0083EB24]
    goto loc_00201696;  // 0020167D jmp 0x00201696
loc_0020167F:
    LoadSS(c, 0, R32(0x83100Cu));  // 0020167F movss xmm0, dword ptr [0x0083100C]
    goto loc_00201696;  // 00201687 jmp 0x00201696
loc_00201689:
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00201689 movss xmm0, dword ptr [0x0083EC9C]
    goto loc_00201696;  // 00201691 jmp 0x00201696
loc_00201693:
    c.xmm[0] = c.xmm[4];  // 00201693 movaps xmm0, xmm4
loc_00201696:
    Push(c, c.ebx);  // 00201696 push ebx
    c.ebx = R32(c.ecx + 0x4u);  // 00201697 mov ebx, [ecx+0x04]
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x50u)));  // 0020169A mov ax, word ptr [ebx+0x50]
    ua = (c.eax & 0xFFFF); ub = uint32_t(R16(c.edx));
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002016A1 movss [esp+0x04], xmm0
    Push(c, c.esi);  // 002016A7 push esi
    if (ua == ub) {  // 002016A8 jnz 0x002016B8
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83066Cu));  // 002016AA mulss xmm0, [0x0083066C]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002016B2 movss [esp+0x08], xmm0
    }
    c.eax = R32(c.ecx + 0x12A8u);  // 002016B8 mov eax, [ecx+0x12A8]
    ua = c.eax;
    LoadSS(c, 1, R32(0x83EEF8u));  // 002016C0 movss xmm1, dword ptr [0x0083EEF8]
    if (int32_t(ua) <= 0) goto loc_002016FB;  // 002016C8 jle 0x002016FB
    LoadSS(c, 2, R32(c.edx + 0x48u));  // 002016CA movss xmm2, dword ptr [edx+0x48]
    LoadSS(c, 3, R32(c.edx + 0x44u));  // 002016CF movss xmm3, dword ptr [edx+0x44]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx + 0x12B4u));  // 002016D4 mulss xmm2, [ecx+0x12B4]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx + 0x12B0u));  // 002016DC mulss xmm3, [ecx+0x12B0]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002016E4 addss xmm2, xmm3
    if (!(c.xmm[2].f[0] > F(c.ecx + 0x12B8u))) goto loc_002016FB;  // 002016EF jbe 0x002016FB
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002016F1 mulss xmm0, xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002016F5 movss [esp+0x08], xmm0
loc_002016FB:
    c.eax = R32(c.ecx + 0x12C0u);  // 002016FB mov eax, [ecx+0x12C0]
    if (int32_t(c.eax) <= 0) goto loc_00201736;  // 00201703 jle 0x00201736
    LoadSS(c, 2, R32(c.edx + 0x48u));  // 00201705 movss xmm2, dword ptr [edx+0x48]
    LoadSS(c, 3, R32(c.edx + 0x44u));  // 0020170A movss xmm3, dword ptr [edx+0x44]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx + 0x12CCu));  // 0020170F mulss xmm2, [ecx+0x12CC]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx + 0x12C8u));  // 00201717 mulss xmm3, [ecx+0x12C8]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0020171F addss xmm2, xmm3
    if (!(c.xmm[2].f[0] > F(c.ecx + 0x12D0u))) goto loc_00201736;  // 0020172A jbe 0x00201736
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0020172C mulss xmm0, xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00201730 movss [esp+0x08], xmm0
loc_00201736:
    c.eax = R32(c.ecx + 0x12D8u);  // 00201736 mov eax, [ecx+0x12D8]
    if (int32_t(c.eax) <= 0) goto loc_00201771;  // 0020173E jle 0x00201771
    LoadSS(c, 2, R32(c.edx + 0x48u));  // 00201740 movss xmm2, dword ptr [edx+0x48]
    LoadSS(c, 3, R32(c.edx + 0x44u));  // 00201745 movss xmm3, dword ptr [edx+0x44]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx + 0x12E4u));  // 0020174A mulss xmm2, [ecx+0x12E4]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx + 0x12E0u));  // 00201752 mulss xmm3, [ecx+0x12E0]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0020175A addss xmm2, xmm3
    if (!(c.xmm[2].f[0] > F(c.ecx + 0x12E8u))) goto loc_00201771;  // 00201765 jbe 0x00201771
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00201767 mulss xmm0, xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0020176B movss [esp+0x08], xmm0
loc_00201771:
    c.eax = R32(c.ecx + 0x12F0u);  // 00201771 mov eax, [ecx+0x12F0]
    if (int32_t(c.eax) <= 0) goto loc_002017AC;  // 00201779 jle 0x002017AC
    LoadSS(c, 2, R32(c.edx + 0x48u));  // 0020177B movss xmm2, dword ptr [edx+0x48]
    LoadSS(c, 3, R32(c.edx + 0x44u));  // 00201780 movss xmm3, dword ptr [edx+0x44]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx + 0x12FCu));  // 00201785 mulss xmm2, [ecx+0x12FC]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx + 0x12F8u));  // 0020178D mulss xmm3, [ecx+0x12F8]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00201795 addss xmm2, xmm3
    if (!(c.xmm[2].f[0] > F(c.ecx + 0x1300u))) goto loc_002017AC;  // 002017A0 jbe 0x002017AC
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002017A2 mulss xmm0, xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002017A6 movss [esp+0x08], xmm0
loc_002017AC:
    c.eax = R32(c.ebx + 0x4u);  // 002017AC mov eax, [ebx+0x04]
    c.eax = R32(c.edx + c.eax * 4 + 0x14u);  // 002017AF mov eax, [edx+eax*4+0x14]
    ua = c.eax; ub = R32(0x98540Cu);
    c.xmm[1] = X86Xmm{};  // 002017B9 xorps xmm1, xmm1
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002017BC movss [esp+0x0C], xmm1
    if (int32_t(ua) > int32_t(ub)) {  // 002017C2 jle 0x002017D2
        LoadSS(c, 1, R32(0x830F50u));  // 002017C4 movss xmm1, dword ptr [0x00830F50]
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002017CC movss [esp+0x0C], xmm1
    }
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x50u)));  // 002017D2 mov ax, word ptr [ebx+0x50]
    if ((c.eax & 0xFFFF) == 0) goto loc_00201913;  // 002017D9 jz 0x00201913
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_00201913;  // 002017E3 jz 0x00201913
    c.esi = 0u;  // 002017E9 xor esi, esi
    SetLow16(c.esi, (c.eax & 0xFFFF));  // 002017EB mov si, ax
    SetLow16(c.esi, (c.esi & 0xFFFF) >> 9u);  // 002017EE shr si, 0x09
    Push(c, c.edi);  // 002017F2 push edi
    c.edi = R32(0x95F4F4u);  // 002017F3 mov edi, [0x0095F4F4]
    c.esi = c.esi - 1u;  // 002017F9 dec esi
    c.esi = (c.esi & 0xFFFF);  // 002017FA movzx esi, si
    c.esi = R32(c.edi + c.esi * 4 + 0x8u);  // 002017FD mov esi, [edi+esi*4+0x08]
    if (c.esi == 0) goto loc_00201912;  // 00201803 jz 0x00201912
    c.eax = c.eax & 0x1FFu;  // 00201809 and eax, 0x1FF
    Push(c, c.ebp);  // 0020180E push ebp
    c.ebp = R32(c.esi + 0x10u);  // 0020180F mov ebp, [esi+0x10]
    c.eax = c.eax << 7u;  // 00201812 shl eax, 0x07
    c.eax = c.eax + c.ebp;  // 00201815 add eax, ebp
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 00201817 mov [esp+0x18], eax
    if (ua == 0) goto loc_00201911;  // 0020181B jz 0x00201911
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x50u)));  // 00201821 mov ax, word ptr [ebx+0x50]
    if ((c.eax & 0xFFFF) != 0) {  // 00201828 jz 0x00201830
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_00201834;  // 0020182E jnz 0x00201834
    }
    c.eax = 0u;  // 00201830 xor eax, eax
    goto loc_0020185A;  // 00201832 jmp 0x0020185A
loc_00201834:
    c.esi = 0u;  // 00201834 xor esi, esi
    SetLow16(c.esi, (c.eax & 0xFFFF));  // 00201836 mov si, ax
    SetLow16(c.esi, (c.esi & 0xFFFF) >> 9u);  // 00201839 shr si, 0x09
    c.esi = c.esi - 1u;  // 0020183D dec esi
    c.esi = (c.esi & 0xFFFF);  // 0020183E movzx esi, si
    c.esi = R32(c.edi + c.esi * 4 + 0x8u);  // 00201841 mov esi, [edi+esi*4+0x08]
    if (c.esi == 0) {  // 00201847 jnz 0x0020184D
        c.eax = 0u;  // 00201849 xor eax, eax
        goto loc_0020185A;  // 0020184B jmp 0x0020185A
    }
    c.ebp = R32(c.esi + 0x10u);  // 0020184D mov ebp, [esi+0x10]
    c.eax = c.eax & 0x1FFu;  // 00201850 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00201855 shl eax, 0x07
    c.eax = c.eax + c.ebp;  // 00201858 add eax, ebp
loc_0020185A:
    LoadSS(c, 3, R32(c.edx + 0x44u));  // 0020185A movss xmm3, dword ptr [edx+0x44]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + 0x44u);  // 0020185F subss xmm3, [eax+0x44]
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x50u)));  // 00201864 mov ax, word ptr [ebx+0x50]
    if ((c.eax & 0xFFFF) != 0) {  // 0020186B jz 0x00201873
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_00201877;  // 00201871 jnz 0x00201877
    }
    c.eax = 0u;  // 00201873 xor eax, eax
    goto loc_0020189D;  // 00201875 jmp 0x0020189D
loc_00201877:
    c.esi = 0u;  // 00201877 xor esi, esi
    SetLow16(c.esi, (c.eax & 0xFFFF));  // 00201879 mov si, ax
    SetLow16(c.esi, (c.esi & 0xFFFF) >> 9u);  // 0020187C shr si, 0x09
    c.esi = c.esi - 1u;  // 00201880 dec esi
    c.esi = (c.esi & 0xFFFF);  // 00201881 movzx esi, si
    c.esi = R32(c.edi + c.esi * 4 + 0x8u);  // 00201884 mov esi, [edi+esi*4+0x08]
    if (c.esi == 0) {  // 0020188A jnz 0x00201890
        c.eax = 0u;  // 0020188C xor eax, eax
        goto loc_0020189D;  // 0020188E jmp 0x0020189D
    }
    c.ebp = R32(c.esi + 0x10u);  // 00201890 mov ebp, [esi+0x10]
    c.eax = c.eax & 0x1FFu;  // 00201893 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00201898 shl eax, 0x07
    c.eax = c.eax + c.ebp;  // 0020189B add eax, ebp
loc_0020189D:
    LoadSS(c, 2, R32(c.edx + 0x48u));  // 0020189D movss xmm2, dword ptr [edx+0x48]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x48u);  // 002018A2 subss xmm2, [eax+0x48]
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x50u)));  // 002018A7 mov ax, word ptr [ebx+0x50]
    if ((c.eax & 0xFFFF) == 0) goto loc_002018CB;  // 002018AE jz 0x002018CB
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002018CB;  // 002018B4 jz 0x002018CB
    c.esi = 0u;  // 002018B6 xor esi, esi
    SetLow16(c.esi, (c.eax & 0xFFFF));  // 002018B8 mov si, ax
    SetLow16(c.esi, (c.esi & 0xFFFF) >> 9u);  // 002018BB shr si, 0x09
    c.esi = c.esi - 1u;  // 002018BF dec esi
    c.esi = (c.esi & 0xFFFF);  // 002018C0 movzx esi, si
    c.esi = R32(c.edi + c.esi * 4 + 0x8u);  // 002018C3 mov esi, [edi+esi*4+0x08]
    if (c.esi != 0) goto loc_002018CF;  // 002018C9 jnz 0x002018CF
loc_002018CB:
    c.eax = 0u;  // 002018CB xor eax, eax
    goto loc_002018DC;  // 002018CD jmp 0x002018DC
loc_002018CF:
    c.edi = R32(c.esi + 0x10u);  // 002018CF mov edi, [esi+0x10]
    c.eax = c.eax & 0x1FFu;  // 002018D2 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002018D7 shl eax, 0x07
    c.eax = c.eax + c.edi;  // 002018DA add eax, edi
loc_002018DC:
    LoadSS(c, 0, R32(c.edx + 0x4Cu));  // 002018DC movss xmm0, dword ptr [edx+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x4Cu);  // 002018E1 subss xmm0, [eax+0x4C]
    c.xmm[5] = c.xmm[0];  // 002018E6 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 002018E9 mulss xmm5, xmm0
    c.xmm[0] = c.xmm[2];  // 002018ED movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002018F0 mulss xmm0, xmm2
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 002018F4 addss xmm5, xmm0
    c.xmm[0] = c.xmm[3];  // 002018F8 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002018FB mulss xmm0, xmm3
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 002018FF addss xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00201903 mulss xmm5, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 00201907 subss xmm1, xmm5
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0020190B movss [esp+0x14], xmm1
loc_00201911:
    c.ebp = Pop(c);  // 00201911 pop ebp
loc_00201912:
    c.edi = Pop(c);  // 00201912 pop edi
loc_00201913:
    x87_push(c, double(F(c.edx + 0x44u)));  // 00201913 fld [edx+0x44]
    c.esi = Pop(c);  // 00201916 pop esi
    { uint32_t ea = (uint32_t)(c.ecx + 0x1350u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00201917 fsub [ecx+0x1350]
    c.ebx = Pop(c);  // 0020191D pop ebx
    x87_push(c, double(F(c.edx + 0x48u)));  // 0020191E fld [edx+0x48]
    { uint32_t ea = (uint32_t)(c.ecx + 0x1354u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00201921 fsub [ecx+0x1354]
    x87_push(c, double(F(c.edx + 0x4Cu)));  // 00201927 fld [edx+0x4C]
    { uint32_t ea = (uint32_t)(c.ecx + 0x1358u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0020192A fsub [ecx+0x1358]
    { double v = ST(c, 0); x87_push(c, v); }  // 00201930 fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00201932 fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 00201934 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00201936 fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00201938 faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 0020193A fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 0020193C fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0020193E faddp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00201940 fadd [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00201944 fmul [esp]
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 00201947 fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00201949 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0020194B fstp st0
    c.esp = c.esp + 0xCu;  // 0020194D add esp, 0x0C
    return Ret(c);  // 00201950 ret
loc_00201951:
    x87_push(c, double(F(0x82EED0u)));  // 00201951 fld [0x0082EED0]
    c.esp = c.esp + 0xCu;  // 00201957 add esp, 0x0C
    return Ret(c);  // 0020195A ret
}

// Actor_AnimScripted_Start (002019D0)
// the anim scripted state's Start: the path cleared, the sentient's +0x5a cleared, +0x26c = 1; 0
void Actor_AnimScripted_Start(X86Context& c) {
    Push(c, c.ebx);  // 002019D0 push ebx
    Push(c, c.esi);  // 002019D1 push esi
    Push(c, c.edi);  // 002019D2 push edi
    c.edi = c.ecx;  // 002019D3 mov edi, ecx
    c.ebx = R32(c.edi);  // 002019D5 mov ebx, [edi]
    c.esi = c.edi + 0x3C0u;  // 002019D7 lea esi, [edi+0x3C0]
    c.ebx = c.ebx + 0x140u;  // 002019DD add ebx, 0x140
    CallAt(c, 0x001FEE70, 0x002019E8);  // 002019E3 call 0x001FEE70
    c.eax = 0u;  // 002019E8 xor eax, eax
    W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));  // 002019EA mov word ptr [esi+0x380], ax
    W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));  // 002019F1 mov word ptr [esi+0x382], ax
    c.ecx = R32(c.edi + 0x4u);  // 002019F8 mov ecx, [edi+0x04]
    W32(c.edi + 0x7C4u, c.eax);  // 002019FB mov [edi+0x7C4], eax
    W8(c.ecx + 0x5Au, uint8_t((c.eax & 0xFF)));  // 00201A01 mov byte ptr [ecx+0x5A], al
    W8(c.edi + 0x26Cu, uint8_t(0x1u));  // 00201A04 mov byte ptr [edi+0x26C], 0x01
    c.edi = Pop(c);  // 00201A0B pop edi
    c.esi = Pop(c);  // 00201A0C pop esi
    c.ebx = Pop(c);  // 00201A0D pop ebx
    return Ret(c);  // 00201A0E ret
}

// Actor_AnimMoveRun (00201A10)
// Actor_AnimRun when the actor is not moving (+0x1390), else the walk or run script by the speed (+0x2a0, +0x2a4)
// against 1 (0x00987bb8 / 0x00987be8, mode 7)
void Actor_AnimMoveRun(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(c.eax + 0x1390u);  // 00201A10 mov ecx, [eax+0x1390]
    if (c.ecx == 0) {  // 00201A18 jnz 0x00201A1F
        return Jump(c, 0x001FB640);  // 00201A1A jmp 0x001FB640
    }
    LoadSS(c, 1, R32(c.eax + 0x2A0u));  // 00201A1F movss xmm1, dword ptr [eax+0x2A0]
    LoadSS(c, 0, R32(c.eax + 0x2A4u));  // 00201A27 movss xmm0, dword ptr [eax+0x2A4]
    c.xmm[2] = c.xmm[1];  // 00201A2F movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00201A32 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00201A36 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00201A39 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00201A3D movss xmm0, dword ptr [0x0083EB20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00201A45 addss xmm2, xmm1
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.ecx = 0x987BB8u;  // 00201A4C mov ecx, 0x987BB8
    if (!(fa > fb)) {  // 00201A51 jnbe 0x00201A58
        c.ecx = 0x987BE8u;  // 00201A53 mov ecx, 0x987BE8
    }
    W32(c.eax + 0x254u, c.ecx);  // 00201A58 mov [eax+0x254], ecx
    W32(c.eax + 0x27Cu, 0x7u);  // 00201A5E mov dword ptr [eax+0x27C], 0x07
    W8(c.eax + 0x285u, uint8_t(0x0u));  // 00201A68 mov byte ptr [eax+0x285], 0x00
    return Ret(c, 0x4);  // 00201A6F ret 0x04
}

// Actor_AnimMoveWalk (00201A80)
// Actor_AnimWalk when the actor is not moving (+0x1390), else as Actor_AnimMoveRun
void Actor_AnimMoveWalk(X86Context& c) {
    float fa = 0, fb = 0;
    goto loc_00201A80;
loc_001FB6A0:
    c.ecx = R32(c.eax + 0x798u);  // 001FB6A0 mov ecx, [eax+0x798]
    c.edx = 0u;  // 001FB6A6 xor edx, edx
    if (c.ecx == c.edx) goto loc_001FB6D7;  // 001FB6AA jz 0x001FB6D7
    c.ecx = c.ecx - R32(0x98540Cu);  // 001FB6AC sub ecx, [0x0098540C]
    if (int32_t(c.ecx) >= int32_t(0xC8u)) goto loc_001FB6D7;  // 001FB6B8 jnl 0x001FB6D7
    c.ecx = R32(c.esp + 0x4u);  // 001FB6BA mov ecx, [esp+0x04]
    W32(c.eax + 0x254u, c.ecx);  // 001FB6BE mov [eax+0x254], ecx
    W32(c.eax + 0x27Cu, 0x1u);  // 001FB6C4 mov dword ptr [eax+0x27C], 0x01
    W8(c.eax + 0x285u, uint8_t((c.edx & 0xFF)));  // 001FB6CE mov byte ptr [eax+0x285], dl
    return Ret(c, 0x4);  // 001FB6D4 ret 0x04
loc_001FB6D7:
    W32(c.eax + 0x254u, 0x987BE8u);  // 001FB6D7 mov dword ptr [eax+0x254], 0x987BE8
    W32(c.eax + 0x27Cu, 0x1u);  // 001FB6E1 mov dword ptr [eax+0x27C], 0x01
    W8(c.eax + 0x285u, uint8_t((c.edx & 0xFF)));  // 001FB6EB mov byte ptr [eax+0x285], dl
    return Ret(c, 0x4);  // 001FB6F1 ret 0x04
loc_00201A80:
    c.ecx = R32(c.eax + 0x1390u);  // 00201A80 mov ecx, [eax+0x1390]
    if (c.ecx == 0) {  // 00201A88 jnz 0x00201A8F
        goto loc_001FB6A0;  // 00201A8A jmp 0x001FB6A0
    }
    LoadSS(c, 1, R32(c.eax + 0x2A0u));  // 00201A8F movss xmm1, dword ptr [eax+0x2A0]
    LoadSS(c, 0, R32(c.eax + 0x2A4u));  // 00201A97 movss xmm0, dword ptr [eax+0x2A4]
    c.xmm[2] = c.xmm[1];  // 00201A9F movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00201AA2 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00201AA6 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00201AA9 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00201AAD movss xmm0, dword ptr [0x0083EB20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00201AB5 addss xmm2, xmm1
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.ecx = 0x987BB8u;  // 00201ABC mov ecx, 0x987BB8
    if (!(fa > fb)) {  // 00201AC1 jnbe 0x00201AC8
        c.ecx = 0x987BE8u;  // 00201AC3 mov ecx, 0x987BE8
    }
    W32(c.eax + 0x254u, c.ecx);  // 00201AC8 mov [eax+0x254], ecx
    W32(c.eax + 0x27Cu, 0x7u);  // 00201ACE mov dword ptr [eax+0x27C], 0x07
    W8(c.eax + 0x285u, uint8_t(0x0u));  // 00201AD8 mov byte ptr [eax+0x285], 0x00
    return Ret(c, 0x4);  // 00201ADF ret 0x04
}

// Actor_ReleaseLinkedObjects (00201AF0)
// the actor's linked objects released: the callback object (+0x250) told through its +0xc with the entity's owner
// handle (+0x224); the object of the handle +0x24c (table 0x008dd228, 8 bytes each, index in the low byte) flagged
// 8, 0x40 and 4 (+0x10) and the handle cleared; so are the objects of the entity's +0x230 list. eax as the game
// leaves it
void Actor_ReleaseLinkedObjects(X86Context& c) {
    c.eax = R32(c.esi + 0x250u);  // 00201AF0 mov eax, [esi+0x250]
    if (c.eax == 0) goto loc_00201B1A;  // 00201AF8 jz 0x00201B1A
    c.ecx = R32(c.eax + 0xCu);  // 00201AFA mov ecx, [eax+0x0C]
    if (c.ecx == 0) goto loc_00201B1A;  // 00201AFF jz 0x00201B1A
    Push(c, c.ecx);  // 00201B01 push ecx
    c.ecx = R32(c.esi);  // 00201B02 mov ecx, [esi]
    c.edx = R32(c.ecx + 0x224u);  // 00201B04 mov edx, [ecx+0x224]
    c.eax = c.esp;  // 00201B0A mov eax, esp
    W32(c.eax, c.edx);  // 00201B0C mov [eax], edx
    c.eax = R32(c.esi + 0x250u);  // 00201B0E mov eax, [esi+0x250]
    CallAt(c, R32(c.eax + 0xCu), 0x00201B17);  // 00201B14 call [eax+0x0C]
    c.esp = c.esp + 0x4u;  // 00201B17 add esp, 0x04
loc_00201B1A:
    c.eax = R32(c.esi + 0x24Cu);  // 00201B1A mov eax, [esi+0x24C]
    if (c.eax == 0) goto loc_00201B70;  // 00201B22 jz 0x00201B70
    c.ecx = c.eax;  // 00201B24 mov ecx, eax
    c.ecx = c.ecx & 0xFFu;  // 00201B26 and ecx, 0xFF
    if (int32_t(c.ecx) >= int32_t(0x100u)) goto loc_00201B66;  // 00201B32 jnl 0x00201B66
    c.edx = R32(c.ecx * 8 + 0x8DD22Cu);  // 00201B34 mov edx, [ecx*8+0x8DD22C]
    c.eax = c.eax >> 8u;  // 00201B3B shr eax, 0x08
    if (c.eax != c.edx) goto loc_00201B66;  // 00201B40 jnz 0x00201B66
    c.ecx = R32(c.ecx * 8 + 0x8DD228u);  // 00201B42 mov ecx, [ecx*8+0x8DD228]
    if (c.ecx == 0) goto loc_00201B66;  // 00201B4B jz 0x00201B66
    c.eax = R32(c.ecx + 0x10u);  // 00201B4D mov eax, [ecx+0x10]
    c.eax = c.eax | 0x8u;  // 00201B50 or eax, 0x08
    c.edx = c.eax;  // 00201B53 mov edx, eax
    W32(c.ecx + 0x10u, c.eax);  // 00201B55 mov [ecx+0x10], eax
    c.edx = c.edx | 0x40u;  // 00201B58 or edx, 0x40
    c.eax = c.edx;  // 00201B5B mov eax, edx
    c.eax = c.eax | 0x4u;  // 00201B5D or eax, 0x04
    W32(c.ecx + 0x10u, c.edx);  // 00201B60 mov [ecx+0x10], edx
    W32(c.ecx + 0x10u, c.eax);  // 00201B63 mov [ecx+0x10], eax
loc_00201B66:
    W32(c.esi + 0x24Cu, 0x0u);  // 00201B66 mov dword ptr [esi+0x24C], 0x00
loc_00201B70:
    c.ecx = R32(c.esi);  // 00201B70 mov ecx, [esi]
    c.ecx = R32(c.ecx + 0x230u);  // 00201B72 mov ecx, [ecx+0x230]
    if (c.ecx != 0) {  // 00201B7A jz 0x00201B81
        goto loc_0029ABA0;  // 00201B7C jmp 0x0029ABA0
    }
    return Ret(c);  // 00201B81 ret
loc_0029ABA0:
    c.eax = R32(c.ecx + 0x20u);  // 0029ABA0 mov eax, [ecx+0x20]
    if (c.eax != 0) {  // 0029ABA5 jz 0x0029ABAB
        c.edx = R32(c.eax);  // 0029ABA7 mov edx, [eax]
        goto loc_0029ABAD;  // 0029ABA9 jmp 0x0029ABAD
    }
    c.edx = 0u;  // 0029ABAB xor edx, edx
loc_0029ABAD:
    c.ecx = c.ecx + 0x24u;  // 0029ABAD add ecx, 0x24
    if (c.eax == c.ecx) goto loc_0029AC10;  // 0029ABB2 jz 0x0029AC10
    if (c.edx == 0) goto loc_0029AC10;  // 0029ABB6 jz 0x0029AC10
    Push(c, c.ebp);  // 0029ABB8 push ebp
    // 0029ABB9 lea esp, [esp] (filler)
loc_0029ABC0:
    c.ecx = R32(c.eax + 0x8u);  // 0029ABC0 mov ecx, [eax+0x08]
    c.eax = c.ecx;  // 0029ABC3 mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 0029ABC5 and eax, 0xFF
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0029AC03;  // 0029ABCF jnl 0x0029AC03
    c.ebp = R32(c.eax * 8 + 0x8DD22Cu);  // 0029ABD1 mov ebp, [eax*8+0x8DD22C]
    c.ecx = c.ecx >> 8u;  // 0029ABD8 shr ecx, 0x08
    if (c.ecx != c.ebp) goto loc_0029AC03;  // 0029ABDD jnz 0x0029AC03
    c.eax = R32(c.eax * 8 + 0x8DD228u);  // 0029ABDF mov eax, [eax*8+0x8DD228]
    if (c.eax == 0) goto loc_0029AC03;  // 0029ABE8 jz 0x0029AC03
    c.ecx = R32(c.eax + 0x10u);  // 0029ABEA mov ecx, [eax+0x10]
    c.ecx = c.ecx | 0x8u;  // 0029ABED or ecx, 0x08
    c.ebp = c.ecx;  // 0029ABF0 mov ebp, ecx
    W32(c.eax + 0x10u, c.ecx);  // 0029ABF2 mov [eax+0x10], ecx
    c.ebp = c.ebp | 0x40u;  // 0029ABF5 or ebp, 0x40
    c.ecx = c.ebp;  // 0029ABF8 mov ecx, ebp
    c.ecx = c.ecx | 0x4u;  // 0029ABFA or ecx, 0x04
    W32(c.eax + 0x10u, c.ebp);  // 0029ABFD mov [eax+0x10], ebp
    W32(c.eax + 0x10u, c.ecx);  // 0029AC00 mov [eax+0x10], ecx
loc_0029AC03:
    if (c.edx != 0) {  // 0029AC05 jz 0x0029AC0F
        c.eax = c.edx;  // 0029AC07 mov eax, edx
        c.edx = R32(c.edx);  // 0029AC09 mov edx, [edx]
        if (c.edx != 0) goto loc_0029ABC0;  // 0029AC0D jnz 0x0029ABC0
    }
    c.ebp = Pop(c);  // 0029AC0F pop ebp
loc_0029AC10:
    return Ret(c);  // 0029AC10 ret
}

// Actor_UpdateYaw (00201B90)
// turns the actor's entity toward its desired yaw (+0x14c on a node, else +0x138, kept at +0x154) by at most the
// turn rate (0x0083ec44, or 0x00830c08 while a timed turn of +0x19c/+0x1a0 runs) times the frame time; the yaw goes
// through a 16-bit angle; eax and xmm0..xmm3 as the game leaves them
void Actor_UpdateYaw(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x8u;  // 00201B90 sub esp, 0x08
    Push(c, c.esi);  // 00201B93 push esi
    c.esi = c.eax;  // 00201B94 mov esi, eax
    c.eax = R32(c.esi + 0x140u);  // 00201B96 mov eax, [esi+0x140]
    if (c.eax != 0) {  // 00201B9E jz 0x00201BAE
        c.eax = R32(c.esi + 0x14Cu);  // 00201BA0 mov eax, [esi+0x14C]
        W32(c.esi + 0x154u, c.eax);  // 00201BA6 mov [esi+0x154], eax
        goto loc_00201BBA;  // 00201BAC jmp 0x00201BBA
    }
    c.ecx = R32(c.esi + 0x138u);  // 00201BAE mov ecx, [esi+0x138]
    W32(c.esi + 0x154u, c.ecx);  // 00201BB4 mov [esi+0x154], ecx
loc_00201BBA:
    c.edx = R32(c.esi);  // 00201BBA mov edx, [esi]
    c.ecx = R32(c.esi + 0x154u);  // 00201BBC mov ecx, [esi+0x154]
    c.eax = R32(c.edx + 0x154u);  // 00201BC2 mov eax, [edx+0x154]
    W32(c.esp + 0x4u, c.ecx);  // 00201BC8 mov [esp+0x04], ecx
    x87_push(c, double(F(c.esp + 0x4u)));  // 00201BCC fld [esp+0x04]
    W32(c.esp + 0x8u, c.eax);  // 00201BD0 mov [esp+0x08], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00201BD4 fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 00201BD8 fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x00201BE3);  // 00201BDE call 0x0033ACDA
    FstpF(c, c.esp + 0x8u);  // 00201BE3 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00201BE7 fld [esp+0x08]
    LoadSS(c, 0, R32(0x83EBCCu));  // 00201BEB movss xmm0, dword ptr [0x0083EBCC]
    FstpF(c, c.esp + 0x4u);  // 00201BF3 fstp [esp+0x04]
    x87_push(c, double(F(0x83EB60u)));  // 00201BF7 fld [0x0083EB60]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00201BFD movss xmm1, dword ptr [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00201C03 fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00201C07 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00201C09 fstp st0
    if (da > db) {  // 00201C0B jbe 0x00201C11
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00201C0D subss xmm1, xmm0
    }
    LoadSS(c, 2, R32(0x83EBD0u));  // 00201C11 movss xmm2, dword ptr [0x0083EBD0]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 00201C1C jbe 0x00201C22
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00201C1E addss xmm1, xmm0
    }
    c.ecx = R32(c.esi + 0x19Cu);  // 00201C22 mov ecx, [esi+0x19C]
    if (c.ecx == 0) goto loc_00201C56;  // 00201C2A jz 0x00201C56
    c.eax = R32(c.esi + 0x198u);  // 00201C2C mov eax, [esi+0x198]
    if (c.eax != 0) goto loc_00201C56;  // 00201C34 jnz 0x00201C56
    c.eax = R32(c.esi + 0x1A0u);  // 00201C36 mov eax, [esi+0x1A0]
    if (c.eax == 0) goto loc_00201C89;  // 00201C3E jz 0x00201C89
    if (int32_t(c.eax) >= 0) goto loc_00201C75;  // 00201C40 jnl 0x00201C75
    c.ecx = c.ecx - c.eax;  // 00201C42 sub ecx, eax
    if (int32_t(c.ecx) >= int32_t(R32(0x98540Cu))) goto loc_00201C89;  // 00201C4A jnl 0x00201C89
    W32(c.esi + 0x19Cu, 0x0u);  // 00201C4C mov dword ptr [esi+0x19C], 0x00
loc_00201C56:
    LoadSS(c, 2, R32(0x83EC44u));  // 00201C56 movss xmm2, dword ptr [0x0083EC44]
loc_00201C5E:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x10u)));  // 00201C5E cvtsi2ss xmm0, [esp+0x10]
    c.xmm[3] = X86Xmm{};  // 00201C64 xorps xmm3, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00201C67 mulss xmm0, xmm2
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00201C93;  // 00201C6E jbe 0x00201C93
    c.xmm[1] = c.xmm[0];  // 00201C70 movaps xmm1, xmm0
    goto loc_00201CA2;  // 00201C73 jmp 0x00201CA2
loc_00201C75:
    c.eax = c.eax + c.ecx;  // 00201C75 add eax, ecx
    if (int32_t(c.eax) >= int32_t(R32(0x98540Cu))) goto loc_00201C89;  // 00201C7D jnl 0x00201C89
    W32(c.esi + 0x1A0u, 0x0u);  // 00201C7F mov dword ptr [esi+0x1A0], 0x00
loc_00201C89:
    LoadSS(c, 2, R32(0x830C08u));  // 00201C89 movss xmm2, dword ptr [0x00830C08]
    goto loc_00201C5E;  // 00201C91 jmp 0x00201C5E
loc_00201C93:
    c.xmm[2] = c.xmm[3];  // 00201C93 movaps xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00201C96 subss xmm2, xmm0
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_00201CA2;  // 00201C9D jbe 0x00201CA2
    c.xmm[1] = c.xmm[2];  // 00201C9F movaps xmm1, xmm2
loc_00201CA2:
    c.esi = R32(c.esi);  // 00201CA2 mov esi, [esi]
    LoadSS(c, 0, R32(c.esi + 0x154u));  // 00201CA4 movss xmm0, dword ptr [esi+0x154]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00201CAC addss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 00201CB0 mulss xmm0, [0x0083EBD8]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00201CB8 cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 00201CBC and edx, 0xFFFF
    W32(c.esi + 0x150u, c.xmm[3].u[0]);  // 00201CC2 movss [esi+0x150], xmm3
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00201CCA cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 00201CCE mulss xmm0, [0x0083EBD4]
    W32(c.esi + 0x154u, c.xmm[0].u[0]);  // 00201CD6 movss [esi+0x154], xmm0
    W32(c.esi + 0x158u, c.xmm[3].u[0]);  // 00201CDE movss [esi+0x158], xmm3
    c.esi = Pop(c);  // 00201CE6 pop esi
    c.esp = c.esp + 0x8u;  // 00201CE7 add esp, 0x08
    return Ret(c, 0x4);  // 00201CEA ret 0x04
}

// Actor_TrimPathAtGoal (00201CF0)
// the actor's path is dropped unless it still ends at the sentient's goal (0x200e90: the goal +0xc, its radius +0x18
// in xmm4, height 80); 0 when dropped, else what the check gave
void Actor_TrimPathAtGoal(X86Context& c) {
    c.eax = R32(c.edi + 0x4u);  // 00201CF0 mov eax, [edi+0x04]
    LoadSS(c, 4, R32(c.eax + 0x18u));  // 00201CF3 movss xmm4, dword ptr [eax+0x18]
    Push(c, c.esi);  // 00201CF8 push esi
    c.esi = c.edi + 0x3C0u;  // 00201CF9 lea esi, [edi+0x3C0]
    c.edx = c.eax + 0xCu;  // 00201CFF lea edx, [eax+0x0C]
    Push(c, 0x42A00000u);  // 00201D02 push 0x42A00000
    c.eax = c.esi;  // 00201D07 mov eax, esi
    CallAt(c, 0x00200E90, 0x00201D0E);  // 00201D09 call 0x00200E90
    if (c.eax == 0) {  // 00201D10 jnz 0x00201D37
        Push(c, c.ebx);  // 00201D12 push ebx
        c.ebx = R32(c.edi);  // 00201D13 mov ebx, [edi]
        c.ebx = c.ebx + 0x140u;  // 00201D15 add ebx, 0x140
        CallAt(c, 0x001FEE70, 0x00201D20);  // 00201D1B call 0x001FEE70
        c.eax = 0u;  // 00201D20 xor eax, eax
        W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));  // 00201D22 mov word ptr [esi+0x380], ax
        W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));  // 00201D29 mov word ptr [esi+0x382], ax
        W32(c.edi + 0x7C4u, c.eax);  // 00201D30 mov [edi+0x7C4], eax
        c.ebx = Pop(c);  // 00201D36 pop ebx
    }
    c.esi = Pop(c);  // 00201D37 pop esi
    return Ret(c);  // 00201D38 ret
}

// Actor_IsAtClaimedNode (00201D40)
// the actor is at its claimed node: flag +0x140, or within the height (0x0083eb6c, squared) and the radius
// (0x0083100c, squared) of the node's origin (+0x44)
void Actor_IsAtClaimedNode(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edx + 0x140u);  // 00201D40 mov eax, [edx+0x140]
    if (c.eax != 0) {  // 00201D48 jz 0x00201D50
        c.eax = 0x1u;  // 00201D4A mov eax, 0x01
        return Ret(c);  // 00201D4F ret
    }
    c.eax = R32(c.edx + 0x4u);  // 00201D50 mov eax, [edx+0x04]
    c.eax = c.eax + 0x48u;  // 00201D53 add eax, 0x48
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 00201D56 mov ax, word ptr [eax]
    ua = (c.eax & 0xFFFF);
    Push(c, c.esi);  // 00201D5C push esi
    if (ua == 0) goto loc_00201DFA;  // 00201D5D jz 0x00201DFA
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_00201DFA;  // 00201D67 jz 0x00201DFA
    c.esi = R32(0x95F4F4u);  // 00201D6D mov esi, [0x0095F4F4]
    c.ecx = 0u;  // 00201D73 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 00201D75 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 00201D78 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 00201D7C dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 00201D7D movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 00201D80 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == 0) goto loc_00201DFA;  // 00201D86 jz 0x00201DFA
    c.esi = R32(c.ecx + 0x10u);  // 00201D88 mov esi, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 00201D8B and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00201D90 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 00201D93 add eax, esi
    if (c.eax == 0) goto loc_00201DFA;  // 00201D95 jz 0x00201DFA
    c.ecx = R32(c.edx);  // 00201D97 mov ecx, [edx]
    LoadSS(c, 0, R32(c.eax + 0x4Cu));  // 00201D99 movss xmm0, dword ptr [eax+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x148u);  // 00201D9E subss xmm0, [ecx+0x148]
    c.xmm[1] = c.xmm[0];  // 00201DA6 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00201DA9 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB6Cu));  // 00201DAD movss xmm0, dword ptr [0x0083EB6C]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_00201DFA;  // 00201DB8 jbe 0x00201DFA
    LoadSS(c, 1, R32(c.ecx + 0x144u));  // 00201DBA movss xmm1, dword ptr [ecx+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x48u);  // 00201DC2 subss xmm1, [eax+0x48]
    LoadSS(c, 0, R32(c.ecx + 0x140u));  // 00201DC7 movss xmm0, dword ptr [ecx+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x44u);  // 00201DCF subss xmm0, [eax+0x44]
    c.xmm[2] = c.xmm[1];  // 00201DD4 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00201DD7 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00201DDB movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00201DDE mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83100Cu));  // 00201DE2 movss xmm0, dword ptr [0x0083100C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00201DEA addss xmm2, xmm1
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_00201DFA;  // 00201DF1 jbe 0x00201DFA
    c.eax = 0x1u;  // 00201DF3 mov eax, 0x01
    c.esi = Pop(c);  // 00201DF8 pop esi
    return Ret(c);  // 00201DF9 ret
loc_00201DFA:
    c.eax = 0u;  // 00201DFA xor eax, eax
    c.esi = Pop(c);  // 00201DFC pop esi
    return Ret(c);  // 00201DFD ret
}

// Actor_GetGoalRadius (00201E90)
// the goal radius the actor keeps to (returned in xmm0): with an enemy (+0x3c of its sentient) outside state 5,
// the sentient's goal radius (+0x18; with +0x1390 set, 0x0083ee38 when not above it); else 0x0083eb24 when the
// entity it is sent to (+8) is a sentient not of the enemy team, its goal node (+0x50) is valid and +0x7de is 0;
// else the goal radius with mode 1, +0x79c otherwise. esp and esi are the game's at entry (the enemy-team table is
// read from the game's stack, as the game does); eax as the game leaves it
void Actor_GetGoalRadius(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 00201E90 sub esp, 0x14
    Push(c, c.esi);  // 00201E93 push esi
    c.esi = R32(c.edi + 0x4u);  // 00201E94 mov esi, [edi+0x04]
    c.eax = R32(c.esi + 0x3Cu);  // 00201E97 mov eax, [esi+0x3C]
    if (c.eax == 0) goto loc_00201ED3;  // 00201E9C jz 0x00201ED3
    if (R32(c.edi + 0xA4u) == 0x5u) goto loc_00201ED3;  // 00201EA5 jz 0x00201ED3
    c.eax = R32(c.edi + 0x1390u);  // 00201EA7 mov eax, [edi+0x1390]
    if (c.eax == 0) goto loc_00201EC7;  // 00201EAF jz 0x00201EC7
    LoadSS(c, 1, R32(c.esi + 0x18u));  // 00201EB1 movss xmm1, dword ptr [esi+0x18]
    LoadSS(c, 0, R32(0x83EE38u));  // 00201EB6 movss xmm0, dword ptr [0x0083EE38]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00201F4C;  // 00201EC1 jbe 0x00201F4C
loc_00201EC7:
    LoadSS(c, 0, R32(c.esi + 0x18u));  // 00201EC7 movss xmm0, dword ptr [esi+0x18]
    c.esi = Pop(c);  // 00201ECC pop esi
    c.esp = c.esp + 0x14u;  // 00201ECD add esp, 0x14
    return Ret(c, 0x4);  // 00201ED0 ret 0x04
loc_00201ED3:
    c.eax = R32(c.esi + 0x8u);  // 00201ED3 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_00201F3D;  // 00201ED8 jz 0x00201F3D
    c.eax = R32(c.eax + 0x244u);  // 00201EDA mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_00201F3D;  // 00201EE2 jz 0x00201F3D
    c.ecx = R32(c.esi + 0x4u);  // 00201EE4 mov ecx, [esi+0x04]
    c.edx = R32(c.eax + 0x4u);  // 00201EE7 mov edx, [eax+0x04]
    W32(c.esp + 0x4u, 0x0u);  // 00201EEA mov dword ptr [esp+0x04], 0x00
    W32(c.esp + 0x8u, 0x2u);  // 00201EF2 mov dword ptr [esp+0x08], 0x02
    W32(c.esp + 0xCu, 0x1u);  // 00201EFA mov dword ptr [esp+0x0C], 0x01
    W32(c.esp + 0x10u, 0x0u);  // 00201F02 mov dword ptr [esp+0x10], 0x00
    W32(c.esp + 0x14u, 0x0u);  // 00201F0A mov dword ptr [esp+0x14], 0x00
    if (c.edx == R32(c.esp + c.ecx * 4 + 0x4u)) goto loc_00201F3D;  // 00201F16 jz 0x00201F3D
    c.eax = c.esi + 0x50u;  // 00201F18 lea eax, [esi+0x50]
    CallAt(c, 0x00014480, 0x00201F20);  // 00201F1B call 0x00014480
    if ((c.eax & 0xFF) == 0) goto loc_00201F3D;  // 00201F22 jz 0x00201F3D
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x7DEu)));  // 00201F24 mov al, byte ptr [edi+0x7DE]
    if ((c.eax & 0xFF) != 0) goto loc_00201F3D;  // 00201F2C jnz 0x00201F3D
    LoadSS(c, 0, R32(0x83EB24u));  // 00201F2E movss xmm0, dword ptr [0x0083EB24]
    c.esi = Pop(c);  // 00201F36 pop esi
    c.esp = c.esp + 0x14u;  // 00201F37 add esp, 0x14
    return Ret(c, 0x4);  // 00201F3A ret 0x04
loc_00201F3D:
    if (R32(c.esp + 0x1Cu) == 0x1u) goto loc_00201EC7;  // 00201F42 jz 0x00201EC7
    LoadSS(c, 0, R32(c.edi + 0x79Cu));  // 00201F44 movss xmm0, dword ptr [edi+0x79C]
loc_00201F4C:
    c.esi = Pop(c);  // 00201F4C pop esi
    c.esp = c.esp + 0x14u;  // 00201F4D add esp, 0x14
    return Ret(c, 0x4);  // 00201F50 ret 0x04
}

// Actor_IsAwayFromNode (00201F60)
// the actor's entity is not on the node, the sentient's claimed node (+0x48), and is 0x0083ecf4 or more from it
// (squared, by the node's origin +0x44); xmm0 as the game leaves it
void Actor_IsAwayFromNode(X86Context& c) {
    c.eax = R32(c.ecx + 0x4u);  // 00201F60 mov eax, [ecx+0x04]
    c.eax = c.eax + 0x48u;  // 00201F63 add eax, 0x48
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 00201F66 mov ax, word ptr [eax]
    if ((c.eax & 0xFFFF) != 0) {  // 00201F6C jz 0x00201F74
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_00201F78;  // 00201F72 jnz 0x00201F78
    }
    c.eax = 0u;  // 00201F74 xor eax, eax
    goto loc_00201FA8;  // 00201F76 jmp 0x00201FA8
loc_00201F78:
    Push(c, c.esi);  // 00201F78 push esi
    c.esi = 0u;  // 00201F79 xor esi, esi
    SetLow16(c.esi, (c.eax & 0xFFFF));  // 00201F7B mov si, ax
    SetLow16(c.esi, (c.esi & 0xFFFF) >> 9u);  // 00201F7E shr si, 0x09
    Push(c, c.edi);  // 00201F82 push edi
    c.edi = R32(0x95F4F4u);  // 00201F83 mov edi, [0x0095F4F4]
    c.esi = c.esi - 1u;  // 00201F89 dec esi
    c.esi = (c.esi & 0xFFFF);  // 00201F8A movzx esi, si
    c.esi = R32(c.edi + c.esi * 4 + 0x8u);  // 00201F8D mov esi, [edi+esi*4+0x08]
    if (c.esi == 0) {  // 00201F93 jnz 0x00201F99
        c.eax = 0u;  // 00201F95 xor eax, eax
        goto loc_00201FA6;  // 00201F97 jmp 0x00201FA6
    }
    c.edi = R32(c.esi + 0x10u);  // 00201F99 mov edi, [esi+0x10]
    c.eax = c.eax & 0x1FFu;  // 00201F9C and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00201FA1 shl eax, 0x07
    c.eax = c.eax + c.edi;  // 00201FA4 add eax, edi
loc_00201FA6:
    c.edi = Pop(c);  // 00201FA6 pop edi
    c.esi = Pop(c);  // 00201FA7 pop esi
loc_00201FA8:
    if (c.edx != c.eax) {  // 00201FAA jz 0x00201FFF
        c.eax = R32(c.ecx);  // 00201FAC mov eax, [ecx]
        LoadSS(c, 2, R32(c.eax + 0x148u));  // 00201FAE movss xmm2, dword ptr [eax+0x148]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edx + 0x4Cu);  // 00201FB6 subss xmm2, [edx+0x4C]
        LoadSS(c, 1, R32(c.eax + 0x144u));  // 00201FBB movss xmm1, dword ptr [eax+0x144]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edx + 0x48u);  // 00201FC3 subss xmm1, [edx+0x48]
        LoadSS(c, 0, R32(c.eax + 0x140u));  // 00201FC8 movss xmm0, dword ptr [eax+0x140]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + 0x44u);  // 00201FD0 subss xmm0, [edx+0x44]
        c.xmm[3] = c.xmm[2];  // 00201FD5 movaps xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00201FD8 mulss xmm3, xmm2
        c.xmm[2] = c.xmm[1];  // 00201FDC movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00201FDF mulss xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 00201FE3 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00201FE6 mulss xmm1, xmm0
        LoadSS(c, 0, R32(0x83ECF4u));  // 00201FEA movss xmm0, dword ptr [0x0083ECF4]
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00201FF2 addss xmm3, xmm2
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00201FF6 addss xmm3, xmm1
        if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_00202002;  // 00201FFD jbe 0x00202002
    }
    c.eax = 0u;  // 00201FFF xor eax, eax
    return Ret(c);  // 00202001 ret
loc_00202002:
    c.eax = 0x1u;  // 00202002 mov eax, 0x01
    return Ret(c);  // 00202007 ret
}

// Actor_AskActorsToMoveAside (00202010)
// asks the other live actors (+0x1360 >= 0, not the one at +0x1390) standing within sqrt(0x0083ee3c) of the
// actor's goal point (+0x290) but not that close to the actor's own entity to move aside: each one's +0x1390 gets
// this actor's entity unless it already has one. 1 in eax when none was asked; xmm0..xmm3 as the game leaves them
void Actor_AskActorsToMoveAside(X86Context& c) {
    LoadSS(c, 0, R32(0x83EE3Cu));  // 00202010 movss xmm0, dword ptr [0x0083EE3C]
    Push(c, c.ebx);  // 00202018 push ebx
    Push(c, c.esi);  // 00202019 push esi
    Push(c, c.edi);  // 0020201A push edi
    c.eax = 0x1u;  // 0020201B mov eax, 0x01
    c.ebx = 0x985388u;  // 00202020 mov ebx, 0x985388
loc_00202025:
    c.esi = R32(c.ebx - 0x4u);  // 00202025 mov esi, [ebx-0x04]
    if (c.esi == 0) goto loc_002020D6;  // 0020202A jz 0x002020D6
    c.edx = R32(c.esi + 0x1360u);  // 00202030 mov edx, [esi+0x1360]
    if (int32_t(c.edx) < 0) goto loc_002020D6;  // 00202038 jl 0x002020D6
    if (c.esi == c.ecx) goto loc_002020D6;  // 00202040 jz 0x002020D6
    c.edx = R32(c.esi);  // 00202046 mov edx, [esi]
    if (c.edx == R32(c.ecx + 0x1390u)) goto loc_002020D6;  // 0020204E jz 0x002020D6
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 00202054 movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x294u);  // 0020205C subss xmm2, [ecx+0x294]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 00202064 movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x290u);  // 0020206C subss xmm1, [ecx+0x290]
    c.xmm[3] = c.xmm[2];  // 00202074 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202077 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 0020207B movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0020207E mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202082 addss xmm3, xmm2
    if (c.xmm[3].f[0] >= c.xmm[0].f[0]) goto loc_002020D6;  // 00202089 jnb 0x002020D6
    c.edi = R32(c.ecx);  // 0020208B mov edi, [ecx]
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 0020208D movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x144u);  // 00202095 subss xmm2, [edi+0x144]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 0020209D movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x140u);  // 002020A5 subss xmm1, [edi+0x140]
    c.xmm[3] = c.xmm[2];  // 002020AD movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002020B0 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002020B4 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002020B7 mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002020BB addss xmm3, xmm2
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) goto loc_002020D6;  // 002020C2 jnbe 0x002020D6
    c.eax = R32(c.esi + 0x1390u);  // 002020C4 mov eax, [esi+0x1390]
    if (c.eax == 0) {  // 002020CC jnz 0x002020D4
        W32(c.esi + 0x1390u, c.edi);  // 002020CE mov [esi+0x1390], edi
    }
    c.eax = 0u;  // 002020D4 xor eax, eax
loc_002020D6:
    c.esi = R32(c.ebx);  // 002020D6 mov esi, [ebx]
    if (c.esi == 0) goto loc_00202186;  // 002020DA jz 0x00202186
    c.edx = R32(c.esi + 0x1360u);  // 002020E0 mov edx, [esi+0x1360]
    if (int32_t(c.edx) < 0) goto loc_00202186;  // 002020E8 jl 0x00202186
    if (c.esi == c.ecx) goto loc_00202186;  // 002020F0 jz 0x00202186
    c.edx = R32(c.esi);  // 002020F6 mov edx, [esi]
    if (c.edx == R32(c.ecx + 0x1390u)) goto loc_00202186;  // 002020FE jz 0x00202186
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 00202104 movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x294u);  // 0020210C subss xmm2, [ecx+0x294]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 00202114 movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x290u);  // 0020211C subss xmm1, [ecx+0x290]
    c.xmm[3] = c.xmm[2];  // 00202124 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202127 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 0020212B movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0020212E mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202132 addss xmm3, xmm2
    if (c.xmm[3].f[0] >= c.xmm[0].f[0]) goto loc_00202186;  // 00202139 jnb 0x00202186
    c.edi = R32(c.ecx);  // 0020213B mov edi, [ecx]
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 0020213D movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x144u);  // 00202145 subss xmm2, [edi+0x144]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 0020214D movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x140u);  // 00202155 subss xmm1, [edi+0x140]
    c.xmm[3] = c.xmm[2];  // 0020215D movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202160 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 00202164 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00202167 mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0020216B addss xmm3, xmm2
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) goto loc_00202186;  // 00202172 jnbe 0x00202186
    c.eax = R32(c.esi + 0x1390u);  // 00202174 mov eax, [esi+0x1390]
    if (c.eax == 0) {  // 0020217C jnz 0x00202184
        W32(c.esi + 0x1390u, c.edi);  // 0020217E mov [esi+0x1390], edi
    }
    c.eax = 0u;  // 00202184 xor eax, eax
loc_00202186:
    c.esi = R32(c.ebx + 0x4u);  // 00202186 mov esi, [ebx+0x04]
    if (c.esi == 0) goto loc_00202237;  // 0020218B jz 0x00202237
    c.edx = R32(c.esi + 0x1360u);  // 00202191 mov edx, [esi+0x1360]
    if (int32_t(c.edx) < 0) goto loc_00202237;  // 00202199 jl 0x00202237
    if (c.esi == c.ecx) goto loc_00202237;  // 002021A1 jz 0x00202237
    c.edx = R32(c.esi);  // 002021A7 mov edx, [esi]
    if (c.edx == R32(c.ecx + 0x1390u)) goto loc_00202237;  // 002021AF jz 0x00202237
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 002021B5 movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x294u);  // 002021BD subss xmm2, [ecx+0x294]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 002021C5 movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x290u);  // 002021CD subss xmm1, [ecx+0x290]
    c.xmm[3] = c.xmm[2];  // 002021D5 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002021D8 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002021DC movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002021DF mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002021E3 addss xmm3, xmm2
    if (c.xmm[3].f[0] >= c.xmm[0].f[0]) goto loc_00202237;  // 002021EA jnb 0x00202237
    c.edi = R32(c.ecx);  // 002021EC mov edi, [ecx]
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 002021EE movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x144u);  // 002021F6 subss xmm2, [edi+0x144]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 002021FE movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x140u);  // 00202206 subss xmm1, [edi+0x140]
    c.xmm[3] = c.xmm[2];  // 0020220E movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202211 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 00202215 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00202218 mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0020221C addss xmm3, xmm2
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) goto loc_00202237;  // 00202223 jnbe 0x00202237
    c.eax = R32(c.esi + 0x1390u);  // 00202225 mov eax, [esi+0x1390]
    if (c.eax == 0) {  // 0020222D jnz 0x00202235
        W32(c.esi + 0x1390u, c.edi);  // 0020222F mov [esi+0x1390], edi
    }
    c.eax = 0u;  // 00202235 xor eax, eax
loc_00202237:
    c.esi = R32(c.ebx + 0x8u);  // 00202237 mov esi, [ebx+0x08]
    if (c.esi == 0) goto loc_002022E8;  // 0020223C jz 0x002022E8
    c.edx = R32(c.esi + 0x1360u);  // 00202242 mov edx, [esi+0x1360]
    if (int32_t(c.edx) < 0) goto loc_002022E8;  // 0020224A jl 0x002022E8
    if (c.esi == c.ecx) goto loc_002022E8;  // 00202252 jz 0x002022E8
    c.edx = R32(c.esi);  // 00202258 mov edx, [esi]
    if (c.edx == R32(c.ecx + 0x1390u)) goto loc_002022E8;  // 00202260 jz 0x002022E8
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 00202266 movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x294u);  // 0020226E subss xmm2, [ecx+0x294]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 00202276 movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x290u);  // 0020227E subss xmm1, [ecx+0x290]
    c.xmm[3] = c.xmm[2];  // 00202286 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202289 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 0020228D movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00202290 mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202294 addss xmm3, xmm2
    if (c.xmm[3].f[0] >= c.xmm[0].f[0]) goto loc_002022E8;  // 0020229B jnb 0x002022E8
    c.edi = R32(c.ecx);  // 0020229D mov edi, [ecx]
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 0020229F movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x144u);  // 002022A7 subss xmm2, [edi+0x144]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 002022AF movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x140u);  // 002022B7 subss xmm1, [edi+0x140]
    c.xmm[3] = c.xmm[2];  // 002022BF movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002022C2 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002022C6 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002022C9 mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002022CD addss xmm3, xmm2
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) goto loc_002022E8;  // 002022D4 jnbe 0x002022E8
    c.eax = R32(c.esi + 0x1390u);  // 002022D6 mov eax, [esi+0x1390]
    if (c.eax == 0) {  // 002022DE jnz 0x002022E6
        W32(c.esi + 0x1390u, c.edi);  // 002022E0 mov [esi+0x1390], edi
    }
    c.eax = 0u;  // 002022E6 xor eax, eax
loc_002022E8:
    c.esi = R32(c.ebx + 0xCu);  // 002022E8 mov esi, [ebx+0x0C]
    if (c.esi == 0) goto loc_00202399;  // 002022ED jz 0x00202399
    c.edx = R32(c.esi + 0x1360u);  // 002022F3 mov edx, [esi+0x1360]
    if (int32_t(c.edx) < 0) goto loc_00202399;  // 002022FB jl 0x00202399
    if (c.esi == c.ecx) goto loc_00202399;  // 00202303 jz 0x00202399
    c.edx = R32(c.esi);  // 00202309 mov edx, [esi]
    if (c.edx == R32(c.ecx + 0x1390u)) goto loc_00202399;  // 00202311 jz 0x00202399
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 00202317 movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x294u);  // 0020231F subss xmm2, [ecx+0x294]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 00202327 movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x290u);  // 0020232F subss xmm1, [ecx+0x290]
    c.xmm[3] = c.xmm[2];  // 00202337 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0020233A mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 0020233E movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00202341 mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202345 addss xmm3, xmm2
    if (c.xmm[3].f[0] >= c.xmm[0].f[0]) goto loc_00202399;  // 0020234C jnb 0x00202399
    c.edi = R32(c.ecx);  // 0020234E mov edi, [ecx]
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 00202350 movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x144u);  // 00202358 subss xmm2, [edi+0x144]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 00202360 movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x140u);  // 00202368 subss xmm1, [edi+0x140]
    c.xmm[3] = c.xmm[2];  // 00202370 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202373 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 00202377 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0020237A mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0020237E addss xmm3, xmm2
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) goto loc_00202399;  // 00202385 jnbe 0x00202399
    c.eax = R32(c.esi + 0x1390u);  // 00202387 mov eax, [esi+0x1390]
    if (c.eax == 0) {  // 0020238F jnz 0x00202397
        W32(c.esi + 0x1390u, c.edi);  // 00202391 mov [esi+0x1390], edi
    }
    c.eax = 0u;  // 00202397 xor eax, eax
loc_00202399:
    c.esi = R32(c.ebx + 0x10u);  // 00202399 mov esi, [ebx+0x10]
    if (c.esi == 0) goto loc_0020244A;  // 0020239E jz 0x0020244A
    c.edx = R32(c.esi + 0x1360u);  // 002023A4 mov edx, [esi+0x1360]
    if (int32_t(c.edx) < 0) goto loc_0020244A;  // 002023AC jl 0x0020244A
    if (c.esi == c.ecx) goto loc_0020244A;  // 002023B4 jz 0x0020244A
    c.edx = R32(c.esi);  // 002023BA mov edx, [esi]
    if (c.edx == R32(c.ecx + 0x1390u)) goto loc_0020244A;  // 002023C2 jz 0x0020244A
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 002023C8 movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x294u);  // 002023D0 subss xmm2, [ecx+0x294]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 002023D8 movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x290u);  // 002023E0 subss xmm1, [ecx+0x290]
    c.xmm[3] = c.xmm[2];  // 002023E8 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002023EB mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002023EF movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002023F2 mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002023F6 addss xmm3, xmm2
    if (c.xmm[3].f[0] >= c.xmm[0].f[0]) goto loc_0020244A;  // 002023FD jnb 0x0020244A
    c.edi = R32(c.ecx);  // 002023FF mov edi, [ecx]
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 00202401 movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x144u);  // 00202409 subss xmm2, [edi+0x144]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 00202411 movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x140u);  // 00202419 subss xmm1, [edi+0x140]
    c.xmm[3] = c.xmm[2];  // 00202421 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202424 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 00202428 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0020242B mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0020242F addss xmm3, xmm2
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) goto loc_0020244A;  // 00202436 jnbe 0x0020244A
    c.eax = R32(c.esi + 0x1390u);  // 00202438 mov eax, [esi+0x1390]
    if (c.eax == 0) {  // 00202440 jnz 0x00202448
        W32(c.esi + 0x1390u, c.edi);  // 00202442 mov [esi+0x1390], edi
    }
    c.eax = 0u;  // 00202448 xor eax, eax
loc_0020244A:
    c.esi = R32(c.ebx + 0x14u);  // 0020244A mov esi, [ebx+0x14]
    if (c.esi == 0) goto loc_002024FB;  // 0020244F jz 0x002024FB
    c.edx = R32(c.esi + 0x1360u);  // 00202455 mov edx, [esi+0x1360]
    if (int32_t(c.edx) < 0) goto loc_002024FB;  // 0020245D jl 0x002024FB
    if (c.esi == c.ecx) goto loc_002024FB;  // 00202465 jz 0x002024FB
    c.edx = R32(c.esi);  // 0020246B mov edx, [esi]
    if (c.edx == R32(c.ecx + 0x1390u)) goto loc_002024FB;  // 00202473 jz 0x002024FB
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 00202479 movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x294u);  // 00202481 subss xmm2, [ecx+0x294]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 00202489 movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x290u);  // 00202491 subss xmm1, [ecx+0x290]
    c.xmm[3] = c.xmm[2];  // 00202499 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0020249C mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002024A0 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002024A3 mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002024A7 addss xmm3, xmm2
    if (c.xmm[3].f[0] >= c.xmm[0].f[0]) goto loc_002024FB;  // 002024AE jnb 0x002024FB
    c.edi = R32(c.ecx);  // 002024B0 mov edi, [ecx]
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 002024B2 movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x144u);  // 002024BA subss xmm2, [edi+0x144]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 002024C2 movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x140u);  // 002024CA subss xmm1, [edi+0x140]
    c.xmm[3] = c.xmm[2];  // 002024D2 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002024D5 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002024D9 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002024DC mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002024E0 addss xmm3, xmm2
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) goto loc_002024FB;  // 002024E7 jnbe 0x002024FB
    c.eax = R32(c.esi + 0x1390u);  // 002024E9 mov eax, [esi+0x1390]
    if (c.eax == 0) {  // 002024F1 jnz 0x002024F9
        W32(c.esi + 0x1390u, c.edi);  // 002024F3 mov [esi+0x1390], edi
    }
    c.eax = 0u;  // 002024F9 xor eax, eax
loc_002024FB:
    c.esi = R32(c.ebx + 0x18u);  // 002024FB mov esi, [ebx+0x18]
    if (c.esi == 0) goto loc_002025AC;  // 00202500 jz 0x002025AC
    c.edx = R32(c.esi + 0x1360u);  // 00202506 mov edx, [esi+0x1360]
    if (int32_t(c.edx) < 0) goto loc_002025AC;  // 0020250E jl 0x002025AC
    if (c.esi == c.ecx) goto loc_002025AC;  // 00202516 jz 0x002025AC
    c.edx = R32(c.esi);  // 0020251C mov edx, [esi]
    if (c.edx == R32(c.ecx + 0x1390u)) goto loc_002025AC;  // 00202524 jz 0x002025AC
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 0020252A movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x294u);  // 00202532 subss xmm2, [ecx+0x294]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 0020253A movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x290u);  // 00202542 subss xmm1, [ecx+0x290]
    c.xmm[3] = c.xmm[2];  // 0020254A movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0020254D mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 00202551 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00202554 mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202558 addss xmm3, xmm2
    if (c.xmm[3].f[0] >= c.xmm[0].f[0]) goto loc_002025AC;  // 0020255F jnb 0x002025AC
    c.edi = R32(c.ecx);  // 00202561 mov edi, [ecx]
    LoadSS(c, 2, R32(c.edx + 0x144u));  // 00202563 movss xmm2, dword ptr [edx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x144u);  // 0020256B subss xmm2, [edi+0x144]
    LoadSS(c, 1, R32(c.edx + 0x140u));  // 00202573 movss xmm1, dword ptr [edx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x140u);  // 0020257B subss xmm1, [edi+0x140]
    c.xmm[3] = c.xmm[2];  // 00202583 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202586 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 0020258A movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0020258D mulss xmm2, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00202591 addss xmm3, xmm2
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) goto loc_002025AC;  // 00202598 jnbe 0x002025AC
    c.eax = R32(c.esi + 0x1390u);  // 0020259A mov eax, [esi+0x1390]
    if (c.eax == 0) {  // 002025A2 jnz 0x002025AA
        W32(c.esi + 0x1390u, c.edi);  // 002025A4 mov [esi+0x1390], edi
    }
    c.eax = 0u;  // 002025AA xor eax, eax
loc_002025AC:
    c.ebx = c.ebx + 0x20u;  // 002025AC add ebx, 0x20
    if (int32_t(c.ebx) < int32_t(0x985408u)) goto loc_00202025;  // 002025B5 jl 0x00202025
    c.edi = Pop(c);  // 002025BB pop edi
    c.esi = Pop(c);  // 002025BC pop esi
    c.ebx = Pop(c);  // 002025BD pop ebx
    return Ret(c);  // 002025BE ret
}

// Actor_ThinkStateMachine (002025C0)
// the actor's frame of the state machine: the queued transitions applied, the make-way target (+0x1390) dropped when
// far (0x0083eefc) or when it is moving away within 0x0083ee3c (then mode 1), and the top state's Think
// (0x00830c38) run; eax as the Think leaves it
void Actor_ThinkStateMachine(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esi + 0xA0u);  // 002025C0 mov eax, [esi+0xA0]
    ua = c.eax;
    Push(c, c.edi);  // 002025C8 push edi
    c.edi = R32(c.esi);  // 002025C9 mov edi, [esi]
    W32(0x95F708u, c.edi);  // 002025CB mov [0x0095F708], edi
    if (ua != 0) {  // 002025D1 jz 0x002025DA
        c.eax = c.esi;  // 002025D3 mov eax, esi
        CallAt(c, 0x002001F0, 0x002025DA);  // 002025D5 call 0x002001F0
    }
    c.eax = R32(c.esi + 0x1390u);  // 002025DA mov eax, [esi+0x1390]
    if (c.eax == 0) goto loc_002026D0;  // 002025E2 jz 0x002026D0
    LoadSS(c, 1, R32(c.eax + 0x140u));  // 002025E8 movss xmm1, dword ptr [eax+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x140u);  // 002025F0 subss xmm1, [edi+0x140]
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 002025F8 movss xmm0, dword ptr [eax+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x144u);  // 00202600 subss xmm0, [edi+0x144]
    c.xmm[2] = c.xmm[1];  // 00202608 movaps xmm2, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0020260B mulss xmm0, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0020260F mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00202613 addss xmm0, xmm2
    if (c.xmm[0].f[0] >= F(0x83EEFCu)) {  // 0020261E jb 0x00202648
        c.eax = R32(c.eax + 0x240u);  // 00202620 mov eax, [eax+0x240]
        if (c.eax == 0) goto loc_002026C6;  // 00202628 jz 0x002026C6
        c.ecx = R32(c.eax + 0x1390u);  // 0020262E mov ecx, [eax+0x1390]
        if (c.ecx != R32(c.esi)) goto loc_002026C6;  // 00202636 jnz 0x002026C6
        W32(c.eax + 0x1390u, 0x0u);  // 0020263C mov dword ptr [eax+0x1390], 0x00
        goto loc_002026C6;  // 00202646 jmp 0x002026C6
    }
    if (!(c.xmm[0].f[0] >= F(0x83EE3Cu))) goto loc_002026D0;  // 0020264F jb 0x002026D0
    c.ecx = R32(c.esi + 0x7C8u);  // 00202651 mov ecx, [esi+0x7C8]
    if (c.ecx != 0) goto loc_002026D0;  // 00202659 jnz 0x002026D0
    c.ecx = R32(c.esi + 0x278u);  // 0020265B mov ecx, [esi+0x278]
    if (c.ecx != 0x7u) {  // 00202664 jz 0x0020266B
        if (c.ecx != 0x1u) goto loc_002026D0;  // 00202669 jnz 0x002026D0
    }
    if (int16_t(uint32_t(R16(c.esi + 0x740u))) <= int16_t(0x0u)) goto loc_002026D0;  // 00202673 jle 0x002026D0
    c.ecx = R32(c.esi);  // 00202675 mov ecx, [esi]
    LoadSS(c, 2, R32(c.ecx + 0x140u));  // 00202677 movss xmm2, dword ptr [ecx+0x140]
    LoadSS(c, 3, R32(c.ecx + 0x144u));  // 0020267F movss xmm3, dword ptr [ecx+0x144]
    LoadSS(c, 1, R32(c.esi + 0x75Cu));  // 00202687 movss xmm1, dword ptr [esi+0x75C]
    LoadSS(c, 0, R32(c.esi + 0x760u));  // 0020268F movss xmm0, dword ptr [esi+0x760]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x140u);  // 00202697 subss xmm2, [eax+0x140]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + 0x144u);  // 0020269F subss xmm3, [eax+0x144]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002026A7 mulss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002026AB mulss xmm1, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002026AF addss xmm0, xmm1
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_002026D0;  // 002026BA jbe 0x002026D0
    W32(c.esi + 0x27Cu, 0x1u);  // 002026BC mov dword ptr [esi+0x27C], 0x01
loc_002026C6:
    W32(c.esi + 0x1390u, 0x0u);  // 002026C6 mov dword ptr [esi+0x1390], 0x00
loc_002026D0:
    c.edx = R32(c.esi + 0x20u);  // 002026D0 mov edx, [esi+0x20]
    c.eax = R32(c.esi + c.edx * 4 + 0x8u);  // 002026D3 mov eax, [esi+edx*4+0x08]
    c.edx = R32(c.esp + 0x8u);  // 002026D7 mov edx, [esp+0x08]
    c.eax = c.eax + c.eax * 8;  // 002026DB lea eax, [eax+eax*8]
    c.ecx = c.esi;  // 002026DE mov ecx, esi
    CallAt(c, R32(c.eax * 4 + 0x830C38u), 0x002026E7);  // 002026E0 call [eax*4+0x830C38]
    c.edi = Pop(c);  // 002026E7 pop edi
    return Ret(c, 0x4);  // 002026E8 ret 0x04
}

// Actor_ForceState (002026F0)
// runs every state slot's Finish (0x00830c2c) from the top down to slot 1, then empties the stack and the queue and
// sets the state; what the merge left in eax
void Actor_ForceState(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esi + 0x20u);  // 002026F0 mov eax, [esi+0x20]
    if (int32_t(c.eax) <= 0) goto loc_00202722;  // 002026F5 jle 0x00202722
    goto loc_00202700;  // 002026F7 jmp 0x00202700
loc_00202700:
    c.eax = R32(c.esi + 0x20u);  // 00202700 mov eax, [esi+0x20]
    c.eax = R32(c.esi + c.eax * 4 + 0x8u);  // 00202703 mov eax, [esi+eax*4+0x08]
    c.eax = c.eax + c.eax * 8;  // 00202707 lea eax, [eax+eax*8]
    c.edx = c.edi;  // 0020270A mov edx, edi
    c.ecx = c.esi;  // 0020270C mov ecx, esi
    CallAt(c, R32(c.eax * 4 + 0x830C2Cu), 0x00202715);  // 0020270E call [eax*4+0x830C2C]
    c.ecx = R32(c.esi + 0x20u);  // 00202715 mov ecx, [esi+0x20]
    c.ecx = c.ecx - 1u;  // 00202718 dec ecx
    c.eax = c.ecx;  // 00202719 mov eax, ecx
    ua = c.eax;
    W32(c.esi + 0x20u, c.ecx);  // 0020271D mov [esi+0x20], ecx
    if (int32_t(ua) > 0) goto loc_00202700;  // 00202720 jnle 0x00202700
loc_00202722:
    W32(c.esi + 0xA0u, 0x0u);  // 00202722 mov dword ptr [esi+0xA0], 0x00
    W32(c.esi + 0xBCu, 0x0u);  // 0020272C mov dword ptr [esi+0xBC], 0x00
    W32(c.esi + 0x38u, 0x1u);  // 00202736 mov dword ptr [esi+0x38], 0x01
    c.ecx = R32(c.esi + 0xA0u);  // 0020273D mov ecx, [esi+0xA0]
    W32(c.esi + c.ecx * 8 + 0x3Cu, c.edi);  // 00202743 mov [esi+ecx*8+0x3C], edi
    W32(c.esi + 0xA0u, R32(c.esi + 0xA0u) + 1u);  // 00202747 inc [esi+0xA0]
    c.eax = c.esi;  // 0020274D mov eax, esi
    CallAt(c, 0x001FD860, 0x00202754);  // 0020274F call 0x001FD860
    c.edx = R32(c.esi + 0xBCu);  // 00202754 mov edx, [esi+0xBC]
    W32(c.esi + c.edx * 4 + 0xA4u, c.edi);  // 0020275A mov [esi+edx*4+0xA4], edi
    return Ret(c);  // 00202761 ret
}

// Actor_PushState (00202770)
// pushes the state when allowed (0x00200150 first, then a push transition, 2); whether it did
void Actor_PushState(X86Context& c) {
    c.eax = c.edi;  // 00202770 mov eax, edi
    c.ecx = c.esi;  // 00202772 mov ecx, esi
    CallAt(c, 0x001FBF10, 0x00202779);  // 00202774 call 0x001FBF10
    if (c.eax == 0) {  // 0020277B jnz 0x0020277E
        return Ret(c);  // 0020277D ret
    }
    c.ecx = c.edi;  // 0020277E mov ecx, edi
    c.eax = c.esi;  // 00202780 mov eax, esi
    CallAt(c, 0x00200150, 0x00202787);  // 00202782 call 0x00200150
    c.eax = R32(c.esi + 0xA0u);  // 00202787 mov eax, [esi+0xA0]
    W32(c.esi + c.eax * 8 + 0x38u, 0x2u);  // 0020278D mov dword ptr [esi+eax*8+0x38], 0x02
    c.ecx = R32(c.esi + 0xA0u);  // 00202795 mov ecx, [esi+0xA0]
    W32(c.esi + c.ecx * 8 + 0x3Cu, c.edi);  // 0020279B mov [esi+ecx*8+0x3C], edi
    c.ecx = R32(c.esi + 0xA0u);  // 0020279F mov ecx, [esi+0xA0]
    c.ecx = c.ecx + 1u;  // 002027A5 inc ecx
    c.eax = c.esi;  // 002027A6 mov eax, esi
    W32(c.esi + 0xA0u, c.ecx);  // 002027A8 mov [esi+0xA0], ecx
    CallAt(c, 0x001FD860, 0x002027B3);  // 002027AE call 0x001FD860
    c.eax = R32(c.esi + 0xBCu);  // 002027B3 mov eax, [esi+0xBC]
    c.eax = c.eax + 1u;  // 002027B9 inc eax
    W32(c.esi + 0xBCu, c.eax);  // 002027BA mov [esi+0xBC], eax
    W32(c.esi + c.eax * 4 + 0xA4u, c.edi);  // 002027C0 mov [esi+eax*4+0xA4], edi
    c.eax = 0x1u;  // 002027C7 mov eax, 0x01
    return Ret(c);  // 002027CC ret
}

// Actor_NodeClaimRevoked (002027D0)
// the actor's claimed node (the sentient's +0x48) was taken from it: each state on the stack at +8 (top index +0x20)
// from the top down runs its NodeClaimRevoked (0x00830c48 + state * 36; ecx the actor) until one returns nonzero;
// then a valid goal node (+0x50) is dropped (Sentient_SetGoalNode with the null handle). slot is the game's pushed
// ecx (scratch, the nodes found go there), which it pops back into ecx; eax as the game leaves it
void Actor_NodeClaimRevoked(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 002027D0 push ecx
    Push(c, c.ebx);  // 002027D1 push ebx
    c.ebx = c.eax;  // 002027D2 mov ebx, eax
    c.eax = R32(c.ebx + 0x4u);  // 002027D4 mov eax, [ebx+0x04]
    c.eax = c.eax + 0x48u;  // 002027D7 add eax, 0x48
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 002027DA mov ax, word ptr [eax]
    if ((c.eax & 0xFFFF) == 0) goto loc_00202845;  // 002027E0 jz 0x00202845
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_00202845;  // 002027E6 jz 0x00202845
    c.edx = R32(0x95F4F4u);  // 002027E8 mov edx, [0x0095F4F4]
    c.ecx = 0u;  // 002027EE xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002027F0 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002027F3 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002027F7 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002027F8 movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 002027FB mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == 0) goto loc_00202845;  // 00202801 jz 0x00202845
    c.edx = R32(c.ecx + 0x10u);  // 00202803 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 00202806 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 0020280B shl eax, 0x07
    c.eax = c.eax + c.edx;  // 0020280E add eax, edx
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 00202810 mov [esp+0x04], eax
    if (ua == 0) goto loc_00202845;  // 00202814 jz 0x00202845
    Push(c, c.esi);  // 00202816 push esi
    c.esi = R32(c.ebx + 0x20u);  // 00202817 mov esi, [ebx+0x20]
    if (int32_t(c.esi) < 0) goto loc_00202844;  // 0020281C jl 0x00202844
    Push(c, c.edi);  // 0020281E push edi
    c.edi = c.ebx + c.esi * 4 + 0x8u;  // 0020281F lea edi, [ebx+esi*4+0x08]
loc_00202823:
    c.eax = R32(c.edi);  // 00202823 mov eax, [edi]
    c.eax = c.eax + c.eax * 8;  // 00202825 lea eax, [eax+eax*8]
    c.eax = R32(c.eax * 4 + 0x830C48u);  // 00202828 mov eax, [eax*4+0x830C48]
    if (c.eax != 0) {  // 00202831 jz 0x0020283B
        c.ecx = c.ebx;  // 00202833 mov ecx, ebx
        CallAt(c, c.eax, 0x00202837);  // 00202835 call eax
        if (c.eax != 0) goto loc_00202843;  // 00202839 jnz 0x00202843
    }
    c.esi = c.esi - 1u;  // 0020283B dec esi
    c.edi = c.edi - 0x4u;  // 0020283C sub edi, 0x04
    if (int32_t(c.esi) >= 0) goto loc_00202823;  // 00202841 jnl 0x00202823
loc_00202843:
    c.edi = Pop(c);  // 00202843 pop edi
loc_00202844:
    c.esi = Pop(c);  // 00202844 pop esi
loc_00202845:
    c.ebx = R32(c.ebx + 0x4u);  // 00202845 mov ebx, [ebx+0x04]
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x50u)));  // 00202848 mov ax, word ptr [ebx+0x50]
    if ((c.eax & 0xFFFF) == 0) goto loc_00202896;  // 0020284F jz 0x00202896
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_00202896;  // 00202855 jz 0x00202896
    c.edx = R32(0x95F4F4u);  // 00202857 mov edx, [0x0095F4F4]
    c.ecx = 0u;  // 0020285D xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 0020285F mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 00202862 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 00202866 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 00202867 movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 0020286A mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == 0) goto loc_00202896;  // 00202870 jz 0x00202896
    c.edx = R32(c.ecx + 0x10u);  // 00202872 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 00202875 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 0020287A shl eax, 0x07
    c.eax = c.eax + c.edx;  // 0020287D add eax, edx
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 0020287F mov [esp+0x04], eax
    if (ua == 0) goto loc_00202896;  // 00202883 jz 0x00202896
    W16(c.esp + 0x4u, uint16_t(0x0u));  // 00202885 mov word ptr [esp+0x04], 0x00
    c.eax = R32(c.esp + 0x4u);  // 0020288C mov eax, [esp+0x04]
    Push(c, c.eax);  // 00202890 push eax
    CallAt(c, 0x00200A00, 0x00202896);  // 00202891 call 0x00200A00
loc_00202896:
    c.ebx = Pop(c);  // 00202896 pop ebx
    c.ecx = Pop(c);  // 00202897 pop ecx
    return Ret(c);  // 00202898 ret
}

// AnimRef_Init (002028A0): the anim reference at EDI for a name (stack argument) plus ".anim": its zone string looked
// up, then its "ANIM" FX trigger entry; marked missing (+0x10) when there is none, else registered with 0x200450;
// returns EDI (ret 4) (in: EDI, ECX)
void AnimRef_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x108u;  // 002028A0 sub esp, 0x108
    c.eax = R32(c.esp + 0x10Cu);  // 002028A6 mov eax, [esp+0x10C]
    Push(c, c.ebx);  // 002028AD push ebx
    Push(c, c.esi);  // 002028AE push esi
    Push(c, 0x988C58u);  // 002028AF push 0x988C58
    c.ebx = 0u;  // 002028B4 xor ebx, ebx
    Push(c, 0xFEu);  // 002028B6 push 0xFE
    c.edx = c.esp + 0x10u;  // 002028BB lea edx, [esp+0x10]
    W32(c.edi + 0x8u, c.eax);  // 002028BF mov [edi+0x08], eax
    Push(c, c.edx);  // 002028C2 push edx
    c.eax = c.esp + 0x1Cu;  // 002028C3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 002028C7 push eax
    W32(c.edi, c.ebx);  // 002028C8 mov [edi], ebx
    W32(c.edi + 0x4u, c.ebx);  // 002028CA mov [edi+0x04], ebx
    W32(c.edi + 0xCu, c.ebx);  // 002028CD mov [edi+0x0C], ebx
    W8(c.edi + 0x10u, uint8_t((c.ebx & 0xFF)));  // 002028D0 mov byte ptr [edi+0x10], bl
    W32(c.edi + 0x14u, c.ebx);  // 002028D3 mov [edi+0x14], ebx
    W32(c.edi + 0x18u, c.ecx);  // 002028D6 mov [edi+0x18], ecx
    W32(c.edi + 0x1Cu, 0xFFFFFFFFu);  // 002028D9 mov dword ptr [edi+0x1C], 0xFFFFFFFF
    CallAt(c, 0x000442E0, 0x002028E5);  // 002028E0 call 0x000442E0
    c.eax = R32(c.esp + 0x18u);  // 002028E5 mov eax, [esp+0x18]
    Push(c, 0x83CE94u);  // 002028E9 push 0x83CE94
    c.ecx = (c.eax & 0xFFFF);  // 002028EE movzx ecx, ax
    Push(c, 0xFEu);  // 002028F1 push 0xFE
    c.edx = c.esp + 0x20u;  // 002028F6 lea edx, [esp+0x20]
    W16(c.esp + 0x126u, uint16_t((c.eax & 0xFFFF)));  // 002028FA mov word ptr [esp+0x126], ax
    Push(c, c.edx);  // 00202902 push edx
    c.eax = c.esp + 0x2Cu;  // 00202903 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00202907 push eax
    W32(c.esp + 0x28u, c.ecx);  // 00202908 mov [esp+0x28], ecx
    CallAt(c, 0x00044330, 0x00202911);  // 0020290C call 0x00044330
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x28u)));  // 00202911 mov cx, word ptr [esp+0x28]
    c.esp = c.esp + 0x20u;  // 00202916 add esp, 0x20
    Push(c, c.ebx);  // 00202919 push ebx
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0020291A mov byte ptr [esp+0x10], bl
    c.edx = R32(c.esp + 0x10u);  // 0020291E mov edx, [esp+0x10]
    Push(c, c.edx);  // 00202922 push edx
    c.edx = R32(0x95F5A8u);  // 00202923 mov edx, [0x0095F5A8]
    W16(c.esp + 0x116u, uint16_t((c.ecx & 0xFFFF)));  // 00202929 mov word ptr [esp+0x116], cx
    c.eax = c.esp + 0x18u;  // 00202931 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00202935 push eax
    c.eax = R32(0x95F638u);  // 00202936 mov eax, [0x0095F638]
    c.ecx = c.esp + 0x18u;  // 0020293B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0020293F push ecx
    Push(c, c.edx);  // 00202940 push edx
    c.edx = R32(c.eax + 0x34u);  // 00202941 mov edx, [eax+0x34]
    CallAt(c, 0x0002BF80, 0x00202949);  // 00202944 call 0x0002BF80
    c.esi = R32(c.esp + 0xCu);  // 00202949 mov esi, [esp+0x0C]
    if (c.esi != c.ebx) {  // 0020294F jz 0x0020295E
        Push(c, 0x83846Cu);  // 00202951 push 0x83846C
        CallAt(c, 0x00023640, 0x0020295B);  // 00202956 call 0x00023640
        W32(c.edi + 0x14u, c.eax);  // 0020295B mov [edi+0x14], eax
    }
    c.eax = R32(c.edi + 0x14u);  // 0020295E mov eax, [edi+0x14]
    c.esi = Pop(c);  // 00202961 pop esi
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 00202964 pop ebx
    if (ua == ub) {  // 00202965 jnz 0x00202976
        W8(c.edi + 0x10u, uint8_t(0x1u));  // 00202967 mov byte ptr [edi+0x10], 0x01
        c.eax = c.edi;  // 0020296B mov eax, edi
        c.esp = c.esp + 0x108u;  // 0020296D add esp, 0x108
        return Ret(c, 0x4);  // 00202973 ret 0x04
    }
    Push(c, c.edi);  // 00202976 push edi
    CallAt(c, 0x00200450, 0x0020297C);  // 00202977 call 0x00200450
    c.eax = c.edi;  // 0020297C mov eax, edi
    c.esp = c.esp + 0x108u;  // 0020297E add esp, 0x108
    return Ret(c, 0x4);  // 00202984 ret 0x04
}

// Actor_EntNodeClaimRevoked (002029C0): an entity's actor (+0x240 of its first word) told its node claim was revoked
// (Actor_NodeClaimRevoked) (in: EAX)
void Actor_EntNodeClaimRevoked(X86Context& c) {
    c.ecx = R32(c.eax);  // 002029C0 mov ecx, [eax]
    c.eax = R32(c.ecx + 0x240u);  // 002029C2 mov eax, [ecx+0x240]
    CallAt(c, 0x002027D0, 0x002029CD);  // 002029C8 call 0x002027D0
    return Ret(c, 0x4);  // 002029CD ret 0x04
}

// Sentient_Free (002029D0)
// Sentient_Free (eax sentient): its claims (0x2b7780, edx the entity) and node (0x200b50) let go, the entity's
// +0x244 cleared, 0x24c5a0 on 0x82fdc0, and the sentient count (0x95f420) one less, kept at +0x5c
void Sentient_Free(X86Context& c) {
    Push(c, c.ebx);  // 002029D0 push ebx
    c.ebx = c.eax;  // 002029D1 mov ebx, eax
    c.edx = R32(c.ebx);  // 002029D3 mov edx, [ebx]
    CallAt(c, 0x002B7780, 0x002029DA);  // 002029D5 call 0x002B7780
    Push(c, c.ebx);  // 002029DA push ebx
    CallAt(c, 0x00200B50, 0x002029E0);  // 002029DB call 0x00200B50
    c.eax = R32(c.ebx);  // 002029E0 mov eax, [ebx]
    W32(c.eax + 0x244u, 0x0u);  // 002029E2 mov dword ptr [eax+0x244], 0x00
    c.esp = c.esp + 0x4u;  // 002029EC add esp, 0x04
    c.eax = 0x82FDC0u;  // 002029EF mov eax, 0x82FDC0
    CallAt(c, 0x0024C5A0, 0x002029F9);  // 002029F4 call 0x0024C5A0
    c.eax = R32(0x95F420u);  // 002029F9 mov eax, [0x0095F420]
    c.eax = c.eax - 1u;  // 002029FE dec eax
    W32(c.ebx + 0x5Cu, c.eax);  // 002029FF mov [ebx+0x5C], eax
    W32(0x95F420u, c.eax);  // 00202A02 mov [0x0095F420], eax
    c.ebx = Pop(c);  // 00202A07 pop ebx
    return Ret(c);  // 00202A08 ret
}

// Actor_StateTouch (00202A30)
// the turret, noncombat and lmg states' Touch: a toucher with a sentient (+0x244) has its position recorded; eax
// as the game leaves it (the record, or as it came)
void Actor_StateTouch(X86Context& c) {
    Push(c, c.esi);  // 00202A30 push esi
    c.esi = c.ecx;  // 00202A31 mov esi, ecx
    c.ecx = R32(c.edx + 0x244u);  // 00202A33 mov ecx, [edx+0x244]
    if (c.ecx != 0) {  // 00202A3B jz 0x00202A42
        CallAt(c, 0x00200050, 0x00202A42);  // 00202A3D call 0x00200050
    }
    c.esi = Pop(c);  // 00202A42 pop esi
    return Ret(c);  // 00202A43 ret
}

// SP_info_grenade_hint (00202A70): spawn - the entity's origin becomes a grenade hint (0x0095ee20, at most 128);
// entity freed.
void SP_info_grenade_hint(X86Context& c) {
    c.edx = R32(0x985FD4u);  // 00202A70 mov edx, [0x00985FD4]
    if (c.edx >= 0x80u) {  // 00202A7C jb 0x00202A96
        Push(c, 0x80u);  // 00202A7E push 0x80
        Push(c, 0x83D0CCu);  // 00202A83 push 0x83D0CC
        CallAt(c, 0x00248AF0, 0x00202A8D);  // 00202A88 call 0x00248AF0
        c.edx = R32(0x985FD4u);  // 00202A8D mov edx, [0x00985FD4]
        c.esp = c.esp + 0x8u;  // 00202A93 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x4u);  // 00202A96 mov ecx, [esp+0x04]
    Push(c, c.esi);  // 00202A9A push esi
    c.esi = R32(c.ecx + 0x140u);  // 00202A9B mov esi, [ecx+0x140]
    c.eax = c.edx + c.edx * 2;  // 00202AA1 lea eax, [edx+edx*2]
    c.eax = c.eax << 2u;  // 00202AA4 shl eax, 0x02
    W32(c.eax + 0x95EE20u, c.esi);  // 00202AA7 mov [eax+0x95EE20], esi
    c.esi = R32(c.ecx + 0x144u);  // 00202AAD mov esi, [ecx+0x144]
    W32(c.eax + 0x95EE24u, c.esi);  // 00202AB3 mov [eax+0x95EE24], esi
    c.esi = R32(c.ecx + 0x148u);  // 00202AB9 mov esi, [ecx+0x148]
    c.edx = c.edx + 1u;  // 00202ABF inc edx
    Push(c, 0x0u);  // 00202AC0 push 0x00
    Push(c, c.ecx);  // 00202AC2 push ecx
    W32(c.eax + 0x95EE28u, c.esi);  // 00202AC3 mov [eax+0x95EE28], esi
    W32(0x985FD4u, c.edx);  // 00202AC9 mov [0x00985FD4], edx
    CallAt(c, 0x002BE420, 0x00202AD4);  // 00202ACF call 0x002BE420
    c.esp = c.esp + 0x8u;  // 00202AD4 add esp, 0x08
    c.esi = Pop(c);  // 00202AD7 pop esi
    return Ret(c);  // 00202AD8 ret
}

// Actor_Exposed_FinishUnless9 (00202B50): the exposed state's finish, unless the next state (edx) is 9 (in: EDX)
void Actor_Exposed_FinishUnless9(X86Context& c) {
    if (c.edx != 0x9u) {  // 00202B53 jz 0x00202B5A
        return Jump(c, 0x00201300);  // 00202B55 jmp 0x00201300
    }
    return Ret(c);  // 00202B5A ret
}

// Actor_EventNoticeSentient (00202B60)
// an event: the sentient's position recorded unless the actor's entity has flag 0x10000000 (+0x2a4)
void Actor_EventNoticeSentient(X86Context& c) {
    Push(c, c.esi);  // 00202B60 push esi
    c.esi = c.eax;  // 00202B61 mov esi, eax
    c.eax = R32(c.esi);  // 00202B63 mov eax, [esi]
    if (c.eax != 0) {  // 00202B67 jz 0x00202B75
        if ((R32(c.eax + 0x2A4u) & 0x10000000u) != 0) goto loc_00202B7E;  // 00202B73 jnz 0x00202B7E
    }
    c.ecx = R32(c.esp + 0x8u);  // 00202B75 mov ecx, [esp+0x08]
    CallAt(c, 0x00200050, 0x00202B7E);  // 00202B79 call 0x00200050
loc_00202B7E:
    c.esi = Pop(c);  // 00202B7E pop esi
    return Ret(c, 0x4);  // 00202B7F ret 0x04
}

// Actor_RecordSentientPositionThunk3 (00202B90): a jump to Actor_RecordSentientPosition (0x200050)
void Actor_RecordSentientPositionThunk3(X86Context& c) {
    return Jump(c, 0x00200050);  // 00202B90 jmp 0x00200050
}

// Actor_EventLearnFromActor (00202BD0)
// an event: the actor learns what another sentient knows of its enemy (+0x3c): a newer record of another actor is
// copied (0x00200400), a non-actor's enemy position recorded; eax as the game leaves it
void Actor_EventLearnFromActor(X86Context& c) {
    uint32_t ua = 0;
    goto loc_00202BD0;
loc_00200400:
    c.edx = 0u;  // 00200400 xor edx, edx
    W32(c.eax + 0x14u, c.edx);  // 00200402 mov [eax+0x14], edx
    W32(c.eax + 0x1Cu, c.edx);  // 00200405 mov [eax+0x1C], edx
    c.edx = R32(c.ecx + 0x18u);  // 00200408 mov edx, [ecx+0x18]
    W32(c.eax + 0x18u, c.edx);  // 0020040B mov [eax+0x18], edx
    c.edx = R32(c.ecx + 0x20u);  // 0020040E mov edx, [ecx+0x20]
    W32(c.eax + 0x20u, c.edx);  // 00200411 mov [eax+0x20], edx
    c.edx = R32(c.ecx + 0x24u);  // 00200414 mov edx, [ecx+0x24]
    W32(c.eax + 0x24u, c.edx);  // 00200417 mov [eax+0x24], edx
    c.edx = R32(c.ecx + 0x28u);  // 0020041A mov edx, [ecx+0x28]
    W32(c.eax + 0x28u, c.edx);  // 0020041D mov [eax+0x28], edx
    c.edx = R32(c.ecx + 0x34u);  // 00200420 mov edx, [ecx+0x34]
    W32(c.eax + 0x34u, c.edx);  // 00200423 mov [eax+0x34], edx
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x30u)));  // 00200426 mov dx, word ptr [ecx+0x30]
    W16(c.eax + 0x30u, uint16_t((c.edx & 0xFFFF)));  // 0020042A mov word ptr [eax+0x30], dx
    c.edx = R32(c.ecx + 0x40u);  // 0020042E mov edx, [ecx+0x40]
    W32(c.eax + 0x40u, c.edx);  // 00200431 mov [eax+0x40], edx
    c.edx = R32(c.ecx + 0x44u);  // 00200434 mov edx, [ecx+0x44]
    W32(c.eax + 0x44u, c.edx);  // 00200437 mov [eax+0x44], edx
    c.ecx = R32(c.ecx + 0x48u);  // 0020043A mov ecx, [ecx+0x48]
    W32(c.eax + 0x48u, c.ecx);  // 0020043D mov [eax+0x48], ecx
    return Ret(c);  // 00200440 ret
loc_00202BD0:
    Push(c, c.esi);  // 00202BD0 push esi
    c.esi = c.ecx;  // 00202BD1 mov esi, ecx
    c.ecx = R32(c.esi);  // 00202BD3 mov ecx, [esi]
    if (c.ecx != 0) {  // 00202BD7 jz 0x00202BE5
        if ((R32(c.ecx + 0x2A4u) & 0x10000000u) != 0) goto loc_00202C3D;  // 00202BE3 jnz 0x00202C3D
    }
    c.ecx = R32(c.eax);  // 00202BE5 mov ecx, [eax]
    Push(c, c.edi);  // 00202BE7 push edi
    c.edi = R32(c.ecx + 0x240u);  // 00202BE8 mov edi, [ecx+0x240]
    ua = c.edi;
    c.ecx = R32(c.eax + 0x3Cu);  // 00202BF0 mov ecx, [eax+0x3C]
    if (ua != 0) {  // 00202BF3 jz 0x00202C37
        c.ecx = c.ecx - R32(0x985378u);  // 00202BF5 sub ecx, [0x00985378]
        c.eax = 0x2AAAAAABu;  // 00202BFB mov eax, 0x2AAAAAAB
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00202C00 imul ecx
        c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 00202C02 sar edx, 0x04
        c.eax = c.edx;  // 00202C05 mov eax, edx
        c.eax = c.eax >> 31u;  // 00202C07 shr eax, 0x1F
        c.eax = c.eax + c.edx;  // 00202C0A add eax, edx
        c.eax = c.eax + c.eax * 4;  // 00202C0C lea eax, [eax+eax*4]
        c.eax = c.eax << 4u;  // 00202C0F shl eax, 0x04
        c.edx = R32(c.eax + c.esi * 1 + 0x868u);  // 00202C12 mov edx, [eax+esi*1+0x868]
        if (int32_t(c.edx) >= int32_t(R32(c.eax + c.edi * 1 + 0x868u))) goto loc_00202C3C;  // 00202C20 jnl 0x00202C3C
        c.ecx = c.eax + c.edi * 1 + 0x850u;  // 00202C22 lea ecx, [eax+edi*1+0x850]
        c.edi = Pop(c);  // 00202C29 pop edi
        c.eax = c.eax + c.esi * 1 + 0x850u;  // 00202C2A lea eax, [eax+esi*1+0x850]
        c.esi = Pop(c);  // 00202C31 pop esi
        goto loc_00200400;  // 00202C32 jmp 0x00200400
    }
    CallAt(c, 0x00200050, 0x00202C3C);  // 00202C37 call 0x00200050
loc_00202C3C:
    c.edi = Pop(c);  // 00202C3C pop edi
loc_00202C3D:
    c.esi = Pop(c);  // 00202C3D pop esi
    return Ret(c);  // 00202C3E ret
}

// Actor_StopAnimScript (00202C40)
// stops the actor's anim script: its callback (+0x250, +0xc) with the entity number, the script thread (+0x24c, a
// thread handle) flagged 0x4c and notified (0x0097a710), the handle cleared; eax as the game leaves it
void Actor_StopAnimScript(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x250u);  // 00202C40 mov eax, [edi+0x250]
    ua = c.eax;
    Push(c, c.esi);  // 00202C48 push esi
    if (ua == 0) goto loc_00202C6B;  // 00202C49 jz 0x00202C6B
    c.ecx = R32(c.eax + 0xCu);  // 00202C4B mov ecx, [eax+0x0C]
    if (c.ecx == 0) goto loc_00202C6B;  // 00202C50 jz 0x00202C6B
    Push(c, c.ecx);  // 00202C52 push ecx
    c.ecx = R32(c.edi);  // 00202C53 mov ecx, [edi]
    c.edx = R32(c.ecx + 0x224u);  // 00202C55 mov edx, [ecx+0x224]
    c.eax = c.esp;  // 00202C5B mov eax, esp
    W32(c.eax, c.edx);  // 00202C5D mov [eax], edx
    c.eax = R32(c.edi + 0x250u);  // 00202C5F mov eax, [edi+0x250]
    CallAt(c, R32(c.eax + 0xCu), 0x00202C68);  // 00202C65 call [eax+0x0C]
    c.esp = c.esp + 0x4u;  // 00202C68 add esp, 0x04
loc_00202C6B:
    c.eax = R32(c.edi + 0x24Cu);  // 00202C6B mov eax, [edi+0x24C]
    if (c.eax == 0) goto loc_00202CCF;  // 00202C73 jz 0x00202CCF
    c.ecx = c.eax;  // 00202C75 mov ecx, eax
    c.ecx = c.ecx & 0xFFu;  // 00202C77 and ecx, 0xFF
    if (int32_t(c.ecx) >= int32_t(0x100u)) goto loc_00202CB7;  // 00202C83 jnl 0x00202CB7
    c.edx = R32(c.ecx * 8 + 0x8DD22Cu);  // 00202C85 mov edx, [ecx*8+0x8DD22C]
    c.eax = c.eax >> 8u;  // 00202C8C shr eax, 0x08
    if (c.eax != c.edx) goto loc_00202CB7;  // 00202C91 jnz 0x00202CB7
    c.ecx = R32(c.ecx * 8 + 0x8DD228u);  // 00202C93 mov ecx, [ecx*8+0x8DD228]
    if (c.ecx == 0) goto loc_00202CB7;  // 00202C9C jz 0x00202CB7
    c.esi = R32(c.ecx + 0x10u);  // 00202C9E mov esi, [ecx+0x10]
    c.esi = c.esi | 0x8u;  // 00202CA1 or esi, 0x08
    c.edx = c.esi;  // 00202CA4 mov edx, esi
    c.edx = c.edx | 0x40u;  // 00202CA6 or edx, 0x40
    c.eax = c.edx;  // 00202CA9 mov eax, edx
    W32(c.ecx + 0x10u, c.esi);  // 00202CAB mov [ecx+0x10], esi
    c.eax = c.eax | 0x4u;  // 00202CAE or eax, 0x04
    W32(c.ecx + 0x10u, c.edx);  // 00202CB1 mov [ecx+0x10], edx
    W32(c.ecx + 0x10u, c.eax);  // 00202CB4 mov [ecx+0x10], eax
loc_00202CB7:
    c.ecx = R32(0x97A710u);  // 00202CB7 mov ecx, [0x0097A710]
    c.esi = R32(c.edi);  // 00202CBD mov esi, [edi]
    Push(c, c.ecx);  // 00202CBF push ecx
    CallAt(c, 0x002B75C0, 0x00202CC5);  // 00202CC0 call 0x002B75C0
    W32(c.edi + 0x24Cu, 0x0u);  // 00202CC5 mov dword ptr [edi+0x24C], 0x00
loc_00202CCF:
    c.esi = Pop(c);  // 00202CCF pop esi
    return Ret(c);  // 00202CD0 ret
}

// Actor_FindNearbyActor (00202F10)
// finds another live actor (+0x1360 >= 0) whose entity is near this one's (height squared under 0x0083eb6c, ground
// distance squared under 0x0083ee3c) and keeps its entity at +0x1390; unless this actor's +0x250 is 0x00987bc8, or
// 0x00201d40 says otherwise, only one whose +0x39c entity has a sentient counts. Kept from before if +0x1390 is set.
// eax and xmm0..xmm2 as the game leaves them
void Actor_FindNearbyActor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00202F10 push ebp
    c.ebp = c.esp;  // 00202F11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00202F13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 00202F16 sub esp, 0x18
    c.eax = R32(c.ebx + 0x1390u);  // 00202F19 mov eax, [ebx+0x1390]
    ua = c.eax;
    Push(c, c.esi);  // 00202F21 push esi
    Push(c, c.edi);  // 00202F22 push edi
    if (ua != 0) goto loc_0020303E;  // 00202F23 jnz 0x0020303E
    c.eax = R32(c.ebx);  // 00202F29 mov eax, [ebx]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 00202F2B movss xmm0, dword ptr [eax+0x140]
    c.edx = R32(c.ebx + 0x250u);  // 00202F33 mov edx, [ebx+0x250]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00202F39 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 00202F3F movss xmm0, dword ptr [eax+0x144]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00202F47 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 00202F4D movss xmm0, dword ptr [eax+0x148]
    c.eax = 0u;  // 00202F55 xor eax, eax
    SetLow8(c.eax, (c.edx == 0x987BC8u) ? 1u : 0u);  // 00202F5D setz al
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00202F60 movss [esp+0x18], xmm0
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 00202F68 mov [esp+0x0C], eax
    if (ua == 0) {  // 00202F6C jnz 0x00202F79
        c.edx = c.ebx;  // 00202F6E mov edx, ebx
        CallAt(c, 0x00201D40, 0x00202F75);  // 00202F70 call 0x00201D40
        W32(c.esp + 0xCu, c.eax);  // 00202F75 mov [esp+0x0C], eax
    }
    c.edi = 0x985384u;  // 00202F79 mov edi, 0x985384
    // 00202F7E mov edi, edi (filler)
loc_00202F80:
    c.esi = R32(c.edi);  // 00202F80 mov esi, [edi]
    if (c.esi == 0) goto loc_00203021;  // 00202F84 jz 0x00203021
    c.eax = R32(c.esi + 0x1360u);  // 00202F8A mov eax, [esi+0x1360]
    if (int32_t(c.eax) < 0) goto loc_00203021;  // 00202F92 jl 0x00203021
    if (c.esi == c.ebx) goto loc_00203021;  // 00202F9A jz 0x00203021
    c.eax = R32(c.esi + 0x4u);  // 00202FA0 mov eax, [esi+0x04]
    c.eax = R32(c.eax);  // 00202FA3 mov eax, [eax]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00202FA5 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x148u);  // 00202FAB subss xmm0, [eax+0x148]
    c.xmm[1] = c.xmm[0];  // 00202FB3 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00202FB6 mulss xmm1, xmm0
    if (c.xmm[1].f[0] >= F(0x83EB6Cu)) goto loc_00203021;  // 00202FC1 jnb 0x00203021
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 00202FC3 movss xmm1, dword ptr [eax+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x14u);  // 00202FCB subss xmm1, [esp+0x14]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 00202FD1 movss xmm0, dword ptr [eax+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 00202FD9 subss xmm0, [esp+0x10]
    c.xmm[2] = c.xmm[1];  // 00202FDF movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00202FE2 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00202FE6 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00202FE9 mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00202FED addss xmm2, xmm1
    if (c.xmm[2].f[0] >= F(0x83EE3Cu)) goto loc_00203021;  // 00202FF8 jnb 0x00203021
    c.eax = R32(c.esp + 0xCu);  // 00202FFA mov eax, [esp+0x0C]
    if (c.eax == 0) goto loc_00203036;  // 00203000 jz 0x00203036
    c.ecx = R32(c.esi + 0x39Cu);  // 00203002 mov ecx, [esi+0x39C]
    ua = c.ecx;
    c.eax = c.esi + 0x39Cu;  // 0020300A lea eax, [esi+0x39C]
    if (ua == 0) goto loc_00203021;  // 00203010 jz 0x00203021
    CallAt(c, 0x00013860, 0x00203017);  // 00203012 call 0x00013860
    c.ecx = R32(c.eax + 0x244u);  // 00203017 mov ecx, [eax+0x244]
    if (c.ecx != 0) goto loc_00203036;  // 0020301F jnz 0x00203036
loc_00203021:
    c.edi = c.edi + 0x4u;  // 00203021 add edi, 0x04
    if (int32_t(c.edi) < int32_t(0x985404u)) goto loc_00202F80;  // 0020302A jl 0x00202F80
    c.edi = Pop(c);  // 00203030 pop edi
    c.esi = Pop(c);  // 00203031 pop esi
    c.esp = c.ebp;  // 00203032 mov esp, ebp
    c.ebp = Pop(c);  // 00203034 pop ebp
    return Ret(c);  // 00203035 ret
loc_00203036:
    c.ecx = R32(c.esi);  // 00203036 mov ecx, [esi]
    W32(c.ebx + 0x1390u, c.ecx);  // 00203038 mov [ebx+0x1390], ecx
loc_0020303E:
    c.edi = Pop(c);  // 0020303E pop edi
    c.esi = Pop(c);  // 0020303F pop esi
    c.esp = c.ebp;  // 00203040 mov esp, ebp
    c.ebp = Pop(c);  // 00203042 pop ebp
    return Ret(c);  // 00203043 ret
}

// Actor_IsAtGoal (00203050)
// the actor is at its goal: level with the sentient's goal (+0xc, the height difference squared at most
// 0x0083eb6c) and within the goal radius on the ground; and with a path (+0x740) that ends at the goal (+0x750),
// no longer than the goal radius (+0x18) times 0x0083eba8. eax goes to Actor_GetGoalRadius; esp, edi and esi are the
// game's at entry; xmm0 as the game leaves it
void Actor_IsAtGoal(X86Context& c) {
    Push(c, c.edi);  // 00203050 push edi
    c.edi = c.ecx;  // 00203051 mov edi, ecx
    Push(c, c.eax);  // 00203053 push eax
    CallAt(c, 0x00201E90, 0x00203059);  // 00203054 call 0x00201E90
    c.eax = R32(c.edi);  // 00203059 mov eax, [edi]
    c.ecx = R32(c.edi + 0x4u);  // 0020305B mov ecx, [edi+0x04]
    LoadSS(c, 1, R32(c.eax + 0x148u));  // 0020305E movss xmm1, dword ptr [eax+0x148]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x14u);  // 00203066 subss xmm1, [ecx+0x14]
    LoadSS(c, 2, R32(c.eax + 0x140u));  // 0020306B movss xmm2, dword ptr [eax+0x140]
    LoadSS(c, 3, R32(c.eax + 0x144u));  // 00203073 movss xmm3, dword ptr [eax+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0xCu);  // 0020307B subss xmm2, [ecx+0x0C]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx + 0x10u);  // 00203080 subss xmm3, [ecx+0x10]
    c.eax = c.eax + 0x140u;  // 00203085 add eax, 0x140
    c.xmm[4] = c.xmm[1];  // 0020308A movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0020308D mulss xmm4, xmm1
    if (c.xmm[4].f[0] > F(0x83EB6Cu)) goto loc_00203117;  // 00203098 jnbe 0x00203117
    c.xmm[1] = c.xmm[3];  // 0020309A movaps xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0020309D mulss xmm1, xmm3
    c.xmm[3] = c.xmm[2];  // 002030A1 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002030A4 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 002030A8 movaps xmm2, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002030AB addss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002030AF mulss xmm2, xmm0
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) goto loc_00203117;  // 002030B6 jnbe 0x00203117
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) <= int16_t(0x0u)) goto loc_0020311B;  // 002030C0 jle 0x0020311B
    LoadSS(c, 0, R32(c.edi + 0x750u));  // 002030C2 movss xmm0, dword ptr [edi+0x750]
    LoadSS(c, 1, R32(c.edi + 0x754u));  // 002030CA movss xmm1, dword ptr [edi+0x754]
    LoadSS(c, 2, R32(c.edi + 0x758u));  // 002030D2 movss xmm2, dword ptr [edi+0x758]
    c.ecx = c.edi + 0x3C0u;  // 002030DA lea ecx, [edi+0x3C0]
    c.edi = R32(c.edi + 0x4u);  // 002030E0 mov edi, [edi+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.edi + 0xCu)));  // 002030E7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020311B;  // 002030EB jp 0x0020311B
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(c.edi + 0x10u)));  // 002030F1 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020311B;  // 002030F5 jp 0x0020311B
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], F(c.edi + 0x14u)));  // 002030FB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020311B;  // 002030FF jp 0x0020311B
    LoadSS(c, 1, R32(c.edi + 0x18u));  // 00203101 movss xmm1, dword ptr [edi+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBA8u));  // 00203106 mulss xmm1, [0x0083EBA8]
    CallAt(c, 0x001FAF40, 0x00203113);  // 0020310E call 0x001FAF40
    if (c.eax == 0) goto loc_0020311B;  // 00203115 jz 0x0020311B
loc_00203117:
    c.eax = 0u;  // 00203117 xor eax, eax
    c.edi = Pop(c);  // 00203119 pop edi
    return Ret(c);  // 0020311A ret
loc_0020311B:
    c.eax = 0x1u;  // 0020311B mov eax, 0x01
    c.edi = Pop(c);  // 00203120 pop edi
    return Ret(c);  // 00203121 ret
}

// Actor_ResetSentientInfo (00203130)
// the actor's entity's sight vectors (+0x430 = 0x0082eed0 four times, +0x440 its sign flipped by the mask
// 0x0082e0b0) and its sentient records' +0x10 times (+0x860) cleared, +0x844 cleared; xmm0 and xmm1 as the game
// leaves them
void Actor_ResetSentientInfo(X86Context& c) {
    Push(c, c.ebp);  // 00203130 push ebp
    c.ebp = c.esp;  // 00203131 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00203133 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00203136 sub esp, 0x10
    LoadSS(c, 0, R32(0x82EED0u));  // 00203139 movss xmm0, dword ptr [0x0082EED0]
    c.ecx = R32(c.eax);  // 00203141 mov ecx, [eax]
    c.ecx = c.ecx + 0x430u;  // 00203143 add ecx, 0x430
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00203149 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0020314F movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00203155 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 0020315B movss [esp], xmm0
    c.xmm[0] = M128(c.esp);  // 00203160 movaps xmm0, [esp]
    M128(c.esp) = c.xmm[0];  // 00203164 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 00203168 mov edx, [esp]
    W32(c.ecx, c.edx);  // 0020316B mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0020316D mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00203171 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 00203174 mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 00203178 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 0020317B mov edx, [esp+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 0020317F mov [ecx+0x0C], edx
    c.ecx = R32(c.eax);  // 00203182 mov ecx, [eax]
    c.xmm[0] = M128(c.ecx + 0x430u);  // 00203184 movaps xmm0, [ecx+0x430]
    c.xmm[1] = M128(0x82E0B0u);  // 0020318B movaps xmm1, [0x0082E0B0]
    c.ecx = c.ecx + 0x440u;  // 00203192 add ecx, 0x440
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 00203198 xorps xmm1, xmm0
    M128(c.esp) = c.xmm[1];  // 0020319B movaps [esp], xmm1
    c.edx = R32(c.esp);  // 0020319F mov edx, [esp]
    W32(c.ecx, c.edx);  // 002031A2 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 002031A4 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 002031A8 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 002031AB mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 002031AF mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 002031B2 mov edx, [esp+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 002031B6 mov [ecx+0x0C], edx
    W32(c.eax + 0x844u, 0x0u);  // 002031B9 mov dword ptr [eax+0x844], 0x00
    c.eax = c.eax + 0x860u;  // 002031C3 add eax, 0x860
    c.ecx = 0x21u;  // 002031C8 mov ecx, 0x21
    // 002031CD lea ecx, [ecx] (filler)
loc_002031D0:
    W32(c.eax, 0x0u);  // 002031D0 mov dword ptr [eax], 0x00
    c.eax = c.eax + 0x50u;  // 002031D6 add eax, 0x50
    c.ecx = c.ecx - 1u;  // 002031D9 dec ecx
    if (c.ecx != 0) goto loc_002031D0;  // 002031DA jnz 0x002031D0
    c.esp = c.ebp;  // 002031DC mov esp, ebp
    c.ebp = Pop(c);  // 002031DE pop ebp
    return Ret(c);  // 002031DF ret
}

// Sentient_SetGoalPoint (00203550)
// the sentient's goal becomes the point (+0xc) and its goal yaw is cleared (+0x20 = -1): a new point drops the goal
// node (+0x50, with the claim it held) and +8, and its actor (entity +0x240) clears its path, +0x834, and notes
// whether it is at the goal already (+0x7df). esp is the game's at entry (its argument slot's low word is cleared,
// as the game does); eax as the game leaves it
void Sentient_SetGoalPoint(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB34u));  // 00203550 movss xmm0, dword ptr [0x0083EB34]
    Push(c, c.ebx);  // 00203558 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00203559 mov ebx, [esp+0x08]
    W32(c.ebx + 0x20u, c.xmm[0].u[0]);  // 0020355D movss [ebx+0x20], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 00203562 movss xmm0, dword ptr [ecx]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebx + 0xCu)));  // 0020356A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020358E;  // 0020356E jp 0x0020358E
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 00203570 movss xmm0, dword ptr [ecx+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebx + 0x10u)));  // 00203579 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020358E;  // 0020357D jp 0x0020358E
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 0020357F movss xmm0, dword ptr [ecx+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebx + 0x14u)));  // 00203588 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00203604;  // 0020358C jnp 0x00203604
loc_0020358E:
    c.eax = R32(c.ecx);  // 0020358E mov eax, [ecx]
    Push(c, c.ebp);  // 00203590 push ebp
    W32(c.ebx + 0xCu, c.eax);  // 00203591 mov [ebx+0x0C], eax
    c.edx = R32(c.ecx + 0x4u);  // 00203594 mov edx, [ecx+0x04]
    c.ebp = 0u;  // 00203597 xor ebp, ebp
    W32(c.ebx + 0x10u, c.edx);  // 00203599 mov [ebx+0x10], edx
    c.eax = R32(c.ecx + 0x8u);  // 0020359C mov eax, [ecx+0x08]
    Push(c, c.edi);  // 0020359F push edi
    W16(c.esp + 0x10u, uint16_t((c.ebp & 0xFFFF)));  // 002035A0 mov word ptr [esp+0x10], bp
    c.ecx = R32(c.esp + 0x10u);  // 002035A5 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 002035A9 push ecx
    W32(c.ebx + 0x14u, c.eax);  // 002035AA mov [ebx+0x14], eax
    W32(c.ebx + 0x8u, c.ebp);  // 002035AD mov [ebx+0x08], ebp
    CallAt(c, 0x00200A00, 0x002035B5);  // 002035B0 call 0x00200A00
    c.edx = R32(c.ebx);  // 002035B5 mov edx, [ebx]
    c.edi = R32(c.edx + 0x240u);  // 002035B7 mov edi, [edx+0x240]
    if (c.edi != c.ebp) {  // 002035BF jz 0x00203602
        c.ebx = R32(c.edi);  // 002035C1 mov ebx, [edi]
        Push(c, c.esi);  // 002035C3 push esi
        c.esi = c.edi + 0x3C0u;  // 002035C4 lea esi, [edi+0x3C0]
        c.ebx = c.ebx + 0x140u;  // 002035CA add ebx, 0x140
        CallAt(c, 0x001FEE70, 0x002035D5);  // 002035D0 call 0x001FEE70
        W16(c.esi + 0x380u, uint16_t((c.ebp & 0xFFFF)));  // 002035D5 mov word ptr [esi+0x380], bp
        W16(c.esi + 0x382u, uint16_t((c.ebp & 0xFFFF)));  // 002035DC mov word ptr [esi+0x382], bp
        W32(c.edi + 0x7C4u, c.ebp);  // 002035E3 mov [edi+0x7C4], ebp
        c.eax = 0x1u;  // 002035E9 mov eax, 0x01
        c.ecx = c.edi;  // 002035EE mov ecx, edi
        W32(c.edi + 0x834u, c.ebp);  // 002035F0 mov [edi+0x834], ebp
        CallAt(c, 0x00203050, 0x002035FB);  // 002035F6 call 0x00203050
        W8(c.edi + 0x7DFu, uint8_t((c.eax & 0xFF)));  // 002035FB mov byte ptr [edi+0x7DF], al
        c.esi = Pop(c);  // 00203601 pop esi
    }
    c.edi = Pop(c);  // 00203602 pop edi
    c.ebp = Pop(c);  // 00203603 pop ebp
loc_00203604:
    c.ebx = Pop(c);  // 00203604 pop ebx
    return Ret(c, 0x4);  // 00203605 ret 0x04
}

// Actor_RegisterSuppression (00203610)
// notes that the sentient (the argument) is suppressing the actor (ecx) from the line through point (eax) and
// point (ebx): for an actor that counts suppressions (+0x1308 not 0), and unless the sentient's entity has no
// client and its team is not the one the actor's team is wary of (0 -> none, 1 -> 2, 2 -> 1), a slot of the
// actor's 4 (0x001fa950) gets the time (+0x12a8), the sentient (+0x12ac) and the line's plane facing away from the
// actor's entity (+0x12b0, d at +0x12b8). A teammate's (+0x12bc = 1) clears the actor's path when it has one and
// tells the AI events (0x002b75c0); an enemy's goes to 0x000265a0 with its entity's +0x224 in the argument's slot.
// xmm0..xmm5 as the game leaves them; eax as the last call leaves it (not a result: a notify the entity has
// callbacks for leaves a stack address there, which differs from the game's)
void Actor_RegisterSuppression(X86Context& c) {
    float fa = 0, fb = 0;
    c.xmm[3] = X86Xmm{};  // 00203610 xorps xmm3, xmm3
    c.esp = c.esp - 0x14u;  // 00203613 sub esp, 0x14
    Push(c, c.ebp);  // 00203616 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 00203617 mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 0020361B push esi
    Push(c, c.edi);  // 0020361C push edi
    c.edi = c.ecx;  // 0020361D mov edi, ecx
    c.xmm[0].f[0] = float(int32_t(R32(c.edi + 0x1308u)));  // 0020361F cvtsi2ss xmm0, [edi+0x1308]
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    c.esi = c.eax;  // 0020362A mov esi, eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0020362C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00203775;  // 00203630 jnp 0x00203775
    c.ecx = R32(c.ebp);  // 00203636 mov ecx, [ebp]
    c.edx = R32(c.ecx + 0x23Cu);  // 00203639 mov edx, [ecx+0x23C]
    c.eax = 0u;  // 0020363F xor eax, eax
    if (c.edx == c.eax) {  // 00203643 jnz 0x00203674
        c.edx = R32(c.edi + 0x4u);  // 00203645 mov edx, [edi+0x04]
        c.ecx = R32(c.ebp + 0x4u);  // 00203648 mov ecx, [ebp+0x04]
        W32(c.esp + 0xCu, c.eax);  // 0020364B mov [esp+0x0C], eax
        W32(c.esp + 0x18u, c.eax);  // 0020364F mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, c.eax);  // 00203653 mov [esp+0x1C], eax
        c.eax = R32(c.edx + 0x4u);  // 00203657 mov eax, [edx+0x04]
        W32(c.esp + 0x10u, 0x2u);  // 0020365A mov dword ptr [esp+0x10], 0x02
        W32(c.esp + 0x14u, 0x1u);  // 00203662 mov dword ptr [esp+0x14], 0x01
        if (c.ecx != R32(c.esp + c.eax * 4 + 0xCu)) goto loc_00203775;  // 0020366E jnz 0x00203775
    }
    Push(c, c.ebp);  // 00203674 push ebp
    CallAt(c, 0x001FA950, 0x0020367A);  // 00203675 call 0x001FA950
    c.edx = R32(c.edi + 0x4u);  // 0020367A mov edx, [edi+0x04]
    W8(c.edx + 0x5Au, uint8_t(0x0u));  // 0020367D mov byte ptr [edx+0x5A], 0x00
    c.edx = R32(0x98540Cu);  // 00203681 mov edx, [0x0098540C]
    c.ecx = c.eax + c.eax * 2 + 0x255u;  // 00203687 lea ecx, [eax+eax*2+0x255]
    W32(c.edi + c.ecx * 8, c.edx);  // 0020368E mov [edi+ecx*8], edx
    c.eax = c.eax + c.eax * 2;  // 00203691 lea eax, [eax+eax*2]
    W32(c.edi + c.eax * 8 + 0x12ACu, c.ebp);  // 00203694 mov [edi+eax*8+0x12AC], ebp
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0020369B movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x4u);  // 002036A0 subss xmm0, [ebx+0x04]
    LoadSS(c, 1, R32(c.ebx));  // 002036A5 movss xmm1, dword ptr [ebx]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi);  // 002036A9 subss xmm1, [esi]
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 002036AD movss xmm2, dword ptr [esi+0x04]
    LoadSS(c, 4, R32(c.esi));  // 002036B2 movss xmm4, dword ptr [esi]
    c.ecx = R32(c.edi);  // 002036B6 mov ecx, [edi]
    LoadSS(c, 5, R32(c.ecx + 0x140u));  // 002036B8 movss xmm5, dword ptr [ecx+0x140]
    c.eax = c.edi + c.eax * 8;  // 002036C0 lea eax, [edi+eax*8]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002036C3 mulss xmm4, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002036C7 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002036CB addss xmm2, xmm4
    LoadSS(c, 4, R32(c.ecx + 0x144u));  // 002036CF movss xmm4, dword ptr [ecx+0x144]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002036D7 mulss xmm4, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 002036DB mulss xmm5, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002036DF addss xmm4, xmm5
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 002036E6 jbe 0x00203703
        c.xmm[4] = c.xmm[3];  // 002036E8 movaps xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002036EB subss xmm4, xmm0
        c.xmm[0] = c.xmm[4];  // 002036EF movaps xmm0, xmm4
        c.xmm[4] = c.xmm[3];  // 002036F2 movaps xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002036F5 subss xmm4, xmm1
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 002036F9 subss xmm3, xmm2
        c.xmm[1] = c.xmm[4];  // 002036FD movaps xmm1, xmm4
        c.xmm[2] = c.xmm[3];  // 00203700 movaps xmm2, xmm3
    }
    W32(c.eax + 0x12B0u, c.xmm[0].u[0]);  // 00203703 movss [eax+0x12B0], xmm0
    W32(c.eax + 0x12B4u, c.xmm[1].u[0]);  // 0020370B movss [eax+0x12B4], xmm1
    W32(c.eax + 0x12B8u, c.xmm[2].u[0]);  // 00203713 movss [eax+0x12B8], xmm2
    c.ecx = R32(c.edi + 0x4u);  // 0020371B mov ecx, [edi+0x04]
    c.edx = R32(c.ecx + 0x4u);  // 0020371E mov edx, [ecx+0x04]
    if (c.edx == R32(c.ebp + 0x4u)) {  // 00203724 jnz 0x00203755
        W32(c.eax + 0x12BCu, 0x1u);  // 00203726 mov dword ptr [eax+0x12BC], 0x01
        if (int16_t(uint32_t(R16(c.edi + 0x740u))) > int16_t(0x0u)) {  // 00203738 jle 0x0020373F
            CallAt(c, 0x001FFDB0, 0x0020373F);  // 0020373A call 0x001FFDB0
        }
        c.eax = R32(0x97A730u);  // 0020373F mov eax, [0x0097A730]
        c.esi = R32(c.edi);  // 00203744 mov esi, [edi]
        Push(c, c.eax);  // 00203746 push eax
        CallAt(c, 0x002B75C0, 0x0020374C);  // 00203747 call 0x002B75C0
        c.edi = Pop(c);  // 0020374C pop edi
        c.esi = Pop(c);  // 0020374D pop esi
        c.ebp = Pop(c);  // 0020374E pop ebp
        c.esp = c.esp + 0x14u;  // 0020374F add esp, 0x14
        return Ret(c, 0x4);  // 00203752 ret 0x04
    }
    c.ecx = R32(c.ebp);  // 00203755 mov ecx, [ebp]
    c.edx = R32(c.ecx + 0x224u);  // 00203758 mov edx, [ecx+0x224]
    c.ecx = R32(0x97A7F4u);  // 0020375E mov ecx, [0x0097A7F4]
    c.edi = R32(c.edi);  // 00203764 mov edi, [edi]
    c.eax = c.esp + 0x24u;  // 00203766 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0020376A push eax
    Push(c, c.ecx);  // 0020376B push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0020376C mov [esp+0x2C], edx
    CallAt(c, 0x000265A0, 0x00203775);  // 00203770 call 0x000265A0
loc_00203775:
    c.edi = Pop(c);  // 00203775 pop edi
    c.esi = Pop(c);  // 00203776 pop esi
    c.ebp = Pop(c);  // 00203777 pop ebp
    c.esp = c.esp + 0x14u;  // 00203778 add esp, 0x14
    return Ret(c, 0x4);  // 0020377B ret 0x04
}

// Actor_ShotAt (00203780)
// the actor is shot at by an entity (its owner handle +0x224 live, with a sentient +0x244) along the line from -> to:
// unless the actor's entity ignores attackers (flag 0x10000000 at +0x2a4), it notes the attacker and where it is
// (Actor_WasAttackedBy, Actor_RecordSentientPosition); with quiet 0, the line goes to Actor_RegisterSuppression when
// the actor has no enemy (sentient +0x3c) or its enemy is farther than 0x0083efa0 (squared). eax as the game leaves it
void Actor_ShotAt(X86Context& c) {
    Push(c, c.ebx);  // 00203780 push ebx
    Push(c, c.ebp);  // 00203781 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00203782 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00203786 push esi
    c.esi = c.ecx;  // 00203787 mov esi, ecx
    c.ebx = c.eax;  // 00203789 mov ebx, eax
    c.eax = R32(c.esi);  // 0020378B mov eax, [esi]
    if (c.eax != 0) {  // 0020378F jz 0x002037A1
        if ((R32(c.eax + 0x2A4u) & 0x10000000u) != 0) goto loc_0020389C;  // 0020379B jnz 0x0020389C
    }
    c.ecx = R32(c.edi + 0x224u);  // 002037A1 mov ecx, [edi+0x224]
    c.eax = c.ecx;  // 002037A7 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002037A9 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0020389C;  // 002037B3 jnl 0x0020389C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002037B9 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002037C0 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0020389C;  // 002037C5 jnz 0x0020389C
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 002037CB mov ecx, [eax*8+0x97A968]
    if (c.ecx == 0) goto loc_0020389C;  // 002037D4 jz 0x0020389C
    c.eax = R32(c.edi + 0x244u);  // 002037DA mov eax, [edi+0x244]
    if (c.eax == 0) goto loc_0020389C;  // 002037E2 jz 0x0020389C
    c.ecx = c.esi;  // 002037E8 mov ecx, esi
    CallAt(c, 0x001FB3F0, 0x002037EF);  // 002037EA call 0x001FB3F0
    c.ecx = R32(c.edi + 0x244u);  // 002037EF mov ecx, [edi+0x244]
    CallAt(c, 0x00200050, 0x002037FA);  // 002037F5 call 0x00200050
    c.eax = R32(c.esp + 0x14u);  // 002037FA mov eax, [esp+0x14]
    if (c.eax != 0) goto loc_0020389C;  // 00203800 jnz 0x0020389C
    c.eax = R32(c.esi + 0x4u);  // 00203806 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_0020388C;  // 0020380B jz 0x0020388C
    c.eax = R32(c.eax + 0x3Cu);  // 0020380D mov eax, [eax+0x3C]
    if (c.eax == 0) goto loc_0020388C;  // 00203812 jz 0x0020388C
    c.eax = R32(c.eax);  // 00203814 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00203816 mov ecx, [esi]
    LoadSS(c, 2, R32(c.eax + 0x144u));  // 00203818 movss xmm2, dword ptr [eax+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x144u);  // 00203820 subss xmm2, [ecx+0x144]
    LoadSS(c, 1, R32(c.eax + 0x140u));  // 00203828 movss xmm1, dword ptr [eax+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x140u);  // 00203830 subss xmm1, [ecx+0x140]
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 00203838 movss xmm0, dword ptr [eax+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x148u);  // 00203840 subss xmm0, [ecx+0x148]
    c.eax = c.eax + 0x140u;  // 00203848 add eax, 0x140
    c.ecx = c.ecx + 0x140u;  // 0020384D add ecx, 0x140
    c.xmm[3] = c.xmm[2];  // 00203853 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00203856 mulss xmm3, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0020385A mulss xmm0, xmm0
    c.xmm[2] = c.xmm[1];  // 0020385E movaps xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00203861 addss xmm0, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00203865 mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00203869 addss xmm0, xmm2
    if (!(c.xmm[0].f[0] > F(0x83EFA0u))) goto loc_0020389C;  // 00203874 jbe 0x0020389C
    c.eax = R32(c.edi + 0x244u);  // 00203876 mov eax, [edi+0x244]
    Push(c, c.eax);  // 0020387C push eax
    c.ecx = c.esi;  // 0020387D mov ecx, esi
    c.eax = c.ebp;  // 0020387F mov eax, ebp
    CallAt(c, 0x00203610, 0x00203886);  // 00203881 call 0x00203610
    c.esi = Pop(c);  // 00203886 pop esi
    c.ebp = Pop(c);  // 00203887 pop ebp
    c.ebx = Pop(c);  // 00203888 pop ebx
    return Ret(c, 0x8);  // 00203889 ret 0x08
loc_0020388C:
    c.ecx = R32(c.edi + 0x244u);  // 0020388C mov ecx, [edi+0x244]
    Push(c, c.ecx);  // 00203892 push ecx
    c.ecx = c.esi;  // 00203893 mov ecx, esi
    c.eax = c.ebp;  // 00203895 mov eax, ebp
    CallAt(c, 0x00203610, 0x0020389C);  // 00203897 call 0x00203610
loc_0020389C:
    c.esi = Pop(c);  // 0020389C pop esi
    c.ebp = Pop(c);  // 0020389D pop ebp
    c.ebx = Pop(c);  // 0020389E pop ebx
    return Ret(c, 0x8);  // 0020389F ret 0x08
}

// Actor_IsCoverValidAgainst (002038B0)
// the cover node (eax, or the node of the actor's sentient +0x48) covers the actor (edx) against the enemy (the
// first argument, else the actor's +0x1310 at +0x2c0): the enemy is more than its type's near distance away and its
// yaw from the node, less the node's yaw (+0x50) as a 16-bit angle, is inside the type's arc. The type's record
// goes to *second argument when that is not 0; the arc's ends are kept in the argument slots (esp+8 the high end,
// esp+4 the low). eax and xmm0..xmm4 as the game leaves them
void Actor_IsCoverValidAgainst(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x20u;  // 002038B0 sub esp, 0x20
    Push(c, c.ebx);  // 002038B3 push ebx
    c.ebx = R32(c.esp + 0x28u);  // 002038B4 mov ebx, [esp+0x28]
    Push(c, c.ebp);  // 002038B8 push ebp
    c.ebp = R32(c.esp + 0x30u);  // 002038B9 mov ebp, [esp+0x30]
    Push(c, c.esi);  // 002038BD push esi
    Push(c, c.edi);  // 002038BE push edi
    c.esi = c.eax;  // 002038BF mov esi, eax
    c.edi = 0u;  // 002038C1 xor edi, edi
    if (c.esi != 0) goto loc_00203915;  // 002038C5 jnz 0x00203915
    c.eax = R32(c.edx + 0x4u);  // 002038C7 mov eax, [edx+0x04]
    c.eax = c.eax + 0x48u;  // 002038CA add eax, 0x48
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 002038CD mov ax, word ptr [eax]
    if ((c.eax & 0xFFFF) != 0) {  // 002038D3 jz 0x002038DB
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002038DF;  // 002038D9 jnz 0x002038DF
    }
    c.eax = 0u;  // 002038DB xor eax, eax
    goto loc_0020390B;  // 002038DD jmp 0x0020390B
loc_002038DF:
    c.esi = R32(0x95F4F4u);  // 002038DF mov esi, [0x0095F4F4]
    c.ecx = 0u;  // 002038E5 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002038E7 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002038EA shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002038EE dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002038EF movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 002038F2 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == 0) {  // 002038F8 jnz 0x002038FE
        c.eax = 0u;  // 002038FA xor eax, eax
        goto loc_0020390B;  // 002038FC jmp 0x0020390B
    }
    c.esi = R32(c.ecx + 0x10u);  // 002038FE mov esi, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 00203901 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00203906 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 00203909 add eax, esi
loc_0020390B:
    ua = c.eax;
    c.esi = c.eax;  // 0020390D mov esi, eax
    if (ua == 0) goto loc_00203D87;  // 0020390F jz 0x00203D87
loc_00203915:
    c.eax = R32(c.esi + 0x28u);  // 00203915 mov eax, [esi+0x28]
    c.eax = c.eax + 0xFFFFFFFEu;  // 00203918 add eax, 0xFFFFFFFE
    if (c.eax > 0x9u) goto loc_00203D87;  // 0020391E jnbe 0x00203D87
    switch (R32(c.eax * 4 + 0x203DACu)) {  // 00203924 jmp [eax*4+0x203DAC]
    case 0x20392Bu: goto loc_0020392B;
    case 0x203935u: goto loc_00203935;
    case 0x20393Fu: goto loc_0020393F;
    case 0x203967u: goto loc_00203967;
    case 0x203976u: goto loc_00203976;
    case 0x203993u: goto loc_00203993;
    case 0x2039A2u: goto loc_002039A2;
    case 0x2039BFu: goto loc_002039BF;
    case 0x2039C6u: goto loc_002039C6;
    case 0x2039E3u: goto loc_002039E3;
    default: return Jump(c, R32(c.eax * 4 + 0x203DACu));
    }
loc_0020392B:
    c.edi = 0x987B18u;  // 0020392B mov edi, 0x987B18
    goto loc_002039CB;  // 00203930 jmp 0x002039CB
loc_00203935:
    c.edi = 0x987AD8u;  // 00203935 mov edi, 0x987AD8
    goto loc_002039CB;  // 0020393A jmp 0x002039CB
loc_0020393F:
    LoadSS(c, 0, R32(0x83EFB4u));  // 0020393F movss xmm0, dword ptr [0x0083EFB4]
    LoadSS(c, 2, R32(0x83EFB0u));  // 00203947 movss xmm2, dword ptr [0x0083EFB0]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0020394F movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EE38u));  // 00203955 movss xmm0, dword ptr [0x0083EE38]
    c.edi = 0x987AF8u;  // 0020395D mov edi, 0x987AF8
    goto loc_00203A06;  // 00203962 jmp 0x00203A06
loc_00203967:
    LoadSS(c, 0, R32(0x83EFACu));  // 00203967 movss xmm0, dword ptr [0x0083EFAC]
    c.edi = 0x987B08u;  // 0020396F mov edi, 0x987B08
    goto loc_002039F0;  // 00203974 jmp 0x002039F0
loc_00203976:
    LoadSS(c, 0, R32(0x83EFB4u));  // 00203976 movss xmm0, dword ptr [0x0083EFB4]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0020397E movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EF1Cu));  // 00203984 movss xmm0, dword ptr [0x0083EF1C]
    c.edi = 0x987AE8u;  // 0020398C mov edi, 0x987AE8
    goto loc_002039FE;  // 00203991 jmp 0x002039FE
loc_00203993:
    LoadSS(c, 0, R32(0x83EFACu));  // 00203993 movss xmm0, dword ptr [0x0083EFAC]
    c.edi = 0x987B38u;  // 0020399B mov edi, 0x987B38
    goto loc_002039F0;  // 002039A0 jmp 0x002039F0
loc_002039A2:
    LoadSS(c, 0, R32(0x83EFB4u));  // 002039A2 movss xmm0, dword ptr [0x0083EFB4]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002039AA movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EF1Cu));  // 002039B0 movss xmm0, dword ptr [0x0083EF1C]
    c.edi = 0x987B28u;  // 002039B8 mov edi, 0x987B28
    goto loc_002039FE;  // 002039BD jmp 0x002039FE
loc_002039BF:
    c.edi = 0x987AC8u;  // 002039BF mov edi, 0x987AC8
    goto loc_002039CB;  // 002039C4 jmp 0x002039CB
loc_002039C6:
    c.edi = 0x987AA8u;  // 002039C6 mov edi, 0x987AA8
loc_002039CB:
    LoadSS(c, 0, R32(0x83EFACu));  // 002039CB movss xmm0, dword ptr [0x0083EFAC]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002039D3 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EF1Cu));  // 002039D9 movss xmm0, dword ptr [0x0083EF1C]
    goto loc_002039FE;  // 002039E1 jmp 0x002039FE
loc_002039E3:
    LoadSS(c, 0, R32(0x83EFB4u));  // 002039E3 movss xmm0, dword ptr [0x0083EFB4]
    c.edi = 0x987AB8u;  // 002039EB mov edi, 0x987AB8
loc_002039F0:
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002039F0 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EE38u));  // 002039F6 movss xmm0, dword ptr [0x0083EE38]
loc_002039FE:
    LoadSS(c, 2, R32(0x83EFA8u));  // 002039FE movss xmm2, dword ptr [0x0083EFA8]
loc_00203A06:
    ua = c.ebx;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00203A08 movss [esp+0x34], xmm0
    if (ua != 0) {  // 00203A0E jz 0x00203A2C
        c.eax = R32(c.ebx);  // 00203A10 mov eax, [ebx]
        LoadSS(c, 0, R32(c.eax + 0x140u));  // 00203A12 movss xmm0, dword ptr [eax+0x140]
        LoadSS(c, 3, R32(c.eax + 0x144u));  // 00203A1A movss xmm3, dword ptr [eax+0x144]
        LoadSS(c, 4, R32(c.eax + 0x148u));  // 00203A22 movss xmm4, dword ptr [eax+0x148]
        goto loc_00203A52;  // 00203A2A jmp 0x00203A52
    }
    c.eax = R32(c.edx + 0x1310u);  // 00203A2C mov eax, [edx+0x1310]
    if (c.eax == 0) goto loc_00203D87;  // 00203A34 jz 0x00203D87
    LoadSS(c, 0, R32(c.eax + 0x2C0u));  // 00203A3A movss xmm0, dword ptr [eax+0x2C0]
    LoadSS(c, 3, R32(c.eax + 0x2C4u));  // 00203A42 movss xmm3, dword ptr [eax+0x2C4]
    LoadSS(c, 4, R32(c.eax + 0x2C8u));  // 00203A4A movss xmm4, dword ptr [eax+0x2C8]
loc_00203A52:
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esi + 0x48u);  // 00203A52 subss xmm3, [esi+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x44u);  // 00203A57 subss xmm0, [esi+0x44]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esi + 0x4Cu);  // 00203A5C subss xmm4, [esi+0x4C]
    c.xmm[1] = c.xmm[0];  // 00203A61 movaps xmm1, xmm0
    c.xmm[0] = c.xmm[3];  // 00203A64 movaps xmm0, xmm3
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00203A67 movss [esp+0x24], xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 00203A6D mulss xmm1, xmm1
    c.xmm[3] = c.xmm[4];  // 00203A71 movaps xmm3, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00203A74 mulss xmm3, xmm4
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00203A78 movss [esp+0x28], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 00203A7E mulss xmm0, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00203A82 addss xmm3, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00203A86 addss xmm3, xmm0
    fa = c.xmm[2].f[0]; fb = c.xmm[3].f[0];
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00203A8D movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00203A93 movss [esp+0x1C], xmm1
    if (fa > fb) goto loc_00203D87;  // 00203A99 jnbe 0x00203D87
    x87_push(c, double(F(c.esp + 0x24u)));  // 00203A9F fld [esp+0x24]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00203AA3 fabs
    FstpF(c, c.esp + 0x18u);  // 00203AA5 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00203AA9 fld [esp+0x18]
    FstpF(c, c.esp + 0x14u);  // 00203AAD fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x28u)));  // 00203AB1 fld [esp+0x28]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00203AB5 fabs
    FstpF(c, c.esp + 0x18u);  // 00203AB7 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00203ABB fld [esp+0x18]
    FstpF(c, c.esp + 0x10u);  // 00203ABF fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 00203AC3 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00203AC7 fadd [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 00203ACB fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00203AD1 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00203AD3 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00203AD5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00203AD9 jp 0x00203AE3
        c.xmm[0] = X86Xmm{};  // 00203ADB xorps xmm0, xmm0
        goto loc_00203D41;  // 00203ADE jmp 0x00203D41
    }
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00203AE3 fld [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00203AE7 fadd [esp+0x20]
    CallAt(c, 0x0033ACF4, 0x00203AF0);  // 00203AEB call 0x0033ACF4
    FstpF(c, c.esp + 0x20u);  // 00203AF0 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 00203AF4 fld [esp+0x20]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00203AF8 movss xmm0, dword ptr [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00203AFE fdivr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00203B04 movss xmm1, dword ptr [esp+0x14]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x18u);  // 00203B0D fstp [esp+0x18]
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 00203B11 movss xmm4, dword ptr [esp+0x18]
    if (fa > fb) {  // 00203B17 jbe 0x00203C2A
        LoadSS(c, 0, R32(0x83EB24u));  // 00203B1D movss xmm0, dword ptr [0x0083EB24]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00203B25 mulss xmm4, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 00203B2C movss [esp+0x10], xmm4
        if (fa > fb) {  // 00203B32 jbe 0x00203B88
            c.xmm[2] = c.xmm[4];  // 00203B34 movaps xmm2, xmm4
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00203B37 mulss xmm2, xmm4
            c.xmm[0] = c.xmm[2];  // 00203B3B movaps xmm0, xmm2
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00203B3E mulss xmm0, xmm4
            c.xmm[1] = c.xmm[0];  // 00203B42 movaps xmm1, xmm0
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 00203B45 mulss xmm0, [0x0083EE9C]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00203B4D mulss xmm1, xmm2
            c.xmm[3] = c.xmm[1];  // 00203B51 movaps xmm3, xmm1
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 00203B54 mulss xmm1, [0x0083EE98]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00203B5C mulss xmm3, xmm2
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 00203B60 mulss xmm3, [0x0083EE94]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00203B68 addss xmm1, xmm3
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00203B6C addss xmm0, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00203B70 addss xmm0, xmm4
            c.xmm[4] = c.xmm[0];  // 00203B74 movaps xmm4, xmm0
            LoadSS(c, 0, R32(0x83ED0Cu));  // 00203B77 movss xmm0, dword ptr [0x0083ED0C]
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00203B7F subss xmm0, xmm4
            goto loc_00203D1A;  // 00203B83 jmp 0x00203D1A
        }
        x87_push(c, double(F(0x83EB20u)));  // 00203B88 fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00203B8E fsub [esp+0x10]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00203B92 fmul [0x0083EB24]
        FstpF(c, c.esp + 0x20u);  // 00203B98 fstp [esp+0x20]
        x87_push(c, double(F(c.esp + 0x20u)));  // 00203B9C fld [esp+0x20]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00203BA0 fabs
        FstpF(c, c.esp + 0x20u);  // 00203BA2 fstp [esp+0x20]
        x87_push(c, double(F(c.esp + 0x20u)));  // 00203BA6 fld [esp+0x20]
        FstpF(c, c.esp + 0x20u);  // 00203BAA fstp [esp+0x20]
        x87_push(c, double(F(c.esp + 0x20u)));  // 00203BAE fld [esp+0x20]
        CallAt(c, 0x0033ACF4, 0x00203BB7);  // 00203BB2 call 0x0033ACF4
        FstpF(c, c.esp + 0x20u);  // 00203BB7 fstp [esp+0x20]
        x87_push(c, double(F(c.esp + 0x20u)));  // 00203BBB fld [esp+0x20]
        FstpF(c, c.esp + 0x10u);  // 00203BBF fstp [esp+0x10]
        LoadSS(c, 2, R32(c.esp + 0x10u));  // 00203BC3 movss xmm2, dword ptr [esp+0x10]
        c.xmm[3] = c.xmm[2];  // 00203BC9 movaps xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00203BCC mulss xmm3, xmm2
        c.xmm[0] = c.xmm[3];  // 00203BD0 movaps xmm0, xmm3
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00203BD3 mulss xmm0, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 00203BD7 mulss xmm2, [0x0083EBA8]
        c.xmm[1] = c.xmm[0];  // 00203BDF movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 00203BE2 mulss xmm0, [0x0083EE90]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00203BEA mulss xmm1, xmm3
        c.xmm[4] = c.xmm[1];  // 00203BEE movaps xmm4, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 00203BF1 mulss xmm1, [0x0083ED2C]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00203BF9 mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 00203BFD mulss xmm4, [0x0083EE8C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00203C05 subss xmm4, xmm1
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00203C09 subss xmm4, xmm0
        LoadSS(c, 0, R32(0x83ED0Cu));  // 00203C0D movss xmm0, dword ptr [0x0083ED0C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 00203C15 subss xmm4, xmm2
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 00203C19 addss xmm4, [0x0083EE88]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00203C21 subss xmm0, xmm4
        goto loc_00203D1A;  // 00203C25 jmp 0x00203D1A
    }
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00203C2A mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00203C2E movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 00203C39 movss [esp+0x10], xmm4
    if (fa > fb) {  // 00203C3F jbe 0x00203C86
        c.xmm[2] = c.xmm[4];  // 00203C41 movaps xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00203C44 mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 00203C48 movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00203C4B mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 00203C4F movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 00203C52 mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00203C5A mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 00203C5E movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 00203C61 mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00203C69 mulss xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 00203C6D mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00203C75 addss xmm1, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00203C79 addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00203C7D addss xmm0, xmm4
        goto loc_00203D1A;  // 00203C81 jmp 0x00203D1A
    }
    x87_push(c, double(F(0x83EB20u)));  // 00203C86 fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00203C8C fsub [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00203C90 fmul [0x0083EB24]
    FstpF(c, c.esp + 0x20u);  // 00203C96 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 00203C9A fld [esp+0x20]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00203C9E fabs
    FstpF(c, c.esp + 0x20u);  // 00203CA0 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 00203CA4 fld [esp+0x20]
    FstpF(c, c.esp + 0x20u);  // 00203CA8 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 00203CAC fld [esp+0x20]
    CallAt(c, 0x0033ACF4, 0x00203CB5);  // 00203CB0 call 0x0033ACF4
    FstpF(c, c.esp + 0x20u);  // 00203CB5 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 00203CB9 fld [esp+0x20]
    FstpF(c, c.esp + 0x10u);  // 00203CBD fstp [esp+0x10]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00203CC1 movss xmm2, dword ptr [esp+0x10]
    c.xmm[3] = c.xmm[2];  // 00203CC7 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00203CCA mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 00203CCE movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00203CD1 mulss xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 00203CD5 mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 00203CDD movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 00203CE0 mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00203CE8 mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 00203CEC movaps xmm4, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 00203CEF mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00203CF7 mulss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 00203CFB mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00203D03 subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00203D07 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 00203D0B subss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 00203D0F addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 00203D17 movaps xmm0, xmm4
loc_00203D1A:
    c.xmm[1] = X86Xmm{};  // 00203D1A xorps xmm1, xmm1
    if (c.xmm[1].f[0] > F(c.esp + 0x24u)) {  // 00203D22 jbe 0x00203D33
        LoadSS(c, 2, R32(0x83ED00u));  // 00203D24 movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00203D2C subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 00203D30 movaps xmm0, xmm2
    }
    if (!(c.xmm[1].f[0] > F(c.esp + 0x28u))) goto loc_00203D41;  // 00203D38 jbe 0x00203D41
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00203D3A subss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 00203D3E movaps xmm0, xmm1
loc_00203D41:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EFA4u));  // 00203D41 mulss xmm0, [0x0083EFA4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x50u);  // 00203D49 subss xmm0, [esi+0x50]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 00203D4E mulss xmm0, [0x0083EBD8]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 00203D56 movss xmm1, dword ptr [esp+0x38]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 00203D5C movss xmm2, dword ptr [esp+0x34]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00203D62 cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 00203D66 and edx, 0xFFFF
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00203D6F cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 00203D73 mulss xmm0, [0x0083EBD4]
    if (!(fa > fb)) goto loc_00203D9A;  // 00203D7B jbe 0x00203D9A
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00203DA4;  // 00203D80 jbe 0x00203DA4
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_00203DA4;  // 00203D85 jbe 0x00203DA4
loc_00203D87:
    c.eax = 0u;  // 00203D87 xor eax, eax
loc_00203D89:
    if (c.ebp != 0) {  // 00203D8B jz 0x00203D90
        W32(c.ebp, c.edi);  // 00203D8D mov [ebp], edi
    }
    c.edi = Pop(c);  // 00203D90 pop edi
    c.esi = Pop(c);  // 00203D91 pop esi
    c.ebp = Pop(c);  // 00203D92 pop ebp
    c.ebx = Pop(c);  // 00203D93 pop ebx
    c.esp = c.esp + 0x20u;  // 00203D94 add esp, 0x20
    return Ret(c, 0x8);  // 00203D97 ret 0x08
loc_00203D9A:
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00203D87;  // 00203D9D jnbe 0x00203D87
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_00203D87;  // 00203DA2 jnbe 0x00203D87
loc_00203DA4:
    c.eax = 0x1u;  // 00203DA4 mov eax, 0x01
    goto loc_00203D89;  // 00203DA9 jmp 0x00203D89
}

// Actor_AnimStationary (00203DE0)
// Actor_FindNearbyActor, then the script to run standing (mode 7): as given when not making way (+0x1390), else
// walk (0x00987be8) at a speed of at least 1; eax and ecx as the game leaves them
void Actor_AnimStationary(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebx);  // 00203DE0 push ebx
    c.ebx = c.eax;  // 00203DE1 mov ebx, eax
    CallAt(c, 0x00202F10, 0x00203DE8);  // 00203DE3 call 0x00202F10
    c.eax = R32(c.ebx + 0x1390u);  // 00203DE8 mov eax, [ebx+0x1390]
    c.ecx = 0u;  // 00203DEE xor ecx, ecx
    if (c.eax == c.ecx) {  // 00203DF2 jnz 0x00203E0C
        W32(c.ebx + 0x254u, c.esi);  // 00203DF4 mov [ebx+0x254], esi
        W32(c.ebx + 0x27Cu, 0x7u);  // 00203DFA mov dword ptr [ebx+0x27C], 0x07
        W8(c.ebx + 0x285u, uint8_t((c.ecx & 0xFF)));  // 00203E04 mov byte ptr [ebx+0x285], cl
        c.ebx = Pop(c);  // 00203E0A pop ebx
        return Ret(c);  // 00203E0B ret
    }
    LoadSS(c, 1, R32(c.ebx + 0x2A0u));  // 00203E0C movss xmm1, dword ptr [ebx+0x2A0]
    LoadSS(c, 0, R32(c.ebx + 0x2A4u));  // 00203E14 movss xmm0, dword ptr [ebx+0x2A4]
    c.xmm[2] = c.xmm[1];  // 00203E1C movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00203E1F mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00203E23 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00203E26 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00203E2A movss xmm0, dword ptr [0x0083EB20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00203E32 addss xmm2, xmm1
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.eax = c.esi;  // 00203E39 mov eax, esi
    if (!(fa > fb)) {  // 00203E3B jnbe 0x00203E42
        c.eax = 0x987BE8u;  // 00203E3D mov eax, 0x987BE8
    }
    W32(c.ebx + 0x254u, c.eax);  // 00203E42 mov [ebx+0x254], eax
    W32(c.ebx + 0x27Cu, 0x7u);  // 00203E48 mov dword ptr [ebx+0x27C], 0x07
    W8(c.ebx + 0x285u, uint8_t((c.ecx & 0xFF)));  // 00203E52 mov byte ptr [ebx+0x285], cl
    c.ebx = Pop(c);  // 00203E58 pop ebx
    return Ret(c);  // 00203E59 ret
}

// Actor_GetAnimTree (00204060)
// the actor's entity's anim tree (+0x254), created on first use (AnimTree_Create with 0x00987a90)
void Actor_GetAnimTree(X86Context& c) {
    c.eax = R32(c.esi);  // 00204060 mov eax, [esi]
    c.ecx = R32(c.eax + 0x254u);  // 00204062 mov ecx, [eax+0x254]
    if (c.ecx == 0) {  // 0020406A jnz 0x0020408D
        c.ecx = R32(0x987A90u);  // 0020406C mov ecx, [0x00987A90]
        Push(c, c.ecx);  // 00204072 push ecx
        Push(c, c.eax);  // 00204073 push eax
        CallAt(c, 0x002C4A00, 0x00204079);  // 00204074 call 0x002C4A00
        c.edx = R32(c.esi);  // 00204079 mov edx, [esi]
        W32(c.edx + 0x254u, c.eax);  // 0020407B mov [edx+0x254], eax
        c.eax = R32(c.esi);  // 00204081 mov eax, [esi]
        c.eax = R32(c.eax + 0x254u);  // 00204083 mov eax, [eax+0x254]
        c.esp = c.esp + 0x8u;  // 00204089 add esp, 0x08
        return Ret(c);  // 0020408C ret
    }
    c.ecx = R32(c.esi);  // 0020408D mov ecx, [esi]
    c.eax = R32(c.ecx + 0x254u);  // 0020408F mov eax, [ecx+0x254]
    return Ret(c);  // 00204095 ret
}

// Actor_Exposed_CheckMoveToGoal (0021C700): exposed state: whether to move to the goal now (in: ECX, EAX)
void Actor_Exposed_CheckMoveToGoal(X86Context& c) {
    Push(c, c.ecx);  // 0021C700 push ecx
    Push(c, c.esi);  // 0021C701 push esi
    Push(c, c.edi);  // 0021C702 push edi
    c.edi = c.eax;  // 0021C703 mov edi, eax
    c.eax = R32(c.edi + 0x28u);  // 0021C705 mov eax, [edi+0x28]
    if (c.eax != 0xD7u) {  // 0021C70D jz 0x0021C716
        if (c.eax != 0xD6u) goto loc_0021C772;  // 0021C714 jnz 0x0021C772
    }
    c.esi = R32(c.edi + 0x4u);  // 0021C716 mov esi, [edi+0x04]
    Push(c, c.ebp);  // 0021C719 push ebp
    c.ebp = c.esi + 0x50u;  // 0021C71A lea ebp, [esi+0x50]
    c.eax = c.ebp;  // 0021C71D mov eax, ebp
    CallAt(c, 0x00014480, 0x0021C724);  // 0021C71F call 0x00014480
    if ((c.eax & 0xFF) == 0) goto loc_0021C771;  // 0021C726 jz 0x0021C771
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x48u)));  // 0021C728 mov ax, word ptr [esi+0x48]
    if ((c.eax & 0xFFFF) == uint32_t(R16(c.ebp))) goto loc_0021C771;  // 0021C730 jz 0x0021C771
    W16(c.esp + 0xCu, uint16_t(0x0u));  // 0021C732 mov word ptr [esp+0x0C], 0x00
    c.ecx = R32(c.esp + 0xCu);  // 0021C739 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0021C73D push ecx
    Push(c, c.esi);  // 0021C73E push esi
    CallAt(c, 0x00200960, 0x0021C744);  // 0021C73F call 0x00200960
    W32(c.edi + 0x28u, 0xC8u);  // 0021C744 mov dword ptr [edi+0x28], 0xC8
    c.edx = R32(0x98540Cu);  // 0021C74B mov edx, [0x0098540C]
    c.edx = c.edx + 1u;  // 0021C751 inc edx
    W32(c.edi + 0x2Cu, c.edx);  // 0021C752 mov [edi+0x2C], edx
    c.eax = R32(0x98540Cu);  // 0021C755 mov eax, [0x0098540C]
    c.eax = c.eax + 0x1F5u;  // 0021C75A add eax, 0x1F5
    W32(c.edi + 0x34u, c.eax);  // 0021C75F mov [edi+0x34], eax
    W32(c.edi + 0x7D0u, 0x0u);  // 0021C762 mov dword ptr [edi+0x7D0], 0x00
    CallAt(c, 0x001FFDB0, 0x0021C771);  // 0021C76C call 0x001FFDB0
loc_0021C771:
    c.ebp = Pop(c);  // 0021C771 pop ebp
loc_0021C772:
    c.eax = R32(0x98540Cu);  // 0021C772 mov eax, [0x0098540C]
    if (int32_t(c.eax) <= int32_t(R32(c.edi + 0x7D0u))) goto loc_0021C807;  // 0021C77D jle 0x0021C807
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) > int16_t(0x0u)) goto loc_0021C807;  // 0021C78B jnle 0x0021C807
    if (c.eax == R32(c.edi + 0x1360u)) {  // 0021C793 jnz 0x0021C79A
        c.eax = c.eax + 0x32u;  // 0021C795 add eax, 0x32
        goto loc_0021C79F;  // 0021C798 jmp 0x0021C79F
    }
    c.eax = c.eax + 0xBB7u;  // 0021C79A add eax, 0xBB7
loc_0021C79F:
    W32(c.edi + 0x7D0u, c.eax);  // 0021C79F mov [edi+0x7D0], eax
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x7DFu)));  // 0021C7A5 mov al, byte ptr [edi+0x7DF]
    if ((c.eax & 0xFF) != 0) goto loc_0021C7CD;  // 0021C7AD jnz 0x0021C7CD
    Push(c, 0x1u);  // 0021C7AF push 0x01
    Push(c, 0x1u);  // 0021C7B1 push 0x01
    Push(c, 0x0u);  // 0021C7B3 push 0x00
    c.eax = c.edi;  // 0021C7B5 mov eax, edi
    CallAt(c, 0x0021A180, 0x0021C7BC);  // 0021C7B7 call 0x0021A180
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) <= int16_t(0x0u)) goto loc_0021C7CD;  // 0021C7C4 jle 0x0021C7CD
    c.eax = 0x1u;  // 0021C7C6 mov eax, 0x01
    goto loc_0021C7CF;  // 0021C7CB jmp 0x0021C7CF
loc_0021C7CD:
    c.eax = 0u;  // 0021C7CD xor eax, eax
loc_0021C7CF:
    c.eax = c.eax - 1u;  // 0021C7CF dec eax
    if (c.eax != 0) {  // 0021C7D0 jz 0x0021C7E7
        c.eax = c.eax - 1u;  // 0021C7D2 dec eax
        if (c.eax != 0) goto loc_0021C807;  // 0021C7D3 jnz 0x0021C807
        c.esi = 0x1u;  // 0021C7D5 mov esi, 0x01
        c.eax = c.edi;  // 0021C7DA mov eax, edi
        CallAt(c, 0x00200110, 0x0021C7E1);  // 0021C7DC call 0x00200110
        c.edi = Pop(c);  // 0021C7E1 pop edi
        c.eax = c.esi;  // 0021C7E2 mov eax, esi
        c.esi = Pop(c);  // 0021C7E4 pop esi
        c.ecx = Pop(c);  // 0021C7E5 pop ecx
        return Ret(c);  // 0021C7E6 ret
    }
    W32(c.edi + 0x28u, 0xD6u);  // 0021C7E7 mov dword ptr [edi+0x28], 0xD6
    c.ecx = R32(0x98540Cu);  // 0021C7EE mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 0021C7F4 inc ecx
    W32(c.edi + 0x2Cu, c.ecx);  // 0021C7F5 mov [edi+0x2C], ecx
    c.edx = R32(0x98540Cu);  // 0021C7F8 mov edx, [0x0098540C]
    c.edx = c.edx + 0x1F5u;  // 0021C7FE add edx, 0x1F5
    W32(c.edi + 0x34u, c.edx);  // 0021C804 mov [edi+0x34], edx
loc_0021C807:
    c.edi = Pop(c);  // 0021C807 pop edi
    c.eax = 0u;  // 0021C808 xor eax, eax
    c.esi = Pop(c);  // 0021C80A pop esi
    c.ecx = Pop(c);  // 0021C80B pop ecx
    return Ret(c);  // 0021C80C ret
}

// Actor_FindNearbyCoverNode (0021C9D0): a cover node near the actor (in: ECX, EAX)
void Actor_FindNearbyCoverNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0021C9D0 push ecx
    c.edx = R32(0x98540Cu);  // 0021C9D1 mov edx, [0x0098540C]
    Push(c, c.ebx);  // 0021C9D7 push ebx
    c.ebx = c.ecx;  // 0021C9D8 mov ebx, ecx
    ua = uint32_t(R16(c.ebx + 0x740u)); ub = 0x0u;
    Push(c, c.esi);  // 0021C9E2 push esi
    c.esi = c.eax;  // 0021C9E3 mov esi, eax
    if (int16_t(ua) > int16_t(ub)) goto loc_0021CA38;  // 0021C9E5 jnle 0x0021CA38
    c.ecx = R32(c.ebx + 0x39Cu);  // 0021C9E7 mov ecx, [ebx+0x39C]
    c.eax = c.ecx;  // 0021C9ED mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0021C9EF and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0021CA20;  // 0021C9F9 jnl 0x0021CA20
    Push(c, c.ebp);  // 0021C9FB push ebp
    c.ebp = R32(c.eax * 8 + 0x97A96Cu);  // 0021C9FC mov ebp, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0021CA03 shr ecx, 0x0C
    ua = c.ecx; ub = c.ebp;
    c.ebp = Pop(c);  // 0021CA08 pop ebp
    if (ua != ub) goto loc_0021CA20;  // 0021CA09 jnz 0x0021CA20
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0021CA0B mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0021CA20;  // 0021CA14 jz 0x0021CA20
    c.ecx = R32(c.eax + 0x244u);  // 0021CA16 mov ecx, [eax+0x244]
    if (c.ecx != 0) goto loc_0021CA28;  // 0021CA1E jnz 0x0021CA28
loc_0021CA20:
    if (int32_t(c.edx) >= int32_t(R32(c.ebx + 0x7C0u))) goto loc_0021CA38;  // 0021CA26 jnl 0x0021CA38
loc_0021CA28:
    c.esi = Pop(c);  // 0021CA28 pop esi
    W32(c.ebx + 0x818u, 0x0u);  // 0021CA29 mov dword ptr [ebx+0x818], 0x00
    c.eax = 0u;  // 0021CA33 xor eax, eax
    c.ebx = Pop(c);  // 0021CA35 pop ebx
    c.ecx = Pop(c);  // 0021CA36 pop ecx
    return Ret(c);  // 0021CA37 ret
loc_0021CA38:
    c.eax = R32(c.ebx + 0x818u);  // 0021CA38 mov eax, [ebx+0x818]
    if (c.eax == 0) {  // 0021CA40 jnz 0x0021CAA6
        if (c.esi == 0xFFFFFFFFu) goto loc_0021CB29;  // 0021CA45 jz 0x0021CB29
        c.edx = c.edx - R32(c.ebx + 0x81Cu);  // 0021CA4B sub edx, [ebx+0x81C]
        if (int32_t(c.edx) < int32_t(c.esi)) goto loc_0021CB29;  // 0021CA53 jl 0x0021CB29
        c.eax = R32(c.ebx);  // 0021CA59 mov eax, [ebx]
        c.ecx = R32(c.eax + 0x140u);  // 0021CA5B mov ecx, [eax+0x140]
        W32(c.ebx + 0x1350u, c.ecx);  // 0021CA61 mov [ebx+0x1350], ecx
        c.edx = R32(c.eax + 0x144u);  // 0021CA67 mov edx, [eax+0x144]
        W32(c.ebx + 0x1354u, c.edx);  // 0021CA6D mov [ebx+0x1354], edx
        c.eax = R32(c.eax + 0x148u);  // 0021CA73 mov eax, [eax+0x148]
        Push(c, 0x201640u);  // 0021CA79 push 0x201640
        W32(c.ebx + 0x1358u, c.eax);  // 0021CA7E mov [ebx+0x1358], eax
        c.eax = R32(c.ebx + 0x4u);  // 0021CA84 mov eax, [ebx+0x04]
        c.ecx = R32(c.eax + 0x18u);  // 0021CA87 mov ecx, [eax+0x18]
        Push(c, 0x0u);  // 0021CA8A push 0x00
        Push(c, 0x42A00000u);  // 0021CA8C push 0x42A00000
        c.eax = c.eax + 0xCu;  // 0021CA91 add eax, 0x0C
        Push(c, c.ecx);  // 0021CA94 push ecx
        Push(c, c.eax);  // 0021CA95 push eax
        c.eax = 0x1FFCu;  // 0021CA96 mov eax, 0x1FFC
        CallAt(c, 0x001FFE10, 0x0021CAA0);  // 0021CA9B call 0x001FFE10
        c.edx = R32(0x98540Cu);  // 0021CAA0 mov edx, [0x0098540C]
    }
    c.eax = R32(c.ebx + 0x818u);  // 0021CAA6 mov eax, [ebx+0x818]
    ua = c.eax;
    W32(c.ebx + 0x81Cu, c.edx);  // 0021CAAE mov [ebx+0x81C], edx
    if (ua == 0) goto loc_0021CB29;  // 0021CAB4 jz 0x0021CB29
    c.eax = c.eax - 1u;  // 0021CAB6 dec eax
    W32(c.ebx + 0x818u, c.eax);  // 0021CAB7 mov [ebx+0x818], eax
    c.esi = R32(c.ebx + c.eax * 4 + 0x7F0u);  // 0021CABD mov esi, [ebx+eax*4+0x7F0]
    Push(c, c.ebx);  // 0021CAC4 push ebx
    c.eax = c.esi;  // 0021CAC5 mov eax, esi
    CallAt(c, 0x0021B390, 0x0021CACC);  // 0021CAC7 call 0x0021B390
    ua = c.eax;
    c.eax = R32(c.ebx + 0x4u);  // 0021CACE mov eax, [ebx+0x04]
    if (ua != 0) {  // 0021CAD1 jz 0x0021CAF2
        c.edx = 0u;  // 0021CAD3 xor edx, edx
        SetLow16(c.edx, uint32_t(R16(c.esi)));  // 0021CAD5 mov dx, word ptr [esi]
        Push(c, c.edx);  // 0021CAD8 push edx
        Push(c, c.eax);  // 0021CAD9 push eax
        CallAt(c, 0x00200960, 0x0021CADF);  // 0021CADA call 0x00200960
        c.esi = Pop(c);  // 0021CADF pop esi
        W32(c.ebx + 0x818u, 0x0u);  // 0021CAE0 mov dword ptr [ebx+0x818], 0x00
        c.eax = 0x1u;  // 0021CAEA mov eax, 0x01
        c.ebx = Pop(c);  // 0021CAEF pop ebx
        c.ecx = Pop(c);  // 0021CAF0 pop ecx
        return Ret(c);  // 0021CAF1 ret
    }
    SetLow16(c.ecx, uint32_t(R16(c.esi)));  // 0021CAF2 mov cx, word ptr [esi]
    if ((c.ecx & 0xFFFF) == uint32_t(R16(c.eax + 0x48u))) {  // 0021CAF9 jnz 0x0021CB0D
        W16(c.esp + 0x8u, uint16_t(0x0u));  // 0021CAFB mov word ptr [esp+0x08], 0x00
        c.edx = R32(c.esp + 0x8u);  // 0021CB02 mov edx, [esp+0x08]
        Push(c, c.edx);  // 0021CB06 push edx
        Push(c, c.eax);  // 0021CB07 push eax
        CallAt(c, 0x00200960, 0x0021CB0D);  // 0021CB08 call 0x00200960
    }
    c.ebx = R32(c.ebx + 0x4u);  // 0021CB0D mov ebx, [ebx+0x04]
    c.ecx = c.ebx;  // 0021CB10 mov ecx, ebx
    c.eax = c.esi;  // 0021CB12 mov eax, esi
    CallAt(c, 0x002B1210, 0x0021CB19);  // 0021CB14 call 0x002B1210
    if (c.eax == 0) goto loc_0021CB29;  // 0021CB1B jz 0x0021CB29
    c.eax = R32(c.ebx + 0x4u);  // 0021CB1D mov eax, [ebx+0x04]
    Push(c, c.eax);  // 0021CB20 push eax
    CallAt(c, 0x002BA0D0, 0x0021CB26);  // 0021CB21 call 0x002BA0D0
    c.esp = c.esp + 0x4u;  // 0021CB26 add esp, 0x04
loc_0021CB29:
    c.esi = Pop(c);  // 0021CB29 pop esi
    c.eax = 0u;  // 0021CB2A xor eax, eax
    c.ebx = Pop(c);  // 0021CB2C pop ebx
    c.ecx = Pop(c);  // 0021CB2D pop ecx
    return Ret(c);  // 0021CB2E ret
}

// Actor_SeekCoverKeepPath (0021D250): an actor (ecx) with an enemy (+4, +0x3C) and no cover (+0xBC): its path saved,
// a cover node nearby looked for (Actor_FindNearbyCoverNode); found, state 1 (Actor_SetState); else with no path
// left the saved path put back (0x1FBD60) (in: ECX)
void Actor_SeekCoverKeepPath(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0021D250 push ebp
    c.ebp = c.esp;  // 0021D251 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0021D253 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x3E4u;  // 0021D256 sub esp, 0x3E4
    Push(c, c.ebx);  // 0021D25C push ebx
    c.ebx = c.ecx;  // 0021D25D mov ebx, ecx
    c.eax = R32(c.ebx + 0x4u);  // 0021D25F mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x3Cu);  // 0021D262 mov ecx, [eax+0x3C]
    ua = c.ecx;
    Push(c, c.esi);  // 0021D267 push esi
    Push(c, c.edi);  // 0021D268 push edi
    if (ua == 0) goto loc_0021D2EF;  // 0021D269 jz 0x0021D2EF
    c.eax = R32(c.ebx + 0xBCu);  // 0021D26F mov eax, [ebx+0xBC]
    if (c.eax != 0) goto loc_0021D2EF;  // 0021D277 jnz 0x0021D2EF
    c.eax = c.esp + 0x10u;  // 0021D279 lea eax, [esp+0x10]
    CallAt(c, 0x0002BE40, 0x0021D282);  // 0021D27D call 0x0002BE40
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x742u)))));  // 0021D282 movsx ecx, word ptr [ebx+0x742]
    c.eax = c.ebx + 0x3C0u;  // 0021D289 lea eax, [ebx+0x3C0]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 0021D28F imul ecx, ecx, 0x1C
    c.edx = c.ecx;  // 0021D292 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0021D294 shr ecx, 0x02
    c.esi = c.eax;  // 0021D297 mov esi, eax
    c.edi = c.esp + 0x10u;  // 0021D299 lea edi, [esp+0x10]
    x86_rep_movs(c, kernel::g_base, 4);  // 0021D29D rep movsd
    c.ecx = c.edx;  // 0021D29F mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0021D2A1 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0021D2A4 rep movsb
    c.esi = c.eax + 0x380u;  // 0021D2A6 lea esi, [eax+0x380]
    c.ecx = 0x17u;  // 0021D2AC mov ecx, 0x17
    c.edi = c.esp + 0x390u;  // 0021D2B1 lea edi, [esp+0x390]
    x86_rep_movs(c, kernel::g_base, 4);  // 0021D2B8 rep movsd
    c.eax = 0u;  // 0021D2BA xor eax, eax
    c.ecx = c.ebx;  // 0021D2BC mov ecx, ebx
    CallAt(c, 0x0021C9D0, 0x0021D2C3);  // 0021D2BE call 0x0021C9D0
    if (c.eax != 0) {  // 0021D2C5 jz 0x0021D2DA
        c.esi = 0x1u;  // 0021D2C7 mov esi, 0x01
        c.eax = c.ebx;  // 0021D2CC mov eax, ebx
        CallAt(c, 0x00200110, 0x0021D2D3);  // 0021D2CE call 0x00200110
        c.edi = Pop(c);  // 0021D2D3 pop edi
        c.esi = Pop(c);  // 0021D2D4 pop esi
        c.ebx = Pop(c);  // 0021D2D5 pop ebx
        c.esp = c.ebp;  // 0021D2D6 mov esp, ebp
        c.ebp = Pop(c);  // 0021D2D8 pop ebp
        return Ret(c);  // 0021D2D9 ret
    }
    if (int16_t(uint32_t(R16(c.ebx + 0x740u))) > int16_t(0x0u)) goto loc_0021D2EF;  // 0021D2E2 jnle 0x0021D2EF
    c.eax = c.esp + 0x10u;  // 0021D2E4 lea eax, [esp+0x10]
    c.edx = c.ebx;  // 0021D2E8 mov edx, ebx
    CallAt(c, 0x001FBD60, 0x0021D2EF);  // 0021D2EA call 0x001FBD60
loc_0021D2EF:
    c.edi = Pop(c);  // 0021D2EF pop edi
    c.esi = Pop(c);  // 0021D2F0 pop esi
    c.ebx = Pop(c);  // 0021D2F1 pop ebx
    c.esp = c.ebp;  // 0021D2F2 mov esp, ebp
    c.ebp = Pop(c);  // 0021D2F4 pop ebp
    return Ret(c);  // 0021D2F5 ret
}

// Actor_Exposed_PickCoverOrReacquire (0021D300): the exposed state's choice: the enemy refreshed (Actor_UpdateSight,
// Actor_SelectEnemy), 5 without one; mode 1 looks for cover (Actor_FindNearbyCoverNode, 1 when found); else the last
// check time (+0x81C) set and the reacquire step chosen by visibility (+0x28 = 0xC8 seen or 0xCA not, timers
// +0x2C/+0x34) (in: ECX, EDX)
void Actor_Exposed_PickCoverOrReacquire(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0021D300 push esi
    c.esi = c.ecx;  // 0021D301 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0021D303 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x3Cu);  // 0021D306 mov ecx, [eax+0x3C]
    ua = c.ecx;
    Push(c, c.edi);  // 0021D30B push edi
    c.edi = c.edx;  // 0021D30C mov edi, edx
    if (ua != 0) goto loc_0021D330;  // 0021D30E jnz 0x0021D330
    Push(c, c.esi);  // 0021D310 push esi
    CallAt(c, 0x002135D0, 0x0021D316);  // 0021D311 call 0x002135D0
    Push(c, 0x1u);  // 0021D316 push 0x01
    Push(c, c.esi);  // 0021D318 push esi
    CallAt(c, 0x002185C0, 0x0021D31E);  // 0021D319 call 0x002185C0
    c.ecx = R32(c.esi + 0x4u);  // 0021D31E mov ecx, [esi+0x04]
    c.eax = R32(c.ecx + 0x3Cu);  // 0021D321 mov eax, [ecx+0x3C]
    if (c.eax != 0) goto loc_0021D330;  // 0021D326 jnz 0x0021D330
    c.edi = Pop(c);  // 0021D328 pop edi
    c.eax = 0x5u;  // 0021D329 mov eax, 0x05
    c.esi = Pop(c);  // 0021D32E pop esi
    return Ret(c);  // 0021D32F ret
loc_0021D330:
    if (c.edi != 0x1u) {  // 0021D333 jz 0x0021D34A
        c.eax = 0u;  // 0021D335 xor eax, eax
        c.ecx = c.esi;  // 0021D337 mov ecx, esi
        CallAt(c, 0x0021C9D0, 0x0021D33E);  // 0021D339 call 0x0021C9D0
        if (c.eax == 0) goto loc_0021D356;  // 0021D340 jz 0x0021D356
        c.edi = Pop(c);  // 0021D342 pop edi
        c.eax = 0x1u;  // 0021D343 mov eax, 0x01
        c.esi = Pop(c);  // 0021D348 pop esi
        return Ret(c);  // 0021D349 ret
    }
    c.edx = R32(0x98540Cu);  // 0021D34A mov edx, [0x0098540C]
    W32(c.esi + 0x81Cu, c.edx);  // 0021D350 mov [esi+0x81C], edx
loc_0021D356:
    c.eax = R32(c.esi + 0x830u);  // 0021D356 mov eax, [esi+0x830]
    Push(c, c.eax);  // 0021D35C push eax
    c.eax = R32(c.esi + 0x4u);  // 0021D35D mov eax, [esi+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 0021D360 mov eax, [eax+0x3C]
    CallAt(c, 0x00212190, 0x0021D368);  // 0021D363 call 0x00212190
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0021D36F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0021D373 jnp 0x0021D39A
        W32(c.esi + 0x28u, 0xC8u);  // 0021D375 mov dword ptr [esi+0x28], 0xC8
        c.ecx = R32(0x98540Cu);  // 0021D37C mov ecx, [0x0098540C]
        c.ecx = c.ecx + 1u;  // 0021D382 inc ecx
        W32(c.esi + 0x2Cu, c.ecx);  // 0021D383 mov [esi+0x2C], ecx
        c.edx = R32(0x98540Cu);  // 0021D386 mov edx, [0x0098540C]
        c.edx = c.edx + 0x1F5u;  // 0021D38C add edx, 0x1F5
        c.edi = Pop(c);  // 0021D392 pop edi
        W32(c.esi + 0x34u, c.edx);  // 0021D393 mov [esi+0x34], edx
        c.eax = 0u;  // 0021D396 xor eax, eax
        c.esi = Pop(c);  // 0021D398 pop esi
        return Ret(c);  // 0021D399 ret
    }
    W32(c.esi + 0x28u, 0xCAu);  // 0021D39A mov dword ptr [esi+0x28], 0xCA
    c.eax = R32(0x98540Cu);  // 0021D3A1 mov eax, [0x0098540C]
    c.eax = c.eax + 1u;  // 0021D3A6 inc eax
    W32(c.esi + 0x2Cu, c.eax);  // 0021D3A7 mov [esi+0x2C], eax
    c.ecx = R32(0x98540Cu);  // 0021D3AA mov ecx, [0x0098540C]
    c.ecx = c.ecx + 0x1F5u;  // 0021D3B0 add ecx, 0x1F5
    c.edi = Pop(c);  // 0021D3B6 pop edi
    W32(c.esi + 0x34u, c.ecx);  // 0021D3B7 mov [esi+0x34], ecx
    c.eax = 0u;  // 0021D3BA xor eax, eax
    c.esi = Pop(c);  // 0021D3BC pop esi
    return Ret(c);  // 0021D3BD ret
}

// Actor_StartExposedStand (0021D3C0): the actor's (edi) path cleared, state +0x12C 3 and the stand anim script
// (0x987A98, mode 4); a make-way request (+0x1390) ended when its partner is close (30) and stopped, else
// Actor_FindNearbyActor; then cover or the visibility state by how long ago the enemy was seen (in: EDI)
void Actor_StartExposedStand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0021D3C0 push ebx
    c.ebx = R32(c.edi);  // 0021D3C1 mov ebx, [edi]
    Push(c, c.esi);  // 0021D3C3 push esi
    c.esi = c.edi + 0x3C0u;  // 0021D3C4 lea esi, [edi+0x3C0]
    c.ebx = c.ebx + 0x140u;  // 0021D3CA add ebx, 0x140
    CallAt(c, 0x001FEE70, 0x0021D3D5);  // 0021D3D0 call 0x001FEE70
    c.ebx = 0u;  // 0021D3D5 xor ebx, ebx
    W16(c.esi + 0x380u, uint16_t((c.ebx & 0xFFFF)));  // 0021D3D7 mov word ptr [esi+0x380], bx
    W16(c.esi + 0x382u, uint16_t((c.ebx & 0xFFFF)));  // 0021D3DE mov word ptr [esi+0x382], bx
    c.edx = R32(c.edi + 0x1390u);  // 0021D3E5 mov edx, [edi+0x1390]
    ua = c.edx; ub = c.ebx;
    c.esi = 0x987A98u;  // 0021D3ED mov esi, 0x987A98
    W32(c.edi + 0x7C4u, c.ebx);  // 0021D3F2 mov [edi+0x7C4], ebx
    W32(c.edi + 0x12Cu, 0x3u);  // 0021D3F8 mov dword ptr [edi+0x12C], 0x03
    W32(c.edi + 0x254u, c.esi);  // 0021D402 mov [edi+0x254], esi
    W32(c.edi + 0x27Cu, 0x4u);  // 0021D408 mov dword ptr [edi+0x27C], 0x04
    W8(c.edi + 0x285u, uint8_t((c.ebx & 0xFF)));  // 0021D412 mov byte ptr [edi+0x285], bl
    if (ua == ub) goto loc_0021D4B3;  // 0021D418 jz 0x0021D4B3
    c.ecx = R32(c.edx + 0x240u);  // 0021D41E mov ecx, [edx+0x240]
    if (c.ecx == c.ebx) goto loc_0021D4AC;  // 0021D426 jz 0x0021D4AC
    LoadSS(c, 1, R32(c.ecx + 0x2A0u));  // 0021D42C movss xmm1, dword ptr [ecx+0x2A0]
    c.xmm[0] = X86Xmm{};  // 0021D434 xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0021D43A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0021D4B3;  // 0021D43E jp 0x0021D4B3
    LoadSS(c, 1, R32(c.ecx + 0x2A4u));  // 0021D440 movss xmm1, dword ptr [ecx+0x2A4]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0021D44B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0021D4B3;  // 0021D44F jp 0x0021D4B3
    if (c.ecx == c.ebx) goto loc_0021D4AC;  // 0021D453 jz 0x0021D4AC
    c.eax = R32(c.edi);  // 0021D455 mov eax, [edi]
    if (R32(c.ecx + 0x1390u) != c.eax) goto loc_0021D4AC;  // 0021D45D jnz 0x0021D4AC
    LoadSS(c, 1, R32(c.edx + 0x144u));  // 0021D45F movss xmm1, dword ptr [edx+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x144u);  // 0021D467 subss xmm1, [eax+0x144]
    LoadSS(c, 0, R32(c.edx + 0x140u));  // 0021D46F movss xmm0, dword ptr [edx+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x140u);  // 0021D477 subss xmm0, [eax+0x140]
    c.xmm[2] = c.xmm[1];  // 0021D47F movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0021D482 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0021D486 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0021D489 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EE3Cu));  // 0021D48D movss xmm0, dword ptr [0x0083EE3C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0021D495 addss xmm2, xmm1
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_0021D4AC;  // 0021D49C jnbe 0x0021D4AC
    W32(c.ecx + 0x1390u, c.ebx);  // 0021D49E mov [ecx+0x1390], ebx
    W32(c.edi + 0x1390u, c.ebx);  // 0021D4A4 mov [edi+0x1390], ebx
    goto loc_0021D4B3;  // 0021D4AA jmp 0x0021D4B3
loc_0021D4AC:
    c.eax = c.edi;  // 0021D4AC mov eax, edi
    CallAt(c, 0x00203DE0, 0x0021D4B3);  // 0021D4AE call 0x00203DE0
loc_0021D4B3:
    c.eax = R32(c.edi + 0x4u);  // 0021D4B3 mov eax, [edi+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 0021D4B6 mov eax, [eax+0x3C]
    Push(c, 0x7D0u);  // 0021D4B9 push 0x7D0
    c.esi = c.edi;  // 0021D4BE mov esi, edi
    CallAt(c, 0x00212190, 0x0021D4C5);  // 0021D4C0 call 0x00212190
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0021D4CC lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ebx = 0x1u;  // 0021D4D0 mov ebx, 0x01
    if (EvenParity(ua & ub)) goto loc_0021D546;  // 0021D4D5 jp 0x0021D546
    c.eax = R32(c.edi + 0x4u);  // 0021D4D7 mov eax, [edi+0x04]
    if (R32(c.eax + 0x4u) != 0x2u) goto loc_0021D53D;  // 0021D4DE jnz 0x0021D53D
    c.ecx = R32(c.eax + 0x3Cu);  // 0021D4E0 mov ecx, [eax+0x3C]
    c.ecx = c.ecx - R32(0x985378u);  // 0021D4E3 sub ecx, [0x00985378]
    c.eax = 0x2AAAAAABu;  // 0021D4E9 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0021D4EE imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0021D4F0 sar edx, 0x04
    c.eax = c.edx;  // 0021D4F3 mov eax, edx
    c.eax = c.eax >> 31u;  // 0021D4F5 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0021D4F8 add eax, edx
    c.edx = R32(0x98540Cu);  // 0021D4FA mov edx, [0x0098540C]
    c.ecx = c.eax + c.eax * 4;  // 0021D500 lea ecx, [eax+eax*4]
    c.ecx = c.ecx << 4u;  // 0021D503 shl ecx, 0x04
    c.edx = c.edx - R32(c.ecx + c.edi * 1 + 0x85Cu);  // 0021D506 sub edx, [ecx+edi*1+0x85C]
    if (int32_t(c.edx) >= int32_t(0x2710u)) goto loc_0021D53D;  // 0021D513 jnl 0x0021D53D
    c.eax = 0u;  // 0021D515 xor eax, eax
    c.ecx = c.edi;  // 0021D517 mov ecx, edi
    CallAt(c, 0x0021C9D0, 0x0021D51E);  // 0021D519 call 0x0021C9D0
    if (c.eax != 0) {  // 0021D520 jz 0x0021D52E
        c.esi = c.ebx;  // 0021D522 mov esi, ebx
        c.eax = c.edi;  // 0021D524 mov eax, edi
        CallAt(c, 0x00200110, 0x0021D52B);  // 0021D526 call 0x00200110
        c.esi = Pop(c);  // 0021D52B pop esi
        c.ebx = Pop(c);  // 0021D52C pop ebx
        return Ret(c);  // 0021D52D ret
    }
    c.eax = 0x1u;  // 0021D52E mov eax, 0x01
    c.esi = c.edi;  // 0021D533 mov esi, edi
    CallAt(c, 0x00201380, 0x0021D53A);  // 0021D535 call 0x00201380
    c.esi = Pop(c);  // 0021D53A pop esi
    c.ebx = Pop(c);  // 0021D53B pop ebx
    return Ret(c);  // 0021D53C ret
loc_0021D53D:
    c.eax = c.ebx;  // 0021D53D mov eax, ebx
    c.esi = c.edi;  // 0021D53F mov esi, edi
    CallAt(c, 0x00201380, 0x0021D546);  // 0021D541 call 0x00201380
loc_0021D546:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0021D546 or eax, 0xFFFFFFFF
    c.ecx = c.edi;  // 0021D549 mov ecx, edi
    CallAt(c, 0x0021C9D0, 0x0021D550);  // 0021D54B call 0x0021C9D0
    if (c.eax != 0) {  // 0021D552 jz 0x0021D582
        c.eax = R32(c.edi + 0xA0u);  // 0021D554 mov eax, [edi+0xA0]
        W32(c.edi + c.eax * 8 + 0x38u, c.ebx);  // 0021D55A mov [edi+eax*8+0x38], ebx
        c.ecx = R32(c.edi + 0xA0u);  // 0021D55E mov ecx, [edi+0xA0]
        W32(c.edi + c.ecx * 8 + 0x3Cu, c.ebx);  // 0021D564 mov [edi+ecx*8+0x3C], ebx
        W32(c.edi + 0xA0u, R32(c.edi + 0xA0u) + 1u);  // 0021D568 inc [edi+0xA0]
        c.eax = c.edi;  // 0021D56E mov eax, edi
        CallAt(c, 0x001FD860, 0x0021D575);  // 0021D570 call 0x001FD860
        c.edx = R32(c.edi + 0xBCu);  // 0021D575 mov edx, [edi+0xBC]
        W32(c.edi + c.edx * 4 + 0xA4u, c.ebx);  // 0021D57B mov [edi+edx*4+0xA4], ebx
    }
    c.esi = Pop(c);  // 0021D582 pop esi
    c.ebx = Pop(c);  // 0021D583 pop ebx
    return Ret(c);  // 0021D584 ret
}

// Actor_EnemyLastKnownCheckPart (0021DA00): the run-on part of a think state: the enemy slot's last known time
// (+0x86C) past ecx forgets it (Actor_ForgetEnemyLastKnownTime) and gives 5, else 2 (in: EDX, ESI, ECX)
void Actor_EnemyLastKnownCheckPart(X86Context& c) {
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0021DA00 sar edx, 0x04
    c.eax = c.edx;  // 0021DA03 mov eax, edx
    c.eax = c.eax >> 31u;  // 0021DA05 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0021DA08 add eax, edx
    c.edx = c.eax + c.eax * 4;  // 0021DA0A lea edx, [eax+eax*4]
    c.edx = c.edx << 4u;  // 0021DA0D shl edx, 0x04
    c.eax = R32(c.edx + c.esi * 1 + 0x86Cu);  // 0021DA10 mov eax, [edx+esi*1+0x86C]
    if (int32_t(c.eax) > int32_t(c.ecx)) {  // 0021DA19 jle 0x0021DA2A
        CallAt(c, 0x001FA680, 0x0021DA20);  // 0021DA1B call 0x001FA680
        c.ebx = Pop(c);  // 0021DA20 pop ebx
        c.edi = Pop(c);  // 0021DA21 pop edi
        c.eax = 0x5u;  // 0021DA22 mov eax, 0x05
        c.esi = Pop(c);  // 0021DA27 pop esi
        c.ecx = Pop(c);  // 0021DA28 pop ecx
        return Ret(c);  // 0021DA29 ret
    }
    c.ebx = Pop(c);  // 0021DA2A pop ebx
    c.edi = Pop(c);  // 0021DA2B pop edi
    c.eax = 0x2u;  // 0021DA2C mov eax, 0x02
    c.esi = Pop(c);  // 0021DA31 pop esi
    c.ecx = Pop(c);  // 0021DA32 pop ecx
    return Ret(c);  // 0021DA33 ret
}

// Actor_Grenade_FindCover (0021DB00): cover from a grenade: candidates gathered and the best one claimed (in: ECX,
// EAX)
void Actor_Grenade_FindCover(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0021DB00 sub esp, 0x0C
    Push(c, c.ebx);  // 0021DB03 push ebx
    c.ebx = c.ecx;  // 0021DB04 mov ebx, ecx
    c.ecx = R32(c.eax);  // 0021DB06 mov ecx, [eax]
    W32(c.ebx + 0x1350u, c.ecx);  // 0021DB08 mov [ebx+0x1350], ecx
    c.edx = R32(c.eax + 0x4u);  // 0021DB0E mov edx, [eax+0x04]
    W32(c.ebx + 0x1354u, c.edx);  // 0021DB11 mov [ebx+0x1354], edx
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0021DB17 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F01Cu));  // 0021DB1C addss xmm0, [0x0083F01C]
    c.eax = R32(c.ebx);  // 0021DB24 mov eax, [ebx]
    W32(c.ebx + 0x1358u, c.xmm[0].u[0]);  // 0021DB26 movss [ebx+0x1358], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0021DB2E movss xmm0, dword ptr [esp+0x14]
    c.xmm[1] = c.xmm[0];  // 0021DB34 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0021DB37 mulss xmm1, xmm0
    Push(c, 0x201640u);  // 0021DB3B push 0x201640
    W32(c.ebx + 0x135Cu, c.xmm[1].u[0]);  // 0021DB40 movss [ebx+0x135C], xmm1
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 0021DB48 movss xmm0, dword ptr [eax+0x140]
    Push(c, 0x20D030u);  // 0021DB50 push 0x20D030
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0021DB55 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 0021DB5B movss xmm0, dword ptr [eax+0x144]
    Push(c, 0x42A00000u);  // 0021DB63 push 0x42A00000
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0021DB68 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 0021DB6E movss xmm0, dword ptr [eax+0x148]
    Push(c, 0x49100000u);  // 0021DB76 push 0x49100000
    c.eax = c.esp + 0x14u;  // 0021DB7B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0021DB7F push eax
    c.eax = 0x1FFCu;  // 0021DB80 mov eax, 0x1FFC
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0021DB85 movss [esp+0x20], xmm0
    CallAt(c, 0x001FFE10, 0x0021DB90);  // 0021DB8B call 0x001FFE10
    c.ecx = R32(c.ebx);  // 0021DB90 mov ecx, [ebx]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0021DB92 movss xmm0, dword ptr [esp+0x04]
    W32(c.ecx + 0x140u, c.xmm[0].u[0]);  // 0021DB98 movss [ecx+0x140], xmm0
    c.edx = R32(c.ebx);  // 0021DBA0 mov edx, [ebx]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0021DBA2 movss xmm0, dword ptr [esp+0x08]
    W32(c.edx + 0x144u, c.xmm[0].u[0]);  // 0021DBA8 movss [edx+0x144], xmm0
    c.eax = R32(c.ebx);  // 0021DBB0 mov eax, [ebx]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0021DBB2 movss xmm0, dword ptr [esp+0x0C]
    Push(c, c.ebx);  // 0021DBB8 push ebx
    W32(c.eax + 0x148u, c.xmm[0].u[0]);  // 0021DBB9 movss [eax+0x148], xmm0
    CallAt(c, 0x0021C810, 0x0021DBC6);  // 0021DBC1 call 0x0021C810
    c.ebx = Pop(c);  // 0021DBC6 pop ebx
    c.esp = c.esp + 0xCu;  // 0021DBC7 add esp, 0x0C
    return Ret(c, 0x4);  // 0021DBCA ret 0x04
}

// Actor_FinishSpawnAll (0021DFC0): the spawn of every new actor finished (in: ECX)
void Actor_FinishSpawnAll(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0021DFC0 sub esp, 0x08
    Push(c, c.ebp);  // 0021DFC3 push ebp
    c.ebp = R32(0x97D36Cu);  // 0021DFC4 mov ebp, [0x0097D36C]
    Push(c, c.esi);  // 0021DFCA push esi
    Push(c, c.edi);  // 0021DFCB push edi
    c.edi = 0x97D370u;  // 0021DFCC mov edi, 0x97D370
    c.ebp = c.ebp * 4 + 0x97D370u;  // 0021DFD1 lea ebp, [ebp*4+0x97D370]
    if (c.ebp == c.edi) goto loc_0021E085;  // 0021DFDA jz 0x0021E085
loc_0021DFE0:
    c.esi = R32(c.edi);  // 0021DFE0 mov esi, [edi]
    if (c.esi == 0) goto loc_0021E07A;  // 0021DFE4 jz 0x0021E07A
    SetLow8(c.ecx, uint32_t(R8(c.esi)));  // 0021DFEA mov cl, byte ptr [esi]
    if ((c.ecx & 0xFF) != 0xBu) {  // 0021DFEF jz 0x0021DFFA
        if ((c.ecx & 0xFF) != 0xCu) goto loc_0021E07A;  // 0021DFF4 jnz 0x0021E07A
    }
    c.eax = R32(c.esi + 0x25Cu);  // 0021DFFA mov eax, [esi+0x25C]
    if (c.eax != 0) {  // 0021E002 jz 0x0021E009
        c.edx = c.eax + 0x6u;  // 0021E004 lea edx, [eax+0x06]
        goto loc_0021E00B;  // 0021E007 jmp 0x0021E00B
    }
    c.edx = 0u;  // 0021E009 xor edx, edx
loc_0021E00B:
    if ((c.ecx & 0xFF) != 0xCu) goto loc_0021E07A;  // 0021E00E jnz 0x0021E07A
    c.eax = R32(c.esi + 0x220u);  // 0021E010 mov eax, [esi+0x220]
    if (c.eax == 0xFFFFFFFFu) {  // 0021E019 jnz 0x0021E023
        c.eax = R32(0x95F638u);  // 0021E01B mov eax, [0x0095F638]
        c.eax = R32(c.eax + 0x34u);  // 0021E020 mov eax, [eax+0x34]
    }
    Push(c, 0x0u);  // 0021E023 push 0x00
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0021E025 mov byte ptr [esp+0x10], 0x00
    c.ecx = R32(c.esp + 0x10u);  // 0021E02A mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 0021E02E push ecx
    c.ecx = R32(0x95F718u);  // 0021E02F mov ecx, [0x0095F718]
    c.edx = c.edx + 0x6u;  // 0021E035 add edx, 0x06
    Push(c, c.edx);  // 0021E038 push edx
    c.edx = c.esp + 0x1Cu;  // 0021E039 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0021E03D push edx
    Push(c, c.ecx);  // 0021E03E push ecx
    c.edx = c.eax;  // 0021E03F mov edx, eax
    CallAt(c, 0x0002BF80, 0x0021E046);  // 0021E041 call 0x0002BF80
    c.edx = R32(c.esp + 0x10u);  // 0021E046 mov edx, [esp+0x10]
    c.eax = R32(c.edx + 0x4u);  // 0021E04A mov eax, [edx+0x04]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0021E04D sub eax, 0x00
    if (ua != ub) {  // 0021E050 jz 0x0021E070
        c.eax = c.eax - 1u;  // 0021E052 dec eax
        if (c.eax != 0) {  // 0021E053 jz 0x0021E064
            c.eax = c.eax - 1u;  // 0021E055 dec eax
            if (c.eax != 0) goto loc_0021E07A;  // 0021E056 jnz 0x0021E07A
            W32(c.esi + 0x3B4u, 0x3u);  // 0021E058 mov dword ptr [esi+0x3B4], 0x03
            goto loc_0021E07A;  // 0021E062 jmp 0x0021E07A
        }
        W32(c.esi + 0x3B4u, 0x2u);  // 0021E064 mov dword ptr [esi+0x3B4], 0x02
        goto loc_0021E07A;  // 0021E06E jmp 0x0021E07A
    }
    W32(c.esi + 0x3B4u, 0x1u);  // 0021E070 mov dword ptr [esi+0x3B4], 0x01
loc_0021E07A:
    c.edi = c.edi + 0x4u;  // 0021E07A add edi, 0x04
    if (c.edi != c.ebp) goto loc_0021DFE0;  // 0021E07F jnz 0x0021DFE0
loc_0021E085:
    c.edx = 0x985384u;  // 0021E085 mov edx, 0x985384
    // 0021E08A lea ebx, [ebx] (filler)
loc_0021E090:
    c.eax = R32(c.edx);  // 0021E090 mov eax, [edx]
    if (c.eax == 0) goto loc_0021E0B1;  // 0021E094 jz 0x0021E0B1
    c.ecx = R32(c.eax + 0x1360u);  // 0021E096 mov ecx, [eax+0x1360]
    if (int32_t(c.ecx) < 0) goto loc_0021E0B1;  // 0021E09E jl 0x0021E0B1
    c.ecx = R32(c.eax + 0x4u);  // 0021E0A0 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0021E0A3 mov ecx, [ecx+0x04]
    c.esi = 0x1u;  // 0021E0A6 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0021E0AB shl esi, cl
    if (c.esi != 0) goto loc_0021E0C3;  // 0021E0AF jnz 0x0021E0C3
loc_0021E0B1:
    c.edx = c.edx + 0x4u;  // 0021E0B1 add edx, 0x04
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0021E090;  // 0021E0BA jl 0x0021E090
    c.edi = Pop(c);  // 0021E0BC pop edi
    c.esi = Pop(c);  // 0021E0BD pop esi
    c.ebp = Pop(c);  // 0021E0BE pop ebp
    c.esp = c.esp + 0x8u;  // 0021E0BF add esp, 0x08
    return Ret(c);  // 0021E0C2 ret
loc_0021E0C3:
    c.esi = c.eax;  // 0021E0C3 mov esi, eax
    CallAt(c, 0x0021CCA0, 0x0021E0CA);  // 0021E0C5 call 0x0021CCA0
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x1382u)))));  // 0021E0CA movsx eax, word ptr [esi+0x1382]
    c.eax = c.eax + 1u;  // 0021E0D1 inc eax
    if (int32_t(c.eax) >= int32_t(0x20u)) goto loc_0021E10C;  // 0021E0D5 jnl 0x0021E10C
    c.edx = c.eax * 4 + 0x985384u;  // 0021E0D7 lea edx, [eax*4+0x985384]
    // 0021E0DE mov edi, edi (filler)
loc_0021E0E0:
    c.eax = R32(c.edx);  // 0021E0E0 mov eax, [edx]
    if (c.eax == 0) goto loc_0021E101;  // 0021E0E4 jz 0x0021E101
    c.ecx = R32(c.eax + 0x1360u);  // 0021E0E6 mov ecx, [eax+0x1360]
    if (int32_t(c.ecx) < 0) goto loc_0021E101;  // 0021E0EE jl 0x0021E101
    c.ecx = R32(c.eax + 0x4u);  // 0021E0F0 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0021E0F3 mov ecx, [ecx+0x04]
    c.esi = 0x1u;  // 0021E0F6 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0021E0FB shl esi, cl
    if (c.esi != 0) goto loc_0021E0C3;  // 0021E0FF jnz 0x0021E0C3
loc_0021E101:
    c.edx = c.edx + 0x4u;  // 0021E101 add edx, 0x04
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0021E0E0;  // 0021E10A jl 0x0021E0E0
loc_0021E10C:
    c.edi = Pop(c);  // 0021E10C pop edi
    c.esi = Pop(c);  // 0021E10D pop esi
    c.ebp = Pop(c);  // 0021E10E pop ebp
    c.esp = c.esp + 0x8u;  // 0021E10F add esp, 0x08
    return Ret(c);  // 0021E112 ret
}

// Actor_Exposed_Resume (0021E7B0)
// Actor_Exposed_Resume (edx previous state): 0 from state 9, else on into Actor_Exposed_Start (0x21d300)
void Actor_Exposed_Resume(X86Context& c) {
    if (c.edx != 0x9u) {  // 0021E7B3 jz 0x0021E7BA
        return Jump(c, 0x0021D300);  // 0021E7B5 jmp 0x0021D300
    }
    c.eax = 0u;  // 0021E7BA xor eax, eax
    return Ret(c);  // 0021E7BC ret
}

// Actor_TryStartAimState (0021E7C0): an actor (eax) put into state 4 and its animation reacquired; when its enemy is
// visible and shootable its path trimmed, aim counters cleared and timers set from the level time (0x21D3C0), true;
// else false (in: EAX)
void Actor_TryStartAimState(X86Context& c) {
    Push(c, c.esi);  // 0021E7C0 push esi
    Push(c, c.edi);  // 0021E7C1 push edi
    c.edi = c.eax;  // 0021E7C2 mov edi, eax
    W32(c.edi + 0x12Cu, 0x4u);  // 0021E7C4 mov dword ptr [edi+0x12C], 0x04
    CallAt(c, 0x001FB5C0, 0x0021E7D3);  // 0021E7CE call 0x001FB5C0
    c.eax = R32(c.edi + 0x830u);  // 0021E7D3 mov eax, [edi+0x830]
    Push(c, c.eax);  // 0021E7D9 push eax
    c.eax = R32(c.edi + 0x4u);  // 0021E7DA mov eax, [edi+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 0021E7DD mov eax, [eax+0x3C]
    c.esi = c.edi;  // 0021E7E0 mov esi, edi
    CallAt(c, 0x00212190, 0x0021E7E7);  // 0021E7E2 call 0x00212190
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0021E7EE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0021E854;  // 0021E7F2 jnp 0x0021E854
    c.eax = c.edi;  // 0021E7F4 mov eax, edi
    CallAt(c, 0x0020EAF0, 0x0021E7FB);  // 0021E7F6 call 0x0020EAF0
    if (c.eax == 0) goto loc_0021E854;  // 0021E7FD jz 0x0021E854
    Push(c, c.ebx);  // 0021E7FF push ebx
    c.ebx = R32(c.edi);  // 0021E800 mov ebx, [edi]
    c.esi = c.edi + 0x3C0u;  // 0021E802 lea esi, [edi+0x3C0]
    c.ebx = c.ebx + 0x140u;  // 0021E808 add ebx, 0x140
    CallAt(c, 0x001FEE70, 0x0021E813);  // 0021E80E call 0x001FEE70
    c.eax = 0u;  // 0021E813 xor eax, eax
    W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));  // 0021E815 mov word ptr [esi+0x380], ax
    W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));  // 0021E81C mov word ptr [esi+0x382], ax
    W32(c.edi + 0x7C4u, c.eax);  // 0021E823 mov [edi+0x7C4], eax
    W32(c.edi + 0x28u, 0xC8u);  // 0021E829 mov dword ptr [edi+0x28], 0xC8
    c.ecx = R32(0x98540Cu);  // 0021E830 mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 0021E836 inc ecx
    W32(c.edi + 0x2Cu, c.ecx);  // 0021E837 mov [edi+0x2C], ecx
    c.edx = R32(0x98540Cu);  // 0021E83A mov edx, [0x0098540C]
    c.edx = c.edx + 0x1F5u;  // 0021E840 add edx, 0x1F5
    W32(c.edi + 0x34u, c.edx);  // 0021E846 mov [edi+0x34], edx
    CallAt(c, 0x0021D3C0, 0x0021E84E);  // 0021E849 call 0x0021D3C0
    c.ebx = Pop(c);  // 0021E84E pop ebx
    c.edi = Pop(c);  // 0021E84F pop edi
    SetLow8(c.eax, 0x1u);  // 0021E850 mov al, 0x01
    c.esi = Pop(c);  // 0021E852 pop esi
    return Ret(c);  // 0021E853 ret
loc_0021E854:
    c.edi = Pop(c);  // 0021E854 pop edi
    SetLow8(c.eax, 0u);  // 0021E855 xor al, al
    c.esi = Pop(c);  // 0021E857 pop esi
    return Ret(c);  // 0021E858 ret
}

// Actor_UpdateAnimBlend (0021EA30): the actor's state time update (0x21DC80) and 0x21BE30 run, then the DObj
// animation weights blended by the frame time (0x8DDAA0) (in: ESI)
void Actor_UpdateAnimBlend(X86Context& c) {
    c.eax = R32(0x8DDA9Cu);  // 0021EA30 mov eax, [0x008DDA9C]
    Push(c, c.edi);  // 0021EA35 push edi
    c.edi = R32(c.esi);  // 0021EA36 mov edi, [esi]
    Push(c, c.eax);  // 0021EA38 push eax
    Push(c, c.esi);  // 0021EA39 push esi
    CallAt(c, 0x0021DC80, 0x0021EA3F);  // 0021EA3A call 0x0021DC80
    Push(c, c.esi);  // 0021EA3F push esi
    CallAt(c, 0x0021BE30, 0x0021EA45);  // 0021EA40 call 0x0021BE30
    c.edi = R32(c.edi + 0x22Cu);  // 0021EA45 mov edi, [edi+0x22C]
    if (c.edi != 0) {  // 0021EA4D jz 0x0021EA5C
        LoadSS(c, 0, R32(0x8DDAA0u));  // 0021EA4F movss xmm0, dword ptr [0x008DDAA0]
        CallAt(c, 0x002CF530, 0x0021EA5C);  // 0021EA57 call 0x002CF530
    }
    c.edi = Pop(c);  // 0021EA5C pop edi
    return Ret(c);  // 0021EA5D ret
}

// Actor_UpdateMovement (0021EA60): the actor's move for the frame: linked to a tag or moved by its anim mode,
// applied, impacts and triggers touched (in: EAX)
void Actor_UpdateMovement(X86Context& c) {
    c.esp = c.esp - 0x60u;  // 0021EA60 sub esp, 0x60
    Push(c, c.esi);  // 0021EA63 push esi
    Push(c, c.edi);  // 0021EA64 push edi
    c.edi = c.eax;  // 0021EA65 mov edi, eax
    c.esi = R32(c.edi);  // 0021EA67 mov esi, [edi]
    if ((R32(c.esi + 0x2A4u) & 0x40000000u) != 0) goto loc_0021EB9A;  // 0021EA73 jnz 0x0021EB9A
    if (R32(c.edi + 0x278u) == 0x8u) goto loc_0021EB76;  // 0021EA80 jz 0x0021EB76
    c.eax = R32(c.esi + 0x3CCu);  // 0021EA86 mov eax, [esi+0x3CC]
    if (c.eax != 0) {  // 0021EA8E jz 0x0021EB52
        c.eax = c.esp + 0x38u;  // 0021EA94 lea eax, [esp+0x38]
        Push(c, c.eax);  // 0021EA98 push eax
        c.eax = c.esi;  // 0021EA99 mov eax, esi
        CallAt(c, 0x002DF3E0, 0x0021EAA0);  // 0021EA9B call 0x002DF3E0
        c.eax = R32(c.esi + 0x3CCu);  // 0021EAA0 mov eax, [esi+0x3CC]
        c.eax = c.eax + 0x10u;  // 0021EAA6 add eax, 0x10
        Push(c, c.eax);  // 0021EAA9 push eax
        c.edx = c.esp + 0x10u;  // 0021EAAA lea edx, [esp+0x10]
        c.eax = c.esp + 0x40u;  // 0021EAAE lea eax, [esp+0x40]
        CallAt(c, 0x002954A0, 0x0021EAB7);  // 0021EAB2 call 0x002954A0
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 0021EAB7 movss xmm0, dword ptr [esp+0x34]
        W32(c.esi + 0x140u, c.xmm[0].u[0]);  // 0021EABD movss [esi+0x140], xmm0
        LoadSS(c, 0, R32(c.esp + 0x38u));  // 0021EAC5 movss xmm0, dword ptr [esp+0x38]
        W32(c.esi + 0x144u, c.xmm[0].u[0]);  // 0021EACB movss [esi+0x144], xmm0
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0021EAD3 movss xmm0, dword ptr [esp+0x3C]
        c.esp = c.esp + 0x8u;  // 0021EAD9 add esp, 0x08
        c.ecx = c.edx;  // 0021EADC mov ecx, edx
        W32(c.esi + 0x148u, c.xmm[0].u[0]);  // 0021EADE movss [esi+0x148], xmm0
        CallAt(c, 0x002A1830, 0x0021EAEB);  // 0021EAE6 call 0x002A1830
        W32(c.esi + 0x154u, c.xmm[0].u[0]);  // 0021EAEB movss [esi+0x154], xmm0
        if (R32(c.edi + 0x278u) == 0x1u) {  // 0021EAFA jnz 0x0021EB0B
            W32(c.edi + 0x278u, 0x7u);  // 0021EAFC mov dword ptr [edi+0x278], 0x07
            CallAt(c, 0x001FFDB0, 0x0021EB0B);  // 0021EB06 call 0x001FFDB0
        }
        Push(c, c.ebx);  // 0021EB0B push ebx
        Push(c, c.edi);  // 0021EB0C push edi
        CallAt(c, 0x0021DC80, 0x0021EB12);  // 0021EB0D call 0x0021DC80
        c.xmm[0] = X86Xmm{};  // 0021EB12 xorps xmm0, xmm0
        W32(c.edi + 0x2A8u, c.xmm[0].u[0]);  // 0021EB15 movss [edi+0x2A8], xmm0
        W32(c.edi + 0x2A4u, c.xmm[0].u[0]);  // 0021EB1D movss [edi+0x2A4], xmm0
        W32(c.edi + 0x2A0u, c.xmm[0].u[0]);  // 0021EB25 movss [edi+0x2A0], xmm0
        Push(c, 0x1u);  // 0021EB2D push 0x01
        Push(c, c.esi);  // 0021EB2F push esi
        W32(c.edi + 0x2CCu, c.xmm[0].u[0]);  // 0021EB30 movss [edi+0x2CC], xmm0
        W32(c.edi + 0x2C8u, c.xmm[0].u[0]);  // 0021EB38 movss [edi+0x2C8], xmm0
        W32(c.edi + 0x2C4u, c.xmm[0].u[0]);  // 0021EB40 movss [edi+0x2C4], xmm0
        CallAt(c, 0x002E3F10, 0x0021EB4D);  // 0021EB48 call 0x002E3F10
        c.esp = c.esp + 0x8u;  // 0021EB4D add esp, 0x08
        goto loc_0021EB76;  // 0021EB50 jmp 0x0021EB76
    }
    Push(c, c.ebx);  // 0021EB52 push ebx
    Push(c, c.edi);  // 0021EB53 push edi
    CallAt(c, 0x0021DC80, 0x0021EB59);  // 0021EB54 call 0x0021DC80
    Push(c, c.edi);  // 0021EB59 push edi
    CallAt(c, 0x0021BE30, 0x0021EB5F);  // 0021EB5A call 0x0021BE30
    c.edx = R32(c.edi + 0x318u);  // 0021EB5F mov edx, [edi+0x318]
    c.ecx = c.edi + 0x31Cu;  // 0021EB65 lea ecx, [edi+0x31C]
    Push(c, c.ecx);  // 0021EB6B push ecx
    Push(c, c.edx);  // 0021EB6C push edx
    Push(c, c.esi);  // 0021EB6D push esi
    CallAt(c, 0x00250BF0, 0x0021EB73);  // 0021EB6E call 0x00250BF0
    c.esp = c.esp + 0xCu;  // 0021EB73 add esp, 0x0C
loc_0021EB76:
    if (R32(c.edi + 0x278u) != 0x1u) {  // 0021EB7D jz 0x0021EB89
        W32(c.edi + 0x798u, 0x0u);  // 0021EB7F mov dword ptr [edi+0x798], 0x00
    }
    c.edi = R32(c.edi);  // 0021EB89 mov edi, [edi]
    c.esi = c.edi + 0x140u;  // 0021EB8B lea esi, [edi+0x140]
    Push(c, c.edi);  // 0021EB91 push edi
    CallAt(c, 0x00207780, 0x0021EB97);  // 0021EB92 call 0x00207780
    c.esp = c.esp + 0x4u;  // 0021EB97 add esp, 0x04
loc_0021EB9A:
    c.edi = Pop(c);  // 0021EB9A pop edi
    c.esi = Pop(c);  // 0021EB9B pop esi
    c.esp = c.esp + 0x60u;  // 0021EB9C add esp, 0x60
    return Ret(c);  // 0021EB9F ret
}

// Actor_UpdateAnimScriptThenMovement (0021EBA0)
// Actor_UpdateAnimScriptThenMovement (eax actor): the anim script (0x205dd0), then on into the movement (0x21ea60)
void Actor_UpdateAnimScriptThenMovement(X86Context& c) {
    Push(c, c.esi);  // 0021EBA0 push esi
    c.esi = c.eax;  // 0021EBA1 mov esi, eax
    CallAt(c, 0x00205DD0, 0x0021EBA8);  // 0021EBA3 call 0x00205DD0
    c.eax = c.esi;  // 0021EBA8 mov eax, esi
    c.esi = Pop(c);  // 0021EBAA pop esi
    return Jump(c, 0x0021EA60);  // 0021EBAB jmp 0x0021EA60
}

// Actor_Pain_Think (0021EBB0): the actor's think in pain (in: ECX, EDX)
void Actor_Pain_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0021EBB0 push ebx
    Push(c, c.ebp);  // 0021EBB1 push ebp
    Push(c, c.edi);  // 0021EBB2 push edi
    c.edi = c.ecx;  // 0021EBB3 mov edi, ecx
    c.ecx = R32(c.edi + 0xC0u);  // 0021EBB5 mov ecx, [edi+0xC0]
    W32(c.edi + 0x13E8u, 0x831F68u);  // 0021EBBB mov dword ptr [edi+0x13E8], 0x831F68
    c.eax = R32(0x98540Cu);  // 0021EBC5 mov eax, [0x0098540C]
    c.ebx = 0u;  // 0021EBCA xor ebx, ebx
    ua = c.eax; ub = c.ecx;
    c.ebp = c.edx;  // 0021EBCE mov ebp, edx
    if (int32_t(ua) <= int32_t(ub)) goto loc_0021EC49;  // 0021EBD0 jle 0x0021EC49
    c.ecx = R32(c.edi + 0x24Cu);  // 0021EBD2 mov ecx, [edi+0x24C]
    c.eax = c.ecx;  // 0021EBD8 mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 0021EBDA and eax, 0xFF
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021EC0E;  // 0021EBE4 jnl 0x0021EC0E
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);  // 0021EBE6 mov edx, [eax*8+0x8DD22C]
    c.ecx = c.ecx >> 8u;  // 0021EBED shr ecx, 0x08
    if (c.ecx != c.edx) goto loc_0021EC0E;  // 0021EBF2 jnz 0x0021EC0E
    c.eax = R32(c.eax * 8 + 0x8DD228u);  // 0021EBF4 mov eax, [eax*8+0x8DD228]
    if (c.eax == c.ebx) goto loc_0021EC0E;  // 0021EBFD jz 0x0021EC0E
    c.eax = R32(c.eax + 0x10u);  // 0021EBFF mov eax, [eax+0x10]
    c.eax = c.eax >> 3u;  // 0021EC02 shr eax, 0x03
    SetLow8(c.eax, ~(c.eax & 0xFF));  // 0021EC05 not al
    c.eax = c.eax & 0x1u;  // 0021EC07 and eax, 0x01
    if (c.eax != c.ebx) goto loc_0021EC49;  // 0021EC0C jnz 0x0021EC49
loc_0021EC0E:
    c.ecx = R32(c.edi + 0xA0u);  // 0021EC0E mov ecx, [edi+0xA0]
    W32(c.edi + c.ecx * 8 + 0x38u, 0x3u);  // 0021EC14 mov dword ptr [edi+ecx*8+0x38], 0x03
    c.edx = R32(c.edi + 0xA0u);  // 0021EC1C mov edx, [edi+0xA0]
    W32(c.edi + c.edx * 8 + 0x3Cu, c.ebx);  // 0021EC22 mov [edi+edx*8+0x3C], ebx
    c.ecx = R32(c.edi + 0xA0u);  // 0021EC26 mov ecx, [edi+0xA0]
    c.ecx = c.ecx + 1u;  // 0021EC2C inc ecx
    c.eax = c.edi;  // 0021EC2D mov eax, edi
    W32(c.edi + 0xA0u, c.ecx);  // 0021EC2F mov [edi+0xA0], ecx
    CallAt(c, 0x001FD860, 0x0021EC3A);  // 0021EC35 call 0x001FD860
    W32(c.edi + 0xBCu, R32(c.edi + 0xBCu) - 1u);  // 0021EC3A dec [edi+0xBC]
    c.edi = Pop(c);  // 0021EC40 pop edi
    c.ebp = Pop(c);  // 0021EC41 pop ebp
    c.eax = 0x1u;  // 0021EC42 mov eax, 0x01
    c.ebx = Pop(c);  // 0021EC47 pop ebx
    return Ret(c);  // 0021EC48 ret
loc_0021EC49:
    c.eax = R32(0x97A750u);  // 0021EC49 mov eax, [0x0097A750]
    Push(c, c.esi);  // 0021EC4E push esi
    c.esi = R32(c.edi);  // 0021EC4F mov esi, [edi]
    Push(c, c.eax);  // 0021EC51 push eax
    CallAt(c, 0x002B75C0, 0x0021EC57);  // 0021EC52 call 0x002B75C0
    c.ecx = R32(c.edi);  // 0021EC57 mov ecx, [edi]
    if (R32(c.ecx + 0x374u) == c.ebx) goto loc_0021EC9C;  // 0021EC5F jz 0x0021EC9C
    c.edx = R32(0x98540Cu);  // 0021EC61 mov edx, [0x0098540C]
    c.edx = c.edx - R32(c.edi + 0xC0u);  // 0021EC67 sub edx, [edi+0xC0]
    if (int32_t(c.edx) < int32_t(0x1F4u)) goto loc_0021EC9C;  // 0021EC73 jl 0x0021EC9C
    c.ecx = R32(c.edi + 0x4u);  // 0021EC75 mov ecx, [edi+0x04]
    c.edx = R32(c.ecx);  // 0021EC78 mov edx, [ecx]
    c.ecx = R32(c.ecx + 0x4u);  // 0021EC7A mov ecx, [ecx+0x04]
    Push(c, c.ebx);  // 0021EC7D push ebx
    c.eax = c.edx + 0x140u;  // 0021EC7E lea eax, [edx+0x140]
    Push(c, c.eax);  // 0021EC84 push eax
    c.eax = 0x1u;  // 0021EC85 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0021EC8A shl eax, cl
    Push(c, 0x5u);  // 0021EC8C push 0x05
    Push(c, c.edx);  // 0021EC8E push edx
    CallAt(c, 0x00214A90, 0x0021EC94);  // 0021EC8F call 0x00214A90
    c.ecx = R32(c.edi);  // 0021EC94 mov ecx, [edi]
    W32(c.ecx + 0x374u, c.ebx);  // 0021EC96 mov [ecx+0x374], ebx
loc_0021EC9C:
    c.ecx = R32(c.edi + 0x12A0u);  // 0021EC9C mov ecx, [edi+0x12A0]
    if (c.ecx != c.ebx) {  // 0021ECA4 jz 0x0021ECAD
        c.esi = c.edi;  // 0021ECA6 mov esi, edi
        CallAt(c, 0x00200050, 0x0021ECAD);  // 0021ECA8 call 0x00200050
    }
    Push(c, c.edi);  // 0021ECAD push edi
    CallAt(c, 0x002135D0, 0x0021ECB3);  // 0021ECAE call 0x002135D0
    Push(c, 0x1u);  // 0021ECB3 push 0x01
    Push(c, c.edi);  // 0021ECB5 push edi
    CallAt(c, 0x002185C0, 0x0021ECBB);  // 0021ECB6 call 0x002185C0
    c.esi = c.edi;  // 0021ECBB mov esi, edi
    W32(c.edi + 0x12Cu, 0x1u);  // 0021ECBD mov dword ptr [edi+0x12C], 0x01
    W32(c.edi + 0x254u, 0x987B78u);  // 0021ECC7 mov dword ptr [edi+0x254], 0x987B78
    W32(c.edi + 0x27Cu, 0x4u);  // 0021ECD1 mov dword ptr [edi+0x27C], 0x04
    W8(c.edi + 0x285u, uint8_t((c.ebx & 0xFF)));  // 0021ECDB mov byte ptr [edi+0x285], bl
    CallAt(c, 0x00205DD0, 0x0021ECE6);  // 0021ECE1 call 0x00205DD0
    c.ebx = c.ebp;  // 0021ECE6 mov ebx, ebp
    c.eax = c.edi;  // 0021ECE8 mov eax, edi
    CallAt(c, 0x0021EA60, 0x0021ECEF);  // 0021ECEA call 0x0021EA60
    c.esi = Pop(c);  // 0021ECEF pop esi
    c.edi = Pop(c);  // 0021ECF0 pop edi
    c.ebp = Pop(c);  // 0021ECF1 pop ebp
    c.eax = 0u;  // 0021ECF2 xor eax, eax
    c.ebx = Pop(c);  // 0021ECF4 pop ebx
    return Ret(c);  // 0021ECF5 ret
}

// Actor_Negotiation_Think (0021F010): the actor's think while it crosses a negotiation node (in: ECX, EDX)
void Actor_Negotiation_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0021F010 push ebx
    Push(c, c.esi);  // 0021F011 push esi
    Push(c, c.edi);  // 0021F012 push edi
    c.edi = c.ecx;  // 0021F013 mov edi, ecx
    c.eax = R32(c.edi + 0x268u);  // 0021F015 mov eax, [edi+0x268]
    ua = c.eax; ub = 0x1u;
    c.ebx = c.edx;  // 0021F01E mov ebx, edx
    c.ecx = 0x6u;  // 0021F020 mov ecx, 0x06
    if (ua == ub) {  // 0021F025 jnz 0x0021F02E
        c.ecx = 0x4u;  // 0021F027 mov ecx, 0x04
        goto loc_0021F038;  // 0021F02C jmp 0x0021F038
    }
    if (c.eax != 0x3u) goto loc_0021F038;  // 0021F031 jnz 0x0021F038
    c.ecx = 0x5u;  // 0021F033 mov ecx, 0x05
loc_0021F038:
    c.eax = c.edi + 0x258u;  // 0021F038 lea eax, [edi+0x258]
    W32(c.edi + 0x254u, c.eax);  // 0021F03E mov [edi+0x254], eax
    c.eax = R32(c.edi + 0x280u);  // 0021F044 mov eax, [edi+0x280]
    if (c.eax != 0) {  // 0021F04C jz 0x0021F056
        W32(c.edi + 0x27Cu, c.eax);  // 0021F04E mov [edi+0x27C], eax
        goto loc_0021F05C;  // 0021F054 jmp 0x0021F05C
    }
    W32(c.edi + 0x27Cu, c.ecx);  // 0021F056 mov [edi+0x27C], ecx
loc_0021F05C:
    c.esi = c.edi;  // 0021F05C mov esi, edi
    W8(c.edi + 0x285u, uint8_t(0x1u));  // 0021F05E mov byte ptr [edi+0x285], 0x01
    CallAt(c, 0x00205DD0, 0x0021F06A);  // 0021F065 call 0x00205DD0
    c.ecx = R32(c.edi + 0x24Cu);  // 0021F06A mov ecx, [edi+0x24C]
    c.eax = c.ecx;  // 0021F070 mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 0021F072 and eax, 0xFF
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021F109;  // 0021F07C jnl 0x0021F109
    c.esi = R32(c.eax * 8 + 0x8DD22Cu);  // 0021F082 mov esi, [eax*8+0x8DD22C]
    c.edx = c.ecx;  // 0021F089 mov edx, ecx
    c.edx = c.edx >> 8u;  // 0021F08B shr edx, 0x08
    if (c.edx != c.esi) goto loc_0021F109;  // 0021F090 jnz 0x0021F109
    c.edx = R32(c.eax * 8 + 0x8DD228u);  // 0021F092 mov edx, [eax*8+0x8DD228]
    if (c.edx == 0) goto loc_0021F109;  // 0021F09B jz 0x0021F109
    c.eax = c.ecx;  // 0021F09D mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 0021F09F and eax, 0xFF
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021F109;  // 0021F0A9 jnl 0x0021F109
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);  // 0021F0AB mov edx, [eax*8+0x8DD22C]
    c.ecx = c.ecx >> 8u;  // 0021F0B2 shr ecx, 0x08
    if (c.ecx != c.edx) goto loc_0021F109;  // 0021F0B7 jnz 0x0021F109
    c.eax = R32(c.eax * 8 + 0x8DD228u);  // 0021F0B9 mov eax, [eax*8+0x8DD228]
    if (c.eax == 0) goto loc_0021F109;  // 0021F0C2 jz 0x0021F109
    c.eax = R32(c.eax + 0x10u);  // 0021F0C4 mov eax, [eax+0x10]
    c.eax = c.eax >> 3u;  // 0021F0C7 shr eax, 0x03
    SetLow8(c.eax, ~(c.eax & 0xFF));  // 0021F0CA not al
    c.eax = c.eax & 0x1u;  // 0021F0CC and eax, 0x01
    if (c.eax == 0) goto loc_0021F109;  // 0021F0D1 jz 0x0021F109
    c.ecx = R32(c.edi + 0x12A0u);  // 0021F0D3 mov ecx, [edi+0x12A0]
    ua = c.ecx;
    W32(c.edi + 0x13E8u, 0x83CF54u);  // 0021F0DB mov dword ptr [edi+0x13E8], 0x83CF54
    if (ua != 0) {  // 0021F0E5 jz 0x0021F0EE
        c.esi = c.edi;  // 0021F0E7 mov esi, edi
        CallAt(c, 0x00200050, 0x0021F0EE);  // 0021F0E9 call 0x00200050
    }
    Push(c, c.edi);  // 0021F0EE push edi
    CallAt(c, 0x002135D0, 0x0021F0F4);  // 0021F0EF call 0x002135D0
    Push(c, 0x1u);  // 0021F0F4 push 0x01
    Push(c, c.edi);  // 0021F0F6 push edi
    CallAt(c, 0x002185C0, 0x0021F0FC);  // 0021F0F7 call 0x002185C0
    c.eax = c.edi;  // 0021F0FC mov eax, edi
    CallAt(c, 0x0021EA60, 0x0021F103);  // 0021F0FE call 0x0021EA60
    c.edi = Pop(c);  // 0021F103 pop edi
    c.esi = Pop(c);  // 0021F104 pop esi
    c.eax = 0u;  // 0021F105 xor eax, eax
    c.ebx = Pop(c);  // 0021F107 pop ebx
    return Ret(c);  // 0021F108 ret
loc_0021F109:
    c.esi = c.edi + 0x3C0u;  // 0021F109 lea esi, [edi+0x3C0]
    Push(c, c.ebp);  // 0021F10F push ebp
    c.eax = c.esi;  // 0021F110 mov eax, esi
    CallAt(c, 0x001FE3C0, 0x0021F117);  // 0021F112 call 0x001FE3C0
    c.ebx = R32(c.edi);  // 0021F117 mov ebx, [edi]
    c.ebx = c.ebx + 0x140u;  // 0021F119 add ebx, 0x140
    c.ebp = c.eax;  // 0021F11F mov ebp, eax
    CallAt(c, 0x001FEE70, 0x0021F126);  // 0021F121 call 0x001FEE70
    c.ebx = 0u;  // 0021F126 xor ebx, ebx
    Push(c, 0x1u);  // 0021F128 push 0x01
    Push(c, c.ebx);  // 0021F12A push ebx
    W16(c.esi + 0x380u, uint16_t((c.ebx & 0xFFFF)));  // 0021F12B mov word ptr [esi+0x380], bx
    W16(c.esi + 0x382u, uint16_t((c.ebx & 0xFFFF)));  // 0021F132 mov word ptr [esi+0x382], bx
    c.ecx = R32(c.edi + 0x77Cu);  // 0021F139 mov ecx, [edi+0x77C]
    Push(c, c.ebx);  // 0021F13F push ebx
    c.eax = c.edi + 0x750u;  // 0021F140 lea eax, [edi+0x750]
    Push(c, c.eax);  // 0021F146 push eax
    c.ecx = c.ecx | 0x180u;  // 0021F147 or ecx, 0x180
    Push(c, c.edi);  // 0021F14D push edi
    c.eax = c.ebp;  // 0021F14E mov eax, ebp
    W32(c.edi + 0x7C4u, c.ebx);  // 0021F150 mov [edi+0x7C4], ebx
    W32(c.edi + 0x77Cu, c.ecx);  // 0021F156 mov [edi+0x77C], ecx
    CallAt(c, 0x0021A030, 0x0021F161);  // 0021F15C call 0x0021A030
    c.ecx = R32(c.edi + 0x77Cu);  // 0021F161 mov ecx, [edi+0x77C]
    c.edx = R32(c.edi + 0xA0u);  // 0021F167 mov edx, [edi+0xA0]
    c.ecx = c.ecx & 0xFFFFFEFFu;  // 0021F16D and ecx, 0xFFFFFEFF
    c.ecx = c.ecx | 0x80u;  // 0021F173 or ecx, 0x80
    W32(c.edi + 0x77Cu, c.ecx);  // 0021F179 mov [edi+0x77C], ecx
    W32(c.edi + c.edx * 8 + 0x38u, 0x3u);  // 0021F17F mov dword ptr [edi+edx*8+0x38], 0x03
    c.eax = R32(c.edi + 0xA0u);  // 0021F187 mov eax, [edi+0xA0]
    W32(c.edi + c.eax * 8 + 0x3Cu, c.ebx);  // 0021F18D mov [edi+eax*8+0x3C], ebx
    c.ecx = R32(c.edi + 0xA0u);  // 0021F191 mov ecx, [edi+0xA0]
    c.ecx = c.ecx + 1u;  // 0021F197 inc ecx
    c.eax = c.edi;  // 0021F198 mov eax, edi
    W32(c.edi + 0xA0u, c.ecx);  // 0021F19A mov [edi+0xA0], ecx
    CallAt(c, 0x001FD860, 0x0021F1A5);  // 0021F1A0 call 0x001FD860
    c.eax = R32(c.edi + 0xBCu);  // 0021F1A5 mov eax, [edi+0xBC]
    c.eax = c.eax - 1u;  // 0021F1AB dec eax
    c.ebp = Pop(c);  // 0021F1AC pop ebp
    W32(c.edi + 0xBCu, c.eax);  // 0021F1AD mov [edi+0xBC], eax
    c.edi = Pop(c);  // 0021F1B3 pop edi
    c.esi = Pop(c);  // 0021F1B4 pop esi
    c.eax = 0x1u;  // 0021F1B5 mov eax, 0x01
    c.ebx = Pop(c);  // 0021F1BA pop ebx
    return Ret(c);  // 0021F1BB ret
}

// Actor_Grenade_NodeClaimRevoked (0021F4E0): the actor's claimed node taken from it while reacting to a grenade:
// claim revoked, reaction chosen again (in: ECX, EAX)
void Actor_Grenade_NodeClaimRevoked(X86Context& c) {
    Push(c, c.ecx);  // 0021F4E0 push ecx
    Push(c, c.esi);  // 0021F4E1 push esi
    Push(c, c.edi);  // 0021F4E2 push edi
    c.edi = c.ecx;  // 0021F4E3 mov edi, ecx
    c.edx = R32(c.edi + 0x4u);  // 0021F4E5 mov edx, [edi+0x04]
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x48u)));  // 0021F4E8 mov ax, word ptr [edx+0x48]
    if ((c.eax & 0xFFFF) != 0) {  // 0021F4EF jz 0x0021F4F7
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_0021F4FB;  // 0021F4F5 jnz 0x0021F4FB
    }
    c.esi = 0u;  // 0021F4F7 xor esi, esi
    goto loc_0021F529;  // 0021F4F9 jmp 0x0021F529
loc_0021F4FB:
    c.esi = R32(0x95F4F4u);  // 0021F4FB mov esi, [0x0095F4F4]
    c.ecx = 0u;  // 0021F501 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 0021F503 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 0021F506 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 0021F50A dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 0021F50B movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 0021F50E mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == 0) {  // 0021F514 jnz 0x0021F51A
        c.esi = 0u;  // 0021F516 xor esi, esi
        goto loc_0021F529;  // 0021F518 jmp 0x0021F529
    }
    c.esi = R32(c.ecx + 0x10u);  // 0021F51A mov esi, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 0021F51D and eax, 0x1FF
    c.eax = c.eax << 7u;  // 0021F522 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 0021F525 add eax, esi
    c.esi = c.eax;  // 0021F527 mov esi, eax
loc_0021F529:
    W16(c.esp + 0x8u, uint16_t(0x0u));  // 0021F529 mov word ptr [esp+0x08], 0x00
    c.eax = R32(c.esp + 0x8u);  // 0021F530 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0021F534 push eax
    Push(c, c.edx);  // 0021F535 push edx
    CallAt(c, 0x00200960, 0x0021F53B);  // 0021F536 call 0x00200960
    c.ecx = R32(c.edi + 0x4u);  // 0021F53B mov ecx, [edi+0x04]
    c.edx = R32(c.ecx + 0x4u);  // 0021F53E mov edx, [ecx+0x04]
    Push(c, c.edx);  // 0021F541 push edx
    CallAt(c, 0x002BA0D0, 0x0021F547);  // 0021F542 call 0x002BA0D0
    c.eax = R32(c.edi + 0x28u);  // 0021F547 mov eax, [edi+0x28]
    c.esp = c.esp + 0x4u;  // 0021F54A add esp, 0x04
    if (c.eax != 0x259u) {  // 0021F552 jz 0x0021F55B
        if (c.eax != 0x25Cu) goto loc_0021F56E;  // 0021F559 jnz 0x0021F56E
    }
    c.eax = R32(c.edi + 0x1310u);  // 0021F55B mov eax, [edi+0x1310]
    if (c.eax == 0) goto loc_0021F56E;  // 0021F563 jz 0x0021F56E
    Push(c, 0x1u);  // 0021F565 push 0x01
    c.eax = c.edi;  // 0021F567 mov eax, edi
    CallAt(c, 0x0021E120, 0x0021F56E);  // 0021F569 call 0x0021E120
loc_0021F56E:
    c.edi = Pop(c);  // 0021F56E pop edi
    c.eax = 0x1u;  // 0021F56F mov eax, 0x01
    c.esi = Pop(c);  // 0021F574 pop esi
    c.ecx = Pop(c);  // 0021F575 pop ecx
    return Ret(c);  // 0021F576 ret
}

// Actor_Grenade_UpdateReaction (0021F6D0): the grenade reaction: throw back when it can, else check the claimed node
// is still safe and choose again (in: ESI)
void Actor_Grenade_UpdateReaction(X86Context& c) {
    c.eax = R32(c.esi + 0x1310u);  // 0021F6D0 mov eax, [esi+0x1310]
    c.eax = R32(c.eax + 0x378u);  // 0021F6D6 mov eax, [eax+0x378]
    c.ecx = R32(c.esi);  // 0021F6DC mov ecx, [esi]
    c.esp = c.esp - 0xCu;  // 0021F6DE sub esp, 0x0C
    if (c.eax != c.ecx) {  // 0021F6E3 jz 0x0021F6F3
        if (c.eax != 0) goto loc_0021F70D;  // 0021F6E7 jnz 0x0021F70D
        c.eax = R32(c.esi + 0x1324u);  // 0021F6E9 mov eax, [esi+0x1324]
        if (c.eax != 0) goto loc_0021F70D;  // 0021F6F1 jnz 0x0021F70D
    }
    Push(c, c.esi);  // 0021F6F3 push esi
    CallAt(c, 0x0021AF20, 0x0021F6F9);  // 0021F6F4 call 0x0021AF20
    if (c.eax != 0) goto loc_0021F784;  // 0021F6FB jnz 0x0021F784
    c.ecx = R32(c.esi + 0x1310u);  // 0021F701 mov ecx, [esi+0x1310]
    W32(c.ecx + 0x378u, c.eax);  // 0021F707 mov [ecx+0x378], eax
loc_0021F70D:
    c.eax = R32(c.esi + 0x4u);  // 0021F70D mov eax, [esi+0x04]
    Push(c, c.edi);  // 0021F710 push edi
    c.edi = c.eax + 0x48u;  // 0021F711 lea edi, [eax+0x48]
    c.eax = c.edi;  // 0021F714 mov eax, edi
    CallAt(c, 0x00014480, 0x0021F71B);  // 0021F716 call 0x00014480
    if ((c.eax & 0xFF) != 0) {  // 0021F71D jz 0x0021F72D
        c.eax = c.edi;  // 0021F71F mov eax, edi
        CallAt(c, 0x002B9F90, 0x0021F726);  // 0021F721 call 0x002B9F90
        c.ecx = c.eax;  // 0021F726 mov ecx, eax
        c.ecx = c.ecx + 0x44u;  // 0021F728 add ecx, 0x44
        goto loc_0021F76F;  // 0021F72B jmp 0x0021F76F
    }
    if (int16_t(uint32_t(R16(c.esi + 0x740u))) > int16_t(0x0u)) {  // 0021F735 jle 0x0021F767
        LoadSS(c, 0, R32(c.esi + 0x750u));  // 0021F737 movss xmm0, dword ptr [esi+0x750]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0021F73F movss [esp+0x04], xmm0
        LoadSS(c, 0, R32(c.esi + 0x754u));  // 0021F745 movss xmm0, dword ptr [esi+0x754]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0021F74D movss [esp+0x08], xmm0
        LoadSS(c, 0, R32(c.esi + 0x758u));  // 0021F753 movss xmm0, dword ptr [esi+0x758]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0021F75B movss [esp+0x0C], xmm0
        c.ecx = c.esp + 0x4u;  // 0021F761 lea ecx, [esp+0x04]
        goto loc_0021F76F;  // 0021F765 jmp 0x0021F76F
    }
    c.ecx = R32(c.esi);  // 0021F767 mov ecx, [esi]
    c.ecx = c.ecx + 0x140u;  // 0021F769 add ecx, 0x140
loc_0021F76F:
    c.edx = c.esi;  // 0021F76F mov edx, esi
    CallAt(c, 0x0020C9C0, 0x0021F776);  // 0021F771 call 0x0020C9C0
    if (c.eax == 0) {  // 0021F778 jnz 0x0021F783
        Push(c, 0x1u);  // 0021F77A push 0x01
        c.eax = c.esi;  // 0021F77C mov eax, esi
        CallAt(c, 0x0021E120, 0x0021F783);  // 0021F77E call 0x0021E120
    }
    c.edi = Pop(c);  // 0021F783 pop edi
loc_0021F784:
    c.esp = c.esp + 0xCu;  // 0021F784 add esp, 0x0C
    return Ret(c);  // 0021F787 ret
}

// Actor_Exposed_ReacquireProximatePath (0021F9D0): exposed state: combat when it can, else a path away to get back in
// range (in: ESI)
void Actor_Exposed_ReacquireProximatePath(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x10u;  // 0021F9D0 sub esp, 0x10
    c.eax = c.esi;  // 0021F9D3 mov eax, esi
    CallAt(c, 0x0021E7C0, 0x0021F9DA);  // 0021F9D5 call 0x0021E7C0
    if ((c.eax & 0xFF) == 0) {  // 0021F9DC jnz 0x0021FAEE
        c.eax = R32(c.esi + 0x4u);  // 0021F9E2 mov eax, [esi+0x04]
        c.eax = R32(c.eax + 0x3Cu);  // 0021F9E5 mov eax, [eax+0x3C]
        c.eax = R32(c.eax);  // 0021F9E8 mov eax, [eax]
        LoadSS(c, 0, R32(c.eax + 0x140u));  // 0021F9EA movss xmm0, dword ptr [eax+0x140]
        LoadSS(c, 1, R32(c.eax + 0x144u));  // 0021F9F2 movss xmm1, dword ptr [eax+0x144]
        LoadSS(c, 2, R32(c.eax + 0x148u));  // 0021F9FA movss xmm2, dword ptr [eax+0x148]
        c.eax = R32(c.esi);  // 0021FA02 mov eax, [esi]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0021FA04 movss [esp+0x04], xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x140u);  // 0021FA0A subss xmm0, [eax+0x140]
        c.eax = c.eax + 0x140u;  // 0021FA12 add eax, 0x140
        c.xmm[3] = c.xmm[0];  // 0021FA17 movaps xmm3, xmm0
        W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0021FA1A movss [esp+0x08], xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);  // 0021FA20 subss xmm1, [eax+0x04]
        W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 0021FA25 movss [esp+0x0C], xmm2
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);  // 0021FA2B subss xmm2, [eax+0x08]
        c.xmm[0] = c.xmm[2];  // 0021FA30 movaps xmm0, xmm2
        c.xmm[2] = c.xmm[1];  // 0021FA33 movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0021FA36 mulss xmm2, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0021FA3A mulss xmm0, xmm0
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0021FA3E addss xmm0, xmm2
        c.xmm[1] = c.xmm[3];  // 0021FA42 movaps xmm1, xmm3
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0021FA45 mulss xmm1, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0021FA49 addss xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC24u));  // 0021FA4D mulss xmm0, [0x0083EC24]
        LoadSS(c, 1, R32(c.esi + 0x82Cu));  // 0021FA55 movss xmm1, dword ptr [esi+0x82C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83F028u));  // 0021FA5D mulss xmm1, [0x0083F028]
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.esp, c.xmm[0].u[0]);  // 0021FA68 movss [esp], xmm0
        if (fa > fb) {  // 0021FA6D jbe 0x0021FA74
            W32(c.esp, c.xmm[1].u[0]);  // 0021FA6F movss [esp], xmm1
        }
        c.ecx = R32(c.esp);  // 0021FA74 mov ecx, [esp]
        Push(c, 0x1u);  // 0021FA77 push 0x01
        Push(c, c.ecx);  // 0021FA79 push ecx
        c.edx = c.esp + 0xCu;  // 0021FA7A lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0021FA7E push edx
        Push(c, c.esi);  // 0021FA7F push esi
        c.eax = 0x1u;  // 0021FA80 mov eax, 0x01
        CallAt(c, 0x002199A0, 0x0021FA8A);  // 0021FA85 call 0x002199A0
        W32(c.esi + 0x28u, 0xD1u);  // 0021FA8A mov dword ptr [esi+0x28], 0xD1
        c.eax = R32(0x98540Cu);  // 0021FA91 mov eax, [0x0098540C]
        c.eax = c.eax + 1u;  // 0021FA96 inc eax
        W32(c.esi + 0x2Cu, c.eax);  // 0021FA97 mov [esi+0x2C], eax
        c.ecx = R32(0x98540Cu);  // 0021FA9A mov ecx, [0x0098540C]
        c.ecx = c.ecx + 0x1F5u;  // 0021FAA0 add ecx, 0x1F5
        W32(c.esi + 0x34u, c.ecx);  // 0021FAA6 mov [esi+0x34], ecx
        if (uint32_t(R16(c.esi + 0x740u)) != 0x0u) {  // 0021FAB1 jz 0x0021FACF
            W32(c.esi + 0x7ACu, 0xFFFFFFFEu);  // 0021FAB3 mov dword ptr [esi+0x7AC], 0xFFFFFFFE
            c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x740u)))));  // 0021FABD movsx edx, word ptr [esi+0x740]
            c.edx = c.edx + 1u;  // 0021FAC4 inc edx
            W32(c.esi + 0x7A8u, c.edx);  // 0021FAC5 mov [esi+0x7A8], edx
            c.esp = c.esp + 0x10u;  // 0021FACB add esp, 0x10
            return Ret(c);  // 0021FACE ret
        }
        W32(c.esi + 0x28u, 0xD2u);  // 0021FACF mov dword ptr [esi+0x28], 0xD2
        c.eax = R32(0x98540Cu);  // 0021FAD6 mov eax, [0x0098540C]
        c.eax = c.eax + 1u;  // 0021FADB inc eax
        W32(c.esi + 0x2Cu, c.eax);  // 0021FADC mov [esi+0x2C], eax
        c.ecx = R32(0x98540Cu);  // 0021FADF mov ecx, [0x0098540C]
        c.ecx = c.ecx + 0x1F5u;  // 0021FAE5 add ecx, 0x1F5
        W32(c.esi + 0x34u, c.ecx);  // 0021FAEB mov [esi+0x34], ecx
    }
    c.esp = c.esp + 0x10u;  // 0021FAEE add esp, 0x10
    return Ret(c);  // 0021FAF1 ret
}

// Actor_Exposed_ReacquireDirectPath (0021FB00): exposed state: combat when it can, else a path to the enemy trimmed
// at the goal (in: EAX)
void Actor_Exposed_ReacquireDirectPath(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0021FB00 sub esp, 0x0C
    Push(c, c.edi);  // 0021FB03 push edi
    c.edi = c.eax;  // 0021FB04 mov edi, eax
    CallAt(c, 0x0021E7C0, 0x0021FB0B);  // 0021FB06 call 0x0021E7C0
    if ((c.eax & 0xFF) != 0) goto loc_0021FC0A;  // 0021FB0D jnz 0x0021FC0A
    c.eax = R32(c.edi + 0x4u);  // 0021FB13 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x3Cu);  // 0021FB16 mov ecx, [eax+0x3C]
    c.eax = R32(c.ecx);  // 0021FB19 mov eax, [ecx]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 0021FB1B movss xmm0, dword ptr [eax+0x140]
    Push(c, 0x1u);  // 0021FB23 push 0x01
    Push(c, 0x1u);  // 0021FB25 push 0x01
    Push(c, 0x0u);  // 0021FB27 push 0x00
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0021FB29 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 0021FB2F movss xmm0, dword ptr [eax+0x144]
    Push(c, c.ecx);  // 0021FB37 push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0021FB38 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 0021FB3E movss xmm0, dword ptr [eax+0x148]
    Push(c, c.edi);  // 0021FB46 push edi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0021FB47 movss [esp+0x20], xmm0
    CallAt(c, 0x00219C40, 0x0021FB52);  // 0021FB4D call 0x00219C40
    c.eax = R32(c.edi + 0x4u);  // 0021FB52 mov eax, [edi+0x04]
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 0021FB55 movss xmm2, dword ptr [esp+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x14u);  // 0021FB5B subss xmm2, [eax+0x14]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0021FB60 movss xmm0, dword ptr [esp+0x04]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 0021FB66 movss xmm1, dword ptr [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0xCu);  // 0021FB6C subss xmm0, [eax+0x0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x10u);  // 0021FB71 subss xmm1, [eax+0x10]
    c.xmm[3] = c.xmm[2];  // 0021FB76 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0021FB79 mulss xmm3, xmm2
    if (!(c.xmm[3].f[0] > F(0x83EB6Cu))) {  // 0021FB84 jnbe 0x0021FB9E
        c.xmm[2] = c.xmm[1];  // 0021FB86 movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0021FB89 mulss xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 0021FB8D movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0021FB90 mulss xmm1, xmm0
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0021FB94 addss xmm2, xmm1
        if (!(c.xmm[2].f[0] > F(c.eax + 0x1Cu))) goto loc_0021FBA3;  // 0021FB9C jbe 0x0021FBA3
    }
    CallAt(c, 0x00201CF0, 0x0021FBA3);  // 0021FB9E call 0x00201CF0
loc_0021FBA3:
    W32(c.edi + 0x28u, 0xCFu);  // 0021FBA3 mov dword ptr [edi+0x28], 0xCF
    c.ecx = R32(0x98540Cu);  // 0021FBAA mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 0021FBB0 inc ecx
    W32(c.edi + 0x2Cu, c.ecx);  // 0021FBB1 mov [edi+0x2C], ecx
    c.edx = R32(0x98540Cu);  // 0021FBB4 mov edx, [0x0098540C]
    c.edx = c.edx + 0x1F5u;  // 0021FBBA add edx, 0x1F5
    W32(c.edi + 0x34u, c.edx);  // 0021FBC0 mov [edi+0x34], edx
    if (uint32_t(R16(c.edi + 0x740u)) != 0x0u) {  // 0021FBCB jz 0x0021FBEA
        W32(c.edi + 0x7ACu, 0xFFFFFFFEu);  // 0021FBCD mov dword ptr [edi+0x7AC], 0xFFFFFFFE
        c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x740u)))));  // 0021FBD7 movsx eax, word ptr [edi+0x740]
        c.eax = c.eax + 1u;  // 0021FBDE inc eax
        W32(c.edi + 0x7A8u, c.eax);  // 0021FBDF mov [edi+0x7A8], eax
        c.edi = Pop(c);  // 0021FBE5 pop edi
        c.esp = c.esp + 0xCu;  // 0021FBE6 add esp, 0x0C
        return Ret(c);  // 0021FBE9 ret
    }
    W32(c.edi + 0x28u, 0xD0u);  // 0021FBEA mov dword ptr [edi+0x28], 0xD0
    c.ecx = R32(0x98540Cu);  // 0021FBF1 mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 0021FBF7 inc ecx
    W32(c.edi + 0x2Cu, c.ecx);  // 0021FBF8 mov [edi+0x2C], ecx
    c.edx = R32(0x98540Cu);  // 0021FBFB mov edx, [0x0098540C]
    c.edx = c.edx + 0x1F5u;  // 0021FC01 add edx, 0x1F5
    W32(c.edi + 0x34u, c.edx);  // 0021FC07 mov [edi+0x34], edx
loc_0021FC0A:
    c.edi = Pop(c);  // 0021FC0A pop edi
    c.esp = c.esp + 0xCu;  // 0021FC0B add esp, 0x0C
    return Ret(c);  // 0021FC0E ret
}

// Actor_Death_Think (00220050): the actor's think while it dies (in: ECX, EDX)
void Actor_Death_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00220050 push ebx
    Push(c, c.esi);  // 00220051 push esi
    c.esi = c.ecx;  // 00220052 mov esi, ecx
    c.eax = R32(c.esi + 0x28u);  // 00220054 mov eax, [esi+0x28]
    Push(c, c.edi);  // 00220057 push edi
    c.edi = 0x190u;  // 00220058 mov edi, 0x190
    ua = c.eax; ub = c.edi;
    c.ebx = c.edx;  // 0022005F mov ebx, edx
    W32(c.esi + 0x13E8u, 0x831F60u);  // 00220061 mov dword ptr [esi+0x13E8], 0x831F60
    if (ua != ub) goto loc_002200A2;  // 0022006B jnz 0x002200A2
    c.eax = R32(0x98540Cu);  // 0022006D mov eax, [0x0098540C]
    c.eax = c.eax - R32(c.esi + 0x2Cu);  // 00220072 sub eax, [esi+0x2C]
    if (int32_t(c.eax) < int32_t(0x2EEu)) goto loc_002200A2;  // 0022007A jl 0x002200A2
    Push(c, c.esi);  // 0022007C push esi
    CallAt(c, 0x00214BD0, 0x00220082);  // 0022007D call 0x00214BD0
    W32(c.esi + 0x28u, 0x191u);  // 00220082 mov dword ptr [esi+0x28], 0x191
    c.ecx = R32(0x98540Cu);  // 00220089 mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 0022008F inc ecx
    W32(c.esi + 0x2Cu, c.ecx);  // 00220090 mov [esi+0x2C], ecx
    c.edx = R32(0x98540Cu);  // 00220093 mov edx, [0x0098540C]
    c.edx = c.edx + 0x1F5u;  // 00220099 add edx, 0x1F5
    W32(c.esi + 0x34u, c.edx);  // 0022009F mov [esi+0x34], edx
loc_002200A2:
    c.eax = R32(c.esi + 0x250u);  // 002200A2 mov eax, [esi+0x250]
    c.edx = 0x987B48u;  // 002200A8 mov edx, 0x987B48
    if (c.eax != c.edx) goto loc_00220103;  // 002200AF jnz 0x00220103
    c.ecx = R32(c.esi + 0x24Cu);  // 002200B1 mov ecx, [esi+0x24C]
    c.eax = c.ecx;  // 002200B7 mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 002200B9 and eax, 0xFF
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_002200EF;  // 002200C3 jnl 0x002200EF
    Push(c, c.ebp);  // 002200C5 push ebp
    c.ebp = R32(c.eax * 8 + 0x8DD22Cu);  // 002200C6 mov ebp, [eax*8+0x8DD22C]
    c.ecx = c.ecx >> 8u;  // 002200CD shr ecx, 0x08
    ua = c.ecx; ub = c.ebp;
    c.ebp = Pop(c);  // 002200D2 pop ebp
    if (ua != ub) goto loc_002200EF;  // 002200D3 jnz 0x002200EF
    c.eax = R32(c.eax * 8 + 0x8DD228u);  // 002200D5 mov eax, [eax*8+0x8DD228]
    if (c.eax == 0) goto loc_002200EF;  // 002200DE jz 0x002200EF
    c.eax = R32(c.eax + 0x10u);  // 002200E0 mov eax, [eax+0x10]
    c.eax = c.eax >> 3u;  // 002200E3 shr eax, 0x03
    SetLow8(c.eax, ~(c.eax & 0xFF));  // 002200E6 not al
    c.eax = c.eax & 0x1u;  // 002200E8 and eax, 0x01
    if (c.eax != 0) goto loc_00220103;  // 002200ED jnz 0x00220103
loc_002200EF:
    if (R32(c.esi + 0x28u) != c.edi) goto loc_002200FA;  // 002200F2 jnz 0x002200FA
    Push(c, c.esi);  // 002200F4 push esi
    CallAt(c, 0x00214BD0, 0x002200FA);  // 002200F5 call 0x00214BD0
loc_002200FA:
    c.edi = Pop(c);  // 002200FA pop edi
    c.esi = Pop(c);  // 002200FB pop esi
    c.eax = 0x2u;  // 002200FC mov eax, 0x02
    c.ebx = Pop(c);  // 00220101 pop ebx
    return Ret(c);  // 00220102 ret
loc_00220103:
    c.eax = R32(c.esi + 0x280u);  // 00220103 mov eax, [esi+0x280]
    ua = c.eax;
    W32(c.esi + 0x12Cu, 0x1u);  // 0022010B mov dword ptr [esi+0x12C], 0x01
    W32(c.esi + 0x254u, c.edx);  // 00220115 mov [esi+0x254], edx
    if (ua != 0) {  // 0022011B jz 0x00220125
        W32(c.esi + 0x27Cu, c.eax);  // 0022011D mov [esi+0x27C], eax
        goto loc_0022012F;  // 00220123 jmp 0x0022012F
    }
    W32(c.esi + 0x27Cu, 0x4u);  // 00220125 mov dword ptr [esi+0x27C], 0x04
loc_0022012F:
    W8(c.esi + 0x285u, uint8_t(0x0u));  // 0022012F mov byte ptr [esi+0x285], 0x00
    CallAt(c, 0x00205DD0, 0x0022013B);  // 00220136 call 0x00205DD0
    c.eax = c.esi;  // 0022013B mov eax, esi
    CallAt(c, 0x0021EA60, 0x00220142);  // 0022013D call 0x0021EA60
    c.eax = R32(c.esi + 0x198u);  // 00220142 mov eax, [esi+0x198]
    if (c.eax != 0) {  // 0022014A jz 0x00220158
        c.eax = R32(c.esi);  // 0022014C mov eax, [esi]
        Push(c, 0x1u);  // 0022014E push 0x01
        CallAt(c, 0x00211DB0, 0x00220155);  // 00220150 call 0x00211DB0
        c.esp = c.esp + 0x4u;  // 00220155 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x24u);  // 00220158 mov eax, [esi+0x24]
    c.ecx = R32(0x98540Cu);  // 0022015B mov ecx, [0x0098540C]
    c.eax = c.eax + 0x1F4u;  // 00220161 add eax, 0x1F4
    if (int32_t(c.ecx) >= int32_t(c.eax)) {  // 00220168 jl 0x00220193
        c.ecx = R32(c.esi);  // 0022016A mov ecx, [esi]
        W32(c.ecx + 0x134u, 0x4000000u);  // 0022016C mov dword ptr [ecx+0x134], 0x4000000
        c.edi = R32(c.esi);  // 00220176 mov edi, [esi]
        CallAt(c, 0x002D7FE0, 0x0022017D);  // 00220178 call 0x002D7FE0
        c.edx = R32(c.esi);  // 0022017D mov edx, [esi]
        c.eax = R32(c.edx + 0x238u);  // 0022017F mov eax, [edx+0x238]
        c.ecx = R32(c.eax + 0x568u);  // 00220185 mov ecx, [eax+0x568]
        if (c.ecx != 0) goto loc_002200FA;  // 0022018D jnz 0x002200FA
    }
    c.edi = Pop(c);  // 00220193 pop edi
    c.esi = Pop(c);  // 00220194 pop esi
    c.eax = 0u;  // 00220195 xor eax, eax
    c.ebx = Pop(c);  // 00220197 pop ebx
    return Ret(c);  // 00220198 ret
}

// Actor_CriticalSection_Think (002201A0): the actor's think in a critical section: state transitions, sight, enemy,
// anim script and movement (in: ECX, EDX)
void Actor_CriticalSection_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x98540Cu);  // 002201A0 mov eax, [0x0098540C]
    Push(c, c.ebx);  // 002201A5 push ebx
    Push(c, c.esi);  // 002201A6 push esi
    c.esi = c.ecx;  // 002201A7 mov esi, ecx
    c.ebx = c.edx;  // 002201A9 mov ebx, edx
    c.eax = c.eax - R32(c.esi + 0xC4u);  // 002201AB sub eax, [esi+0xC4]
    if (int32_t(c.eax) > int32_t(0x2710u)) {  // 002201B6 jle 0x002201F6
        c.eax = R32(c.esi + 0xA0u);  // 002201B8 mov eax, [esi+0xA0]
        W32(c.esi + c.eax * 8 + 0x38u, 0x3u);  // 002201BE mov dword ptr [esi+eax*8+0x38], 0x03
        c.ecx = R32(c.esi + 0xA0u);  // 002201C6 mov ecx, [esi+0xA0]
        W32(c.esi + c.ecx * 8 + 0x3Cu, 0x0u);  // 002201CC mov dword ptr [esi+ecx*8+0x3C], 0x00
        c.ecx = R32(c.esi + 0xA0u);  // 002201D4 mov ecx, [esi+0xA0]
        c.ecx = c.ecx + 1u;  // 002201DA inc ecx
        c.eax = c.esi;  // 002201DB mov eax, esi
        W32(c.esi + 0xA0u, c.ecx);  // 002201DD mov [esi+0xA0], ecx
        CallAt(c, 0x001FD860, 0x002201E8);  // 002201E3 call 0x001FD860
        W32(c.esi + 0xBCu, R32(c.esi + 0xBCu) - 1u);  // 002201E8 dec [esi+0xBC]
        c.esi = Pop(c);  // 002201EE pop esi
        c.eax = 0x1u;  // 002201EF mov eax, 0x01
        c.ebx = Pop(c);  // 002201F4 pop ebx
        return Ret(c);  // 002201F5 ret
    }
    c.ecx = R32(c.esi + 0x12A0u);  // 002201F6 mov ecx, [esi+0x12A0]
    ua = c.ecx;
    W32(c.esi + 0x13E8u, 0x83D31Cu);  // 002201FE mov dword ptr [esi+0x13E8], 0x83D31C
    if (ua != 0) {  // 00220208 jz 0x0022020F
        CallAt(c, 0x00200050, 0x0022020F);  // 0022020A call 0x00200050
    }
    Push(c, c.esi);  // 0022020F push esi
    CallAt(c, 0x002135D0, 0x00220215);  // 00220210 call 0x002135D0
    Push(c, 0x1u);  // 00220215 push 0x01
    Push(c, c.esi);  // 00220217 push esi
    CallAt(c, 0x002185C0, 0x0022021D);  // 00220218 call 0x002185C0
    c.eax = R32(c.esi + 0x278u);  // 0022021D mov eax, [esi+0x278]
    ua = c.eax; ub = 0x1u;
    c.edx = R32(c.esi + 0x250u);  // 00220226 mov edx, [esi+0x250]
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x284u)));  // 0022022C mov cl, byte ptr [esi+0x284]
    W32(c.esi + 0x254u, c.edx);  // 00220232 mov [esi+0x254], edx
    W32(c.esi + 0x27Cu, c.eax);  // 00220238 mov [esi+0x27C], eax
    W8(c.esi + 0x285u, uint8_t((c.ecx & 0xFF)));  // 0022023E mov byte ptr [esi+0x285], cl
    if (ua != ub) goto loc_0022025A;  // 00220244 jnz 0x0022025A
    if (int16_t(uint32_t(R16(c.esi + 0x740u))) > int16_t(0x0u)) goto loc_0022025A;  // 0022024E jnle 0x0022025A
    W32(c.esi + 0x27Cu, 0x7u);  // 00220250 mov dword ptr [esi+0x27C], 0x07
loc_0022025A:
    CallAt(c, 0x00205DD0, 0x0022025F);  // 0022025A call 0x00205DD0
    c.eax = c.esi;  // 0022025F mov eax, esi
    CallAt(c, 0x0021EA60, 0x00220266);  // 00220261 call 0x0021EA60
    c.esi = Pop(c);  // 00220266 pop esi
    c.eax = 0u;  // 00220267 xor eax, eax
    c.ebx = Pop(c);  // 00220269 pop ebx
    return Ret(c);  // 0022026A ret
}

// Actor_AnimCustom_Think (002203E0): the actor's think while a custom anim plays: anim script, sight, enemy and
// movement (in: ECX, EDX)
void Actor_AnimCustom_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002203E0 push ebx
    Push(c, c.esi);  // 002203E1 push esi
    c.esi = c.ecx;  // 002203E2 mov esi, ecx
    c.eax = c.esi + 0x258u;  // 002203E4 lea eax, [esi+0x258]
    W32(c.esi + 0x254u, c.eax);  // 002203EA mov [esi+0x254], eax
    c.eax = R32(c.esi + 0x280u);  // 002203F0 mov eax, [esi+0x280]
    ua = c.eax;
    c.ebx = c.edx;  // 002203F8 mov ebx, edx
    W32(c.esi + 0x13E8u, 0x83D378u);  // 002203FA mov dword ptr [esi+0x13E8], 0x83D378
    if (ua != 0) {  // 00220404 jz 0x0022040E
        W32(c.esi + 0x27Cu, c.eax);  // 00220406 mov [esi+0x27C], eax
        goto loc_00220418;  // 0022040C jmp 0x00220418
    }
    W32(c.esi + 0x27Cu, 0x4u);  // 0022040E mov dword ptr [esi+0x27C], 0x04
loc_00220418:
    W8(c.esi + 0x285u, uint8_t(0x1u));  // 00220418 mov byte ptr [esi+0x285], 0x01
    CallAt(c, 0x00205DD0, 0x00220424);  // 0022041F call 0x00205DD0
    c.ecx = R32(c.esi + 0x24Cu);  // 00220424 mov ecx, [esi+0x24C]
    c.eax = c.ecx;  // 0022042A mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 0022042C and eax, 0xFF
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_002204B4;  // 00220436 jnl 0x002204B4
    Push(c, c.edi);  // 00220438 push edi
    c.edi = R32(c.eax * 8 + 0x8DD22Cu);  // 00220439 mov edi, [eax*8+0x8DD22C]
    c.edx = c.ecx;  // 00220440 mov edx, ecx
    c.edx = c.edx >> 8u;  // 00220442 shr edx, 0x08
    ua = c.edx; ub = c.edi;
    c.edi = Pop(c);  // 00220447 pop edi
    if (ua != ub) goto loc_002204B4;  // 00220448 jnz 0x002204B4
    c.edx = R32(c.eax * 8 + 0x8DD228u);  // 0022044A mov edx, [eax*8+0x8DD228]
    if (c.edx == 0) goto loc_002204B4;  // 00220453 jz 0x002204B4
    c.eax = c.ecx;  // 00220455 mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 00220457 and eax, 0xFF
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_002204B4;  // 00220461 jnl 0x002204B4
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);  // 00220463 mov edx, [eax*8+0x8DD22C]
    c.ecx = c.ecx >> 8u;  // 0022046A shr ecx, 0x08
    if (c.ecx != c.edx) goto loc_002204B4;  // 0022046F jnz 0x002204B4
    c.eax = R32(c.eax * 8 + 0x8DD228u);  // 00220471 mov eax, [eax*8+0x8DD228]
    if (c.eax == 0) goto loc_002204B4;  // 0022047A jz 0x002204B4
    c.eax = R32(c.eax + 0x10u);  // 0022047C mov eax, [eax+0x10]
    c.eax = c.eax >> 3u;  // 0022047F shr eax, 0x03
    SetLow8(c.eax, ~(c.eax & 0xFF));  // 00220482 not al
    c.eax = c.eax & 0x1u;  // 00220484 and eax, 0x01
    if (c.eax == 0) goto loc_002204B4;  // 00220489 jz 0x002204B4
    c.ecx = R32(c.esi + 0x12A0u);  // 0022048B mov ecx, [esi+0x12A0]
    if (c.ecx != 0) {  // 00220493 jz 0x0022049A
        CallAt(c, 0x00200050, 0x0022049A);  // 00220495 call 0x00200050
    }
    Push(c, c.esi);  // 0022049A push esi
    CallAt(c, 0x002135D0, 0x002204A0);  // 0022049B call 0x002135D0
    Push(c, 0x1u);  // 002204A0 push 0x01
    Push(c, c.esi);  // 002204A2 push esi
    CallAt(c, 0x002185C0, 0x002204A8);  // 002204A3 call 0x002185C0
    c.eax = c.esi;  // 002204A8 mov eax, esi
    CallAt(c, 0x0021EA60, 0x002204AF);  // 002204AA call 0x0021EA60
    c.esi = Pop(c);  // 002204AF pop esi
    c.eax = 0u;  // 002204B0 xor eax, eax
    c.ebx = Pop(c);  // 002204B2 pop ebx
    return Ret(c);  // 002204B3 ret
loc_002204B4:
    c.eax = R32(c.esi + 0xA0u);  // 002204B4 mov eax, [esi+0xA0]
    W32(c.esi + c.eax * 8 + 0x38u, 0x3u);  // 002204BA mov dword ptr [esi+eax*8+0x38], 0x03
    c.ecx = R32(c.esi + 0xA0u);  // 002204C2 mov ecx, [esi+0xA0]
    W32(c.esi + c.ecx * 8 + 0x3Cu, 0x0u);  // 002204C8 mov dword ptr [esi+ecx*8+0x3C], 0x00
    c.ecx = R32(c.esi + 0xA0u);  // 002204D0 mov ecx, [esi+0xA0]
    c.ecx = c.ecx + 1u;  // 002204D6 inc ecx
    c.eax = c.esi;  // 002204D7 mov eax, esi
    W32(c.esi + 0xA0u, c.ecx);  // 002204D9 mov [esi+0xA0], ecx
    CallAt(c, 0x001FD860, 0x002204E4);  // 002204DF call 0x001FD860
    W32(c.esi + 0xBCu, R32(c.esi + 0xBCu) - 1u);  // 002204E4 dec [esi+0xBC]
    c.esi = Pop(c);  // 002204EA pop esi
    c.eax = 0x1u;  // 002204EB mov eax, 0x01
    c.ebx = Pop(c);  // 002204F0 pop ebx
    return Ret(c);  // 002204F1 ret
}

// Actor_Grenade_Start (002207A0): (ECX actor; state Start): grenade reaction time and distance reaction.
void Actor_Grenade_Start(X86Context& c) {
    c.eax = R32(c.ecx + 0x1310u);  // 002207A0 mov eax, [ecx+0x1310]
    if (c.eax == 0) {  // 002207A8 jnz 0x002207B0
        c.eax = 0x1u;  // 002207AA mov eax, 0x01
        return Ret(c);  // 002207AF ret
    }
    c.eax = R32(0x8D5A70u);  // 002207B0 mov eax, [0x008D5A70]
    c.edx = R32(0x98540Cu);  // 002207B5 mov edx, [0x0098540C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));  // 002207BB imul eax, eax, 0x343FD
    c.eax = c.eax + 0x269EC3u;  // 002207C1 add eax, 0x269EC3
    W32(0x8D5A70u, c.eax);  // 002207C6 mov [0x008D5A70], eax
    c.eax = c.eax >> 17u;  // 002207CB shr eax, 0x11
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E8u));  // 002207CE imul eax, eax, 0x3E8
    c.eax = uint32_t(int32_t(c.eax) >> 15u);  // 002207D4 sar eax, 0x0F
    Push(c, c.edi);  // 002207D7 push edi
    c.eax = c.eax + c.edx;  // 002207D8 add eax, edx
    c.edi = c.ecx;  // 002207DA mov edi, ecx
    W32(c.ecx + 0x1318u, c.eax);  // 002207DC mov [ecx+0x1318], eax
    CallAt(c, 0x0021F790, 0x002207E7);  // 002207E2 call 0x0021F790
    c.eax = 0u;  // 002207E7 xor eax, eax
    c.edi = Pop(c);  // 002207E9 pop edi
    return Ret(c);  // 002207EA ret
}

// Actor_GrenadeThinkPart (00220C00): the run-on part of a grenade think: take cover (Actor_Grenade_TakeCover) and
// when that gives 1 return, else the animation script and movement updated and 0 (in: EDI)
void Actor_GrenadeThinkPart(X86Context& c) {
    CallAt(c, 0x0021AC70, 0x00220C05);  // 00220C00 call 0x0021AC70
    if (c.eax == 0x1u) {  // 00220C08 jnz 0x00220C1F
        c.edi = Pop(c);  // 00220C0A pop edi
        c.esi = Pop(c);  // 00220C0B pop esi
        c.ebx = Pop(c);  // 00220C0C pop ebx
        return Ret(c);  // 00220C0D ret
    }
    c.esi = c.edi;  // 00220C1F mov esi, edi
    CallAt(c, 0x00205DD0, 0x00220C26);  // 00220C21 call 0x00205DD0
    c.eax = c.edi;  // 00220C26 mov eax, edi
    CallAt(c, 0x0021EA60, 0x00220C2D);  // 00220C28 call 0x0021EA60
    c.edi = Pop(c);  // 00220C2D pop edi
    c.esi = Pop(c);  // 00220C2E pop esi
    c.eax = 0u;  // 00220C2F xor eax, eax
    c.ebx = Pop(c);  // 00220C31 pop ebx
    return Ret(c);  // 00220C32 ret
}

// Path_ConnectPathsForEntity (002C5EF0): the path links an entity blocked connected again (in: EAX, ECX, ESI, EBP)
void Path_ConnectPathsForEntity(X86Context& c) {
    uint32_t ua = 0;
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0x410u)));  // 002C5EF0 mov cx, word ptr [eax+0x410]
    Push(c, c.edi);  // 002C5EF7 push edi
    c.edi = R32(c.eax + 0x2A4u);  // 002C5EF8 mov edi, [eax+0x2A4]
    c.edi = c.edi | 0x4000u;  // 002C5EFE or edi, 0x4000
    ua = (c.ecx & 0xFFFF);
    W32(c.eax + 0x2A4u, c.edi);  // 002C5F07 mov [eax+0x2A4], edi
    if (ua == 0) goto loc_002C5FED;  // 002C5F0D jz 0x002C5FED
    W16(c.eax + 0x410u, uint16_t(0x0u));  // 002C5F13 mov word ptr [eax+0x410], 0x00
    c.edx = R32(c.esi + 0x194u);  // 002C5F1C mov edx, [esi+0x194]
    c.edx = R32(c.edx + 0x10u);  // 002C5F22 mov edx, [edx+0x10]
    c.eax = (c.ecx & 0xFFFF);  // 002C5F25 movzx eax, cx
    c.eax = c.eax << 3u;  // 002C5F28 shl eax, 0x03
    c.edi = uint32_t(R16(c.edx + c.eax * 1 + 0x4u));  // 002C5F2B movzx edi, word ptr [edx+eax*1+0x04]
    W16(c.edx + c.edi * 8 + 0x6u, uint16_t(0x0u));  // 002C5F30 mov word ptr [edx+edi*8+0x06], 0x00
    c.edx = R32(c.esi + 0x194u);  // 002C5F37 mov edx, [esi+0x194]
    c.edx = R32(c.edx + 0x10u);  // 002C5F3D mov edx, [edx+0x10]
    c.edi = uint32_t(R16(c.edx + 0x4u));  // 002C5F40 movzx edi, word ptr [edx+0x04]
    W16(c.edx + c.edi * 8 + 0x6u, uint16_t((c.ecx & 0xFFFF)));  // 002C5F44 mov word ptr [edx+edi*8+0x06], cx
    c.edx = R32(c.esi + 0x194u);  // 002C5F49 mov edx, [esi+0x194]
    c.edx = R32(c.edx + 0x10u);  // 002C5F4F mov edx, [edx+0x10]
    SetLow16(c.edi, uint32_t(R16(c.edx + 0x4u)));  // 002C5F52 mov di, word ptr [edx+0x04]
    Push(c, c.ebp);  // 002C5F56 push ebp
    SetLow16(c.ebp, uint32_t(R16(c.edx + c.eax * 1 + 0x4u)));  // 002C5F57 mov bp, word ptr [edx+eax*1+0x04]
    W16(c.edx + 0x4u, uint16_t((c.ebp & 0xFFFF)));  // 002C5F5C mov word ptr [edx+0x04], bp
    c.edx = R32(c.esi + 0x194u);  // 002C5F60 mov edx, [esi+0x194]
    c.edx = R32(c.edx + 0x10u);  // 002C5F66 mov edx, [edx+0x10]
    W16(c.edx + c.eax * 1 + 0x4u, uint16_t((c.edi & 0xFFFF)));  // 002C5F69 mov word ptr [edx+eax*1+0x04], di
    // 002C5F6E mov edi, edi (filler)
loc_002C5F70:
    c.eax = R32(c.esi + 0x194u);  // 002C5F70 mov eax, [esi+0x194]
    c.edi = (c.ecx & 0xFFFF);  // 002C5F76 movzx edi, cx
    c.ecx = R32(c.eax + 0x10u);  // 002C5F79 mov ecx, [eax+0x10]
    c.edi = c.edi << 3u;  // 002C5F7C shl edi, 0x03
    c.eax = 0u;  // 002C5F7F xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.edi * 1)));  // 002C5F81 mov ax, word ptr [ecx+edi*1]
    c.edx = c.ecx + c.edi * 1;  // 002C5F85 lea edx, [ecx+edi*1]
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 002C5F88 shr ax, 0x09
    c.eax = c.eax - 1u;  // 002C5F8C dec eax
    c.ecx = (c.eax & 0xFFFF);  // 002C5F8D movzx ecx, ax
    c.eax = R32(c.esi + c.ecx * 4 + 0x8u);  // 002C5F90 mov eax, [esi+ecx*4+0x08]
    if (c.eax == 0) goto loc_002C5FD9;  // 002C5F96 jz 0x002C5FD9
    SetLow16(c.eax, uint32_t(R16(c.edx)));  // 002C5F98 mov ax, word ptr [edx]
    if ((c.eax & 0xFFFF) != 0) {  // 002C5F9E jz 0x002C5FA6
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002C5FAA;  // 002C5FA4 jnz 0x002C5FAA
    }
    c.eax = 0u;  // 002C5FA6 xor eax, eax
    goto loc_002C5FD0;  // 002C5FA8 jmp 0x002C5FD0
loc_002C5FAA:
    c.ecx = 0u;  // 002C5FAA xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002C5FAC mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002C5FAF shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002C5FB3 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002C5FB4 movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 002C5FB7 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == 0) {  // 002C5FBD jnz 0x002C5FC3
        c.eax = 0u;  // 002C5FBF xor eax, eax
        goto loc_002C5FD0;  // 002C5FC1 jmp 0x002C5FD0
    }
    c.ebp = R32(c.ecx + 0x10u);  // 002C5FC3 mov ebp, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002C5FC6 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002C5FCB shl eax, 0x07
    c.eax = c.eax + c.ebp;  // 002C5FCE add eax, ebp
loc_002C5FD0:
    c.edx = c.edx + 0x2u;  // 002C5FD0 add edx, 0x02
    Push(c, c.edx);  // 002C5FD3 push edx
    CallAt(c, 0x002C08C0, 0x002C5FD9);  // 002C5FD4 call 0x002C08C0
loc_002C5FD9:
    c.edx = R32(c.esi + 0x194u);  // 002C5FD9 mov edx, [esi+0x194]
    c.eax = R32(c.edx + 0x10u);  // 002C5FDF mov eax, [edx+0x10]
    SetLow16(c.ecx, uint32_t(R16(c.eax + c.edi * 1 + 0x6u)));  // 002C5FE2 mov cx, word ptr [eax+edi*1+0x06]
    if ((c.ecx & 0xFFFF) != 0) goto loc_002C5F70;  // 002C5FEA jnz 0x002C5F70
    c.ebp = Pop(c);  // 002C5FEC pop ebp
loc_002C5FED:
    c.edi = Pop(c);  // 002C5FED pop edi
    return Ret(c);  // 002C5FEE ret
}

// Actor_RevokeOtherNodeClaim (002C6110): when the claim (ecx) has a node (+4) other than edx and no time (+8
// 0x7FFFFFFF), its actor told the claim was revoked (Actor_NodeClaimRevoked) (in: ECX, EDX)
void Actor_RevokeOtherNodeClaim(X86Context& c) {
    c.eax = R32(c.ecx + 0x4u);  // 002C6110 mov eax, [ecx+0x04]
    if (c.eax == 0) goto loc_002C6131;  // 002C6115 jz 0x002C6131
    if (c.eax == c.edx) goto loc_002C6131;  // 002C6119 jz 0x002C6131
    if (R32(c.ecx + 0x8u) != 0x7FFFFFFFu) goto loc_002C6131;  // 002C6122 jnz 0x002C6131
    c.eax = R32(c.eax);  // 002C6124 mov eax, [eax]
    c.eax = R32(c.eax + 0x240u);  // 002C6126 mov eax, [eax+0x240]
    return Jump(c, 0x002027D0);  // 002C612C jmp 0x002027D0
loc_002C6131:
    return Ret(c);  // 002C6131 ret
}

// Path_DisconnectAllEntities (002E9120): the paths through every entity cut
void Path_DisconnectAllEntities(X86Context& c) {
    Push(c, c.esi);  // 002E9120 push esi
    Push(c, c.edi);  // 002E9121 push edi
    c.edi = R32(0x97D36Cu);  // 002E9122 mov edi, [0x0097D36C]
    c.esi = 0x97D370u;  // 002E9128 mov esi, 0x97D370
    c.edi = c.edi * 4 + 0x97D370u;  // 002E912D lea edi, [edi*4+0x97D370]
    if (c.edi == c.esi) goto loc_002E9161;  // 002E9136 jz 0x002E9161
loc_002E9138:
    c.eax = R32(c.esi);  // 002E9138 mov eax, [esi]
    if (c.eax == 0) goto loc_002E915A;  // 002E913C jz 0x002E915A
    c.ecx = R32(c.eax + 0x2A4u);  // 002E913E mov ecx, [eax+0x2A4]
    if ((((c.ecx >> 8) & 0xFF) & 0x10u) == 0) goto loc_002E915A;  // 002E9147 jz 0x002E915A
    if ((((c.ecx >> 8) & 0xFF) & 0x20u) == 0) goto loc_002E915A;  // 002E914C jz 0x002E915A
    Push(c, c.eax);  // 002E914E push eax
    c.eax = R32(0x95F4F4u);  // 002E914F mov eax, [0x0095F4F4]
    Push(c, c.eax);  // 002E9154 push eax
    CallAt(c, 0x002E8EF0, 0x002E915A);  // 002E9155 call 0x002E8EF0
loc_002E915A:
    c.esi = c.esi + 0x4u;  // 002E915A add esi, 0x04
    if (c.esi != c.edi) goto loc_002E9138;  // 002E915F jnz 0x002E9138
loc_002E9161:
    c.edi = Pop(c);  // 002E9161 pop edi
    c.esi = Pop(c);  // 002E9162 pop esi
    return Ret(c);  // 002E9163 ret
}

// PathNode_FindNearestNoPlanes (002EABB0): TODO.
void PathNode_FindNearestNoPlanes(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 002EABB0 mov ecx, [esp+0x0C]
    Push(c, c.eax);  // 002EABB4 push eax
    c.eax = R32(c.esp + 0xCu);  // 002EABB5 mov eax, [esp+0x0C]
    Push(c, 0x0u);  // 002EABB9 push 0x00
    Push(c, 0x0u);  // 002EABBB push 0x00
    Push(c, 0x0u);  // 002EABBD push 0x00
    Push(c, c.ecx);  // 002EABBF push ecx
    c.ecx = R32(c.esp + 0x18u);  // 002EABC0 mov ecx, [esp+0x18]
    Push(c, c.edx);  // 002EABC4 push edx
    CallAt(c, 0x002EA820, 0x002EABCA);  // 002EABC5 call 0x002EA820
    c.esp = c.esp + 0x18u;  // 002EABCA add esp, 0x18
    return Ret(c);  // 002EABCD ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(001FBDA0) { decomp::exact::Path_Copy(ctx); }
DECOMP_FUNC(001FBF10) { decomp::exact::Actor_IsStatePushAllowed(ctx); }
DECOMP_FUNC(001FC520) { decomp::exact::Actor_Negotiation_Start(ctx); }
DECOMP_FUNC(001FD020) { decomp::exact::Vec2_DirectionTo(ctx); }
DECOMP_FUNC(001FD080) { decomp::exact::AI_SetLookAnglesOverTime(ctx); }
DECOMP_FUNC(001FD1B0) { decomp::exact::Actor_WeaponIsClass3(ctx); }
DECOMP_FUNC(001FD1F0) { decomp::exact::Actor_Lmg_Start(ctx); }
DECOMP_FUNC(001FD260) { decomp::exact::Actor_ForgetGrenade(ctx); }
DECOMP_FUNC(001FD2B0) { decomp::exact::Actor_NodeDistanceSquared(ctx); }
DECOMP_FUNC(001FD300) { decomp::exact::Timer_Bump(ctx); }
DECOMP_FUNC(001FD350) { decomp::exact::Entity_HandleObject(ctx); }
DECOMP_FUNC(001FD390) { decomp::exact::Entity_HandleObject_001FD390(ctx); }
DECOMP_FUNC(001FD990) { decomp::exact::Actor_InitDefaults(ctx); }
DECOMP_FUNC(001FDFD0) { decomp::exact::Sentient_GetVelocity(ctx); }
DECOMP_FUNC(001FE070) { decomp::exact::Sentient_ForgetRemoved(ctx); }
DECOMP_FUNC(001FE1A0) { decomp::exact::Actor_IgnoreEnemyFor(ctx); }
DECOMP_FUNC(001FE1F0) { decomp::exact::Actor_FromHandle(ctx); }
DECOMP_FUNC(001FE230) { decomp::exact::Global_AddVelocity(ctx); }
DECOMP_FUNC(001FE3C0) { decomp::exact::Path_GetNegotiationEndNode(ctx); }
DECOMP_FUNC(001FE4F0) { decomp::exact::AI_PointList_Add(ctx); }
DECOMP_FUNC(001FECF0) { decomp::exact::Path_Reset(ctx); }
DECOMP_FUNC(001FF030) { decomp::exact::Actor_GrenadeTargetClear(ctx); }
DECOMP_FUNC(001FF110) { decomp::exact::AI_OffsetInFacingFrame(ctx); }
DECOMP_FUNC(001FF250) { decomp::exact::Actor_NameIndex(ctx); }
DECOMP_FUNC(001FF290) { decomp::exact::Actor_SetMoveThink(ctx); }
DECOMP_FUNC(001FFAC0) { decomp::exact::Actor_MainCharacterPriority(ctx); }
DECOMP_FUNC(001FFD10) { decomp::exact::Actor_SetEntityYaw(ctx); }
DECOMP_FUNC(001FFD50) { decomp::exact::Actor_SetAnglesThroughShort(ctx); }
DECOMP_FUNC(002B0670) { decomp::exact::PathNode_Next(ctx); }
DECOMP_FUNC(002B0760) { decomp::exact::PathNode_First(ctx); }
DECOMP_FUNC(002B07E0) { decomp::exact::PathNode_FindSortedIndex(ctx); }
DECOMP_FUNC(002B0B90) { decomp::exact::PathNode_ResetAllRuntimeState(ctx); }
DECOMP_FUNC(002B9190) { decomp::exact::PathNodeTree_ScanUnclaimedInDepthRange(ctx); }
DECOMP_FUNC(002B96C0) { decomp::exact::PathNode_IsLinkInBadPlace(ctx); }
DECOMP_FUNC(002B99F0) { decomp::exact::PathNode_ParseAllScriptKeys(ctx); }
DECOMP_FUNC(00014480) { decomp::exact::PathNode_HandleIsValid(ctx); }
DECOMP_FUNC(000145D0) { decomp::exact::PathNode_FromHandleInTable(ctx); }
DECOMP_FUNC(00014BD0) { decomp::exact::EntBits_IterNext(ctx); }
DECOMP_FUNC(002000D2) { decomp::exact::Actor_RecordSentientPosition_ReadOwnZ(ctx); }
DECOMP_FUNC(002000DA) { decomp::exact::Actor_RecordSentientPosition_StoreOwnZ(ctx); }
DECOMP_FUNC(002000E0) { decomp::exact::Actor_PopState(ctx); }
DECOMP_FUNC(00200110) { decomp::exact::Actor_SetState(ctx); }
DECOMP_FUNC(00200150) { decomp::exact::Actor_PopBlockingStates(ctx); }
DECOMP_FUNC(002001F0) { decomp::exact::Actor_ApplyStateTransitions(ctx); }
DECOMP_FUNC(00200360) { decomp::exact::Actor_Alloc(ctx); }
DECOMP_FUNC(00200960) { decomp::exact::Sentient_SetClaimedNode(ctx); }
DECOMP_FUNC(002009C0) { decomp::exact::Sentient_ClaimGoalNode(ctx); }
DECOMP_FUNC(00200A00) { decomp::exact::Sentient_SetGoalNode(ctx); }
DECOMP_FUNC(00200AD0) { decomp::exact::Sentient_UpdateNearestNode(ctx); }
DECOMP_FUNC(00200B50) { decomp::exact::Sentient_Remove(ctx); }
DECOMP_FUNC(00200C70) { decomp::exact::Actor_Pain_Start(ctx); }
DECOMP_FUNC(00200CD0) { decomp::exact::Actor_Noncombat_NodeClaimRevoked(ctx); }
DECOMP_FUNC(00200D90) { decomp::exact::Actor_Noncombat_Finish(ctx); }
DECOMP_FUNC(00200DB0) { decomp::exact::Actor_Noncombat_Start(ctx); }
DECOMP_FUNC(00201280) { decomp::exact::Actor_DefaultTouch(ctx); }
DECOMP_FUNC(00201300) { decomp::exact::Actor_Exposed_Finish(ctx); }
DECOMP_FUNC(00201410) { decomp::exact::Actor_RecordSentientPositionThunk1(ctx); }
DECOMP_FUNC(00201420) { decomp::exact::Actor_RecordSentientPositionThunk2(ctx); }
DECOMP_FUNC(002014F0) { decomp::exact::Actor_Cover_Finish(ctx); }
DECOMP_FUNC(00201520) { decomp::exact::Actor_IsOnClaimedNode(ctx); }
DECOMP_FUNC(00201640) { decomp::exact::Actor_CoverNodeScore(ctx); }
DECOMP_FUNC(002019D0) { decomp::exact::Actor_AnimScripted_Start(ctx); }
DECOMP_FUNC(00201A10) { decomp::exact::Actor_AnimMoveRun(ctx); }
DECOMP_FUNC(00201A80) { decomp::exact::Actor_AnimMoveWalk(ctx); }
DECOMP_FUNC(00201AF0) { decomp::exact::Actor_ReleaseLinkedObjects(ctx); }
DECOMP_FUNC(00201B90) { decomp::exact::Actor_UpdateYaw(ctx); }
DECOMP_FUNC(00201CF0) { decomp::exact::Actor_TrimPathAtGoal(ctx); }
DECOMP_FUNC(00201D40) { decomp::exact::Actor_IsAtClaimedNode(ctx); }
DECOMP_FUNC(00201E90) { decomp::exact::Actor_GetGoalRadius(ctx); }
DECOMP_FUNC(00201F60) { decomp::exact::Actor_IsAwayFromNode(ctx); }
DECOMP_FUNC(00202010) { decomp::exact::Actor_AskActorsToMoveAside(ctx); }
DECOMP_FUNC(002025C0) { decomp::exact::Actor_ThinkStateMachine(ctx); }
DECOMP_FUNC(002026F0) { decomp::exact::Actor_ForceState(ctx); }
DECOMP_FUNC(00202770) { decomp::exact::Actor_PushState(ctx); }
DECOMP_FUNC(002027D0) { decomp::exact::Actor_NodeClaimRevoked(ctx); }
DECOMP_FUNC(002028A0) { decomp::exact::AnimRef_Init(ctx); }
DECOMP_FUNC(002029C0) { decomp::exact::Actor_EntNodeClaimRevoked(ctx); }
DECOMP_FUNC(002029D0) { decomp::exact::Sentient_Free(ctx); }
DECOMP_FUNC(00202A30) { decomp::exact::Actor_StateTouch(ctx); }
DECOMP_FUNC(00202A70) { decomp::exact::SP_info_grenade_hint(ctx); }
DECOMP_FUNC(00202B50) { decomp::exact::Actor_Exposed_FinishUnless9(ctx); }
DECOMP_FUNC(00202B60) { decomp::exact::Actor_EventNoticeSentient(ctx); }
DECOMP_FUNC(00202B90) { decomp::exact::Actor_RecordSentientPositionThunk3(ctx); }
DECOMP_FUNC(00202BD0) { decomp::exact::Actor_EventLearnFromActor(ctx); }
DECOMP_FUNC(00202C40) { decomp::exact::Actor_StopAnimScript(ctx); }
DECOMP_FUNC(00202F10) { decomp::exact::Actor_FindNearbyActor(ctx); }
DECOMP_FUNC(00203050) { decomp::exact::Actor_IsAtGoal(ctx); }
DECOMP_FUNC(00203130) { decomp::exact::Actor_ResetSentientInfo(ctx); }
DECOMP_FUNC(00203550) { decomp::exact::Sentient_SetGoalPoint(ctx); }
DECOMP_FUNC(00203610) { decomp::exact::Actor_RegisterSuppression(ctx); }
DECOMP_FUNC(00203780) { decomp::exact::Actor_ShotAt(ctx); }
DECOMP_FUNC(002038B0) { decomp::exact::Actor_IsCoverValidAgainst(ctx); }
DECOMP_FUNC(00203DE0) { decomp::exact::Actor_AnimStationary(ctx); }
DECOMP_FUNC(00204060) { decomp::exact::Actor_GetAnimTree(ctx); }
DECOMP_FUNC(0021C700) { decomp::exact::Actor_Exposed_CheckMoveToGoal(ctx); }
DECOMP_FUNC(0021C9D0) { decomp::exact::Actor_FindNearbyCoverNode(ctx); }
DECOMP_FUNC(0021D250) { decomp::exact::Actor_SeekCoverKeepPath(ctx); }
DECOMP_FUNC(0021D300) { decomp::exact::Actor_Exposed_PickCoverOrReacquire(ctx); }
DECOMP_FUNC(0021D3C0) { decomp::exact::Actor_StartExposedStand(ctx); }
DECOMP_FUNC(0021DA00) { decomp::exact::Actor_EnemyLastKnownCheckPart(ctx); }
DECOMP_FUNC(0021DB00) { decomp::exact::Actor_Grenade_FindCover(ctx); }
DECOMP_FUNC(0021DFC0) { decomp::exact::Actor_FinishSpawnAll(ctx); }
DECOMP_FUNC(0021E7B0) { decomp::exact::Actor_Exposed_Resume(ctx); }
DECOMP_FUNC(0021E7C0) { decomp::exact::Actor_TryStartAimState(ctx); }
DECOMP_FUNC(0021EA30) { decomp::exact::Actor_UpdateAnimBlend(ctx); }
DECOMP_FUNC(0021EA60) { decomp::exact::Actor_UpdateMovement(ctx); }
DECOMP_FUNC(0021EBA0) { decomp::exact::Actor_UpdateAnimScriptThenMovement(ctx); }
DECOMP_FUNC(0021EBB0) { decomp::exact::Actor_Pain_Think(ctx); }
DECOMP_FUNC(0021F010) { decomp::exact::Actor_Negotiation_Think(ctx); }
DECOMP_FUNC(0021F4E0) { decomp::exact::Actor_Grenade_NodeClaimRevoked(ctx); }
DECOMP_FUNC(0021F6D0) { decomp::exact::Actor_Grenade_UpdateReaction(ctx); }
DECOMP_FUNC(0021F9D0) { decomp::exact::Actor_Exposed_ReacquireProximatePath(ctx); }
DECOMP_FUNC(0021FB00) { decomp::exact::Actor_Exposed_ReacquireDirectPath(ctx); }
DECOMP_FUNC(00220050) { decomp::exact::Actor_Death_Think(ctx); }
DECOMP_FUNC(002201A0) { decomp::exact::Actor_CriticalSection_Think(ctx); }
DECOMP_FUNC(002203E0) { decomp::exact::Actor_AnimCustom_Think(ctx); }
DECOMP_FUNC(002207A0) { decomp::exact::Actor_Grenade_Start(ctx); }
DECOMP_FUNC(00220C00) { decomp::exact::Actor_GrenadeThinkPart(ctx); }
DECOMP_FUNC(002C5EF0) { decomp::exact::Path_ConnectPathsForEntity(ctx); }
DECOMP_FUNC(002C6110) { decomp::exact::Actor_RevokeOtherNodeClaim(ctx); }
DECOMP_FUNC(002E9120) { decomp::exact::Path_DisconnectAllEntities(ctx); }
DECOMP_FUNC(002EABB0) { decomp::exact::PathNode_FindNearestNoPlanes(ctx); }
