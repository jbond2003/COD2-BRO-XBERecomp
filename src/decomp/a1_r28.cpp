// Agent 1, round 28: small functions from 0x103780 to 0x11FFF0: the spectrum analysis helpers the sound code calls
// (band tables, fast log2 and exp2, peak picking, bit reversal copies for the FFT, a Park-Miller generator), and the
// mission script runtime: calls through the script interface (the function pointers at 0x922150..0x922F00 the
// mission sections use), script string formatting, key table callbacks, waits, and the per mission Level classes'
// destructors (their names come from the game's own RTTI, e.g. tunisia_wad::Level).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. x87 code keeps the game's stack and precision
// steps (x87_prec) as the recompiled code does. Script strings hold a pointer to their rep, whose text starts at +6.
//
#include <cmath>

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

}  // namespace

// Spec_BinForFrequency (00103780): the bin for a frequency: int(512 / the frequency * 3.9), at most the second argument
void Spec_BinForFrequency(X86Context& c) {
    Push(c, c.ecx);  // 00103780 push ecx
    x87_push(c, double(F(0x83EBF4u)));  // 00103781 fld [0x0083EBF4]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 00103787 fdiv [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x7F39B4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0010378B fmul [0x007F39B4]
    FstpF(c, c.esp + 0xCu);  // 00103791 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00103795 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<uint32_t>(ea) = (uint32_t)x87_to_i32(c, ST(c, 0)); x87_pop(c); }  // 00103799 fistp [esp]
    c.eax = R32(c.esp);  // 0010379C mov eax, [esp]
    c.ecx = R32(c.esp + 0x8u);  // 0010379F mov ecx, [esp+0x08]
    if (int32_t(c.eax) > int32_t(c.ecx)) {  // 001037A5 jle 0x001037A9
        c.eax = c.ecx;  // 001037A7 mov eax, ecx
    }
    c.ecx = Pop(c);  // 001037A9 pop ecx
    return Ret(c);  // 001037AA ret
}

// Spec_NearestBandEdge (001037B0): scans the band edge table (0x7E5A78, 89 entries) between 0.75 and 1.333 times the value for the largest entry of the array in esi; writes the midpoint with the next edge and returns the index
void Spec_NearestBandEdge(X86Context& c) {
    Push(c, c.ecx);  // 001037B0 push ecx
    x87_push(c, double(F(c.esp + 0x8u)));  // 001037B1 fld [esp+0x08]
    c.ecx = 0u;  // 001037B5 xor ecx, ecx
    { uint32_t ea = (uint32_t)(0x83ED70u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 001037B7 fmul [0x0083ED70]
    FstpF(c, c.esp);  // 001037BD fstp [esp]
    x87_push(c, double(F(c.esp + 0x8u)));  // 001037C0 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB58u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 001037C4 fmul [0x0083EB58]
    FstpF(c, c.esp + 0x8u);  // 001037CA fstp [esp+0x08]
    x87_push(c, double(F(0x7E5A78u)));  // 001037CE fld [0x007E5A78]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 001037D4 fcomp [esp+0x08]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 001037D8 fnstsw ax
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x5u)) goto loc_001037F3;  // 001037DD jp 0x001037F3
loc_001037E0:
    x87_push(c, double(F(c.ecx * 4u + 0x7E5A7Cu)));  // 001037E0 fld [ecx*4+0x7E5A7C]
    c.ecx = c.ecx + 1u;  // 001037E7 inc ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 001037E8 fcomp [esp+0x08]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 001037EC fnstsw ax
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x5u)) goto loc_001037E0;  // 001037F1 jnp 0x001037E0
loc_001037F3:
    x87_push(c, double(F(c.esi + c.ecx * 4u)));  // 001037F3 fld [esi+ecx*4]
    Push(c, c.ebx);  // 001037F6 push ebx
    Push(c, c.edi);  // 001037F7 push edi
    c.edx = c.esi + c.ecx * 4;  // 001037F8 lea edx, [esi+ecx*4]
    c.edi = 0x7E5A78u;  // 001037FB mov edi, 0x7E5A78
    c.ebx = c.ecx;  // 00103800 mov ebx, ecx
    c.edi = c.edi - c.esi;  // 00103802 sub edi, esi
loc_00103804:
    { uint32_t ea = (uint32_t)(c.edx); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); }  // 00103804 fcom [edx]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00103806 fnstsw ax
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x5u)) {  // 0010380B jp 0x00103813
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0010380D fstp st0
        c.ebx = c.ecx;  // 0010380F mov ebx, ecx
        x87_push(c, double(F(c.edx)));  // 00103811 fld [edx]
    }
    c.ecx = c.ecx + 1u;  // 00103813 inc ecx
    c.edx = c.edx + 0x4u;  // 00103814 add edx, 0x04
    if (int32_t(c.ecx) < int32_t(0x59u)) {  // 0010381A jnl 0x0010382A
        x87_push(c, double(F(c.edi + c.edx)));  // 0010381C fld [edi+edx*1]
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 0010381F fcomp [esp+0x08]
        { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00103823 fnstsw ax
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x41u)) goto loc_00103804;  // 00103828 jnp 0x00103804
    }
    x87_push(c, double(F(c.esp + 0x14u)));  // 0010382A fld [esp+0x14]
    { x87_compare(c, ST(c, 0), ST(c, 1)); x87_pop(c); }  // 0010382E fcomp st1
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00103830 fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x41u) == 0) {  // 00103835 jnz 0x00103841
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00103837 fadd [esp+0x14]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0010383B fmul [0x0083EB24]
    }
    c.eax = R32(c.esp + 0x18u);  // 00103841 mov eax, [esp+0x18]
    FstpF(c, c.eax);  // 00103845 fstp [eax]
    c.edi = Pop(c);  // 00103847 pop edi
    c.eax = c.ebx;  // 00103848 mov eax, ebx
    c.ebx = Pop(c);  // 0010384A pop ebx
    c.ecx = Pop(c);  // 0010384B pop ecx
    return Ret(c);  // 0010384C ret
}

// Spec_BestBandSplit (00103B30): scores the band midpoints either side of a band edge (0x113E30 each) and keeps the lower score in the output; returns the band edge
void Spec_BestBandSplit(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00103B30 sub esp, 0x10
    x87_push(c, double(F(c.eax * 4u + 0x7E5A78u)));  // 00103B33 fld [eax*4+0x7E5A78]
    Push(c, c.ebp);  // 00103B3A push ebp
    c.ebp = R32(c.esp + 0x2Cu);  // 00103B3B mov ebp, [esp+0x2C]
    FstpF(c, c.esp + 0x4u);  // 00103B3F fstp [esp+0x04]
    Push(c, c.esi);  // 00103B43 push esi
    Push(c, c.edi);  // 00103B44 push edi
    c.edi = 0u;  // 00103B45 xor edi, edi
    if (int32_t(c.eax) > 0) {  // 00103B49 jle 0x00103B65
        x87_push(c, double(F(c.esp + 0xCu)));  // 00103B4B fld [esp+0x0C]
        c.edi = 0x1u;  // 00103B4F mov edi, 0x01
        { uint32_t ea = (uint32_t)(c.eax * 4u + 0x7E5A74u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00103B54 fadd [eax*4+0x7E5A74]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00103B5B fmul [0x0083EB24]
        FstpF(c, c.esp + 0x14u);  // 00103B61 fstp [esp+0x14]
    }
    c.eax = c.eax + 1u;  // 00103B65 inc eax
    if (int32_t(c.eax) < int32_t(0x59u)) {  // 00103B69 jnl 0x00103B81
        x87_push(c, double(F(c.esp + 0xCu)));  // 00103B6B fld [esp+0x0C]
        c.edi = c.edi + 1u;  // 00103B6F inc edi
        { uint32_t ea = (uint32_t)(c.eax * 4u + 0x7E5A78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00103B70 fadd [eax*4+0x7E5A78]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00103B77 fmul [0x0083EB24]
        FstpF(c, c.esp + c.edi * 4u + 0x10u);  // 00103B7D fstp [esp+edi*4+0x10]
    }
    c.esi = 0u;  // 00103B81 xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_00103BD9;  // 00103B85 jle 0x00103BD9
    Push(c, c.ebx);  // 00103B87 push ebx
    c.ebx = R32(c.esp + 0x34u);  // 00103B88 mov ebx, [esp+0x34]
    c.esp = c.esp;  // 00103B8C lea esp, [esp]
loc_00103B90:
    c.eax = R32(c.esp + 0x30u);  // 00103B90 mov eax, [esp+0x30]
    x87_push(c, double(F(c.esp + c.esi * 4u + 0x18u)));  // 00103B94 fld [esp+esi*4+0x18]
    c.ecx = R32(c.esp + 0x2Cu);  // 00103B98 mov ecx, [esp+0x2C]
    FstpF(c, c.esp + 0x14u);  // 00103B9C fstp [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00103BA0 mov edx, [esp+0x28]
    Push(c, c.ebx);  // 00103BA4 push ebx
    Push(c, c.eax);  // 00103BA5 push eax
    c.eax = R32(c.esp + 0x2Cu);  // 00103BA6 mov eax, [esp+0x2C]
    Push(c, c.ecx);  // 00103BAA push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00103BAB mov ecx, [esp+0x20]
    Push(c, c.edx);  // 00103BAF push edx
    Push(c, c.eax);  // 00103BB0 push eax
    Push(c, c.ecx);  // 00103BB1 push ecx
    CallAt(c, 0x00113E30, 0x00103BB7);  // 00103BB2 call 0x00113E30
    { uint32_t ea = (uint32_t)(c.ebp); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); }  // 00103BB7 fcom [ebp]
    c.esp = c.esp + 0x18u;  // 00103BBA add esp, 0x18
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00103BBD fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x41u) == 0) {  // 00103BC2 jnz 0x00103BD1
        c.edx = R32(c.esp + 0x14u);  // 00103BC4 mov edx, [esp+0x14]
        FstpF(c, c.ebp);  // 00103BC8 fstp [ebp]
        W32(c.esp + 0x10u, c.edx);  // 00103BCB mov [esp+0x10], edx
        goto loc_00103BD3;  // 00103BCF jmp 0x00103BD3
    }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00103BD1 fstp st0
loc_00103BD3:
    c.esi = c.esi + 1u;  // 00103BD3 inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_00103B90;  // 00103BD6 jl 0x00103B90
    c.ebx = Pop(c);  // 00103BD8 pop ebx
loc_00103BD9:
    x87_push(c, double(F(c.esp + 0xCu)));  // 00103BD9 fld [esp+0x0C]
    c.edi = Pop(c);  // 00103BDD pop edi
    c.esi = Pop(c);  // 00103BDE pop esi
    c.ebp = Pop(c);  // 00103BDF pop ebp
    c.esp = c.esp + 0x10u;  // 00103BE0 add esp, 0x10
    return Ret(c);  // 00103BE3 ret
}

// Spec_DecadePolynomial (00103DB0): a fifth degree polynomial of the value scaled into its decade (1e-6 to 0.1), coefficients per decade (0x7F3A00)
void Spec_DecadePolynomial(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00103DB0 mov eax, [esp+0x04]
    ua = c.eax; ub = 0x358637BDu;
    W32(c.esp + 0x4u, c.eax);  // 00103DB9 mov [esp+0x04], eax
    if (int32_t(ua) <= int32_t(ub)) {  // 00103DBD jnle 0x00103DCE
        W32(c.esp + 0x4u, 0x358637BDu);  // 00103DBF mov dword ptr [esp+0x04], 0x358637BD
        c.ecx = 0x5u;  // 00103DC7 mov ecx, 0x05
        goto loc_00103E10;  // 00103DCC jmp 0x00103E10
    }
    if (int32_t(c.eax) > int32_t(0x3A83126Fu)) {  // 00103DD3 jle 0x00103DEF
        if (int32_t(c.eax) > int32_t(0x3C23D70Au)) {  // 00103DDA jle 0x00103DE8
            c.ecx = 0u;  // 00103DDC xor ecx, ecx
            SetLow8(c.ecx, (int32_t(c.eax) <= int32_t(0x3DCCCCCDu)) ? 1u : 0u);  // 00103DE3 setle cl
            goto loc_00103E10;  // 00103DE6 jmp 0x00103E10
        }
        c.ecx = 0x2u;  // 00103DE8 mov ecx, 0x02
        goto loc_00103E10;  // 00103DED jmp 0x00103E10
    }
    if (int32_t(c.eax) <= int32_t(0x38D1B717u)) {  // 00103DF4 jnle 0x00103E0B
        if (int32_t(c.eax) <= int32_t(0x3727C5ACu)) {  // 00103DFB jnle 0x00103E04
            c.ecx = 0x5u;  // 00103DFD mov ecx, 0x05
            goto loc_00103E10;  // 00103E02 jmp 0x00103E10
        }
        c.ecx = 0x4u;  // 00103E04 mov ecx, 0x04
        goto loc_00103E10;  // 00103E09 jmp 0x00103E10
    }
    c.ecx = 0x3u;  // 00103E0B mov ecx, 0x03
loc_00103E10:
    x87_push(c, double(F(c.esp + 0x4u)));  // 00103E10 fld [esp+0x04]
    c.eax = c.ecx + c.ecx * 2;  // 00103E14 lea eax, [ecx+ecx*2]
    { uint32_t ea = (uint32_t)(c.ecx * 4u + 0x7F39E4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00103E17 fmul [ecx*4+0x7F39E4]
    c.eax = c.eax * 8 + 0x7F3A00u;  // 00103E1E lea eax, [eax*8+0x7F3A00]
    c.eax = c.eax + 0x4u;  // 00103E25 add eax, 0x04
    c.eax = c.eax + 0x4u;  // 00103E28 add eax, 0x04
    { double v = ST(c, 0); x87_push(c, v); }  // 00103E2B fld st0
    c.eax = c.eax + 0x4u;  // 00103E2D add eax, 0x04
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00103E30 fmul [eax-0x0C]
    c.eax = c.eax + 0x4u;  // 00103E33 add eax, 0x04
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00103E36 fadd [eax-0x0C]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00103E39 fmul st0, st1
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00103E3B fadd [eax-0x08]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00103E3E fmul st0, st1
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFFCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00103E40 fadd [eax-0x04]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00103E43 fmul st0, st1
    { uint32_t ea = (uint32_t)(c.eax); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00103E45 fadd [eax]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d * s)); x87_pop(c); }  // 00103E47 fmulp st1, st0
    { uint32_t ea = (uint32_t)(c.eax + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00103E49 fadd [eax+0x04]
    return Ret(c);  // 00103E4C ret
}

// Spec_PowerSpectrum (001046C0): the squared magnitude of each complex pair (re*re + im*im), four at a time then the rest
void Spec_PowerSpectrum(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0xCu);  // 001046C0 mov ecx, [esp+0x0C]
    Push(c, c.esi);  // 001046C4 push esi
    c.esi = R32(c.esp + 0xCu);  // 001046C5 mov esi, [esp+0x0C]
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00104747;  // 001046CC jl 0x00104747
    c.edx = c.esi - 0x4u;  // 001046CE lea edx, [esi-0x04]
    c.edx = c.edx >> 2u;  // 001046D1 shr edx, 0x02
    c.edx = c.edx + 1u;  // 001046D4 inc edx
    c.eax = c.edx;  // 001046D5 mov eax, edx
    c.eax = 0u - c.eax;  // 001046D7 neg eax
    c.esi = c.esi + c.eax * 4;  // 001046D9 lea esi, [esi+eax*4]
    c.eax = R32(c.esp + 0x8u);  // 001046DC mov eax, [esp+0x08]
loc_001046E0:
    x87_push(c, double(F(c.eax + 0x4u)));  // 001046E0 fld [eax+0x04]
    c.eax = c.eax + 0x20u;  // 001046E3 add eax, 0x20
    x87_push(c, double(F(c.eax + 0xFFFFFFE0u)));  // 001046E6 fld [eax-0x20]
    c.ecx = c.ecx + 0x10u;  // 001046E9 add ecx, 0x10
    c.edx = c.edx - 1u;  // 001046EC dec edx
    ua = c.edx;
    { double v = ST(c, 0); x87_push(c, v); }  // 001046ED fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 001046EF fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 001046F1 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 001046F3 fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 001046F5 faddp st1, st0
    FstpF(c, c.ecx + 0xFFFFFFF0u);  // 001046F7 fstp [ecx-0x10]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001046FA fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001046FC fstp st0
    x87_push(c, double(F(c.eax + 0xFFFFFFECu)));  // 001046FE fld [eax-0x14]
    x87_push(c, double(F(c.eax + 0xFFFFFFE8u)));  // 00104701 fld [eax-0x18]
    { double v = ST(c, 1); x87_push(c, v); }  // 00104704 fld st1
    { double s = ST(c, 2); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00104706 fmul st0, st2
    { double v = ST(c, 1); x87_push(c, v); }  // 00104708 fld st1
    { double s = ST(c, 2); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0010470A fmul st0, st2
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0010470C faddp st1, st0
    FstpF(c, c.ecx + 0xFFFFFFF4u);  // 0010470E fstp [ecx-0x0C]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00104711 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00104713 fstp st0
    x87_push(c, double(F(c.eax + 0xFFFFFFF4u)));  // 00104715 fld [eax-0x0C]
    x87_push(c, double(F(c.eax + 0xFFFFFFF0u)));  // 00104718 fld [eax-0x10]
    { double v = ST(c, 0); x87_push(c, v); }  // 0010471B fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0010471D fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 0010471F fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00104721 fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00104723 faddp st1, st0
    FstpF(c, c.ecx + 0xFFFFFFF8u);  // 00104725 fstp [ecx-0x08]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00104728 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0010472A fstp st0
    x87_push(c, double(F(c.eax + 0xFFFFFFFCu)));  // 0010472C fld [eax-0x04]
    x87_push(c, double(F(c.eax + 0xFFFFFFF8u)));  // 0010472F fld [eax-0x08]
    { double v = ST(c, 0); x87_push(c, v); }  // 00104732 fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00104734 fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 00104736 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00104738 fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0010473A faddp st1, st0
    FstpF(c, c.ecx + 0xFFFFFFFCu);  // 0010473C fstp [ecx-0x04]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0010473F fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00104741 fstp st0
    if (ua != 0) goto loc_001046E0;  // 00104743 jnz 0x001046E0
    goto loc_0010474B;  // 00104745 jmp 0x0010474B
loc_00104747:
    c.eax = R32(c.esp + 0x8u);  // 00104747 mov eax, [esp+0x08]
loc_0010474B:
    if (int32_t(c.esi) <= 0) goto loc_00104771;  // 0010474D jle 0x00104771
    c.edx = c.esi;  // 0010474F mov edx, esi
loc_00104751:
    x87_push(c, double(F(c.eax + 0x4u)));  // 00104751 fld [eax+0x04]
    c.eax = c.eax + 0x8u;  // 00104754 add eax, 0x08
    x87_push(c, double(F(c.eax + 0xFFFFFFF8u)));  // 00104757 fld [eax-0x08]
    c.ecx = c.ecx + 0x4u;  // 0010475A add ecx, 0x04
    c.edx = c.edx - 1u;  // 0010475D dec edx
    ua = c.edx;
    { double v = ST(c, 1); x87_push(c, v); }  // 0010475E fld st1
    { double s = ST(c, 2); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00104760 fmul st0, st2
    { double v = ST(c, 1); x87_push(c, v); }  // 00104762 fld st1
    { double s = ST(c, 2); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00104764 fmul st0, st2
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00104766 faddp st1, st0
    FstpF(c, c.ecx + 0xFFFFFFFCu);  // 00104768 fstp [ecx-0x04]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0010476B fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0010476D fstp st0
    if (ua != 0) goto loc_00104751;  // 0010476F jnz 0x00104751
loc_00104771:
    c.esi = Pop(c);  // 00104771 pop esi
    return Ret(c);  // 00104772 ret
}

// Spec_FillCurveConverted (00104F00): fills a curve (0xF7170) with a rate of 1 / the argument (1 when it is 0), then passes each value through 0x1146F0
void Spec_FillCurveConverted(X86Context& c) {
    x87_push(c, double(F(0x83EAFCu)));  // 00104F00 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00104F06 fld [esp+0x0C]
    { x87_compare(c, ST(c, 0), ST(c, 1)); x87_pop(c); x87_pop(c); }  // 00104F0A fucompp
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00104F0C fnstsw ax
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00104F11 jp 0x00104F1D
        W32(c.esp + 0xCu, 0x3F800000u);  // 00104F13 mov dword ptr [esp+0x0C], 0x3F800000
        goto loc_00104F2B;  // 00104F1B jmp 0x00104F2B
    }
    x87_push(c, double(F(0x83EB20u)));  // 00104F1D fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 00104F23 fdiv [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 00104F27 fstp [esp+0x0C]
loc_00104F2B:
    c.eax = R32(c.esp + 0xCu);  // 00104F2B mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x4u);  // 00104F2F mov ecx, [esp+0x04]
    Push(c, c.ebx);  // 00104F33 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00104F34 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 00104F38 push esi
    Push(c, c.edi);  // 00104F39 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00104F3A mov edi, [esp+0x1C]
    Push(c, c.edi);  // 00104F3E push edi
    Push(c, c.eax);  // 00104F3F push eax
    Push(c, c.ebx);  // 00104F40 push ebx
    Push(c, c.ecx);  // 00104F41 push ecx
    CallAt(c, 0x000F7170, 0x00104F47);  // 00104F42 call 0x000F7170
    c.esp = c.esp + 0x10u;  // 00104F47 add esp, 0x10
    c.esi = 0u;  // 00104F4A xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_00104F64;  // 00104F4E jle 0x00104F64
loc_00104F50:
    c.edx = R32(c.edi + c.esi * 4);  // 00104F50 mov edx, [edi+esi*4]
    Push(c, c.edx);  // 00104F53 push edx
    CallAt(c, 0x001146F0, 0x00104F59);  // 00104F54 call 0x001146F0
    FstpF(c, c.edi + c.esi * 4u);  // 00104F59 fstp [edi+esi*4]
    c.esp = c.esp + 0x4u;  // 00104F5C add esp, 0x04
    c.esi = c.esi + 1u;  // 00104F5F inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_00104F50;  // 00104F62 jl 0x00104F50
loc_00104F64:
    c.edi = Pop(c);  // 00104F64 pop edi
    c.esi = Pop(c);  // 00104F65 pop esi
    c.ebx = Pop(c);  // 00104F66 pop ebx
    return Ret(c);  // 00104F67 ret
}

// Spec_ParabolicPeak (00104F70): the peak value of a parabola through three samples (the plain middle sample when the curve is flat)
void Spec_ParabolicPeak(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 00104F70 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00104F74 fadd [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00104F78 fmul [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00104F7E fsub [esp+0x08]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00104F82 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00104F86 fsub [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00104F8A fmul [0x0083EB24]
    FstpF(c, c.esp + 0xCu);  // 00104F90 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 00104F94 fld [0x0083EAFC]
    { double v = ST(c, 1); x87_push(c, v); }  // 00104F9A fld st1
    { x87_compare(c, ST(c, 0), ST(c, 1)); x87_pop(c); x87_pop(c); }  // 00104F9C fucompp
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00104F9E fnstsw ax
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00104FA3 jnp 0x00104FC6
        { double v = ST(c, 0); x87_push(c, v); }  // 00104FA5 fld st0
        c.eax = R32(c.esp + 0x10u);  // 00104FA7 mov eax, [esp+0x10]
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00104FAB fadd st0, st1
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 00104FAD fdivr [esp+0x0C]
        { ST(c, 0) = -ST(c, 0); }  // 00104FB1 fchs
        { double v = ST(c, 0); x87_push(c, v); }  // 00104FB3 fld st0
        { double s = ST(c, 2); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00104FB5 fmul st0, st2
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00104FB7 fadd [esp+0x0C]
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00104FBB fmul st0, st1
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00104FBD fadd [esp+0x08]
        FstpF(c, c.eax);  // 00104FC1 fstp [eax]
        { ST(c, 1) = ST(c, 0); x87_pop(c); }  // 00104FC3 fstp st1
        return Ret(c);  // 00104FC5 ret
    }
    x87_push(c, double(F(0x83EAFCu)));  // 00104FC6 fld [0x0083EAFC]
    c.eax = R32(c.esp + 0x10u);  // 00104FCC mov eax, [esp+0x10]
    { double v = ST(c, 0); x87_push(c, v); }  // 00104FD0 fld st0
    { double s = ST(c, 2); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00104FD2 fmul st0, st2
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00104FD4 fadd [esp+0x0C]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00104FD8 fmul st0, st1
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00104FDA fadd [esp+0x08]
    FstpF(c, c.eax);  // 00104FDE fstp [eax]
    { ST(c, 1) = ST(c, 0); x87_pop(c); }  // 00104FE0 fstp st1
    return Ret(c);  // 00104FE2 ret
}

// FastLog2 (00104FF0): log2 approximation: the exponent plus the mantissa minus 1 (fxtract)
void FastLog2(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 00104FF0 fld [esp+0x04]
    { int e; double v = ST(c, 0); double mnt = std::frexp(v, &e); ST(c, 0) = (double)(e - 1); x87_push(c, mnt * 2.0); }  // 00104FF4 fxtract
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00104FF6 faddp st1, st0
    { x87_push(c, 1.0); }  // 00104FF8 fld1
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d - s)); x87_pop(c); }  // 00104FFA fsubp st1, st0
    return Ret(c);  // 00104FFC ret
}

// FastExp2 (00105000): 2 to the power of a float approximation: the integer part into the exponent bits and 1 plus the fraction as the mantissa
void FastExp2(X86Context& c) {
    Push(c, c.ecx);  // 00105000 push ecx
    Push(c, c.ebx);  // 00105001 push ebx
    Push(c, c.eax);  // 00105002 push eax
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00105003 movss xmm0, dword ptr [esp+0x10]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00105009 cvttss2si eax, xmm0
    W32(c.esp + 0x8u, c.eax);  // 0010500D mov [esp+0x08], eax
    c.eax = c.eax + 0x7Fu;  // 00105011 add eax, 0x7F
    c.eax = c.eax << 23u;  // 00105014 shl eax, 0x17
    c.eax = c.eax & 0x7F800000u;  // 00105017 and eax, 0x7F800000
    x87_push(c, double(F(c.esp + 0x10u)));  // 0010501C fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00105020 fild [esp+0x08]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d - s)); x87_pop(c); }  // 00105024 fsubp st1, st0
    { x87_push(c, 1.0); }  // 00105026 fld1
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00105028 faddp st1, st0
    FstpF(c, c.esp + 0x8u);  // 0010502A fstp [esp+0x08]
    c.ebx = R32(c.esp + 0x8u);  // 0010502E mov ebx, [esp+0x08]
    c.ebx = c.ebx & 0x7FFFFFu;  // 00105032 and ebx, 0x7FFFFF
    c.eax = c.eax | c.ebx;  // 00105038 or eax, ebx
    W32(c.esp + 0x8u, c.eax);  // 0010503A mov [esp+0x08], eax
    x87_push(c, double(F(c.esp + 0x8u)));  // 0010503E fld [esp+0x08]
    c.eax = Pop(c);  // 00105042 pop eax
    c.ebx = Pop(c);  // 00105043 pop ebx
    c.ecx = Pop(c);  // 00105044 pop ecx
    return Ret(c);  // 00105045 ret
}

// Spec_ExpandBandTable (00105280): fills 255 entries of a table backwards from the band table, stepping through it by fixed point ratios
void Spec_ExpandBandTable(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00105280 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00105284 push esi
    c.esi = R32(c.esp + 0x8u);  // 00105285 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00105289 push edi
    c.eax = c.eax + 0x3FCu;  // 0010528A add eax, 0x3FC
    c.edx = 0xA280u;  // 0010528F mov edx, 0xA280
    c.ecx = 0xFFu;  // 00105294 mov ecx, 0xFF
    c.esp = c.esp;  // 00105299 lea esp, [esp]
loc_001052A0:
    c.edx = c.edx - 0xA2u;  // 001052A0 sub edx, 0xA2
    c.edi = c.edx;  // 001052A6 mov edi, edx
    c.edi = c.edi >> 8u;  // 001052A8 shr edi, 0x08
    c.edi = c.edi + 0x41u;  // 001052AB add edi, 0x41
    c.edi = uint32_t(int32_t(c.edi) * int32_t(c.ecx));  // 001052AE imul edi, ecx
    c.edi = c.edi + 0xD1u;  // 001052B1 add edi, 0xD1
    c.edi = c.edi >> 8u;  // 001052B7 shr edi, 0x08
    c.edi = R32(c.esi + c.edi * 4 + 0x74u);  // 001052BA mov edi, [esi+edi*4+0x74]
    W32(c.eax, c.edi);  // 001052BE mov [eax], edi
    c.eax = c.eax - 0x4u;  // 001052C0 sub eax, 0x04
    c.ecx = c.ecx - 1u;  // 001052C3 dec ecx
    if (c.ecx > 0x56u) goto loc_001052A0;  // 001052C7 jnbe 0x001052A0
    c.ecx = 0x457Du;  // 001052C9 mov ecx, 0x457D
    c.edx = 0x57u;  // 001052CE mov edx, 0x57
loc_001052D3:
    c.ecx = c.ecx - 0xCBu;  // 001052D3 sub ecx, 0xCB
    c.edi = c.ecx;  // 001052D9 mov edi, ecx
    c.edi = c.edi >> 8u;  // 001052DB shr edi, 0x08
    c.edi = R32(c.esi + c.edi * 4);  // 001052DE mov edi, [esi+edi*4]
    W32(c.eax, c.edi);  // 001052E1 mov [eax], edi
    c.eax = c.eax - 0x4u;  // 001052E3 sub eax, 0x04
    c.edx = c.edx - 1u;  // 001052E6 dec edx
    if (c.edx != 0) goto loc_001052D3;  // 001052E7 jnz 0x001052D3
    c.edi = Pop(c);  // 001052E9 pop edi
    c.esi = Pop(c);  // 001052EA pop esi
    return Ret(c);  // 001052EB ret
}

// Spec_SoftClipCurve (001052F0): a quadratic curve below a knee (0x7F3AC0), a straight scale above it
void Spec_SoftClipCurve(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 001052F0 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(0x7F3AC0u); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 001052F4 fcomp [0x007F3AC0]
    x87_push(c, double(F(c.esp + 0x4u)));  // 001052FA fld [esp+0x04]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 001052FE fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x41u) == 0) {  // 00105303 jnz 0x0010531C
        { uint32_t ea = (uint32_t)(0x7F3ABCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00105305 fmul [0x007F3ABC]
        { uint32_t ea = (uint32_t)(0x7F3AB8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 0010530B fsubr [0x007F3AB8]
        { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00105311 fmul [esp+0x04]
        { uint32_t ea = (uint32_t)(0x7F3AB4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00105315 fadd [0x007F3AB4]
        return Ret(c);  // 0010531B ret
    }
    { uint32_t ea = (uint32_t)(0x7F3AB0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0010531C fmul [0x007F3AB0]
    return Ret(c);  // 00105322 ret
}

// Spec_FindLocalMaxima (00105330): the indices of local maxima of a float array between two indices, at most a given count; writes their count
void Spec_FindLocalMaxima(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00105330 mov ecx, [esp+0x08]
    Push(c, c.ebp);  // 00105334 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00105335 mov ebp, [esp+0x10]
    c.edx = 0u;  // 00105339 xor edx, edx
    c.ecx = c.ecx + 1u;  // 0010533B inc ecx
    c.ebp = c.ebp - 1u;  // 0010533C dec ebp
    if (int32_t(c.ecx) >= int32_t(c.ebp)) goto loc_00105392;  // 0010533F jnl 0x00105392
    Push(c, c.ebx);  // 00105341 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00105342 mov ebx, [esp+0x18]
    Push(c, c.esi);  // 00105346 push esi
    c.esi = R32(c.esp + 0x20u);  // 00105347 mov esi, [esp+0x20]
    Push(c, c.edi);  // 0010534B push edi
    c.edi = R32(c.esp + 0x14u);  // 0010534C mov edi, [esp+0x14]
loc_00105350:
    x87_push(c, double(F(c.edi + c.ecx * 4u)));  // 00105350 fld [edi+ecx*4]
    { uint32_t ea = (uint32_t)(c.edi + c.ecx * 4u + 0xFFFFFFFCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00105353 fcomp [edi+ecx*4-0x04]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00105357 fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x1u) != 0) goto loc_00105377;  // 0010535C jnz 0x00105377
    x87_push(c, double(F(c.edi + c.ecx * 4u)));  // 0010535E fld [edi+ecx*4]
    { uint32_t ea = (uint32_t)(c.edi + c.ecx * 4u + 0x4u); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00105361 fcomp [edi+ecx*4+0x04]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00105365 fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x41u) != 0) goto loc_00105377;  // 0010536A jnz 0x00105377
    W32(c.esi, c.ecx);  // 0010536C mov [esi], ecx
    c.esi = c.esi + 0x4u;  // 0010536E add esi, 0x04
    c.ecx = c.ecx + 1u;  // 00105371 inc ecx
    c.edx = c.edx + 1u;  // 00105372 inc edx
    if (c.edx == c.ebx) goto loc_00105387;  // 00105375 jz 0x00105387
loc_00105377:
    c.ecx = c.ecx + 1u;  // 00105377 inc ecx
    if (int32_t(c.ecx) < int32_t(c.ebp)) goto loc_00105350;  // 0010537A jl 0x00105350
    c.eax = R32(c.esp + 0x28u);  // 0010537C mov eax, [esp+0x28]
    c.edi = Pop(c);  // 00105380 pop edi
    c.esi = Pop(c);  // 00105381 pop esi
    c.ebx = Pop(c);  // 00105382 pop ebx
    W32(c.eax, c.edx);  // 00105383 mov [eax], edx
    c.ebp = Pop(c);  // 00105385 pop ebp
    return Ret(c);  // 00105386 ret
loc_00105387:
    c.ecx = R32(c.esp + 0x28u);  // 00105387 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0010538B pop edi
    c.esi = Pop(c);  // 0010538C pop esi
    c.ebx = Pop(c);  // 0010538D pop ebx
    W32(c.ecx, c.edx);  // 0010538E mov [ecx], edx
    c.ebp = Pop(c);  // 00105390 pop ebp
    return Ret(c);  // 00105391 ret
loc_00105392:
    c.eax = R32(c.esp + 0x1Cu);  // 00105392 mov eax, [esp+0x1C]
    W32(c.eax, c.edx);  // 00105396 mov [eax], edx
    c.ebp = Pop(c);  // 00105398 pop ebp
    return Ret(c);  // 00105399 ret
}

// Spec_QuantizeToByte (00105630): each float plus an offset, scaled and rounded, stored as its low byte
void Spec_QuantizeToByte(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00105630 sub esp, 0x08
    if (int32_t(c.edx) <= 0) goto loc_0010566E;  // 00105635 jle 0x0010566E
    c.ecx = c.ecx - c.eax;  // 00105637 sub ecx, eax
    Push(c, c.esi);  // 00105639 push esi
    c.ebx = c.ebx;  // 0010563A lea ebx, [ebx]
loc_00105640:
    x87_push(c, double(F(c.ecx + c.eax)));  // 00105640 fld [ecx+eax*1]
    { uint32_t ea = (uint32_t)(0x83ED0Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00105643 fadd [0x0083ED0C]
    { uint32_t ea = (uint32_t)(0x7F3FCCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00105649 fmul [0x007F3FCC]
    FstpF(c, c.esp + 0x4u);  // 0010564F fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00105653 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<uint32_t>(ea) = (uint32_t)x87_to_i32(c, ST(c, 0)); x87_pop(c); }  // 00105657 fistp [esp+0x08]
    c.esi = R32(c.esp + 0x8u);  // 0010565B mov esi, [esp+0x08]
    c.esi = c.esi & 0xFFu;  // 0010565F and esi, 0xFF
    W32(c.eax, c.esi);  // 00105665 mov [eax], esi
    c.eax = c.eax + 0x4u;  // 00105667 add eax, 0x04
    c.edx = c.edx - 1u;  // 0010566A dec edx
    if (c.edx != 0) goto loc_00105640;  // 0010566B jnz 0x00105640
    c.esi = Pop(c);  // 0010566D pop esi
loc_0010566E:
    c.esp = c.esp + 0x8u;  // 0010566E add esp, 0x08
    return Ret(c);  // 00105671 ret
}

// Spec_NormalizeSum (00105680): sums a float array and fills a curve (0xF7170) with 1 / the sum (1 when the sum is not above the limit)
void Spec_NormalizeSum(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00105680 push ecx
    x87_push(c, double(F(0x83EAFCu)));  // 00105681 fld [0x0083EAFC]
    c.edx = 0u;  // 00105687 xor edx, edx
    ua = c.esi; ub = 0x4u;
    W32(c.esp, 0x3F800000u);  // 0010568C mov dword ptr [esp], 0x3F800000
    if (int32_t(ua) < int32_t(ub)) goto loc_001056B8;  // 00105693 jl 0x001056B8
    c.ecx = c.esi - 0x4u;  // 00105695 lea ecx, [esi-0x04]
    c.ecx = c.ecx >> 2u;  // 00105698 shr ecx, 0x02
    c.ecx = c.ecx + 1u;  // 0010569B inc ecx
    c.eax = c.edi + 0x8u;  // 0010569C lea eax, [edi+0x08]
    c.edx = c.ecx * 4;  // 0010569F lea edx, [ecx*4]
loc_001056A6:
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 001056A6 fadd [eax-0x08]
    c.eax = c.eax + 0x10u;  // 001056A9 add eax, 0x10
    c.ecx = c.ecx - 1u;  // 001056AC dec ecx
    ua = c.ecx;
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFECu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 001056AD fadd [eax-0x14]
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 001056B0 fadd [eax-0x10]
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 001056B3 fadd [eax-0x0C]
    if (ua != 0) goto loc_001056A6;  // 001056B6 jnz 0x001056A6
loc_001056B8:
    if (int32_t(c.edx) >= int32_t(c.esi)) goto loc_001056C8;  // 001056BA jnl 0x001056C8
    c.esp = c.esp;  // 001056BC lea esp, [esp]
loc_001056C0:
    { uint32_t ea = (uint32_t)(c.edi + c.edx * 4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 001056C0 fadd [edi+edx*4]
    c.edx = c.edx + 1u;  // 001056C3 inc edx
    if (int32_t(c.edx) < int32_t(c.esi)) goto loc_001056C0;  // 001056C6 jl 0x001056C0
loc_001056C8:
    { uint32_t ea = (uint32_t)(0x83F258u); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); }  // 001056C8 fcom [0x0083F258]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 001056CE fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x41u) == 0) {  // 001056D3 jnz 0x001056E0
        x87_push(c, double(F(0x83F258u)));  // 001056D5 fld [0x0083F258]
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 001056DB fdiv st0, st1
        FstpF(c, c.esp);  // 001056DD fstp [esp]
    }
    c.eax = R32(c.esp);  // 001056E0 mov eax, [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001056E3 fstp st0
    Push(c, c.edi);  // 001056E5 push edi
    Push(c, c.eax);  // 001056E6 push eax
    Push(c, c.esi);  // 001056E7 push esi
    Push(c, c.edi);  // 001056E8 push edi
    CallAt(c, 0x000F7170, 0x001056EE);  // 001056E9 call 0x000F7170
    c.esp = c.esp + 0x14u;  // 001056EE add esp, 0x14
    return Ret(c);  // 001056F1 ret
}

// Spec_BandEnergies (00105700): quantizes the spectrum to bytes, runs the band filter (0x115100) and its smoothing (0x114EC0) on a stack buffer
void Spec_BandEnergies(X86Context& c) {
    c.esp = c.esp - 0x5A4u;  // 00105700 sub esp, 0x5A4
    c.edx = c.edi;  // 00105706 mov edx, edi
    c.eax = c.esp + 0x4u;  // 00105708 lea eax, [esp+0x04]
    CallAt(c, 0x00105630, 0x00105711);  // 0010570C call 0x00105630
    c.eax = R32(0x8C4324u);  // 00105711 mov eax, [0x008C4324]
    c.ecx = R32(0x8C4320u);  // 00105716 mov ecx, [0x008C4320]
    Push(c, c.eax);  // 0010571C push eax
    Push(c, c.ecx);  // 0010571D push ecx
    c.ecx = R32(c.esp + 0x5B4u);  // 0010571E mov ecx, [esp+0x5B4]
    Push(c, 0x7F3FD8u);  // 00105725 push 0x7F3FD8
    Push(c, 0x8u);  // 0010572A push 0x08
    c.edx = c.esp + 0x1A8u;  // 0010572C lea edx, [esp+0x1A8]
    Push(c, c.edx);  // 00105733 push edx
    Push(c, c.edi);  // 00105734 push edi
    c.eax = c.esp + 0x1Cu;  // 00105735 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00105739 push eax
    Push(c, c.ecx);  // 0010573A push ecx
    CallAt(c, 0x00115100, 0x00105740);  // 0010573B call 0x00115100
    x87_push(c, double(F(c.esp + 0x5C8u)));  // 00105740 fld [esp+0x5C8]
    { uint32_t ea = (uint32_t)(0x7F3FD0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00105747 fmul [0x007F3FD0]
    c.ecx = R32(c.esp + 0x5D0u);  // 0010574D mov ecx, [esp+0x5D0]
    c.edx = c.esi;  // 00105754 mov edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 00105756 sar edx, 0x01
    c.edx = 0u - c.edx;  // 00105758 neg edx
    W32(c.esp + 0x20u, c.edx);  // 0010575A mov [esp+0x20], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0010575E fild [esp+0x20]
    c.esp = c.esp + 0x18u;  // 00105762 add esp, 0x18
    c.eax = c.esp + 0x1A0u;  // 00105765 lea eax, [esp+0x1A0]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0010576C fmul st0, st1
    FstpF(c, c.esp + 0x4u);  // 0010576E fstp [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83ECF4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00105772 fmul [0x0083ECF4]
    FstpF(c, c.esp);  // 00105778 fstp [esp]
    Push(c, 0x8u);  // 0010577B push 0x08
    Push(c, c.eax);  // 0010577D push eax
    Push(c, c.esi);  // 0010577E push esi
    Push(c, c.ecx);  // 0010577F push ecx
    CallAt(c, 0x00114EC0, 0x00105785);  // 00105780 call 0x00114EC0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00105785 fstp st0
    c.esp = c.esp + 0x5BCu;  // 00105787 add esp, 0x5BC
    return Ret(c);  // 0010578D ret
}

// Spec_AnalyzeFrame (00105790): clears the buffers, normalizes the spectrum, works out the band energies and copies the result out (0x114C90)
void Spec_AnalyzeFrame(X86Context& c) {
    c.esp = c.esp - 0x280u;  // 00105790 sub esp, 0x280
    Push(c, c.ebx);  // 00105796 push ebx
    c.ebx = R32(c.esp + 0x298u);  // 00105797 mov ebx, [esp+0x298]
    Push(c, c.ebp);  // 0010579E push ebp
    Push(c, c.esi);  // 0010579F push esi
    c.esi = R32(c.esp + 0x29Cu);  // 001057A0 mov esi, [esp+0x29C]
    Push(c, c.edi);  // 001057A7 push edi
    c.ebp = c.ebx + c.ebx * 1;  // 001057A8 lea ebp, [ebx+ebx*1]
    c.eax = 0u;  // 001057AB xor eax, eax
    c.ecx = c.ebp;  // 001057AD mov ecx, ebp
    c.edi = c.esp + 0x10u;  // 001057AF lea edi, [esp+0x10]
    x86_rep_stos(c, kernel::g_base, 4);  // 001057B3 rep stosd
    c.edi = R32(c.esp + 0x294u);  // 001057B5 mov edi, [esp+0x294]
    CallAt(c, 0x00105680, 0x001057C1);  // 001057BC call 0x00105680
    c.ecx = R32(c.esp + 0x298u);  // 001057C1 mov ecx, [esp+0x298]
    c.eax = c.esp + 0x10u;  // 001057C8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 001057CC push eax
    Push(c, c.edi);  // 001057CD push edi
    c.edi = R32(c.esp + 0x2A8u);  // 001057CE mov edi, [esp+0x2A8]
    Push(c, c.ecx);  // 001057D5 push ecx
    c.ecx = R32(c.esp + 0x2A8u);  // 001057D6 mov ecx, [esp+0x2A8]
    c.esi = c.ebp;  // 001057DD mov esi, ebp
    CallAt(c, 0x00105700, 0x001057E4);  // 001057DF call 0x00105700
    c.edx = R32(c.esp + 0x2B4u);  // 001057E4 mov edx, [esp+0x2B4]
    c.esi = c.ebx * 4;  // 001057EB lea esi, [ebx*4]
    c.ecx = c.esi;  // 001057F2 mov ecx, esi
    c.ebp = c.ecx;  // 001057F4 mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 001057F6 shr ecx, 0x02
    c.eax = 0u;  // 001057F9 xor eax, eax
    c.edi = c.edx;  // 001057FB mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 001057FD rep stosd
    c.ecx = c.ebp;  // 001057FF mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 00105801 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00105804 rep stosb
    c.edi = R32(c.esp + 0x2B8u);  // 00105806 mov edi, [esp+0x2B8]
    Push(c, c.edx);  // 0010580D push edx
    c.eax = uint32_t(int32_t(int16_t((c.ebx & 0xFFFF))));  // 0010580E movsx eax, bx
    Push(c, c.eax);  // 00105811 push eax
    Push(c, c.eax);  // 00105812 push eax
    c.edx = c.esp + 0x28u;  // 00105813 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00105817 push edx
    Push(c, c.edi);  // 00105818 push edi
    CallAt(c, 0x00114C90, 0x0010581E);  // 00105819 call 0x00114C90
    c.ecx = c.esi;  // 0010581E mov ecx, esi
    c.eax = c.ecx;  // 00105820 mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 00105822 shr ecx, 0x02
    c.esi = c.esp + c.esi * 1 + 0x30u;  // 00105825 lea esi, [esp+esi*1+0x30]
    x86_rep_movs(c, kernel::g_base, 4);  // 00105829 rep movsd
    c.esp = c.esp + 0x20u;  // 0010582B add esp, 0x20
    c.ecx = c.eax;  // 0010582E mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 00105830 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00105833 rep movsb
    c.edi = Pop(c);  // 00105835 pop edi
    c.esi = Pop(c);  // 00105836 pop esi
    c.ebp = Pop(c);  // 00105837 pop ebp
    c.ebx = Pop(c);  // 00105838 pop ebx
    c.esp = c.esp + 0x280u;  // 00105839 add esp, 0x280
    return Ret(c);  // 0010583F ret
}

// Mem_TouchRange (00109A40): reads one byte per 32 byte line of a range, a page at a time, to bring it into the cache
void Mem_TouchRange(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00109A40 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00109A44 mov ecx, [esp+0x08]
    if (c.ecx == 0) goto loc_00109A83;  // 00109A4A jz 0x00109A83
loc_00109A4C:
    ua = c.ecx; ub = 0x1000u;
    c.ecx = c.ecx - 0x1000u;  // 00109A4C sub ecx, 0x1000
    if (int32_t(ua) <= int32_t(ub)) goto loc_00109A6C;  // 00109A52 jle 0x00109A6C
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00109A54 mov dl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.eax + 0xFFFu)));  // 00109A56 mov dl, byte ptr [eax+0xFFF]
    c.edx = 0x80u;  // 00109A5C mov edx, 0x80
loc_00109A61:
    c.eax = c.eax + 0x20u;  // 00109A64 add eax, 0x20
    c.edx = c.edx - 1u;  // 00109A67 dec edx
    if (c.edx != 0) goto loc_00109A61;  // 00109A68 jnz 0x00109A61
    goto loc_00109A4C;  // 00109A6A jmp 0x00109A4C
loc_00109A6C:
    c.ecx = c.ecx + 0x1000u;  // 00109A6C add ecx, 0x1000
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00109A72 mov dl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1 - 0x1u)));  // 00109A74 mov dl, byte ptr [ecx+eax*1-0x01]
loc_00109A78:
    c.eax = c.eax + 0x20u;  // 00109A7B add eax, 0x20
    ua = c.ecx; ub = 0x20u;
    c.ecx = c.ecx - 0x20u;  // 00109A7E sub ecx, 0x20
    if (int32_t(ua) > int32_t(ub)) goto loc_00109A78;  // 00109A81 jnle 0x00109A78
loc_00109A83:
    return Ret(c);  // 00109A83 ret
}

// FFT_BitReverseSwapSSE (0010C0F0): swaps pairs of complex values by an index pair list (bit reversal), with SSE moves when the buffer is 8 byte aligned
void FFT_BitReverseSwapSSE(X86Context& c) {
    Push(c, c.ebx);  // 0010C0F0 push ebx
    Push(c, c.esi);  // 0010C0F1 push esi
    Push(c, c.edi);  // 0010C0F2 push edi
    Push(c, c.ebp);  // 0010C0F3 push ebp
    c.edi = R32(c.esp + 0x14u);  // 0010C0F4 mov edi, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 0010C0F8 mov ecx, [esp+0x18]
    c.ebp = R32(c.esp + 0x1Cu);  // 0010C0FC mov ebp, [esp+0x1C]
    if (int32_t(c.ecx) < int32_t(0x4u)) goto loc_0010C1CD;  // 0010C103 jl 0x0010C1CD
    c.esi = c.edi + c.ecx * 2;  // 0010C109 lea esi, [edi+ecx*2]
    c.ecx = R32(c.ebp);  // 0010C10C mov ecx, [ebp]
    c.edx = R32(c.ebp + 0x4u);  // 0010C10F mov edx, [ebp+0x04]
    c.ebp = c.ebp + 0x8u;  // 0010C112 add ebp, 0x08
    if (c.ecx == 0) goto loc_0010C1B5;  // 0010C117 jz 0x0010C1B5
    if ((c.edi & 0x7u) != 0) goto loc_0010C170;  // 0010C123 jnz 0x0010C170
    c.esp = c.esp;  // 0010C125 lea esp, [esp]
    c.esp = c.esp;  // 0010C12C lea esp, [esp]
loc_0010C130:
    { uint32_t ea = (uint32_t)(c.edi + c.ecx * 2u); c.xmm[0].q[0] = kernel::G<uint64_t>(ea); }  // 0010C130 movlps xmm0, [edi+ecx*2]
    { uint32_t ea = (uint32_t)(c.esi + c.ecx * 2u); c.xmm[1].q[0] = kernel::G<uint64_t>(ea); }  // 0010C134 movlps xmm1, [esi+ecx*2]
    { uint32_t ea = (uint32_t)(c.edi + c.edx * 2u); c.xmm[2].q[0] = kernel::G<uint64_t>(ea); }  // 0010C138 movlps xmm2, [edi+edx*2]
    { uint32_t ea = (uint32_t)(c.esi + c.edx * 2u); c.xmm[3].q[0] = kernel::G<uint64_t>(ea); }  // 0010C13C movlps xmm3, [esi+edx*2]
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = b.u[0]; c.xmm[0].u[2] = a.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 0010C140 unpcklps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esi + c.edx * 2u); kernel::G<uint64_t>(ea) = c.xmm[0].q[1]; }  // 0010C143 movhps qword ptr [esi+edx*2], xmm0
    { uint32_t ea = (uint32_t)(c.edi + c.edx * 2u); kernel::G<uint64_t>(ea) = c.xmm[0].q[0]; }  // 0010C147 movlps [edi+edx*2], xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = b.u[0]; c.xmm[2].u[2] = a.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0010C14B unpcklps xmm2, xmm3
    { uint32_t ea = (uint32_t)(c.esi + c.ecx * 2u); kernel::G<uint64_t>(ea) = c.xmm[2].q[1]; }  // 0010C14E movhps qword ptr [esi+ecx*2], xmm2
    { uint32_t ea = (uint32_t)(c.edi + c.ecx * 2u); kernel::G<uint64_t>(ea) = c.xmm[2].q[0]; }  // 0010C152 movlps [edi+ecx*2], xmm2
    c.ecx = R32(c.ebp);  // 0010C156 mov ecx, [ebp]
    c.edx = R32(c.ebp + 0x4u);  // 0010C159 mov edx, [ebp+0x04]
    c.ebp = c.ebp + 0x8u;  // 0010C15C add ebp, 0x08
    if (c.ecx != 0) goto loc_0010C130;  // 0010C161 jnz 0x0010C130
    goto loc_0010C1B5;  // 0010C163 jmp 0x0010C1B5
loc_0010C170:
    c.eax = R32(c.edi + c.ecx * 2);  // 0010C170 mov eax, [edi+ecx*2]
    c.ebx = R32(c.edi + c.edx * 2);  // 0010C173 mov ebx, [edi+edx*2]
    W32(c.edi + c.edx * 2, c.eax);  // 0010C176 mov [edi+edx*2], eax
    W32(c.edi + c.ecx * 2, c.ebx);  // 0010C179 mov [edi+ecx*2], ebx
    c.eax = R32(c.edi + c.ecx * 2 + 0x4u);  // 0010C17C mov eax, [edi+ecx*2+0x04]
    c.ebx = R32(c.esi + c.edx * 2);  // 0010C180 mov ebx, [esi+edx*2]
    W32(c.esi + c.edx * 2, c.eax);  // 0010C183 mov [esi+edx*2], eax
    W32(c.edi + c.ecx * 2 + 0x4u, c.ebx);  // 0010C186 mov [edi+ecx*2+0x04], ebx
    c.eax = R32(c.esi + c.ecx * 2);  // 0010C18A mov eax, [esi+ecx*2]
    c.ebx = R32(c.edi + c.edx * 2 + 0x4u);  // 0010C18D mov ebx, [edi+edx*2+0x04]
    W32(c.edi + c.edx * 2 + 0x4u, c.eax);  // 0010C191 mov [edi+edx*2+0x04], eax
    W32(c.esi + c.ecx * 2, c.ebx);  // 0010C195 mov [esi+ecx*2], ebx
    c.eax = R32(c.esi + c.ecx * 2 + 0x4u);  // 0010C198 mov eax, [esi+ecx*2+0x04]
    c.ebx = R32(c.esi + c.edx * 2 + 0x4u);  // 0010C19C mov ebx, [esi+edx*2+0x04]
    W32(c.esi + c.edx * 2 + 0x4u, c.eax);  // 0010C1A0 mov [esi+edx*2+0x04], eax
    W32(c.esi + c.ecx * 2 + 0x4u, c.ebx);  // 0010C1A4 mov [esi+ecx*2+0x04], ebx
    c.ecx = R32(c.ebp);  // 0010C1A8 mov ecx, [ebp]
    c.edx = R32(c.ebp + 0x4u);  // 0010C1AB mov edx, [ebp+0x04]
    c.ebp = c.ebp + 0x8u;  // 0010C1AE add ebp, 0x08
    if (c.ecx != 0) goto loc_0010C170;  // 0010C1B3 jnz 0x0010C170
loc_0010C1B5:
    c.eax = R32(c.edi + c.ecx * 2 + 0x4u);  // 0010C1B5 mov eax, [edi+ecx*2+0x04]
    c.ebx = R32(c.esi + c.ecx * 2);  // 0010C1B9 mov ebx, [esi+ecx*2]
    W32(c.esi + c.ecx * 2, c.eax);  // 0010C1BC mov [esi+ecx*2], eax
    W32(c.edi + c.ecx * 2 + 0x4u, c.ebx);  // 0010C1BF mov [edi+ecx*2+0x04], ebx
    c.ecx = R32(c.ebp - 0x4u);  // 0010C1C3 mov ecx, [ebp-0x04]
    c.ebp = c.ebp + 0x4u;  // 0010C1C6 add ebp, 0x04
    if (c.ecx != 0) goto loc_0010C1B5;  // 0010C1CB jnz 0x0010C1B5
loc_0010C1CD:
    c.ebp = Pop(c);  // 0010C1CD pop ebp
    c.edi = Pop(c);  // 0010C1CE pop edi
    c.esi = Pop(c);  // 0010C1CF pop esi
    c.ebx = Pop(c);  // 0010C1D0 pop ebx
    return Ret(c);  // 0010C1D1 ret
}

// FFT_BitReverseCopy (0010CC70): copies complex values into a second buffer by an index pair list (bit reversal); short lengths copied directly
void FFT_BitReverseCopy(X86Context& c) {
    Push(c, c.ebx);  // 0010CC70 push ebx
    Push(c, c.esi);  // 0010CC71 push esi
    Push(c, c.edi);  // 0010CC72 push edi
    Push(c, c.ebp);  // 0010CC73 push ebp
    c.edi = R32(c.esp + 0x14u);  // 0010CC74 mov edi, [esp+0x14]
    c.ecx = R32(c.esp + 0x1Cu);  // 0010CC78 mov ecx, [esp+0x1C]
    c.ebx = R32(c.esp + 0x18u);  // 0010CC7C mov ebx, [esp+0x18]
    c.ebp = R32(c.esp + 0x20u);  // 0010CC80 mov ebp, [esp+0x20]
    c.esi = c.edi + c.ecx * 2;  // 0010CC84 lea esi, [edi+ecx*2]
    c.eax = c.ebx + c.ecx * 2;  // 0010CC87 lea eax, [ebx+ecx*2]
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_0010CD0D;  // 0010CC8D jl 0x0010CD0D
    c.ecx = R32(c.ebp);  // 0010CC93 mov ecx, [ebp]
    c.edx = R32(c.ebp + 0x4u);  // 0010CC96 mov edx, [ebp+0x04]
    c.ebp = c.ebp + 0x8u;  // 0010CC99 add ebp, 0x08
    if (c.ecx == 0) goto loc_0010CCE5;  // 0010CC9E jz 0x0010CCE5
loc_0010CCA0:
    x87_push(c, double(F(c.edi + c.ecx * 2u)));  // 0010CCA0 fld [edi+ecx*2]
    FstpF(c, c.ebx + c.edx * 2u);  // 0010CCA3 fstp [ebx+edx*2]
    x87_push(c, double(F(c.edi + c.edx * 2u)));  // 0010CCA6 fld [edi+edx*2]
    FstpF(c, c.ebx + c.ecx * 2u);  // 0010CCA9 fstp [ebx+ecx*2]
    x87_push(c, double(F(c.esi + c.ecx * 2u)));  // 0010CCAC fld [esi+ecx*2]
    FstpF(c, c.ebx + c.edx * 2u + 0x4u);  // 0010CCAF fstp [ebx+edx*2+0x04]
    x87_push(c, double(F(c.esi + c.edx * 2u)));  // 0010CCB3 fld [esi+edx*2]
    FstpF(c, c.ebx + c.ecx * 2u + 0x4u);  // 0010CCB6 fstp [ebx+ecx*2+0x04]
    x87_push(c, double(F(c.edi + c.ecx * 2u + 0x4u)));  // 0010CCBA fld [edi+ecx*2+0x04]
    FstpF(c, c.eax + c.edx * 2u);  // 0010CCBE fstp [eax+edx*2]
    x87_push(c, double(F(c.edi + c.edx * 2u + 0x4u)));  // 0010CCC1 fld [edi+edx*2+0x04]
    FstpF(c, c.eax + c.ecx * 2u);  // 0010CCC5 fstp [eax+ecx*2]
    x87_push(c, double(F(c.esi + c.ecx * 2u + 0x4u)));  // 0010CCC8 fld [esi+ecx*2+0x04]
    FstpF(c, c.eax + c.edx * 2u + 0x4u);  // 0010CCCC fstp [eax+edx*2+0x04]
    x87_push(c, double(F(c.esi + c.edx * 2u + 0x4u)));  // 0010CCD0 fld [esi+edx*2+0x04]
    FstpF(c, c.eax + c.ecx * 2u + 0x4u);  // 0010CCD4 fstp [eax+ecx*2+0x04]
    c.ecx = R32(c.ebp);  // 0010CCD8 mov ecx, [ebp]
    c.edx = R32(c.ebp + 0x4u);  // 0010CCDB mov edx, [ebp+0x04]
    c.ebp = c.ebp + 0x8u;  // 0010CCDE add ebp, 0x08
    if (c.ecx != 0) goto loc_0010CCA0;  // 0010CCE3 jnz 0x0010CCA0
loc_0010CCE5:
    x87_push(c, double(F(c.edi + c.ecx * 2u)));  // 0010CCE5 fld [edi+ecx*2]
    FstpF(c, c.ebx + c.ecx * 2u);  // 0010CCE8 fstp [ebx+ecx*2]
    x87_push(c, double(F(c.edi + c.ecx * 2u + 0x4u)));  // 0010CCEB fld [edi+ecx*2+0x04]
    FstpF(c, c.eax + c.ecx * 2u);  // 0010CCEF fstp [eax+ecx*2]
    x87_push(c, double(F(c.esi + c.ecx * 2u)));  // 0010CCF2 fld [esi+ecx*2]
    FstpF(c, c.ebx + c.ecx * 2u + 0x4u);  // 0010CCF5 fstp [ebx+ecx*2+0x04]
    x87_push(c, double(F(c.esi + c.ecx * 2u + 0x4u)));  // 0010CCF9 fld [esi+ecx*2+0x04]
    FstpF(c, c.eax + c.ecx * 2u + 0x4u);  // 0010CCFD fstp [eax+ecx*2+0x04]
    c.ecx = R32(c.ebp - 0x4u);  // 0010CD01 mov ecx, [ebp-0x04]
    c.ebp = c.ebp + 0x4u;  // 0010CD04 add ebp, 0x04
    if (c.ecx != 0) goto loc_0010CCE5;  // 0010CD09 jnz 0x0010CCE5
    goto loc_0010CD2A;  // 0010CD0B jmp 0x0010CD2A
loc_0010CD0D:
    x87_push(c, double(F(c.edi)));  // 0010CD0D fld [edi]
    FstpF(c, c.ebx);  // 0010CD0F fstp [ebx]
    x87_push(c, double(F(c.esi + c.ecx * 2u + 0xFFFFFFFCu)));  // 0010CD11 fld [esi+ecx*2-0x04]
    FstpF(c, c.eax + c.ecx * 2u + 0xFFFFFFFCu);  // 0010CD15 fstp [eax+ecx*2-0x04]
    if (int32_t(c.ecx) < int32_t(0x4u)) goto loc_0010CD2A;  // 0010CD1C jl 0x0010CD2A
    x87_push(c, double(F(c.edi + 0x4u)));  // 0010CD1E fld [edi+0x04]
    FstpF(c, c.ebx + 0x8u);  // 0010CD21 fstp [ebx+0x08]
    x87_push(c, double(F(c.edi + 0x8u)));  // 0010CD24 fld [edi+0x08]
    FstpF(c, c.ebx + 0x4u);  // 0010CD27 fstp [ebx+0x04]
loc_0010CD2A:
    c.ebp = Pop(c);  // 0010CD2A pop ebp
    c.edi = Pop(c);  // 0010CD2B pop edi
    c.esi = Pop(c);  // 0010CD2C pop esi
    c.ebx = Pop(c);  // 0010CD2D pop ebx
    return Ret(c);  // 0010CD2E ret
}

// Spec_GeometricRamp (00114060): multiplies an array by successive powers of a ratio, four at a time then the rest
void Spec_GeometricRamp(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    x87_push(c, double(F(0x83EB20u)));  // 00114060 fld [0x0083EB20]
    c.ecx = R32(c.esp + 0x8u);  // 00114066 mov ecx, [esp+0x08]
    Push(c, c.esi);  // 0011406A push esi
    c.esi = R32(c.esp + 0x10u);  // 0011406B mov esi, [esp+0x10]
    c.eax = c.esi + 0x1u;  // 0011406F lea eax, [esi+0x01]
    Push(c, c.edi);  // 00114072 push edi
    c.edi = 0u;  // 00114073 xor edi, edi
    ua = c.eax; ub = 0x4u;
    c.eax = R32(c.esp + 0xCu);  // 00114078 mov eax, [esp+0x0C]
    if (int32_t(ua) < int32_t(ub)) goto loc_001140C9;  // 0011407C jl 0x001140C9
    c.edx = c.esi + 0x1u;  // 0011407E lea edx, [esi+0x01]
    c.edx = c.edx >> 2u;  // 00114081 shr edx, 0x02
    c.edi = c.edx * 4;  // 00114084 lea edi, [edx*4]
    goto loc_00114090;  // 0011408B jmp 0x00114090
loc_00114090:
    { double v = ST(c, 0); x87_push(c, v); }  // 00114090 fld st0
    c.eax = c.eax + 0x10u;  // 00114092 add eax, 0x10
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00114095 fmul [eax-0x10]
    c.ecx = c.ecx + 0x10u;  // 00114098 add ecx, 0x10
    c.edx = c.edx - 1u;  // 0011409B dec edx
    ua = c.edx;
    FstpF(c, c.ecx + 0xFFFFFFF0u);  // 0011409C fstp [ecx-0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0011409F fmul [esp+0x18]
    { double v = ST(c, 0); x87_push(c, v); }  // 001140A3 fld st0
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 001140A5 fmul [eax-0x0C]
    FstpF(c, c.ecx + 0xFFFFFFF4u);  // 001140A8 fstp [ecx-0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 001140AB fmul [esp+0x18]
    { double v = ST(c, 0); x87_push(c, v); }  // 001140AF fld st0
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 001140B1 fmul [eax-0x08]
    FstpF(c, c.ecx + 0xFFFFFFF8u);  // 001140B4 fstp [ecx-0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 001140B7 fmul [esp+0x18]
    { double v = ST(c, 0); x87_push(c, v); }  // 001140BB fld st0
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFFCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 001140BD fmul [eax-0x04]
    FstpF(c, c.ecx + 0xFFFFFFFCu);  // 001140C0 fstp [ecx-0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 001140C3 fmul [esp+0x18]
    if (ua != 0) goto loc_00114090;  // 001140C7 jnz 0x00114090
loc_001140C9:
    if (int32_t(c.edi) > int32_t(c.esi)) goto loc_001140E5;  // 001140CB jnle 0x001140E5
    c.esi = c.esi - c.edi;  // 001140CD sub esi, edi
    c.esi = c.esi + 1u;  // 001140CF inc esi
loc_001140D0:
    { double v = ST(c, 0); x87_push(c, v); }  // 001140D0 fld st0
    c.eax = c.eax + 0x4u;  // 001140D2 add eax, 0x04
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFFCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 001140D5 fmul [eax-0x04]
    c.ecx = c.ecx + 0x4u;  // 001140D8 add ecx, 0x04
    c.esi = c.esi - 1u;  // 001140DB dec esi
    ua = c.esi;
    FstpF(c, c.ecx + 0xFFFFFFFCu);  // 001140DC fstp [ecx-0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 001140DF fmul [esp+0x18]
    if (ua != 0) goto loc_001140D0;  // 001140E3 jnz 0x001140D0
loc_001140E5:
    c.edi = Pop(c);  // 001140E5 pop edi
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001140E6 fstp st0
    c.esi = Pop(c);  // 001140E8 pop esi
    return Ret(c);  // 001140E9 ret
}

// Spec_PowApprox (001146F0): a power curve approximation: the value scaled down by a factor until under a limit, then a quadratic of the rest times the scale
void Spec_PowApprox(X86Context& c) {
    x87_push(c, double(F(0x83EB20u)));  // 001146F0 fld [0x0083EB20]
    x87_push(c, double(F(c.esp + 0x4u)));  // 001146F6 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(0x7CE2F4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 001146FA fadd [0x007CE2F4]
    { uint32_t ea = (uint32_t)(0x83EBF8u); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); }  // 00114700 fcom [0x0083EBF8]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00114706 fnstsw ax
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x5u)) goto loc_0011472D;  // 0011470B jp 0x0011472D
    c.ecx = c.ecx;  // 0011470D lea ecx, [ecx]
loc_00114710:
    { uint32_t ea = (uint32_t)(0x83EB98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00114710 fmul [0x0083EB98]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00114716 fxch st1
    { uint32_t ea = (uint32_t)(0x7F4480u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00114718 fmul [0x007F4480]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0011471E fxch st1
    { uint32_t ea = (uint32_t)(0x83EBF8u); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); }  // 00114720 fcom [0x0083EBF8]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00114726 fnstsw ax
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x5u)) goto loc_00114710;  // 0011472B jnp 0x00114710
loc_0011472D:
    x87_push(c, double(F(0x7F447Cu)));  // 0011472D fld [0x007F447C]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00114733 fmul st0, st1
    { uint32_t ea = (uint32_t)(0x7F4478u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 00114735 fsubr [0x007F4478]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0011473B fmul st0, st1
    { uint32_t ea = (uint32_t)(0x7F4474u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0011473D fadd [0x007F4474]
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, (d * s)); x87_pop(c); }  // 00114743 fmulp st2, st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00114745 fstp st0
    return Ret(c);  // 00114747 ret
}

// Spec_FillNoise (00114750): fills an array with random floats from the Park-Miller generator (0x1199D0), scaled
void Spec_FillNoise(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00114750 push esi
    c.esi = R32(c.esp + 0x10u);  // 00114751 mov esi, [esp+0x10]
    Push(c, c.edi);  // 00114755 push edi
    c.edi = R32(c.esp + 0x10u);  // 00114756 mov edi, [esp+0x10]
    if (int32_t(c.esi) >= int32_t(c.edi)) goto loc_0011478A;  // 0011475C jnl 0x0011478A
    Push(c, c.ebx);  // 0011475E push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 0011475F mov ebx, [esp+0x1C]
    Push(c, c.ebp);  // 00114763 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00114764 mov ebp, [esp+0x14]
loc_00114768:
    Push(c, c.ebx);  // 00114768 push ebx
    CallAt(c, 0x001199D0, 0x0011476E);  // 00114769 call 0x001199D0
    W32(c.esp + 0x20u, c.eax);  // 0011476E mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00114772 fild [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00114776 add esp, 0x04
    c.esi = c.esi + 1u;  // 00114779 inc esi
    ua = c.esi; ub = c.edi;
    { uint32_t ea = (uint32_t)(0x7F4484u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0011477C fmul [0x007F4484]
    FstpF(c, c.ebp + c.esi * 4u + 0xFFFFFFFCu);  // 00114782 fstp [ebp+esi*4-0x04]
    if (int32_t(ua) < int32_t(ub)) goto loc_00114768;  // 00114786 jl 0x00114768
    c.ebp = Pop(c);  // 00114788 pop ebp
    c.ebx = Pop(c);  // 00114789 pop ebx
loc_0011478A:
    c.edi = Pop(c);  // 0011478A pop edi
    c.esi = Pop(c);  // 0011478B pop esi
    return Ret(c);  // 0011478C ret
}

// Spec_PiecewiseLog (00114C50): picks the segment (5 thresholds at 0x7F44A8), then half log2 plus the segment's offset minus a constant
void Spec_PiecewiseLog(X86Context& c) {
    Push(c, c.esi);  // 00114C50 push esi
    c.esi = 0u;  // 00114C51 xor esi, esi
loc_00114C53:
    x87_push(c, double(F(c.esp + 0x8u)));  // 00114C53 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esi * 4u + 0x7F44A8u); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00114C57 fcomp [esi*4+0x7F44A8]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00114C5E fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x41u) != 0) {  // 00114C63 jz 0x00114C6B
        c.esi = c.esi + 1u;  // 00114C65 inc esi
        if (int32_t(c.esi) < int32_t(0x5u)) goto loc_00114C53;  // 00114C69 jl 0x00114C53
    }
    c.eax = R32(c.esp + 0xCu);  // 00114C6B mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00114C6F push eax
    CallAt(c, 0x00104FF0, 0x00114C75);  // 00114C70 call 0x00104FF0
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00114C75 fmul [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 00114C7B add esp, 0x04
    { uint32_t ea = (uint32_t)(c.esi * 4u + 0x7F4490u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00114C7E fadd [esi*4+0x7F4490]
    c.esi = Pop(c);  // 00114C85 pop esi
    { uint32_t ea = (uint32_t)(0x7F44BCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00114C86 fsub [0x007F44BC]
    return Ret(c);  // 00114C8C ret
}

// Grid_LinearIndex (00117230): a linear index from one or two 16 bit coordinates and a stride (the larger first, signed), written as a word; 0x80010004 for other dimension counts
void Grid_LinearIndex(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00117230 push ebp
    c.ebp = c.esp;  // 00117231 mov ebp, esp
    ua = uint32_t(R16(c.ebp + 0x14u)); ub = 0x2u;
    Push(c, c.esi);  // 00117238 push esi
    Push(c, c.edi);  // 00117239 push edi
    if (ua == ub) {  // 0011723A jnz 0x001172BA
        c.eax = R32(c.ebp + 0xCu);  // 0011723C mov eax, [ebp+0x0C]
        SetLow16(c.ecx, uint32_t(R16(c.eax)));  // 0011723F mov cx, word ptr [eax]
        SetLow16(c.edx, uint32_t(R16(c.eax + 0x2u)));  // 00117242 mov dx, word ptr [eax+0x02]
        if ((c.ecx & 0xFFFF) != (c.edx & 0xFFFF)) {  // 00117249 jz 0x00117287
            c.eax = R32(c.ebp + 0x8u);  // 0011724B mov eax, [ebp+0x08]
            SetLow16(c.esi, uint32_t(R16(c.eax)));  // 0011724E mov si, word ptr [eax]
            SetLow16(c.edi, uint32_t(R16(c.eax + 0x2u)));  // 00117251 mov di, word ptr [eax+0x02]
            c.eax = 0u;  // 00117255 xor eax, eax
            c.eax = c.eax + 1u;  // 00117257 inc eax
            if (int16_t((c.esi & 0xFFFF)) < int16_t((c.edi & 0xFFFF))) {  // 0011725B jnl 0x00117272
                if (int16_t((c.ecx & 0xFFFF)) < 0) {  // 00117260 jnl 0x00117264
                    c.eax = 0u;  // 00117262 xor eax, eax
                }
                c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.ebp + 0x10u)));  // 00117264 imul eax, [ebp+0x10]
                c.eax = c.eax + c.esi;  // 00117268 add eax, esi
                c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.ebp + 0x10u)));  // 0011726A imul eax, [ebp+0x10]
                c.eax = c.eax + c.edi;  // 0011726E add eax, edi
                goto loc_001172D8;  // 00117270 jmp 0x001172D8
            }
            if (int16_t((c.edx & 0xFFFF)) < 0) {  // 00117275 jnl 0x00117279
                c.eax = 0u;  // 00117277 xor eax, eax
            }
            c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.ebp + 0x10u)));  // 00117279 imul eax, [ebp+0x10]
            c.eax = c.eax + c.edi;  // 0011727D add eax, edi
            c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.ebp + 0x10u)));  // 0011727F imul eax, [ebp+0x10]
            c.eax = c.eax + c.esi;  // 00117283 add eax, esi
            goto loc_001172D8;  // 00117285 jmp 0x001172D8
        }
        c.eax = 0u;  // 00117287 xor eax, eax
        c.eax = c.eax + 1u;  // 00117289 inc eax
        if (int16_t((c.ecx & 0xFFFF)) < 0) {  // 0011728D jnl 0x00117291
            c.eax = 0u;  // 0011728F xor eax, eax
        }
        c.edx = R32(c.ebp + 0x8u);  // 00117291 mov edx, [ebp+0x08]
        c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.ebp + 0x10u)));  // 00117294 imul eax, [ebp+0x10]
        c.ecx = 0u;  // 00117298 xor ecx, ecx
        SetLow16(c.ecx, uint32_t(R16(c.edx)));  // 0011729A mov cx, word ptr [edx]
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + 0x2u)))));  // 0011729D movsx edx, word ptr [edx+0x02]
        if (int16_t((c.ecx & 0xFFFF)) >= int16_t((c.edx & 0xFFFF))) {  // 001172A4 jl 0x001172B0
            c.eax = c.eax + c.ecx;  // 001172A6 add eax, ecx
            c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.ebp + 0x10u)));  // 001172A8 imul eax, [ebp+0x10]
            c.eax = c.eax + c.edx;  // 001172AC add eax, edx
            goto loc_001172D8;  // 001172AE jmp 0x001172D8
        }
        c.eax = c.eax + c.edx;  // 001172B0 add eax, edx
        c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.ebp + 0x10u)));  // 001172B2 imul eax, [ebp+0x10]
        c.eax = c.eax + c.ecx;  // 001172B6 add eax, ecx
        goto loc_001172D8;  // 001172B8 jmp 0x001172D8
    }
    c.eax = 0u;  // 001172BA xor eax, eax
    c.eax = c.eax + 1u;  // 001172BC inc eax
    if (uint32_t(R16(c.ebp + 0x14u)) != (c.eax & 0xFFFF)) goto loc_001172E2;  // 001172C1 jnz 0x001172E2
    c.ecx = R32(c.ebp + 0xCu);  // 001172C3 mov ecx, [ebp+0x0C]
    if (int16_t(uint32_t(R16(c.ecx))) < int16_t(0x0u)) {  // 001172CA jnl 0x001172CE
        c.eax = 0u;  // 001172CC xor eax, eax
    }
    c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.ebp + 0x10u)));  // 001172CE imul eax, [ebp+0x10]
    c.ecx = R32(c.ebp + 0x8u);  // 001172D2 mov ecx, [ebp+0x08]
    SetLow16(c.eax, (c.eax & 0xFFFF) + uint32_t(R16(c.ecx)));  // 001172D5 add ax, word ptr [ecx]
loc_001172D8:
    c.ecx = R32(c.ebp + 0x18u);  // 001172D8 mov ecx, [ebp+0x18]
    W16(c.ecx, uint16_t((c.eax & 0xFFFF)));  // 001172DB mov word ptr [ecx], ax
    c.eax = 0u;  // 001172DE xor eax, eax
    goto loc_001172E7;  // 001172E0 jmp 0x001172E7
loc_001172E2:
    c.eax = 0x80010004u;  // 001172E2 mov eax, 0x80010004
loc_001172E7:
    c.edi = Pop(c);  // 001172E7 pop edi
    c.esi = Pop(c);  // 001172E8 pop esi
    c.ebp = Pop(c);  // 001172E9 pop ebp
    return Ret(c);  // 001172EA ret
}

// Rand_ParkMiller (001199D0): the minimal standard generator: the seed times 16807 mod 2^31-1, stored and returned
void Rand_ParkMiller(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 001199D0 mov edx, [esp+0x04]
    c.ecx = R32(c.edx);  // 001199D4 mov ecx, [edx]
    c.eax = c.ecx;  // 001199D6 mov eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 16u);  // 001199D8 sar eax, 0x10
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x41A7u));  // 001199DB imul eax, eax, 0x41A7
    c.ecx = c.ecx & 0xFFFFu;  // 001199E1 and ecx, 0xFFFF
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x41A7u));  // 001199E7 imul ecx, ecx, 0x41A7
    Push(c, c.esi);  // 001199ED push esi
    c.esi = c.eax;  // 001199EE mov esi, eax
    c.esi = c.esi & 0x7FFFu;  // 001199F0 and esi, 0x7FFF
    c.esi = c.esi << 16u;  // 001199F6 shl esi, 0x10
    c.ecx = c.ecx + c.esi;  // 001199F9 add ecx, esi
    c.eax = c.eax >> 15u;  // 001199FB shr eax, 0x0F
    c.esi = c.ecx;  // 001199FE mov esi, ecx
    c.esi = c.esi >> 31u;  // 00119A00 shr esi, 0x1F
    c.eax = c.eax + c.esi;  // 00119A03 add eax, esi
    c.ecx = c.ecx & 0x7FFFFFFFu;  // 00119A05 and ecx, 0x7FFFFFFF
    c.eax = c.eax + c.ecx;  // 00119A0B add eax, ecx
    c.ecx = c.eax;  // 00119A0D mov ecx, eax
    c.eax = c.eax >> 31u;  // 00119A0F shr eax, 0x1F
    c.eax = c.eax + c.ecx;  // 00119A12 add eax, ecx
    c.eax = c.eax & 0x7FFFFFFFu;  // 00119A14 and eax, 0x7FFFFFFF
    W32(c.edx, c.eax);  // 00119A19 mov [edx], eax
    c.esi = Pop(c);  // 00119A1B pop esi
    return Ret(c);  // 00119A1C ret
}

// ScrObj_GetVec3_AB8 (00119AF0): a vector from the object's handle through the script interface (0x922AB8), copied to the result
void ScrObj_GetVec3_AB8(X86Context& c) {
    c.eax = R32(c.ecx);  // 00119AF0 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 00119AF2 sub esp, 0x0C
    Push(c, c.esi);  // 00119AF5 push esi
    Push(c, c.eax);  // 00119AF6 push eax
    c.ecx = c.esp + 0x8u;  // 00119AF7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00119AFB push ecx
    CallAt(c, R32(0x922AB8u), 0x00119B02);  // 00119AFC call [0x00922AB8]
    c.esi = R32(c.eax);  // 00119B02 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 00119B04 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 00119B08 mov edx, ecx
    W32(c.edx, c.esi);  // 00119B0A mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00119B0C mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00119B0F mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 00119B12 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00119B15 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 00119B18 mov [edx+0x08], eax
    c.eax = c.ecx;  // 00119B1B mov eax, ecx
    c.esi = Pop(c);  // 00119B1D pop esi
    c.esp = c.esp + 0xCu;  // 00119B1E add esp, 0x0C
    return Ret(c, 0x4);  // 00119B21 ret 0x04
}

// ScrObj_GetVec3_AC0 (00119B30): a vector from the object's handle through the script interface (0x922AC0), copied to the result
void ScrObj_GetVec3_AC0(X86Context& c) {
    c.eax = R32(c.ecx);  // 00119B30 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 00119B32 sub esp, 0x0C
    Push(c, c.esi);  // 00119B35 push esi
    Push(c, c.eax);  // 00119B36 push eax
    c.ecx = c.esp + 0x8u;  // 00119B37 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00119B3B push ecx
    CallAt(c, R32(0x922AC0u), 0x00119B42);  // 00119B3C call [0x00922AC0]
    c.esi = R32(c.eax);  // 00119B42 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 00119B44 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 00119B48 mov edx, ecx
    W32(c.edx, c.esi);  // 00119B4A mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00119B4C mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00119B4F mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 00119B52 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00119B55 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 00119B58 mov [edx+0x08], eax
    c.eax = c.ecx;  // 00119B5B mov eax, ecx
    c.esi = Pop(c);  // 00119B5D pop esi
    c.esp = c.esp + 0xCu;  // 00119B5E add esp, 0x0C
    return Ret(c, 0x4);  // 00119B61 ret 0x04
}

// ScrObj_GetVec3_AF0 (00119C50): a vector from the object's handle through the script interface (0x922AF0), copied to the result
void ScrObj_GetVec3_AF0(X86Context& c) {
    c.eax = R32(c.ecx);  // 00119C50 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 00119C52 sub esp, 0x0C
    Push(c, c.esi);  // 00119C55 push esi
    Push(c, c.eax);  // 00119C56 push eax
    c.ecx = c.esp + 0x8u;  // 00119C57 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00119C5B push ecx
    CallAt(c, R32(0x922AF0u), 0x00119C62);  // 00119C5C call [0x00922AF0]
    c.esi = R32(c.eax);  // 00119C62 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 00119C64 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 00119C68 mov edx, ecx
    W32(c.edx, c.esi);  // 00119C6A mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00119C6C mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00119C6F mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 00119C72 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00119C75 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 00119C78 mov [edx+0x08], eax
    c.eax = c.ecx;  // 00119C7B mov eax, ecx
    c.esi = Pop(c);  // 00119C7D pop esi
    c.esp = c.esp + 0xCu;  // 00119C7E add esp, 0x0C
    return Ret(c, 0x4);  // 00119C81 ret 0x04
}

// ScrObj_GetString_B18 (00119D00): a script string from the object's handle through the script interface (0x922B18), copied to the result
void ScrObj_GetString_B18(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119D00 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119D02 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119D0D push eax
    W32(c.fs_base, c.esp);  // 00119D0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119D15 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119D18 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119D1F mov eax, [ecx]
    Push(c, c.esi);  // 00119D21 push esi
    Push(c, c.eax);  // 00119D22 push eax
    c.ecx = c.esp + 0xCu;  // 00119D23 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119D27 push ecx
    CallAt(c, R32(0x922B18u), 0x00119D2E);  // 00119D28 call [0x00922B18]
    c.esp = c.esp + 0x8u;  // 00119D2E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119D31 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119D35 push eax
    c.ecx = c.esi;  // 00119D36 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119D38 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119D45);  // 00119D40 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x8u;  // 00119D45 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119D49 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119D51 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119D5B);  // 00119D56 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119D5B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119D5F mov eax, esi
    c.esi = Pop(c);  // 00119D61 pop esi
    W32(c.fs_base, c.ecx);  // 00119D62 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119D69 add esp, 0x14
    return Ret(c, 0x4);  // 00119D6C ret 0x04
}

// ScrObj_SetVec3_B24 (00119D70): passes a vector by value with the object's handle to the script interface (0x922B24)
void ScrObj_SetVec3_B24(X86Context& c) {
    c.ecx = R32(c.ecx);  // 00119D70 mov ecx, [ecx]
    Push(c, c.esi);  // 00119D72 push esi
    c.esi = R32(c.esp + 0x8u);  // 00119D73 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00119D77 push edi
    c.esp = c.esp - 0xCu;  // 00119D78 sub esp, 0x0C
    c.eax = c.esi;  // 00119D7B mov eax, esi
    c.edi = R32(c.eax);  // 00119D7D mov edi, [eax]
    c.edx = c.esp;  // 00119D7F mov edx, esp
    W32(c.edx, c.edi);  // 00119D81 mov [edx], edi
    c.edi = R32(c.eax + 0x4u);  // 00119D83 mov edi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00119D86 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.edi);  // 00119D89 mov [edx+0x04], edi
    Push(c, c.ecx);  // 00119D8C push ecx
    W32(c.edx + 0x8u, c.eax);  // 00119D8D mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x00119D96);  // 00119D90 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00119D96 add esp, 0x10
    c.edi = Pop(c);  // 00119D99 pop edi
    c.eax = c.esi;  // 00119D9A mov eax, esi
    c.esi = Pop(c);  // 00119D9C pop esi
    return Ret(c, 0x4);  // 00119D9D ret 0x04
}

// ScrObj_SetString_B54 (00119EC0): passes a copy of a script string with the object's handle to the script interface (0x922B54)
void ScrObj_SetString_B54(X86Context& c) {
    Push(c, c.ecx);  // 00119EC0 push ecx
    Push(c, c.esi);  // 00119EC1 push esi
    Push(c, c.edi);  // 00119EC2 push edi
    c.edi = R32(c.esp + 0x10u);  // 00119EC3 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 00119EC7 push ecx
    c.esi = c.ecx;  // 00119EC8 mov esi, ecx
    c.ecx = c.esp;  // 00119ECA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00119ECC mov [esp+0x0C], esp
    Push(c, c.edi);  // 00119ED0 push edi
    CallAt(c, 0x0011D5E0, 0x00119ED6);  // 00119ED1 call 0x0011D5E0   <<ScriptString_Copy
    c.eax = R32(c.esi);  // 00119ED6 mov eax, [esi]
    Push(c, c.eax);  // 00119ED8 push eax
    CallAt(c, R32(0x922B54u), 0x00119EDF);  // 00119ED9 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00119EDF add esp, 0x08
    c.eax = c.edi;  // 00119EE2 mov eax, edi
    c.edi = Pop(c);  // 00119EE4 pop edi
    c.esi = Pop(c);  // 00119EE5 pop esi
    c.ecx = Pop(c);  // 00119EE6 pop ecx
    return Ret(c, 0x4);  // 00119EE7 ret 0x04
}

// ScrObj_SetHandle_B8C (00119F60): passes a handle with the object's handle to the script interface (0x922B8C)
void ScrObj_SetHandle_B8C(X86Context& c) {
    c.ecx = R32(c.ecx);  // 00119F60 mov ecx, [ecx]
    Push(c, c.esi);  // 00119F62 push esi
    c.esi = R32(c.esp + 0x8u);  // 00119F63 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 00119F67 mov eax, [esi]
    Push(c, c.eax);  // 00119F69 push eax
    Push(c, c.ecx);  // 00119F6A push ecx
    CallAt(c, R32(0x922B8Cu), 0x00119F71);  // 00119F6B call [0x00922B8C]
    c.esp = c.esp + 0x8u;  // 00119F71 add esp, 0x08
    c.eax = c.esi;  // 00119F74 mov eax, esi
    c.esi = Pop(c);  // 00119F76 pop esi
    return Ret(c, 0x4);  // 00119F77 ret 0x04
}

// ScrObj_GetHandle_B90 (00119FA0): a handle from the object's handle through the script interface (0x922B90)
void ScrObj_GetHandle_B90(X86Context& c) {
    c.eax = R32(c.ecx);  // 00119FA0 mov eax, [ecx]
    Push(c, c.eax);  // 00119FA2 push eax
    CallAt(c, R32(0x922B90u), 0x00119FA9);  // 00119FA3 call [0x00922B90]
    c.ecx = R32(c.esp + 0x8u);  // 00119FA9 mov ecx, [esp+0x08]
    W32(c.ecx, c.eax);  // 00119FAD mov [ecx], eax
    c.esp = c.esp + 0x4u;  // 00119FAF add esp, 0x04
    c.eax = c.ecx;  // 00119FB2 mov eax, ecx
    return Ret(c, 0x4);  // 00119FB4 ret 0x04
}

// ScrObj_SetVec3_BA4 (00119FC0): passes a vector by value with the object's handle to the script interface (0x922BA4)
void ScrObj_SetVec3_BA4(X86Context& c) {
    c.ecx = R32(c.ecx);  // 00119FC0 mov ecx, [ecx]
    Push(c, c.esi);  // 00119FC2 push esi
    c.esi = R32(c.esp + 0x8u);  // 00119FC3 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00119FC7 push edi
    c.esp = c.esp - 0xCu;  // 00119FC8 sub esp, 0x0C
    c.eax = c.esi;  // 00119FCB mov eax, esi
    c.edi = R32(c.eax);  // 00119FCD mov edi, [eax]
    c.edx = c.esp;  // 00119FCF mov edx, esp
    W32(c.edx, c.edi);  // 00119FD1 mov [edx], edi
    c.edi = R32(c.eax + 0x4u);  // 00119FD3 mov edi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00119FD6 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.edi);  // 00119FD9 mov [edx+0x04], edi
    Push(c, c.ecx);  // 00119FDC push ecx
    W32(c.edx + 0x8u, c.eax);  // 00119FDD mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00119FE6);  // 00119FE0 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00119FE6 add esp, 0x10
    c.edi = Pop(c);  // 00119FE9 pop edi
    c.eax = c.esi;  // 00119FEA mov eax, esi
    c.esi = Pop(c);  // 00119FEC pop esi
    return Ret(c, 0x4);  // 00119FED ret 0x04
}

// ScrObj_SetString_C44 (0011A140): passes a copy of a script string with the object's handle to the script interface (0x922C44)
void ScrObj_SetString_C44(X86Context& c) {
    Push(c, c.ecx);  // 0011A140 push ecx
    Push(c, c.esi);  // 0011A141 push esi
    Push(c, c.edi);  // 0011A142 push edi
    c.edi = R32(c.esp + 0x10u);  // 0011A143 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 0011A147 push ecx
    c.esi = c.ecx;  // 0011A148 mov esi, ecx
    c.ecx = c.esp;  // 0011A14A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0011A14C mov [esp+0x0C], esp
    Push(c, c.edi);  // 0011A150 push edi
    CallAt(c, 0x0011D5E0, 0x0011A156);  // 0011A151 call 0x0011D5E0   <<ScriptString_Copy
    c.eax = R32(c.esi);  // 0011A156 mov eax, [esi]
    Push(c, c.eax);  // 0011A158 push eax
    CallAt(c, R32(0x922C44u), 0x0011A15F);  // 0011A159 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0011A15F add esp, 0x08
    c.eax = c.edi;  // 0011A162 mov eax, edi
    c.edi = Pop(c);  // 0011A164 pop edi
    c.esi = Pop(c);  // 0011A165 pop esi
    c.ecx = Pop(c);  // 0011A166 pop ecx
    return Ret(c, 0x4);  // 0011A167 ret 0x04
}

// ScrObj_SetHandle_D0C (0011A1E0): passes a handle with the object's handle to the script interface (0x922D0C)
void ScrObj_SetHandle_D0C(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011A1E0 mov ecx, [ecx]
    Push(c, c.esi);  // 0011A1E2 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011A1E3 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011A1E7 mov eax, [esi]
    Push(c, c.eax);  // 0011A1E9 push eax
    Push(c, c.ecx);  // 0011A1EA push ecx
    CallAt(c, R32(0x922D0Cu), 0x0011A1F1);  // 0011A1EB call [0x00922D0C]
    c.esp = c.esp + 0x8u;  // 0011A1F1 add esp, 0x08
    c.eax = c.esi;  // 0011A1F4 mov eax, esi
    c.esi = Pop(c);  // 0011A1F6 pop esi
    return Ret(c, 0x4);  // 0011A1F7 ret 0x04
}

// ScrObj_SetHandle_D14 (0011A200): passes a handle with the object's handle to the script interface (0x922D14)
void ScrObj_SetHandle_D14(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011A200 mov ecx, [ecx]
    Push(c, c.esi);  // 0011A202 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011A203 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011A207 mov eax, [esi]
    Push(c, c.eax);  // 0011A209 push eax
    Push(c, c.ecx);  // 0011A20A push ecx
    CallAt(c, R32(0x922D14u), 0x0011A211);  // 0011A20B call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 0011A211 add esp, 0x08
    c.eax = c.esi;  // 0011A214 mov eax, esi
    c.esi = Pop(c);  // 0011A216 pop esi
    return Ret(c, 0x4);  // 0011A217 ret 0x04
}

// ScrObj_SetHandle_D24 (0011A220): passes a handle with the object's handle to the script interface (0x922D24)
void ScrObj_SetHandle_D24(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011A220 mov ecx, [ecx]
    Push(c, c.esi);  // 0011A222 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011A223 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011A227 mov eax, [esi]
    Push(c, c.eax);  // 0011A229 push eax
    Push(c, c.ecx);  // 0011A22A push ecx
    CallAt(c, R32(0x922D24u), 0x0011A231);  // 0011A22B call [0x00922D24]
    c.esp = c.esp + 0x8u;  // 0011A231 add esp, 0x08
    c.eax = c.esi;  // 0011A234 mov eax, esi
    c.esi = Pop(c);  // 0011A236 pop esi
    return Ret(c, 0x4);  // 0011A237 ret 0x04
}

// ScrObj_SetString_D2C (0011A240): passes a copy of a script string with the object's handle to the script interface (0x922D2C)
void ScrObj_SetString_D2C(X86Context& c) {
    Push(c, c.ecx);  // 0011A240 push ecx
    Push(c, c.esi);  // 0011A241 push esi
    Push(c, c.edi);  // 0011A242 push edi
    c.edi = R32(c.esp + 0x10u);  // 0011A243 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 0011A247 push ecx
    c.esi = c.ecx;  // 0011A248 mov esi, ecx
    c.ecx = c.esp;  // 0011A24A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0011A24C mov [esp+0x0C], esp
    Push(c, c.edi);  // 0011A250 push edi
    CallAt(c, 0x0011D5E0, 0x0011A256);  // 0011A251 call 0x0011D5E0   <<ScriptString_Copy
    c.eax = R32(c.esi);  // 0011A256 mov eax, [esi]
    Push(c, c.eax);  // 0011A258 push eax
    CallAt(c, R32(0x922D2Cu), 0x0011A25F);  // 0011A259 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0011A25F add esp, 0x08
    c.eax = c.edi;  // 0011A262 mov eax, edi
    c.edi = Pop(c);  // 0011A264 pop edi
    c.esi = Pop(c);  // 0011A265 pop esi
    c.ecx = Pop(c);  // 0011A266 pop ecx
    return Ret(c, 0x4);  // 0011A267 ret 0x04
}

// ScrObj_SetHandle_D6C (0011A270): passes a handle with the object's handle to the script interface (0x922D6C)
void ScrObj_SetHandle_D6C(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011A270 mov ecx, [ecx]
    Push(c, c.esi);  // 0011A272 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011A273 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011A277 mov eax, [esi]
    Push(c, c.eax);  // 0011A279 push eax
    Push(c, c.ecx);  // 0011A27A push ecx
    CallAt(c, R32(0x922D6Cu), 0x0011A281);  // 0011A27B call [0x00922D6C]
    c.esp = c.esp + 0x8u;  // 0011A281 add esp, 0x08
    c.eax = c.esi;  // 0011A284 mov eax, esi
    c.esi = Pop(c);  // 0011A286 pop esi
    return Ret(c, 0x4);  // 0011A287 ret 0x04
}

// ScrObj_SetHandle_DF4 (0011A290): passes a handle with the object's handle to the script interface (0x922DF4)
void ScrObj_SetHandle_DF4(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011A290 mov ecx, [ecx]
    Push(c, c.esi);  // 0011A292 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011A293 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011A297 mov eax, [esi]
    Push(c, c.eax);  // 0011A299 push eax
    Push(c, c.ecx);  // 0011A29A push ecx
    CallAt(c, R32(0x922DF4u), 0x0011A2A1);  // 0011A29B call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 0011A2A1 add esp, 0x08
    c.eax = c.esi;  // 0011A2A4 mov eax, esi
    c.esi = Pop(c);  // 0011A2A6 pop esi
    return Ret(c, 0x4);  // 0011A2A7 ret 0x04
}

// ScrIface_Free (0011A2B0): tail jump to the script interface's free (0x92292C)
void ScrIface_Free(X86Context& c) {
    return Jump(c, R32(0x92292Cu));  // 0011A2B0 jmp [0x0092292C]
}

// AeThreadFunctor_DeletingDtor (0011A2C0): AeThreadFunctor's destructor (vtable 0x7F48D4), freed when the flag asks
void AeThreadFunctor_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 0011A2C5 push esi
    c.esi = c.ecx;  // 0011A2C6 mov esi, ecx
    W32(c.esi, 0x7F48D4u);  // 0011A2C8 mov dword ptr [esi], 0x7F48D4
    if ((ua & ub) != 0) {  // 0011A2CE jz 0x0011A2DA
        Push(c, c.esi);  // 0011A2D0 push esi
        CallAt(c, R32(0x92292Cu), 0x0011A2D7);  // 0011A2D1 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0011A2D7 add esp, 0x04
    }
    c.eax = c.esi;  // 0011A2DA mov eax, esi
    c.esi = Pop(c);  // 0011A2DC pop esi
    return Ret(c, 0x4);  // 0011A2DD ret 0x04
}

// ScrIface_Call1CC (0011A310): the script interface's 0x9221CC with two arguments and two zeros, the result stored (0 when none)
void ScrIface_Call1CC(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 0011A310 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0011A314 mov ecx, [esp+0x08]
    Push(c, 0x0u);  // 0011A318 push 0x00
    Push(c, 0x0u);  // 0011A31A push 0x00
    Push(c, c.eax);  // 0011A31C push eax
    Push(c, c.ecx);  // 0011A31D push ecx
    CallAt(c, R32(0x9221CCu), 0x0011A324);  // 0011A31E call [0x009221CC]
    c.ecx = c.eax;  // 0011A324 mov ecx, eax
    c.eax = R32(c.esp + 0x14u);  // 0011A326 mov eax, [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0011A32A add esp, 0x10
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.eax, c.ecx);  // 0011A330 mov [eax], ecx
    if (ua == ub) {  // 0011A332 jnz 0x0011A33A
        W32(c.eax, 0x0u);  // 0011A334 mov dword ptr [eax], 0x00
    }
    return Ret(c);  // 0011A33A ret
}

// ScrIface_Call1D0 (0011A340): the script interface's 0x9221D0 with two arguments and two zeros, the result stored
void ScrIface_Call1D0(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0011A340 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0011A344 mov ecx, [esp+0x08]
    Push(c, 0x0u);  // 0011A348 push 0x00
    Push(c, 0x0u);  // 0011A34A push 0x00
    Push(c, c.eax);  // 0011A34C push eax
    Push(c, c.ecx);  // 0011A34D push ecx
    CallAt(c, R32(0x9221D0u), 0x0011A354);  // 0011A34E call [0x009221D0]
    c.ecx = R32(c.esp + 0x14u);  // 0011A354 mov ecx, [esp+0x14]
    W32(c.ecx, c.eax);  // 0011A358 mov [ecx], eax
    c.esp = c.esp + 0x10u;  // 0011A35A add esp, 0x10
    c.eax = c.ecx;  // 0011A35D mov eax, ecx
    return Ret(c);  // 0011A35F ret
}

// ScrIface_Call2FC (0011A360): the script interface's 0x9222FC with six arguments, the result stored
void ScrIface_Call2FC(X86Context& c) {
    c.eax = R32(c.esp + 0x1Cu);  // 0011A360 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 0011A364 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 0011A368 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0011A36C push eax
    c.eax = R32(c.esp + 0x14u);  // 0011A36D mov eax, [esp+0x14]
    Push(c, c.ecx);  // 0011A371 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0011A372 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 0011A376 push edx
    c.edx = R32(c.esp + 0x14u);  // 0011A377 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0011A37B push eax
    Push(c, c.ecx);  // 0011A37C push ecx
    Push(c, c.edx);  // 0011A37D push edx
    CallAt(c, R32(0x9222FCu), 0x0011A384);  // 0011A37E call [0x009222FC]
    c.ecx = R32(c.esp + 0x1Cu);  // 0011A384 mov ecx, [esp+0x1C]
    W32(c.ecx, c.eax);  // 0011A388 mov [ecx], eax
    c.esp = c.esp + 0x18u;  // 0011A38A add esp, 0x18
    c.eax = c.ecx;  // 0011A38D mov eax, ecx
    return Ret(c);  // 0011A38F ret
}

// ScrIface_Jump4FC (0011A3E0): tail jump to the script interface's 0x9224FC with the two handles read through their pointers
void ScrIface_Jump4FC(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011A3E0 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0011A3E4 mov edx, [esp+0x04]
    c.ecx = R32(c.eax);  // 0011A3E8 mov ecx, [eax]
    c.eax = R32(c.edx);  // 0011A3EA mov eax, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0011A3EC mov [esp+0x08], ecx
    W32(c.esp + 0x4u, c.eax);  // 0011A3F0 mov [esp+0x04], eax
    return Jump(c, R32(0x9224FCu));  // 0011A3F4 jmp [0x009224FC]
}

// ScrIface_Call520 (0011A400): the script interface's 0x922520 with a handle and a value, the result stored
void ScrIface_Call520(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 0011A400 mov ecx, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 0011A404 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 0011A408 mov eax, [eax]
    Push(c, c.ecx);  // 0011A40A push ecx
    Push(c, c.eax);  // 0011A40B push eax
    CallAt(c, R32(0x922520u), 0x0011A412);  // 0011A40C call [0x00922520]
    c.ecx = R32(c.esp + 0xCu);  // 0011A412 mov ecx, [esp+0x0C]
    W32(c.ecx, c.eax);  // 0011A416 mov [ecx], eax
    c.esp = c.esp + 0x8u;  // 0011A418 add esp, 0x08
    c.eax = c.ecx;  // 0011A41B mov eax, ecx
    return Ret(c);  // 0011A41D ret
}

// ScrIface_Call52C (0011A420): the script interface's 0x92252C with two handles, the result stored
void ScrIface_Call52C(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0011A420 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 0011A424 mov eax, [eax]
    c.ecx = R32(c.esp + 0x8u);  // 0011A426 mov ecx, [esp+0x08]
    c.ecx = R32(c.ecx);  // 0011A42A mov ecx, [ecx]
    Push(c, c.eax);  // 0011A42C push eax
    Push(c, c.ecx);  // 0011A42D push ecx
    CallAt(c, R32(0x92252Cu), 0x0011A434);  // 0011A42E call [0x0092252C]
    c.ecx = R32(c.esp + 0xCu);  // 0011A434 mov ecx, [esp+0x0C]
    W32(c.ecx, c.eax);  // 0011A438 mov [ecx], eax
    c.esp = c.esp + 0x8u;  // 0011A43A add esp, 0x08
    c.eax = c.ecx;  // 0011A43D mov eax, ecx
    return Ret(c);  // 0011A43F ret
}

// ScrIface_Jump530 (0011A440): tail jump to the script interface's 0x922530 with the two handles read through their pointers
void ScrIface_Jump530(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011A440 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0011A444 mov ecx, [esp+0x04]
    c.eax = R32(c.eax);  // 0011A448 mov eax, [eax]
    c.ecx = R32(c.ecx);  // 0011A44A mov ecx, [ecx]
    W32(c.esp + 0x8u, c.eax);  // 0011A44C mov [esp+0x08], eax
    W32(c.esp + 0x4u, c.ecx);  // 0011A450 mov [esp+0x04], ecx
    return Jump(c, R32(0x922530u));  // 0011A454 jmp [0x00922530]
}

// ScrIface_Call5E4 (0011A460): the script interface's 0x9225E4 with two handles, four arguments and a 1
void ScrIface_Call5E4(X86Context& c) {
    c.eax = R32(c.esp + 0x1Cu);  // 0011A460 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 0011A464 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 0011A468 mov edx, [esp+0x14]
    Push(c, 0x1u);  // 0011A46C push 0x01
    Push(c, c.eax);  // 0011A46E push eax
    c.eax = R32(c.esp + 0x18u);  // 0011A46F mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0011A473 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0011A474 mov ecx, [esp+0x18]
    Push(c, c.edx);  // 0011A478 push edx
    c.edx = R32(c.esp + 0x18u);  // 0011A479 mov edx, [esp+0x18]
    Push(c, c.eax);  // 0011A47D push eax
    c.eax = R32(c.edx);  // 0011A47E mov eax, [edx]
    Push(c, c.ecx);  // 0011A480 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0011A481 mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx);  // 0011A485 mov edx, [ecx]
    Push(c, c.eax);  // 0011A487 push eax
    Push(c, c.edx);  // 0011A488 push edx
    CallAt(c, R32(0x9225E4u), 0x0011A48F);  // 0011A489 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 0011A48F add esp, 0x20
    return Ret(c);  // 0011A492 ret
}

// ScrIface_GetVec3_61C (0011A4A0): a vector (preset to the undefined float) from the script interface's 0x92261C, copied to the result
void ScrIface_GetVec3_61C(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0011A4A0 sub esp, 0x0C
    c.eax = R32(c.esp + 0x18u);  // 0011A4A3 mov eax, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 0011A4A7 mov edx, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 0011A4AB movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0011A4B3 push eax
    c.eax = R32(c.edx);  // 0011A4B4 mov eax, [edx]
    c.ecx = c.esp + 0x4u;  // 0011A4B6 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011A4BA push ecx
    Push(c, c.eax);  // 0011A4BB push eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0011A4BC movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0011A4C2 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0011A4C8 movss [esp+0x14], xmm0
    CallAt(c, R32(0x92261Cu), 0x0011A4D4);  // 0011A4CE call [0x0092261C]
    c.eax = R32(c.esp + 0x1Cu);  // 0011A4D4 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0xCu);  // 0011A4D8 mov edx, [esp+0x0C]
    c.ecx = c.eax;  // 0011A4DC mov ecx, eax
    W32(c.ecx, c.edx);  // 0011A4DE mov [ecx], edx
    c.edx = R32(c.esp + 0x10u);  // 0011A4E0 mov edx, [esp+0x10]
    W32(c.ecx + 0x4u, c.edx);  // 0011A4E4 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x14u);  // 0011A4E7 mov edx, [esp+0x14]
    W32(c.ecx + 0x8u, c.edx);  // 0011A4EB mov [ecx+0x08], edx
    c.esp = c.esp + 0x18u;  // 0011A4EE add esp, 0x18
    return Ret(c);  // 0011A4F1 ret
}

// ScrIface_GetVec3_620 (0011A500): a vector (preset to the undefined float) from the script interface's 0x922620, copied to the result
void ScrIface_GetVec3_620(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0011A500 sub esp, 0x0C
    c.eax = R32(c.esp + 0x18u);  // 0011A503 mov eax, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 0011A507 mov edx, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 0011A50B movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0011A513 push eax
    c.eax = R32(c.edx);  // 0011A514 mov eax, [edx]
    c.ecx = c.esp + 0x4u;  // 0011A516 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011A51A push ecx
    Push(c, c.eax);  // 0011A51B push eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0011A51C movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0011A522 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0011A528 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922620u), 0x0011A534);  // 0011A52E call [0x00922620]
    c.eax = R32(c.esp + 0x1Cu);  // 0011A534 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0xCu);  // 0011A538 mov edx, [esp+0x0C]
    c.ecx = c.eax;  // 0011A53C mov ecx, eax
    W32(c.ecx, c.edx);  // 0011A53E mov [ecx], edx
    c.edx = R32(c.esp + 0x10u);  // 0011A540 mov edx, [esp+0x10]
    W32(c.ecx + 0x4u, c.edx);  // 0011A544 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x14u);  // 0011A547 mov edx, [esp+0x14]
    W32(c.ecx + 0x8u, c.edx);  // 0011A54B mov [ecx+0x08], edx
    c.esp = c.esp + 0x18u;  // 0011A54E add esp, 0x18
    return Ret(c);  // 0011A551 ret
}

// ScrIface_Call238 (0011A5D0): the script interface's 0x922238 with two arguments
void ScrIface_Call238(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011A5D0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0011A5D4 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 0011A5D8 push eax
    Push(c, c.ecx);  // 0011A5D9 push ecx
    CallAt(c, R32(0x922238u), 0x0011A5E0);  // 0011A5DA call [0x00922238]
    c.esp = c.esp + 0x8u;  // 0011A5E0 add esp, 0x08
    return Ret(c);  // 0011A5E3 ret
}

// ScrIface_Call26C (0011A5F0): the script interface's 0x92226C with two arguments
void ScrIface_Call26C(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011A5F0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0011A5F4 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 0011A5F8 push eax
    Push(c, c.ecx);  // 0011A5F9 push ecx
    CallAt(c, R32(0x92226Cu), 0x0011A600);  // 0011A5FA call [0x0092226C]
    c.esp = c.esp + 0x8u;  // 0011A600 add esp, 0x08
    return Ret(c);  // 0011A603 ret
}

// ScrIface_GetVec3_284 (0011A610): a vector (preset to the undefined float) from the script interface's 0x922284, copied to the result
void ScrIface_GetVec3_284(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0011A610 sub esp, 0x0C
    c.eax = R32(c.esp + 0x14u);  // 0011A613 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 0011A617 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0011A61F push eax
    c.ecx = c.esp + 0x4u;  // 0011A620 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011A624 push ecx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0011A625 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0011A62B movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0011A631 movss [esp+0x10], xmm0
    CallAt(c, R32(0x922284u), 0x0011A63D);  // 0011A637 call [0x00922284]
    c.eax = R32(c.esp + 0x18u);  // 0011A63D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x8u);  // 0011A641 mov ecx, [esp+0x08]
    c.edx = c.eax;  // 0011A645 mov edx, eax
    W32(c.edx, c.ecx);  // 0011A647 mov [edx], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0011A649 mov ecx, [esp+0x0C]
    W32(c.edx + 0x4u, c.ecx);  // 0011A64D mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0011A650 mov ecx, [esp+0x10]
    W32(c.edx + 0x8u, c.ecx);  // 0011A654 mov [edx+0x08], ecx
    c.esp = c.esp + 0x14u;  // 0011A657 add esp, 0x14
    return Ret(c);  // 0011A65A ret
}

// ScrIface_CallVa2B4 (0011A730): the script interface's 0x9222B4 with three arguments and a pointer to the rest (a format)
void ScrIface_CallVa2B4(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 0011A730 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0011A734 mov edx, [esp+0x08]
    c.eax = c.esp + 0x10u;  // 0011A738 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0011A73C push eax
    c.eax = R32(c.esp + 0x8u);  // 0011A73D mov eax, [esp+0x08]
    Push(c, c.ecx);  // 0011A741 push ecx
    Push(c, c.edx);  // 0011A742 push edx
    Push(c, c.eax);  // 0011A743 push eax
    CallAt(c, R32(0x9222B4u), 0x0011A74A);  // 0011A744 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 0011A74A add esp, 0x10
    return Ret(c);  // 0011A74D ret
}

// ScrIface_NotifyName (0011A780): hashes a name (Scr_HashName) and passes it with the object's handle to the script interface (0x9221A4)
void ScrIface_NotifyName(X86Context& c) {
    Push(c, c.ecx);  // 0011A780 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0011A781 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0011A785 push eax
    c.ecx = c.esp + 0x4u;  // 0011A786 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011A78A push ecx
    CallAt(c, 0x0011D890, 0x0011A790);  // 0011A78B call 0x0011D890   <<Scr_HashName
    c.edx = R32(c.eax);  // 0011A790 mov edx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 0011A792 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 0011A796 mov ecx, [eax]
    Push(c, c.edx);  // 0011A798 push edx
    Push(c, c.ecx);  // 0011A799 push ecx
    CallAt(c, R32(0x9221A4u), 0x0011A7A0);  // 0011A79A call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 0011A7A0 add esp, 0x14
    return Ret(c);  // 0011A7A3 ret
}

// ScrIface_Call20C (0011A7B0): the script interface's 0x92220C with a handle, two arguments and a zero
void ScrIface_Call20C(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 0011A7B0 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0011A7B4 mov edx, [esp+0x08]
    c.eax = R32(c.esp + 0x4u);  // 0011A7B8 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 0011A7BC mov eax, [eax]
    Push(c, 0x0u);  // 0011A7BE push 0x00
    Push(c, c.ecx);  // 0011A7C0 push ecx
    Push(c, c.edx);  // 0011A7C1 push edx
    Push(c, c.eax);  // 0011A7C2 push eax
    CallAt(c, R32(0x92220Cu), 0x0011A7C9);  // 0011A7C3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0011A7C9 add esp, 0x10
    return Ret(c);  // 0011A7CC ret
}

// ScrIface_Test214 (0011A860): 1 when the script interface's 0x922214 returns non zero for the handle
void ScrIface_Test214(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011A860 mov eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 0011A864 mov ecx, [eax]
    Push(c, c.ecx);  // 0011A866 push ecx
    CallAt(c, R32(0x922214u), 0x0011A86D);  // 0011A867 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0011A86D add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0011A872 setnz al
    return Ret(c);  // 0011A875 ret
}

// ScrString_FromCall458CE0 (0011A880): a script string filled by 0x458CE0 from two arguments, copied to the result
void ScrString_FromCall458CE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A880 push 0xFFFFFFFF
    Push(c, 0x33DD41u);  // 0011A882 push 0x33DD41
    c.eax = R32(c.fs_base);  // 0011A887 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A88D push eax
    W32(c.fs_base, c.esp);  // 0011A88E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A895 sub esp, 0x08
    Push(c, c.esi);  // 0011A898 push esi
    Push(c, 0x0u);  // 0011A899 push 0x00
    c.ecx = c.esp + 0x8u;  // 0011A89B lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, 0x0u);  // 0011A89F mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D5D0, 0x0011A8AC);  // 0011A8A7 call 0x0011D5D0   <<ScriptString_FromRep
    c.eax = c.esp + 0x24u;  // 0011A8AC lea eax, [esp+0x24]
    Push(c, c.eax);  // 0011A8B0 push eax
    c.ecx = c.esp + 0x24u;  // 0011A8B1 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0011A8B5 push ecx
    c.edx = c.esp + 0xCu;  // 0011A8B6 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0011A8BA push edx
    W32(c.esp + 0x20u, 0x1u);  // 0011A8BB mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x00458CE0, 0x0011A8C8);  // 0011A8C3 call 0x00458CE0
    c.esi = R32(c.esp + 0x28u);  // 0011A8C8 mov esi, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 0011A8CC add esp, 0x0C
    c.eax = c.esp + 0x4u;  // 0011A8CF lea eax, [esp+0x04]
    Push(c, c.eax);  // 0011A8D3 push eax
    c.ecx = c.esi;  // 0011A8D4 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0011A8DB);  // 0011A8D6 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x4u;  // 0011A8DB lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, 0x1u);  // 0011A8DF mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A8E7 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A8F1);  // 0011A8EC call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A8F1 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A8F5 mov eax, esi
    c.esi = Pop(c);  // 0011A8F7 pop esi
    W32(c.fs_base, c.ecx);  // 0011A8F8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A8FF add esp, 0x14
    return Ret(c);  // 0011A902 ret
}

// ScrThread_StartFunctor170 (0011A960): makes an AeThreadFunctor1 (0x7F5BA0) for an entity method and tail jumps to the script interface's thread start (0x922170)
void ScrThread_StartFunctor170(X86Context& c) {
    Push(c, 0xCu);  // 0011A960 push 0x0C
    CallAt(c, R32(0x922928u), 0x0011A968);  // 0011A962 call [0x00922928]
    c.ecx = R32(c.esp + 0x20u);  // 0011A968 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0011A96C add esp, 0x04
    if (c.eax != 0) {  // 0011A971 jz 0x0011A985
        c.edx = R32(c.esp + 0x18u);  // 0011A973 mov edx, [esp+0x18]
        W32(c.eax, 0x7F5BA0u);  // 0011A977 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edx);  // 0011A97D mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.ecx);  // 0011A980 mov [eax+0x08], ecx
        goto loc_0011A987;  // 0011A983 jmp 0x0011A987
    }
    c.eax = 0u;  // 0011A985 xor eax, eax
loc_0011A987:
    W32(c.esp + 0x1Cu, c.eax);  // 0011A987 mov [esp+0x1C], eax
    c.eax = R32(c.esp + 0x14u);  // 0011A98B mov eax, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 0011A98F mov [esp+0x18], eax
    c.edx = R32(c.esp + 0x10u);  // 0011A993 mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 0011A997 mov [esp+0x14], edx
    W32(c.esp + 0x10u, c.ecx);  // 0011A99B mov [esp+0x10], ecx
    return Jump(c, R32(0x922170u));  // 0011A99F jmp [0x00922170]
}

// AnimWadAnim_DeletingDtor (0011AA70): anim_wad::Anim's destructor (0x11A9B0), freed when the flag asks
void AnimWadAnim_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011AA70 push esi
    c.esi = c.ecx;  // 0011AA71 mov esi, ecx
    CallAt(c, 0x0011A9B0, 0x0011AA78);  // 0011AA73 call 0x0011A9B0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011AA7D jz 0x0011AA88
        Push(c, c.esi);  // 0011AA7F push esi
        CallAt(c, 0x002F5E10, 0x0011AA85);  // 0011AA80 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011AA85 add esp, 0x04
    }
    c.eax = c.esi;  // 0011AA88 mov eax, esi
    c.esi = Pop(c);  // 0011AA8A pop esi
    return Ret(c, 0x4);  // 0011AA8B ret 0x04
}

// AnimWad_Thunk45EBE0 (0011AA90): tail jump to 0x45EBE0
void AnimWad_Thunk45EBE0(X86Context& c) {
    return Jump(c, 0x0045EBE0);  // 0011AA90 jmp 0x0045EBE0
}

// AnimWadLevel_DeletingDtor (0011AD10): anim_wad::Level's destructor (0x11AB50), freed when the flag asks
void AnimWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011AD10 push esi
    c.esi = c.ecx;  // 0011AD11 mov esi, ecx
    CallAt(c, 0x0011AB50, 0x0011AD18);  // 0011AD13 call 0x0011AB50
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011AD1D jz 0x0011AD28
        Push(c, c.esi);  // 0011AD1F push esi
        CallAt(c, 0x002F5E10, 0x0011AD25);  // 0011AD20 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011AD25 add esp, 0x04
    }
    c.eax = c.esi;  // 0011AD28 mov eax, esi
    c.esi = Pop(c);  // 0011AD2A pop esi
    return Ret(c, 0x4);  // 0011AD2B ret 0x04
}

// UtilWadLevel_DeletingDtor (0011B0F0): util_wad::Level's destructor (0x11AD40), freed when the flag asks
void UtilWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011B0F0 push esi
    c.esi = c.ecx;  // 0011B0F1 mov esi, ecx
    CallAt(c, 0x0011AD40, 0x0011B0F8);  // 0011B0F3 call 0x0011AD40
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011B0FD jz 0x0011B108
        Push(c, c.esi);  // 0011B0FF push esi
        CallAt(c, 0x002F5E10, 0x0011B105);  // 0011B100 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B105 add esp, 0x04
    }
    c.eax = c.esi;  // 0011B108 mov eax, esi
    c.esi = Pop(c);  // 0011B10A pop esi
    return Ret(c, 0x4);  // 0011B10B ret 0x04
}

// ScrString_CopyAppendInt (0011B1C0): a copy of a script string with an int appended (ScrBuffer_AppendInt), copied to the result
void ScrString_CopyAppendInt(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011B1C0 push 0xFFFFFFFF
    Push(c, 0x3430D1u);  // 0011B1C2 push 0x3430D1
    c.eax = R32(c.fs_base);  // 0011B1C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011B1CD push eax
    W32(c.fs_base, c.esp);  // 0011B1CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011B1D5 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 0011B1D8 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 0011B1DC push esi
    Push(c, c.eax);  // 0011B1DD push eax
    c.ecx = c.esp + 0x8u;  // 0011B1DE lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, 0x0u);  // 0011B1E2 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D5E0, 0x0011B1EF);  // 0011B1EA call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = R32(c.esp + 0x24u);  // 0011B1EF mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0011B1F3 push ecx
    c.ecx = c.esp + 0x8u;  // 0011B1F4 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0x1u);  // 0011B1F8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011EC30, 0x0011B205);  // 0011B200 call 0x0011EC30
    c.esi = R32(c.esp + 0x1Cu);  // 0011B205 mov esi, [esp+0x1C]
    c.edx = c.esp + 0x4u;  // 0011B209 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0011B20D push edx
    c.ecx = c.esi;  // 0011B20E mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0011B215);  // 0011B210 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x4u;  // 0011B215 lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, 0x1u);  // 0011B219 mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011B221 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011B22B);  // 0011B226 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011B22B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011B22F mov eax, esi
    c.esi = Pop(c);  // 0011B231 pop esi
    W32(c.fs_base, c.ecx);  // 0011B232 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011B239 add esp, 0x14
    return Ret(c);  // 0011B23C ret
}

// ScrObj_GetVec3_AF8 (0011B240): a vector from the object's handle through the script interface (0x922AF8), copied to the result
void ScrObj_GetVec3_AF8(X86Context& c) {
    c.eax = R32(c.ecx);  // 0011B240 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 0011B242 sub esp, 0x0C
    Push(c, c.esi);  // 0011B245 push esi
    Push(c, c.eax);  // 0011B246 push eax
    c.ecx = c.esp + 0x8u;  // 0011B247 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011B24B push ecx
    CallAt(c, R32(0x922AF8u), 0x0011B252);  // 0011B24C call [0x00922AF8]
    c.esi = R32(c.eax);  // 0011B252 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 0011B254 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 0011B258 mov edx, ecx
    W32(c.edx, c.esi);  // 0011B25A mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 0011B25C mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0011B25F mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 0011B262 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0011B265 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 0011B268 mov [edx+0x08], eax
    c.eax = c.ecx;  // 0011B26B mov eax, ecx
    c.esi = Pop(c);  // 0011B26D pop esi
    c.esp = c.esp + 0xCu;  // 0011B26E add esp, 0x0C
    return Ret(c, 0x4);  // 0011B271 ret 0x04
}

// ScrObj_GetField_AECB47FD (0011B280): the object's field 0xAECB47FD through the script interface (0x922980)
void ScrObj_GetField_AECB47FD(X86Context& c) {
    c.eax = R32(c.ecx);  // 0011B280 mov eax, [ecx]
    Push(c, 0xAECB47FDu);  // 0011B282 push 0xAECB47FD
    Push(c, c.eax);  // 0011B287 push eax
    CallAt(c, R32(0x922980u), 0x0011B28E);  // 0011B288 call [0x00922980]
    c.ecx = R32(c.esp + 0xCu);  // 0011B28E mov ecx, [esp+0x0C]
    W32(c.ecx, c.eax);  // 0011B292 mov [ecx], eax
    c.esp = c.esp + 0x8u;  // 0011B294 add esp, 0x08
    c.eax = c.ecx;  // 0011B297 mov eax, ecx
    return Ret(c, 0x4);  // 0011B299 ret 0x04
}

// ScrObj_SetString_C1C (0011B2A0): passes a copy of a script string with the object's handle to the script interface (0x922C1C)
void ScrObj_SetString_C1C(X86Context& c) {
    Push(c, c.ecx);  // 0011B2A0 push ecx
    Push(c, c.esi);  // 0011B2A1 push esi
    Push(c, c.edi);  // 0011B2A2 push edi
    c.edi = R32(c.esp + 0x10u);  // 0011B2A3 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 0011B2A7 push ecx
    c.esi = c.ecx;  // 0011B2A8 mov esi, ecx
    c.ecx = c.esp;  // 0011B2AA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0011B2AC mov [esp+0x0C], esp
    Push(c, c.edi);  // 0011B2B0 push edi
    CallAt(c, 0x0011D5E0, 0x0011B2B6);  // 0011B2B1 call 0x0011D5E0   <<ScriptString_Copy
    c.eax = R32(c.esi);  // 0011B2B6 mov eax, [esi]
    Push(c, c.eax);  // 0011B2B8 push eax
    CallAt(c, R32(0x922C1Cu), 0x0011B2BF);  // 0011B2B9 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0011B2BF add esp, 0x08
    c.eax = c.edi;  // 0011B2C2 mov eax, edi
    c.edi = Pop(c);  // 0011B2C4 pop edi
    c.esi = Pop(c);  // 0011B2C5 pop esi
    c.ecx = Pop(c);  // 0011B2C6 pop ecx
    return Ret(c, 0x4);  // 0011B2C7 ret 0x04
}

// ScrIface_GetVec3_280 (0011B340): a vector (preset to the undefined float) from the script interface's 0x922280, copied to the result
void ScrIface_GetVec3_280(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0011B340 sub esp, 0x0C
    c.eax = R32(c.esp + 0x14u);  // 0011B343 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 0011B347 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0011B34F push eax
    c.ecx = c.esp + 0x4u;  // 0011B350 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011B354 push ecx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0011B355 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0011B35B movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0011B361 movss [esp+0x10], xmm0
    CallAt(c, R32(0x922280u), 0x0011B36D);  // 0011B367 call [0x00922280]
    c.eax = R32(c.esp + 0x18u);  // 0011B36D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x8u);  // 0011B371 mov ecx, [esp+0x08]
    c.edx = c.eax;  // 0011B375 mov edx, eax
    W32(c.edx, c.ecx);  // 0011B377 mov [edx], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0011B379 mov ecx, [esp+0x0C]
    W32(c.edx + 0x4u, c.ecx);  // 0011B37D mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0011B380 mov ecx, [esp+0x10]
    W32(c.edx + 0x8u, c.ecx);  // 0011B384 mov [edx+0x08], ecx
    c.esp = c.esp + 0x14u;  // 0011B387 add esp, 0x14
    return Ret(c);  // 0011B38A ret
}

// ScrIface_GetVec3_328 (0011B390): a vector from the script interface's 0x922328, copied to the result
void ScrIface_GetVec3_328(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011B390 mov eax, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 0011B394 sub esp, 0x0C
    Push(c, c.esi);  // 0011B397 push esi
    Push(c, c.eax);  // 0011B398 push eax
    c.ecx = c.esp + 0x8u;  // 0011B399 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011B39D push ecx
    CallAt(c, R32(0x922328u), 0x0011B3A4);  // 0011B39E call [0x00922328]
    c.esi = R32(c.eax);  // 0011B3A4 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 0011B3A6 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 0011B3AA mov edx, ecx
    W32(c.edx, c.esi);  // 0011B3AC mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 0011B3AE mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0011B3B1 mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 0011B3B4 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0011B3B7 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 0011B3BA mov [edx+0x08], eax
    c.eax = c.ecx;  // 0011B3BD mov eax, ecx
    c.esi = Pop(c);  // 0011B3BF pop esi
    c.esp = c.esp + 0xCu;  // 0011B3C0 add esp, 0x0C
    return Ret(c);  // 0011B3C3 ret
}

// ScrIface_CallString3B8 (0011B3D0): the script interface's 0x9223B8 with three arguments and a script string, which it then releases
void ScrIface_CallString3B8(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0011B3D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0011B3D6 push 0xFFFFFFFF
    Push(c, 0x343118u);  // 0011B3D8 push 0x343118
    Push(c, c.eax);  // 0011B3DD push eax
    W32(c.fs_base, c.esp);  // 0011B3DE mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x1Cu);  // 0011B3E5 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x14u);  // 0011B3E9 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0011B3ED push eax
    c.eax = R32(c.esp + 0x14u);  // 0011B3EE mov eax, [esp+0x14]
    c.ecx = c.esp + 0x1Cu;  // 0011B3F2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0011B3F6 push ecx
    Push(c, c.edx);  // 0011B3F7 push edx
    Push(c, c.eax);  // 0011B3F8 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0011B3F9 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9223B8u), 0x0011B407);  // 0011B401 call [0x009223B8]
    c.esp = c.esp + 0x10u;  // 0011B407 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0011B40A lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0011B40E mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0011B41B);  // 0011B416 call 0x0011D640
    c.ecx = R32(c.esp);  // 0011B41B mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0011B41E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0011B425 add esp, 0x0C
    return Ret(c);  // 0011B428 ret
}

// ScrIface_CallVec3_49C (0011B430): the script interface's 0x92249C with a vector's three values
void ScrIface_CallVec3_49C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011B430 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0011B434 mov ecx, [eax+0x08]
    c.edx = R32(c.eax + 0x4u);  // 0011B437 mov edx, [eax+0x04]
    c.eax = R32(c.eax);  // 0011B43A mov eax, [eax]
    Push(c, c.ecx);  // 0011B43C push ecx
    Push(c, c.edx);  // 0011B43D push edx
    Push(c, c.eax);  // 0011B43E push eax
    CallAt(c, R32(0x92249Cu), 0x0011B445);  // 0011B43F call [0x0092249C]
    c.esp = c.esp + 0xCu;  // 0011B445 add esp, 0x0C
    return Ret(c);  // 0011B448 ret
}

// ScrIface_Call4A4Notify (0011B450): the script interface's 0x9224A4 with a handle and 0, then 0x11E780 with the handle
void ScrIface_Call4A4Notify(X86Context& c) {
    Push(c, c.esi);  // 0011B450 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011B451 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 0011B455 push 0x00
    Push(c, c.esi);  // 0011B457 push esi
    CallAt(c, R32(0x9224A4u), 0x0011B45E);  // 0011B458 call [0x009224A4]
    Push(c, c.esi);  // 0011B45E push esi
    CallAt(c, 0x0011E780, 0x0011B464);  // 0011B45F call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0011B464 add esp, 0x0C
    c.esi = Pop(c);  // 0011B467 pop esi
    return Ret(c);  // 0011B468 ret
}

// ScrIface_Call20C_Zero (0011B4B0): the script interface's 0x92220C with a handle, an argument and two zeros
void ScrIface_Call20C_Zero(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 0011B4B0 mov ecx, [esp+0x08]
    c.eax = R32(c.esp + 0x4u);  // 0011B4B4 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 0011B4B8 mov eax, [eax]
    Push(c, 0x0u);  // 0011B4BA push 0x00
    Push(c, 0x0u);  // 0011B4BC push 0x00
    Push(c, c.ecx);  // 0011B4BE push ecx
    Push(c, c.eax);  // 0011B4BF push eax
    CallAt(c, R32(0x92220Cu), 0x0011B4C6);  // 0011B4C0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0011B4C6 add esp, 0x10
    return Ret(c);  // 0011B4C9 ret
}

// ScrThread_StartFunctor168 (0011B4D0): makes an AeThreadFunctor1 (0x7F5BA0), starts it through the script interface (0x922168) and runs 0x11E540 with 0 when 0x92218C says so
void ScrThread_StartFunctor168(X86Context& c) {
    Push(c, 0xCu);  // 0011B4D0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0011B4D8);  // 0011B4D2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0011B4D8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0011B4DC add esp, 0x04
    if (c.eax != 0) {  // 0011B4E1 jz 0x0011B4F5
        c.edx = R32(c.esp + 0x14u);  // 0011B4E3 mov edx, [esp+0x14]
        W32(c.eax, 0x7F5BA0u);  // 0011B4E7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edx);  // 0011B4ED mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.ecx);  // 0011B4F0 mov [eax+0x08], ecx
        goto loc_0011B4F7;  // 0011B4F3 jmp 0x0011B4F7
    }
    c.eax = 0u;  // 0011B4F5 xor eax, eax
loc_0011B4F7:
    c.edx = R32(c.esp + 0x4u);  // 0011B4F7 mov edx, [esp+0x04]
    Push(c, c.esi);  // 0011B4FB push esi
    Push(c, c.edx);  // 0011B4FC push edx
    c.edx = R32(c.esp + 0x10u);  // 0011B4FD mov edx, [esp+0x10]
    Push(c, c.eax);  // 0011B501 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0011B502 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 0011B506 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0011B507 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 0011B50B push eax
    Push(c, c.ecx);  // 0011B50C push ecx
    Push(c, c.edx);  // 0011B50D push edx
    CallAt(c, R32(0x922168u), 0x0011B514);  // 0011B50E call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0011B514 add esp, 0x18
    c.esi = c.eax;  // 0011B517 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x0011B51F);  // 0011B519 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0011B521 jz 0x0011B52D
        Push(c, 0x0u);  // 0011B523 push 0x00
        CallAt(c, 0x0011E540, 0x0011B52A);  // 0011B525 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0011B52A add esp, 0x04
    }
    c.eax = c.esi;  // 0011B52D mov eax, esi
    c.esi = Pop(c);  // 0011B52F pop esi
    return Ret(c);  // 0011B530 ret
}

// Wad_Thunk4B1DA0 (0011B540): tail jump to 0x4B1DA0
void Wad_Thunk4B1DA0(X86Context& c) {
    return Jump(c, 0x004B1DA0);  // 0011B540 jmp 0x004B1DA0
}

// OranWadLevel_DeletingDtor (0011B550): oran_wad::Level's destructor (0x11B570), freed when the flag asks
void OranWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011B550 push esi
    c.esi = c.ecx;  // 0011B551 mov esi, ecx
    CallAt(c, 0x0011B570, 0x0011B558);  // 0011B553 call 0x0011B570
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011B55D jz 0x0011B568
        Push(c, c.esi);  // 0011B55F push esi
        CallAt(c, 0x002F5E10, 0x0011B565);  // 0011B560 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B565 add esp, 0x04
    }
    c.eax = c.esi;  // 0011B568 mov eax, esi
    c.esi = Pop(c);  // 0011B56A pop esi
    return Ret(c, 0x4);  // 0011B56B ret 0x04
}

// ScrObj_SetField_FEFDB41B (0011B7D0): sets the object's field 0xFEFDB41B through the script interface (0x92297C)
void ScrObj_SetField_FEFDB41B(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011B7D0 mov ecx, [ecx]
    Push(c, c.esi);  // 0011B7D2 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011B7D3 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011B7D7 mov eax, [esi]
    Push(c, c.eax);  // 0011B7D9 push eax
    Push(c, 0xFEFDB41Bu);  // 0011B7DA push 0xFEFDB41B
    Push(c, c.ecx);  // 0011B7DF push ecx
    CallAt(c, R32(0x92297Cu), 0x0011B7E6);  // 0011B7E0 call [0x0092297C]
    c.esp = c.esp + 0xCu;  // 0011B7E6 add esp, 0x0C
    c.eax = c.esi;  // 0011B7E9 mov eax, esi
    c.esi = Pop(c);  // 0011B7EB pop esi
    return Ret(c, 0x4);  // 0011B7EC ret 0x04
}

// ScrObj_GetField_FEFDB41B (0011B7F0): the object's field 0xFEFDB41B through the script interface (0x922980)
void ScrObj_GetField_FEFDB41B(X86Context& c) {
    c.eax = R32(c.ecx);  // 0011B7F0 mov eax, [ecx]
    Push(c, 0xFEFDB41Bu);  // 0011B7F2 push 0xFEFDB41B
    Push(c, c.eax);  // 0011B7F7 push eax
    CallAt(c, R32(0x922980u), 0x0011B7FE);  // 0011B7F8 call [0x00922980]
    c.ecx = R32(c.esp + 0xCu);  // 0011B7FE mov ecx, [esp+0x0C]
    W32(c.ecx, c.eax);  // 0011B802 mov [ecx], eax
    c.esp = c.esp + 0x8u;  // 0011B804 add esp, 0x08
    c.eax = c.ecx;  // 0011B807 mov eax, ecx
    return Ret(c, 0x4);  // 0011B809 ret 0x04
}

// ScrObj_SetHandle_D94 (0011B810): passes a handle with the object's handle to the script interface (0x922D94)
void ScrObj_SetHandle_D94(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011B810 mov ecx, [ecx]
    Push(c, c.esi);  // 0011B812 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011B813 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011B817 mov eax, [esi]
    Push(c, c.eax);  // 0011B819 push eax
    Push(c, c.ecx);  // 0011B81A push ecx
    CallAt(c, R32(0x922D94u), 0x0011B821);  // 0011B81B call [0x00922D94]
    c.esp = c.esp + 0x8u;  // 0011B821 add esp, 0x08
    c.eax = c.esi;  // 0011B824 mov eax, esi
    c.esi = Pop(c);  // 0011B826 pop esi
    return Ret(c, 0x4);  // 0011B827 ret 0x04
}

// ScrIface_NotifyStringKey (0011B830): the key of a script string's text (none when empty) passed to 0x11E750
void ScrIface_NotifyStringKey(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011B830 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 0011B834 mov eax, [eax]
    if (c.eax != 0) {  // 0011B838 jz 0x0011B850
        c.eax = c.eax + 0x6u;  // 0011B83A add eax, 0x06
        Push(c, c.eax);  // 0011B83D push eax
        Push(c, c.ecx);  // 0011B83E push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0011B83F mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 0011B843 mov eax, esp
        W32(c.eax, c.ecx);  // 0011B845 mov [eax], ecx
        CallAt(c, 0x0011E750, 0x0011B84C);  // 0011B847 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 0011B84C add esp, 0x08
        return Ret(c);  // 0011B84F ret
    }
    c.eax = 0u;  // 0011B850 xor eax, eax
    Push(c, c.eax);  // 0011B852 push eax
    Push(c, c.ecx);  // 0011B853 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0011B854 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0011B858 mov eax, esp
    W32(c.eax, c.ecx);  // 0011B85A mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0011B861);  // 0011B85C call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0011B861 add esp, 0x08
    return Ret(c);  // 0011B864 ret
}

// TunisiaWadLevel_DeletingDtor (0011B870): tunisia_wad::Level's destructor (0x11B890), freed when the flag asks
void TunisiaWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011B870 push esi
    c.esi = c.ecx;  // 0011B871 mov esi, ecx
    CallAt(c, 0x0011B890, 0x0011B878);  // 0011B873 call 0x0011B890
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011B87D jz 0x0011B888
        Push(c, c.esi);  // 0011B87F push esi
        CallAt(c, 0x002F5E10, 0x0011B885);  // 0011B880 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B885 add esp, 0x04
    }
    c.eax = c.esi;  // 0011B888 mov eax, esi
    c.esi = Pop(c);  // 0011B88A pop esi
    return Ret(c, 0x4);  // 0011B88B ret 0x04
}

// TunisiaWadLevel_Dtor (0011B890): tunisia_wad::Level's destructor: frees its eight script buffers, then util_wad::Level's (0x11AD40)
void TunisiaWadLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011B890 push 0xFFFFFFFF
    Push(c, 0x345E0Au);  // 0011B892 push 0x345E0A
    c.eax = R32(c.fs_base);  // 0011B897 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011B89D push eax
    W32(c.fs_base, c.esp);  // 0011B89E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011B8A5 push ecx
    Push(c, c.esi);  // 0011B8A6 push esi
    c.esi = c.ecx;  // 0011B8A7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011B8A9 mov [esp+0x04], esi
    W32(c.esi, 0x7FF7D4u);  // 0011B8AD mov dword ptr [esi], 0x7FF7D4
    c.eax = R32(c.esi + 0x940u);  // 0011B8B3 mov eax, [esi+0x940]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x7u);  // 0011B8BB mov dword ptr [esp+0x10], 0x07
    if (ua != 0) {  // 0011B8C3 jz 0x0011B8CE
        Push(c, c.eax);  // 0011B8C5 push eax
        CallAt(c, 0x002F5E10, 0x0011B8CB);  // 0011B8C6 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B8CB add esp, 0x04
    }
    c.eax = R32(c.esi + 0x934u);  // 0011B8CE mov eax, [esi+0x934]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x6u));  // 0011B8D6 mov byte ptr [esp+0x10], 0x06
    if (ua != 0) {  // 0011B8DB jz 0x0011B8E6
        Push(c, c.eax);  // 0011B8DD push eax
        CallAt(c, 0x002F5E10, 0x0011B8E3);  // 0011B8DE call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B8E3 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x90Cu);  // 0011B8E6 mov eax, [esi+0x90C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x5u));  // 0011B8EE mov byte ptr [esp+0x10], 0x05
    if (ua != 0) {  // 0011B8F3 jz 0x0011B8FE
        Push(c, c.eax);  // 0011B8F5 push eax
        CallAt(c, 0x002F5E10, 0x0011B8FB);  // 0011B8F6 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B8FB add esp, 0x04
    }
    c.eax = R32(c.esi + 0x8DCu);  // 0011B8FE mov eax, [esi+0x8DC]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x4u));  // 0011B906 mov byte ptr [esp+0x10], 0x04
    if (ua != 0) {  // 0011B90B jz 0x0011B916
        Push(c, c.eax);  // 0011B90D push eax
        CallAt(c, 0x002F5E10, 0x0011B913);  // 0011B90E call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B913 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x8C8u);  // 0011B916 mov eax, [esi+0x8C8]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011B91E mov byte ptr [esp+0x10], 0x03
    if (ua != 0) {  // 0011B923 jz 0x0011B92E
        Push(c, c.eax);  // 0011B925 push eax
        CallAt(c, 0x002F5E10, 0x0011B92B);  // 0011B926 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B92B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x878u);  // 0011B92E mov eax, [esi+0x878]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011B936 mov byte ptr [esp+0x10], 0x02
    if (ua != 0) {  // 0011B93B jz 0x0011B946
        Push(c, c.eax);  // 0011B93D push eax
        CallAt(c, 0x002F5E10, 0x0011B943);  // 0011B93E call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B943 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x85Cu);  // 0011B946 mov eax, [esi+0x85C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011B94E mov byte ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0011B953 jz 0x0011B95E
        Push(c, c.eax);  // 0011B955 push eax
        CallAt(c, 0x002F5E10, 0x0011B95B);  // 0011B956 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B95B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x84Cu);  // 0011B95E mov eax, [esi+0x84C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011B966 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0011B96B jz 0x0011B976
        Push(c, c.eax);  // 0011B96D push eax
        CallAt(c, 0x002F5E10, 0x0011B973);  // 0011B96E call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B973 add esp, 0x04
    }
    c.ecx = c.esi;  // 0011B976 mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011B978 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011B985);  // 0011B980 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011B985 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011B989 pop esi
    W32(c.fs_base, c.ecx);  // 0011B98A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011B991 add esp, 0x10
    return Ret(c);  // 0011B994 ret
}

// ScrObj_GetString_AB0 (0011B9A0): a script string from the object's handle through the script interface (0x922AB0), copied to the result
void ScrObj_GetString_AB0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011B9A0 push 0xFFFFFFFF
    Push(c, 0x345E61u);  // 0011B9A2 push 0x345E61
    c.eax = R32(c.fs_base);  // 0011B9A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011B9AD push eax
    W32(c.fs_base, c.esp);  // 0011B9AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011B9B5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011B9B8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011B9BF mov eax, [ecx]
    Push(c, c.esi);  // 0011B9C1 push esi
    Push(c, c.eax);  // 0011B9C2 push eax
    c.ecx = c.esp + 0xCu;  // 0011B9C3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011B9C7 push ecx
    CallAt(c, R32(0x922AB0u), 0x0011B9CE);  // 0011B9C8 call [0x00922AB0]
    c.esp = c.esp + 0x8u;  // 0011B9CE add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011B9D1 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011B9D5 push eax
    c.ecx = c.esi;  // 0011B9D6 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011B9D8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011B9E5);  // 0011B9E0 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x8u;  // 0011B9E5 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011B9E9 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011B9F1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011B9FB);  // 0011B9F6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011B9FB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011B9FF mov eax, esi
    c.esi = Pop(c);  // 0011BA01 pop esi
    W32(c.fs_base, c.ecx);  // 0011BA02 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011BA09 add esp, 0x14
    return Ret(c, 0x4);  // 0011BA0C ret 0x04
}

// ScrObj_SetHandle_D74 (0011BA10): passes a handle with the object's handle to the script interface (0x922D74)
void ScrObj_SetHandle_D74(X86Context& c) {
    Push(c, c.esi);  // 0011BA10 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011BA11 mov esi, [esp+0x08]
    c.edx = R32(c.esi);  // 0011BA15 mov edx, [esi]
    Push(c, c.ecx);  // 0011BA17 push ecx
    c.eax = c.esp;  // 0011BA18 mov eax, esp
    W32(c.eax, c.edx);  // 0011BA1A mov [eax], edx
    c.eax = R32(c.ecx);  // 0011BA1C mov eax, [ecx]
    Push(c, c.eax);  // 0011BA1E push eax
    CallAt(c, R32(0x922D74u), 0x0011BA25);  // 0011BA1F call [0x00922D74]
    c.esp = c.esp + 0x8u;  // 0011BA25 add esp, 0x08
    c.eax = c.esi;  // 0011BA28 mov eax, esi
    c.esi = Pop(c);  // 0011BA2A pop esi
    return Ret(c, 0x4);  // 0011BA2B ret 0x04
}

// ScrIface_GetVec3_524 (0011BA30): a vector (preset to the undefined float) from the script interface's 0x922524 for a handle, copied to the result
void ScrIface_GetVec3_524(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0011BA30 sub esp, 0x0C
    c.ecx = R32(c.esp + 0x14u);  // 0011BA33 mov ecx, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 0011BA37 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.ecx);  // 0011BA3F mov edx, [ecx]
    c.eax = c.esp;  // 0011BA41 lea eax, [esp]
    Push(c, c.eax);  // 0011BA44 push eax
    Push(c, c.edx);  // 0011BA45 push edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0011BA46 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0011BA4C movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0011BA52 movss [esp+0x10], xmm0
    CallAt(c, R32(0x922524u), 0x0011BA5E);  // 0011BA58 call [0x00922524]
    c.eax = R32(c.esp + 0x18u);  // 0011BA5E mov eax, [esp+0x18]
    c.edx = R32(c.esp + 0x8u);  // 0011BA62 mov edx, [esp+0x08]
    c.ecx = c.eax;  // 0011BA66 mov ecx, eax
    W32(c.ecx, c.edx);  // 0011BA68 mov [ecx], edx
    c.edx = R32(c.esp + 0xCu);  // 0011BA6A mov edx, [esp+0x0C]
    W32(c.ecx + 0x4u, c.edx);  // 0011BA6E mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x10u);  // 0011BA71 mov edx, [esp+0x10]
    W32(c.ecx + 0x8u, c.edx);  // 0011BA75 mov [ecx+0x08], edx
    c.esp = c.esp + 0x14u;  // 0011BA78 add esp, 0x14
    return Ret(c);  // 0011BA7B ret
}

// ScrString_KeyOf (0011BA80): the key (0x9229E0) of a script string's text, none when empty
void ScrString_KeyOf(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011BA80 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 0011BA84 mov eax, [eax]
    if (c.eax != 0) {  // 0011BA88 jz 0x0011BAA0
        c.eax = c.eax + 0x6u;  // 0011BA8A add eax, 0x06
        Push(c, c.eax);  // 0011BA8D push eax
        CallAt(c, R32(0x9229E0u), 0x0011BA94);  // 0011BA8E call [0x009229E0]
        c.ecx = R32(c.esp + 0x8u);  // 0011BA94 mov ecx, [esp+0x08]
        W32(c.ecx, c.eax);  // 0011BA98 mov [ecx], eax
        c.esp = c.esp + 0x4u;  // 0011BA9A add esp, 0x04
        c.eax = c.ecx;  // 0011BA9D mov eax, ecx
        return Ret(c);  // 0011BA9F ret
    }
    c.eax = 0u;  // 0011BAA0 xor eax, eax
    Push(c, c.eax);  // 0011BAA2 push eax
    CallAt(c, R32(0x9229E0u), 0x0011BAA9);  // 0011BAA3 call [0x009229E0]
    c.ecx = R32(c.esp + 0x8u);  // 0011BAA9 mov ecx, [esp+0x08]
    W32(c.ecx, c.eax);  // 0011BAAD mov [ecx], eax
    c.esp = c.esp + 0x4u;  // 0011BAAF add esp, 0x04
    c.eax = c.ecx;  // 0011BAB2 mov eax, ecx
    return Ret(c);  // 0011BAB4 ret
}

// KasserinePass_Call52F900 (0011BDC0): 0x52F900 on the object 0x14 bytes back with the key 0x4FCDC42E
void KasserinePass_Call52F900(X86Context& c) {
    Push(c, c.ecx);  // 0011BDC0 push ecx
    Push(c, c.esi);  // 0011BDC1 push esi
    c.esi = R32(c.esp + 0xCu);  // 0011BDC2 mov esi, [esp+0x0C]
    Push(c, 0x4FCDC42Eu);  // 0011BDC6 push 0x4FCDC42E
    Push(c, c.esi);  // 0011BDCB push esi
    c.ecx = c.ecx + 0xFFFFFFECu;  // 0011BDCC add ecx, 0xFFFFFFEC
    W32(c.esp + 0xCu, 0x0u);  // 0011BDCF mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0052F900, 0x0011BDDC);  // 0011BDD7 call 0x0052F900
    c.eax = c.esi;  // 0011BDDC mov eax, esi
    c.esi = Pop(c);  // 0011BDDE pop esi
    c.ecx = Pop(c);  // 0011BDDF pop ecx
    return Ret(c, 0x4);  // 0011BDE0 ret 0x04
}

// KasserinePassWadLevel_DeletingDtor (0011BDF0): kasserine_pass_wad::Level's destructor (0x11BE10), freed when the flag asks
void KasserinePassWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011BDF0 push esi
    c.esi = c.ecx;  // 0011BDF1 mov esi, ecx
    CallAt(c, 0x0011BE10, 0x0011BDF8);  // 0011BDF3 call 0x0011BE10
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011BDFD jz 0x0011BE08
        Push(c, c.esi);  // 0011BDFF push esi
        CallAt(c, 0x002F5E10, 0x0011BE05);  // 0011BE00 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011BE05 add esp, 0x04
    }
    c.eax = c.esi;  // 0011BE08 mov eax, esi
    c.esi = Pop(c);  // 0011BE0A pop esi
    return Ret(c, 0x4);  // 0011BE0B ret 0x04
}

// ScrIface_Call310One (0011BFF0): the script interface's 0x922310 with an argument and 1.0
void ScrIface_Call310One(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011BFF0 mov eax, [esp+0x04]
    Push(c, 0x3F800000u);  // 0011BFF4 push 0x3F800000
    Push(c, c.eax);  // 0011BFF9 push eax
    CallAt(c, R32(0x922310u), 0x0011C000);  // 0011BFFA call [0x00922310]
    c.esp = c.esp + 0x8u;  // 0011C000 add esp, 0x08
    return Ret(c);  // 0011C003 ret
}

// KasserineWadLevel_DeletingDtor (0011C010): kasserine_wad::Level's destructor (0x11C030), freed when the flag asks
void KasserineWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011C010 push esi
    c.esi = c.ecx;  // 0011C011 mov esi, ecx
    CallAt(c, 0x0011C030, 0x0011C018);  // 0011C013 call 0x0011C030
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011C01D jz 0x0011C028
        Push(c, c.esi);  // 0011C01F push esi
        CallAt(c, 0x002F5E10, 0x0011C025);  // 0011C020 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011C025 add esp, 0x04
    }
    c.eax = c.esi;  // 0011C028 mov eax, esi
    c.esi = Pop(c);  // 0011C02A pop esi
    return Ret(c, 0x4);  // 0011C02B ret 0x04
}

// KasserineWadLevel_Dtor (0011C030): kasserine_wad::Level's destructor: frees its three script buffers, then util_wad::Level's (0x11AD40)
void KasserineWadLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011C030 push 0xFFFFFFFF
    Push(c, 0x34BFE4u);  // 0011C032 push 0x34BFE4
    c.eax = R32(c.fs_base);  // 0011C037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011C03D push eax
    W32(c.fs_base, c.esp);  // 0011C03E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011C045 push ecx
    Push(c, c.esi);  // 0011C046 push esi
    c.esi = c.ecx;  // 0011C047 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011C049 mov [esp+0x04], esi
    W32(c.esi, 0x804CFCu);  // 0011C04D mov dword ptr [esi], 0x804CFC
    c.eax = R32(c.esi + 0x8CCu);  // 0011C053 mov eax, [esi+0x8CC]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x2u);  // 0011C05B mov dword ptr [esp+0x10], 0x02
    if (ua != 0) {  // 0011C063 jz 0x0011C06E
        Push(c, c.eax);  // 0011C065 push eax
        CallAt(c, 0x002F5E10, 0x0011C06B);  // 0011C066 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011C06B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x8B0u);  // 0011C06E mov eax, [esi+0x8B0]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011C076 mov byte ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0011C07B jz 0x0011C086
        Push(c, c.eax);  // 0011C07D push eax
        CallAt(c, 0x002F5E10, 0x0011C083);  // 0011C07E call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011C083 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x884u);  // 0011C086 mov eax, [esi+0x884]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011C08E mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0011C093 jz 0x0011C09E
        Push(c, c.eax);  // 0011C095 push eax
        CallAt(c, 0x002F5E10, 0x0011C09B);  // 0011C096 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011C09B add esp, 0x04
    }
    c.ecx = c.esi;  // 0011C09E mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011C0A0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011C0AD);  // 0011C0A8 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011C0AD mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011C0B1 pop esi
    W32(c.fs_base, c.ecx);  // 0011C0B2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011C0B9 add esp, 0x10
    return Ret(c);  // 0011C0BC ret
}

// ScrString_CharAt (0011C0C0): a script string's character at an index, 0 when out of range or empty
void ScrString_CharAt(X86Context& c) {
    c.eax = R32(c.ecx);  // 0011C0C0 mov eax, [ecx]
    if (c.eax == 0) goto loc_0011C0D9;  // 0011C0C4 jz 0x0011C0D9
    c.edx = uint32_t(R16(c.eax + 0x2u));  // 0011C0C6 movzx edx, word ptr [eax+0x02]
    c.ecx = R32(c.esp + 0x4u);  // 0011C0CA mov ecx, [esp+0x04]
    if (c.ecx >= c.edx) goto loc_0011C0D9;  // 0011C0D0 jnb 0x0011C0D9
    SetLow8(c.eax, uint32_t(R8(c.eax + c.ecx * 1 + 0x6u)));  // 0011C0D2 mov al, byte ptr [eax+ecx*1+0x06]
    return Ret(c, 0x4);  // 0011C0D6 ret 0x04
loc_0011C0D9:
    SetLow8(c.eax, 0u);  // 0011C0D9 xor al, al
    return Ret(c, 0x4);  // 0011C0DB ret 0x04
}

// KeyTable_Set35AAF3 (0011C0E0): sets key 0x35AAF3 of the table 0x14 bytes back (0x11EA10)
void KeyTable_Set35AAF3(X86Context& c) {
    Push(c, c.esi);  // 0011C0E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011C0E1 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011C0E5 mov eax, [esi]
    Push(c, c.eax);  // 0011C0E7 push eax
    c.ecx = c.ecx + 0xFFFFFFECu;  // 0011C0E8 add ecx, 0xFFFFFFEC
    Push(c, 0x35AAF3u);  // 0011C0EB push 0x35AAF3
    CallAt(c, 0x0011EA10, 0x0011C0F5);  // 0011C0F0 call 0x0011EA10   <<KeyTable_Set*
    c.eax = c.esi;  // 0011C0F5 mov eax, esi
    c.esi = Pop(c);  // 0011C0F7 pop esi
    return Ret(c, 0x4);  // 0011C0F8 ret 0x04
}

// KeyTable_Default35AAF3 (0011C100): sets key 0x35AAF3 of the table 0x14 bytes back to the undefined int when missing
void KeyTable_Default35AAF3(X86Context& c) {
    Push(c, c.esi);  // 0011C100 push esi
    c.esi = c.ecx - 0x14u;  // 0011C101 lea esi, [ecx-0x14]
    Push(c, 0x35AAF3u);  // 0011C104 push 0x35AAF3
    c.ecx = c.esi;  // 0011C109 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0011C110);  // 0011C10B call 0x0011DB70   <<ScriptKeyTable_Find
    if (c.eax == 0) {  // 0011C112 jnz 0x0011C126
        c.eax = R32(0x922EC0u);  // 0011C114 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0011C119 push eax
        Push(c, 0x35AAF3u);  // 0011C11A push 0x35AAF3
        c.ecx = c.esi;  // 0011C11F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0011C126);  // 0011C121 call 0x0011EA10   <<KeyTable_Set*
    }
    c.esi = Pop(c);  // 0011C126 pop esi
    return Ret(c);  // 0011C127 ret
}

// KeyTable_DefaultD8D2AA25 (0011C130): sets key 0xD8D2AA25 of the table 0x14 bytes back to the undefined byte (0x922ED0) when missing
void KeyTable_DefaultD8D2AA25(X86Context& c) {
    Push(c, c.ecx);  // 0011C130 push ecx
    Push(c, c.esi);  // 0011C131 push esi
    c.esi = c.ecx - 0x14u;  // 0011C132 lea esi, [ecx-0x14]
    Push(c, 0xD8D2AA25u);  // 0011C135 push 0xD8D2AA25
    c.ecx = c.esi;  // 0011C13A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0011C141);  // 0011C13C call 0x0011DB70   <<ScriptKeyTable_Find
    if (c.eax == 0) {  // 0011C143 jnz 0x0011C15F
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0011C145 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.eax & 0xFF)));  // 0011C14A mov byte ptr [esp+0x04], al
        c.ecx = R32(c.esp + 0x4u);  // 0011C14E mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0011C152 push ecx
        Push(c, 0xD8D2AA25u);  // 0011C153 push 0xD8D2AA25
        c.ecx = c.esi;  // 0011C158 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0011C15F);  // 0011C15A call 0x0011EA10   <<KeyTable_Set*
    }
    c.esi = Pop(c);  // 0011C15F pop esi
    c.ecx = Pop(c);  // 0011C160 pop ecx
    return Ret(c);  // 0011C161 ret
}

// LiberatorWadLevel_DeletingDtor (0011C1B0): liberator_wad::Level's destructor (0x11C1D0), freed when the flag asks
void LiberatorWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011C1B0 push esi
    c.esi = c.ecx;  // 0011C1B1 mov esi, ecx
    CallAt(c, 0x0011C1D0, 0x0011C1B8);  // 0011C1B3 call 0x0011C1D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011C1BD jz 0x0011C1C8
        Push(c, c.esi);  // 0011C1BF push esi
        CallAt(c, 0x002F5E10, 0x0011C1C5);  // 0011C1C0 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011C1C5 add esp, 0x04
    }
    c.eax = c.esi;  // 0011C1C8 mov eax, esi
    c.esi = Pop(c);  // 0011C1CA pop esi
    return Ret(c, 0x4);  // 0011C1CB ret 0x04
}

// GelaWadLevel_DeletingDtor (0011CA00): gela_wad::Level's destructor (0x11CA20), freed when the flag asks
void GelaWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011CA00 push esi
    c.esi = c.ecx;  // 0011CA01 mov esi, ecx
    CallAt(c, 0x0011CA20, 0x0011CA08);  // 0011CA03 call 0x0011CA20
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011CA0D jz 0x0011CA18
        Push(c, c.esi);  // 0011CA0F push esi
        CallAt(c, 0x002F5E10, 0x0011CA15);  // 0011CA10 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011CA15 add esp, 0x04
    }
    c.eax = c.esi;  // 0011CA18 mov eax, esi
    c.esi = Pop(c);  // 0011CA1A pop esi
    return Ret(c, 0x4);  // 0011CA1B ret 0x04
}

// GelaWadLevel_Dtor (0011CA20): gela_wad::Level's destructor: frees its script buffers and string, then util_wad::Level's (0x11AD40)
void GelaWadLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011CA20 push 0xFFFFFFFF
    Push(c, 0x353050u);  // 0011CA22 push 0x353050
    c.eax = R32(c.fs_base);  // 0011CA27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011CA2D push eax
    W32(c.fs_base, c.esp);  // 0011CA2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011CA35 push ecx
    Push(c, c.esi);  // 0011CA36 push esi
    c.esi = c.ecx;  // 0011CA37 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011CA39 mov [esp+0x04], esi
    W32(c.esi, 0x80DDF8u);  // 0011CA3D mov dword ptr [esi], 0x80DDF8
    c.eax = R32(c.esi + 0x8ACu);  // 0011CA43 mov eax, [esi+0x8AC]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x4u);  // 0011CA4B mov dword ptr [esp+0x10], 0x04
    if (ua != 0) {  // 0011CA53 jz 0x0011CA5E
        Push(c, c.eax);  // 0011CA55 push eax
        CallAt(c, 0x002F5E10, 0x0011CA5B);  // 0011CA56 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011CA5B add esp, 0x04
    }
    c.ecx = c.esi + 0x898u;  // 0011CA5E lea ecx, [esi+0x898]
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011CA64 mov byte ptr [esp+0x10], 0x03
    CallAt(c, 0x0011D640, 0x0011CA6E);  // 0011CA69 call 0x0011D640
    c.eax = R32(c.esi + 0x880u);  // 0011CA6E mov eax, [esi+0x880]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011CA76 mov byte ptr [esp+0x10], 0x02
    if (ua != 0) {  // 0011CA7B jz 0x0011CA86
        Push(c, c.eax);  // 0011CA7D push eax
        CallAt(c, 0x002F5E10, 0x0011CA83);  // 0011CA7E call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011CA83 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x870u);  // 0011CA86 mov eax, [esi+0x870]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011CA8E mov byte ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0011CA93 jz 0x0011CA9E
        Push(c, c.eax);  // 0011CA95 push eax
        CallAt(c, 0x002F5E10, 0x0011CA9B);  // 0011CA96 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011CA9B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x84Cu);  // 0011CA9E mov eax, [esi+0x84C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011CAA6 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0011CAAB jz 0x0011CAB6
        Push(c, c.eax);  // 0011CAAD push eax
        CallAt(c, 0x002F5E10, 0x0011CAB3);  // 0011CAAE call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011CAB3 add esp, 0x04
    }
    c.ecx = c.esi;  // 0011CAB6 mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011CAB8 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011CAC5);  // 0011CAC0 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011CAC5 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011CAC9 pop esi
    W32(c.fs_base, c.ecx);  // 0011CACA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011CAD1 add esp, 0x10
    return Ret(c);  // 0011CAD4 ret
}

// PianoLupoWadLevel_DeletingDtor (0011CB50): piano_lupo_wad::Level's destructor (0x11CB70), freed when the flag asks
void PianoLupoWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011CB50 push esi
    c.esi = c.ecx;  // 0011CB51 mov esi, ecx
    CallAt(c, 0x0011CB70, 0x0011CB58);  // 0011CB53 call 0x0011CB70
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011CB5D jz 0x0011CB68
        Push(c, c.esi);  // 0011CB5F push esi
        CallAt(c, 0x002F5E10, 0x0011CB65);  // 0011CB60 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011CB65 add esp, 0x04
    }
    c.eax = c.esi;  // 0011CB68 mov eax, esi
    c.esi = Pop(c);  // 0011CB6A pop esi
    return Ret(c, 0x4);  // 0011CB6B ret 0x04
}

// TroinaWadLevel_DeletingDtor (0011CCB0): troina_wad::Level's destructor (0x11CCD0), freed when the flag asks
void TroinaWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011CCB0 push esi
    c.esi = c.ecx;  // 0011CCB1 mov esi, ecx
    CallAt(c, 0x0011CCD0, 0x0011CCB8);  // 0011CCB3 call 0x0011CCD0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011CCBD jz 0x0011CCC8
        Push(c, c.esi);  // 0011CCBF push esi
        CallAt(c, 0x002F5E10, 0x0011CCC5);  // 0011CCC0 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011CCC5 add esp, 0x04
    }
    c.eax = c.esi;  // 0011CCC8 mov eax, esi
    c.esi = Pop(c);  // 0011CCCA pop esi
    return Ret(c, 0x4);  // 0011CCCB ret 0x04
}

// TroinaWadLevel_Dtor (0011CCD0): troina_wad::Level's destructor: frees its script buffer, then util_wad::Level's (0x11AD40)
void TroinaWadLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011CCD0 push 0xFFFFFFFF
    Push(c, 0x35B5C8u);  // 0011CCD2 push 0x35B5C8
    c.eax = R32(c.fs_base);  // 0011CCD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011CCDD push eax
    W32(c.fs_base, c.esp);  // 0011CCDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011CCE5 push ecx
    Push(c, c.esi);  // 0011CCE6 push esi
    c.esi = c.ecx;  // 0011CCE7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011CCE9 mov [esp+0x04], esi
    W32(c.esi, 0x815830u);  // 0011CCED mov dword ptr [esi], 0x815830
    c.eax = R32(c.esi + 0x930u);  // 0011CCF3 mov eax, [esi+0x930]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 0011CCFB mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0011CD03 jz 0x0011CD0E
        Push(c, c.eax);  // 0011CD05 push eax
        CallAt(c, 0x002F5E10, 0x0011CD0B);  // 0011CD06 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011CD0B add esp, 0x04
    }
    c.ecx = c.esi;  // 0011CD0E mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011CD10 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011CD1D);  // 0011CD18 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011CD1D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011CD21 pop esi
    W32(c.fs_base, c.ecx);  // 0011CD22 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011CD29 add esp, 0x10
    return Ret(c);  // 0011CD2C ret
}

// ScrObj_GetString_A98 (0011CD30): a script string from the object's handle through the script interface (0x922A98), copied to the result
void ScrObj_GetString_A98(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011CD30 push 0xFFFFFFFF
    Push(c, 0x35B601u);  // 0011CD32 push 0x35B601
    c.eax = R32(c.fs_base);  // 0011CD37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011CD3D push eax
    W32(c.fs_base, c.esp);  // 0011CD3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011CD45 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011CD48 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011CD4F mov eax, [ecx]
    Push(c, c.esi);  // 0011CD51 push esi
    Push(c, c.eax);  // 0011CD52 push eax
    c.ecx = c.esp + 0xCu;  // 0011CD53 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011CD57 push ecx
    CallAt(c, R32(0x922A98u), 0x0011CD5E);  // 0011CD58 call [0x00922A98]
    c.esp = c.esp + 0x8u;  // 0011CD5E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011CD61 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011CD65 push eax
    c.ecx = c.esi;  // 0011CD66 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011CD68 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011CD75);  // 0011CD70 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x8u;  // 0011CD75 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011CD79 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011CD81 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011CD8B);  // 0011CD86 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011CD8B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011CD8F mov eax, esi
    c.esi = Pop(c);  // 0011CD91 pop esi
    W32(c.fs_base, c.ecx);  // 0011CD92 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011CD99 add esp, 0x14
    return Ret(c, 0x4);  // 0011CD9C ret 0x04
}

// Wad_Call52BD10 (0011CDA0): 0x52BD10 on the object 0xC bytes back with the key 0x9C1519AC
void Wad_Call52BD10(X86Context& c) {
    Push(c, c.ecx);  // 0011CDA0 push ecx
    Push(c, c.esi);  // 0011CDA1 push esi
    c.esi = R32(c.esp + 0xCu);  // 0011CDA2 mov esi, [esp+0x0C]
    Push(c, 0x9C1519ACu);  // 0011CDA6 push 0x9C1519AC
    Push(c, c.esi);  // 0011CDAB push esi
    c.ecx = c.ecx + 0xFFFFFFF4u;  // 0011CDAC add ecx, 0xFFFFFFF4
    W32(c.esp + 0xCu, 0x0u);  // 0011CDAF mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0052BD10, 0x0011CDBC);  // 0011CDB7 call 0x0052BD10
    c.eax = c.esi;  // 0011CDBC mov eax, esi
    c.esi = Pop(c);  // 0011CDBE pop esi
    c.ecx = Pop(c);  // 0011CDBF pop ecx
    return Ret(c, 0x4);  // 0011CDC0 ret 0x04
}

// OmahaBeachWadLevel_DeletingDtor (0011CDF0): omaha_beach_wad::Level's destructor (0x11CE10), freed when the flag asks
void OmahaBeachWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011CDF0 push esi
    c.esi = c.ecx;  // 0011CDF1 mov esi, ecx
    CallAt(c, 0x0011CE10, 0x0011CDF8);  // 0011CDF3 call 0x0011CE10
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011CDFD jz 0x0011CE08
        Push(c, c.esi);  // 0011CDFF push esi
        CallAt(c, 0x002F5E10, 0x0011CE05);  // 0011CE00 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011CE05 add esp, 0x04
    }
    c.eax = c.esi;  // 0011CE08 mov eax, esi
    c.esi = Pop(c);  // 0011CE0A pop esi
    return Ret(c, 0x4);  // 0011CE0B ret 0x04
}

// ScrIface_Call5C8 (0011D010): the script interface's 0x9225C8 with a handle, five arguments and a 1
void ScrIface_Call5C8(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 0011D010 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 0011D014 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0011D018 mov edx, [esp+0x10]
    Push(c, 0x1u);  // 0011D01C push 0x01
    Push(c, c.eax);  // 0011D01E push eax
    c.eax = R32(c.esp + 0x14u);  // 0011D01F mov eax, [esp+0x14]
    Push(c, c.ecx);  // 0011D023 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0011D024 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 0011D028 push edx
    c.edx = R32(c.esp + 0x14u);  // 0011D029 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0011D02D push eax
    c.eax = R32(c.edx);  // 0011D02E mov eax, [edx]
    Push(c, c.ecx);  // 0011D030 push ecx
    Push(c, c.eax);  // 0011D031 push eax
    CallAt(c, R32(0x9225C8u), 0x0011D038);  // 0011D032 call [0x009225C8]
    c.esp = c.esp + 0x1Cu;  // 0011D038 add esp, 0x1C
    return Ret(c);  // 0011D03B ret
}

// ScrParams_InitDefaults (0011D040): fills a parameter block: 3, 13, 0.5, 0x83ECE8, 1.0 and 0.5 (after the undefined values)
void ScrParams_InitDefaults(X86Context& c) {
    LoadSS(c, 1, R32(0x83ECE8u));  // 0011D040 movss xmm1, dword ptr [0x0083ECE8]
    c.eax = c.ecx;  // 0011D048 mov eax, ecx
    c.ecx = R32(0x922EC0u);  // 0011D04A mov ecx, [0x00922EC0]
    W32(c.eax, c.ecx);  // 0011D050 mov [eax], ecx
    c.edx = R32(0x922EC0u);  // 0011D052 mov edx, [0x00922EC0]
    W32(c.eax + 0x4u, c.edx);  // 0011D058 mov [eax+0x04], edx
    LoadSS(c, 0, R32(0x922EACu));  // 0011D05B movss xmm0, dword ptr [0x00922EAC]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0011D063 movss [eax+0x08], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0011D068 movss xmm0, dword ptr [0x00922EAC]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0011D070 movss [eax+0x0C], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0011D075 movss xmm0, dword ptr [0x00922EAC]
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 0011D07D movss [eax+0x10], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0011D082 movss xmm0, dword ptr [0x00922EAC]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0011D08A movss [eax+0x14], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0011D08F movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 0011D097 movss [eax+0x0C], xmm1
    LoadSS(c, 1, R32(0x83EBF8u));  // 0011D09C movss xmm1, dword ptr [0x0083EBF8]
    W32(c.eax, 0x3u);  // 0011D0A4 mov dword ptr [eax], 0x03
    W32(c.eax + 0x4u, 0xDu);  // 0011D0AA mov dword ptr [eax+0x04], 0x0D
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0011D0B1 movss [eax+0x08], xmm0
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 0011D0B6 movss [eax+0x10], xmm1
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0011D0BB movss [eax+0x14], xmm0
    return Ret(c);  // 0011D0C0 ret
}

// KeyTable_GetOrAdd4FCDC42E (0011D0D0): the entry for a key in the table under key 0x4FCDC42E (0x4E9B30, 0x45E6D0), added when missing (0x4608A0); its value's address
void KeyTable_GetOrAdd4FCDC42E(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0011D0D0 sub esp, 0x10
    Push(c, c.esi);  // 0011D0D3 push esi
    Push(c, c.edi);  // 0011D0D4 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0011D0D5 mov edi, [esp+0x1C]
    Push(c, 0x4FCDC42Eu);  // 0011D0D9 push 0x4FCDC42E
    c.ecx = c.ecx + 0xFFFFFFECu;  // 0011D0DE add ecx, 0xFFFFFFEC
    W32(c.esp + 0x20u, c.edi);  // 0011D0E1 mov [esp+0x20], edi
    CallAt(c, 0x004E9B30, 0x0011D0EA);  // 0011D0E5 call 0x004E9B30
    c.esi = c.eax;  // 0011D0EA mov esi, eax
    c.eax = c.esp + 0x1Cu;  // 0011D0EC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0011D0F0 push eax
    c.ecx = c.esp + 0xCu;  // 0011D0F1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011D0F5 push ecx
    c.ecx = c.esi;  // 0011D0F6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0011D0FD);  // 0011D0F8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 0011D0FD mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0011D104 jnz 0x0011D125
        c.edx = c.esp + 0x8u;  // 0011D106 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0011D10A push edx
        c.eax = c.esp + 0x14u;  // 0011D10B lea eax, [esp+0x14]
        Push(c, c.eax);  // 0011D10F push eax
        c.ecx = c.esi;  // 0011D110 mov ecx, esi
        W32(c.esp + 0x10u, c.edi);  // 0011D112 mov [esp+0x10], edi
        W32(c.esp + 0x14u, 0x0u);  // 0011D116 mov dword ptr [esp+0x14], 0x00
        CallAt(c, 0x004608A0, 0x0011D123);  // 0011D11E call 0x004608A0
        c.eax = R32(c.eax);  // 0011D123 mov eax, [eax]
    }
    c.edi = Pop(c);  // 0011D125 pop edi
    c.eax = c.eax + 0xCu;  // 0011D126 add eax, 0x0C
    c.esi = Pop(c);  // 0011D129 pop esi
    c.esp = c.esp + 0x10u;  // 0011D12A add esp, 0x10
    return Ret(c, 0x4);  // 0011D12D ret 0x04
}

// Mons1WadLevel_DeletingDtor (0011D130): mons1_wad::Level's destructor (0x11D150), freed when the flag asks
void Mons1WadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011D130 push esi
    c.esi = c.ecx;  // 0011D131 mov esi, ecx
    CallAt(c, 0x0011D150, 0x0011D138);  // 0011D133 call 0x0011D150
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011D13D jz 0x0011D148
        Push(c, c.esi);  // 0011D13F push esi
        CallAt(c, 0x002F5E10, 0x0011D145);  // 0011D140 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D145 add esp, 0x04
    }
    c.eax = c.esi;  // 0011D148 mov eax, esi
    c.esi = Pop(c);  // 0011D14A pop esi
    return Ret(c, 0x4);  // 0011D14B ret 0x04
}

// Mons1WadLevel_Dtor (0011D150): mons1_wad::Level's destructor: frees its script buffers and two lists, then util_wad::Level's (0x11AD40)
void Mons1WadLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011D150 push 0xFFFFFFFF
    Push(c, 0x365450u);  // 0011D152 push 0x365450
    c.eax = R32(c.fs_base);  // 0011D157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011D15D push eax
    W32(c.fs_base, c.esp);  // 0011D15E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011D165 push ecx
    Push(c, c.esi);  // 0011D166 push esi
    c.esi = c.ecx;  // 0011D167 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011D169 mov [esp+0x04], esi
    W32(c.esi, 0x81D404u);  // 0011D16D mov dword ptr [esi], 0x81D404
    c.eax = R32(c.esi + 0xA64u);  // 0011D173 mov eax, [esi+0xA64]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x4u);  // 0011D17B mov dword ptr [esp+0x10], 0x04
    if (ua != 0) {  // 0011D183 jz 0x0011D18E
        Push(c, c.eax);  // 0011D185 push eax
        CallAt(c, 0x002F5E10, 0x0011D18B);  // 0011D186 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D18B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x9A4u);  // 0011D18E mov eax, [esi+0x9A4]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011D196 mov byte ptr [esp+0x10], 0x03
    if (ua != 0) {  // 0011D19B jz 0x0011D1A6
        Push(c, c.eax);  // 0011D19D push eax
        CallAt(c, 0x002F5E10, 0x0011D1A3);  // 0011D19E call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D1A3 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x964u);  // 0011D1A6 mov eax, [esi+0x964]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011D1AE mov byte ptr [esp+0x10], 0x02
    if (ua != 0) {  // 0011D1B3 jz 0x0011D1BE
        Push(c, c.eax);  // 0011D1B5 push eax
        CallAt(c, 0x002F5E10, 0x0011D1BB);  // 0011D1B6 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D1BB add esp, 0x04
    }
    c.ecx = c.esi + 0x8E0u;  // 0011D1BE lea ecx, [esi+0x8E0]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011D1C4 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0045EC50, 0x0011D1CE);  // 0011D1C9 call 0x0045EC50
    c.ecx = c.esi + 0x8B4u;  // 0011D1CE lea ecx, [esi+0x8B4]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011D1D4 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0045EBE0, 0x0011D1DE);  // 0011D1D9 call 0x0045EBE0
    c.ecx = c.esi;  // 0011D1DE mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011D1E0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011D1ED);  // 0011D1E8 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011D1ED mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011D1F1 pop esi
    W32(c.fs_base, c.ecx);  // 0011D1F2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011D1F9 add esp, 0x10
    return Ret(c);  // 0011D1FC ret
}

// EilendorfWadLevel_DeletingDtor (0011D200): eilendorf_wad::Level's destructor (0x11D220), freed when the flag asks
void EilendorfWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011D200 push esi
    c.esi = c.ecx;  // 0011D201 mov esi, ecx
    CallAt(c, 0x0011D220, 0x0011D208);  // 0011D203 call 0x0011D220
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011D20D jz 0x0011D218
        Push(c, c.esi);  // 0011D20F push esi
        CallAt(c, 0x002F5E10, 0x0011D215);  // 0011D210 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D215 add esp, 0x04
    }
    c.eax = c.esi;  // 0011D218 mov eax, esi
    c.esi = Pop(c);  // 0011D21A pop esi
    return Ret(c, 0x4);  // 0011D21B ret 0x04
}

// EilendorfWadLevel_Dtor (0011D220): eilendorf_wad::Level's destructor: releases its string and four lists, then util_wad::Level's (0x11AD40)
void EilendorfWadLevel_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011D220 push 0xFFFFFFFF
    Push(c, 0x367920u);  // 0011D222 push 0x367920
    c.eax = R32(c.fs_base);  // 0011D227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011D22D push eax
    W32(c.fs_base, c.esp);  // 0011D22E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011D235 push ecx
    Push(c, c.esi);  // 0011D236 push esi
    c.esi = c.ecx;  // 0011D237 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011D239 mov [esp+0x04], esi
    W32(c.esi, 0x820538u);  // 0011D23D mov dword ptr [esi], 0x820538
    c.ecx = c.esi + 0x95Cu;  // 0011D243 lea ecx, [esi+0x95C]
    W32(c.esp + 0x10u, 0x4u);  // 0011D249 mov dword ptr [esp+0x10], 0x04
    CallAt(c, 0x0011D640, 0x0011D256);  // 0011D251 call 0x0011D640
    c.ecx = c.esi + 0x910u;  // 0011D256 lea ecx, [esi+0x910]
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011D25C mov byte ptr [esp+0x10], 0x03
    CallAt(c, 0x0045EBE0, 0x0011D266);  // 0011D261 call 0x0045EBE0
    c.ecx = c.esi + 0x8D4u;  // 0011D266 lea ecx, [esi+0x8D4]
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011D26C mov byte ptr [esp+0x10], 0x02
    CallAt(c, 0x0045EC50, 0x0011D276);  // 0011D271 call 0x0045EC50
    c.ecx = c.esi + 0x8A0u;  // 0011D276 lea ecx, [esi+0x8A0]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011D27C mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0045EC50, 0x0011D286);  // 0011D281 call 0x0045EC50
    c.ecx = c.esi + 0x858u;  // 0011D286 lea ecx, [esi+0x858]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011D28C mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0045EC50, 0x0011D296);  // 0011D291 call 0x0045EC50
    c.ecx = c.esi;  // 0011D296 mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011D298 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011D2A5);  // 0011D2A0 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011D2A5 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011D2A9 pop esi
    W32(c.fs_base, c.ecx);  // 0011D2AA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011D2B1 add esp, 0x10
    return Ret(c);  // 0011D2B4 ret
}

// ScrRecord_Construct (0011D2D0): zeroes a record's first two fields, sets the third to the undefined int and constructs its two members (0x78C6A0, 0x78C720)
void ScrRecord_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011D2D0 push 0xFFFFFFFF
    Push(c, 0x3697BBu);  // 0011D2D2 push 0x3697BB
    c.eax = R32(c.fs_base);  // 0011D2D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011D2DD push eax
    W32(c.fs_base, c.esp);  // 0011D2DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011D2E5 sub esp, 0x08
    Push(c, c.esi);  // 0011D2E8 push esi
    c.esi = c.ecx;  // 0011D2E9 mov esi, ecx
    W32(c.esi, 0x0u);  // 0011D2EB mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 0011D2F1 mov dword ptr [esi+0x04], 0x00
    c.eax = R32(0x922EC0u);  // 0011D2F8 mov eax, [0x00922EC0]
    c.edx = c.esp + 0x7u;  // 0011D2FD lea edx, [esp+0x07]
    W32(c.esi + 0x8u, c.eax);  // 0011D301 mov [esi+0x08], eax
    Push(c, c.edx);  // 0011D304 push edx
    c.eax = c.esp + 0xBu;  // 0011D305 lea eax, [esp+0x0B]
    c.ecx = c.esi + 0xCu;  // 0011D309 lea ecx, [esi+0x0C]
    Push(c, c.eax);  // 0011D30C push eax
    W32(c.esp + 0x10u, c.esi);  // 0011D30D mov [esp+0x10], esi
    CallAt(c, 0x0078C6A0, 0x0011D316);  // 0011D311 call 0x0078C6A0
    c.ecx = c.esp + 0x7u;  // 0011D316 lea ecx, [esp+0x07]
    Push(c, c.ecx);  // 0011D31A push ecx
    c.edx = c.esp + 0xBu;  // 0011D31B lea edx, [esp+0x0B]
    Push(c, c.edx);  // 0011D31F push edx
    c.ecx = c.esi + 0x34u;  // 0011D320 lea ecx, [esi+0x34]
    W32(c.esp + 0x1Cu, 0x0u);  // 0011D323 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0078C720, 0x0011D330);  // 0011D32B call 0x0078C720
    c.ecx = R32(c.esp + 0xCu);  // 0011D330 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011D334 mov eax, esi
    c.esi = Pop(c);  // 0011D336 pop esi
    W32(c.fs_base, c.ecx);  // 0011D337 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011D33E add esp, 0x14
    return Ret(c);  // 0011D341 ret
}

// BuchholzWadLevel_DeletingDtor (0011D370): buchholz_wad::Level's destructor (0x11D390), freed when the flag asks
void BuchholzWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011D370 push esi
    c.esi = c.ecx;  // 0011D371 mov esi, ecx
    CallAt(c, 0x0011D390, 0x0011D378);  // 0011D373 call 0x0011D390
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011D37D jz 0x0011D388
        Push(c, c.esi);  // 0011D37F push esi
        CallAt(c, 0x002F5E10, 0x0011D385);  // 0011D380 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D385 add esp, 0x04
    }
    c.eax = c.esi;  // 0011D388 mov eax, esi
    c.esi = Pop(c);  // 0011D38A pop esi
    return Ret(c, 0x4);  // 0011D38B ret 0x04
}

// BuchholzWadLevel_Dtor (0011D390): buchholz_wad::Level's destructor: destroys its members and buffer, then util_wad::Level's (0x11AD40)
void BuchholzWadLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011D390 push 0xFFFFFFFF
    Push(c, 0x369BACu);  // 0011D392 push 0x369BAC
    c.eax = R32(c.fs_base);  // 0011D397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011D39D push eax
    W32(c.fs_base, c.esp);  // 0011D39E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011D3A5 push ecx
    Push(c, c.esi);  // 0011D3A6 push esi
    c.esi = c.ecx;  // 0011D3A7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011D3A9 mov [esp+0x04], esi
    W32(c.esi, 0x821F34u);  // 0011D3AD mov dword ptr [esi], 0x821F34
    c.ecx = c.esi + 0x968u;  // 0011D3B3 lea ecx, [esi+0x968]
    W32(c.esp + 0x10u, 0x6u);  // 0011D3B9 mov dword ptr [esp+0x10], 0x06
    CallAt(c, 0x0078D830, 0x0011D3C6);  // 0011D3C1 call 0x0078D830
    c.ecx = c.esi + 0x938u;  // 0011D3C6 lea ecx, [esi+0x938]
    W8(c.esp + 0x10u, uint8_t(0x5u));  // 0011D3CC mov byte ptr [esp+0x10], 0x05
    CallAt(c, 0x0078D910, 0x0011D3D6);  // 0011D3D1 call 0x0078D910
    c.eax = R32(c.esi + 0x91Cu);  // 0011D3D6 mov eax, [esi+0x91C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x4u));  // 0011D3DE mov byte ptr [esp+0x10], 0x04
    if (ua != 0) {  // 0011D3E3 jz 0x0011D3EE
        Push(c, c.eax);  // 0011D3E5 push eax
        CallAt(c, 0x002F5E10, 0x0011D3EB);  // 0011D3E6 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D3EB add esp, 0x04
    }
    c.ecx = c.esi + 0x8D8u;  // 0011D3EE lea ecx, [esi+0x8D8]
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011D3F4 mov byte ptr [esp+0x10], 0x03
    CallAt(c, 0x0045F1A0, 0x0011D3FE);  // 0011D3F9 call 0x0045F1A0
    c.ecx = c.esi + 0x8A8u;  // 0011D3FE lea ecx, [esi+0x8A8]
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011D404 mov byte ptr [esp+0x10], 0x02
    CallAt(c, 0x00464B70, 0x0011D40E);  // 0011D409 call 0x00464B70
    c.ecx = c.esi + 0x87Cu;  // 0011D40E lea ecx, [esi+0x87C]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011D414 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0045FE40, 0x0011D41E);  // 0011D419 call 0x0045FE40
    c.ecx = c.esi + 0x840u;  // 0011D41E lea ecx, [esi+0x840]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011D424 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0078D8A0, 0x0011D42E);  // 0011D429 call 0x0078D8A0
    c.ecx = c.esi;  // 0011D42E mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011D430 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011D43D);  // 0011D438 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011D43D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011D441 pop esi
    W32(c.fs_base, c.ecx);  // 0011D442 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011D449 add esp, 0x10
    return Ret(c);  // 0011D44C ret
}

// DragonsTeethWadLevel_DeletingDtor (0011D450): dragons_teeth_wad::Level's destructor (0x11D470), freed when the flag asks
void DragonsTeethWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011D450 push esi
    c.esi = c.ecx;  // 0011D451 mov esi, ecx
    CallAt(c, 0x0011D470, 0x0011D458);  // 0011D453 call 0x0011D470
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011D45D jz 0x0011D468
        Push(c, c.esi);  // 0011D45F push esi
        CallAt(c, 0x002F5E10, 0x0011D465);  // 0011D460 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D465 add esp, 0x04
    }
    c.eax = c.esi;  // 0011D468 mov eax, esi
    c.esi = Pop(c);  // 0011D46A pop esi
    return Ret(c, 0x4);  // 0011D46B ret 0x04
}

// DragonsTeethWadLevel_Dtor (0011D470): dragons_teeth_wad::Level's destructor: frees its buffer and list, then util_wad::Level's (0x11AD40)
void DragonsTeethWadLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011D470 push 0xFFFFFFFF
    Push(c, 0x36AFA6u);  // 0011D472 push 0x36AFA6
    c.eax = R32(c.fs_base);  // 0011D477 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011D47D push eax
    W32(c.fs_base, c.esp);  // 0011D47E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011D485 push ecx
    Push(c, c.esi);  // 0011D486 push esi
    c.esi = c.ecx;  // 0011D487 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011D489 mov [esp+0x04], esi
    W32(c.esi, 0x823508u);  // 0011D48D mov dword ptr [esi], 0x823508
    c.eax = R32(c.esi + 0x8FCu);  // 0011D493 mov eax, [esi+0x8FC]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 0011D49B mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0011D4A3 jz 0x0011D4AE
        Push(c, c.eax);  // 0011D4A5 push eax
        CallAt(c, 0x002F5E10, 0x0011D4AB);  // 0011D4A6 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011D4AB add esp, 0x04
    }
    c.ecx = c.esi + 0x8ACu;  // 0011D4AE lea ecx, [esi+0x8AC]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011D4B4 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0045EBE0, 0x0011D4BE);  // 0011D4B9 call 0x0045EBE0
    c.ecx = c.esi;  // 0011D4BE mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011D4C0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011D4CD);  // 0011D4C8 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011D4CD mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011D4D1 pop esi
    W32(c.fs_base, c.ecx);  // 0011D4D2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011D4D9 add esp, 0x10
    return Ret(c);  // 0011D4DC ret
}

// Char_IsAlpha (0011D4E0): 1 for an ASCII letter, else 0
void Char_IsAlpha(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0011D4E0 mov al, byte ptr [esp+0x04]
    if (int8_t((c.eax & 0xFF)) >= int8_t(0x61u)) {  // 0011D4E6 jl 0x0011D4EC
        if (int8_t((c.eax & 0xFF)) <= int8_t(0x7Au)) goto loc_0011D4F4;  // 0011D4EA jle 0x0011D4F4
    }
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0011D4F7;  // 0011D4EE jl 0x0011D4F7
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0011D4F7;  // 0011D4F2 jnle 0x0011D4F7
loc_0011D4F4:
    SetLow8(c.eax, 0x1u);  // 0011D4F4 mov al, 0x01
    return Ret(c);  // 0011D4F6 ret
loc_0011D4F7:
    SetLow8(c.eax, 0u);  // 0011D4F7 xor al, al
    return Ret(c);  // 0011D4F9 ret
}

// Str_ComparePrefix (0011D8F0): compares two strings until either ends: -1, 0 or 1
void Str_ComparePrefix(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 0011D8F0 mov edx, [esp+0x04]
    ua = uint32_t(R8(c.edx)); ub = 0x0u;
    Push(c, c.esi);  // 0011D8F7 push esi
    c.esi = R32(c.esp + 0xCu);  // 0011D8F8 mov esi, [esp+0x0C]
    if (ua == ub) goto loc_0011D915;  // 0011D8FC jz 0x0011D915
    c.edi = c.edi;  // 0011D8FE mov edi, edi
loc_0011D900:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 0011D900 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) == 0) goto loc_0011D915;  // 0011D904 jz 0x0011D915
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 0011D906 mov cl, byte ptr [edx]
    c.edx = c.edx + 1u;  // 0011D908 inc edx
    c.esi = c.esi + 1u;  // 0011D909 inc esi
    if (int8_t((c.ecx & 0xFF)) < int8_t((c.eax & 0xFF))) goto loc_0011D919;  // 0011D90C jl 0x0011D919
    if (int8_t((c.ecx & 0xFF)) > int8_t((c.eax & 0xFF))) goto loc_0011D91E;  // 0011D90E jnle 0x0011D91E
    if (uint32_t(R8(c.edx)) != 0x0u) goto loc_0011D900;  // 0011D913 jnz 0x0011D900
loc_0011D915:
    c.eax = 0u;  // 0011D915 xor eax, eax
    c.esi = Pop(c);  // 0011D917 pop esi
    return Ret(c);  // 0011D918 ret
loc_0011D919:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0011D919 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 0011D91C pop esi
    return Ret(c);  // 0011D91D ret
loc_0011D91E:
    c.eax = 0x1u;  // 0011D91E mov eax, 0x01
    c.esi = Pop(c);  // 0011D923 pop esi
    return Ret(c);  // 0011D924 ret
}

// ScrIface_KeyOf (0011DA60): tail jump to the script interface's key of a text (0x9229E0)
void ScrIface_KeyOf(X86Context& c) {
    return Jump(c, R32(0x9229E0u));  // 0011DA60 jmp [0x009229E0]
}

// KeyCompare_Int (0011DA70): 1 when the text as an int (0x1EEB81) equals the value
void KeyCompare_Int(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011DA70 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0011DA74 push eax
    CallAt(c, 0x001EEB81, 0x0011DA7A);  // 0011DA75 call 0x001EEB81
    c.edx = R32(c.esp + 0x8u);  // 0011DA7A mov edx, [esp+0x08]
    c.ecx = 0u;  // 0011DA7E xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0011DA80 add esp, 0x04
    SetLow8(c.ecx, (c.edx == c.eax) ? 1u : 0u);  // 0011DA85 setz cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0011DA88 mov al, cl
    return Ret(c);  // 0011DA8A ret
}

// KeyCompare_Float (0011DA90): 1 when the text as a float (0x1EF056) equals the value
void KeyCompare_Float(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(c.esp + 0x8u);  // 0011DA90 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0011DA94 push eax
    CallAt(c, 0x001EF056, 0x0011DA9A);  // 0011DA95 call 0x001EF056
    x87_push(c, double(F(c.esp + 0x8u)));  // 0011DA9A fld [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0011DA9E add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0011DAA1 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0011DAA3 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0011DAA5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0011DAA9 jp 0x0011DAB1
        c.eax = 0x1u;  // 0011DAAB mov eax, 0x01
        return Ret(c);  // 0011DAB0 ret
    }
    c.eax = 0u;  // 0011DAB1 xor eax, eax
    return Ret(c);  // 0011DAB3 ret
}

// KeyCallback_ReturnZero (0011DAE0): returns 0
void KeyCallback_ReturnZero(X86Context& c) {
    c.eax = 0u;  // 0011DAE0 xor eax, eax
    return Ret(c);  // 0011DAE2 ret
}

// KeyCallback_ReturnZero2 (0011DAF0): returns 0
void KeyCallback_ReturnZero2(X86Context& c) {
    c.eax = 0u;  // 0011DAF0 xor eax, eax
    return Ret(c);  // 0011DAF2 ret
}

// KeyCallback_Nop (0011DB00): an empty function (ret)
void KeyCallback_Nop(X86Context& c) {
    return Ret(c);  // 0011DB00 ret
}

// KeyCallback_ReturnFalse (0011DB10): returns 0 in al
void KeyCallback_ReturnFalse(X86Context& c) {
    SetLow8(c.eax, 0u);  // 0011DB10 xor al, al
    return Ret(c);  // 0011DB12 ret
}

// ScrIface_Jump9E8 (0011DB20): tail jump to the script interface's 0x9229E8
void ScrIface_Jump9E8(X86Context& c) {
    return Jump(c, R32(0x9229E8u));  // 0011DB20 jmp [0x009229E8]
}

// ScrTriple_Zero (0011DB30): zeroes three fields and returns the object
void ScrTriple_Zero(X86Context& c) {
    c.eax = c.ecx;  // 0011DB30 mov eax, ecx
    c.ecx = 0u;  // 0011DB32 xor ecx, ecx
    W32(c.eax, c.ecx);  // 0011DB34 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 0011DB36 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 0011DB39 mov [eax+0x08], ecx
    return Ret(c);  // 0011DB3C ret
}

// ScrString_AssignChar (0011DE00): makes the string one character long (reusing an unshared rep, else a new one)
void ScrString_AssignChar(X86Context& c) {
    Push(c, c.esi);  // 0011DE00 push esi
    c.esi = c.ecx;  // 0011DE01 mov esi, ecx
    c.eax = R32(c.esi);  // 0011DE03 mov eax, [esi]
    if (c.eax == 0) goto loc_0011DE3F;  // 0011DE07 jz 0x0011DE3F
    if (uint32_t(R16(c.eax + 0x4u)) == 0x1u) {  // 0011DE0E jnz 0x0011DE2B
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 0011DE10 mov cl, byte ptr [esp+0x08]
        W8(c.eax + 0x6u, uint8_t((c.ecx & 0xFF)));  // 0011DE14 mov byte ptr [eax+0x06], cl
        c.edx = R32(c.esi);  // 0011DE17 mov edx, [esi]
        W8(c.edx + 0x7u, uint8_t(0x0u));  // 0011DE19 mov byte ptr [edx+0x07], 0x00
        c.eax = R32(c.esi);  // 0011DE1D mov eax, [esi]
        W16(c.eax + 0x2u, uint16_t(0x1u));  // 0011DE1F mov word ptr [eax+0x02], 0x01
        c.eax = c.esi;  // 0011DE25 mov eax, esi
        c.esi = Pop(c);  // 0011DE27 pop esi
        return Ret(c, 0x4);  // 0011DE28 ret 0x04
    }
    W16(c.eax + 0x4u, uint16_t(uint32_t(R16(c.eax + 0x4u)) - 1u));  // 0011DE2B dec word ptr [eax+0x04]
    if (int16_t(uint32_t(R16(c.eax + 0x4u))) > int16_t(0x0u)) goto loc_0011DE3F;  // 0011DE34 jnle 0x0011DE3F
    Push(c, c.eax);  // 0011DE36 push eax
    CallAt(c, 0x002F5E10, 0x0011DE3C);  // 0011DE37 call 0x002F5E10   <<Scr_Free
    c.esp = c.esp + 0x4u;  // 0011DE3C add esp, 0x04
loc_0011DE3F:
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 0011DE3F mov cl, byte ptr [esp+0x08]
    Push(c, 0x0u);  // 0011DE43 push 0x00
    c.edx = c.esp + 0xCu;  // 0011DE45 lea edx, [esp+0x0C]
    Push(c, 0x1u);  // 0011DE49 push 0x01
    Push(c, c.edx);  // 0011DE4B push edx
    W8(c.esp + 0x14u, uint8_t((c.ecx & 0xFF)));  // 0011DE4C mov byte ptr [esp+0x14], cl
    W8(c.esp + 0x15u, uint8_t(0x0u));  // 0011DE50 mov byte ptr [esp+0x15], 0x00
    CallAt(c, 0x0011DCD0, 0x0011DE5A);  // 0011DE55 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011DE5A mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011DE5C add esp, 0x0C
    c.eax = c.esi;  // 0011DE5F mov eax, esi
    c.esi = Pop(c);  // 0011DE61 pop esi
    return Ret(c, 0x4);  // 0011DE62 ret 0x04
}

// ScrString_FromIntA (0011DE70): a script string of an int (the format at 0x8325B8)
void ScrString_FromIntA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011DE70 mov eax, [esp+0x04]
    c.esp = c.esp - 0x10u;  // 0011DE74 sub esp, 0x10
    Push(c, c.esi);  // 0011DE77 push esi
    Push(c, c.eax);  // 0011DE78 push eax
    c.esi = c.ecx;  // 0011DE79 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011DE7B lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011DE7F push 0x8325B8
    Push(c, c.ecx);  // 0011DE84 push ecx
    CallAt(c, R32(0x922158u), 0x0011DE8B);  // 0011DE85 call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 0011DE8B mov dl, byte ptr [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0011DE8F add esp, 0x0C
    c.ecx = 0u;  // 0011DE92 xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011DE96 lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011DEA9;  // 0011DE9A jz 0x0011DEA9
    c.esp = c.esp;  // 0011DE9C lea esp, [esp]
loc_0011DEA0:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011DEA0 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011DEA3 inc eax
    c.ecx = c.ecx + 1u;  // 0011DEA4 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011DEA0;  // 0011DEA7 jnz 0x0011DEA0
loc_0011DEA9:
    Push(c, 0x0u);  // 0011DEA9 push 0x00
    Push(c, c.ecx);  // 0011DEAB push ecx
    c.edx = c.esp + 0xCu;  // 0011DEAC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0011DEB0 push edx
    CallAt(c, 0x0011DCD0, 0x0011DEB6);  // 0011DEB1 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011DEB6 mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011DEB8 add esp, 0x0C
    c.eax = c.esi;  // 0011DEBB mov eax, esi
    c.esi = Pop(c);  // 0011DEBD pop esi
    c.esp = c.esp + 0x10u;  // 0011DEBE add esp, 0x10
    return Ret(c, 0x4);  // 0011DEC1 ret 0x04
}

// ScrString_FromFloatA (0011DF30): a script string of a float (the format at 0x8324D4)
void ScrString_FromFloatA(X86Context& c) {
    uint32_t ua = 0;
    x87_push(c, double(F(c.esp + 0x4u)));  // 0011DF30 fld [esp+0x04]
    c.esp = c.esp - 0x80u;  // 0011DF34 sub esp, 0x80
    Push(c, c.esi);  // 0011DF3A push esi
    c.esp = c.esp - 0x8u;  // 0011DF3B sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0011DF3E fstp [esp]
    c.eax = c.esp + 0xCu;  // 0011DF41 lea eax, [esp+0x0C]
    Push(c, 0x8324D4u);  // 0011DF45 push 0x8324D4
    Push(c, c.eax);  // 0011DF4A push eax
    c.esi = c.ecx;  // 0011DF4B mov esi, ecx
    CallAt(c, R32(0x922158u), 0x0011DF53);  // 0011DF4D call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x14u)));  // 0011DF53 mov dl, byte ptr [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0011DF57 add esp, 0x10
    c.ecx = 0u;  // 0011DF5A xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011DF5E lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011DF6D;  // 0011DF62 jz 0x0011DF6D
loc_0011DF64:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011DF64 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011DF67 inc eax
    c.ecx = c.ecx + 1u;  // 0011DF68 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011DF64;  // 0011DF6B jnz 0x0011DF64
loc_0011DF6D:
    Push(c, 0x0u);  // 0011DF6D push 0x00
    Push(c, c.ecx);  // 0011DF6F push ecx
    c.ecx = c.esp + 0xCu;  // 0011DF70 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011DF74 push ecx
    CallAt(c, 0x0011DCD0, 0x0011DF7A);  // 0011DF75 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011DF7A mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011DF7C add esp, 0x0C
    c.eax = c.esi;  // 0011DF7F mov eax, esi
    c.esi = Pop(c);  // 0011DF81 pop esi
    c.esp = c.esp + 0x80u;  // 0011DF82 add esp, 0x80
    return Ret(c, 0x4);  // 0011DF88 ret 0x04
}

// ScrString_FromIntB (0011DF90): a script string of an int (the format at 0x8325B8)
void ScrString_FromIntB(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011DF90 mov eax, [esp+0x04]
    c.esp = c.esp - 0x10u;  // 0011DF94 sub esp, 0x10
    Push(c, c.esi);  // 0011DF97 push esi
    Push(c, c.eax);  // 0011DF98 push eax
    c.esi = c.ecx;  // 0011DF99 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011DF9B lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011DF9F push 0x8325B8
    Push(c, c.ecx);  // 0011DFA4 push ecx
    CallAt(c, R32(0x922158u), 0x0011DFAB);  // 0011DFA5 call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 0011DFAB mov dl, byte ptr [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0011DFAF add esp, 0x0C
    c.ecx = 0u;  // 0011DFB2 xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011DFB6 lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011DFC9;  // 0011DFBA jz 0x0011DFC9
    c.esp = c.esp;  // 0011DFBC lea esp, [esp]
loc_0011DFC0:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011DFC0 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011DFC3 inc eax
    c.ecx = c.ecx + 1u;  // 0011DFC4 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011DFC0;  // 0011DFC7 jnz 0x0011DFC0
loc_0011DFC9:
    Push(c, 0x0u);  // 0011DFC9 push 0x00
    Push(c, c.ecx);  // 0011DFCB push ecx
    c.edx = c.esp + 0xCu;  // 0011DFCC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0011DFD0 push edx
    CallAt(c, 0x0011DCD0, 0x0011DFD6);  // 0011DFD1 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011DFD6 mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011DFD8 add esp, 0x0C
    c.eax = c.esi;  // 0011DFDB mov eax, esi
    c.esi = Pop(c);  // 0011DFDD pop esi
    c.esp = c.esp + 0x10u;  // 0011DFDE add esp, 0x10
    return Ret(c, 0x4);  // 0011DFE1 ret 0x04
}

// ScrString_FromFloat (0011DFF0): a script string of a float (the format at 0x8325B4)
void ScrString_FromFloat(X86Context& c) {
    uint32_t ua = 0;
    x87_push(c, double(F(c.esp + 0x4u)));  // 0011DFF0 fld [esp+0x04]
    c.esp = c.esp - 0x80u;  // 0011DFF4 sub esp, 0x80
    Push(c, c.esi);  // 0011DFFA push esi
    c.esp = c.esp - 0x8u;  // 0011DFFB sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0011DFFE fstp [esp]
    c.eax = c.esp + 0xCu;  // 0011E001 lea eax, [esp+0x0C]
    Push(c, 0x8325B4u);  // 0011E005 push 0x8325B4
    Push(c, c.eax);  // 0011E00A push eax
    c.esi = c.ecx;  // 0011E00B mov esi, ecx
    CallAt(c, R32(0x922158u), 0x0011E013);  // 0011E00D call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x14u)));  // 0011E013 mov dl, byte ptr [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0011E017 add esp, 0x10
    c.ecx = 0u;  // 0011E01A xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011E01E lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011E02D;  // 0011E022 jz 0x0011E02D
loc_0011E024:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011E024 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011E027 inc eax
    c.ecx = c.ecx + 1u;  // 0011E028 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011E024;  // 0011E02B jnz 0x0011E024
loc_0011E02D:
    Push(c, 0x0u);  // 0011E02D push 0x00
    Push(c, c.ecx);  // 0011E02F push ecx
    c.ecx = c.esp + 0xCu;  // 0011E030 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011E034 push ecx
    CallAt(c, 0x0011DCD0, 0x0011E03A);  // 0011E035 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011E03A mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011E03C add esp, 0x0C
    c.eax = c.esi;  // 0011E03F mov eax, esi
    c.esi = Pop(c);  // 0011E041 pop esi
    c.esp = c.esp + 0x80u;  // 0011E042 add esp, 0x80
    return Ret(c, 0x4);  // 0011E048 ret 0x04
}

// ScrString_FromIntC (0011E050): a script string of an int (the format at 0x8325B8)
void ScrString_FromIntC(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011E050 mov eax, [esp+0x04]
    c.esp = c.esp - 0x10u;  // 0011E054 sub esp, 0x10
    Push(c, c.esi);  // 0011E057 push esi
    Push(c, c.eax);  // 0011E058 push eax
    c.esi = c.ecx;  // 0011E059 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011E05B lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011E05F push 0x8325B8
    Push(c, c.ecx);  // 0011E064 push ecx
    CallAt(c, R32(0x922158u), 0x0011E06B);  // 0011E065 call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 0011E06B mov dl, byte ptr [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0011E06F add esp, 0x0C
    c.ecx = 0u;  // 0011E072 xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011E076 lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011E089;  // 0011E07A jz 0x0011E089
    c.esp = c.esp;  // 0011E07C lea esp, [esp]
loc_0011E080:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011E080 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011E083 inc eax
    c.ecx = c.ecx + 1u;  // 0011E084 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011E080;  // 0011E087 jnz 0x0011E080
loc_0011E089:
    Push(c, 0x0u);  // 0011E089 push 0x00
    Push(c, c.ecx);  // 0011E08B push ecx
    c.edx = c.esp + 0xCu;  // 0011E08C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0011E090 push edx
    CallAt(c, 0x0011DCD0, 0x0011E096);  // 0011E091 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011E096 mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011E098 add esp, 0x0C
    c.eax = c.esi;  // 0011E09B mov eax, esi
    c.esi = Pop(c);  // 0011E09D pop esi
    c.esp = c.esp + 0x10u;  // 0011E09E add esp, 0x10
    return Ret(c, 0x4);  // 0011E0A1 ret 0x04
}

// ScrString_FromBool (0011E0B0): a script string "true" or "false" (0x833C78, 0x833C80)
void ScrString_FromBool(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0011E0B0 mov al, byte ptr [esp+0x04]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 0011E0B6 push esi
    c.esi = c.ecx;  // 0011E0B7 mov esi, ecx
    Push(c, 0x0u);  // 0011E0B9 push 0x00
    if (ua != 0) {  // 0011E0BB jz 0x0011E0D4
        Push(c, 0x4u);  // 0011E0BD push 0x04
        Push(c, 0x833C78u);  // 0011E0BF push 0x833C78
        CallAt(c, 0x0011DCD0, 0x0011E0C9);  // 0011E0C4 call 0x0011DCD0
        W32(c.esi, c.eax);  // 0011E0C9 mov [esi], eax
        c.esp = c.esp + 0xCu;  // 0011E0CB add esp, 0x0C
        c.eax = c.esi;  // 0011E0CE mov eax, esi
        c.esi = Pop(c);  // 0011E0D0 pop esi
        return Ret(c, 0x4);  // 0011E0D1 ret 0x04
    }
    Push(c, 0x5u);  // 0011E0D4 push 0x05
    Push(c, 0x833C80u);  // 0011E0D6 push 0x833C80
    CallAt(c, 0x0011DCD0, 0x0011E0E0);  // 0011E0DB call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011E0E0 mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011E0E2 add esp, 0x0C
    c.eax = c.esi;  // 0011E0E5 mov eax, esi
    c.esi = Pop(c);  // 0011E0E7 pop esi
    return Ret(c, 0x4);  // 0011E0E8 ret 0x04
}

// ScrString_SetFloat (0011E130): sets a script string to a float's text (the format at 0x8325B4)
void ScrString_SetFloat(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 0011E130 fld [esp+0x04]
    c.esp = c.esp - 0x10u;  // 0011E134 sub esp, 0x10
    Push(c, c.esi);  // 0011E137 push esi
    c.esp = c.esp - 0x8u;  // 0011E138 sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0011E13B fstp [esp]
    c.eax = c.esp + 0xCu;  // 0011E13E lea eax, [esp+0x0C]
    Push(c, 0x8325B4u);  // 0011E142 push 0x8325B4
    Push(c, c.eax);  // 0011E147 push eax
    c.esi = c.ecx;  // 0011E148 mov esi, ecx
    CallAt(c, R32(0x922158u), 0x0011E150);  // 0011E14A call [0x00922158]
    c.esp = c.esp + 0x10u;  // 0011E150 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0011E153 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011E157 push ecx
    c.ecx = c.esi;  // 0011E158 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0011E15F);  // 0011E15A call 0x0011DD20   <<ScriptString_SetText*
    c.eax = c.esi;  // 0011E15F mov eax, esi
    c.esi = Pop(c);  // 0011E161 pop esi
    c.esp = c.esp + 0x10u;  // 0011E162 add esp, 0x10
    return Ret(c, 0x4);  // 0011E165 ret 0x04
}

// ScrString_SetVec3 (0011E170): sets a script string to a vector's text (the format at 0x823514)
void ScrString_SetVec3(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E170 mov eax, [esp+0x04]
    x87_push(c, double(F(c.eax + 0x8u)));  // 0011E174 fld [eax+0x08]
    c.esp = c.esp - 0x40u;  // 0011E177 sub esp, 0x40
    Push(c, c.esi);  // 0011E17A push esi
    c.esp = c.esp - 0x18u;  // 0011E17B sub esp, 0x18
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0011E17E fstp [esp+0x10]
    c.esi = c.ecx;  // 0011E182 mov esi, ecx
    x87_push(c, double(F(c.eax + 0x4u)));  // 0011E184 fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0011E187 fstp [esp+0x08]
    x87_push(c, double(F(c.eax)));  // 0011E18B fld [eax]
    c.eax = c.esp + 0x1Cu;  // 0011E18D lea eax, [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0011E191 fstp [esp]
    Push(c, 0x823514u);  // 0011E194 push 0x823514
    Push(c, c.eax);  // 0011E199 push eax
    CallAt(c, R32(0x922158u), 0x0011E1A0);  // 0011E19A call [0x00922158]
    c.esp = c.esp + 0x20u;  // 0011E1A0 add esp, 0x20
    c.ecx = c.esp + 0x4u;  // 0011E1A3 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011E1A7 push ecx
    c.ecx = c.esi;  // 0011E1A8 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0011E1AF);  // 0011E1AA call 0x0011DD20   <<ScriptString_SetText*
    c.eax = c.esi;  // 0011E1AF mov eax, esi
    c.esi = Pop(c);  // 0011E1B1 pop esi
    c.esp = c.esp + 0x40u;  // 0011E1B2 add esp, 0x40
    return Ret(c, 0x4);  // 0011E1B5 ret 0x04
}

// ScrString_KeyEquals (0011E3F0): 1 when the key of a script string's text equals the value
void ScrString_KeyEquals(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011E3F0 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 0011E3F4 mov eax, [eax]
    if (c.eax != 0) {  // 0011E3F8 jz 0x0011E3FF
        c.eax = c.eax + 0x6u;  // 0011E3FA add eax, 0x06
        goto loc_0011E401;  // 0011E3FD jmp 0x0011E401
    }
    c.eax = 0u;  // 0011E3FF xor eax, eax
loc_0011E401:
    Push(c, c.eax);  // 0011E401 push eax
    CallAt(c, R32(0x9229E4u), 0x0011E408);  // 0011E402 call [0x009229E4]
    c.edx = R32(c.esp + 0x8u);  // 0011E408 mov edx, [esp+0x08]
    c.ecx = 0u;  // 0011E40C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0011E40E add esp, 0x04
    SetLow8(c.ecx, (c.edx == c.eax) ? 1u : 0u);  // 0011E413 setz cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0011E416 mov al, cl
    return Ret(c);  // 0011E418 ret
}

// ScrString_KeyEqualsR (0011E420): 1 when the key of a script string's text equals the value (arguments the other way)
void ScrString_KeyEqualsR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E420 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 0011E424 mov eax, [eax]
    if (c.eax != 0) {  // 0011E428 jz 0x0011E42F
        c.eax = c.eax + 0x6u;  // 0011E42A add eax, 0x06
        goto loc_0011E431;  // 0011E42D jmp 0x0011E431
    }
    c.eax = 0u;  // 0011E42F xor eax, eax
loc_0011E431:
    Push(c, c.eax);  // 0011E431 push eax
    CallAt(c, R32(0x9229E4u), 0x0011E438);  // 0011E432 call [0x009229E4]
    c.edx = R32(c.esp + 0xCu);  // 0011E438 mov edx, [esp+0x0C]
    c.ecx = 0u;  // 0011E43C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0011E43E add esp, 0x04
    SetLow8(c.ecx, (c.edx == c.eax) ? 1u : 0u);  // 0011E443 setz cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0011E446 mov al, cl
    return Ret(c);  // 0011E448 ret
}

// ScrString_KeyDiffers (0011E450): 1 when the key of a script string's text differs from the value
void ScrString_KeyDiffers(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011E450 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 0011E454 mov eax, [eax]
    if (c.eax != 0) {  // 0011E458 jz 0x0011E45F
        c.eax = c.eax + 0x6u;  // 0011E45A add eax, 0x06
        goto loc_0011E461;  // 0011E45D jmp 0x0011E461
    }
    c.eax = 0u;  // 0011E45F xor eax, eax
loc_0011E461:
    Push(c, c.eax);  // 0011E461 push eax
    CallAt(c, R32(0x9229E4u), 0x0011E468);  // 0011E462 call [0x009229E4]
    c.edx = R32(c.esp + 0x8u);  // 0011E468 mov edx, [esp+0x08]
    c.ecx = 0u;  // 0011E46C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0011E46E add esp, 0x04
    SetLow8(c.ecx, (c.edx != c.eax) ? 1u : 0u);  // 0011E473 setnz cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0011E476 mov al, cl
    return Ret(c);  // 0011E478 ret
}

// ScrString_KeyDiffersR (0011E480): 1 when the key of a script string's text differs from the value (arguments the other way)
void ScrString_KeyDiffersR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E480 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 0011E484 mov eax, [eax]
    if (c.eax != 0) {  // 0011E488 jz 0x0011E48F
        c.eax = c.eax + 0x6u;  // 0011E48A add eax, 0x06
        goto loc_0011E491;  // 0011E48D jmp 0x0011E491
    }
    c.eax = 0u;  // 0011E48F xor eax, eax
loc_0011E491:
    Push(c, c.eax);  // 0011E491 push eax
    CallAt(c, R32(0x9229E4u), 0x0011E498);  // 0011E492 call [0x009229E4]
    c.edx = R32(c.esp + 0xCu);  // 0011E498 mov edx, [esp+0x0C]
    c.ecx = 0u;  // 0011E49C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0011E49E add esp, 0x04
    SetLow8(c.ecx, (c.edx != c.eax) ? 1u : 0u);  // 0011E4A3 setnz cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0011E4A6 mov al, cl
    return Ret(c);  // 0011E4A8 ret
}

// ScrWait_NotifyName (0011E750): the key of a name (0x9229E4) and ScrWait_Notify with it
void ScrWait_NotifyName(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011E750 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0011E754 push eax
    CallAt(c, R32(0x9229E4u), 0x0011E75B);  // 0011E755 call [0x009229E4]
    c.esp = c.esp + 0x4u;  // 0011E75B add esp, 0x04
    Push(c, c.eax);  // 0011E75E push eax
    Push(c, c.ecx);  // 0011E75F push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0011E760 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0011E764 mov eax, esp
    W32(c.eax, c.ecx);  // 0011E766 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0011E76D);  // 0011E768 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0011E76D add esp, 0x08
    return Ret(c);  // 0011E770 ret
}

// ScrString_AppendIntText (0011EC80): appends an int's text (the format at 0x8325B8) to a script string
void ScrString_AppendIntText(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011EC80 mov eax, [esp+0x04]
    c.esp = c.esp - 0x10u;  // 0011EC84 sub esp, 0x10
    Push(c, c.esi);  // 0011EC87 push esi
    Push(c, c.eax);  // 0011EC88 push eax
    c.esi = c.ecx;  // 0011EC89 mov esi, ecx
    c.ecx = c.esp + 0x8u;  // 0011EC8B lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 0011EC8F push 0x8325B8
    Push(c, c.ecx);  // 0011EC94 push ecx
    CallAt(c, R32(0x922158u), 0x0011EC9B);  // 0011EC95 call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 0011EC9B mov dl, byte ptr [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0011EC9F add esp, 0x0C
    c.ecx = 0u;  // 0011ECA2 xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011ECA6 lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011ECB9;  // 0011ECAA jz 0x0011ECB9
    c.esp = c.esp;  // 0011ECAC lea esp, [esp]
loc_0011ECB0:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011ECB0 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011ECB3 inc eax
    c.ecx = c.ecx + 1u;  // 0011ECB4 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011ECB0;  // 0011ECB7 jnz 0x0011ECB0
loc_0011ECB9:
    Push(c, c.ecx);  // 0011ECB9 push ecx
    c.edx = c.esp + 0x8u;  // 0011ECBA lea edx, [esp+0x08]
    Push(c, c.edx);  // 0011ECBE push edx
    c.ecx = c.esi;  // 0011ECBF mov ecx, esi
    CallAt(c, 0x0011E1C0, 0x0011ECC6);  // 0011ECC1 call 0x0011E1C0   <<ScriptString_AppendN*
    c.eax = c.esi;  // 0011ECC6 mov eax, esi
    c.esi = Pop(c);  // 0011ECC8 pop esi
    c.esp = c.esp + 0x10u;  // 0011ECC9 add esp, 0x10
    return Ret(c, 0x4);  // 0011ECCC ret 0x04
}

// ScrString_AppendFloat (0011ECD0): appends a float's text (the format at 0x823524) to a script string
void ScrString_AppendFloat(X86Context& c) {
    uint32_t ua = 0;
    x87_push(c, double(F(c.esp + 0x4u)));  // 0011ECD0 fld [esp+0x04]
    c.esp = c.esp - 0x20u;  // 0011ECD4 sub esp, 0x20
    Push(c, c.esi);  // 0011ECD7 push esi
    c.esp = c.esp - 0x8u;  // 0011ECD8 sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0011ECDB fstp [esp]
    c.eax = c.esp + 0xCu;  // 0011ECDE lea eax, [esp+0x0C]
    Push(c, 0x823524u);  // 0011ECE2 push 0x823524
    Push(c, c.eax);  // 0011ECE7 push eax
    c.esi = c.ecx;  // 0011ECE8 mov esi, ecx
    CallAt(c, R32(0x922158u), 0x0011ECF0);  // 0011ECEA call [0x00922158]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x14u)));  // 0011ECF0 mov dl, byte ptr [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0011ECF4 add esp, 0x10
    c.ecx = 0u;  // 0011ECF7 xor ecx, ecx
    ua = (c.edx & 0xFF);
    c.eax = c.esp + 0x4u;  // 0011ECFB lea eax, [esp+0x04]
    if (ua == 0) goto loc_0011ED0A;  // 0011ECFF jz 0x0011ED0A
loc_0011ED01:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0011ED01 mov dl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011ED04 inc eax
    c.ecx = c.ecx + 1u;  // 0011ED05 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0011ED01;  // 0011ED08 jnz 0x0011ED01
loc_0011ED0A:
    Push(c, c.ecx);  // 0011ED0A push ecx
    c.ecx = c.esp + 0x8u;  // 0011ED0B lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011ED0F push ecx
    c.ecx = c.esi;  // 0011ED10 mov ecx, esi
    CallAt(c, 0x0011E1C0, 0x0011ED17);  // 0011ED12 call 0x0011E1C0   <<ScriptString_AppendN*
    c.eax = c.esi;  // 0011ED17 mov eax, esi
    c.esi = Pop(c);  // 0011ED19 pop esi
    c.esp = c.esp + 0x20u;  // 0011ED1A add esp, 0x20
    return Ret(c, 0x4);  // 0011ED1D ret 0x04
}

// ScrObject_New (0011F100): allocates a 0xC byte script object (Scr_Alloc) and constructs it (0x11E870), 0 when the allocation fails
void ScrObject_New(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011F100 push 0xFFFFFFFF
    Push(c, 0x36B01Du);  // 0011F102 push 0x36B01D
    c.eax = R32(c.fs_base);  // 0011F107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011F10D push eax
    W32(c.fs_base, c.esp);  // 0011F10E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011F115 push ecx
    Push(c, 0x4u);  // 0011F116 push 0x04
    Push(c, 0xCu);  // 0011F118 push 0x0C
    CallAt(c, 0x002FB3D0, 0x0011F11F);  // 0011F11A call 0x002FB3D0   <<Scr_Alloc
    c.esp = c.esp + 0x8u;  // 0011F11F add esp, 0x08
    W32(c.esp, c.eax);  // 0011F122 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0011F127 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0011F12F jz 0x0011F14C
        c.ecx = R32(c.esp + 0x14u);  // 0011F131 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 0011F135 push ecx
        c.ecx = c.eax;  // 0011F136 mov ecx, eax
        CallAt(c, 0x0011E870, 0x0011F13D);  // 0011F138 call 0x0011E870
        c.ecx = R32(c.esp + 0x4u);  // 0011F13D mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 0011F141 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 0011F148 add esp, 0x10
        return Ret(c);  // 0011F14B ret
    }
    c.ecx = R32(c.esp + 0x4u);  // 0011F14C mov ecx, [esp+0x04]
    c.eax = 0u;  // 0011F150 xor eax, eax
    W32(c.fs_base, c.ecx);  // 0011F152 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011F159 add esp, 0x10
    return Ret(c);  // 0011F15C ret
}

// ScrArray_Reserve (0011F6F0): grows an array's buffer to a new capacity (0x45A410), copying the entries and freeing the old one
void ScrArray_Reserve(X86Context& c) {
    Push(c, c.ebx);  // 0011F6F0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0011F6F1 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 0011F6F5 push esi
    c.esi = c.ecx;  // 0011F6F6 mov esi, ecx
    if (c.ebx <= R32(c.esi + 0x4u)) goto loc_0011F738;  // 0011F6FB jbe 0x0011F738
    c.eax = R32(c.esi + 0x8u);  // 0011F6FD mov eax, [esi+0x08]
    Push(c, c.edi);  // 0011F700 push edi
    Push(c, c.eax);  // 0011F701 push eax
    Push(c, c.ebx);  // 0011F702 push ebx
    CallAt(c, 0x0045A410, 0x0011F708);  // 0011F703 call 0x0045A410
    c.ecx = R32(c.esi + 0x8u);  // 0011F708 mov ecx, [esi+0x08]
    c.edi = c.eax;  // 0011F70B mov edi, eax
    c.eax = 0u;  // 0011F70D xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0011F723;  // 0011F711 jbe 0x0011F723
loc_0011F713:
    c.ecx = R32(c.esi);  // 0011F713 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 0011F715 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 0011F718 mov [edi+eax*4], edx
    c.ecx = R32(c.esi + 0x8u);  // 0011F71B mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 0011F71E inc eax
    if (c.eax < c.ecx) goto loc_0011F713;  // 0011F721 jb 0x0011F713
loc_0011F723:
    c.eax = R32(c.esi);  // 0011F723 mov eax, [esi]
    if (c.eax != 0) {  // 0011F727 jz 0x0011F732
        Push(c, c.eax);  // 0011F729 push eax
        CallAt(c, 0x002F5E10, 0x0011F72F);  // 0011F72A call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011F72F add esp, 0x04
    }
    W32(c.esi, c.edi);  // 0011F732 mov [esi], edi
    W32(c.esi + 0x4u, c.ebx);  // 0011F734 mov [esi+0x04], ebx
    c.edi = Pop(c);  // 0011F737 pop edi
loc_0011F738:
    c.esi = Pop(c);  // 0011F738 pop esi
    c.ebx = Pop(c);  // 0011F739 pop ebx
    return Ret(c, 0x4);  // 0011F73A ret 0x04
}

// ScrObj_GetString_DA0 (0011F740): a script string from the object's handle through the script interface (0x922DA0), copied to the result
void ScrObj_GetString_DA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011F740 push 0xFFFFFFFF
    Push(c, 0x36B0A1u);  // 0011F742 push 0x36B0A1
    c.eax = R32(c.fs_base);  // 0011F747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011F74D push eax
    W32(c.fs_base, c.esp);  // 0011F74E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011F755 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011F758 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011F75F mov eax, [ecx]
    Push(c, c.esi);  // 0011F761 push esi
    Push(c, c.eax);  // 0011F762 push eax
    c.ecx = c.esp + 0xCu;  // 0011F763 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011F767 push ecx
    CallAt(c, R32(0x922DA0u), 0x0011F76E);  // 0011F768 call [0x00922DA0]
    c.esp = c.esp + 0x8u;  // 0011F76E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011F771 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011F775 push eax
    c.ecx = c.esi;  // 0011F776 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011F778 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011F785);  // 0011F780 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x8u;  // 0011F785 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011F789 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011F791 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011F79B);  // 0011F796 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011F79B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011F79F mov eax, esi
    c.esi = Pop(c);  // 0011F7A1 pop esi
    W32(c.fs_base, c.ecx);  // 0011F7A2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011F7A9 add esp, 0x14
    return Ret(c, 0x4);  // 0011F7AC ret 0x04
}

// ScrObj_SetHandle_DC4 (0011F820): passes a handle with the object's handle to the script interface (0x922DC4)
void ScrObj_SetHandle_DC4(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011F820 mov ecx, [ecx]
    Push(c, c.esi);  // 0011F822 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011F823 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011F827 mov eax, [esi]
    Push(c, c.eax);  // 0011F829 push eax
    Push(c, c.ecx);  // 0011F82A push ecx
    CallAt(c, R32(0x922DC4u), 0x0011F831);  // 0011F82B call [0x00922DC4]
    c.esp = c.esp + 0x8u;  // 0011F831 add esp, 0x08
    c.eax = c.esi;  // 0011F834 mov eax, esi
    c.esi = Pop(c);  // 0011F836 pop esi
    return Ret(c, 0x4);  // 0011F837 ret 0x04
}

// ScrIface_Call5D8 (0011F840): the script interface's 0x9225D8 with a handle, four arguments and a 0
void ScrIface_Call5D8(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 0011F840 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 0011F844 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0011F848 mov edx, [esp+0x0C]
    Push(c, 0x0u);  // 0011F84C push 0x00
    Push(c, c.eax);  // 0011F84E push eax
    c.eax = R32(c.esp + 0x10u);  // 0011F84F mov eax, [esp+0x10]
    Push(c, c.ecx);  // 0011F853 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0011F854 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 0011F858 push edx
    c.edx = R32(c.ecx);  // 0011F859 mov edx, [ecx]
    Push(c, c.eax);  // 0011F85B push eax
    Push(c, c.edx);  // 0011F85C push edx
    CallAt(c, R32(0x9225D8u), 0x0011F863);  // 0011F85D call [0x009225D8]
    c.esp = c.esp + 0x18u;  // 0011F863 add esp, 0x18
    return Ret(c);  // 0011F866 ret
}

// ScrIface_Call5DC (0011F870): the script interface's 0x9225DC with a handle, four arguments and a 0
void ScrIface_Call5DC(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 0011F870 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 0011F874 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0011F878 mov edx, [esp+0x0C]
    Push(c, 0x0u);  // 0011F87C push 0x00
    Push(c, c.eax);  // 0011F87E push eax
    c.eax = R32(c.esp + 0x10u);  // 0011F87F mov eax, [esp+0x10]
    Push(c, c.ecx);  // 0011F883 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0011F884 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 0011F888 push edx
    c.edx = R32(c.ecx);  // 0011F889 mov edx, [ecx]
    Push(c, c.eax);  // 0011F88B push eax
    Push(c, c.edx);  // 0011F88C push edx
    CallAt(c, R32(0x9225DCu), 0x0011F893);  // 0011F88D call [0x009225DC]
    c.esp = c.esp + 0x18u;  // 0011F893 add esp, 0x18
    return Ret(c);  // 0011F896 ret
}

// ScrIface_Call5E0 (0011F8A0): the script interface's 0x9225E0 with two handles, four arguments and a 1
void ScrIface_Call5E0(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 0011F8A0 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 0011F8A4 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0011F8A8 mov edx, [esp+0x10]
    Push(c, 0x1u);  // 0011F8AC push 0x01
    Push(c, c.eax);  // 0011F8AE push eax
    c.eax = R32(c.esp + 0x14u);  // 0011F8AF mov eax, [esp+0x14]
    Push(c, c.ecx);  // 0011F8B3 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0011F8B4 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 0011F8B8 push edx
    c.edx = R32(c.ecx);  // 0011F8B9 mov edx, [ecx]
    Push(c, c.eax);  // 0011F8BB push eax
    c.eax = R32(c.esp + 0x18u);  // 0011F8BC mov eax, [esp+0x18]
    c.ecx = R32(c.eax);  // 0011F8C0 mov ecx, [eax]
    Push(c, c.edx);  // 0011F8C2 push edx
    Push(c, c.ecx);  // 0011F8C3 push ecx
    CallAt(c, R32(0x9225E0u), 0x0011F8CA);  // 0011F8C4 call [0x009225E0]
    c.esp = c.esp + 0x1Cu;  // 0011F8CA add esp, 0x1C
    return Ret(c);  // 0011F8CD ret
}

// ScrString_FromCall8A0 (0011F8D0): a script string filled by the script interface's 0x9228A0, copied to the result
void ScrString_FromCall8A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011F8D0 push 0xFFFFFFFF
    Push(c, 0x36B0D1u);  // 0011F8D2 push 0x36B0D1
    c.eax = R32(c.fs_base);  // 0011F8D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011F8DD push eax
    W32(c.fs_base, c.esp);  // 0011F8DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011F8E5 sub esp, 0x08
    Push(c, c.esi);  // 0011F8E8 push esi
    Push(c, 0x0u);  // 0011F8E9 push 0x00
    c.ecx = c.esp + 0x8u;  // 0011F8EB lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, 0x0u);  // 0011F8EF mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D5D0, 0x0011F8FC);  // 0011F8F7 call 0x0011D5D0   <<ScriptString_FromRep
    c.edx = R32(c.esp + 0x24u);  // 0011F8FC mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x20u);  // 0011F900 mov eax, [esp+0x20]
    c.eax = R32(c.eax);  // 0011F904 mov eax, [eax]
    c.ecx = c.esp + 0x4u;  // 0011F906 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011F90A push ecx
    Push(c, c.edx);  // 0011F90B push edx
    Push(c, c.eax);  // 0011F90C push eax
    W32(c.esp + 0x20u, 0x1u);  // 0011F90D mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9228A0u), 0x0011F91B);  // 0011F915 call [0x009228A0]
    c.esi = R32(c.esp + 0x28u);  // 0011F91B mov esi, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 0011F91F add esp, 0x0C
    c.eax = c.esp + 0x4u;  // 0011F922 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0011F926 push eax
    c.ecx = c.esi;  // 0011F927 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0011F92E);  // 0011F929 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x4u;  // 0011F92E lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, 0x1u);  // 0011F932 mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011F93A mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011F944);  // 0011F93F call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011F944 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011F948 mov eax, esi
    c.esi = Pop(c);  // 0011F94A pop esi
    W32(c.fs_base, c.ecx);  // 0011F94B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011F952 add esp, 0x14
    return Ret(c);  // 0011F955 ret
}

// ScrString_FromCall3E8 (0011F960): a script string from the script interface's 0x9223E8, copied to the result
void ScrString_FromCall3E8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011F960 push 0xFFFFFFFF
    Push(c, 0x36B0A1u);  // 0011F962 push 0x36B0A1
    c.eax = R32(c.fs_base);  // 0011F967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011F96D push eax
    W32(c.fs_base, c.esp);  // 0011F96E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011F975 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 0011F978 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 0011F97C push esi
    Push(c, c.eax);  // 0011F97D push eax
    c.ecx = c.esp + 0xCu;  // 0011F97E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011F982 push ecx
    W32(c.esp + 0xCu, 0x0u);  // 0011F983 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, R32(0x9223E8u), 0x0011F991);  // 0011F98B call [0x009223E8]
    c.esp = c.esp + 0x8u;  // 0011F991 add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011F994 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011F998 push eax
    c.ecx = c.esi;  // 0011F999 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011F99B mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011F9A8);  // 0011F9A3 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x8u;  // 0011F9A8 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011F9AC mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011F9B4 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011F9BE);  // 0011F9B9 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011F9BE mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011F9C2 mov eax, esi
    c.esi = Pop(c);  // 0011F9C4 pop esi
    W32(c.fs_base, c.ecx);  // 0011F9C5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011F9CC add esp, 0x14
    return Ret(c);  // 0011F9CF ret
}

// ScrString_FromCall3EC (0011F9D0): a script string from the script interface's 0x9223EC, copied to the result
void ScrString_FromCall3EC(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011F9D0 push 0xFFFFFFFF
    Push(c, 0x36B0A1u);  // 0011F9D2 push 0x36B0A1
    c.eax = R32(c.fs_base);  // 0011F9D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011F9DD push eax
    W32(c.fs_base, c.esp);  // 0011F9DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011F9E5 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 0011F9E8 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 0011F9EC push esi
    Push(c, c.eax);  // 0011F9ED push eax
    c.ecx = c.esp + 0xCu;  // 0011F9EE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011F9F2 push ecx
    W32(c.esp + 0xCu, 0x0u);  // 0011F9F3 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, R32(0x9223ECu), 0x0011FA01);  // 0011F9FB call [0x009223EC]
    c.esp = c.esp + 0x8u;  // 0011FA01 add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011FA04 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011FA08 push eax
    c.ecx = c.esi;  // 0011FA09 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011FA0B mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011FA18);  // 0011FA13 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x8u;  // 0011FA18 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011FA1C mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011FA24 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011FA2E);  // 0011FA29 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011FA2E mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011FA32 mov eax, esi
    c.esi = Pop(c);  // 0011FA34 pop esi
    W32(c.fs_base, c.ecx);  // 0011FA35 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011FA3C add esp, 0x14
    return Ret(c);  // 0011FA3F ret
}

// ScrObjRef_Construct (0011FA40): stores a handle, clears a flag and passes the text at 0x7FC050 as a script string to the script interface (0x922B54)
void ScrObjRef_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011FA40 push 0xFFFFFFFF
    Push(c, 0x36B0E8u);  // 0011FA42 push 0x36B0E8
    c.eax = R32(c.fs_base);  // 0011FA47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011FA4D push eax
    W32(c.fs_base, c.esp);  // 0011FA4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011FA55 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0011FA56 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0011FA5A push esi
    c.esi = c.ecx;  // 0011FA5B mov esi, ecx
    W32(c.esi, c.eax);  // 0011FA5D mov [esi], eax
    Push(c, 0x7FC050u);  // 0011FA5F push 0x7FC050
    c.ecx = c.esp + 0x1Cu;  // 0011FA64 lea ecx, [esp+0x1C]
    W8(c.esi + 0x4u, uint8_t(0x0u));  // 0011FA68 mov byte ptr [esi+0x04], 0x00
    CallAt(c, 0x0011EB50, 0x0011FA71);  // 0011FA6C call 0x0011EB50   <<ScriptString_FromText*
    Push(c, c.ecx);  // 0011FA71 push ecx
    c.edx = c.esp + 0x1Cu;  // 0011FA72 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 0011FA76 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0011FA78 mov [esp+0x08], esp
    Push(c, c.edx);  // 0011FA7C push edx
    W32(c.esp + 0x18u, 0x0u);  // 0011FA7D mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0011FA8A);  // 0011FA85 call 0x0011D5E0   <<ScriptString_Copy
    c.eax = R32(c.esi);  // 0011FA8A mov eax, [esi]
    Push(c, c.eax);  // 0011FA8C push eax
    CallAt(c, R32(0x922B54u), 0x0011FA93);  // 0011FA8D call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0011FA93 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0011FA96 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011FA9A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0011FAA7);  // 0011FAA2 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0011FAA7 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0011FAAB mov eax, esi
    W32(c.fs_base, c.ecx);  // 0011FAAD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0011FAB4 pop esi
    c.esp = c.esp + 0x10u;  // 0011FAB5 add esp, 0x10
    return Ret(c, 0x4);  // 0011FAB8 ret 0x04
}

// ScrNotify_Callback831F60 (0011FAC0): a notify callback: clears the entity's fields (0x922188), waits on the name at 0x831F60, then notifies (0x9221A4)
void ScrNotify_Callback831F60(X86Context& c) {
    Push(c, c.esi);  // 0011FAC0 push esi
    c.esi = R32(c.esp + 0x10u);  // 0011FAC1 mov esi, [esp+0x10]
    Push(c, c.edi);  // 0011FAC5 push edi
    c.edi = R32(c.esp + 0xCu);  // 0011FAC6 mov edi, [esp+0x0C]
    Push(c, c.esi);  // 0011FACA push esi
    Push(c, c.edi);  // 0011FACB push edi
    CallAt(c, R32(0x922188u), 0x0011FAD2);  // 0011FACC call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0011FAD2 add esp, 0x08
    Push(c, 0x831F60u);  // 0011FAD5 push 0x831F60
    Push(c, c.ecx);  // 0011FADA push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0011FADB mov ecx, [esp+0x18]
    c.eax = c.esp;  // 0011FADF mov eax, esp
    W32(c.eax, c.ecx);  // 0011FAE1 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0011FAE8);  // 0011FAE3 call 0x0011E750
    Push(c, c.esi);  // 0011FAE8 push esi
    Push(c, c.edi);  // 0011FAE9 push edi
    CallAt(c, R32(0x9221A4u), 0x0011FAF0);  // 0011FAEA call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0011FAF0 add esp, 0x10
    c.edi = Pop(c);  // 0011FAF3 pop edi
    c.esi = Pop(c);  // 0011FAF4 pop esi
    return Ret(c);  // 0011FAF5 ret
}

// ScrNotify_Callback56CAF2EB (0011FB00): a notify callback: clears the entity's fields (0x922188), waits on the key 0x56CAF2EB, then notifies (0x9221A4)
void ScrNotify_Callback56CAF2EB(X86Context& c) {
    Push(c, c.esi);  // 0011FB00 push esi
    c.esi = R32(c.esp + 0x10u);  // 0011FB01 mov esi, [esp+0x10]
    Push(c, c.edi);  // 0011FB05 push edi
    c.edi = R32(c.esp + 0xCu);  // 0011FB06 mov edi, [esp+0x0C]
    Push(c, c.esi);  // 0011FB0A push esi
    Push(c, c.edi);  // 0011FB0B push edi
    CallAt(c, R32(0x922188u), 0x0011FB12);  // 0011FB0C call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0011FB12 add esp, 0x08
    c.eax = 0x56CAF2EBu;  // 0011FB15 mov eax, 0x56CAF2EB
    Push(c, c.eax);  // 0011FB1A push eax
    Push(c, c.ecx);  // 0011FB1B push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0011FB1C mov ecx, [esp+0x18]
    c.eax = c.esp;  // 0011FB20 mov eax, esp
    W32(c.eax, c.ecx);  // 0011FB22 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0011FB29);  // 0011FB24 call 0x0011E570
    Push(c, c.esi);  // 0011FB29 push esi
    Push(c, c.edi);  // 0011FB2A push edi
    CallAt(c, R32(0x9221A4u), 0x0011FB31);  // 0011FB2B call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0011FB31 add esp, 0x10
    c.edi = Pop(c);  // 0011FB34 pop edi
    c.esi = Pop(c);  // 0011FB35 pop esi
    return Ret(c);  // 0011FB36 ret
}

// ScrNotify_CallbackTimed (0011FB40): a notify callback: clears the entity's fields (0x922188), waits on two keys with a timeout (0x11E650), then notifies (0x9221A4)
void ScrNotify_CallbackTimed(X86Context& c) {
    Push(c, c.esi);  // 0011FB40 push esi
    c.esi = R32(c.esp + 0x10u);  // 0011FB41 mov esi, [esp+0x10]
    Push(c, c.edi);  // 0011FB45 push edi
    c.edi = R32(c.esp + 0xCu);  // 0011FB46 mov edi, [esp+0x0C]
    Push(c, c.esi);  // 0011FB4A push esi
    Push(c, c.edi);  // 0011FB4B push edi
    CallAt(c, R32(0x922188u), 0x0011FB52);  // 0011FB4C call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0011FB52 add esp, 0x04
    c.eax = c.esp;  // 0011FB55 mov eax, esp
    Push(c, c.ecx);  // 0011FB57 push ecx
    W32(c.eax, 0x0u);  // 0011FB58 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0011FB5E mov eax, esp
    W32(c.eax, 0x0u);  // 0011FB60 mov dword ptr [eax], 0x00
    c.eax = 0x199A4u;  // 0011FB66 mov eax, 0x199A4
    Push(c, c.eax);  // 0011FB6B push eax
    c.ecx = 0xCE00786Eu;  // 0011FB6C mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 0011FB71 push ecx
    Push(c, c.ecx);  // 0011FB72 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0011FB73 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0011FB77 mov eax, esp
    W32(c.eax, c.ecx);  // 0011FB79 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x0011FB80);  // 0011FB7B call 0x0011E650
    Push(c, c.esi);  // 0011FB80 push esi
    Push(c, c.edi);  // 0011FB81 push edi
    CallAt(c, R32(0x9221A4u), 0x0011FB88);  // 0011FB82 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 0011FB88 add esp, 0x1C
    c.edi = Pop(c);  // 0011FB8B pop edi
    c.esi = Pop(c);  // 0011FB8C pop esi
    return Ret(c);  // 0011FB8D ret
}

// ScrNotify_Callback6730AE8 (0011FBF0): waits on the key 0x6730AE8, then the script interface's 0x922540 with the argument
void ScrNotify_Callback6730AE8(X86Context& c) {
    c.eax = 0x6730AE8u;  // 0011FBF0 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0011FBF5 push eax
    Push(c, c.ecx);  // 0011FBF6 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0011FBF7 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 0011FBFB mov eax, esp
    W32(c.eax, c.ecx);  // 0011FBFD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0011FC04);  // 0011FBFF call 0x0011E570
    c.edx = R32(c.esp + 0x14u);  // 0011FC04 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0011FC08 push edx
    CallAt(c, R32(0x922540u), 0x0011FC0F);  // 0011FC09 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0011FC0F add esp, 0x0C
    return Ret(c);  // 0011FC12 ret
}

// ScrNotify_Callback32304C (0011FC20): clears the entity's fields with 0x32304C, waits on the key 0x6730AE8, then notifies 0x2253E8EE (0x9221A4)
void ScrNotify_Callback32304C(X86Context& c) {
    Push(c, c.esi);  // 0011FC20 push esi
    c.esi = R32(c.esp + 0xCu);  // 0011FC21 mov esi, [esp+0x0C]
    Push(c, 0x32304Cu);  // 0011FC25 push 0x32304C
    Push(c, c.esi);  // 0011FC2A push esi
    CallAt(c, R32(0x922188u), 0x0011FC31);  // 0011FC2B call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0011FC31 add esp, 0x08
    c.eax = 0x6730AE8u;  // 0011FC34 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0011FC39 push eax
    Push(c, c.ecx);  // 0011FC3A push ecx
    c.eax = c.esp;  // 0011FC3B mov eax, esp
    W32(c.eax, c.esi);  // 0011FC3D mov [eax], esi
    CallAt(c, 0x0011E570, 0x0011FC44);  // 0011FC3F call 0x0011E570
    c.eax = R32(c.esp + 0x18u);  // 0011FC44 mov eax, [esp+0x18]
    Push(c, 0x2253E8EEu);  // 0011FC48 push 0x2253E8EE
    Push(c, c.eax);  // 0011FC4D push eax
    CallAt(c, R32(0x9221A4u), 0x0011FC54);  // 0011FC4E call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0011FC54 add esp, 0x10
    c.esi = Pop(c);  // 0011FC57 pop esi
    return Ret(c);  // 0011FC58 ret
}

// Nop_0011FC60 (0011FC60): an empty function (ret)
void Nop_0011FC60(X86Context& c) {
    return Ret(c);  // 0011FC60 ret
}

// Nop_0011FC70 (0011FC70): an empty function (ret)
void Nop_0011FC70(X86Context& c) {
    return Ret(c);  // 0011FC70 ret
}

// ScrNative_DistanceCheck (0011FC80): a float result: 0 for two names (0x823530, 0x82352C), else from two vectors (0x922B20) compared against a limit
void ScrNative_DistanceCheck(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0011FC80 push 0xFFFFFFFF
    Push(c, 0x36B108u);  // 0011FC82 push 0x36B108
    c.eax = R32(c.fs_base);  // 0011FC87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011FC8D push eax
    W32(c.fs_base, c.esp);  // 0011FC8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0011FC95 sub esp, 0x34
    c.xmm[0] = X86Xmm{};  // 0011FC98 xorps xmm0, xmm0
    c.eax = c.esp + 0x4Cu;  // 0011FC9B lea eax, [esp+0x4C]
    Push(c, 0x823530u);  // 0011FC9F push 0x823530
    Push(c, c.eax);  // 0011FCA4 push eax
    W32(c.esp + 0x44u, 0x0u);  // 0011FCA5 mov dword ptr [esp+0x44], 0x00
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0011FCAD movss [esp+0x08], xmm0
    CallAt(c, 0x0011D7C0, 0x0011FCB8);  // 0011FCB3 call 0x0011D7C0   <<ScriptString_Equals
    c.esp = c.esp + 0x8u;  // 0011FCB8 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0011FD48;  // 0011FCBD jnz 0x0011FD48
    c.ecx = c.esp + 0x4Cu;  // 0011FCC3 lea ecx, [esp+0x4C]
    Push(c, 0x82352Cu);  // 0011FCC7 push 0x82352C
    Push(c, c.ecx);  // 0011FCCC push ecx
    CallAt(c, 0x0011D7C0, 0x0011FCD2);  // 0011FCCD call 0x0011D7C0   <<ScriptString_Equals
    c.esp = c.esp + 0x8u;  // 0011FCD2 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0011FD48;  // 0011FCD7 jnz 0x0011FD48
    c.edx = R32(c.esp + 0x48u);  // 0011FCD9 mov edx, [esp+0x48]
    Push(c, c.edx);  // 0011FCDD push edx
    c.eax = c.esp + 0x20u;  // 0011FCDE lea eax, [esp+0x20]
    Push(c, c.eax);  // 0011FCE2 push eax
    CallAt(c, R32(0x922B20u), 0x0011FCE9);  // 0011FCE3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0011FCE9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0011FCEB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0011FCEE mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 0011FCF1 mov [esp+0x18], ecx
    c.ecx = R32(0x922EECu);  // 0011FCF5 mov ecx, [0x00922EEC]
    W32(c.esp + 0x1Cu, c.edx);  // 0011FCFB mov [esp+0x1C], edx
    Push(c, c.ecx);  // 0011FCFF push ecx
    c.edx = c.esp + 0x34u;  // 0011FD00 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0011FD04 push edx
    W32(c.esp + 0x28u, c.eax);  // 0011FD05 mov [esp+0x28], eax
    CallAt(c, R32(0x922B20u), 0x0011FD0F);  // 0011FD09 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0011FD0F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0011FD11 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0011FD14 mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 0011FD17 mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0011FD1B movss xmm0, dword ptr [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0011FD21 add esp, 0x10
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x10u);
    LoadSS(c, 0, R32(0x7F6A08u));  // 0011FD29 movss xmm0, dword ptr [0x007F6A08]
    W32(c.esp + 0x8u, c.edx);  // 0011FD31 mov [esp+0x08], edx
    W32(c.esp + 0xCu, c.eax);  // 0011FD35 mov [esp+0x0C], eax
    if (fa <= fb) {  // 0011FD39 jnbe 0x0011FD43
        LoadSS(c, 0, R32(0x83EE38u));  // 0011FD3B movss xmm0, dword ptr [0x0083EE38]
    }
    W32(c.esp, c.xmm[0].u[0]);  // 0011FD43 movss [esp], xmm0
loc_0011FD48:
    c.ecx = R32(c.esp);  // 0011FD48 mov ecx, [esp]
    Push(c, c.esi);  // 0011FD4B push esi
    c.esi = R32(c.esp + 0x48u);  // 0011FD4C mov esi, [esp+0x48]
    W32(c.esi, c.ecx);  // 0011FD50 mov [esi], ecx
    c.ecx = c.esp + 0x50u;  // 0011FD52 lea ecx, [esp+0x50]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0011FD56 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0011FD63);  // 0011FD5E call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 0011FD63 mov ecx, [esp+0x38]
    c.eax = c.esi;  // 0011FD67 mov eax, esi
    c.esi = Pop(c);  // 0011FD69 pop esi
    W32(c.fs_base, c.ecx);  // 0011FD6A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x40u;  // 0011FD71 add esp, 0x40
    return Ret(c);  // 0011FD74 ret
}

// Nop_0011FF80 (0011FF80): an empty function (ret)
void Nop_0011FF80(X86Context& c) {
    return Ret(c);  // 0011FF80 ret
}

// Nop_0011FF90 (0011FF90): an empty function (ret)
void Nop_0011FF90(X86Context& c) {
    return Ret(c);  // 0011FF90 ret
}

// ScrString_ReleaseTwoArgs (0011FFA0): releases two script strings passed by value
void ScrString_ReleaseTwoArgs(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0011FFA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0011FFA6 push 0xFFFFFFFF
    Push(c, 0x36B156u);  // 0011FFA8 push 0x36B156
    Push(c, c.eax);  // 0011FFAD push eax
    W32(c.fs_base, c.esp);  // 0011FFAE mov fs:[0x00000000], esp
    c.ecx = c.esp + 0x14u;  // 0011FFB5 lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0x0u);  // 0011FFB9 mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x0011D640, 0x0011FFC6);  // 0011FFC1 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0011FFC6 lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0011FFCA mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0011FFD7);  // 0011FFD2 call 0x0011D640
    c.ecx = R32(c.esp);  // 0011FFD7 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0011FFDA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0011FFE1 add esp, 0x0C
    return Ret(c);  // 0011FFE4 ret
}

// Nop_0011FFF0 (0011FFF0): an empty function (ret)
void Nop_0011FFF0(X86Context& c) {
    return Ret(c);  // 0011FFF0 ret
}

}  // namespace decomp

DECOMP_FUNC(00103780) { decomp::Spec_BinForFrequency(ctx); }
DECOMP_FUNC(001037B0) { decomp::Spec_NearestBandEdge(ctx); }
DECOMP_FUNC(00103B30) { decomp::Spec_BestBandSplit(ctx); }
DECOMP_FUNC(00103DB0) { decomp::Spec_DecadePolynomial(ctx); }
DECOMP_FUNC(001046C0) { decomp::Spec_PowerSpectrum(ctx); }
DECOMP_FUNC(00104F00) { decomp::Spec_FillCurveConverted(ctx); }
DECOMP_FUNC(00104F70) { decomp::Spec_ParabolicPeak(ctx); }
DECOMP_FUNC(00104FF0) { decomp::FastLog2(ctx); }
DECOMP_FUNC(00105000) { decomp::FastExp2(ctx); }
DECOMP_FUNC(00105280) { decomp::Spec_ExpandBandTable(ctx); }
DECOMP_FUNC(001052F0) { decomp::Spec_SoftClipCurve(ctx); }
DECOMP_FUNC(00105330) { decomp::Spec_FindLocalMaxima(ctx); }
DECOMP_FUNC(00105630) { decomp::Spec_QuantizeToByte(ctx); }
DECOMP_FUNC(00105680) { decomp::Spec_NormalizeSum(ctx); }
DECOMP_FUNC(00105700) { decomp::Spec_BandEnergies(ctx); }
DECOMP_FUNC(00105790) { decomp::Spec_AnalyzeFrame(ctx); }
DECOMP_FUNC(00109A40) { decomp::Mem_TouchRange(ctx); }
DECOMP_FUNC(0010C0F0) { decomp::FFT_BitReverseSwapSSE(ctx); }
DECOMP_FUNC(0010CC70) { decomp::FFT_BitReverseCopy(ctx); }
DECOMP_FUNC(00114060) { decomp::Spec_GeometricRamp(ctx); }
DECOMP_FUNC(001146F0) { decomp::Spec_PowApprox(ctx); }
DECOMP_FUNC(00114750) { decomp::Spec_FillNoise(ctx); }
DECOMP_FUNC(00114C50) { decomp::Spec_PiecewiseLog(ctx); }
DECOMP_FUNC(00117230) { decomp::Grid_LinearIndex(ctx); }
DECOMP_FUNC(001199D0) { decomp::Rand_ParkMiller(ctx); }
DECOMP_FUNC(00119AF0) { decomp::ScrObj_GetVec3_AB8(ctx); }
DECOMP_FUNC(00119B30) { decomp::ScrObj_GetVec3_AC0(ctx); }
DECOMP_FUNC(00119C50) { decomp::ScrObj_GetVec3_AF0(ctx); }
DECOMP_FUNC(00119D00) { decomp::ScrObj_GetString_B18(ctx); }
DECOMP_FUNC(00119D70) { decomp::ScrObj_SetVec3_B24(ctx); }
DECOMP_FUNC(00119EC0) { decomp::ScrObj_SetString_B54(ctx); }
DECOMP_FUNC(00119F60) { decomp::ScrObj_SetHandle_B8C(ctx); }
DECOMP_FUNC(00119FA0) { decomp::ScrObj_GetHandle_B90(ctx); }
DECOMP_FUNC(00119FC0) { decomp::ScrObj_SetVec3_BA4(ctx); }
DECOMP_FUNC(0011A140) { decomp::ScrObj_SetString_C44(ctx); }
DECOMP_FUNC(0011A1E0) { decomp::ScrObj_SetHandle_D0C(ctx); }
DECOMP_FUNC(0011A200) { decomp::ScrObj_SetHandle_D14(ctx); }
DECOMP_FUNC(0011A220) { decomp::ScrObj_SetHandle_D24(ctx); }
DECOMP_FUNC(0011A240) { decomp::ScrObj_SetString_D2C(ctx); }
DECOMP_FUNC(0011A270) { decomp::ScrObj_SetHandle_D6C(ctx); }
DECOMP_FUNC(0011A290) { decomp::ScrObj_SetHandle_DF4(ctx); }
DECOMP_FUNC(0011A2B0) { decomp::ScrIface_Free(ctx); }
DECOMP_FUNC(0011A2C0) { decomp::AeThreadFunctor_DeletingDtor(ctx); }
DECOMP_FUNC(0011A310) { decomp::ScrIface_Call1CC(ctx); }
DECOMP_FUNC(0011A340) { decomp::ScrIface_Call1D0(ctx); }
DECOMP_FUNC(0011A360) { decomp::ScrIface_Call2FC(ctx); }
DECOMP_FUNC(0011A3E0) { decomp::ScrIface_Jump4FC(ctx); }
DECOMP_FUNC(0011A400) { decomp::ScrIface_Call520(ctx); }
DECOMP_FUNC(0011A420) { decomp::ScrIface_Call52C(ctx); }
DECOMP_FUNC(0011A440) { decomp::ScrIface_Jump530(ctx); }
DECOMP_FUNC(0011A460) { decomp::ScrIface_Call5E4(ctx); }
DECOMP_FUNC(0011A4A0) { decomp::ScrIface_GetVec3_61C(ctx); }
DECOMP_FUNC(0011A500) { decomp::ScrIface_GetVec3_620(ctx); }
DECOMP_FUNC(0011A5D0) { decomp::ScrIface_Call238(ctx); }
DECOMP_FUNC(0011A5F0) { decomp::ScrIface_Call26C(ctx); }
DECOMP_FUNC(0011A610) { decomp::ScrIface_GetVec3_284(ctx); }
DECOMP_FUNC(0011A730) { decomp::ScrIface_CallVa2B4(ctx); }
DECOMP_FUNC(0011A780) { decomp::ScrIface_NotifyName(ctx); }
DECOMP_FUNC(0011A7B0) { decomp::ScrIface_Call20C(ctx); }
DECOMP_FUNC(0011A860) { decomp::ScrIface_Test214(ctx); }
DECOMP_FUNC(0011A880) { decomp::ScrString_FromCall458CE0(ctx); }
DECOMP_FUNC(0011A960) { decomp::ScrThread_StartFunctor170(ctx); }
DECOMP_FUNC(0011AA70) { decomp::AnimWadAnim_DeletingDtor(ctx); }
DECOMP_FUNC(0011AA90) { decomp::AnimWad_Thunk45EBE0(ctx); }
DECOMP_FUNC(0011AD10) { decomp::AnimWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011B0F0) { decomp::UtilWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011B1C0) { decomp::ScrString_CopyAppendInt(ctx); }
DECOMP_FUNC(0011B240) { decomp::ScrObj_GetVec3_AF8(ctx); }
DECOMP_FUNC(0011B280) { decomp::ScrObj_GetField_AECB47FD(ctx); }
DECOMP_FUNC(0011B2A0) { decomp::ScrObj_SetString_C1C(ctx); }
DECOMP_FUNC(0011B340) { decomp::ScrIface_GetVec3_280(ctx); }
DECOMP_FUNC(0011B390) { decomp::ScrIface_GetVec3_328(ctx); }
DECOMP_FUNC(0011B3D0) { decomp::ScrIface_CallString3B8(ctx); }
DECOMP_FUNC(0011B430) { decomp::ScrIface_CallVec3_49C(ctx); }
DECOMP_FUNC(0011B450) { decomp::ScrIface_Call4A4Notify(ctx); }
DECOMP_FUNC(0011B4B0) { decomp::ScrIface_Call20C_Zero(ctx); }
DECOMP_FUNC(0011B4D0) { decomp::ScrThread_StartFunctor168(ctx); }
DECOMP_FUNC(0011B540) { decomp::Wad_Thunk4B1DA0(ctx); }
DECOMP_FUNC(0011B550) { decomp::OranWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011B7D0) { decomp::ScrObj_SetField_FEFDB41B(ctx); }
DECOMP_FUNC(0011B7F0) { decomp::ScrObj_GetField_FEFDB41B(ctx); }
DECOMP_FUNC(0011B810) { decomp::ScrObj_SetHandle_D94(ctx); }
DECOMP_FUNC(0011B830) { decomp::ScrIface_NotifyStringKey(ctx); }
DECOMP_FUNC(0011B870) { decomp::TunisiaWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011B890) { decomp::TunisiaWadLevel_Dtor(ctx); }
DECOMP_FUNC(0011B9A0) { decomp::ScrObj_GetString_AB0(ctx); }
DECOMP_FUNC(0011BA10) { decomp::ScrObj_SetHandle_D74(ctx); }
DECOMP_FUNC(0011BA30) { decomp::ScrIface_GetVec3_524(ctx); }
DECOMP_FUNC(0011BA80) { decomp::ScrString_KeyOf(ctx); }
DECOMP_FUNC(0011BDC0) { decomp::KasserinePass_Call52F900(ctx); }
DECOMP_FUNC(0011BDF0) { decomp::KasserinePassWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011BFF0) { decomp::ScrIface_Call310One(ctx); }
DECOMP_FUNC(0011C010) { decomp::KasserineWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011C030) { decomp::KasserineWadLevel_Dtor(ctx); }
DECOMP_FUNC(0011C0C0) { decomp::ScrString_CharAt(ctx); }
DECOMP_FUNC(0011C0E0) { decomp::KeyTable_Set35AAF3(ctx); }
DECOMP_FUNC(0011C100) { decomp::KeyTable_Default35AAF3(ctx); }
DECOMP_FUNC(0011C130) { decomp::KeyTable_DefaultD8D2AA25(ctx); }
DECOMP_FUNC(0011C1B0) { decomp::LiberatorWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011CA00) { decomp::GelaWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011CA20) { decomp::GelaWadLevel_Dtor(ctx); }
DECOMP_FUNC(0011CB50) { decomp::PianoLupoWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011CCB0) { decomp::TroinaWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011CCD0) { decomp::TroinaWadLevel_Dtor(ctx); }
DECOMP_FUNC(0011CD30) { decomp::ScrObj_GetString_A98(ctx); }
DECOMP_FUNC(0011CDA0) { decomp::Wad_Call52BD10(ctx); }
DECOMP_FUNC(0011CDF0) { decomp::OmahaBeachWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011D010) { decomp::ScrIface_Call5C8(ctx); }
DECOMP_FUNC(0011D040) { decomp::ScrParams_InitDefaults(ctx); }
DECOMP_FUNC(0011D0D0) { decomp::KeyTable_GetOrAdd4FCDC42E(ctx); }
DECOMP_FUNC(0011D130) { decomp::Mons1WadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011D150) { decomp::Mons1WadLevel_Dtor(ctx); }
DECOMP_FUNC(0011D200) { decomp::EilendorfWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011D220) { decomp::EilendorfWadLevel_Dtor(ctx); }
DECOMP_FUNC(0011D2D0) { decomp::ScrRecord_Construct(ctx); }
DECOMP_FUNC(0011D370) { decomp::BuchholzWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011D390) { decomp::BuchholzWadLevel_Dtor(ctx); }
DECOMP_FUNC(0011D450) { decomp::DragonsTeethWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011D470) { decomp::DragonsTeethWadLevel_Dtor(ctx); }
DECOMP_FUNC(0011D4E0) { decomp::Char_IsAlpha(ctx); }
DECOMP_FUNC(0011D8F0) { decomp::Str_ComparePrefix(ctx); }
DECOMP_FUNC(0011DA60) { decomp::ScrIface_KeyOf(ctx); }
DECOMP_FUNC(0011DA70) { decomp::KeyCompare_Int(ctx); }
DECOMP_FUNC(0011DA90) { decomp::KeyCompare_Float(ctx); }
DECOMP_FUNC(0011DAE0) { decomp::KeyCallback_ReturnZero(ctx); }
DECOMP_FUNC(0011DAF0) { decomp::KeyCallback_ReturnZero2(ctx); }
DECOMP_FUNC(0011DB00) { decomp::KeyCallback_Nop(ctx); }
DECOMP_FUNC(0011DB10) { decomp::KeyCallback_ReturnFalse(ctx); }
DECOMP_FUNC(0011DB20) { decomp::ScrIface_Jump9E8(ctx); }
DECOMP_FUNC(0011DB30) { decomp::ScrTriple_Zero(ctx); }
DECOMP_FUNC(0011DE00) { decomp::ScrString_AssignChar(ctx); }
DECOMP_FUNC(0011DE70) { decomp::ScrString_FromIntA(ctx); }
DECOMP_FUNC(0011DF30) { decomp::ScrString_FromFloatA(ctx); }
DECOMP_FUNC(0011DF90) { decomp::ScrString_FromIntB(ctx); }
DECOMP_FUNC(0011DFF0) { decomp::ScrString_FromFloat(ctx); }
DECOMP_FUNC(0011E050) { decomp::ScrString_FromIntC(ctx); }
DECOMP_FUNC(0011E0B0) { decomp::ScrString_FromBool(ctx); }
DECOMP_FUNC(0011E130) { decomp::ScrString_SetFloat(ctx); }
DECOMP_FUNC(0011E170) { decomp::ScrString_SetVec3(ctx); }
DECOMP_FUNC(0011E3F0) { decomp::ScrString_KeyEquals(ctx); }
DECOMP_FUNC(0011E420) { decomp::ScrString_KeyEqualsR(ctx); }
DECOMP_FUNC(0011E450) { decomp::ScrString_KeyDiffers(ctx); }
DECOMP_FUNC(0011E480) { decomp::ScrString_KeyDiffersR(ctx); }
DECOMP_FUNC(0011E750) { decomp::ScrWait_NotifyName(ctx); }
DECOMP_FUNC(0011EC80) { decomp::ScrString_AppendIntText(ctx); }
DECOMP_FUNC(0011ECD0) { decomp::ScrString_AppendFloat(ctx); }
DECOMP_FUNC(0011F100) { decomp::ScrObject_New(ctx); }
DECOMP_FUNC(0011F6F0) { decomp::ScrArray_Reserve(ctx); }
DECOMP_FUNC(0011F740) { decomp::ScrObj_GetString_DA0(ctx); }
DECOMP_FUNC(0011F820) { decomp::ScrObj_SetHandle_DC4(ctx); }
DECOMP_FUNC(0011F840) { decomp::ScrIface_Call5D8(ctx); }
DECOMP_FUNC(0011F870) { decomp::ScrIface_Call5DC(ctx); }
DECOMP_FUNC(0011F8A0) { decomp::ScrIface_Call5E0(ctx); }
DECOMP_FUNC(0011F8D0) { decomp::ScrString_FromCall8A0(ctx); }
DECOMP_FUNC(0011F960) { decomp::ScrString_FromCall3E8(ctx); }
DECOMP_FUNC(0011F9D0) { decomp::ScrString_FromCall3EC(ctx); }
DECOMP_FUNC(0011FA40) { decomp::ScrObjRef_Construct(ctx); }
DECOMP_FUNC(0011FAC0) { decomp::ScrNotify_Callback831F60(ctx); }
DECOMP_FUNC(0011FB00) { decomp::ScrNotify_Callback56CAF2EB(ctx); }
DECOMP_FUNC(0011FB40) { decomp::ScrNotify_CallbackTimed(ctx); }
DECOMP_FUNC(0011FBF0) { decomp::ScrNotify_Callback6730AE8(ctx); }
DECOMP_FUNC(0011FC20) { decomp::ScrNotify_Callback32304C(ctx); }
DECOMP_FUNC(0011FC60) { decomp::Nop_0011FC60(ctx); }
DECOMP_FUNC(0011FC70) { decomp::Nop_0011FC70(ctx); }
DECOMP_FUNC(0011FC80) { decomp::ScrNative_DistanceCheck(ctx); }
DECOMP_FUNC(0011FF80) { decomp::Nop_0011FF80(ctx); }
DECOMP_FUNC(0011FF90) { decomp::Nop_0011FF90(ctx); }
DECOMP_FUNC(0011FFA0) { decomp::ScrString_ReleaseTwoArgs(ctx); }
DECOMP_FUNC(0011FFF0) { decomp::Nop_0011FFF0(ctx); }
