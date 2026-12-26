// collision/cm_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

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

// Func_000B0060 (000B0060): not in the symbol list
void Func_000B0060(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.eax = R32(c.esp + 0xCu);  // 000B0060 mov eax, [esp+0x0C]
    x87_push(c, double(F(c.eax)));  // 000B0064 fld [eax]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000B0066 fabs
    x87_push(c, double(F(c.eax + 0x4u)));  // 000B0068 fld [eax+0x04]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000B006B fabs
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000B006D fst [esp+0x0C]
    { double v = ST(c, 1); x87_push(c, v); }  // 000B0071 fld st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000B0073 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000B0075 fstp st0
    if (da > db) {  // 000B0077 jbe 0x000B0096
        x87_push(c, double(F(c.eax + 0x8u)));  // 000B0079 fld [eax+0x08]
        c.edx = 0x1u;  // 000B007C mov edx, 0x01
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000B0081 fabs
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 000B0083 fxch st1
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000B0085 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000B0087 fstp st0
        if (da > db) {  // 000B0089 jbe 0x000B0092
            c.ecx = 0x2u;  // 000B008B mov ecx, 0x02
            return Jump(c, 0x000B0090);  // 000B008B runs on into 000B0090
        }
        c.ecx = 0u;  // 000B0092 xor ecx, ecx
        goto loc_000B00B3;  // 000B0094 jmp 0x000B00B3
    }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000B0096 fstp st0
    c.edx = 0u;  // 000B0098 xor edx, edx
    x87_push(c, double(F(c.eax + 0x8u)));  // 000B009A fld [eax+0x08]
    c.ecx = 0x2u;  // 000B009D mov ecx, 0x02
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000B00A2 fabs
    x87_push(c, double(F(c.esp + 0xCu)));  // 000B00A4 fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000B00A8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000B00AA fstp st0
    if (da > db) goto loc_000B00B3;  // 000B00AC jnbe 0x000B00B3
    c.ecx = 0x1u;  // 000B00AE mov ecx, 0x01
loc_000B00B3:
    c.eax = R32(c.esp + 0x4u);  // 000B00B3 mov eax, [esp+0x04]
    LoadSS(c, 2, R32(c.eax + c.edx * 4));  // 000B00B7 movss xmm2, dword ptr [eax+edx*4]
    LoadSS(c, 4, R32(0x83EB34u));  // 000B00BC movss xmm4, dword ptr [0x0083EB34]
    LoadSS(c, 5, R32(0x83EB20u));  // 000B00C4 movss xmm5, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 000B00CC push esi
    c.esi = R32(c.esp + 0xCu);  // 000B00CD mov esi, [esp+0x0C]
    LoadSS(c, 1, R32(c.esi + c.edx * 4));  // 000B00D1 movss xmm1, dword ptr [esi+edx*4]
    LoadSS(c, 0, R32(c.esi + c.ecx * 4));  // 000B00D6 movss xmm0, dword ptr [esi+ecx*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + c.edx * 4);  // 000B00DB mulss xmm0, [eax+edx*4]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + c.ecx * 4);  // 000B00E0 mulss xmm1, [eax+ecx*4]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000B00E5 subss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + c.ecx * 4));  // 000B00E9 movss xmm0, dword ptr [eax+ecx*4]
    Push(c, c.edi);  // 000B00EE push edi
    c.edi = R32(c.esp + 0x18u);  // 000B00EF mov edi, [esp+0x18]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.edi + c.ecx * 4);  // 000B00F3 mulss xmm2, [edi+ecx*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edi + c.edx * 4);  // 000B00F8 mulss xmm0, [edi+edx*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000B00FD subss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 000B0101 xorps xmm2, xmm2
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 000B0107 jbe 0x000B010E
        c.xmm[3] = c.xmm[4];  // 000B0109 movaps xmm3, xmm4
        goto loc_000B0119;  // 000B010C jmp 0x000B0119
    }
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.xmm[3] = c.xmm[5];  // 000B0111 movaps xmm3, xmm5
    if (fa > fb) goto loc_000B0119;  // 000B0114 jnbe 0x000B0119
    c.xmm[3] = c.xmm[2];  // 000B0116 movaps xmm3, xmm2
loc_000B0119:
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 000B011C jbe 0x000B0123
        c.xmm[0] = c.xmm[4];  // 000B011E movaps xmm0, xmm4
        goto loc_000B012E;  // 000B0121 jmp 0x000B012E
    }
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0] = c.xmm[5];  // 000B0126 movaps xmm0, xmm5
    if (fa > fb) goto loc_000B012E;  // 000B0129 jnbe 0x000B012E
    c.xmm[0] = c.xmm[2];  // 000B012B movaps xmm0, xmm2
loc_000B012E:
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]));  // 000B0131 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000B017F;  // 000B0135 jp 0x000B017F
    LoadSS(c, 0, R32(c.esi + c.edx * 4));  // 000B0137 movss xmm0, dword ptr [esi+edx*4]
    LoadSS(c, 3, R32(c.esi + c.ecx * 4));  // 000B013C movss xmm3, dword ptr [esi+ecx*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edi + c.ecx * 4);  // 000B0141 mulss xmm0, [edi+ecx*4]
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.edi + c.edx * 4);  // 000B0146 mulss xmm3, [edi+edx*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 000B014B subss xmm0, xmm3
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 000B0152 jbe 0x000B0159
        c.xmm[0] = c.xmm[4];  // 000B0154 movaps xmm0, xmm4
        goto loc_000B0164;  // 000B0157 jmp 0x000B0164
    }
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0] = c.xmm[5];  // 000B015C movaps xmm0, xmm5
    if (fa > fb) goto loc_000B0164;  // 000B015F jnbe 0x000B0164
    c.xmm[0] = c.xmm[2];  // 000B0161 movaps xmm0, xmm2
loc_000B0164:
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 000B0167 jbe 0x000B016E
        c.xmm[2] = c.xmm[4];  // 000B0169 movaps xmm2, xmm4
        goto loc_000B0176;  // 000B016C jmp 0x000B0176
    }
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_000B0176;  // 000B0171 jbe 0x000B0176
    c.xmm[2] = c.xmm[5];  // 000B0173 movaps xmm2, xmm5
loc_000B0176:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 000B0179 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000B0184;  // 000B017D jnp 0x000B0184
loc_000B017F:
    c.edi = Pop(c);  // 000B017F pop edi
    SetLow8(c.eax, 0u);  // 000B0180 xor al, al
    c.esi = Pop(c);  // 000B0182 pop esi
    return Ret(c);  // 000B0183 ret
loc_000B0184:
    c.edi = Pop(c);  // 000B0184 pop edi
    SetLow8(c.eax, 0x1u);  // 000B0185 mov al, 0x01
    c.esi = Pop(c);  // 000B0187 pop esi
    return Ret(c);  // 000B0188 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000B0060) { decomp::exact::Func_000B0060(ctx); }
