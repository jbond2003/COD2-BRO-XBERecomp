// game/bg_pmove: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// PM_UpdateWeaponSpread (002BBA50)
// the weapon's spread (ps +0x4f0, 0..0x0083eb8c): with a def spread rate (+0x65c, scaled in the air by 0x0083eb24,
// crouched (ps +0xc0 0x20) by +0x66c, prone (0x40) by +0x670) recovering at frametime times the rate, unless fully
// aimed (ps +0x88 at 0x0083eb20); grown by the view's turn (pm +0xc against pm +0x38, as short angles, by +0x664 and
// 0x0083eb94 per second) and the larger move axis (by +0x668), twice 0x0083ee78 more in the air
void PM_UpdateWeaponSpread(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.xmm[2] = X86Xmm{};  // 002BBA50 xorps xmm2, xmm2
    c.esp = c.esp - 0x18u;  // 002BBA53 sub esp, 0x18
    Push(c, c.ebx);  // 002BBA56 push ebx
    c.ebx = R32(0x960020u);  // 002BBA57 mov ebx, [0x00960020]
    LoadSS(c, 1, R32(c.ebx + 0x65Cu));  // 002BBA5D movss xmm1, dword ptr [ebx+0x65C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 002BBA68 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.ebp);  // 002BBA6C push ebp
    c.ebp = R32(0x92EFF4u);  // 002BBA6D mov ebp, [0x0092EFF4]
    if (!EvenParity(ua & ub)) goto loc_002BBCBC;  // 002BBA73 jnp 0x002BBCBC
    c.ecx = R32(c.ebp);  // 002BBA79 mov ecx, [ebp]
    c.eax = R32(c.ecx + 0x60u);  // 002BBA7C mov eax, [ecx+0x60]
    ua = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 002BBA81 mov [esp+0x10], ecx
    W32(c.esp + 0x1Cu, c.eax);  // 002BBA85 mov [esp+0x1C], eax
    if (ua != 0) goto loc_002BBA9B;  // 002BBA89 jnz 0x002BBA9B
    if (R32(c.ecx + 0x24u) == 0x1u) goto loc_002BBA9B;  // 002BBA8F jz 0x002BBA9B
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 002BBA91 mulss xmm1, [0x0083EB24]
    goto loc_002BBAC2;  // 002BBA99 jmp 0x002BBAC2
loc_002BBA9B:
    c.eax = R32(c.ecx + 0xC0u);  // 002BBA9B mov eax, [ecx+0xC0]
    if (((c.eax & 0xFF) & 0x40u) != 0) {  // 002BBAA3 jz 0x002BBAAF
        LoadSS(c, 0, R32(c.ebx + 0x670u));  // 002BBAA5 movss xmm0, dword ptr [ebx+0x670]
        goto loc_002BBABB;  // 002BBAAD jmp 0x002BBABB
    }
    if (((c.eax & 0xFF) & 0x20u) == 0) goto loc_002BBAC2;  // 002BBAB1 jz 0x002BBAC2
    LoadSS(c, 0, R32(c.ebx + 0x66Cu));  // 002BBAB3 movss xmm0, dword ptr [ebx+0x66C]
loc_002BBABB:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002BBABB mulss xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002BBABF movaps xmm1, xmm0
loc_002BBAC2:
    LoadSS(c, 0, R32(0x95FFA4u));  // 002BBAC2 movss xmm0, dword ptr [0x0095FFA4]
    c.xmm[3] = c.xmm[0];  // 002BBACA movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002BBACD mulss xmm3, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x88u));  // 002BBAD1 movss xmm1, dword ptr [ecx+0x88]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x83EB20u)));  // 002BBAE0 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 002BBAE4 movss [esp+0x14], xmm3
    if (!EvenParity(ua & ub)) goto loc_002BBCCD;  // 002BBAEA jnp 0x002BBCCD
    LoadSS(c, 1, R32(c.ebx + 0x664u));  // 002BBAF0 movss xmm1, dword ptr [ebx+0x664]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 002BBAFB lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 002BBAFF push esi
    Push(c, c.edi);  // 002BBB00 push edi
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002BBB01 movss [esp+0x10], xmm2
    if (!EvenParity(ua & ub)) goto loc_002BBBE3;  // 002BBB07 jnp 0x002BBBE3
    c.esi = c.ebp + 0xCu;  // 002BBB0D lea esi, [ebp+0x0C]
    c.edi = 0x2u;  // 002BBB10 mov edi, 0x02
loc_002BBB15:
    { uint32_t ea = (uint32_t)(c.esi + 0x2Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002BBB15 fild [esi+0x2C]
    FstpF(c, c.esp + 0x14u);  // 002BBB18 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002BBB1C fld [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EBD4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BBB20 fmul [0x0083EBD4]
    FstpF(c, c.esp + 0x20u);  // 002BBB26 fstp [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esi); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002BBB2A fild [esi]
    FstpF(c, c.esp + 0x14u);  // 002BBB2C fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002BBB30 fld [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EBD4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BBB34 fmul [0x0083EBD4]
    FstpF(c, c.esp + 0x14u);  // 002BBB3A fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002BBB3E fld [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BBB42 fsub [esp+0x20]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 002BBB46 fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x002BBB51);  // 002BBB4C call 0x0033ACDA
    FstpF(c, c.esp + 0x20u);  // 002BBB51 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002BBB55 fld [esp+0x20]
    FstpF(c, c.esp + 0x14u);  // 002BBB59 fstp [esp+0x14]
    x87_push(c, double(F(0x83EB60u)));  // 002BBB5D fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002BBB63 movss xmm0, dword ptr [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002BBB69 fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002BBB6D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002BBB6F fstp st0
    if (da > db) {  // 002BBB71 jbe 0x002BBB81
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 002BBB73 subss xmm0, [0x0083EBCC]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002BBB7B movss [esp+0x14], xmm0
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 002BBB81 movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002BBB8C jbe 0x002BBB9C
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 002BBB8E addss xmm0, [0x0083EBCC]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002BBB96 movss [esp+0x14], xmm0
    }
    x87_push(c, double(F(c.esp + 0x14u)));  // 002BBB9C fld [esp+0x14]
    c.esi = c.esi + 0x4u;  // 002BBBA0 add esi, 0x04
    c.edi = c.edi - 1u;  // 002BBBA3 dec edi
    ua = c.edi;
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002BBBA4 fabs
    FstpF(c, c.esp + 0x20u);  // 002BBBA6 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002BBBAA fld [esp+0x20]
    { uint32_t ea = (uint32_t)(c.ebx + 0x664u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BBBAE fmul [ebx+0x664]
    { uint32_t ea = (uint32_t)(0x83EB94u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BBBB4 fmul [0x0083EB94]
    { uint32_t ea = (uint32_t)(0x95FFA4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BBBBA fdiv [0x0095FFA4]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BBBC0 fadd [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002BBBC4 fstp [esp+0x10]
    if (ua != 0) goto loc_002BBB15;  // 002BBBC8 jnz 0x002BBB15
    LoadSS(c, 0, R32(0x95FFA4u));  // 002BBBCE movss xmm0, dword ptr [0x0095FFA4]
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 002BBBD6 movss xmm3, dword ptr [esp+0x1C]
    c.xmm[2] = X86Xmm{};  // 002BBBDC xorps xmm2, xmm2
    c.ecx = R32(c.esp + 0x18u);  // 002BBBDF mov ecx, [esp+0x18]
loc_002BBBE3:
    LoadSS(c, 1, R32(c.ebx + 0x668u));  // 002BBBE3 movss xmm1, dword ptr [ebx+0x668]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 002BBBEE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BBC84;  // 002BBBF2 jnp 0x002BBC84
    SetLow8(c.ecx, uint32_t(R8(c.ebp + 0x18u)));  // 002BBBF8 mov cl, byte ptr [ebp+0x18]
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebp + 0x19u)))));  // 002BBBFB movsx esi, byte ptr [ebp+0x19]
    c.eax = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 002BBBFF movsx eax, cl
    W32(c.esp + 0x1Cu, c.eax);  // 002BBC02 mov [esp+0x1C], eax
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002BBC06 cdq
    c.edi = c.eax;  // 002BBC07 mov edi, eax
    c.edi = c.edi ^ c.edx;  // 002BBC09 xor edi, edx
    c.edi = c.edi - c.edx;  // 002BBC0B sub edi, edx
    c.eax = c.esi;  // 002BBC0D mov eax, esi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002BBC0F cdq
    c.eax = c.eax ^ c.edx;  // 002BBC10 xor eax, edx
    c.eax = c.eax - c.edx;  // 002BBC12 sub eax, edx
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x20u, c.esi);  // 002BBC16 mov [esp+0x20], esi
    if (int32_t(ua) > int32_t(ub)) {  // 002BBC1A jle 0x002BBC42
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002BBC1C fild [esp+0x20]
        FstpF(c, c.esp + 0x20u);  // 002BBC20 fstp [esp+0x20]
        x87_push(c, double(F(c.esp + 0x20u)));  // 002BBC24 fld [esp+0x20]
        { uint32_t ea = (uint32_t)(0x83EBE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BBC28 fdiv [0x0083EBE8]
        FstpF(c, c.esp + 0x20u);  // 002BBC2E fstp [esp+0x20]
        x87_push(c, double(F(c.esp + 0x20u)));  // 002BBC32 fld [esp+0x20]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002BBC36 fabs
        FstpF(c, c.esp + 0x20u);  // 002BBC38 fstp [esp+0x20]
        x87_push(c, double(F(c.esp + 0x20u)));  // 002BBC3C fld [esp+0x20]
        goto loc_002BBC6A;  // 002BBC40 jmp 0x002BBC6A
    }
    if ((c.ecx & 0xFF) == 0) goto loc_002BBC80;  // 002BBC44 jz 0x002BBC80
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002BBC46 fild [esp+0x1C]
    FstpF(c, c.esp + 0x20u);  // 002BBC4A fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002BBC4E fld [esp+0x20]
    { uint32_t ea = (uint32_t)(0x83EBE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BBC52 fdiv [0x0083EBE8]
    FstpF(c, c.esp + 0x20u);  // 002BBC58 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002BBC5C fld [esp+0x20]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002BBC60 fabs
    FstpF(c, c.esp + 0x20u);  // 002BBC62 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002BBC66 fld [esp+0x20]
loc_002BBC6A:
    FstpF(c, c.esp + 0x20u);  // 002BBC6A fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002BBC6E fld [esp+0x20]
    { uint32_t ea = (uint32_t)(c.ebx + 0x668u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BBC72 fmul [ebx+0x668]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BBC78 fadd [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002BBC7C fstp [esp+0x10]
loc_002BBC80:
    c.ecx = R32(c.esp + 0x18u);  // 002BBC80 mov ecx, [esp+0x18]
loc_002BBC84:
    c.eax = R32(c.esp + 0x24u);  // 002BBC84 mov eax, [esp+0x24]
    ua = c.eax;
    c.edi = Pop(c);  // 002BBC8A pop edi
    c.esi = Pop(c);  // 002BBC8B pop esi
    if (ua != 0) goto loc_002BBCB0;  // 002BBC8C jnz 0x002BBCB0
    if (R32(c.ecx + 0x24u) == 0x1u) goto loc_002BBCB0;  // 002BBC92 jz 0x002BBCB0
    LoadSS(c, 4, R32(0x83EE78u));  // 002BBC94 movss xmm4, dword ptr [0x0083EE78]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 002BBC9C movss xmm1, dword ptr [esp+0x08]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002BBCA2 addss xmm1, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002BBCA6 addss xmm1, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002BBCAA mulss xmm0, xmm1
    goto loc_002BBCD0;  // 002BBCAE jmp 0x002BBCD0
loc_002BBCB0:
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 002BBCB0 movss xmm1, dword ptr [esp+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002BBCB6 mulss xmm0, xmm1
    goto loc_002BBCD0;  // 002BBCBA jmp 0x002BBCD0
loc_002BBCBC:
    LoadSS(c, 1, R32(0x83EB20u));  // 002BBCBC movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002BBCC4 movss [esp+0x14], xmm1
    c.xmm[3] = c.xmm[1];  // 002BBCCA movaps xmm3, xmm1
loc_002BBCCD:
    c.xmm[0] = c.xmm[2];  // 002BBCCD movaps xmm0, xmm2
loc_002BBCD0:
    c.eax = R32(c.ebp);  // 002BBCD0 mov eax, [ebp]
    LoadSS(c, 1, R32(0x83EB8Cu));  // 002BBCD3 movss xmm1, dword ptr [0x0083EB8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002BBCDB subss xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002BBCDF mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x4F0u));  // 002BBCE3 addss xmm0, [eax+0x4F0]
    W32(c.eax + 0x4F0u, c.xmm[0].u[0]);  // 002BBCEB movss [eax+0x4F0], xmm0
    c.eax = R32(c.ebp);  // 002BBCF3 mov eax, [ebp]
    fa = c.xmm[2].f[0]; fb = F(c.eax + 0x4F0u);
    c.ebp = Pop(c);  // 002BBCFD pop ebp
    c.ebx = Pop(c);  // 002BBCFE pop ebx
    if (fa > fb) {  // 002BBCFF jbe 0x002BBD0D
        W32(c.eax + 0x4F0u, c.xmm[2].u[0]);  // 002BBD01 movss [eax+0x4F0], xmm2
        c.esp = c.esp + 0x18u;  // 002BBD09 add esp, 0x18
        return Ret(c);  // 002BBD0C ret
    }
    LoadSS(c, 0, R32(c.eax + 0x4F0u));  // 002BBD0D movss xmm0, dword ptr [eax+0x4F0]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002BBD18 jbe 0x002BBD22
        W32(c.eax + 0x4F0u, c.xmm[1].u[0]);  // 002BBD1A movss [eax+0x4F0], xmm1
    }
    c.esp = c.esp + 0x18u;  // 002BBD22 add esp, 0x18
    return Ret(c);  // 002BBD25 ret
}

// PM_FinishWeaponChange (002BBE40)
// the weapon change's end (state 2): the weapon asked (pm +0xa) when owned, allowed (no 0x10 in ps +0x2c, no
// 0x100000 in ps +0xc0 without 0x400000) and in range, else none; the def set; the same weapon goes back to ready;
// from none a raise (state 1, def +0x60c long, ps +0x4f0 0x0083eb8c, torso 0xa); else the old one kept in ps +0x94
// (not for type 5), a raise with ADS dropped for a type 3, a quick one (def +0x614, legs 0x10) to its alternate
// (+0x718), else event 0x9d and def +0x60c; 1 when done, 0 in another state
void PM_FinishWeaponChange(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x92EFF4u);  // 002BBE40 mov eax, [0x0092EFF4]
    Push(c, c.esi);  // 002BBE45 push esi
    c.esi = R32(c.eax);  // 002BBE46 mov esi, [eax]
    if (R32(c.esi + 0x84u) != 0x2u) goto loc_002BC10E;  // 002BBE4F jnz 0x002BC10E
    ua = uint32_t(R8(c.esi + 0x2Cu)); ub = 0x10u;
    Push(c, c.ebx);  // 002BBE59 push ebx
    Push(c, c.edi);  // 002BBE5A push edi
    c.ebx = 0x1u;  // 002BBE5B mov ebx, 0x01
    if ((ua & ub) != 0) goto loc_002BBE9F;  // 002BBE60 jnz 0x002BBE9F
    c.edx = uint32_t(R8(c.eax + 0xAu));  // 002BBE62 movzx edx, byte ptr [eax+0x0A]
    c.ecx = c.edx;  // 002BBE66 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002BBE68 and ecx, 0x1F
    c.edi = c.ebx;  // 002BBE6B mov edi, ebx
    c.edi = c.edi << (c.ecx & 31);  // 002BBE6D shl edi, cl
    c.ecx = c.edx;  // 002BBE6F mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002BBE71 sar ecx, 0x05
    if ((R32(c.esi + c.ecx * 4 + 0x3F0u) & c.edi) == 0) goto loc_002BBE9F;  // 002BBE7B jz 0x002BBE9F
    c.ecx = R32(c.esi + 0xC0u);  // 002BBE7D mov ecx, [esi+0xC0]
    if ((c.ecx & 0x100000u) != 0) {  // 002BBE89 jz 0x002BBE93
        if ((c.ecx & 0x400000u) == 0) goto loc_002BBE9F;  // 002BBE91 jz 0x002BBE9F
    }
    if (int32_t(c.edx) < 0) goto loc_002BBE9F;  // 002BBE95 jl 0x002BBE9F
    if (int32_t(c.edx) <= int32_t(R32(0x95F4D4u))) goto loc_002BBEA1;  // 002BBE9D jle 0x002BBEA1
loc_002BBE9F:
    c.edx = 0u;  // 002BBE9F xor edx, edx
loc_002BBEA1:
    c.ecx = c.edx;  // 002BBEA1 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002BBEA3 and ecx, 0x1F
    c.edi = c.ebx;  // 002BBEA6 mov edi, ebx
    c.edi = c.edi << (c.ecx & 31);  // 002BBEA8 shl edi, cl
    c.ecx = c.edx;  // 002BBEAA mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002BBEAC sar ecx, 0x05
    if ((R32(c.esi + c.ecx * 4 + 0x3F0u) & c.edi) == 0) {  // 002BBEB6 jnz 0x002BBEBA
        c.edx = 0u;  // 002BBEB8 xor edx, edx
    }
    c.edi = R32(c.esi + 0x80u);  // 002BBEBA mov edi, [esi+0x80]
    ua = c.edi; ub = c.edx;
    c.ecx = (c.edx & 0xFF);  // 002BBEC2 movzx ecx, dl
    W32(c.esi + 0x80u, c.ecx);  // 002BBEC5 mov [esi+0x80], ecx
    c.ecx = R32(c.eax);  // 002BBECB mov ecx, [eax]
    c.ecx = R32(c.ecx + 0x80u);  // 002BBECD mov ecx, [ecx+0x80]
    c.esi = R32(0x95F4D8u);  // 002BBED3 mov esi, [0x0095F4D8]
    c.ecx = R32(c.esi + c.ecx * 4);  // 002BBED9 mov ecx, [esi+ecx*4]
    W32(0x960020u, c.ecx);  // 002BBEDC mov [0x00960020], ecx
    if (ua != ub) goto loc_002BBF46;  // 002BBEE2 jnz 0x002BBF46
    c.ecx = R32(c.eax);  // 002BBEE4 mov ecx, [eax]
    c.edx = 0u;  // 002BBEE6 xor edx, edx
    W32(c.ecx + 0x84u, c.edx);  // 002BBEE8 mov [ecx+0x84], edx
    c.ecx = R32(c.eax);  // 002BBEEE mov ecx, [eax]
    if (int32_t(R32(c.ecx + 0x24u)) >= int32_t(0x4u)) goto loc_002BBF0F;  // 002BBEF4 jnl 0x002BBF0F
    if (uint32_t(R8(c.eax + 0xAu)) == (c.edx & 0xFF)) goto loc_002BBF0F;  // 002BBEF9 jz 0x002BBF0F
    c.eax = R32(0x960020u);  // 002BBEFB mov eax, [0x00960020]
    if (R32(c.eax + 0x94u) != 0x5u) goto loc_002BBF15;  // 002BBF07 jnz 0x002BBF15
    W32(c.ecx + 0x4ECu, c.edx);  // 002BBF09 mov [ecx+0x4EC], edx
loc_002BBF0F:
    c.edi = Pop(c);  // 002BBF0F pop edi
    c.eax = c.ebx;  // 002BBF10 mov eax, ebx
    c.ebx = Pop(c);  // 002BBF12 pop ebx
    c.esi = Pop(c);  // 002BBF13 pop esi
    return Ret(c);  // 002BBF14 ret
loc_002BBF15:
    LoadSS(c, 0, R32(c.ecx + 0x88u));  // 002BBF15 movss xmm0, dword ptr [ecx+0x88]
    if (c.xmm[0].f[0] > F(0x83EC18u)) {  // 002BBF24 jbe 0x002BBF2B
        c.edx = 0x17u;  // 002BBF26 mov edx, 0x17
    }
    c.eax = R32(c.ecx + 0x4ECu);  // 002BBF2B mov eax, [ecx+0x4EC]
    c.eax = ~c.eax;  // 002BBF31 not eax
    c.eax = c.eax & 0x200u;  // 002BBF33 and eax, 0x200
    c.edi = Pop(c);  // 002BBF38 pop edi
    c.eax = c.eax | c.edx;  // 002BBF39 or eax, edx
    W32(c.ecx + 0x4ECu, c.eax);  // 002BBF3B mov [ecx+0x4EC], eax
    c.eax = c.ebx;  // 002BBF41 mov eax, ebx
    c.ebx = Pop(c);  // 002BBF43 pop ebx
    c.esi = Pop(c);  // 002BBF44 pop esi
    return Ret(c);  // 002BBF45 ret
loc_002BBF46:
    if (c.edi != 0) goto loc_002BBFD4;  // 002BBF48 jnz 0x002BBFD4
    c.ecx = R32(c.eax);  // 002BBF4E mov ecx, [eax]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 002BBF50 movss xmm0, dword ptr [0x0083EB8C]
    W32(c.ecx + 0x84u, c.ebx);  // 002BBF58 mov [ecx+0x84], ebx
    c.edx = R32(c.esi + c.edx * 4);  // 002BBF5E mov edx, [esi+edx*4]
    c.ecx = R32(c.eax);  // 002BBF61 mov ecx, [eax]
    c.edx = R32(c.edx + 0x60Cu);  // 002BBF63 mov edx, [edx+0x60C]
    W32(c.ecx + 0x34u, c.edx);  // 002BBF69 mov [ecx+0x34], edx
    c.ecx = R32(c.eax);  // 002BBF6C mov ecx, [eax]
    W32(c.ecx + 0x4F0u, c.xmm[0].u[0]);  // 002BBF6E movss [ecx+0x4F0], xmm0
    c.ecx = R32(c.eax);  // 002BBF76 mov ecx, [eax]
    if (int32_t(R32(c.ecx + 0x24u)) >= int32_t(0x4u)) goto loc_002BBFB7;  // 002BBF7C jnl 0x002BBFB7
    SetLow8(c.edx, uint32_t(R8(c.eax + 0xAu)));  // 002BBF7E mov dl, byte ptr [eax+0x0A]
    if ((c.edx & 0xFF) == 0) goto loc_002BBFB7;  // 002BBF83 jz 0x002BBFB7
    c.edx = R32(0x960020u);  // 002BBF85 mov edx, [0x00960020]
    if (R32(c.edx + 0x94u) == 0x5u) {  // 002BBF92 jnz 0x002BBFA0
        W32(c.ecx + 0x4ECu, 0xAu);  // 002BBF94 mov dword ptr [ecx+0x4EC], 0x0A
        goto loc_002BBFB7;  // 002BBF9E jmp 0x002BBFB7
    }
    c.edx = R32(c.ecx + 0x4ECu);  // 002BBFA0 mov edx, [ecx+0x4EC]
    c.edx = ~c.edx;  // 002BBFA6 not edx
    c.edx = c.edx & 0x200u;  // 002BBFA8 and edx, 0x200
    c.edx = c.edx | 0xAu;  // 002BBFAE or edx, 0x0A
    W32(c.ecx + 0x4ECu, c.edx);  // 002BBFB1 mov [ecx+0x4EC], edx
loc_002BBFB7:
    c.eax = R32(c.eax);  // 002BBFB7 mov eax, [eax]
    if ((uint32_t(R8(c.eax + 0x2Cu)) & (c.ebx & 0xFF)) == 0) goto loc_002BBF0F;  // 002BBFBC jz 0x002BBF0F
    c.ecx = R32(c.eax + 0x2Cu);  // 002BBFC2 mov ecx, [eax+0x2C]
    c.edi = Pop(c);  // 002BBFC5 pop edi
    c.ecx = c.ecx | 0x400u;  // 002BBFC6 or ecx, 0x400
    W32(c.eax + 0x2Cu, c.ecx);  // 002BBFCC mov [eax+0x2C], ecx
    c.eax = c.ebx;  // 002BBFCF mov eax, ebx
    c.ebx = Pop(c);  // 002BBFD1 pop ebx
    c.esi = Pop(c);  // 002BBFD2 pop esi
    return Ret(c);  // 002BBFD3 ret
loc_002BBFD4:
    c.ecx = R32(c.esi + c.edi * 4);  // 002BBFD4 mov ecx, [esi+edi*4]
    if (R32(c.ecx + 0x98u) != 0x5u) {  // 002BBFDE jz 0x002BBFE8
        c.ecx = R32(c.eax);  // 002BBFE0 mov ecx, [eax]
        W32(c.ecx + 0x94u, c.edi);  // 002BBFE2 mov [ecx+0x94], edi
    }
    c.ecx = R32(c.eax);  // 002BBFE8 mov ecx, [eax]
    W32(c.ecx + 0x84u, c.ebx);  // 002BBFEA mov [ecx+0x84], ebx
    c.ecx = R32(c.eax);  // 002BBFF0 mov ecx, [eax]
    if ((uint32_t(R8(c.ecx + 0x2Cu)) & (c.ebx & 0xFF)) != 0) {  // 002BBFF5 jz 0x002BBFFE
        W32(c.ecx + 0x2Cu, R32(c.ecx + 0x2Cu) | 0x400u);  // 002BBFF7 or dword ptr [ecx+0x2C], 0x400
    }
    c.ecx = R32(c.esi + c.edx * 4);  // 002BBFFE mov ecx, [esi+edx*4]
    if (R32(c.ecx + 0x98u) == 0x3u) {  // 002BC008 jnz 0x002BC017
        c.ecx = R32(c.eax);  // 002BC00A mov ecx, [eax]
        c.xmm[0] = X86Xmm{};  // 002BC00C xorps xmm0, xmm0
        W32(c.ecx + 0x88u, c.xmm[0].u[0]);  // 002BC00F movss [ecx+0x88], xmm0
    }
    if (c.edx == 0) goto loc_002BC031;  // 002BC019 jz 0x002BC031
    c.ecx = R32(c.esi + c.edi * 4);  // 002BC01B mov ecx, [esi+edi*4]
    if (c.edx != R32(c.ecx + 0x718u)) goto loc_002BC031;  // 002BC024 jnz 0x002BC031
    c.ecx = R32(c.esi + c.edx * 4);  // 002BC026 mov ecx, [esi+edx*4]
    c.ecx = R32(c.ecx + 0x614u);  // 002BC029 mov ecx, [ecx+0x614]
    goto loc_002BC06A;  // 002BC02F jmp 0x002BC06A
loc_002BC031:
    c.ecx = R32(c.eax);  // 002BC031 mov ecx, [eax]
    c.ebx = R32(c.ecx + 0xC4u);  // 002BC033 mov ebx, [ecx+0xC4]
    c.ebx = c.ebx & 0x3u;  // 002BC039 and ebx, 0x03
    W32(c.ecx + c.ebx * 4 + 0xC8u, 0x9Du);  // 002BC03C mov dword ptr [ecx+ebx*4+0xC8], 0x9D
    c.ebx = R32(c.ecx + 0xC4u);  // 002BC047 mov ebx, [ecx+0xC4]
    c.ebx = c.ebx & 0x3u;  // 002BC04D and ebx, 0x03
    W32(c.ecx + c.ebx * 4 + 0xD8u, 0x0u);  // 002BC050 mov dword ptr [ecx+ebx*4+0xD8], 0x00
    W32(c.ecx + 0xC4u, R32(c.ecx + 0xC4u) + 1u);  // 002BC05B inc [ecx+0xC4]
    c.ecx = R32(c.esi + c.edx * 4);  // 002BC061 mov ecx, [esi+edx*4]
    c.ecx = R32(c.ecx + 0x60Cu);  // 002BC064 mov ecx, [ecx+0x60C]
loc_002BC06A:
    ua = c.edx;
    c.ebx = R32(c.eax);  // 002BC06C mov ebx, [eax]
    W32(c.ebx + 0x34u, c.ecx);  // 002BC06E mov [ebx+0x34], ecx
    if (ua == 0) goto loc_002BC0AC;  // 002BC071 jz 0x002BC0AC
    c.ecx = R32(c.esi + c.edi * 4);  // 002BC073 mov ecx, [esi+edi*4]
    if (c.edx != R32(c.ecx + 0x718u)) goto loc_002BC0AC;  // 002BC07C jnz 0x002BC0AC
    c.eax = R32(c.eax);  // 002BC07E mov eax, [eax]
    LoadSS(c, 0, R32(0x83EBE8u));  // 002BC080 movss xmm0, dword ptr [0x0083EBE8]
    if (c.xmm[0].f[0] > F(c.eax + 0x4F0u)) {  // 002BC08F jbe 0x002BC099
        W32(c.eax + 0x4F0u, c.xmm[0].u[0]);  // 002BC091 movss [eax+0x4F0], xmm0
    }
    c.ecx = 0x10u;  // 002BC099 mov ecx, 0x10
    CallAt(c, 0x002AC7E0, 0x002BC0A3);  // 002BC09E call 0x002AC7E0
    c.edi = Pop(c);  // 002BC0A3 pop edi
    c.ebx = Pop(c);  // 002BC0A4 pop ebx
    c.eax = 0x1u;  // 002BC0A5 mov eax, 0x01
    c.esi = Pop(c);  // 002BC0AA pop esi
    return Ret(c);  // 002BC0AB ret
loc_002BC0AC:
    c.edx = R32(c.eax);  // 002BC0AC mov edx, [eax]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 002BC0AE movss xmm0, dword ptr [0x0083EB8C]
    W32(c.edx + 0x4F0u, c.xmm[0].u[0]);  // 002BC0B6 movss [edx+0x4F0], xmm0
    c.ecx = R32(c.eax);  // 002BC0BE mov ecx, [eax]
    if (int32_t(R32(c.ecx + 0x24u)) >= int32_t(0x4u)) goto loc_002BC105;  // 002BC0C4 jnl 0x002BC105
    SetLow8(c.edx, uint32_t(R8(c.eax + 0xAu)));  // 002BC0C6 mov dl, byte ptr [eax+0x0A]
    if ((c.edx & 0xFF) == 0) goto loc_002BC105;  // 002BC0CB jz 0x002BC105
    c.eax = R32(0x960020u);  // 002BC0CD mov eax, [0x00960020]
    if (R32(c.eax + 0x94u) == 0x5u) {  // 002BC0D9 jnz 0x002BC0EE
        c.edi = Pop(c);  // 002BC0DB pop edi
        c.ebx = Pop(c);  // 002BC0DC pop ebx
        W32(c.ecx + 0x4ECu, 0xAu);  // 002BC0DD mov dword ptr [ecx+0x4EC], 0x0A
        c.eax = 0x1u;  // 002BC0E7 mov eax, 0x01
        c.esi = Pop(c);  // 002BC0EC pop esi
        return Ret(c);  // 002BC0ED ret
    }
    c.edx = R32(c.ecx + 0x4ECu);  // 002BC0EE mov edx, [ecx+0x4EC]
    c.edx = ~c.edx;  // 002BC0F4 not edx
    c.edx = c.edx & 0x200u;  // 002BC0F6 and edx, 0x200
    c.edx = c.edx | 0xAu;  // 002BC0FC or edx, 0x0A
    W32(c.ecx + 0x4ECu, c.edx);  // 002BC0FF mov [ecx+0x4EC], edx
loc_002BC105:
    c.edi = Pop(c);  // 002BC105 pop edi
    c.ebx = Pop(c);  // 002BC106 pop ebx
    c.eax = 0x1u;  // 002BC107 mov eax, 0x01
    c.esi = Pop(c);  // 002BC10C pop esi
    return Ret(c);  // 002BC10D ret
loc_002BC10E:
    c.eax = 0u;  // 002BC10E xor eax, eax
    c.esi = Pop(c);  // 002BC110 pop esi
    return Ret(c);  // 002BC111 ret
}

// PM_BeginWeaponChange (002BC120)
// a weapon change from the current weapon to another (in range, owned unless none), not while already dropping,
// nor from an aimed (flag 0x20, or ps +0x88 above 0x0083ed50) class 3 weapon: delay cleared, state 2 (dropping),
// rechamber count cleared, move flag 0x400 when prone; from a held weapon still owned and not rechambering: to its
// alternate (def +0x718) event 0x9f, legs 0xf, the alternate's time +0x610 and its slot taken over; else, unless
// an empty weapon of def +0x6ec, event 0x9e and legs 9, and the drop time +0x608
void PM_BeginWeaponChange(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002BC120 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002BC121 mov ebp, [esp+0x0C]
    c.edx = 0u;  // 002BC125 xor edx, edx
    if (int32_t(c.ebp) < int32_t(c.edx)) goto loc_002BC2D0;  // 002BC129 jl 0x002BC2D0
    if (int32_t(c.ebp) > int32_t(R32(0x95F4D4u))) goto loc_002BC2D0;  // 002BC135 jnle 0x002BC2D0
    ua = c.ebp; ub = c.edx;
    Push(c, c.ebx);  // 002BC13D push ebx
    Push(c, c.esi);  // 002BC13E push esi
    c.esi = R32(0x92EFF4u);  // 002BC13F mov esi, [0x0092EFF4]
    Push(c, c.edi);  // 002BC145 push edi
    if (ua != ub) {  // 002BC146 jz 0x002BC168
        c.edi = R32(c.esi);  // 002BC148 mov edi, [esi]
        c.ecx = c.ebp;  // 002BC14A mov ecx, ebp
        c.ecx = c.ecx & 0x1Fu;  // 002BC14C and ecx, 0x1F
        c.eax = 0x1u;  // 002BC14F mov eax, 0x01
        c.eax = c.eax << (c.ecx & 31);  // 002BC154 shl eax, cl
        c.ecx = c.ebp;  // 002BC156 mov ecx, ebp
        c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002BC158 sar ecx, 0x05
        if ((R32(c.edi + c.ecx * 4 + 0x3F0u) & c.eax) == 0) goto loc_002BC2CD;  // 002BC162 jz 0x002BC2CD
    }
    c.eax = R32(c.esi);  // 002BC168 mov eax, [esi]
    if (R32(c.eax + 0x84u) == 0x2u) goto loc_002BC2CD;  // 002BC171 jz 0x002BC2CD
    c.ecx = R32(0x960020u);  // 002BC177 mov ecx, [0x00960020]
    if (R32(c.ecx + 0x98u) == 0x3u) {  // 002BC184 jnz 0x002BC1A5
        if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x20u) != 0) goto loc_002BC2CD;  // 002BC18A jnz 0x002BC2CD
        LoadSS(c, 0, R32(c.eax + 0x88u));  // 002BC190 movss xmm0, dword ptr [eax+0x88]
        if (c.xmm[0].f[0] > F(0x83ED50u)) goto loc_002BC2CD;  // 002BC19F jnbe 0x002BC2CD
    }
    c.ebx = R32(c.esp + 0x14u);  // 002BC1A5 mov ebx, [esp+0x14]
    ua = c.ebx; ub = c.edx;
    W32(c.eax + 0x38u, c.edx);  // 002BC1AB mov [eax+0x38], edx
    if (ua == ub) goto loc_002BC2E4;  // 002BC1AE jz 0x002BC2E4
    c.edi = R32(c.esi);  // 002BC1B4 mov edi, [esi]
    c.edx = c.edi + 0x3F0u;  // 002BC1B6 lea edx, [edi+0x3F0]
    Push(c, c.edx);  // 002BC1BC push edx
    c.edx = c.ebx;  // 002BC1BD mov edx, ebx
    CallAt(c, 0x002A9890, 0x002BC1C4);  // 002BC1BF call 0x002A9890
    c.esp = c.esp + 0x4u;  // 002BC1C4 add esp, 0x04
    if (c.eax == 0) goto loc_002BC2E2;  // 002BC1C9 jz 0x002BC2E2
    c.eax = R32(c.edi + 0x3Cu);  // 002BC1CF mov eax, [edi+0x3C]
    if (int32_t(c.eax) > 0) goto loc_002BC2E2;  // 002BC1D4 jnle 0x002BC2E2
    ua = c.ebp;
    c.eax = R32(0x95F4D8u);  // 002BC1DC mov eax, [0x0095F4D8]
    c.ebx = R32(c.eax + c.ebx * 4);  // 002BC1E1 mov ebx, [eax+ebx*4]
    if (ua == 0) goto loc_002BC1F5;  // 002BC1E4 jz 0x002BC1F5
    if (c.ebp != R32(c.ebx + 0x718u)) goto loc_002BC1F5;  // 002BC1EC jnz 0x002BC1F5
    c.ebp = 0x1u;  // 002BC1EE mov ebp, 0x01
    goto loc_002BC1F7;  // 002BC1F3 jmp 0x002BC1F7
loc_002BC1F5:
    c.ebp = 0u;  // 002BC1F5 xor ebp, ebp
loc_002BC1F7:
    c.edx = R32(c.ebx + 0x6ECu);  // 002BC1F7 mov edx, [ebx+0x6EC]
    c.ecx = 0u;  // 002BC1FD xor ecx, ecx
    ua = c.edx; ub = c.ecx;
    c.eax = 0x1u;  // 002BC201 mov eax, 0x01
    if (ua == ub) goto loc_002BC219;  // 002BC206 jz 0x002BC219
    c.edx = R32(c.ebx + 0x5A0u);  // 002BC208 mov edx, [ebx+0x5A0]
    if (R32(c.edi + c.edx * 4 + 0x280u) != c.ecx) goto loc_002BC219;  // 002BC215 jnz 0x002BC219
    c.eax = 0u;  // 002BC217 xor eax, eax
loc_002BC219:
    ua = c.ebp; ub = c.ecx;
    W32(c.edi + 0x3Cu, c.ecx);  // 002BC21B mov [edi+0x3C], ecx
    if (ua != ub) {  // 002BC21E jz 0x002BC253
        c.eax = R32(c.esi);  // 002BC220 mov eax, [esi]
        c.edx = R32(c.eax + 0xC4u);  // 002BC222 mov edx, [eax+0xC4]
        c.edx = c.edx & 0x3u;  // 002BC228 and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xC8u, 0x9Fu);  // 002BC22B mov dword ptr [eax+edx*4+0xC8], 0x9F
        c.edx = R32(c.eax + 0xC4u);  // 002BC236 mov edx, [eax+0xC4]
        c.edx = c.edx & 0x3u;  // 002BC23C and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xD8u, c.ecx);  // 002BC23F mov [eax+edx*4+0xD8], ecx
        W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002BC246 inc [eax+0xC4]
        c.ecx = 0xFu;  // 002BC24C mov ecx, 0x0F
        goto loc_002BC288;  // 002BC251 jmp 0x002BC288
    }
    if (c.eax == c.ecx) goto loc_002BC28D;  // 002BC255 jz 0x002BC28D
    c.eax = R32(c.esi);  // 002BC257 mov eax, [esi]
    c.edx = R32(c.eax + 0xC4u);  // 002BC259 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002BC25F and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xC8u, 0x9Eu);  // 002BC262 mov dword ptr [eax+edx*4+0xC8], 0x9E
    c.edx = R32(c.eax + 0xC4u);  // 002BC26D mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002BC273 and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, c.ecx);  // 002BC276 mov [eax+edx*4+0xD8], ecx
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002BC27D inc [eax+0xC4]
    c.ecx = 0x9u;  // 002BC283 mov ecx, 0x09
loc_002BC288:
    CallAt(c, 0x002AC7E0, 0x002BC28D);  // 002BC288 call 0x002AC7E0
loc_002BC28D:
    c.eax = R32(c.esi);  // 002BC28D mov eax, [esi]
    W32(c.eax + 0x84u, 0x2u);  // 002BC28F mov dword ptr [eax+0x84], 0x02
    CallAt(c, 0x002AD580, 0x002BC29E);  // 002BC299 call 0x002AD580
    if (c.ebp == 0) goto loc_002BC2D2;  // 002BC2A0 jz 0x002BC2D2
    c.ecx = R32(c.esi);  // 002BC2A2 mov ecx, [esi]
    c.edx = R32(c.ebx + 0x610u);  // 002BC2A4 mov edx, [ebx+0x610]
    W32(c.ecx + 0x34u, c.edx);  // 002BC2AA mov [ecx+0x34], edx
    c.edx = R32(c.esp + 0x14u);  // 002BC2AD mov edx, [esp+0x14]
    c.edi = R32(c.esi);  // 002BC2B1 mov edi, [esi]
    Push(c, 0x1u);  // 002BC2B3 push 0x01
    Push(c, c.edx);  // 002BC2B5 push edx
    CallAt(c, 0x002B5400, 0x002BC2BB);  // 002BC2B6 call 0x002B5400
    c.esi = c.eax;  // 002BC2BB mov esi, eax
    c.esp = c.esp + 0x8u;  // 002BC2BD add esp, 0x08
    if (c.esi == 0) goto loc_002BC2CD;  // 002BC2C2 jz 0x002BC2CD
    c.eax = R32(c.esp + 0x18u);  // 002BC2C4 mov eax, [esp+0x18]
    CallAt(c, 0x002B54C0, 0x002BC2CD);  // 002BC2C8 call 0x002B54C0
loc_002BC2CD:
    c.edi = Pop(c);  // 002BC2CD pop edi
    c.esi = Pop(c);  // 002BC2CE pop esi
    c.ebx = Pop(c);  // 002BC2CF pop ebx
loc_002BC2D0:
    c.ebp = Pop(c);  // 002BC2D0 pop ebp
    return Ret(c);  // 002BC2D1 ret
loc_002BC2D2:
    c.eax = R32(c.esi);  // 002BC2D2 mov eax, [esi]
    c.ecx = R32(c.ebx + 0x608u);  // 002BC2D4 mov ecx, [ebx+0x608]
    c.edi = Pop(c);  // 002BC2DA pop edi
    c.esi = Pop(c);  // 002BC2DB pop esi
    c.ebx = Pop(c);  // 002BC2DC pop ebx
    W32(c.eax + 0x34u, c.ecx);  // 002BC2DD mov [eax+0x34], ecx
    c.ebp = Pop(c);  // 002BC2E0 pop ebp
    return Ret(c);  // 002BC2E1 ret
loc_002BC2E2:
    c.edx = 0u;  // 002BC2E2 xor edx, edx
loc_002BC2E4:
    c.eax = R32(c.esi);  // 002BC2E4 mov eax, [esi]
    W32(c.eax + 0x34u, c.edx);  // 002BC2E6 mov [eax+0x34], edx
    c.ecx = R32(c.esi);  // 002BC2E9 mov ecx, [esi]
    c.edi = Pop(c);  // 002BC2EB pop edi
    W32(c.ecx + 0x84u, 0x2u);  // 002BC2EC mov dword ptr [ecx+0x84], 0x02
    c.eax = R32(c.esi);  // 002BC2F6 mov eax, [esi]
    c.esi = Pop(c);  // 002BC2F8 pop esi
    c.ebx = Pop(c);  // 002BC2F9 pop ebx
    W32(c.eax + 0x3Cu, c.edx);  // 002BC2FA mov [eax+0x3C], edx
    c.ebp = Pop(c);  // 002BC2FD pop ebp
    return Jump(c, 0x002AD580);  // 002BC2FE jmp 0x002AD580
}

// PM_UpdateFlagEvents (002BC8E0)
// the events of the flag at pm +0x121 against 0x0096001c: event 0x92 when the flag is set and 0x0096001c is 0, event
// 0x93 when the flag is clear and 0x0096001c is not
void PM_UpdateFlagEvents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x96001Cu);  // 002BC8E0 mov eax, [0x0096001C]
    c.ecx = R32(0x92EFF4u);  // 002BC8E5 mov ecx, [0x0092EFF4]
    c.edx = 0u;  // 002BC8EB xor edx, edx
    if (c.eax == c.edx) {  // 002BC8EF jnz 0x002BC92F
        if (uint32_t(R8(c.ecx + 0x121u)) == (c.edx & 0xFF)) goto loc_002BC963;  // 002BC8F7 jz 0x002BC963
        c.eax = R32(c.ecx);  // 002BC8F9 mov eax, [ecx]
        Push(c, c.esi);  // 002BC8FB push esi
        c.esi = R32(c.eax + 0xC4u);  // 002BC8FC mov esi, [eax+0xC4]
        c.esi = c.esi & 0x3u;  // 002BC902 and esi, 0x03
        W32(c.eax + c.esi * 4 + 0xC8u, 0x92u);  // 002BC905 mov dword ptr [eax+esi*4+0xC8], 0x92
        c.esi = R32(c.eax + 0xC4u);  // 002BC910 mov esi, [eax+0xC4]
        c.esi = c.esi & 0x3u;  // 002BC916 and esi, 0x03
        W32(c.eax + c.esi * 4 + 0xD8u, c.edx);  // 002BC919 mov [eax+esi*4+0xD8], edx
        W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002BC920 inc [eax+0xC4]
        ua = R32(0x96001Cu); ub = c.edx;
        c.esi = Pop(c);  // 002BC92C pop esi
        if (ua == ub) goto loc_002BC963;  // 002BC92D jz 0x002BC963
    }
    if (uint32_t(R8(c.ecx + 0x121u)) != (c.edx & 0xFF)) goto loc_002BC963;  // 002BC935 jnz 0x002BC963
    c.eax = R32(c.ecx);  // 002BC937 mov eax, [ecx]
    c.ecx = R32(c.eax + 0xC4u);  // 002BC939 mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002BC93F and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, 0x93u);  // 002BC942 mov dword ptr [eax+ecx*4+0xC8], 0x93
    c.ecx = R32(c.eax + 0xC4u);  // 002BC94D mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002BC953 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xD8u, c.edx);  // 002BC956 mov [eax+ecx*4+0xD8], edx
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002BC95D inc [eax+0xC4]
loc_002BC963:
    return Ret(c);  // 002BC963 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002BBA50) { decomp::exact::PM_UpdateWeaponSpread(ctx); }
DECOMP_FUNC(002BBE40) { decomp::exact::PM_FinishWeaponChange(ctx); }
DECOMP_FUNC(002BC120) { decomp::exact::PM_BeginWeaponChange(ctx); }
DECOMP_FUNC(002BC8E0) { decomp::exact::PM_UpdateFlagEvents(ctx); }
