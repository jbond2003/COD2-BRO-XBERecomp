// cgame/cg_ents: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// CG_SpawnTracer (0027A000)
// a tracer local entity (type 2) for a shot from start (ecx) to end (eax): it starts a random 0..32 ms from now at
// start, minus the time it takes to cover the distance from the end pulled back by cg_tracerLength (0x94ca78) at
// cg_tracerSpeed (0x94a330) units a second, and moves along the shot at that speed; weapons of kind 3 or 4 (def
// +0xa8) get flag 0x20. The argument slot keeps the last distance, as the game leaves it.
void CG_SpawnTracer(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x24u;  // 0027A000 sub esp, 0x24
    Push(c, c.ebx);  // 0027A003 push ebx
    Push(c, c.esi);  // 0027A004 push esi
    Push(c, c.edi);  // 0027A005 push edi
    LoadSS(c, 3, R32(c.ecx));  // 0027A006 movss xmm3, dword ptr [ecx]
    LoadSS(c, 0, R32(c.eax));  // 0027A00A movss xmm0, dword ptr [eax]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 0027A00E movss xmm2, dword ptr [eax+0x08]
    LoadSS(c, 5, R32(c.ecx + 0x8u));  // 0027A013 movss xmm5, dword ptr [ecx+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0027A018 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 4, R32(c.ecx + 0x4u));  // 0027A01D movss xmm4, dword ptr [ecx+0x04]
    c.edx = R32(0x95F4D8u);  // 0027A022 mov edx, [0x0095F4D8]
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 0027A028 movss [esp+0x24], xmm3
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0027A02E movss [esp+0x20], xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 0027A034 subss xmm2, xmm5
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0027A038 movss [esp+0x18], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0027A03E subss xmm0, xmm3
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0027A042 movss [esp+0x1C], xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 0027A048 subss xmm1, xmm4
    c.xmm[3] = c.xmm[2];  // 0027A04C movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0027A04F mulss xmm3, xmm2
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0027A053 movss [esp+0x14], xmm2
    c.xmm[2] = c.xmm[1];  // 0027A059 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0027A05C mulss xmm2, xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0027A060 movss [esp+0x10], xmm1
    c.xmm[1] = c.xmm[0];  // 0027A066 movaps xmm1, xmm0
    c.esi = R32(c.esp + 0x34u);  // 0027A069 mov esi, [esp+0x34]
    c.ebx = R32(c.edx + c.esi * 4);  // 0027A06D mov ebx, [edx+esi*4]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0027A070 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0027A074 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0027A078 addss xmm3, xmm1
    W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 0027A07C movss [esp+0x34], xmm3
    x87_push(c, double(F(c.esp + 0x34u)));  // 0027A082 fld [esp+0x34]
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 0027A086 movss [esp+0x28], xmm4
    W32(c.esp + 0x2Cu, c.xmm[5].u[0]);  // 0027A08C movss [esp+0x2C], xmm5
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0027A092 movss [esp+0x0C], xmm0
    CallAt(c, 0x0033ACF4, 0x0027A09D);  // 0027A098 call 0x0033ACF4
    FstpF(c, c.esp + 0x34u);  // 0027A09D fstp [esp+0x34]
    x87_push(c, double(F(c.esp + 0x34u)));  // 0027A0A1 fld [esp+0x34]
    FstpF(c, c.esp + 0x34u);  // 0027A0A5 fstp [esp+0x34]
    x87_push(c, double(F(0x83EAFCu)));  // 0027A0A9 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x34u)));  // 0027A0AF fld [esp+0x34]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027A0B3 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027A0B5 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0027A0B7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0027A0BB jnp 0x0027A0F5
        LoadSS(c, 0, R32(0x83EB20u));  // 0027A0BD movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x34u);  // 0027A0C5 divss xmm0, [esp+0x34]
        c.xmm[1] = c.xmm[0];  // 0027A0CB movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0xCu));  // 0027A0CE mulss xmm1, [esp+0x0C]
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0027A0D4 movss [esp+0x0C], xmm1
        c.xmm[1] = c.xmm[0];  // 0027A0DA movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x10u));  // 0027A0DD mulss xmm1, [esp+0x10]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0027A0E3 mulss xmm0, [esp+0x14]
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0027A0E9 movss [esp+0x10], xmm1
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0027A0EF movss [esp+0x14], xmm0
    }
    c.xmm[0] = X86Xmm{};  // 0027A0F5 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x94CA78u);  // 0027A0F8 subss xmm0, [0x0094CA78]
    c.xmm[1] = c.xmm[0];  // 0027A100 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0xCu));  // 0027A103 mulss xmm1, [esp+0x0C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x18u));  // 0027A109 addss xmm1, [esp+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x24u);  // 0027A10F subss xmm1, [esp+0x24]
    c.xmm[2] = c.xmm[0];  // 0027A115 movaps xmm2, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0027A118 mulss xmm0, [esp+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 0027A11E addss xmm0, [esp+0x20]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x10u));  // 0027A124 mulss xmm2, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 0027A12A subss xmm0, [esp+0x2C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x1Cu));  // 0027A130 addss xmm2, [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x28u);  // 0027A136 subss xmm2, [esp+0x28]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0027A13C movss [esp+0x20], xmm0
    x87_push(c, double(F(c.esp + 0x20u)));  // 0027A142 fld [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027A146 fmul [esp+0x20]
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0027A14A movss [esp+0x1C], xmm2
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0027A150 fld [esp+0x1C]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0027A154 movss [esp+0x18], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027A15A fmul [esp+0x1C]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0027A15E faddp st1, st0
    x87_push(c, double(F(c.esp + 0x18u)));  // 0027A160 fld [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027A164 fmul [esp+0x18]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0027A168 faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x0027A16F);  // 0027A16A call 0x0033ACF4
    FstpF(c, c.esp + 0x34u);  // 0027A16F fstp [esp+0x34]
    x87_push(c, double(F(c.esp + 0x34u)));  // 0027A173 fld [esp+0x34]
    FstpF(c, c.esp + 0x34u);  // 0027A177 fstp [esp+0x34]
    CallAt(c, 0x002795D0, 0x0027A180);  // 0027A17B call 0x002795D0
    c.esi = c.eax;  // 0027A180 mov esi, eax
    W16(c.esi + 0x8u, uint16_t(0x2u));  // 0027A182 mov word ptr [esi+0x08], 0x02
    CallAt(c, 0x001EFCC0, 0x0027A18D);  // 0027A188 call 0x001EFCC0
    x87_push(c, double(F(c.esp + 0x34u)));  // 0027A18D fld [esp+0x34]
    { uint32_t ea = (uint32_t)(0x83EC74u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027A191 fmul [0x0083EC74]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0027A197 cdq
    c.ecx = 0x21u;  // 0027A198 mov ecx, 0x21
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x27A19D, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x27A19D, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x27A19D, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0027A19D idiv ecx
    { uint32_t ea = (uint32_t)(0x94A330u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027A19F fdiv [0x0094A330]
    c.edi = c.edx;  // 0027A1A5 mov edi, edx
    c.edi = c.edi + R32(0x97253Cu);  // 0027A1A7 add edi, [0x0097253C]
    CallAt(c, 0x001F0BF4, 0x0027A1B2);  // 0027A1AD call 0x001F0BF4
    c.edx = c.edi;  // 0027A1B2 mov edx, edi
    c.edx = c.edx - c.eax;  // 0027A1B4 sub edx, eax
    ua = c.ebx;
    W32(c.esi + 0xCu, c.edx);  // 0027A1B8 mov [esi+0x0C], edx
    if (ua == 0) goto loc_0027A1D3;  // 0027A1BB jz 0x0027A1D3
    c.ebx = R32(c.ebx + 0xA8u);  // 0027A1BD mov ebx, [ebx+0xA8]
    if (c.ebx != 0x3u) {  // 0027A1C6 jz 0x0027A1CD
        if (c.ebx != 0x4u) goto loc_0027A1D3;  // 0027A1CB jnz 0x0027A1D3
    }
    W16(c.esi + 0xAu, uint16_t(0x20u));  // 0027A1CD mov word ptr [esi+0x0A], 0x20
loc_0027A1D3:
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0027A1D3 movss xmm0, dword ptr [esp+0x24]
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 0027A1D9 movss [esi+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0027A1DE movss xmm0, dword ptr [esp+0x28]
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 0027A1E4 movss [esi+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0027A1E9 movss xmm0, dword ptr [esp+0x2C]
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 0027A1EF movss [esi+0x24], xmm0
    W32(c.esi + 0x14u, c.edi);  // 0027A1F4 mov [esi+0x14], edi
    W32(c.esi + 0x10u, 0x2u);  // 0027A1F7 mov dword ptr [esi+0x10], 0x02
    LoadSS(c, 0, R32(0x94A330u));  // 0027A1FE movss xmm0, dword ptr [0x0094A330]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 0027A206 mulss xmm0, [esp+0x0C]
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 0027A20C movss [esi+0x28], xmm0
    LoadSS(c, 0, R32(0x94A330u));  // 0027A211 movss xmm0, dword ptr [0x0094A330]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0027A219 mulss xmm0, [esp+0x10]
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 0027A21F movss [esi+0x2C], xmm0
    LoadSS(c, 0, R32(0x94A330u));  // 0027A224 movss xmm0, dword ptr [0x0094A330]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0027A22C mulss xmm0, [esp+0x14]
    c.edi = Pop(c);  // 0027A232 pop edi
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 0027A233 movss [esi+0x30], xmm0
    c.esi = Pop(c);  // 0027A238 pop esi
    c.ebx = Pop(c);  // 0027A239 pop ebx
    c.esp = c.esp + 0x24u;  // 0027A23A add esp, 0x24
    return Ret(c);  // 0027A23D ret
}

// CG_MaybeSpawnTracer (0027AB40)
// a tracer from start to end, with that chance in 32 (rand() & 31 below chance * 32); CG_SpawnTracer(eax end... as
// the game passes them: eax the second argument, ecx the first; weapon)
void CG_MaybeSpawnTracer(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0027AB40 push ecx
    c.eax = R32(0x95F4D8u);  // 0027AB41 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.esi * 4);  // 0027AB46 mov eax, [eax+esi*4]
    ua = c.eax;
    LoadSS(c, 0, R32(0x94A8E0u));  // 0027AB4B movss xmm0, dword ptr [0x0094A8E0]
    W32(c.esp, c.xmm[0].u[0]);  // 0027AB53 movss [esp], xmm0
    if (ua == 0) goto loc_0027AB77;  // 0027AB58 jz 0x0027AB77
    c.eax = R32(c.eax + 0xA8u);  // 0027AB5A mov eax, [eax+0xA8]
    if (c.eax != 0x3u) {  // 0027AB63 jz 0x0027AB6A
        if (c.eax != 0x4u) goto loc_0027AB77;  // 0027AB68 jnz 0x0027AB77
    }
    LoadSS(c, 0, R32(0x83ED28u));  // 0027AB6A movss xmm0, dword ptr [0x0083ED28]
    W32(c.esp, c.xmm[0].u[0]);  // 0027AB72 movss [esp], xmm0
loc_0027AB77:
    CallAt(c, 0x001EFCC0, 0x0027AB7C);  // 0027AB77 call 0x001EFCC0
    LoadSS(c, 0, R32(c.esp));  // 0027AB7C movss xmm0, dword ptr [esp]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EEACu));  // 0027AB81 mulss xmm0, [0x0083EEAC]
    c.eax = c.eax & 0x1Fu;  // 0027AB89 and eax, 0x1F
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0027AB8C cvtsi2ss xmm1, eax
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0027AB93 jbe 0x0027ABA6
        c.eax = R32(c.esp + 0xCu);  // 0027AB95 mov eax, [esp+0x0C]
        c.ecx = R32(c.esp + 0x8u);  // 0027AB99 mov ecx, [esp+0x08]
        Push(c, c.esi);  // 0027AB9D push esi
        CallAt(c, 0x0027A000, 0x0027ABA3);  // 0027AB9E call 0x0027A000
        c.esp = c.esp + 0x4u;  // 0027ABA3 add esp, 0x04
    }
    c.ecx = Pop(c);  // 0027ABA6 pop ecx
    return Ret(c);  // 0027ABA7 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0027A000) { decomp::exact::CG_SpawnTracer(ctx); }
DECOMP_FUNC(0027AB40) { decomp::exact::CG_MaybeSpawnTracer(ctx); }
