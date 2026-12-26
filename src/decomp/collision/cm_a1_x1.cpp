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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Mat34_Transpose3 (002BA8E0)
// the transpose of a 3x3 held in 16-byte rows: out row i = {row0[i], row1[i], row2[i]} (copied as bits)
void Mat34_Transpose3(X86Context& c) {
    c.ecx = c.ecx + 0x20u;  // 002BA8E0 add ecx, 0x20
    c.eax = c.eax + 0x8u;  // 002BA8E3 add eax, 0x08
    c.edx = 0x3u;  // 002BA8E6 mov edx, 0x03
    Push(c, c.esi);  // 002BA8EB push esi
    // 002BA8EC lea esp, [esp] (filler)
loc_002BA8F0:
    c.esi = R32(c.ecx - 0x20u);  // 002BA8F0 mov esi, [ecx-0x20]
    W32(c.eax - 0x8u, c.esi);  // 002BA8F3 mov [eax-0x08], esi
    c.esi = R32(c.ecx - 0x10u);  // 002BA8F6 mov esi, [ecx-0x10]
    W32(c.eax - 0x4u, c.esi);  // 002BA8F9 mov [eax-0x04], esi
    c.esi = R32(c.ecx);  // 002BA8FC mov esi, [ecx]
    W32(c.eax, c.esi);  // 002BA8FE mov [eax], esi
    c.eax = c.eax + 0x10u;  // 002BA900 add eax, 0x10
    c.ecx = c.ecx + 0x4u;  // 002BA903 add ecx, 0x04
    c.edx = c.edx - 1u;  // 002BA906 dec edx
    if (c.edx != 0) goto loc_002BA8F0;  // 002BA907 jnz 0x002BA8F0
    c.esi = Pop(c);  // 002BA909 pop esi
    return Ret(c);  // 002BA90A ret
}

// CM_AdjustAreaPortalState (002BAB30)
// Q3's CM_AdjustAreaPortalState: a portal between two areas opened or closed (both directions of the counts at +0x44,
// numAreas per row, out of range entries reading entry 0), then the areas flooded again; a negative area does
// nothing, an area out of range is __break 1 (the game goes on with its answer in place of the clip map), closing
// below 0 too
void CM_AdjustAreaPortalState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_002BAB30;
loc_002B2200:
    Push(c, c.ebx);  // 002B2200 push ebx
    Push(c, c.esi);  // 002B2201 push esi
    c.esi = R32(0x95F6B8u);  // 002B2202 mov esi, [0x0095F6B8]
    W32(c.esi + 0x5Cu, R32(c.esi + 0x5Cu) + 1u);  // 002B2208 inc [esi+0x5C]
    c.eax = R32(c.esi + 0x38u);  // 002B220B mov eax, [esi+0x38]
    Push(c, c.edi);  // 002B220E push edi
    c.ebx = 0u;  // 002B220F xor ebx, ebx
    c.edi = 0u;  // 002B2211 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_002B223F;  // 002B2215 jbe 0x002B223F
loc_002B2217:
    ua = c.edi; ub = R32(c.esi + 0x38u);
    c.eax = c.edi;  // 002B221A mov eax, edi
    if (ua >= ub) {  // 002B221C jb 0x002B2220
        c.eax = 0u;  // 002B221E xor eax, eax
    }
    c.ecx = R32(c.esi + 0x3Cu);  // 002B2220 mov ecx, [esi+0x3C]
    c.edx = R32(c.ecx + c.eax * 8 + 0x4u);  // 002B2223 mov edx, [ecx+eax*8+0x04]
    if (c.edx != R32(c.esi + 0x5Cu)) {  // 002B222A jz 0x002B2237
        c.ebx = c.ebx + 1u;  // 002B222C inc ebx
        Push(c, c.ebx);  // 002B222D push ebx
        Push(c, c.edi);  // 002B222E push edi
        CallAt(c, 0x002AAF00, 0x002B2234);  // 002B222F call 0x002AAF00
        c.esp = c.esp + 0x8u;  // 002B2234 add esp, 0x08
    }
    c.eax = R32(c.esi + 0x38u);  // 002B2237 mov eax, [esi+0x38]
    c.edi = c.edi + 1u;  // 002B223A inc edi
    if (c.edi < c.eax) goto loc_002B2217;  // 002B223D jb 0x002B2217
loc_002B223F:
    c.edi = Pop(c);  // 002B223F pop edi
    c.esi = Pop(c);  // 002B2240 pop esi
    c.ebx = Pop(c);  // 002B2241 pop ebx
    return Ret(c);  // 002B2242 ret
loc_002BAB30:
    if (int32_t(c.edx) < 0) goto loc_002BAC2A;  // 002BAB32 jl 0x002BAC2A
    if (int32_t(c.edi) < 0) goto loc_002BAC2A;  // 002BAB3A jl 0x002BAC2A
    c.eax = R32(0x95F6B8u);  // 002BAB40 mov eax, [0x0095F6B8]
    c.ecx = R32(c.eax + 0x38u);  // 002BAB45 mov ecx, [eax+0x38]
    if (c.edx < c.ecx) {  // 002BAB4A jnb 0x002BAB50
        if (c.edi < c.ecx) goto loc_002BAB5F;  // 002BAB4E jb 0x002BAB5F
    }
    Push(c, 0x833D70u);  // 002BAB50 push 0x833D70
    Push(c, 0x1u);  // 002BAB55 push 0x01
    CallAt(c, 0x002938F0, 0x002BAB5C);  // 002BAB57 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002BAB5C add esp, 0x08
loc_002BAB5F:
    c.ecx = R32(c.esp + 0x4u);  // 002BAB5F mov ecx, [esp+0x04]
    ua = c.ecx;
    Push(c, c.ebx);  // 002BAB65 push ebx
    Push(c, c.esi);  // 002BAB66 push esi
    if (ua != 0) {  // 002BAB67 jz 0x002BABA7
        c.ecx = R32(c.eax + 0x38u);  // 002BAB69 mov ecx, [eax+0x38]
        c.esi = R32(c.eax + 0x40u);  // 002BAB6C mov esi, [eax+0x40]
        c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.edx));  // 002BAB6F imul ecx, edx
        c.ecx = c.ecx + c.edi;  // 002BAB72 add ecx, edi
        if (c.ecx >= c.esi) {  // 002BAB76 jb 0x002BAB7A
            c.ecx = 0u;  // 002BAB78 xor ecx, ecx
        }
        c.esi = R32(c.eax + 0x44u);  // 002BAB7A mov esi, [eax+0x44]
        c.ebx = R32(c.esi + c.ecx * 4);  // 002BAB7D mov ebx, [esi+ecx*4]
        c.ecx = c.esi + c.ecx * 4;  // 002BAB80 lea ecx, [esi+ecx*4]
        c.ebx = c.ebx + 1u;  // 002BAB83 inc ebx
        W32(c.ecx, c.ebx);  // 002BAB84 mov [ecx], ebx
        c.ecx = R32(c.eax + 0x38u);  // 002BAB86 mov ecx, [eax+0x38]
        c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.edi));  // 002BAB89 imul ecx, edi
        c.ecx = c.ecx + c.edx;  // 002BAB8C add ecx, edx
        if (c.ecx >= R32(c.eax + 0x40u)) {  // 002BAB91 jb 0x002BAB95
            c.ecx = 0u;  // 002BAB93 xor ecx, ecx
        }
        c.eax = R32(c.eax + 0x44u);  // 002BAB95 mov eax, [eax+0x44]
        c.eax = c.eax + c.ecx * 4;  // 002BAB98 lea eax, [eax+ecx*4]
        c.ecx = R32(c.eax);  // 002BAB9B mov ecx, [eax]
        c.ecx = c.ecx + 1u;  // 002BAB9D inc ecx
        c.esi = Pop(c);  // 002BAB9E pop esi
        W32(c.eax, c.ecx);  // 002BAB9F mov [eax], ecx
        c.ebx = Pop(c);  // 002BABA1 pop ebx
        goto loc_002B2200;  // 002BABA2 jmp 0x002B2200
    }
    c.esi = R32(c.eax + 0x38u);  // 002BABA7 mov esi, [eax+0x38]
    c.ebx = R32(c.eax + 0x40u);  // 002BABAA mov ebx, [eax+0x40]
    c.ecx = c.esi;  // 002BABAD mov ecx, esi
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.edi));  // 002BABAF imul ecx, edi
    c.ecx = c.ecx + c.edx;  // 002BABB2 add ecx, edx
    if (c.ecx >= c.ebx) {  // 002BABB6 jb 0x002BABBA
        c.ecx = 0u;  // 002BABB8 xor ecx, ecx
    }
    c.ebx = R32(c.eax + 0x44u);  // 002BABBA mov ebx, [eax+0x44]
    Push(c, c.ebp);  // 002BABBD push ebp
    if (R32(c.ebx + c.ecx * 4) == 0x0u) goto loc_002BAC22;  // 002BABC2 jz 0x002BAC22
    c.ecx = R32(c.eax + 0x40u);  // 002BABC4 mov ecx, [eax+0x40]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(c.edx));  // 002BABC7 imul esi, edx
    c.esi = c.esi + c.edi;  // 002BABCA add esi, edi
    if (c.esi >= c.ecx) {  // 002BABCE jb 0x002BABD2
        c.esi = 0u;  // 002BABD0 xor esi, esi
    }
    c.ecx = R32(c.eax + 0x44u);  // 002BABD2 mov ecx, [eax+0x44]
    c.ebp = R32(c.ecx + c.esi * 4);  // 002BABD5 mov ebp, [ecx+esi*4]
    c.ecx = c.ecx + c.esi * 4;  // 002BABD8 lea ecx, [ecx+esi*4]
    c.ebp = c.ebp - 1u;  // 002BABDB dec ebp
    W32(c.ecx, c.ebp);  // 002BABDC mov [ecx], ebp
    c.ecx = R32(c.eax + 0x38u);  // 002BABDE mov ecx, [eax+0x38]
    c.esi = R32(c.eax + 0x40u);  // 002BABE1 mov esi, [eax+0x40]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.edi));  // 002BABE4 imul ecx, edi
    c.ecx = c.ecx + c.edx;  // 002BABE7 add ecx, edx
    if (c.ecx >= c.esi) {  // 002BABEB jb 0x002BABEF
        c.ecx = 0u;  // 002BABED xor ecx, ecx
    }
    c.esi = R32(c.eax + 0x44u);  // 002BABEF mov esi, [eax+0x44]
    c.ebx = R32(c.esi + c.ecx * 4);  // 002BABF2 mov ebx, [esi+ecx*4]
    c.ecx = c.esi + c.ecx * 4;  // 002BABF5 lea ecx, [esi+ecx*4]
    c.ebx = c.ebx - 1u;  // 002BABF8 dec ebx
    W32(c.ecx, c.ebx);  // 002BABF9 mov [ecx], ebx
    c.ecx = R32(c.eax + 0x38u);  // 002BABFB mov ecx, [eax+0x38]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.edi));  // 002BABFE imul ecx, edi
    c.ecx = c.ecx + c.edx;  // 002BAC01 add ecx, edx
    if (c.ecx >= R32(c.eax + 0x40u)) {  // 002BAC06 jb 0x002BAC0A
        c.ecx = 0u;  // 002BAC08 xor ecx, ecx
    }
    c.edx = R32(c.eax + 0x44u);  // 002BAC0A mov edx, [eax+0x44]
    if (int32_t(R32(c.edx + c.ecx * 4)) >= int32_t(0x0u)) goto loc_002BAC22;  // 002BAC11 jnl 0x002BAC22
    Push(c, 0x833D3Cu);  // 002BAC13 push 0x833D3C
    Push(c, 0x1u);  // 002BAC18 push 0x01
    CallAt(c, 0x002938F0, 0x002BAC1F);  // 002BAC1A call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002BAC1F add esp, 0x08
loc_002BAC22:
    c.ebp = Pop(c);  // 002BAC22 pop ebp
    c.esi = Pop(c);  // 002BAC23 pop esi
    c.ebx = Pop(c);  // 002BAC24 pop ebx
    goto loc_002B2200;  // 002BAC25 jmp 0x002B2200
loc_002BAC2A:
    return Ret(c);  // 002BAC2A ret
}

// CheckWinding (002BAC30)
// CheckWinding (the winding in eax): an error (Com_Error, ERR_DROP) for fewer than 3 points, an area under 1, a
// coordinate out of range, a point off the winding's plane, an edge shorter than ON_EPSILON or a point outside an
// edge's plane. eax, ecx, edx and xmm0 to xmm6 are left as the game leaves them (each step below is the game's
// instruction on the register named, a load clearing the upper lanes, arithmetic keeping them).
void CheckWinding(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002BAC30 push ebp
    c.ebp = c.esp;  // 002BAC31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002BAC33 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x3Cu;  // 002BAC36 sub esp, 0x3C
    Push(c, c.ebx);  // 002BAC39 push ebx
    Push(c, c.esi);  // 002BAC3A push esi
    c.esi = c.eax;  // 002BAC3B mov esi, eax
    c.eax = R32(c.esi);  // 002BAC3D mov eax, [esi]
    ua = c.eax; ub = 0x3u;
    Push(c, c.edi);  // 002BAC42 push edi
    if (int32_t(ua) < int32_t(ub)) {  // 002BAC43 jnl 0x002BAC55
        Push(c, c.eax);  // 002BAC45 push eax
        Push(c, 0x833E44u);  // 002BAC46 push 0x833E44
        Push(c, 0x1u);  // 002BAC4B push 0x01
        CallAt(c, 0x002938F0, 0x002BAC52);  // 002BAC4D call 0x002938F0
        c.esp = c.esp + 0xCu;  // 002BAC52 add esp, 0x0C
    }
    c.edi = c.esi;  // 002BAC55 mov edi, esi
    CallAt(c, 0x002B2260, 0x002BAC5C);  // 002BAC57 call 0x002B2260
    LoadSS(c, 1, R32(0x83EB20u));  // 002BAC5C movss xmm1, dword ptr [0x0083EB20]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002BAC67 movss [esp+0x14], xmm0
    if (fa > fb) {  // 002BAC6D jbe 0x002BAC88
        x87_push(c, double(F(c.esp + 0x14u)));  // 002BAC6F fld [esp+0x14]
        c.esp = c.esp - 0x8u;  // 002BAC73 sub esp, 0x08
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002BAC76 fstp [esp]
        Push(c, 0x833E2Cu);  // 002BAC79 push 0x833E2C
        Push(c, 0x1u);  // 002BAC7E push 0x01
        CallAt(c, 0x002938F0, 0x002BAC85);  // 002BAC80 call 0x002938F0
        c.esp = c.esp + 0x10u;  // 002BAC85 add esp, 0x10
    }
    c.eax = c.esp + 0x18u;  // 002BAC88 lea eax, [esp+0x18]
    Push(c, c.eax);  // 002BAC8C push eax
    c.edi = c.esp + 0x28u;  // 002BAC8D lea edi, [esp+0x28]
    CallAt(c, 0x002B2340, 0x002BAC96);  // 002BAC91 call 0x002B2340
    c.eax = R32(c.esi);  // 002BAC96 mov eax, [esi]
    c.esp = c.esp + 0x4u;  // 002BAC98 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 002BAC9D mov dword ptr [esp+0x14], 0x00
    if (int32_t(ua) <= 0) goto loc_002BAF46;  // 002BACA5 jle 0x002BAF46
    c.edi = c.esi + 0x4u;  // 002BACAB lea edi, [esi+0x04]
    // 002BACAE mov edi, edi (filler)
loc_002BACB0:
    c.eax = 0u;  // 002BACB0 xor eax, eax
loc_002BACB2:
    LoadSS(c, 0, R32(c.edi + c.eax * 4));  // 002BACB2 movss xmm0, dword ptr [edi+eax*4]
    if (!(c.xmm[0].f[0] > F(0x83EC04u))) {  // 002BACBE jnbe 0x002BACCE
        LoadSS(c, 0, R32(0x83EC00u));  // 002BACC0 movss xmm0, dword ptr [0x0083EC00]
        if (!(c.xmm[0].f[0] > F(c.edi + c.eax * 4))) goto loc_002BACE6;  // 002BACCC jbe 0x002BACE6
    }
    x87_push(c, double(F(c.edi + c.eax * 4u)));  // 002BACCE fld [edi+eax*4]
    c.esp = c.esp - 0x8u;  // 002BACD1 sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002BACD4 fstp [esp]
    Push(c, 0x833E10u);  // 002BACD7 push 0x833E10
    Push(c, 0x1u);  // 002BACDC push 0x01
    CallAt(c, 0x002938F0, 0x002BACE3);  // 002BACDE call 0x002938F0
    c.esp = c.esp + 0x10u;  // 002BACE3 add esp, 0x10
loc_002BACE6:
    c.eax = c.eax + 1u;  // 002BACE6 inc eax
    if (int32_t(c.eax) < int32_t(0x3u)) goto loc_002BACB2;  // 002BACEA jl 0x002BACB2
    c.ebx = R32(c.esp + 0x14u);  // 002BACEC mov ebx, [esp+0x14]
    c.ecx = R32(c.esi);  // 002BACF0 mov ecx, [esi]
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 002BACF2 movss xmm0, dword ptr [edi+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 002BACF7 mulss xmm0, [esp+0x2C]
    LoadSS(c, 1, R32(c.edi + 0x4u));  // 002BACFD movss xmm1, dword ptr [edi+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 002BAD02 mulss xmm1, [esp+0x28]
    c.ebx = c.ebx + 1u;  // 002BAD08 inc ebx
    c.eax = 0u;  // 002BAD09 xor eax, eax
    SetLow8(c.eax, (c.ebx == c.ecx) ? 1u : 0u);  // 002BAD0D setz al
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002BAD10 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 002BAD14 movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi));  // 002BAD1A mulss xmm1, [edi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002BAD1E addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 002BAD22 subss xmm0, [esp+0x18]
    LoadSS(c, 1, R32(0x83EBFCu));  // 002BAD28 movss xmm1, dword ptr [0x0083EBFC]
    c.eax = c.eax - 1u;  // 002BAD30 dec eax
    c.eax = c.eax & c.ebx;  // 002BAD31 and eax, ebx
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 002BAD36 jnbe 0x002BAD41
        if (!(c.xmm[0].f[0] > F(0x83EBF8u))) goto loc_002BAD50;  // 002BAD3F jbe 0x002BAD50
    }
    Push(c, 0x833DF0u);  // 002BAD41 push 0x833DF0
    Push(c, 0x1u);  // 002BAD46 push 0x01
    CallAt(c, 0x002938F0, 0x002BAD4D);  // 002BAD48 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002BAD4D add esp, 0x08
loc_002BAD50:
    c.ecx = c.eax + c.eax * 2;  // 002BAD50 lea ecx, [eax+eax*2]
    LoadSS(c, 2, R32(c.esi + c.ecx * 4 + 0xCu));  // 002BAD53 movss xmm2, dword ptr [esi+ecx*4+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x8u);  // 002BAD59 subss xmm2, [edi+0x08]
    LoadSS(c, 1, R32(c.esi + c.ecx * 4 + 0x8u));  // 002BAD5E movss xmm1, dword ptr [esi+ecx*4+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x4u);  // 002BAD64 subss xmm1, [edi+0x04]
    LoadSS(c, 0, R32(c.esi + c.ecx * 4 + 0x4u));  // 002BAD69 movss xmm0, dword ptr [esi+ecx*4+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 002BAD6F subss xmm0, [edi]
    c.eax = c.esi + c.ecx * 4 + 0x4u;  // 002BAD73 lea eax, [esi+ecx*4+0x04]
    c.xmm[3] = c.xmm[2];  // 002BAD77 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002BAD7A mulss xmm3, xmm2
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 002BAD7E movss [esp+0x38], xmm2
    c.xmm[2] = c.xmm[1];  // 002BAD84 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002BAD87 mulss xmm2, xmm1
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002BAD8B movss [esp+0x34], xmm1
    c.xmm[1] = c.xmm[0];  // 002BAD91 movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002BAD94 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BAD98 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002BAD9C addss xmm3, xmm1
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 002BADA0 movss [esp+0x1C], xmm3
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002BADA6 fld [esp+0x1C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002BADAA movss [esp+0x30], xmm0
    CallAt(c, 0x0033ACF4, 0x002BADB5);  // 002BADB0 call 0x0033ACF4
    FstpF(c, c.esp + 0x20u);  // 002BADB5 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002BADB9 fld [esp+0x20]
    x87_push(c, double(F(0x83EBF8u)));  // 002BADBD fld [0x0083EBF8]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002BADC3 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002BADC5 fstp st0
    if (da > db) {  // 002BADC7 jbe 0x002BADD8
        Push(c, 0x833DD0u);  // 002BADC9 push 0x833DD0
        Push(c, 0x1u);  // 002BADCE push 0x01
        CallAt(c, 0x002938F0, 0x002BADD5);  // 002BADD0 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002BADD5 add esp, 0x08
    }
    LoadSS(c, 4, R32(c.esp + 0x38u));  // 002BADD8 movss xmm4, dword ptr [esp+0x38]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 002BADDE movss xmm2, dword ptr [esp+0x34]
    LoadSS(c, 5, R32(c.esp + 0x2Cu));  // 002BADE4 movss xmm5, dword ptr [esp+0x2C]
    LoadSS(c, 6, R32(c.esp + 0x28u));  // 002BADEA movss xmm6, dword ptr [esp+0x28]
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 002BADF0 movss xmm3, dword ptr [esp+0x30]
    c.xmm[1] = c.xmm[2];  // 002BADF6 movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002BADF9 mulss xmm1, xmm5
    c.xmm[0] = c.xmm[4];  // 002BADFD movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002BAE00 mulss xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002BAE04 subss xmm0, xmm1
    c.xmm[1] = c.xmm[3];  // 002BAE08 movaps xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002BAE0B mulss xmm1, xmm5
    LoadSS(c, 5, R32(c.esp + 0x24u));  // 002BAE0F movss xmm5, dword ptr [esp+0x24]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 002BAE15 mulss xmm3, xmm6
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002BAE19 mulss xmm2, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 002BAE1D subss xmm2, xmm3
    c.xmm[3] = c.xmm[2];  // 002BAE21 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002BAE24 mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002BAE28 mulss xmm4, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 002BAE2C subss xmm1, xmm4
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 002BAE30 movss [esp+0x44], xmm2
    c.xmm[2] = c.xmm[1];  // 002BAE36 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002BAE39 mulss xmm2, xmm1
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 002BAE3D movss [esp+0x40], xmm1
    c.xmm[1] = c.xmm[0];  // 002BAE43 movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002BAE46 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BAE4A mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002BAE4E addss xmm3, xmm1
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 002BAE52 movss [esp+0x10], xmm3
    x87_push(c, double(F(c.esp + 0x10u)));  // 002BAE58 fld [esp+0x10]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002BAE5C movss [esp+0x3C], xmm0
    CallAt(c, 0x0033ACF4, 0x002BAE67);  // 002BAE62 call 0x0033ACF4
    FstpF(c, c.esp + 0x20u);  // 002BAE67 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002BAE6B fld [esp+0x20]
    FstpF(c, c.esp + 0x10u);  // 002BAE6F fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 002BAE73 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002BAE79 fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002BAE7D fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002BAE7F fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002BAE81 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002BAE85 jnp 0x002BAEAF
        LoadSS(c, 0, R32(0x83EB20u));  // 002BAE87 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x10u);  // 002BAE8F divss xmm0, [esp+0x10]
        c.xmm[3] = c.xmm[0];  // 002BAE95 movaps xmm3, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x3Cu));  // 002BAE98 mulss xmm3, [esp+0x3C]
        c.xmm[2] = c.xmm[0];  // 002BAE9E movaps xmm2, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x40u));  // 002BAEA1 mulss xmm2, [esp+0x40]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 002BAEA7 mulss xmm0, [esp+0x44]
        goto loc_002BAEB8;  // 002BAEAD jmp 0x002BAEB8
    }
    c.xmm[0] = X86Xmm{};  // 002BAEAF xorps xmm0, xmm0
    c.xmm[2] = c.xmm[0];  // 002BAEB2 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002BAEB5 movaps xmm3, xmm0
loc_002BAEB8:
    LoadSS(c, 1, R32(c.edi + 0x8u));  // 002BAEB8 movss xmm1, dword ptr [edi+0x08]
    LoadSS(c, 4, R32(c.edi + 0x4u));  // 002BAEBD movss xmm4, dword ptr [edi+0x04]
    c.ecx = R32(c.esi);  // 002BAEC2 mov ecx, [esi]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 002BAEC4 mulss xmm4, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BAEC8 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002BAECC addss xmm1, xmm4
    c.xmm[4] = c.xmm[3];  // 002BAED0 movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.edi));  // 002BAED3 mulss xmm4, [edi]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002BAED7 addss xmm1, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EBF8u));  // 002BAEDB addss xmm1, [0x0083EBF8]
    c.eax = 0u;  // 002BAEE3 xor eax, eax
    ua = c.ecx;
    c.xmm[4] = c.xmm[1];  // 002BAEE7 movaps xmm4, xmm1
    if (int32_t(ua) <= 0) goto loc_002BAF35;  // 002BAEEA jle 0x002BAF35
    c.ecx = c.esi + 0x8u;  // 002BAEEC lea ecx, [esi+0x08]
loc_002BAEF0:
    if (c.eax == R32(c.esp + 0x14u)) goto loc_002BAF2B;  // 002BAEF4 jz 0x002BAF2B
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 002BAEF6 movss xmm1, dword ptr [ecx+0x04]
    LoadSS(c, 5, R32(c.ecx - 0x4u));  // 002BAEFB movss xmm5, dword ptr [ecx-0x04]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 002BAF00 mulss xmm5, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BAF04 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002BAF08 addss xmm1, xmm5
    c.xmm[5] = c.xmm[2];  // 002BAF0C movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.ecx));  // 002BAF0F mulss xmm5, [ecx]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002BAF13 addss xmm1, xmm5
    if (!(c.xmm[1].f[0] > c.xmm[4].f[0])) goto loc_002BAF2B;  // 002BAF1A jbe 0x002BAF2B
    Push(c, 0x833DB4u);  // 002BAF1C push 0x833DB4
    Push(c, 0x1u);  // 002BAF21 push 0x01
    CallAt(c, 0x002938F0, 0x002BAF28);  // 002BAF23 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002BAF28 add esp, 0x08
loc_002BAF2B:
    c.edx = R32(c.esi);  // 002BAF2B mov edx, [esi]
    c.eax = c.eax + 1u;  // 002BAF2D inc eax
    c.ecx = c.ecx + 0xCu;  // 002BAF2E add ecx, 0x0C
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002BAEF0;  // 002BAF33 jl 0x002BAEF0
loc_002BAF35:
    c.eax = R32(c.esi);  // 002BAF35 mov eax, [esi]
    c.edi = c.edi + 0xCu;  // 002BAF37 add edi, 0x0C
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x14u, c.ebx);  // 002BAF3C mov [esp+0x14], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_002BACB0;  // 002BAF40 jl 0x002BACB0
loc_002BAF46:
    c.edi = Pop(c);  // 002BAF46 pop edi
    c.esi = Pop(c);  // 002BAF47 pop esi
    c.ebx = Pop(c);  // 002BAF48 pop ebx
    c.esp = c.ebp;  // 002BAF49 mov esp, ebp
    c.ebp = Pop(c);  // 002BAF4B pop ebp
    return Ret(c);  // 002BAF4C ret
}

// CopyWinding (002BB370)
// CopyWinding: a copy of a winding (numpoints, points) from the game's malloc (0x42c10), counted in the active
// windings (0x00927b28) and their peak (0x00929b00)
void CopyWinding(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x927B28u);  // 002BB370 mov ecx, [0x00927B28]
    c.edx = R32(0x929B00u);  // 002BB376 mov edx, [0x00929B00]
    c.eax = R32(c.ebx);  // 002BB37C mov eax, [ebx]
    c.ecx = c.ecx + 1u;  // 002BB37E inc ecx
    ua = c.ecx; ub = c.edx;
    W32(0x927B28u, c.ecx);  // 002BB381 mov [0x00927B28], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 002BB387 jle 0x002BB38F
        W32(0x929B00u, c.ecx);  // 002BB389 mov [0x00929B00], ecx
    }
    Push(c, c.esi);  // 002BB38F push esi
    Push(c, c.edi);  // 002BB390 push edi
    c.edi = c.eax + c.eax * 2;  // 002BB391 lea edi, [eax+eax*2]
    c.edi = c.edi * 4 + 0x4u;  // 002BB394 lea edi, [edi*4+0x04]
    Push(c, c.edi);  // 002BB39B push edi
    CallAt(c, 0x00042C10, 0x002BB3A1);  // 002BB39C call 0x00042C10
    Push(c, c.edi);  // 002BB3A1 push edi
    c.esi = c.eax;  // 002BB3A2 mov esi, eax
    Push(c, 0x0u);  // 002BB3A4 push 0x00
    Push(c, c.esi);  // 002BB3A6 push esi
    CallAt(c, 0x002971A0, 0x002BB3AC);  // 002BB3A7 call 0x002971A0
    c.eax = R32(c.ebx);  // 002BB3AC mov eax, [ebx]
    c.eax = c.eax + c.eax * 2;  // 002BB3AE lea eax, [eax+eax*2]
    c.ecx = c.eax * 4 + 0x4u;  // 002BB3B1 lea ecx, [eax*4+0x04]
    Push(c, c.ecx);  // 002BB3B8 push ecx
    Push(c, c.ebx);  // 002BB3B9 push ebx
    Push(c, c.esi);  // 002BB3BA push esi
    CallAt(c, 0x00293AB0, 0x002BB3C0);  // 002BB3BB call 0x00293AB0
    c.esp = c.esp + 0x1Cu;  // 002BB3C0 add esp, 0x1C
    c.edi = Pop(c);  // 002BB3C3 pop edi
    c.eax = c.esi;  // 002BB3C4 mov eax, esi
    c.esi = Pop(c);  // 002BB3C6 pop esi
    return Ret(c);  // 002BB3C7 ret
}

// BaseWindingForPlane (002BB3D0)
// BaseWindingForPlane: a huge square winding (4 points) on the plane (normal, dist): the major axis of the normal
// (largest |component| above 0x0083ec00; none stops the game) picks vup (z up, or x for a z-major normal), made
// perpendicular to the normal and normalized (zero when its length equals 0x0083eafc), vright = vup x normal, both
// scaled by 0x0083ec04; the corners org -/+ vright +/- vup. A new winding from the game's malloc, counted as CopyWinding
void BaseWindingForPlane(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x30u;  // 002BB3D0 sub esp, 0x30
    LoadSS(c, 0, R32(0x83EC00u));  // 002BB3D3 movss xmm0, dword ptr [0x0083EC00]
    Push(c, c.esi);  // 002BB3DB push esi
    c.esi = c.eax;  // 002BB3DC mov esi, eax
    c.ecx = R32(c.esi);  // 002BB3DE mov ecx, [esi]
    W32(c.esp + 0x8u, c.ecx);  // 002BB3E0 mov [esp+0x08], ecx
    x87_push(c, double(F(c.esp + 0x8u)));  // 002BB3E4 fld [esp+0x08]
    c.eax = c.eax | 0xFFFFFFFFu;  // 002BB3E8 or eax, 0xFFFFFFFF
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002BB3EB fabs
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002BB3ED movss [esp+0x0C], xmm0
    FstpF(c, c.esp + 0x4u);  // 002BB3F3 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002BB3F7 fld [esp+0x04]
    FstpF(c, c.esp + 0x4u);  // 002BB3FB fstp [esp+0x04]
    x87_push(c, double(F(0x83EC00u)));  // 002BB3FF fld [0x0083EC00]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002BB405 fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002BB409 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002BB40B fstp st0
    if (da > db) {  // 002BB40D jbe 0x002BB41D
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 002BB40F movss xmm0, dword ptr [esp+0x04]
        c.eax = 0u;  // 002BB415 xor eax, eax
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002BB417 movss [esp+0x0C], xmm0
    }
    c.edx = R32(c.esi + 0x4u);  // 002BB41D mov edx, [esi+0x04]
    W32(c.esp + 0x8u, c.edx);  // 002BB420 mov [esp+0x08], edx
    x87_push(c, double(F(c.esp + 0x8u)));  // 002BB424 fld [esp+0x08]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002BB428 fabs
    FstpF(c, c.esp + 0x4u);  // 002BB42A fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002BB42E fld [esp+0x04]
    FstpF(c, c.esp + 0x4u);  // 002BB432 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002BB436 fld [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002BB43A fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002BB43E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002BB440 fstp st0
    if (da > db) {  // 002BB442 jbe 0x002BB455
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 002BB444 movss xmm0, dword ptr [esp+0x04]
        c.eax = 0x1u;  // 002BB44A mov eax, 0x01
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002BB44F movss [esp+0x0C], xmm0
    }
    c.ecx = R32(c.esi + 0x8u);  // 002BB455 mov ecx, [esi+0x08]
    W32(c.esp + 0x8u, c.ecx);  // 002BB458 mov [esp+0x08], ecx
    x87_push(c, double(F(c.esp + 0x8u)));  // 002BB45C fld [esp+0x08]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002BB460 fabs
    FstpF(c, c.esp + 0x8u);  // 002BB462 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002BB466 fld [esp+0x08]
    FstpF(c, c.esp + 0x4u);  // 002BB46A fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002BB46E fld [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002BB472 fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002BB476 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002BB478 fstp st0
    if (da > db) {  // 002BB47A jbe 0x002BB483
        c.eax = 0x2u;  // 002BB47C mov eax, 0x02
        goto loc_002BB497;  // 002BB481 jmp 0x002BB497
    }
    if (c.eax != 0xFFFFFFFFu) goto loc_002BB497;  // 002BB486 jnz 0x002BB497
    Push(c, 0x833EACu);  // 002BB488 push 0x833EAC
    Push(c, 0x1u);  // 002BB48D push 0x01
    CallAt(c, 0x002938F0, 0x002BB494);  // 002BB48F call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002BB494 add esp, 0x08
loc_002BB497:
    ua = c.eax;
    c.xmm[3] = X86Xmm{};  // 002BB499 xorps xmm3, xmm3
    c.xmm[2] = c.xmm[3];  // 002BB49C movaps xmm2, xmm3
    c.xmm[4] = c.xmm[3];  // 002BB49F movaps xmm4, xmm3
    if (int32_t(ua) < 0) goto loc_002BB4C0;  // 002BB4A2 jl 0x002BB4C0
    if (int32_t(c.eax) > int32_t(0x1u)) {  // 002BB4A7 jle 0x002BB4B8
        if (c.eax != 0x2u) goto loc_002BB4C0;  // 002BB4AC jnz 0x002BB4C0
        LoadSS(c, 2, R32(0x83EB20u));  // 002BB4AE movss xmm2, dword ptr [0x0083EB20]
        goto loc_002BB4C0;  // 002BB4B6 jmp 0x002BB4C0
    }
    LoadSS(c, 4, R32(0x83EB20u));  // 002BB4B8 movss xmm4, dword ptr [0x0083EB20]
loc_002BB4C0:
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002BB4C0 movss xmm0, dword ptr [esi+0x08]
    LoadSS(c, 1, R32(c.esi));  // 002BB4C5 movss xmm1, dword ptr [esi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002BB4C9 mulss xmm1, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002BB4CD mulss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002BB4D1 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 002BB4D5 movss xmm1, dword ptr [esi+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002BB4DA mulss xmm1, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002BB4DE addss xmm0, xmm1
    c.xmm[1] = c.xmm[3];  // 002BB4E2 movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002BB4E5 subss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002BB4E9 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 002BB4EC mulss xmm0, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002BB4F0 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 002BB4F4 movss xmm2, dword ptr [esi+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002BB4F9 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002BB4FD addss xmm2, xmm3
    LoadSS(c, 3, R32(c.esi + 0x8u));  // 002BB501 movss xmm3, dword ptr [esi+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002BB506 mulss xmm3, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002BB50A addss xmm3, xmm4
    c.xmm[1] = c.xmm[3];  // 002BB50E movaps xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002BB511 mulss xmm1, xmm3
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002BB515 movss [esp+0x18], xmm3
    c.xmm[3] = c.xmm[2];  // 002BB51B movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002BB51E mulss xmm3, xmm2
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002BB522 movss [esp+0x14], xmm2
    c.xmm[2] = c.xmm[0];  // 002BB528 movaps xmm2, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002BB52B addss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002BB52F mulss xmm2, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002BB533 addss xmm1, xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002BB537 movss [esp+0x0C], xmm1
    x87_push(c, double(F(c.esp + 0xCu)));  // 002BB53D fld [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002BB541 movss [esp+0x10], xmm0
    CallAt(c, 0x0033ACF4, 0x002BB54C);  // 002BB547 call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 002BB54C fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002BB550 fld [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 002BB554 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 002BB558 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002BB55E fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002BB562 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002BB564 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002BB566 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002BB56A jnp 0x002BB594
        LoadSS(c, 6, R32(0x83EB20u));  // 002BB56C movss xmm6, dword ptr [0x0083EB20]
        c.xmm[6].f[0] = c.xmm[6].f[0] / F(c.esp + 0xCu);  // 002BB574 divss xmm6, [esp+0x0C]
        c.xmm[4] = c.xmm[6];  // 002BB57A movaps xmm4, xmm6
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x10u));  // 002BB57D mulss xmm4, [esp+0x10]
        c.xmm[3] = c.xmm[6];  // 002BB583 movaps xmm3, xmm6
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x14u));  // 002BB586 mulss xmm3, [esp+0x14]
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x18u));  // 002BB58C mulss xmm6, [esp+0x18]
        goto loc_002BB59D;  // 002BB592 jmp 0x002BB59D
    }
    c.xmm[3] = X86Xmm{};  // 002BB594 xorps xmm3, xmm3
    c.xmm[6] = c.xmm[3];  // 002BB597 movaps xmm6, xmm3
    c.xmm[4] = c.xmm[3];  // 002BB59A movaps xmm4, xmm3
loc_002BB59D:
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002BB59D movss xmm0, dword ptr [esp+0x38]
    LoadSS(c, 1, R32(c.esi));  // 002BB5A3 movss xmm1, dword ptr [esi]
    LoadSS(c, 2, R32(c.esi + 0x8u));  // 002BB5A7 movss xmm2, dword ptr [esi+0x08]
    c.eax = R32(0x927B28u);  // 002BB5AC mov eax, [0x00927B28]
    LoadSS(c, 5, R32(c.esi));  // 002BB5B1 movss xmm5, dword ptr [esi]
    c.ecx = R32(0x929B00u);  // 002BB5B5 mov ecx, [0x00929B00]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BB5BB mulss xmm1, xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002BB5BF movss [esp+0x1C], xmm1
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 002BB5C5 movss xmm1, dword ptr [esi+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BB5CA mulss xmm1, xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002BB5CE movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 002BB5D4 movss xmm1, dword ptr [esi+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BB5D9 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002BB5DD movss xmm0, dword ptr [esi+0x08]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002BB5E2 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 002BB5E8 movss xmm1, dword ptr [esi+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002BB5ED mulss xmm1, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002BB5F1 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002BB5F5 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi));  // 002BB5F9 movss xmm1, dword ptr [esi]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002BB5FD mulss xmm2, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002BB601 mulss xmm1, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002BB605 subss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 002BB609 movss xmm2, dword ptr [esi+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002BB60E mulss xmm2, xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 002BB612 mulss xmm5, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 002BB616 subss xmm2, xmm5
    LoadSS(c, 5, R32(0x83EC04u));  // 002BB61A movss xmm5, dword ptr [0x0083EC04]
    c.eax = c.eax + 1u;  // 002BB622 inc eax
    ua = c.eax; ub = c.ecx;
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002BB625 mulss xmm4, xmm5
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 002BB629 mulss xmm3, xmm5
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 002BB62D mulss xmm6, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002BB631 mulss xmm0, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002BB635 mulss xmm1, xmm5
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002BB639 mulss xmm2, xmm5
    W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 002BB63D movss [esp+0x10], xmm4
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 002BB643 movss [esp+0x14], xmm3
    W32(c.esp + 0x18u, c.xmm[6].u[0]);  // 002BB649 movss [esp+0x18], xmm6
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002BB64F movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002BB655 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 002BB65B movss [esp+0x30], xmm2
    W32(0x927B28u, c.eax);  // 002BB661 mov [0x00927B28], eax
    if (int32_t(ua) > int32_t(ub)) {  // 002BB666 jle 0x002BB66D
        W32(0x929B00u, c.eax);  // 002BB668 mov [0x00929B00], eax
    }
    Push(c, 0x34u);  // 002BB66D push 0x34
    CallAt(c, 0x00042C10, 0x002BB674);  // 002BB66F call 0x00042C10
    Push(c, 0x34u);  // 002BB674 push 0x34
    c.esi = c.eax;  // 002BB676 mov esi, eax
    Push(c, 0x0u);  // 002BB678 push 0x00
    Push(c, c.esi);  // 002BB67A push esi
    CallAt(c, 0x002971A0, 0x002BB680);  // 002BB67B call 0x002971A0
    LoadSS(c, 3, R32(c.esp + 0x38u));  // 002BB680 movss xmm3, dword ptr [esp+0x38]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002BB686 movss xmm0, dword ptr [esp+0x2C]
    LoadSS(c, 6, R32(c.esp + 0x20u));  // 002BB68C movss xmm6, dword ptr [esp+0x20]
    LoadSS(c, 4, R32(c.esp + 0x3Cu));  // 002BB692 movss xmm4, dword ptr [esp+0x3C]
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 002BB698 movss xmm1, dword ptr [esp+0x30]
    LoadSS(c, 5, R32(c.esp + 0x40u));  // 002BB69E movss xmm5, dword ptr [esp+0x40]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 002BB6A4 movss xmm2, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002BB6AA subss xmm0, xmm3
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + 0x2Cu));  // 002BB6AE addss xmm3, [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 002BB6B4 subss xmm1, xmm4
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.esp + 0x30u));  // 002BB6B8 addss xmm4, [esp+0x30]
    c.xmm[7] = c.xmm[0];  // 002BB6BE movaps xmm7, xmm0
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 002BB6C1 addss xmm7, xmm6
    W32(c.esi + 0x4u, c.xmm[7].u[0]);  // 002BB6C5 movss [esi+0x04], xmm7
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 002BB6CA subss xmm2, xmm5
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], F(c.esp + 0x34u));  // 002BB6CE addss xmm5, [esp+0x34]
    c.xmm[7] = c.xmm[1];  // 002BB6D4 movaps xmm7, xmm1
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], F(c.esp + 0x24u));  // 002BB6D7 addss xmm7, [esp+0x24]
    W32(c.esi + 0x8u, c.xmm[7].u[0]);  // 002BB6DD movss [esi+0x08], xmm7
    c.xmm[7] = c.xmm[2];  // 002BB6E2 movaps xmm7, xmm2
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], F(c.esp + 0x28u));  // 002BB6E5 addss xmm7, [esp+0x28]
    W32(c.esi + 0xCu, c.xmm[7].u[0]);  // 002BB6EB movss [esi+0x0C], xmm7
    c.xmm[7] = c.xmm[3];  // 002BB6F0 movaps xmm7, xmm3
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 002BB6F3 addss xmm7, xmm6
    W32(c.esi + 0x10u, c.xmm[7].u[0]);  // 002BB6F7 movss [esi+0x10], xmm7
    c.xmm[6] = c.xmm[4];  // 002BB6FC movaps xmm6, xmm4
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], F(c.esp + 0x24u));  // 002BB6FF addss xmm6, [esp+0x24]
    W32(c.esi + 0x14u, c.xmm[6].u[0]);  // 002BB705 movss [esi+0x14], xmm6
    LoadSS(c, 6, R32(c.esp + 0x28u));  // 002BB70A movss xmm6, dword ptr [esp+0x28]
    c.xmm[7] = c.xmm[5];  // 002BB710 movaps xmm7, xmm5
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 002BB713 addss xmm7, xmm6
    W32(c.esi + 0x18u, c.xmm[7].u[0]);  // 002BB717 movss [esi+0x18], xmm7
    LoadSS(c, 7, R32(c.esp + 0x20u));  // 002BB71C movss xmm7, dword ptr [esp+0x20]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 002BB722 subss xmm3, xmm7
    W32(c.esi + 0x1Cu, c.xmm[3].u[0]);  // 002BB726 movss [esi+0x1C], xmm3
    LoadSS(c, 3, R32(c.esp + 0x24u));  // 002BB72B movss xmm3, dword ptr [esp+0x24]
    c.esp = c.esp + 0x10u;  // 002BB731 add esp, 0x10
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 002BB734 subss xmm4, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[6].f[0];  // 002BB738 subss xmm5, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 002BB73C subss xmm0, xmm7
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002BB740 subss xmm1, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 002BB744 subss xmm2, xmm6
    W32(c.esi + 0x20u, c.xmm[4].u[0]);  // 002BB748 movss [esi+0x20], xmm4
    W32(c.esi + 0x24u, c.xmm[5].u[0]);  // 002BB74D movss [esi+0x24], xmm5
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 002BB752 movss [esi+0x28], xmm0
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);  // 002BB757 movss [esi+0x2C], xmm1
    W32(c.esi + 0x30u, c.xmm[2].u[0]);  // 002BB75C movss [esi+0x30], xmm2
    W32(c.esi, 0x4u);  // 002BB761 mov dword ptr [esi], 0x04
    c.eax = c.esi;  // 002BB767 mov eax, esi
    c.esi = Pop(c);  // 002BB769 pop esi
    c.esp = c.esp + 0x30u;  // 002BB76A add esp, 0x30
    return Ret(c);  // 002BB76D ret
}

// Cbuf_ExecuteText (002C63A0): Q3's Cbuf_ExecuteText: when 0 the text run now (its length set and 0x2C6140 called,
// else Cbuf_Execute), 1 inserted (0x2AAB40), 2 appended (Cbuf_AddText), else "Cbuf_ExecuteText: bad exec_when" (in:
// ECX)
void Cbuf_ExecuteText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 002C63A0 mov eax, [esp+0x04]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 002C63A4 sub eax, 0x00
    if (ua != ub) {  // 002C63A7 jz 0x002C63D6
        c.eax = c.eax - 1u;  // 002C63A9 dec eax
        if (c.eax != 0) {  // 002C63AA jz 0x002C63CD
            c.eax = c.eax - 1u;  // 002C63AC dec eax
            if (c.eax != 0) {  // 002C63AD jz 0x002C63C4
                W32(c.esp + 0x8u, 0x833CF4u);  // 002C63AF mov dword ptr [esp+0x08], 0x833CF4
                W32(c.esp + 0x4u, 0x0u);  // 002C63B7 mov dword ptr [esp+0x04], 0x00
                return Jump(c, 0x002938F0);  // 002C63BF jmp 0x002938F0
            }
            c.eax = R32(c.esp + 0x8u);  // 002C63C4 mov eax, [esp+0x08]
            return Jump(c, 0x002AABB0);  // 002C63C8 jmp 0x002AABB0
        }
        c.eax = R32(c.esp + 0x8u);  // 002C63CD mov eax, [esp+0x08]
        return Jump(c, 0x002AAB40);  // 002C63D1 jmp 0x002AAB40
    }
    Push(c, c.ebx);  // 002C63D6 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 002C63D7 mov ebx, [esp+0x0C]
    if (c.ebx == 0) goto loc_002C63FA;  // 002C63DD jz 0x002C63FA
    c.eax = c.ebx;  // 002C63DF mov eax, ebx
    c.edx = c.eax + 0x1u;  // 002C63E1 lea edx, [eax+0x01]
loc_002C63E4:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C63E4 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C63E6 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002C63E4;  // 002C63E9 jnz 0x002C63E4
    ua = c.eax; ub = c.edx;
    c.eax = c.eax - c.edx;  // 002C63EB sub eax, edx
    W32(c.esp + 0x8u, c.eax);  // 002C63ED mov [esp+0x08], eax
    if (ua == ub) goto loc_002C63FA;  // 002C63F1 jz 0x002C63FA
    CallAt(c, 0x002C6140, 0x002C63F8);  // 002C63F3 call 0x002C6140
    c.ebx = Pop(c);  // 002C63F8 pop ebx
    return Ret(c);  // 002C63F9 ret
loc_002C63FA:
    c.ebx = Pop(c);  // 002C63FA pop ebx
    return Jump(c, 0x002C62B0);  // 002C63FB jmp 0x002C62B0
}

// CM_InitBoxHull (002CAB00)
// CM_InitBoxHull: the temporary box hull: its brush array set to one brush (0x1fa90), its three vectors (+0x10, +0x20,
// +0x30) the constant at 0x0082e290, +0x40 / +0x44 zero, +0x48 0
void CM_InitBoxHull(X86Context& c) {
    Push(c, 0x1u);  // 002CAB00 push 0x01
    c.eax = c.esi;  // 002CAB02 mov eax, esi
    W32(c.esi, 0x0u);  // 002CAB04 mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 002CAB0A mov dword ptr [esi+0x04], 0x00
    CallAt(c, 0x0001FA90, 0x002CAB16);  // 002CAB11 call 0x0001FA90
    c.ecx = R32(0x82E290u);  // 002CAB16 mov ecx, [0x0082E290]
    c.xmm[0] = X86Xmm{};  // 002CAB1C xorps xmm0, xmm0
    c.eax = c.esi + 0x30u;  // 002CAB1F lea eax, [esi+0x30]
    W32(c.eax, c.ecx);  // 002CAB22 mov [eax], ecx
    c.edx = R32(0x82E294u);  // 002CAB24 mov edx, [0x0082E294]
    W32(c.eax + 0x4u, c.edx);  // 002CAB2A mov [eax+0x04], edx
    c.ecx = R32(0x82E298u);  // 002CAB2D mov ecx, [0x0082E298]
    W32(c.eax + 0x8u, c.ecx);  // 002CAB33 mov [eax+0x08], ecx
    c.edx = R32(0x82E29Cu);  // 002CAB36 mov edx, [0x0082E29C]
    W32(c.eax + 0xCu, c.edx);  // 002CAB3C mov [eax+0x0C], edx
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 002CAB3F movss [esi+0x40], xmm0
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 002CAB44 movss [esi+0x44], xmm0
    W32(c.esi + 0x48u, 0x0u);  // 002CAB49 mov dword ptr [esi+0x48], 0x00
    c.ecx = R32(0x82E290u);  // 002CAB50 mov ecx, [0x0082E290]
    c.eax = c.esi + 0x10u;  // 002CAB56 lea eax, [esi+0x10]
    W32(c.eax, c.ecx);  // 002CAB59 mov [eax], ecx
    c.edx = R32(0x82E294u);  // 002CAB5B mov edx, [0x0082E294]
    W32(c.eax + 0x4u, c.edx);  // 002CAB61 mov [eax+0x04], edx
    c.ecx = R32(0x82E298u);  // 002CAB64 mov ecx, [0x0082E298]
    W32(c.eax + 0x8u, c.ecx);  // 002CAB6A mov [eax+0x08], ecx
    c.edx = R32(0x82E29Cu);  // 002CAB6D mov edx, [0x0082E29C]
    W32(c.eax + 0xCu, c.edx);  // 002CAB73 mov [eax+0x0C], edx
    c.ecx = R32(0x82E290u);  // 002CAB76 mov ecx, [0x0082E290]
    c.eax = c.esi + 0x20u;  // 002CAB7C lea eax, [esi+0x20]
    W32(c.eax, c.ecx);  // 002CAB7F mov [eax], ecx
    c.edx = R32(0x82E294u);  // 002CAB81 mov edx, [0x0082E294]
    W32(c.eax + 0x4u, c.edx);  // 002CAB87 mov [eax+0x04], edx
    c.ecx = R32(0x82E298u);  // 002CAB8A mov ecx, [0x0082E298]
    W32(c.eax + 0x8u, c.ecx);  // 002CAB90 mov [eax+0x08], ecx
    c.edx = R32(0x82E29Cu);  // 002CAB93 mov edx, [0x0082E29C]
    W32(c.eax + 0xCu, c.edx);  // 002CAB99 mov [eax+0x0C], edx
    c.eax = c.esi;  // 002CAB9C mov eax, esi
    return Ret(c);  // 002CAB9E ret
}

// CM_BoxLeafnums_r_2 (002CC750)
// the second CM_BoxLeafnums_r (reached through a pointer): the same walk without the nearest plane distance. Each
// node's plane against the box (list +0x10 mins, +0x20 maxs, the far corner per axis where the normal is at or above
// 0x0082e680, the near one where at or below); both sides recurse into the first child and go on with the second,
// else the side the box is on (side 0, only with NaN, reads the plane pointer as the game does); a leaf goes to the
// list's store callback (+0x34) with the node number as given
void CM_BoxLeafnums_r_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002CC750 push ebp
    c.ebp = c.esp;  // 002CC751 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CC753 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 002CC756 sub esp, 0x24
    c.edx = R32(0x95F6B8u);  // 002CC759 mov edx, [0x0095F6B8]
    c.eax = R32(c.ebp + 0xCu);  // 002CC75F mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 002CC762 push ebx
    c.ebx = R32(c.edx + 0xCu);  // 002CC763 mov ebx, [edx+0x0C]
    Push(c, c.esi);  // 002CC766 push esi
    Push(c, c.edi);  // 002CC767 push edi
    c.edi = R32(c.ebp + 0x8u);  // 002CC768 mov edi, [ebp+0x08]
loc_002CC76B:
    c.xmm[5] = M128(0x82E680u);  // 002CC76B movaps xmm5, [0x0082E680]
loc_002CC772:
    ua = c.eax; ub = R32(c.edx + 0x8u);
    c.ecx = c.eax;  // 002CC775 mov ecx, eax
    if (ua >= ub) {  // 002CC777 jb 0x002CC77B
        c.ecx = 0u;  // 002CC779 xor ecx, ecx
    }
    c.esi = R32(c.edx + 0xCu);  // 002CC77B mov esi, [edx+0x0C]
    c.ecx = c.ecx << 4u;  // 002CC77E shl ecx, 0x04
    c.ecx = c.ecx + c.esi;  // 002CC781 add ecx, esi
    c.esi = c.ecx;  // 002CC783 mov esi, ecx
    if (uint32_t(R16(c.esi)) == 0xFFFFu) {  // 002CC789 jnz 0x002CC862
        c.eax = R32(c.esi + 0x4u);  // 002CC78F mov eax, [esi+0x04]
        c.xmm[1] = M128(c.eax);  // 002CC792 movaps xmm1, [eax]
        c.xmm[3] = M128(c.edi + 0x20u);  // 002CC795 movaps xmm3, [edi+0x20]
        c.xmm[4] = M128(c.edi + 0x10u);  // 002CC799 movaps xmm4, [edi+0x10]
        c.xmm[7] = c.xmm[3];  // 002CC79D movaps xmm7, xmm3
        c.xmm[0] = c.xmm[5];  // 002CC7A0 movaps xmm0, xmm5
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 2); }  // 002CC7A3 cmpps xmm0, xmm1, 0x02
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[7].u[i], b = v.u[i]; c.xmm[7].u[i] = a & b; } }  // 002CC7A7 andps xmm7, xmm0
        c.xmm[6] = c.xmm[0];  // 002CC7AA movaps xmm6, xmm0
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[6].u[i], b = v.u[i]; c.xmm[6].u[i] = ~a & b; } }  // 002CC7AD andnps xmm6, xmm4
        c.xmm[0] = c.xmm[7];  // 002CC7B0 movaps xmm0, xmm7
        { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a | b; } }  // 002CC7B3 orps xmm0, xmm6
        MulPs(c.xmm[0], c.xmm[1]);  // 002CC7B6 mulps xmm0, xmm1
        c.xmm[6] = c.xmm[0];  // 002CC7B9 movaps xmm6, xmm0
        c.xmm[7] = c.xmm[0];  // 002CC7BC movaps xmm7, xmm0
        ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 002CC7BF shufps xmm6, xmm0, 0xAA
        ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002CC7C3 shufps xmm7, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002CC7C7 addss xmm0, xmm7
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002CC7CB addss xmm0, xmm6
        M128(c.esp + 0x10u) = c.xmm[0];  // 002CC7CF movaps [esp+0x10], xmm0
        c.xmm[2] = c.xmm[1];  // 002CC7D4 movaps xmm2, xmm1
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 2); }  // 002CC7D7 cmpps xmm2, xmm5, 0x02
        c.xmm[0] = c.xmm[2];  // 002CC7DB movaps xmm0, xmm2
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 002CC7DE andnps xmm0, xmm4
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a & b; } }  // 002CC7E1 andps xmm3, xmm2
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a | b; } }  // 002CC7E4 orps xmm3, xmm0
        c.xmm[0] = c.xmm[3];  // 002CC7E7 movaps xmm0, xmm3
        MulPs(c.xmm[0], c.xmm[1]);  // 002CC7EA mulps xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 002CC7ED movaps xmm1, xmm0
        c.xmm[2] = c.xmm[0];  // 002CC7F0 movaps xmm2, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002CC7F3 shufps xmm1, xmm0, 0xAA
        ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002CC7F7 shufps xmm2, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002CC7FB addss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CC7FF addss xmm0, xmm1
        M128(c.esp + 0x20u) = c.xmm[0];  // 002CC803 movaps [esp+0x20], xmm0
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 002CC808 movss xmm0, dword ptr [esp+0x10]
        c.ecx = 0u;  // 002CC80E xor ecx, ecx
        if (c.xmm[0].f[0] >= F(c.eax + 0xCu)) {  // 002CC814 jb 0x002CC81B
            c.ecx = 0x1u;  // 002CC816 mov ecx, 0x01
        }
        LoadSS(c, 0, R32(c.eax + 0xCu));  // 002CC81B movss xmm0, dword ptr [eax+0x0C]
        if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 002CC825 jbe 0x002CC82A
            c.ecx = c.ecx | 0x2u;  // 002CC827 or ecx, 0x02
        }
        if (c.ecx == 0x3u) {  // 002CC82D jnz 0x002CC854
            c.eax = R32(c.esi + 0x8u);  // 002CC82F mov eax, [esi+0x08]
            c.eax = c.eax - c.ebx;  // 002CC832 sub eax, ebx
            c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 002CC834 sar eax, 0x04
            Push(c, c.eax);  // 002CC837 push eax
            Push(c, c.edi);  // 002CC838 push edi
            CallAt(c, 0x002CC750, 0x002CC83E);  // 002CC839 call 0x002CC750
            c.eax = R32(c.esi + 0xCu);  // 002CC83E mov eax, [esi+0x0C]
            c.edx = R32(0x95F6B8u);  // 002CC841 mov edx, [0x0095F6B8]
            c.eax = c.eax - c.ebx;  // 002CC847 sub eax, ebx
            c.esp = c.esp + 0x8u;  // 002CC849 add esp, 0x08
            c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 002CC84C sar eax, 0x04
            goto loc_002CC76B;  // 002CC84F jmp 0x002CC76B
        }
        c.eax = R32(c.esi + c.ecx * 4 + 0x4u);  // 002CC854 mov eax, [esi+ecx*4+0x04]
        c.eax = c.eax - c.ebx;  // 002CC858 sub eax, ebx
        c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 002CC85A sar eax, 0x04
        goto loc_002CC772;  // 002CC85D jmp 0x002CC772
    }
    Push(c, c.eax);  // 002CC862 push eax
    Push(c, c.edi);  // 002CC863 push edi
    CallAt(c, R32(c.edi + 0x34u), 0x002CC867);  // 002CC864 call [edi+0x34]
    c.esp = c.esp + 0x8u;  // 002CC867 add esp, 0x08
    c.edi = Pop(c);  // 002CC86A pop edi
    c.esi = Pop(c);  // 002CC86B pop esi
    c.ebx = Pop(c);  // 002CC86C pop ebx
    c.esp = c.ebp;  // 002CC86D mov esp, ebp
    c.ebp = Pop(c);  // 002CC86F pop ebp
    return Ret(c);  // 002CC870 ret
}

// AtExit_FreeWorldTrees (00379920)
// AtExit_FreeWorldTrees: the world trees' block (0x00960034, count 0x00960030) freed at exit
void AtExit_FreeWorldTrees(X86Context& c) {
    c.eax = R32(0x960034u);  // 00379920 mov eax, [0x00960034]
    Push(c, c.esi);  // 00379925 push esi
    c.esi = 0u;  // 00379926 xor esi, esi
    if (c.eax != c.esi) {  // 0037992A jz 0x00379935
        Push(c, c.eax);  // 0037992C push eax
        CallAt(c, 0x000939B0, 0x00379932);  // 0037992D call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00379932 add esp, 0x04
    }
    W32(0x960034u, c.esi);  // 00379935 mov [0x00960034], esi
    W32(0x960030u, c.esi);  // 0037993B mov [0x00960030], esi
    c.esi = Pop(c);  // 00379941 pop esi
    return Ret(c);  // 00379942 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002BA8E0) { decomp::exact::Mat34_Transpose3(ctx); }
DECOMP_FUNC(002BAB30) { decomp::exact::CM_AdjustAreaPortalState(ctx); }
DECOMP_FUNC(002BAC30) { decomp::exact::CheckWinding(ctx); }
DECOMP_FUNC(002BB370) { decomp::exact::CopyWinding(ctx); }
DECOMP_FUNC(002BB3D0) { decomp::exact::BaseWindingForPlane(ctx); }
DECOMP_FUNC(002C63A0) { decomp::exact::Cbuf_ExecuteText(ctx); }
DECOMP_FUNC(002CAB00) { decomp::exact::CM_InitBoxHull(ctx); }
DECOMP_FUNC(002CC750) { decomp::exact::CM_BoxLeafnums_r_2(ctx); }
DECOMP_FUNC(00379920) { decomp::exact::AtExit_FreeWorldTrees(ctx); }
