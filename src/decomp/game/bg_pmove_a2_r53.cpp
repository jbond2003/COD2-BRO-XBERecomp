// game / bg_pmove, agent 2 round 53: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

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

// PM_LadderMove (002EEA00): the player on a ladder: the up speed from the view's pitch and the stick, the side speed cut down, friction and acceleration, the velocity laid on the ladder's plane, the slide move and the legs' climb events
void PM_LadderMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x28u;  // 002EEA00 sub esp, 0x28
    CallAt(c, 0x002C2C80, 0x002EEA08);  // 002EEA03 call 0x002C2C80
    if (c.eax != 0) {  // 002EEA0A jz 0x002EEA22
        CallAt(c, 0x002ED650, 0x002EEA11);  // 002EEA0C call 0x002ED650
        c.eax = R32(0x92EFF4u);  // 002EEA11 mov eax, [0x0092EFF4]
        c.ecx = R32(c.eax);  // 002EEA16 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 002EEA18 mov edx, [eax+0x04]
        W32(c.ecx + 0x70u, c.edx);  // 002EEA1B mov [ecx+0x70], edx
        c.esp = c.esp + 0x28u;  // 002EEA1E add esp, 0x28
        return Ret(c);  // 002EEA21 ret
    }
    LoadSS(c, 0, R32(0x95FF88u));  // 002EEA22 movss xmm0, dword ptr [0x0095FF88]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC24u));  // 002EEA2A addss xmm0, [0x0083EC24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EAF8u));  // 002EEA32 mulss xmm0, [0x0083EAF8]
    LoadSS(c, 1, R32(0x83EB20u));  // 002EEA3A movss xmm1, dword ptr [0x0083EB20]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002EEA45 movss [esp+0x04], xmm0
    if (!(fa > fb)) {  // 002EEA4B jnbe 0x002EEA5A
        LoadSS(c, 1, R32(0x83EB34u));  // 002EEA4D movss xmm1, dword ptr [0x0083EB34]
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002EEA60;  // 002EEA58 jbe 0x002EEA60
    }
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002EEA5A movss [esp+0x04], xmm1
loc_002EEA60:
    LoadSS(c, 1, R32(0x95FF84u));  // 002EEA60 movss xmm1, dword ptr [0x0095FF84]
    c.xmm[0] = X86Xmm{};  // 002EEA68 xorps xmm0, xmm0
    c.xmm[2] = c.xmm[1];  // 002EEA6B movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002EEA6E mulss xmm2, xmm1
    LoadSS(c, 1, R32(0x95FF80u));  // 002EEA72 movss xmm1, dword ptr [0x0095FF80]
    c.xmm[3] = c.xmm[1];  // 002EEA7A movaps xmm3, xmm1
    W32(0x95FF88u, c.xmm[0].u[0]);  // 002EEA7D movss [0x0095FF88], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 002EEA85 mulss xmm0, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002EEA89 mulss xmm3, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002EEA8D addss xmm2, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002EEA91 addss xmm2, xmm0
    W32(c.esp, c.xmm[2].u[0]);  // 002EEA95 movss [esp], xmm2
    x87_push(c, double(F(c.esp)));  // 002EEA9A fld [esp]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002EEA9D movss [esp+0x0C], xmm0
    CallAt(c, 0x0033ACF4, 0x002EEAA8);  // 002EEAA3 call 0x0033ACF4
    FstpF(c, c.esp + 0x8u);  // 002EEAA8 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002EEAAC fld [esp+0x08]
    FstpF(c, c.esp);  // 002EEAB0 fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 002EEAB3 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 002EEAB9 fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002EEABC fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002EEABE fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002EEAC0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002EEAC4 jnp 0x002EEB0B
        LoadSS(c, 0, R32(0x83EB20u));  // 002EEAC6 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);  // 002EEACE divss xmm0, [esp]
        LoadSS(c, 1, R32(0x95FF80u));  // 002EEAD3 movss xmm1, dword ptr [0x0095FF80]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EEADB mulss xmm1, xmm0
        W32(0x95FF80u, c.xmm[1].u[0]);  // 002EEADF movss [0x0095FF80], xmm1
        LoadSS(c, 1, R32(0x95FF84u));  // 002EEAE7 movss xmm1, dword ptr [0x0095FF84]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EEAEF mulss xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EAFCu));  // 002EEAF3 mulss xmm0, [0x0083EAFC]
        W32(0x95FF84u, c.xmm[1].u[0]);  // 002EEAFB movss [0x0095FF84], xmm1
        W32(0x95FF88u, c.xmm[0].u[0]);  // 002EEB03 movss [0x0095FF88], xmm0
    }
    x87_push(c, double(F(0x95FF90u)));  // 002EEB0B fld [0x0095FF90]
    c.xmm[0] = X86Xmm{};  // 002EEB11 xorps xmm0, xmm0
    { uint32_t ea = (uint32_t)(0x95FF90u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EEB14 fmul [0x0095FF90]
    W32(0x95FF94u, c.xmm[0].u[0]);  // 002EEB1A movss [0x0095FF94], xmm0
    x87_push(c, double(F(0x95FF8Cu)));  // 002EEB22 fld [0x0095FF8C]
    { uint32_t ea = (uint32_t)(0x95FF8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EEB28 fmul [0x0095FF8C]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002EEB2E faddp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EEB30 fadd [esp+0x0C]
    FstpF(c, c.esp);  // 002EEB34 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 002EEB37 fld [esp]
    CallAt(c, 0x0033ACF4, 0x002EEB3F);  // 002EEB3A call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 002EEB3F fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002EEB43 fld [esp+0x0C]
    FstpF(c, c.esp);  // 002EEB47 fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 002EEB4A fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 002EEB50 fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002EEB53 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002EEB55 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002EEB57 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002EEB5B jnp 0x002EEB8C
        LoadSS(c, 7, R32(0x83EB20u));  // 002EEB5D movss xmm7, dword ptr [0x0083EB20]
        c.xmm[7].f[0] = c.xmm[7].f[0] / F(c.esp);  // 002EEB65 divss xmm7, [esp]
        LoadSS(c, 6, R32(0x95FF8Cu));  // 002EEB6A movss xmm6, dword ptr [0x0095FF8C]
        LoadSS(c, 5, R32(0x95FF90u));  // 002EEB72 movss xmm5, dword ptr [0x0095FF90]
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002EEB7A mulss xmm6, xmm7
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[7].f[0]);  // 002EEB7E mulss xmm5, xmm7
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(0x83EAFCu));  // 002EEB82 mulss xmm7, [0x0083EAFC]
        goto loc_002EEB95;  // 002EEB8A jmp 0x002EEB95
    }
    c.xmm[5] = X86Xmm{};  // 002EEB8C xorps xmm5, xmm5
    c.xmm[7] = c.xmm[5];  // 002EEB8F movaps xmm7, xmm5
    c.xmm[6] = c.xmm[5];  // 002EEB92 movaps xmm6, xmm5
loc_002EEB95:
    Push(c, c.esi);  // 002EEB95 push esi
    c.esi = R32(0x92EFF4u);  // 002EEB96 mov esi, [0x0092EFF4]
    c.eax = R32(c.esi);  // 002EEB9C mov eax, [esi]
    LoadSS(c, 2, R32(c.eax + 0x68u));  // 002EEB9E movss xmm2, dword ptr [eax+0x68]
    LoadSS(c, 1, R32(c.eax + 0x6Cu));  // 002EEBA3 movss xmm1, dword ptr [eax+0x6C]
    LoadSS(c, 0, R32(c.eax + 0x64u));  // 002EEBA8 movss xmm0, dword ptr [eax+0x64]
    LoadSS(c, 4, R32(c.eax + 0x6Cu));  // 002EEBAD movss xmm4, dword ptr [eax+0x6C]
    c.eax = c.eax + 0x64u;  // 002EEBB2 add eax, 0x64
    c.xmm[3] = c.xmm[2];  // 002EEBB5 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002EEBB8 mulss xmm3, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 002EEBBC mulss xmm0, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002EEBC0 addss xmm0, xmm3
    LoadSS(c, 3, R32(c.eax + 0x4u));  // 002EEBC4 movss xmm3, dword ptr [eax+0x04]
    c.xmm[2] = c.xmm[1];  // 002EEBC9 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002EEBCC mulss xmm2, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 002EEBD0 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EEBD8 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 002EEBDC movss xmm2, dword ptr [eax+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002EEBE1 divss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax));  // 002EEBE5 movss xmm0, dword ptr [eax]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 002EEBE9 mulss xmm2, xmm7
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002EEBED mulss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EEBF1 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 002EEBF5 movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002EEBFA mulss xmm2, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EEBFE addss xmm0, xmm2
    LoadSS(c, 2, R32(c.eax));  // 002EEC02 movss xmm2, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EEC06 mulss xmm0, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002EEC0A mulss xmm2, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002EEC0E mulss xmm3, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002EEC12 mulss xmm4, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002EEC16 mulss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002EEC1A mulss xmm3, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002EEC1E mulss xmm4, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 002EEC22 subss xmm6, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[3].f[0];  // 002EEC26 subss xmm5, xmm3
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[4].f[0];  // 002EEC2A subss xmm7, xmm4
    c.eax = c.esi + 0x4u;  // 002EEC2E lea eax, [esi+0x04]
    W32(0x95FF8Cu, c.xmm[6].u[0]);  // 002EEC31 movss [0x0095FF8C], xmm6
    W32(0x95FF90u, c.xmm[5].u[0]);  // 002EEC39 movss [0x0095FF90], xmm5
    W32(0x95FF94u, c.xmm[7].u[0]);  // 002EEC41 movss [0x0095FF94], xmm7
    CallAt(c, 0x002B62F0, 0x002EEC4E);  // 002EEC49 call 0x002B62F0
    c.xmm[2] = X86Xmm{};  // 002EEC4E xorps xmm2, xmm2
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x18u)));  // 002EEC51 mov al, byte ptr [esi+0x18]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 002EEC56 movss [esp+0x28], xmm2
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 002EEC5C movss [esp+0x24], xmm2
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 002EEC62 movss [esp+0x20], xmm2
    if (ua != 0) {  // 002EEC68 jz 0x002EEC89
        c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002EEC6A movsx eax, al
        c.xmm[1].f[0] = float(int32_t(c.eax));  // 002EEC6D cvtsi2ss xmm1, eax
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EEC71 mulss xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x8u));  // 002EEC75 mulss xmm1, [esp+0x08]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 002EEC7B mulss xmm1, [0x0083EB24]
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002EEC83 movss [esp+0x28], xmm1
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x19u)));  // 002EEC89 mov al, byte ptr [esi+0x19]
    if ((c.eax & 0xFF) != 0) {  // 002EEC8E jz 0x002EECD5
        c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002EEC90 movsx ecx, al
        c.xmm[1].f[0] = float(int32_t(c.ecx));  // 002EEC93 cvtsi2ss xmm1, ecx
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EEC97 mulss xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ECA0u));  // 002EEC9B mulss xmm1, [0x0083ECA0]
        c.xmm[0] = c.xmm[1];  // 002EECA3 movaps xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002EECA6 mulss xmm0, xmm6
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EECAA addss xmm0, xmm2
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002EECAE movss [esp+0x20], xmm0
        c.xmm[0] = c.xmm[1];  // 002EECB4 movaps xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002EECB7 mulss xmm0, xmm5
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 002EECBB mulss xmm1, xmm7
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 002EECBF addss xmm1, [esp+0x28]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EECC5 addss xmm0, xmm2
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002EECC9 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002EECCF movss [esp+0x28], xmm1
    }
    x87_push(c, double(F(c.esp + 0x20u)));  // 002EECD5 fld [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EECD9 fmul [esp+0x20]
    x87_push(c, double(F(c.esp + 0x24u)));  // 002EECDD fld [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EECE1 fmul [esp+0x24]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002EECE5 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x28u)));  // 002EECE7 fld [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EECEB fmul [esp+0x28]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002EECEF faddp st1, st0
    FstpF(c, c.esp + 0x4u);  // 002EECF1 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002EECF5 fld [esp+0x04]
    CallAt(c, 0x0033ACF4, 0x002EECFE);  // 002EECF9 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002EECFE fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002EED02 fld [esp+0x10]
    c.xmm[3] = X86Xmm{};  // 002EED06 xorps xmm3, xmm3
    FstpF(c, c.esp + 0x4u);  // 002EED09 fstp [esp+0x04]
    x87_push(c, double(F(0x83EAFCu)));  // 002EED0D fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002EED13 fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002EED17 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002EED19 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002EED1B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002EED1F jnp 0x002EED5B
        LoadSS(c, 0, R32(0x83EB20u));  // 002EED21 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x4u);  // 002EED29 divss xmm0, [esp+0x04]
        c.xmm[1] = c.xmm[0];  // 002EED2F movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x20u));  // 002EED32 mulss xmm1, [esp+0x20]
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002EED38 movss [esp+0x14], xmm1
        c.xmm[1] = c.xmm[0];  // 002EED3E movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 002EED41 mulss xmm1, [esp+0x24]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 002EED47 mulss xmm0, [esp+0x28]
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002EED4D movss [esp+0x18], xmm1
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002EED53 movss [esp+0x1C], xmm0
        goto loc_002EED6D;  // 002EED59 jmp 0x002EED6D
    }
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 002EED5B movss [esp+0x1C], xmm3
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002EED61 movss [esp+0x18], xmm3
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 002EED67 movss [esp+0x14], xmm3
loc_002EED6D:
    c.edx = R32(c.esp + 0x4u);  // 002EED6D mov edx, [esp+0x04]
    Push(c, 0x41100000u);  // 002EED71 push 0x41100000
    Push(c, c.edx);  // 002EED76 push edx
    c.ecx = c.esp + 0x1Cu;  // 002EED77 lea ecx, [esp+0x1C]
    CallAt(c, 0x002C2E80, 0x002EED80);  // 002EED7B call 0x002C2E80
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x18u)));  // 002EED80 mov al, byte ptr [esi+0x18]
    c.esp = c.esp + 0x8u;  // 002EED83 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_002EEDD4;  // 002EED88 jnz 0x002EEDD4
    c.eax = R32(c.esi);  // 002EED8A mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 002EED8C movss xmm0, dword ptr [eax+0x18]
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x48u)));  // 002EED94 cvtsi2ss xmm0, [eax+0x48]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95FFA4u));  // 002EED99 mulss xmm0, [0x0095FFA4]
    if (fa > fb) {  // 002EEDA1 jbe 0x002EEDB9
        LoadSS(c, 1, R32(c.eax + 0x18u));  // 002EEDA3 movss xmm1, dword ptr [eax+0x18]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002EEDA8 subss xmm1, xmm0
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002EEDAC movss [eax+0x18], xmm1
        c.eax = R32(c.esi);  // 002EEDB1 mov eax, [esi]
        fa = c.xmm[3].f[0]; fb = F(c.eax + 0x18u);
        goto loc_002EEDCD;  // 002EEDB7 jmp 0x002EEDCD
    }
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x18u));  // 002EEDB9 addss xmm0, [eax+0x18]
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002EEDBE movss [eax+0x18], xmm0
    c.eax = R32(c.esi);  // 002EEDC3 mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 002EEDC5 movss xmm0, dword ptr [eax+0x18]
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
loc_002EEDCD:
    if (!(fa > fb)) goto loc_002EEDD4;  // 002EEDCD jbe 0x002EEDD4
    W32(c.eax + 0x18u, c.xmm[3].u[0]);  // 002EEDCF movss [eax+0x18], xmm3
loc_002EEDD4:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x19u)));  // 002EEDD4 mov al, byte ptr [esi+0x19]
    if ((c.eax & 0xFF) != 0) goto loc_002EEF61;  // 002EEDD9 jnz 0x002EEF61
    LoadSS(c, 1, R32(0x95FF90u));  // 002EEDDF movss xmm1, dword ptr [0x0095FF90]
    LoadSS(c, 0, R32(0x95FF8Cu));  // 002EEDE7 movss xmm0, dword ptr [0x0095FF8C]
    c.xmm[2] = c.xmm[1];  // 002EEDEF movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002EEDF2 mulss xmm2, xmm1
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002EEDF6 movss [esp+0x18], xmm1
    c.xmm[1] = c.xmm[0];  // 002EEDFC movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EEDFF mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002EEE03 addss xmm2, xmm1
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 002EEE07 movss [esp+0x04], xmm2
    x87_push(c, double(F(c.esp + 0x4u)));  // 002EEE0D fld [esp+0x04]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002EEE11 movss [esp+0x14], xmm0
    CallAt(c, 0x0033ACF4, 0x002EEE1C);  // 002EEE17 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002EEE1C fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002EEE20 fld [esp+0x10]
    FstpF(c, c.esp + 0x4u);  // 002EEE24 fstp [esp+0x04]
    x87_push(c, double(F(0x83EAFCu)));  // 002EEE28 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002EEE2E fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002EEE32 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002EEE34 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002EEE36 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002EEE3A jnp 0x002EEE61
        LoadSS(c, 0, R32(0x83EB20u));  // 002EEE3C movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x4u);  // 002EEE44 divss xmm0, [esp+0x04]
        c.xmm[1] = c.xmm[0];  // 002EEE4A movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 002EEE4D mulss xmm1, [esp+0x14]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 002EEE53 mulss xmm0, [esp+0x18]
        c.xmm[2] = c.xmm[1];  // 002EEE59 movaps xmm2, xmm1
        c.xmm[3] = c.xmm[0];  // 002EEE5C movaps xmm3, xmm0
        goto loc_002EEE6D;  // 002EEE5F jmp 0x002EEE6D
    }
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 002EEE61 movss xmm2, dword ptr [esp+0x14]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 002EEE67 movss xmm3, dword ptr [esp+0x18]
loc_002EEE6D:
    c.ecx = R32(c.esi);  // 002EEE6D mov ecx, [esi]
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 002EEE6F movss xmm1, dword ptr [ecx+0x14]
    LoadSS(c, 0, R32(c.ecx + 0x10u));  // 002EEE74 movss xmm0, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002EEE79 mulss xmm1, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EEE7D mulss xmm0, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EEE81 addss xmm1, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x83EAFCu)));  // 002EEE8C lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002EEE90 movss [esp+0x04], xmm1
    if (!EvenParity(ua & ub)) goto loc_002EEF5E;  // 002EEE96 jnp 0x002EEF5E
    c.xmm[0] = X86Xmm{};  // 002EEE9C xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002EEE9F subss xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 002EEEA3 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 002EEEA6 mulss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.ecx + 0x10u));  // 002EEEAA addss xmm4, [ecx+0x10]
    W32(c.ecx + 0x10u, c.xmm[4].u[0]);  // 002EEEAF movss [ecx+0x10], xmm4
    c.eax = R32(c.esi);  // 002EEEB4 mov eax, [esi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002EEEB6 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x14u));  // 002EEEBA addss xmm0, [eax+0x14]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002EEEBF movss [eax+0x14], xmm0
    x87_push(c, double(F(0x95FFA4u)));  // 002EEEC4 fld [0x0095FFA4]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EEECA fmul [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83EBB8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EEECE fmul [0x0083EBB8]
    FstpF(c, c.esp + 0x8u);  // 002EEED4 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002EEED8 fld [esp+0x08]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002EEEDC fabs
    FstpF(c, c.esp + 0xCu);  // 002EEEDE fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002EEEE2 fld [esp+0x04]
    c.eax = R32(c.esp + 0xCu);  // 002EEEE6 mov eax, [esp+0x0C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002EEEEA fabs
    W32(c.esp + 0x14u, c.eax);  // 002EEEEC mov [esp+0x14], eax
    FstpF(c, c.esp + 0x10u);  // 002EEEF0 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002EEEF4 fld [esp+0x10]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002EEEF8 fld [esp+0x14]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002EEEFC fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002EEEFE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002EEF00 fstp st0
    if (!(da > db)) goto loc_002EEF5E;  // 002EEF02 jbe 0x002EEF5E
    LoadSS(c, 0, R32(0x83EB20u));  // 002EEF04 movss xmm0, dword ptr [0x0083EB20]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0xCu);
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002EEF11 movss xmm0, dword ptr [esp+0x08]
    if (fa > fb) {  // 002EEF17 jbe 0x002EEF37
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002EEF19 movss [esp+0x14], xmm0
        c.eax = R32(c.esp + 0x14u);  // 002EEF1F mov eax, [esp+0x14]
        c.ecx = 0u;  // 002EEF23 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) < 0) ? 1u : 0u);  // 002EEF27 setl cl
        c.edx = 0x1u;  // 002EEF2A mov edx, 0x01
        c.ecx = c.ecx << 1u;  // 002EEF2F shl ecx, 0x01
        c.edx = c.edx - c.ecx;  // 002EEF31 sub edx, ecx
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 002EEF33 cvtsi2ss xmm0, edx
    }
    c.eax = R32(c.esi);  // 002EEF37 mov eax, [esi]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002EEF39 subss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002EEF3D movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EEF40 mulss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x10u));  // 002EEF44 addss xmm0, [eax+0x10]
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 002EEF49 movss [eax+0x10], xmm0
    c.eax = R32(c.esi);  // 002EEF4E mov eax, [esi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002EEF50 mulss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 002EEF54 addss xmm1, [eax+0x14]
    W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 002EEF59 movss [eax+0x14], xmm1
loc_002EEF5E:
    c.xmm[3] = X86Xmm{};  // 002EEF5E xorps xmm3, xmm3
loc_002EEF61:
    c.eax = R32(0x95FFACu);  // 002EEF61 mov eax, [0x0095FFAC]
    if (c.eax == 0) {  // 002EEF68 jnz 0x002EEFFB
        c.eax = R32(c.esi);  // 002EEF6E mov eax, [esi]
        LoadSS(c, 0, R32(c.eax + 0x68u));  // 002EEF70 movss xmm0, dword ptr [eax+0x68]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x14u));  // 002EEF75 mulss xmm0, [eax+0x14]
        LoadSS(c, 1, R32(c.eax + 0x10u));  // 002EEF7A movss xmm1, dword ptr [eax+0x10]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x64u));  // 002EEF7F mulss xmm1, [eax+0x64]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EEF84 addss xmm0, xmm1
        c.xmm[1] = c.xmm[3];  // 002EEF88 movaps xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002EEF8B subss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 002EEF8F movaps xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x64u));  // 002EEF92 mulss xmm0, [eax+0x64]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x10u));  // 002EEF97 addss xmm0, [eax+0x10]
        W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 002EEF9C movss [eax+0x10], xmm0
        c.eax = R32(c.esi);  // 002EEFA1 mov eax, [esi]
        LoadSS(c, 0, R32(c.eax + 0x68u));  // 002EEFA3 movss xmm0, dword ptr [eax+0x68]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EEFA8 mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x14u));  // 002EEFAC addss xmm0, [eax+0x14]
        W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002EEFB1 movss [eax+0x14], xmm0
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 002EEFB6 movss xmm0, dword ptr [esp+0x28]
        fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
        LoadSS(c, 0, R32(0x83F240u));  // 002EEFBF movss xmm0, dword ptr [0x0083F240]
        if (!(fa > fb)) {  // 002EEFC7 jnbe 0x002EEFD1
            LoadSS(c, 0, R32(0x83F23Cu));  // 002EEFC9 movss xmm0, dword ptr [0x0083F23C]
        }
        c.eax = R32(c.esi);  // 002EEFD1 mov eax, [esi]
        LoadSS(c, 1, R32(c.eax + 0x64u));  // 002EEFD3 movss xmm1, dword ptr [eax+0x64]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EEFD8 mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 002EEFDC addss xmm1, [eax+0x10]
        W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 002EEFE1 movss [eax+0x10], xmm1
        c.esi = R32(c.esi);  // 002EEFE6 mov esi, [esi]
        LoadSS(c, 1, R32(c.esi + 0x68u));  // 002EEFE8 movss xmm1, dword ptr [esi+0x68]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EEFED mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x14u));  // 002EEFF1 addss xmm1, [esi+0x14]
        W32(c.esi + 0x14u, c.xmm[1].u[0]);  // 002EEFF6 movss [esi+0x14], xmm1
    }
    Push(c, 0x0u);  // 002EEFFB push 0x00
    CallAt(c, 0x002EC330, 0x002EF002);  // 002EEFFD call 0x002EC330
    c.eax = R32(0x92EFF4u);  // 002EF002 mov eax, [0x0092EFF4]
    c.esi = R32(c.eax);  // 002EF007 mov esi, [eax]
    c.esp = c.esp + 0x4u;  // 002EF009 add esp, 0x04
    c.ecx = c.esi + 0x64u;  // 002EF00C lea ecx, [esi+0x64]
    CallAt(c, 0x002A1830, 0x002EF014);  // 002EF00F call 0x002A1830
    LoadSS(c, 1, R32(0x83EB60u));  // 002EF014 movss xmm1, dword ptr [0x0083EB60]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EF01C addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0xA0u);  // 002EF020 subss xmm0, [esi+0xA0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 002EF028 mulss xmm0, [0x0083EBD8]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002EF030 cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 002EF034 and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002EF03A cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 002EF03E mulss xmm0, [0x0083EBD4]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002EF049 jbe 0x002EF053
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 002EF04B subss xmm0, [0x0083EBCC]
    }
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002EF053 cvttss2si ecx, xmm0
    c.eax = c.ecx;  // 002EF057 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002EF059 cdq
    c.eax = c.eax ^ c.edx;  // 002EF05A xor eax, edx
    c.eax = c.eax - c.edx;  // 002EF05C sub eax, edx
    if (int32_t(c.eax) > int32_t(0x4Bu)) {  // 002EF061 jle 0x002EF076
        c.edx = 0u;  // 002EF063 xor edx, edx
        SetLow8(c.edx, (int32_t(c.ecx) <= 0) ? 1u : 0u);  // 002EF067 setle dl
        c.edx = c.edx - 1u;  // 002EF06A dec edx
        c.edx = c.edx & 0x96u;  // 002EF06B and edx, 0x96
        c.edx = c.edx + 0xFFFFFFB5u;  // 002EF071 add edx, 0xFFFFFFB5
        c.ecx = c.edx;  // 002EF074 mov ecx, edx
    }
    c.eax = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 002EF076 movsx eax, cl
    W32(c.esi + 0x78u, c.eax);  // 002EF079 mov [esi+0x78], eax
    c.esi = Pop(c);  // 002EF07C pop esi
    c.esp = c.esp + 0x28u;  // 002EF07D add esp, 0x28
    return Ret(c);  // 002EF080 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002EEA00) { decomp::PM_LadderMove(ctx); }
