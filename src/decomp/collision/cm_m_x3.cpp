// collision/cm: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// Func_000B0060 (000B0060): not in the symbol list
void Func_000B0060(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 000B0060 mov eax, [esp+0x0C]
    return Jump(c, 0x000B0064);  // 000B0060 runs on into 000B0064
}

// Func_000B0090 (000B0090): not in the symbol list
void Func_000B0090(X86Context& c) {
    float fa = 0, fb = 0;
    goto loc_000B00B3;  // 000B0090 jmp 0x000B00B3
loc_000B00B3:
    c.eax = R32(c.esp + 0x4u);  // 000B00B3 mov eax, [esp+0x04]
    LoadSS(c, 2, R32(c.eax + c.edx * 4));  // 000B00B7 movss xmm2, dword ptr [eax+edx*4]
    LoadSS(c, 4, R32(0x83EB34u));  // 000B00BC movss xmm4, dword ptr [0x0083EB34]
    LoadSS(c, 5, R32(0x83EB20u));  // 000B00C4 movss xmm5, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 000B00CC push esi
    c.esi = R32(c.esp + 0xCu);  // 000B00CD mov esi, [esp+0x0C]
    LoadSS(c, 1, R32(c.esi + c.edx * 4));  // 000B00D1 movss xmm1, dword ptr [esi+edx*4]
    LoadSS(c, 0, R32(c.esi + c.ecx * 4));  // 000B00D6 movss xmm0, dword ptr [esi+ecx*4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + c.edx * 4));  // 000B00DB mulss xmm0, [eax+edx*4]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + c.ecx * 4));  // 000B00E0 mulss xmm1, [eax+ecx*4]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000B00E5 subss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + c.ecx * 4));  // 000B00E9 movss xmm0, dword ptr [eax+ecx*4]
    Push(c, c.edi);  // 000B00EE push edi
    c.edi = R32(c.esp + 0x18u);  // 000B00EF mov edi, [esp+0x18]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.edi + c.ecx * 4));  // 000B00F3 mulss xmm2, [edi+ecx*4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi + c.edx * 4));  // 000B00F8 mulss xmm0, [edi+edx*4]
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
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi + c.ecx * 4));  // 000B0141 mulss xmm0, [edi+ecx*4]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.edi + c.edx * 4));  // 000B0146 mulss xmm3, [edi+edx*4]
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

// Func_002B2490 (002B2490): not in the symbol list
void Func_002B2490(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x32Cu;  // 002B2490 sub esp, 0x32C
    Push(c, c.ebx);  // 002B2496 push ebx
    Push(c, c.ebp);  // 002B2497 push ebp
    Push(c, c.edi);  // 002B2498 push edi
    c.edi = c.eax;  // 002B2499 mov edi, eax
    c.ebp = R32(c.edi);  // 002B249B mov ebp, [edi]
    c.eax = 0u;  // 002B249D xor eax, eax
    c.ebx = 0u;  // 002B249F xor ebx, ebx
    ua = c.ebp;
    W32(c.esp + 0x2Cu, c.eax);  // 002B24A3 mov [esp+0x2C], eax
    if (int32_t(ua) <= 0) goto loc_002B26CC;  // 002B24A7 jle 0x002B26CC
    c.eax = c.ebp - 0x1u;  // 002B24AD lea eax, [ebp-0x01]
    c.ecx = c.esp + 0x3Cu;  // 002B24B0 lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 002B24B4 push esi
    W32(c.esp + 0x34u, c.eax);  // 002B24B5 mov [esp+0x34], eax
    W32(c.esp + 0x38u, c.ecx);  // 002B24B9 mov [esp+0x38], ecx
    c.esi = c.edi + 0x8u;  // 002B24BD lea esi, [edi+0x08]
loc_002B24C0:
    c.ebx = c.ebx + 1u;  // 002B24C0 inc ebx
    c.eax = c.ebx;  // 002B24C1 mov eax, ebx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002B24C3 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ebp; if (!d) x86_trap(c, 0x2B24C4, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2B24C4, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2B24C4, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002B24C4 idiv ebp
    c.eax = R32(c.esp + 0x34u);  // 002B24C6 mov eax, [esp+0x34]
    LoadSS(c, 3, R32(c.esi - 0x4u));  // 002B24CA movss xmm3, dword ptr [esi-0x04]
    c.ecx = c.edx;  // 002B24CF mov ecx, edx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002B24D1 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ebp; if (!d) x86_trap(c, 0x2B24D2, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2B24D2, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2B24D2, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002B24D2 idiv ebp
    c.eax = c.ecx + c.ecx * 2;  // 002B24D4 lea eax, [ecx+ecx*2]
    LoadSS(c, 0, R32(c.edi + c.eax * 4 + 0x4u));  // 002B24D7 movss xmm0, dword ptr [edi+eax*4+0x04]
    LoadSS(c, 1, R32(c.edi + c.eax * 4 + 0x8u));  // 002B24DD movss xmm1, dword ptr [edi+eax*4+0x08]
    LoadSS(c, 2, R32(c.edi + c.eax * 4 + 0xCu));  // 002B24E3 movss xmm2, dword ptr [edi+eax*4+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x4u);  // 002B24E9 subss xmm2, [esi+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi);  // 002B24EE subss xmm1, [esi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi - 0x4u);  // 002B24F2 subss xmm0, [esi-0x04]
    c.eax = c.edi + c.eax * 4;  // 002B24F7 lea eax, [edi+eax*4]
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 002B24FA movss [esp+0x2C], xmm2
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002B2500 movss [esp+0x28], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002B2506 movss [esp+0x24], xmm0
    c.ecx = c.edx + c.edx * 2;  // 002B250C lea ecx, [edx+edx*2]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.edi + c.ecx * 4 + 0x4u);  // 002B250F subss xmm3, [edi+ecx*4+0x04]
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 002B2515 movss [esp+0x14], xmm3
    LoadSS(c, 3, R32(c.esi));  // 002B251B movss xmm3, dword ptr [esi]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.edi + c.ecx * 4 + 0x8u);  // 002B251F subss xmm3, [edi+ecx*4+0x08]
    c.eax = c.edi + c.ecx * 4;  // 002B2525 lea eax, [edi+ecx*4]
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002B2528 movss [esp+0x18], xmm3
    LoadSS(c, 3, R32(c.esi + 0x4u));  // 002B252E movss xmm3, dword ptr [esi+0x04]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + 0xCu);  // 002B2533 subss xmm3, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 002B2538 movss [esp+0x1C], xmm3
    c.xmm[3] = c.xmm[2];  // 002B253E movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002B2541 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002B2545 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002B2548 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002B254C movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002B254F addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B2553 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002B2557 addss xmm3, xmm1
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 002B255B movss [esp+0x20], xmm3
    x87_push(c, double(F(c.esp + 0x20u)));  // 002B2561 fld [esp+0x20]
    CallAt(c, 0x0033ACF4, 0x002B256A);  // 002B2565 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002B256A fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002B256E fld [esp+0x10]
    FstpF(c, c.esp + 0x20u);  // 002B2572 fstp [esp+0x20]
    x87_push(c, double(F(0x83EAFCu)));  // 002B2576 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002B257C fld [esp+0x20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002B2580 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002B2582 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002B2584 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002B2588 jnp 0x002B25BE
        LoadSS(c, 0, R32(0x83EB20u));  // 002B258A movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x20u);  // 002B2592 divss xmm0, [esp+0x20]
        c.xmm[1] = c.xmm[0];  // 002B2598 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 002B259B mulss xmm1, [esp+0x24]
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002B25A1 movss [esp+0x24], xmm1
        c.xmm[1] = c.xmm[0];  // 002B25A7 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 002B25AA mulss xmm1, [esp+0x28]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 002B25B0 mulss xmm0, [esp+0x2C]
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002B25B6 movss [esp+0x28], xmm1
        goto loc_002B25CD;  // 002B25BC jmp 0x002B25CD
    }
    c.xmm[0] = X86Xmm{};  // 002B25BE xorps xmm0, xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002B25C1 movss [esp+0x28], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002B25C7 movss [esp+0x24], xmm0
loc_002B25CD:
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002B25CD fld [esp+0x1C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002B25D1 movss [esp+0x2C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B25D7 fmul [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002B25DB fld [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B25DF fmul [esp+0x18]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002B25E3 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x14u)));  // 002B25E5 fld [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B25E9 fmul [esp+0x14]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002B25ED faddp st1, st0
    FstpF(c, c.esp + 0x10u);  // 002B25EF fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002B25F3 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002B25FC);  // 002B25F7 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002B25FC fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002B2600 fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002B2604 fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 002B2608 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002B260E fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002B2612 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002B2614 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002B2616 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002B261A jnp 0x002B2650
        LoadSS(c, 0, R32(0x83EB20u));  // 002B261C movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x10u);  // 002B2624 divss xmm0, [esp+0x10]
        c.xmm[1] = c.xmm[0];  // 002B262A movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 002B262D mulss xmm1, [esp+0x14]
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002B2633 movss [esp+0x14], xmm1
        c.xmm[1] = c.xmm[0];  // 002B2639 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x18u));  // 002B263C mulss xmm1, [esp+0x18]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 002B2642 mulss xmm0, [esp+0x1C]
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002B2648 movss [esp+0x18], xmm1
        goto loc_002B265F;  // 002B264E jmp 0x002B265F
    }
    c.xmm[0] = X86Xmm{};  // 002B2650 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002B2653 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002B2659 movss [esp+0x14], xmm0
loc_002B265F:
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002B265F movss [esp+0x1C], xmm0
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002B2665 fld [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B2669 fmul [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002B266D fld [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B2671 fmul [esp+0x28]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002B2675 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x14u)));  // 002B2677 fld [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B267B fmul [esp+0x24]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002B267F faddp st1, st0
    { uint32_t ea = (uint32_t)(0x83ED68u); x87_push(c, kernel::G<double>(ea)); }  // 002B2681 fld [0x0083ED68]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002B2687 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002B2689 fstp st0
    if (da > db) {  // 002B268B jbe 0x002B26B1
        c.eax = R32(c.esp + 0x38u);  // 002B268D mov eax, [esp+0x38]
        c.edx = R32(c.esi - 0x4u);  // 002B2691 mov edx, [esi-0x04]
        c.ecx = R32(c.esi);  // 002B2694 mov ecx, [esi]
        W32(c.eax - 0x4u, c.edx);  // 002B2696 mov [eax-0x04], edx
        c.edx = R32(c.esi + 0x4u);  // 002B2699 mov edx, [esi+0x04]
        W32(c.eax + 0x4u, c.edx);  // 002B269C mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x30u);  // 002B269F mov edx, [esp+0x30]
        c.edx = c.edx + 1u;  // 002B26A3 inc edx
        W32(c.eax, c.ecx);  // 002B26A4 mov [eax], ecx
        c.eax = c.eax + 0xCu;  // 002B26A6 add eax, 0x0C
        W32(c.esp + 0x30u, c.edx);  // 002B26A9 mov [esp+0x30], edx
        W32(c.esp + 0x38u, c.eax);  // 002B26AD mov [esp+0x38], eax
    }
    c.edx = R32(c.esp + 0x34u);  // 002B26B1 mov edx, [esp+0x34]
    c.eax = R32(c.edi);  // 002B26B5 mov eax, [edi]
    c.edx = c.edx + 1u;  // 002B26B7 inc edx
    c.esi = c.esi + 0xCu;  // 002B26B8 add esi, 0x0C
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x34u, c.edx);  // 002B26BD mov [esp+0x34], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_002B24C0;  // 002B26C1 jl 0x002B24C0
    c.eax = R32(c.esp + 0x30u);  // 002B26C7 mov eax, [esp+0x30]
    c.esi = Pop(c);  // 002B26CB pop esi
loc_002B26CC:
    if (c.eax != c.ebp) {  // 002B26CE jz 0x002B26EA
        W32(c.edi, c.eax);  // 002B26D0 mov [edi], eax
        c.eax = c.eax + c.eax * 2;  // 002B26D2 lea eax, [eax+eax*2]
        c.eax = c.eax << 2u;  // 002B26D5 shl eax, 0x02
        Push(c, c.eax);  // 002B26D8 push eax
        c.ecx = c.esp + 0x3Cu;  // 002B26D9 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 002B26DD push ecx
        c.edi = c.edi + 0x4u;  // 002B26DE add edi, 0x04
        Push(c, c.edi);  // 002B26E1 push edi
        CallAt(c, 0x00293AB0, 0x002B26E7);  // 002B26E2 call 0x00293AB0
        c.esp = c.esp + 0xCu;  // 002B26E7 add esp, 0x0C
    }
    c.edi = Pop(c);  // 002B26EA pop edi
    c.ebp = Pop(c);  // 002B26EB pop ebp
    c.ebx = Pop(c);  // 002B26EC pop ebx
    c.esp = c.esp + 0x32Cu;  // 002B26ED add esp, 0x32C
    return Ret(c);  // 002B26F3 ret
}

// Func_002BAF50 (002BAF50): not in the symbol list
void Func_002BAF50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x23Cu;  // 002BAF50 sub esp, 0x23C
    Push(c, c.ebx);  // 002BAF56 push ebx
    c.ebx = R32(c.esp + 0x244u);  // 002BAF57 mov ebx, [esp+0x244]
    Push(c, c.ebp);  // 002BAF5E push ebp
    c.ebp = R32(c.ebx);  // 002BAF5F mov ebp, [ebx]
    c.ecx = 0u;  // 002BAF61 xor ecx, ecx
    Push(c, c.esi);  // 002BAF63 push esi
    c.esi = R32(c.ebp);  // 002BAF64 mov esi, [ebp]
    c.eax = 0u;  // 002BAF67 xor eax, eax
    ua = c.esi; ub = c.ecx;
    Push(c, c.edi);  // 002BAF6B push edi
    W32(c.esp + 0x24u, c.ebp);  // 002BAF6C mov [esp+0x24], ebp
    W32(c.esp + 0x18u, c.ecx);  // 002BAF70 mov [esp+0x18], ecx
    W32(c.esp + 0x14u, c.ecx);  // 002BAF74 mov [esp+0x14], ecx
    W32(c.esp + 0x10u, c.ecx);  // 002BAF78 mov [esp+0x10], ecx
    if (int32_t(ua) <= int32_t(ub)) goto loc_002BB01C;  // 002BAF7C jle 0x002BB01C
    c.edi = c.esi;  // 002BAF82 mov edi, esi
    c.edx = c.ebp + 0x8u;  // 002BAF84 lea edx, [ebp+0x08]
    goto loc_002BAF90;  // 002BAF87 jmp 0x002BAF90
loc_002BAF90:
    c.ecx = R32(c.esp + 0x254u);  // 002BAF90 mov ecx, [esp+0x254]
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 002BAF97 movss xmm0, dword ptr [edx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x8u));  // 002BAF9C mulss xmm0, [ecx+0x08]
    LoadSS(c, 2, R32(c.edx - 0x4u));  // 002BAFA1 movss xmm2, dword ptr [edx-0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx));  // 002BAFA6 mulss xmm2, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002BAFAA addss xmm0, xmm2
    LoadSS(c, 2, R32(c.edx));  // 002BAFAE movss xmm2, dword ptr [edx]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx + 0x4u));  // 002BAFB2 mulss xmm2, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002BAFB7 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x258u);  // 002BAFBB subss xmm0, [esp+0x258]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(0x98BBF8u, c.xmm[0].u[0]);  // 002BAFC7 movss [0x0098BBF8], xmm0
    W32(c.esp + c.eax * 4 + 0x13Cu, c.xmm[0].u[0]);  // 002BAFCF movss [esp+eax*4+0x13C], xmm0
    if (fa > fb) {  // 002BAFD8 jbe 0x002BAFE4
        W32(c.esp + c.eax * 4 + 0x2Cu, 0x0u);  // 002BAFDA mov dword ptr [esp+eax*4+0x2C], 0x00
        goto loc_002BB002;  // 002BAFE2 jmp 0x002BB002
    }
    c.xmm[2] = X86Xmm{};  // 002BAFE4 xorps xmm2, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002BAFE7 subss xmm2, xmm1
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 002BAFEE jbe 0x002BAFFA
        W32(c.esp + c.eax * 4 + 0x2Cu, 0x1u);  // 002BAFF0 mov dword ptr [esp+eax*4+0x2C], 0x01
        goto loc_002BB002;  // 002BAFF8 jmp 0x002BB002
    }
    W32(c.esp + c.eax * 4 + 0x2Cu, 0x2u);  // 002BAFFA mov dword ptr [esp+eax*4+0x2C], 0x02
loc_002BB002:
    c.ecx = R32(c.esp + c.eax * 4 + 0x2Cu);  // 002BB002 mov ecx, [esp+eax*4+0x2C]
    W32(c.esp + c.ecx * 4 + 0x10u, R32(c.esp + c.ecx * 4 + 0x10u) + 1u);  // 002BB006 inc [esp+ecx*4+0x10]
    c.ecx = c.esp + c.ecx * 4 + 0x10u;  // 002BB00A lea ecx, [esp+ecx*4+0x10]
    c.eax = c.eax + 1u;  // 002BB00E inc eax
    c.edx = c.edx + 0xCu;  // 002BB00F add edx, 0x0C
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_002BAF90;  // 002BB014 jl 0x002BAF90
    c.ecx = 0u;  // 002BB01A xor ecx, ecx
loc_002BB01C:
    c.edx = R32(c.esp + 0x2Cu);  // 002BB01C mov edx, [esp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x13Cu));  // 002BB020 movss xmm0, dword ptr [esp+0x13C]
    W32(c.esp + c.eax * 4 + 0x2Cu, c.edx);  // 002BB029 mov [esp+eax*4+0x2C], edx
    W32(c.esp + c.eax * 4 + 0x13Cu, c.xmm[0].u[0]);  // 002BB02D movss [esp+eax*4+0x13C], xmm0
    if (R32(c.esp + 0x10u) == c.ecx) {  // 002BB03A jnz 0x002BB080
        if (c.esi == 0xDEADDEADu) {  // 002BB042 jnz 0x002BB052
            Push(c, 0x833ED0u);  // 002BB044 push 0x833ED0
            Push(c, c.ecx);  // 002BB049 push ecx
            CallAt(c, 0x002938F0, 0x002BB04F);  // 002BB04A call 0x002938F0
            c.esp = c.esp + 0x8u;  // 002BB04F add esp, 0x08
        }
        c.edx = R32(0x927B28u);  // 002BB052 mov edx, [0x00927B28]
        c.edx = c.edx - 1u;  // 002BB058 dec edx
        Push(c, c.ebp);  // 002BB059 push ebp
        W32(c.ebp, 0xDEADDEADu);  // 002BB05A mov dword ptr [ebp], 0xDEADDEAD
        W32(0x927B28u, c.edx);  // 002BB061 mov [0x00927B28], edx
        CallAt(c, 0x000428D0, 0x002BB06C);  // 002BB067 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002BB06C add esp, 0x04
        c.edi = Pop(c);  // 002BB06F pop edi
        c.esi = Pop(c);  // 002BB070 pop esi
        c.ebp = Pop(c);  // 002BB071 pop ebp
        W32(c.ebx, 0x0u);  // 002BB072 mov dword ptr [ebx], 0x00
        c.ebx = Pop(c);  // 002BB078 pop ebx
        c.esp = c.esp + 0x23Cu;  // 002BB079 add esp, 0x23C
        return Ret(c);  // 002BB07F ret
    }
    if (R32(c.esp + 0x14u) == c.ecx) goto loc_002BB2D0;  // 002BB084 jz 0x002BB2D0
    c.eax = R32(0x927B28u);  // 002BB08A mov eax, [0x00927B28]
    c.ecx = R32(0x929B00u);  // 002BB08F mov ecx, [0x00929B00]
    c.eax = c.eax + 1u;  // 002BB095 inc eax
    ua = c.eax; ub = c.ecx;
    c.ebx = c.esi + 0x4u;  // 002BB098 lea ebx, [esi+0x04]
    W32(c.esp + 0x20u, c.ebx);  // 002BB09B mov [esp+0x20], ebx
    W32(0x927B28u, c.eax);  // 002BB09F mov [0x00927B28], eax
    if (int32_t(ua) > int32_t(ub)) {  // 002BB0A4 jle 0x002BB0AB
        W32(0x929B00u, c.eax);  // 002BB0A6 mov [0x00929B00], eax
    }
    c.edi = c.ebx + c.ebx * 2;  // 002BB0AB lea edi, [ebx+ebx*2]
    c.edi = c.edi * 4 + 0x4u;  // 002BB0AE lea edi, [edi*4+0x04]
    Push(c, c.edi);  // 002BB0B5 push edi
    CallAt(c, 0x00042C10, 0x002BB0BB);  // 002BB0B6 call 0x00042C10
    Push(c, c.edi);  // 002BB0BB push edi
    c.esi = c.eax;  // 002BB0BC mov esi, eax
    Push(c, 0x0u);  // 002BB0BE push 0x00
    Push(c, c.esi);  // 002BB0C0 push esi
    CallAt(c, 0x002971A0, 0x002BB0C6);  // 002BB0C1 call 0x002971A0
    c.eax = R32(c.ebp);  // 002BB0C6 mov eax, [ebp]
    c.esp = c.esp + 0x10u;  // 002BB0C9 add esp, 0x10
    c.edi = 0u;  // 002BB0CC xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_002BB26B;  // 002BB0D0 jle 0x002BB26B
    c.ecx = R32(c.esp + 0x254u);  // 002BB0D6 mov ecx, [esp+0x254]
    LoadSS(c, 1, R32(0x83EB20u));  // 002BB0DD movss xmm1, dword ptr [0x0083EB20]
    LoadSS(c, 2, R32(0x83EB34u));  // 002BB0E5 movss xmm2, dword ptr [0x0083EB34]
    c.eax = 0xFFFFFFF8u;  // 002BB0ED mov eax, 0xFFFFFFF8
    c.eax = c.eax - c.ecx;  // 002BB0F2 sub eax, ecx
    c.ebx = c.ebp + 0xCu;  // 002BB0F4 lea ebx, [ebp+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 002BB0F7 mov [esp+0x28], eax
    goto loc_002BB100;  // 002BB0FB jmp 0x002BB100
loc_002BB100:
    c.ecx = R32(c.esp + c.edi * 4 + 0x2Cu);  // 002BB100 mov ecx, [esp+edi*4+0x2C]
    if (c.ecx == 0x2u) {  // 002BB107 jnz 0x002BB131
        c.eax = R32(c.esi);  // 002BB109 mov eax, [esi]
        c.ecx = R32(c.ebx - 0x8u);  // 002BB10B mov ecx, [ebx-0x08]
        c.eax = c.eax + c.eax * 2;  // 002BB10E lea eax, [eax+eax*2]
        W32(c.esi + c.eax * 4 + 0x4u, c.ecx);  // 002BB111 mov [esi+eax*4+0x04], ecx
        c.eax = R32(c.esi);  // 002BB115 mov eax, [esi]
        c.edx = c.eax + c.eax * 2;  // 002BB117 lea edx, [eax+eax*2]
        c.eax = R32(c.ebx - 0x4u);  // 002BB11A mov eax, [ebx-0x04]
        W32(c.esi + c.edx * 4 + 0x8u, c.eax);  // 002BB11D mov [esi+edx*4+0x08], eax
        c.eax = R32(c.esi);  // 002BB121 mov eax, [esi]
        c.edx = R32(c.ebx);  // 002BB123 mov edx, [ebx]
        c.eax = c.eax + 1u;  // 002BB125 inc eax
        c.ecx = c.eax + c.eax * 2;  // 002BB126 lea ecx, [eax+eax*2]
        W32(c.esi + c.ecx * 4, c.edx);  // 002BB129 mov [esi+ecx*4], edx
        goto loc_002BB256;  // 002BB12C jmp 0x002BB256
    }
    if (c.ecx == 0) {  // 002BB133 jnz 0x002BB15A
        c.eax = R32(c.esi);  // 002BB135 mov eax, [esi]
        c.edx = R32(c.ebx - 0x8u);  // 002BB137 mov edx, [ebx-0x08]
        c.eax = c.eax + c.eax * 2;  // 002BB13A lea eax, [eax+eax*2]
        W32(c.esi + c.eax * 4 + 0x4u, c.edx);  // 002BB13D mov [esi+eax*4+0x04], edx
        c.eax = R32(c.esi);  // 002BB141 mov eax, [esi]
        c.edx = R32(c.ebx - 0x4u);  // 002BB143 mov edx, [ebx-0x04]
        c.eax = c.eax + c.eax * 2;  // 002BB146 lea eax, [eax+eax*2]
        W32(c.esi + c.eax * 4 + 0x8u, c.edx);  // 002BB149 mov [esi+eax*4+0x08], edx
        c.eax = R32(c.esi);  // 002BB14D mov eax, [esi]
        c.edx = R32(c.ebx);  // 002BB14F mov edx, [ebx]
        c.eax = c.eax + 1u;  // 002BB151 inc eax
        c.eax = c.eax + c.eax * 2;  // 002BB152 lea eax, [eax+eax*2]
        W32(c.esi + c.eax * 4, c.edx);  // 002BB155 mov [esi+eax*4], edx
        W32(c.esi, R32(c.esi) + 1u);  // 002BB158 inc [esi]
    }
    c.eax = R32(c.esp + c.edi * 4 + 0x30u);  // 002BB15A mov eax, [esp+edi*4+0x30]
    if (c.eax == 0x2u) goto loc_002BB258;  // 002BB161 jz 0x002BB258
    if (c.eax == c.ecx) goto loc_002BB258;  // 002BB169 jz 0x002BB258
    c.eax = c.edi + 0x1u;  // 002BB16F lea eax, [edi+0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002BB172 cdq
    { uint32_t ea = (uint32_t)(c.ebp); int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)kernel::G<uint32_t>(ea); if (!d) x86_trap(c, 0x2BB173, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2BB173, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2BB173, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002BB173 idiv [ebp]
    LoadSS(c, 0, R32(c.esp + c.edi * 4 + 0x13Cu));  // 002BB176 movss xmm0, dword ptr [esp+edi*4+0x13C]
    c.ecx = R32(c.esp + 0x254u);  // 002BB17F mov ecx, [esp+0x254]
    c.xmm[3] = c.xmm[0];  // 002BB186 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + c.edi * 4 + 0x140u);  // 002BB189 subss xmm3, [esp+edi*4+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 002BB192 divss xmm0, xmm3
    W32(0x98BBF8u, c.xmm[0].u[0]);  // 002BB196 movss [0x0098BBF8], xmm0
    W32(c.esp + 0x1Cu, 0x3u);  // 002BB19E mov dword ptr [esp+0x1C], 0x03
    c.eax = c.edx + c.edx * 2;  // 002BB1A6 lea eax, [edx+edx*2]
    c.eax = c.ebp + c.eax * 4 + 0x4u;  // 002BB1A9 lea eax, [ebp+eax*4+0x04]
    c.ebp = c.eax;  // 002BB1AD mov ebp, eax
    c.eax = c.ecx;  // 002BB1AF mov eax, ecx
    c.edx = c.esp + 0x10u;  // 002BB1B1 lea edx, [esp+0x10]
    c.ebp = c.ebp - c.eax;  // 002BB1B5 sub ebp, eax
    c.edx = c.edx - c.eax;  // 002BB1B7 sub edx, eax
    // 002BB1B9 lea esp, [esp] (filler)
loc_002BB1C0:
    LoadSS(c, 3, R32(c.ecx));  // 002BB1C0 movss xmm3, dword ptr [ecx]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[1].f[0]));  // 002BB1C7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002BB1CB jp 0x002BB1D8
        LoadSS(c, 3, R32(c.esp + 0x258u));  // 002BB1CD movss xmm3, dword ptr [esp+0x258]
        goto loc_002BB20C;  // 002BB1D6 jmp 0x002BB20C
    }
    LoadSS(c, 3, R32(c.ecx));  // 002BB1D8 movss xmm3, dword ptr [ecx]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[2].f[0]));  // 002BB1DF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002BB1E3 jp 0x002BB1F3
        c.xmm[3] = X86Xmm{};  // 002BB1E5 xorps xmm3, xmm3
        c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x258u);  // 002BB1E8 subss xmm3, [esp+0x258]
        goto loc_002BB20C;  // 002BB1F1 jmp 0x002BB20C
    }
    c.eax = R32(c.esp + 0x28u);  // 002BB1F3 mov eax, [esp+0x28]
    LoadSS(c, 3, R32(c.ecx + c.ebp * 1));  // 002BB1F7 movss xmm3, dword ptr [ecx+ebp*1]
    c.eax = c.eax + c.ebx;  // 002BB1FC add eax, ebx
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + c.ecx * 1);  // 002BB1FE subss xmm3, [eax+ecx*1]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002BB203 mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.eax + c.ecx * 1));  // 002BB207 addss xmm3, [eax+ecx*1]
loc_002BB20C:
    c.eax = R32(c.esp + 0x1Cu);  // 002BB20C mov eax, [esp+0x1C]
    W32(c.edx + c.ecx * 1, c.xmm[3].u[0]);  // 002BB210 movss [edx+ecx*1], xmm3
    c.ecx = c.ecx + 0x4u;  // 002BB215 add ecx, 0x04
    c.eax = c.eax - 1u;  // 002BB218 dec eax
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 002BB219 mov [esp+0x1C], eax
    if (ua != 0) goto loc_002BB1C0;  // 002BB21D jnz 0x002BB1C0
    c.eax = R32(c.esi);  // 002BB21F mov eax, [esi]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002BB221 movss xmm0, dword ptr [esp+0x10]
    c.ebp = R32(c.esp + 0x24u);  // 002BB227 mov ebp, [esp+0x24]
    c.ecx = c.eax + c.eax * 2;  // 002BB22B lea ecx, [eax+eax*2]
    W32(c.esi + c.ecx * 4 + 0x4u, c.xmm[0].u[0]);  // 002BB22E movss [esi+ecx*4+0x04], xmm0
    c.eax = R32(c.esi);  // 002BB234 mov eax, [esi]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002BB236 movss xmm0, dword ptr [esp+0x14]
    c.edx = c.eax + c.eax * 2;  // 002BB23C lea edx, [eax+eax*2]
    W32(c.esi + c.edx * 4 + 0x8u, c.xmm[0].u[0]);  // 002BB23F movss [esi+edx*4+0x08], xmm0
    c.eax = R32(c.esi);  // 002BB245 mov eax, [esi]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002BB247 movss xmm0, dword ptr [esp+0x18]
    c.eax = c.eax + 1u;  // 002BB24D inc eax
    c.eax = c.eax + c.eax * 2;  // 002BB24E lea eax, [eax+eax*2]
    W32(c.esi + c.eax * 4, c.xmm[0].u[0]);  // 002BB251 movss [esi+eax*4], xmm0
loc_002BB256:
    W32(c.esi, R32(c.esi) + 1u);  // 002BB256 inc [esi]
loc_002BB258:
    c.eax = R32(c.ebp);  // 002BB258 mov eax, [ebp]
    c.edi = c.edi + 1u;  // 002BB25B inc edi
    c.ebx = c.ebx + 0xCu;  // 002BB25C add ebx, 0x0C
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002BB100;  // 002BB261 jl 0x002BB100
    c.ebx = R32(c.esp + 0x20u);  // 002BB267 mov ebx, [esp+0x20]
loc_002BB26B:
    if (int32_t(R32(c.esi)) > int32_t(c.ebx)) {  // 002BB26D jle 0x002BB27E
        Push(c, 0x833E84u);  // 002BB26F push 0x833E84
        Push(c, 0x1u);  // 002BB274 push 0x01
        CallAt(c, 0x002938F0, 0x002BB27B);  // 002BB276 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002BB27B add esp, 0x08
    }
    if (int32_t(R32(c.esi)) > int32_t(0x40u)) {  // 002BB281 jle 0x002BB292
        Push(c, 0x833E60u);  // 002BB283 push 0x833E60
        Push(c, 0x1u);  // 002BB288 push 0x01
        CallAt(c, 0x002938F0, 0x002BB28F);  // 002BB28A call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002BB28F add esp, 0x08
    }
    if (R32(c.ebp) == 0xDEADDEADu) {  // 002BB299 jnz 0x002BB2AA
        Push(c, 0x833ED0u);  // 002BB29B push 0x833ED0
        Push(c, 0x0u);  // 002BB2A0 push 0x00
        CallAt(c, 0x002938F0, 0x002BB2A7);  // 002BB2A2 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002BB2A7 add esp, 0x08
    }
    c.edx = R32(0x927B28u);  // 002BB2AA mov edx, [0x00927B28]
    c.edx = c.edx - 1u;  // 002BB2B0 dec edx
    Push(c, c.ebp);  // 002BB2B1 push ebp
    W32(c.ebp, 0xDEADDEADu);  // 002BB2B2 mov dword ptr [ebp], 0xDEADDEAD
    W32(0x927B28u, c.edx);  // 002BB2B9 mov [0x00927B28], edx
    CallAt(c, 0x000428D0, 0x002BB2C4);  // 002BB2BF call 0x000428D0
    c.ecx = R32(c.esp + 0x254u);  // 002BB2C4 mov ecx, [esp+0x254]
    W32(c.ecx, c.esi);  // 002BB2CB mov [ecx], esi
    c.esp = c.esp + 0x4u;  // 002BB2CD add esp, 0x04
loc_002BB2D0:
    c.edi = Pop(c);  // 002BB2D0 pop edi
    c.esi = Pop(c);  // 002BB2D1 pop esi
    c.ebp = Pop(c);  // 002BB2D2 pop ebp
    c.ebx = Pop(c);  // 002BB2D3 pop ebx
    c.esp = c.esp + 0x23Cu;  // 002BB2D4 add esp, 0x23C
    return Ret(c);  // 002BB2DA ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000B0060) { decomp::exact::Func_000B0060(ctx); }
DECOMP_FUNC(000B0090) { decomp::exact::Func_000B0090(ctx); }
DECOMP_FUNC(002B2490) { decomp::exact::Func_002B2490(ctx); }
DECOMP_FUNC(002BAF50) { decomp::exact::Func_002BAF50(ctx); }
