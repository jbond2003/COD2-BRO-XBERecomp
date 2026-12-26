// game / actor, agent 3 round 19: small functions (0x216390, 0x216770, 0x21EE00, 0x2341F0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a3_r19(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r19(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r19(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 always set, sf and af clear)
inline uint32_t LahfOf_a3_r19(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r19(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Actor_BuildAimTrace (00216390): (the actor at [esp+0xAC]) a local trace record built (0x2BD50, the 0x985FDC counter
// bumped), filled with 0x11D640 vector copies and run through 0x2144F0
void Actor_BuildAimTrace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8Cu;  // 00216390 sub esp, 0x8C
    Push(c, c.ebx);  // 00216396 push ebx
    c.ebx = 0u;  // 00216397 xor ebx, ebx
    Push(c, c.ebp);  // 00216399 push ebp
    Push(c, c.esi);  // 0021639A push esi
    Push(c, c.edi);  // 0021639B push edi
    c.esi = c.esp + 0x44u;  // 0021639C lea esi, [esp+0x44]
    W16(c.esp + 0x1Cu, uint16_t((c.ebx & 0xFFFF)));  // 002163A0 mov word ptr [esp+0x1C], bx
    W32(c.esp + 0x20u, c.ebx);  // 002163A5 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 002163A9 mov [esp+0x24], ebx
    W16(c.esp + 0x40u, uint16_t((c.ebx & 0xFFFF)));  // 002163AD mov word ptr [esp+0x40], bx
    W16(c.esp + 0x42u, uint16_t((c.ebx & 0xFFFF)));  // 002163B2 mov word ptr [esp+0x42], bx
    W32(c.esp + 0x30u, c.ebx);  // 002163B7 mov [esp+0x30], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 002163BB mov [esp+0x2C], ebx
    W32(c.esp + 0x28u, c.ebx);  // 002163BF mov [esp+0x28], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 002163C3 mov [esp+0x3C], ebx
    W32(c.esp + 0x38u, c.ebx);  // 002163C7 mov [esp+0x38], ebx
    W32(c.esp + 0x34u, c.ebx);  // 002163CB mov [esp+0x34], ebx
    CallAt(c, 0x0002BD50, 0x002163D4);  // 002163CF call 0x0002BD50
    c.eax = R32(0x985FDCu);  // 002163D4 mov eax, [0x00985FDC]
    c.edx = R32(c.esp + 0xACu);  // 002163D9 mov edx, [esp+0xAC]
    c.xmm[0] = X86Xmm{};  // 002163E0 xorps xmm0, xmm0
    c.eax = c.eax + 1u;  // 002163E3 inc eax
    W32(0x985FDCu, c.eax);  // 002163E4 mov [0x00985FDC], eax
    W32(c.edx + 0x68u, c.eax);  // 002163E9 mov [edx+0x68], eax
    c.eax = c.esp + 0x1Cu;  // 002163EC lea eax, [esp+0x1C]
    c.ecx = c.eax;  // 002163F0 mov ecx, eax
    W32(c.edx + 0x74u, c.eax);  // 002163F2 mov [edx+0x74], eax
    c.eax = c.edx;  // 002163F5 mov eax, edx
    W32(c.esp + 0x84u, c.ebx);  // 002163F7 mov [esp+0x84], ebx
    W32(c.esp + 0x8Cu, c.ebx);  // 002163FE mov [esp+0x8C], ebx
    W32(c.esp + 0x90u, c.ebx);  // 00216405 mov [esp+0x90], ebx
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0021640C movss [esp+0x94], xmm0
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00216415 movss [esp+0x98], xmm0
    W32(c.edx + 0x6Cu, c.ebx);  // 0021641E mov [edx+0x6C], ebx
    W32(c.edx + 0x70u, c.ecx);  // 00216421 mov [edx+0x70], ecx
    W32(c.edx + 0x78u, c.xmm[0].u[0]);  // 00216424 movss [edx+0x78], xmm0
    W32(c.esp + 0x88u, c.eax);  // 00216429 mov [esp+0x88], eax
loc_00216430:
    c.esi = R32(c.esp + 0xBCu);  // 00216430 mov esi, [esp+0xBC]
    ua = c.eax; ub = R32(c.esi);
    c.ecx = c.eax;  // 00216439 mov ecx, eax
    W32(c.esp + 0x18u, c.ecx);  // 0021643B mov [esp+0x18], ecx
    if (ua == ub) goto loc_002166C6;  // 0021643F jz 0x002166C6
    c.eax = R32(c.eax + 0x6Cu);  // 00216445 mov eax, [eax+0x6C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x88u, c.eax);  // 0021644A mov [esp+0x88], eax
    if (ua != ub) {  // 00216451 jz 0x0021645A
        c.edi = c.esp + 0x1Cu;  // 00216453 lea edi, [esp+0x1C]
        W32(c.eax + 0x70u, c.edi);  // 00216457 mov [eax+0x70], edi
    }
    ua = uint32_t(R16(c.ecx + 0x24u)); ub = (c.ebx & 0xFFFF);
    W32(c.esp + 0x14u, c.ebx);  // 0021645E mov [esp+0x14], ebx
    if (int16_t(ua) <= int16_t(ub)) goto loc_00216683;  // 00216462 jle 0x00216683
    W32(c.esp + 0x10u, c.ebx);  // 00216468 mov [esp+0x10], ebx
    // 0021646C lea esp, [esp] (filler)
loc_00216470:
    c.edx = R32(c.ecx + 0x64u);  // 00216470 mov edx, [ecx+0x64]
    c.eax = R32(c.esp + 0x10u);  // 00216473 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xA4u);  // 00216477 mov ecx, [esp+0xA4]
    c.ebp = c.edx + c.eax * 1;  // 0021647E lea ebp, [edx+eax*1]
    if (uint32_t(R8(c.ecx + c.ebp * 1 + 0x4u)) != (c.ebx & 0xFF)) goto loc_00216658;  // 00216485 jnz 0x00216658
    c.edx = R32(0x95F4F4u);  // 0021648B mov edx, [0x0095F4F4]
    c.eax = 0u;  // 00216491 xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.ebp)));  // 00216493 mov ax, word ptr [ebp]
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 00216497 shr ax, 0x09
    c.eax = c.eax - 1u;  // 0021649B dec eax
    c.eax = (c.eax & 0xFFFF);  // 0021649C movzx eax, ax
    if (R32(c.edx + c.eax * 4 + 0x8u) == c.ebx) goto loc_00216658;  // 002164A3 jz 0x00216658
    SetLow16(c.eax, uint32_t(R16(c.ebp)));  // 002164A9 mov ax, word ptr [ebp]
    if ((c.eax & 0xFFFF) != (c.ebx & 0xFFFF)) {  // 002164B0 jz 0x002164B8
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002164BC;  // 002164B6 jnz 0x002164BC
    }
    c.eax = 0u;  // 002164B8 xor eax, eax
    goto loc_002164E2;  // 002164BA jmp 0x002164E2
loc_002164BC:
    c.ecx = 0u;  // 002164BC xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002164BE mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002164C1 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002164C5 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002164C6 movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 002164C9 mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == c.ebx) {  // 002164CF jnz 0x002164D5
        c.eax = 0u;  // 002164D1 xor eax, eax
        goto loc_002164E2;  // 002164D3 jmp 0x002164E2
    }
    c.edx = R32(c.ecx + 0x10u);  // 002164D5 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002164D8 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002164DD shl eax, 0x07
    c.eax = c.eax + c.edx;  // 002164E0 add eax, edx
loc_002164E2:
    LoadSS(c, 0, R32(c.eax + 0x4Cu));  // 002164E2 movss xmm0, dword ptr [eax+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0xCu);  // 002164E7 subss xmm0, [esi+0x0C]
    c.xmm[1] = c.xmm[0];  // 002164EC movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002164EF mulss xmm1, xmm0
    if (c.xmm[1].f[0] > F(c.esi + 0x10u)) goto loc_00216658;  // 002164F7 jnbe 0x00216658
    LoadSS(c, 1, R32(c.eax + 0x48u));  // 002164FD movss xmm1, dword ptr [eax+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x8u);  // 00216502 subss xmm1, [esi+0x08]
    LoadSS(c, 0, R32(c.eax + 0x44u));  // 00216507 movss xmm0, dword ptr [eax+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x4u);  // 0021650C subss xmm0, [esi+0x04]
    c.xmm[2] = c.xmm[1];  // 00216511 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00216514 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00216518 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0021651B mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0021651F addss xmm2, xmm1
    if (c.xmm[2].f[0] > F(c.esi + 0xCu)) goto loc_00216658;  // 00216527 jnbe 0x00216658
    c.edi = R32(c.esi + 0x14u);  // 0021652D mov edi, [esi+0x14]
    c.edx = 0u;  // 00216530 xor edx, edx
    if (int32_t(c.edi) <= int32_t(c.ebx)) goto loc_00216582;  // 00216534 jle 0x00216582
    c.ecx = R32(c.esp + 0xBCu);  // 00216536 mov ecx, [esp+0xBC]
    c.esi = R32(c.esi + 0x1Cu);  // 0021653D mov esi, [esi+0x1C]
    c.ecx = R32(c.ecx + 0x18u);  // 00216540 mov ecx, [ecx+0x18]
    goto loc_00216550;  // 00216543 jmp 0x00216550
loc_00216550:
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 00216550 movss xmm0, dword ptr [ecx+0x04]
    LoadSS(c, 1, R32(c.eax + 0x44u));  // 00216555 movss xmm1, dword ptr [eax+0x44]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x48u));  // 0021655A mulss xmm0, [eax+0x48]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx));  // 0021655F mulss xmm1, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00216563 addss xmm0, xmm1
    if (c.xmm[0].f[0] > F(c.esi)) goto loc_00216651;  // 0021656A jnbe 0x00216651
    c.edx = c.edx + 1u;  // 00216570 inc edx
    c.ecx = c.ecx + 0x8u;  // 00216571 add ecx, 0x08
    c.esi = c.esi + 0x4u;  // 00216574 add esi, 0x04
    if (int32_t(c.edx) < int32_t(c.edi)) goto loc_00216550;  // 00216579 jl 0x00216550
    c.esi = R32(c.esp + 0xBCu);  // 0021657B mov esi, [esp+0xBC]
loc_00216582:
    c.ecx = R32(0x985FDCu);  // 00216582 mov ecx, [0x00985FDC]
    ua = R32(c.eax + 0x68u); ub = c.ecx;
    c.edx = R32(c.esp + 0x18u);  // 0021658B mov edx, [esp+0x18]
    LoadSS(c, 1, R32(c.ebp + 0x8u));  // 0021658F movss xmm1, dword ptr [ebp+0x08]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edx + 0x78u));  // 00216594 addss xmm1, [edx+0x78]
    if (ua == ub) {  // 00216599 jnz 0x002165C1
        if (c.xmm[1].f[0] >= F(c.eax + 0x78u)) goto loc_00216658;  // 0021659F jnb 0x00216658
        c.ecx = R32(c.eax + 0x70u);  // 002165A5 mov ecx, [eax+0x70]
        if (c.ecx == c.ebx) goto loc_002165E9;  // 002165AA jz 0x002165E9
        c.esi = R32(c.eax + 0x6Cu);  // 002165AC mov esi, [eax+0x6C]
        W32(c.ecx + 0x6Cu, c.esi);  // 002165AF mov [ecx+0x6C], esi
        c.ecx = R32(c.eax + 0x6Cu);  // 002165B2 mov ecx, [eax+0x6C]
        if (c.ecx == c.ebx) goto loc_002165E9;  // 002165B7 jz 0x002165E9
        c.esi = R32(c.eax + 0x70u);  // 002165B9 mov esi, [eax+0x70]
        W32(c.ecx + 0x70u, c.esi);  // 002165BC mov [ecx+0x70], esi
        goto loc_002165E9;  // 002165BF jmp 0x002165E9
    }
    x87_push(c, double(F(c.eax + 0x44u)));  // 002165C1 fld [eax+0x44]
    W32(c.eax + 0x68u, c.ecx);  // 002165C4 mov [eax+0x68], ecx
    c.ecx = R32(c.esp + 0xB0u);  // 002165C7 mov ecx, [esp+0xB0]
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST_a3_r19(c, 0); ST_a3_r19(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002165CE fsub [ecx]
    x87_push(c, double(F(c.eax + 0x48u)));  // 002165D0 fld [eax+0x48]
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r19(c, 0); ST_a3_r19(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002165D3 fsub [ecx+0x04]
    { double v = ST_a3_r19(c, 0); x87_push(c, v); }  // 002165D6 fld st0
    { double s = ST_a3_r19(c, 1); double d = ST_a3_r19(c, 0); ST_a3_r19(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002165D8 fmul st0, st1
    { double v = ST_a3_r19(c, 2); x87_push(c, v); }  // 002165DA fld st2
    { double s = ST_a3_r19(c, 3); double d = ST_a3_r19(c, 0); ST_a3_r19(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002165DC fmul st0, st3
    { double s = ST_a3_r19(c, 0); double d = ST_a3_r19(c, 1); ST_a3_r19(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002165DE faddp st1, st0
    { ST_a3_r19(c, 0) = x87_prec(c, std::sqrt(ST_a3_r19(c, 0))); }  // 002165E0 fsqrt
    { ST_a3_r19(c, 2) = ST_a3_r19(c, 0); x87_pop(c); }  // 002165E2 fstp st2
    { ST_a3_r19(c, 0) = ST_a3_r19(c, 0); x87_pop(c); }  // 002165E4 fstp st0
    FstpF_a3_r19(c, c.eax + 0x7Cu);  // 002165E6 fstp [eax+0x7C]
loc_002165E9:
    LoadSS(c, 0, R32(c.eax + 0x7Cu));  // 002165E9 movss xmm0, dword ptr [eax+0x7C]
    W32(c.eax + 0x74u, c.edx);  // 002165EE mov [eax+0x74], edx
    W32(c.eax + 0x78u, c.xmm[1].u[0]);  // 002165F1 movss [eax+0x78], xmm1
    c.edx = R32(c.esp + 0x88u);  // 002165F6 mov edx, [esp+0x88]
    c.esi = 0u;  // 002165FD xor esi, esi
    ua = c.edx; ub = c.ebx;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00216601 addss xmm0, xmm1
    c.ecx = c.esp + 0x1Cu;  // 00216605 lea ecx, [esp+0x1C]
    if (ua == ub) goto loc_00216632;  // 00216609 jz 0x00216632
    goto loc_00216610;  // 0021660B jmp 0x00216610
loc_00216610:
    c.edx = R32(c.ecx + 0x6Cu);  // 00216610 mov edx, [ecx+0x6C]
    LoadSS(c, 1, R32(c.edx + 0x7Cu));  // 00216613 movss xmm1, dword ptr [edx+0x7C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edx + 0x78u));  // 00216618 addss xmm1, [edx+0x78]
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_00216632;  // 00216620 jnb 0x00216632
    c.esi = c.esi + 1u;  // 00216622 inc esi
    if (int32_t(c.esi) >= int32_t(0xC350u)) goto loc_00216695;  // 00216629 jnl 0x00216695
    ua = R32(c.edx + 0x6Cu); ub = c.ebx;
    c.ecx = c.edx;  // 0021662E mov ecx, edx
    if (ua != ub) goto loc_00216610;  // 00216630 jnz 0x00216610
loc_00216632:
    c.esi = R32(c.esp + 0xBCu);  // 00216632 mov esi, [esp+0xBC]
    W32(c.eax + 0x70u, c.ecx);  // 00216639 mov [eax+0x70], ecx
    c.edx = R32(c.ecx + 0x6Cu);  // 0021663C mov edx, [ecx+0x6C]
    W32(c.eax + 0x6Cu, c.edx);  // 0021663F mov [eax+0x6C], edx
    W32(c.ecx + 0x6Cu, c.eax);  // 00216642 mov [ecx+0x6C], eax
    c.ecx = R32(c.eax + 0x6Cu);  // 00216645 mov ecx, [eax+0x6C]
    if (c.ecx == c.ebx) goto loc_00216658;  // 0021664A jz 0x00216658
    W32(c.ecx + 0x70u, c.eax);  // 0021664C mov [ecx+0x70], eax
    goto loc_00216658;  // 0021664F jmp 0x00216658
loc_00216651:
    c.esi = R32(c.esp + 0xBCu);  // 00216651 mov esi, [esp+0xBC]
loc_00216658:
    c.ecx = R32(c.esp + 0x18u);  // 00216658 mov ecx, [esp+0x18]
    c.eax = R32(c.esp + 0x14u);  // 0021665C mov eax, [esp+0x14]
    c.ebp = R32(c.esp + 0x10u);  // 00216660 mov ebp, [esp+0x10]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x24u)))));  // 00216664 movsx edx, word ptr [ecx+0x24]
    c.eax = c.eax + 1u;  // 00216668 inc eax
    c.ebp = c.ebp + 0xCu;  // 00216669 add ebp, 0x0C
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x14u, c.eax);  // 0021666E mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.ebp);  // 00216672 mov [esp+0x10], ebp
    if (int32_t(ua) < int32_t(ub)) goto loc_00216470;  // 00216676 jl 0x00216470
    c.edx = R32(c.esp + 0xACu);  // 0021667C mov edx, [esp+0xAC]
loc_00216683:
    W32(c.ecx + 0x70u, c.ebx);  // 00216683 mov [ecx+0x70], ebx
    c.eax = R32(c.esp + 0x88u);  // 00216686 mov eax, [esp+0x88]
    if (c.eax != c.ebx) goto loc_00216430;  // 0021668F jnz 0x00216430
loc_00216695:
    c.ecx = c.esp + 0x58u;  // 00216695 lea ecx, [esp+0x58]
    CallAt(c, 0x0011D640, 0x0021669E);  // 00216699 call 0x0011D640
    c.ecx = c.esp + 0x54u;  // 0021669E lea ecx, [esp+0x54]
    CallAt(c, 0x0011D640, 0x002166A7);  // 002166A2 call 0x0011D640
    c.ecx = c.esp + 0x50u;  // 002166A7 lea ecx, [esp+0x50]
    CallAt(c, 0x0011D640, 0x002166B0);  // 002166AB call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 002166B0 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011D640, 0x002166B9);  // 002166B4 call 0x0011D640
    c.edi = Pop(c);  // 002166B9 pop edi
    c.esi = Pop(c);  // 002166BA pop esi
    c.ebp = Pop(c);  // 002166BB pop ebp
    c.eax = 0u;  // 002166BC xor eax, eax
    c.ebx = Pop(c);  // 002166BE pop ebx
    c.esp = c.esp + 0x8Cu;  // 002166BF add esp, 0x8C
    return Ret(c);  // 002166C5 ret
loc_002166C6:
    c.ecx = R32(c.esp + 0xA0u);  // 002166C6 mov ecx, [esp+0xA0]
    if (c.ecx == c.ebx) {  // 002166CF jnz 0x00216705
        c.ecx = c.esp + 0x58u;  // 002166D1 lea ecx, [esp+0x58]
        CallAt(c, 0x0011D640, 0x002166DA);  // 002166D5 call 0x0011D640
        c.ecx = c.esp + 0x54u;  // 002166DA lea ecx, [esp+0x54]
        CallAt(c, 0x0011D640, 0x002166E3);  // 002166DE call 0x0011D640
        c.ecx = c.esp + 0x50u;  // 002166E3 lea ecx, [esp+0x50]
        CallAt(c, 0x0011D640, 0x002166EC);  // 002166E7 call 0x0011D640
        c.ecx = c.esp + 0x4Cu;  // 002166EC lea ecx, [esp+0x4C]
        CallAt(c, 0x0011D640, 0x002166F5);  // 002166F0 call 0x0011D640
        c.edi = Pop(c);  // 002166F5 pop edi
        c.esi = Pop(c);  // 002166F6 pop esi
        c.ebp = Pop(c);  // 002166F7 pop ebp
        c.eax = 0x1u;  // 002166F8 mov eax, 0x01
        c.ebx = Pop(c);  // 002166FD pop ebx
        c.esp = c.esp + 0x8Cu;  // 002166FE add esp, 0x8C
        return Ret(c);  // 00216704 ret
    }
    c.esi = R32(c.esp + 0xB8u);  // 00216705 mov esi, [esp+0xB8]
    Push(c, c.esi);  // 0021670C push esi
    c.esi = R32(c.esp + 0xB8u);  // 0021670D mov esi, [esp+0xB8]
    Push(c, c.esi);  // 00216714 push esi
    Push(c, c.eax);  // 00216715 push eax
    c.eax = R32(c.esp + 0xBCu);  // 00216716 mov eax, [esp+0xBC]
    Push(c, c.edx);  // 0021671D push edx
    c.edx = R32(c.esp + 0xB8u);  // 0021671E mov edx, [esp+0xB8]
    Push(c, c.eax);  // 00216725 push eax
    Push(c, c.edx);  // 00216726 push edx
    c.edx = R32(c.esp + 0xBCu);  // 00216727 mov edx, [esp+0xBC]
    CallAt(c, 0x002144F0, 0x00216733);  // 0021672E call 0x002144F0
    c.ecx = c.esp + 0x58u;  // 00216733 lea ecx, [esp+0x58]
    c.esi = c.eax;  // 00216737 mov esi, eax
    CallAt(c, 0x0011D640, 0x0021673E);  // 00216739 call 0x0011D640
    c.ecx = c.esp + 0x54u;  // 0021673E lea ecx, [esp+0x54]
    CallAt(c, 0x0011D640, 0x00216747);  // 00216742 call 0x0011D640
    c.ecx = c.esp + 0x50u;  // 00216747 lea ecx, [esp+0x50]
    CallAt(c, 0x0011D640, 0x00216750);  // 0021674B call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 00216750 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011D640, 0x00216759);  // 00216754 call 0x0011D640
    c.edi = Pop(c);  // 00216759 pop edi
    c.eax = c.esi;  // 0021675A mov eax, esi
    c.esi = Pop(c);  // 0021675C pop esi
    c.ebp = Pop(c);  // 0021675D pop ebp
    c.ebx = Pop(c);  // 0021675E pop ebx
    c.esp = c.esp + 0x8Cu;  // 0021675F add esp, 0x8C
    return Ret(c);  // 00216765 ret
}

// Actor_BuildAimTrace2 (00216770): the second form of the aim-trace builder: a local trace record built (0x2BD50, the
// 0x985FDC counter bumped), filled with 0x11D640 copies and run through 0x2144F0
void Actor_BuildAimTrace2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x84u;  // 00216770 sub esp, 0x84
    Push(c, c.ebx);  // 00216776 push ebx
    c.ebx = 0u;  // 00216777 xor ebx, ebx
    Push(c, c.ebp);  // 00216779 push ebp
    Push(c, c.esi);  // 0021677A push esi
    Push(c, c.edi);  // 0021677B push edi
    c.esi = c.esp + 0x3Cu;  // 0021677C lea esi, [esp+0x3C]
    W16(c.esp + 0x14u, uint16_t((c.ebx & 0xFFFF)));  // 00216780 mov word ptr [esp+0x14], bx
    W32(c.esp + 0x18u, c.ebx);  // 00216785 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00216789 mov [esp+0x1C], ebx
    W16(c.esp + 0x38u, uint16_t((c.ebx & 0xFFFF)));  // 0021678D mov word ptr [esp+0x38], bx
    W16(c.esp + 0x3Au, uint16_t((c.ebx & 0xFFFF)));  // 00216792 mov word ptr [esp+0x3A], bx
    W32(c.esp + 0x28u, c.ebx);  // 00216797 mov [esp+0x28], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0021679B mov [esp+0x24], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0021679F mov [esp+0x20], ebx
    W32(c.esp + 0x34u, c.ebx);  // 002167A3 mov [esp+0x34], ebx
    W32(c.esp + 0x30u, c.ebx);  // 002167A7 mov [esp+0x30], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 002167AB mov [esp+0x2C], ebx
    CallAt(c, 0x0002BD50, 0x002167B4);  // 002167AF call 0x0002BD50
    c.eax = R32(0x985FDCu);  // 002167B4 mov eax, [0x00985FDC]
    c.edx = R32(c.esp + 0xA4u);  // 002167B9 mov edx, [esp+0xA4]
    c.xmm[0] = X86Xmm{};  // 002167C0 xorps xmm0, xmm0
    c.eax = c.eax + 1u;  // 002167C3 inc eax
    W32(0x985FDCu, c.eax);  // 002167C4 mov [0x00985FDC], eax
    W32(c.edx + 0x68u, c.eax);  // 002167C9 mov [edx+0x68], eax
    c.eax = c.esp + 0x14u;  // 002167CC lea eax, [esp+0x14]
    c.ecx = c.eax;  // 002167D0 mov ecx, eax
    W32(c.edx + 0x74u, c.eax);  // 002167D2 mov [edx+0x74], eax
    c.eax = c.edx;  // 002167D5 mov eax, edx
    W32(c.esp + 0x7Cu, c.ebx);  // 002167D7 mov [esp+0x7C], ebx
    W32(c.esp + 0x84u, c.ebx);  // 002167DB mov [esp+0x84], ebx
    W32(c.esp + 0x88u, c.ebx);  // 002167E2 mov [esp+0x88], ebx
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 002167E9 movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 002167F2 movss [esp+0x90], xmm0
    W32(c.edx + 0x6Cu, c.ebx);  // 002167FB mov [edx+0x6C], ebx
    W32(c.edx + 0x70u, c.ecx);  // 002167FE mov [edx+0x70], ecx
    W32(c.edx + 0x78u, c.xmm[0].u[0]);  // 00216801 movss [edx+0x78], xmm0
    W32(c.esp + 0x80u, c.eax);  // 00216806 mov [esp+0x80], eax
    // 0021680D lea ecx, [ecx] (filler)
loc_00216810:
    c.ecx = R32(c.esp + 0xB4u);  // 00216810 mov ecx, [esp+0xB4]
    ua = c.eax; ub = R32(c.ecx);
    c.edi = c.eax;  // 00216819 mov edi, eax
    if (ua == ub) goto loc_00216A33;  // 0021681B jz 0x00216A33
    c.eax = R32(c.eax + 0x6Cu);  // 00216821 mov eax, [eax+0x6C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x80u, c.eax);  // 00216826 mov [esp+0x80], eax
    if (ua != ub) {  // 0021682D jz 0x00216836
        c.esi = c.esp + 0x14u;  // 0021682F lea esi, [esp+0x14]
        W32(c.eax + 0x70u, c.esi);  // 00216833 mov [eax+0x70], esi
    }
    ua = uint32_t(R16(c.edi + 0x24u)); ub = (c.ebx & 0xFFFF);
    W32(c.esp + 0x10u, c.ebx);  // 0021683A mov [esp+0x10], ebx
    if (int16_t(ua) <= int16_t(ub)) goto loc_002169F0;  // 0021683E jle 0x002169F0
    c.ebp = 0u;  // 00216844 xor ebp, ebp
    goto loc_00216850;  // 00216846 jmp 0x00216850
loc_00216850:
    c.edx = R32(c.edi + 0x64u);  // 00216850 mov edx, [edi+0x64]
    c.eax = R32(c.esp + 0x9Cu);  // 00216853 mov eax, [esp+0x9C]
    c.edx = c.edx + c.ebp;  // 0021685A add edx, ebp
    if (uint32_t(R8(c.edx + c.eax * 1 + 0x4u)) != (c.ebx & 0xFF)) goto loc_002169D1;  // 00216860 jnz 0x002169D1
    c.esi = R32(0x95F4F4u);  // 00216866 mov esi, [0x0095F4F4]
    c.eax = 0u;  // 0021686C xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.edx)));  // 0021686E mov ax, word ptr [edx]
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 00216871 shr ax, 0x09
    c.eax = c.eax - 1u;  // 00216875 dec eax
    c.eax = (c.eax & 0xFFFF);  // 00216876 movzx eax, ax
    if (R32(c.esi + c.eax * 4 + 0x8u) == c.ebx) goto loc_002169D1;  // 0021687D jz 0x002169D1
    SetLow16(c.eax, uint32_t(R16(c.edx)));  // 00216883 mov ax, word ptr [edx]
    if ((c.eax & 0xFFFF) != (c.ebx & 0xFFFF)) {  // 00216889 jz 0x00216891
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_00216895;  // 0021688F jnz 0x00216895
    }
    c.eax = 0u;  // 00216891 xor eax, eax
    goto loc_002168C2;  // 00216893 jmp 0x002168C2
loc_00216895:
    c.ecx = 0u;  // 00216895 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 00216897 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 0021689A shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 0021689E dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 0021689F movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 002168A2 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == c.ebx) {  // 002168A8 jnz 0x002168AE
        c.eax = 0u;  // 002168AA xor eax, eax
        goto loc_002168BB;  // 002168AC jmp 0x002168BB
    }
    c.esi = R32(c.ecx + 0x10u);  // 002168AE mov esi, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002168B1 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002168B6 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 002168B9 add eax, esi
loc_002168BB:
    c.ecx = R32(c.esp + 0xB4u);  // 002168BB mov ecx, [esp+0xB4]
loc_002168C2:
    LoadSS(c, 0, R32(c.eax + 0x4Cu));  // 002168C2 movss xmm0, dword ptr [eax+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0xCu);  // 002168C7 subss xmm0, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 002168CC movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002168CF mulss xmm1, xmm0
    if (c.xmm[1].f[0] > F(c.ecx + 0x10u)) goto loc_002169D1;  // 002168D7 jnbe 0x002169D1
    LoadSS(c, 1, R32(c.eax + 0x48u));  // 002168DD movss xmm1, dword ptr [eax+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x8u);  // 002168E2 subss xmm1, [ecx+0x08]
    LoadSS(c, 0, R32(c.eax + 0x44u));  // 002168E7 movss xmm0, dword ptr [eax+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x4u);  // 002168EC subss xmm0, [ecx+0x04]
    c.xmm[2] = c.xmm[1];  // 002168F1 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002168F4 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002168F8 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002168FB mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002168FF addss xmm2, xmm1
    if (c.xmm[2].f[0] > F(c.ecx + 0xCu)) goto loc_002169D1;  // 00216907 jnbe 0x002169D1
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 0021690D movss xmm1, dword ptr [edx+0x08]
    c.edx = R32(0x985FDCu);  // 00216912 mov edx, [0x00985FDC]
    ua = R32(c.eax + 0x68u); ub = c.edx;
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edi + 0x78u));  // 0021691B addss xmm1, [edi+0x78]
    if (ua == ub) {  // 00216920 jnz 0x00216948
        if (c.xmm[1].f[0] >= F(c.eax + 0x78u)) goto loc_002169D1;  // 00216926 jnb 0x002169D1
        c.ecx = R32(c.eax + 0x70u);  // 0021692C mov ecx, [eax+0x70]
        if (c.ecx == c.ebx) goto loc_00216970;  // 00216931 jz 0x00216970
        c.edx = R32(c.eax + 0x6Cu);  // 00216933 mov edx, [eax+0x6C]
        W32(c.ecx + 0x6Cu, c.edx);  // 00216936 mov [ecx+0x6C], edx
        c.ecx = R32(c.eax + 0x6Cu);  // 00216939 mov ecx, [eax+0x6C]
        if (c.ecx == c.ebx) goto loc_00216970;  // 0021693E jz 0x00216970
        c.edx = R32(c.eax + 0x70u);  // 00216940 mov edx, [eax+0x70]
        W32(c.ecx + 0x70u, c.edx);  // 00216943 mov [ecx+0x70], edx
        goto loc_00216970;  // 00216946 jmp 0x00216970
    }
    c.ecx = R32(c.esp + 0xA8u);  // 00216948 mov ecx, [esp+0xA8]
    x87_push(c, double(F(c.eax + 0x44u)));  // 0021694F fld [eax+0x44]
    W32(c.eax + 0x68u, c.edx);  // 00216952 mov [eax+0x68], edx
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST_a3_r19(c, 0); ST_a3_r19(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00216955 fsub [ecx]
    x87_push(c, double(F(c.eax + 0x48u)));  // 00216957 fld [eax+0x48]
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r19(c, 0); ST_a3_r19(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0021695A fsub [ecx+0x04]
    { double v = ST_a3_r19(c, 0); x87_push(c, v); }  // 0021695D fld st0
    { double s = ST_a3_r19(c, 1); double d = ST_a3_r19(c, 0); ST_a3_r19(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 0021695F fmul st0, st1
    { double v = ST_a3_r19(c, 2); x87_push(c, v); }  // 00216961 fld st2
    { double s = ST_a3_r19(c, 3); double d = ST_a3_r19(c, 0); ST_a3_r19(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00216963 fmul st0, st3
    { double s = ST_a3_r19(c, 0); double d = ST_a3_r19(c, 1); ST_a3_r19(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00216965 faddp st1, st0
    { ST_a3_r19(c, 0) = x87_prec(c, std::sqrt(ST_a3_r19(c, 0))); }  // 00216967 fsqrt
    { ST_a3_r19(c, 2) = ST_a3_r19(c, 0); x87_pop(c); }  // 00216969 fstp st2
    { ST_a3_r19(c, 0) = ST_a3_r19(c, 0); x87_pop(c); }  // 0021696B fstp st0
    FstpF_a3_r19(c, c.eax + 0x7Cu);  // 0021696D fstp [eax+0x7C]
loc_00216970:
    LoadSS(c, 0, R32(c.eax + 0x7Cu));  // 00216970 movss xmm0, dword ptr [eax+0x7C]
    W32(c.eax + 0x74u, c.edi);  // 00216975 mov [eax+0x74], edi
    W32(c.eax + 0x78u, c.xmm[1].u[0]);  // 00216978 movss [eax+0x78], xmm1
    c.edx = R32(c.esp + 0x80u);  // 0021697D mov edx, [esp+0x80]
    c.esi = 0u;  // 00216984 xor esi, esi
    ua = c.edx; ub = c.ebx;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00216988 addss xmm0, xmm1
    c.ecx = c.esp + 0x14u;  // 0021698C lea ecx, [esp+0x14]
    if (ua == ub) goto loc_002169B4;  // 00216990 jz 0x002169B4
loc_00216992:
    c.edx = R32(c.ecx + 0x6Cu);  // 00216992 mov edx, [ecx+0x6C]
    LoadSS(c, 1, R32(c.edx + 0x7Cu));  // 00216995 movss xmm1, dword ptr [edx+0x7C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edx + 0x78u));  // 0021699A addss xmm1, [edx+0x78]
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_002169B4;  // 002169A2 jnb 0x002169B4
    c.esi = c.esi + 1u;  // 002169A4 inc esi
    if (int32_t(c.esi) >= int32_t(0xC350u)) goto loc_00216A02;  // 002169AB jnl 0x00216A02
    ua = R32(c.edx + 0x6Cu); ub = c.ebx;
    c.ecx = c.edx;  // 002169B0 mov ecx, edx
    if (ua != ub) goto loc_00216992;  // 002169B2 jnz 0x00216992
loc_002169B4:
    W32(c.eax + 0x70u, c.ecx);  // 002169B4 mov [eax+0x70], ecx
    c.edx = R32(c.ecx + 0x6Cu);  // 002169B7 mov edx, [ecx+0x6C]
    W32(c.eax + 0x6Cu, c.edx);  // 002169BA mov [eax+0x6C], edx
    W32(c.ecx + 0x6Cu, c.eax);  // 002169BD mov [ecx+0x6C], eax
    c.ecx = R32(c.eax + 0x6Cu);  // 002169C0 mov ecx, [eax+0x6C]
    if (c.ecx != c.ebx) {  // 002169C5 jz 0x002169CA
        W32(c.ecx + 0x70u, c.eax);  // 002169C7 mov [ecx+0x70], eax
    }
    c.ecx = R32(c.esp + 0xB4u);  // 002169CA mov ecx, [esp+0xB4]
loc_002169D1:
    c.eax = R32(c.esp + 0x10u);  // 002169D1 mov eax, [esp+0x10]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x24u)))));  // 002169D5 movsx edx, word ptr [edi+0x24]
    c.eax = c.eax + 1u;  // 002169D9 inc eax
    c.ebp = c.ebp + 0xCu;  // 002169DA add ebp, 0x0C
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x10u, c.eax);  // 002169DF mov [esp+0x10], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00216850;  // 002169E3 jl 0x00216850
    c.edx = R32(c.esp + 0xA4u);  // 002169E9 mov edx, [esp+0xA4]
loc_002169F0:
    W32(c.edi + 0x70u, c.ebx);  // 002169F0 mov [edi+0x70], ebx
    c.eax = R32(c.esp + 0x80u);  // 002169F3 mov eax, [esp+0x80]
    if (c.eax != c.ebx) goto loc_00216810;  // 002169FC jnz 0x00216810
loc_00216A02:
    c.ecx = c.esp + 0x50u;  // 00216A02 lea ecx, [esp+0x50]
    CallAt(c, 0x0011D640, 0x00216A0B);  // 00216A06 call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 00216A0B lea ecx, [esp+0x4C]
    CallAt(c, 0x0011D640, 0x00216A14);  // 00216A0F call 0x0011D640
    c.ecx = c.esp + 0x48u;  // 00216A14 lea ecx, [esp+0x48]
    CallAt(c, 0x0011D640, 0x00216A1D);  // 00216A18 call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 00216A1D lea ecx, [esp+0x44]
    CallAt(c, 0x0011D640, 0x00216A26);  // 00216A21 call 0x0011D640
    c.edi = Pop(c);  // 00216A26 pop edi
    c.esi = Pop(c);  // 00216A27 pop esi
    c.ebp = Pop(c);  // 00216A28 pop ebp
    c.eax = 0u;  // 00216A29 xor eax, eax
    c.ebx = Pop(c);  // 00216A2B pop ebx
    c.esp = c.esp + 0x84u;  // 00216A2C add esp, 0x84
    return Ret(c);  // 00216A32 ret
loc_00216A33:
    c.ecx = R32(c.esp + 0x98u);  // 00216A33 mov ecx, [esp+0x98]
    if (c.ecx == c.ebx) {  // 00216A3C jnz 0x00216A72
        c.ecx = c.esp + 0x50u;  // 00216A3E lea ecx, [esp+0x50]
        CallAt(c, 0x0011D640, 0x00216A47);  // 00216A42 call 0x0011D640
        c.ecx = c.esp + 0x4Cu;  // 00216A47 lea ecx, [esp+0x4C]
        CallAt(c, 0x0011D640, 0x00216A50);  // 00216A4B call 0x0011D640
        c.ecx = c.esp + 0x48u;  // 00216A50 lea ecx, [esp+0x48]
        CallAt(c, 0x0011D640, 0x00216A59);  // 00216A54 call 0x0011D640
        c.ecx = c.esp + 0x44u;  // 00216A59 lea ecx, [esp+0x44]
        CallAt(c, 0x0011D640, 0x00216A62);  // 00216A5D call 0x0011D640
        c.edi = Pop(c);  // 00216A62 pop edi
        c.esi = Pop(c);  // 00216A63 pop esi
        c.ebp = Pop(c);  // 00216A64 pop ebp
        c.eax = 0x1u;  // 00216A65 mov eax, 0x01
        c.ebx = Pop(c);  // 00216A6A pop ebx
        c.esp = c.esp + 0x84u;  // 00216A6B add esp, 0x84
        return Ret(c);  // 00216A71 ret
    }
    c.esi = R32(c.esp + 0xB0u);  // 00216A72 mov esi, [esp+0xB0]
    Push(c, c.esi);  // 00216A79 push esi
    c.esi = R32(c.esp + 0xB0u);  // 00216A7A mov esi, [esp+0xB0]
    Push(c, c.esi);  // 00216A81 push esi
    Push(c, c.eax);  // 00216A82 push eax
    c.eax = R32(c.esp + 0xB4u);  // 00216A83 mov eax, [esp+0xB4]
    Push(c, c.edx);  // 00216A8A push edx
    c.edx = R32(c.esp + 0xB0u);  // 00216A8B mov edx, [esp+0xB0]
    Push(c, c.eax);  // 00216A92 push eax
    Push(c, c.edx);  // 00216A93 push edx
    c.edx = R32(c.esp + 0xB4u);  // 00216A94 mov edx, [esp+0xB4]
    CallAt(c, 0x002144F0, 0x00216AA0);  // 00216A9B call 0x002144F0
    c.ecx = c.esp + 0x50u;  // 00216AA0 lea ecx, [esp+0x50]
    c.esi = c.eax;  // 00216AA4 mov esi, eax
    CallAt(c, 0x0011D640, 0x00216AAB);  // 00216AA6 call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 00216AAB lea ecx, [esp+0x4C]
    CallAt(c, 0x0011D640, 0x00216AB4);  // 00216AAF call 0x0011D640
    c.ecx = c.esp + 0x48u;  // 00216AB4 lea ecx, [esp+0x48]
    CallAt(c, 0x0011D640, 0x00216ABD);  // 00216AB8 call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 00216ABD lea ecx, [esp+0x44]
    CallAt(c, 0x0011D640, 0x00216AC6);  // 00216AC1 call 0x0011D640
    c.edi = Pop(c);  // 00216AC6 pop edi
    c.eax = c.esi;  // 00216AC7 mov eax, esi
    c.esi = Pop(c);  // 00216AC9 pop esi
    c.ebp = Pop(c);  // 00216ACA pop ebp
    c.ebx = Pop(c);  // 00216ACB pop ebx
    c.esp = c.esp + 0x84u;  // 00216ACC add esp, 0x84
    return Ret(c);  // 00216AD2 ret
}

// Actor_ThinkCombatState (0021EE00): (ebp the actor) the combat think step: 0x212190 range test, then the cover and
// target checks (0x2009C0, 0x203050) and the state's handler chosen
void Actor_ThinkCombatState(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.eax);  // 0021EE00 push eax
    c.eax = R32(c.edx + 0x3Cu);  // 0021EE01 mov eax, [edx+0x3C]
    c.esi = c.ebp;  // 0021EE04 mov esi, ebp
    CallAt(c, 0x00212190, 0x0021EE0B);  // 0021EE06 call 0x00212190
    SetHigh8(c.eax, LahfOf_a3_r19(c.xmm[0].f[0], F(0x83EAFCu)));  // 0021EE12 lahf
    if (EvenParity_a3_r19(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0021EE16 jnp 0x0021EE2D
        c.esi = 0x2u;  // 0021EE18 mov esi, 0x02
        c.eax = c.ebp;  // 0021EE1D mov eax, ebp
        CallAt(c, 0x00200110, 0x0021EE24);  // 0021EE1F call 0x00200110
        c.esi = Pop(c);  // 0021EE24 pop esi
        c.eax = 0x1u;  // 0021EE25 mov eax, 0x01
        c.ebp = Pop(c);  // 0021EE2A pop ebp
        c.ecx = Pop(c);  // 0021EE2B pop ecx
        return Ret(c);  // 0021EE2C ret
    }
    Push(c, c.ebx);  // 0021EE2D push ebx
    Push(c, c.edi);  // 0021EE2E push edi
    c.edi = R32(c.ebp + 0x4u);  // 0021EE2F mov edi, [ebp+0x04]
    CallAt(c, 0x002009C0, 0x0021EE37);  // 0021EE32 call 0x002009C0
    if (int16_t(uint32_t(R16(c.ebp + 0x740u))) > int16_t(0x0u)) goto loc_0021EE6C;  // 0021EE3F jnle 0x0021EE6C
    SetLow8(c.ebx, uint32_t(R8(c.ebp + 0x7DEu)));  // 0021EE41 mov bl, byte ptr [ebp+0x7DE]
    if ((c.ebx & 0xFF) == 0) {  // 0021EE49 jnz 0x0021EE5C
        c.eax = 0u;  // 0021EE4B xor eax, eax
        c.ecx = c.ebp;  // 0021EE4D mov ecx, ebp
        CallAt(c, 0x00203050, 0x0021EE54);  // 0021EE4F call 0x00203050
        if (c.eax == 0) goto loc_0021EE6C;  // 0021EE56 jz 0x0021EE6C
        if ((c.ebx & 0xFF) == 0) goto loc_0021EE7C;  // 0021EE5A jz 0x0021EE7C
    }
    c.eax = 0x1u;  // 0021EE5C mov eax, 0x01
    c.ecx = c.ebp;  // 0021EE61 mov ecx, ebp
    CallAt(c, 0x00203050, 0x0021EE68);  // 0021EE63 call 0x00203050
    if (c.eax != 0) goto loc_0021EE7C;  // 0021EE6A jnz 0x0021EE7C
loc_0021EE6C:
    Push(c, 0x1u);  // 0021EE6C push 0x01
    Push(c, 0x1u);  // 0021EE6E push 0x01
    Push(c, 0x41C80000u);  // 0021EE70 push 0x41C80000
    c.eax = c.ebp;  // 0021EE75 mov eax, ebp
    CallAt(c, 0x0021A180, 0x0021EE7C);  // 0021EE77 call 0x0021A180
loc_0021EE7C:
    c.edi = 0u;  // 0021EE7C xor edi, edi
    if (int16_t(uint32_t(R16(c.ebp + 0x740u))) <= int16_t((c.edi & 0xFFFF))) goto loc_0021EF4C;  // 0021EE85 jle 0x0021EF4C
    c.eax = R32(c.ebp);  // 0021EE8B mov eax, [ebp]
    W32(c.ebp + 0x13E8u, 0x83CF44u);  // 0021EE8E mov dword ptr [ebp+0x13E8], 0x83CF44
    LoadSS(c, 1, R32(c.ebp + 0x750u));  // 0021EE98 movss xmm1, dword ptr [ebp+0x750]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 0021EEA0 movss xmm0, dword ptr [eax+0x140]
    LoadSS(c, 2, R32(c.ebp + 0x754u));  // 0021EEA8 movss xmm2, dword ptr [ebp+0x754]
    LoadSS(c, 3, R32(c.ebp + 0x758u));  // 0021EEB0 movss xmm3, dword ptr [ebp+0x758]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0021EEB8 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 0021EEBC movss xmm1, dword ptr [eax+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0021EEC4 subss xmm1, xmm2
    LoadSS(c, 2, R32(c.eax + 0x148u));  // 0021EEC8 movss xmm2, dword ptr [eax+0x148]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0021EED0 subss xmm2, xmm3
    LoadSS(c, 3, R32(c.ebp + 0x7A4u));  // 0021EED4 movss xmm3, dword ptr [ebp+0x7A4]
    c.xmm[4] = c.xmm[2];  // 0021EEDC movaps xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0021EEDF mulss xmm4, xmm2
    c.xmm[2] = c.xmm[1];  // 0021EEE3 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0021EEE6 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0021EEEA movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0021EEED mulss xmm1, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0021EEF1 addss xmm4, xmm2
    c.xmm[0] = c.xmm[3];  // 0021EEF5 movaps xmm0, xmm3
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0021EEF8 addss xmm4, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0021EEFC mulss xmm0, xmm3
    if (c.xmm[4].f[0] >= c.xmm[0].f[0]) {  // 0021EF03 jb 0x0021EF0C
        c.eax = 0x1u;  // 0021EF05 mov eax, 0x01
        goto loc_0021EF0E;  // 0021EF0A jmp 0x0021EF0E
    }
    c.eax = 0u;  // 0021EF0C xor eax, eax
loc_0021EF0E:
    Push(c, c.eax);  // 0021EF0E push eax
    c.eax = 0x1u;  // 0021EF0F mov eax, 0x01
    c.edi = c.ebp;  // 0021EF14 mov edi, ebp
    CallAt(c, 0x002198A0, 0x0021EF1B);  // 0021EF16 call 0x002198A0
loc_0021EF1B:
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x7DFu)));  // 0021EF1B mov al, byte ptr [ebp+0x7DF]
    c.ecx = 0u;  // 0021EF21 xor ecx, ecx
    SetLow8(c.ecx, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0021EF25 setnz cl
    c.ecx = c.ecx + c.ecx * 1 + 0x2u;  // 0021EF28 lea ecx, [ecx+ecx*1+0x02]
    W32(c.ebp + 0x12Cu, c.ecx);  // 0021EF2C mov [ebp+0x12C], ecx
loc_0021EF32:
    c.esi = c.ebp;  // 0021EF32 mov esi, ebp
    CallAt(c, 0x00205DD0, 0x0021EF39);  // 0021EF34 call 0x00205DD0
loc_0021EF39:
    c.ebx = R32(c.esp + 0x10u);  // 0021EF39 mov ebx, [esp+0x10]
    c.eax = c.ebp;  // 0021EF3D mov eax, ebp
    CallAt(c, 0x0021EA60, 0x0021EF44);  // 0021EF3F call 0x0021EA60
    c.edi = Pop(c);  // 0021EF44 pop edi
    c.ebx = Pop(c);  // 0021EF45 pop ebx
    c.esi = Pop(c);  // 0021EF46 pop esi
    c.eax = 0u;  // 0021EF47 xor eax, eax
    c.ebp = Pop(c);  // 0021EF49 pop ebp
    c.ecx = Pop(c);  // 0021EF4A pop ecx
    return Ret(c);  // 0021EF4B ret
loc_0021EF4C:
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x7DFu)));  // 0021EF4C mov al, byte ptr [ebp+0x7DF]
    ua = (c.eax & 0xFF);
    W32(c.ebp + 0x13E8u, 0x83CF34u);  // 0021EF54 mov dword ptr [ebp+0x13E8], 0x83CF34
    if (ua == 0) {  // 0021EF5E jnz 0x0021EF69
        c.eax = c.ebp;  // 0021EF60 mov eax, ebp
        CallAt(c, 0x002027D0, 0x0021EF67);  // 0021EF62 call 0x002027D0
        goto loc_0021EFD5;  // 0021EF67 jmp 0x0021EFD5
    }
    c.edi = R32(c.ebp + 0x4u);  // 0021EF69 mov edi, [ebp+0x04]
    c.esi = c.edi + 0x48u;  // 0021EF6C lea esi, [edi+0x48]
    c.eax = c.esi;  // 0021EF6F mov eax, esi
    CallAt(c, 0x00014480, 0x0021EF76);  // 0021EF71 call 0x00014480
    if ((c.eax & 0xFF) == 0) goto loc_0021EFCB;  // 0021EF78 jz 0x0021EFCB
    c.eax = c.esi;  // 0021EF7A mov eax, esi
    CallAt(c, 0x002B9F90, 0x0021EF81);  // 0021EF7C call 0x002B9F90
    if ((uint32_t(R8(c.eax + 0x2Du)) & 0x80u) == 0) goto loc_0021EFCB;  // 0021EF85 jz 0x0021EFCB
    c.eax = c.esi;  // 0021EF87 mov eax, esi
    CallAt(c, 0x002B9F90, 0x0021EF8E);  // 0021EF89 call 0x002B9F90
    LoadSS(c, 0, R32(c.eax + 0x50u));  // 0021EF8E movss xmm0, dword ptr [eax+0x50]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 0021EF93 mulss xmm0, [0x0083EBD8]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0021EF9B cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 0021EF9F and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0021EFA4 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 0021EFA8 mulss xmm0, [0x0083EBD4]
    c.eax = c.esi;  // 0021EFB0 mov eax, esi
    W32(c.ebp + 0x138u, c.xmm[0].u[0]);  // 0021EFB2 movss [ebp+0x138], xmm0
    CallAt(c, 0x002B9F90, 0x0021EFBF);  // 0021EFBA call 0x002B9F90
    LoadSS(c, 0, R32(c.eax + 0x50u));  // 0021EFBF movss xmm0, dword ptr [eax+0x50]
    c.eax = c.edi;  // 0021EFC4 mov eax, edi
    CallAt(c, 0x001FC2B0, 0x0021EFCB);  // 0021EFC6 call 0x001FC2B0
loc_0021EFCB:
    c.eax = R32(c.ebp + 0x4u);  // 0021EFCB mov eax, [ebp+0x04]
    CallAt(c, 0x001FA5B0, 0x0021EFD3);  // 0021EFCE call 0x001FA5B0
    c.edi = c.eax;  // 0021EFD3 mov edi, eax
loc_0021EFD5:
    c.eax = R32(c.ebp + 0x1E8u);  // 0021EFD5 mov eax, [ebp+0x1E8]
    if (c.eax != 0) {  // 0021EFDD jz 0x0021EFEC
        if (R32(c.ebp + 0x278u) != 0x1u) goto loc_0021EF39;  // 0021EFE6 jnz 0x0021EF39
    }
    c.esi = 0x987BB8u;  // 0021EFEC mov esi, 0x987BB8
    c.eax = c.ebp;  // 0021EFF1 mov eax, ebp
    CallAt(c, 0x00203DE0, 0x0021EFF8);  // 0021EFF3 call 0x00203DE0
    if (c.edi == 0) goto loc_0021EF1B;  // 0021EFFA jz 0x0021EF1B
    W32(c.ebp + 0x12Cu, 0x5u);  // 0021F000 mov dword ptr [ebp+0x12C], 0x05
    goto loc_0021EF32;  // 0021F00A jmp 0x0021EF32
}

// Vehicle_UpdateMotionFlags (002341F0): (eax the vehicle) 0x231710 called, the +0x504 speed flags set from +0x424 and
// +0x42C, and the +0x4C4/+0x4C8 rates scaled
void Vehicle_UpdateMotionFlags(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.esi);  // 002341F0 push esi
    c.esi = c.eax;  // 002341F1 mov esi, eax
    c.ecx = c.esi;  // 002341F3 mov ecx, esi
    CallAt(c, 0x00231710, 0x002341FA);  // 002341F5 call 0x00231710
    LoadSS(c, 0, R32(c.esi + 0x424u));  // 002341FA movss xmm0, dword ptr [esi+0x424]
    c.xmm[1] = X86Xmm{};  // 00234202 xorps xmm1, xmm1
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    c.eax = R32(c.esi + 0x504u);  // 00234208 mov eax, [esi+0x504]
    if (fa > fb) {  // 0023420E jbe 0x00234215
        c.eax = c.eax | 0x4u;  // 00234210 or eax, 0x04
        goto loc_00234218;  // 00234213 jmp 0x00234218
    }
    c.eax = c.eax & 0xFFFFFFFBu;  // 00234215 and eax, 0xFFFFFFFB
loc_00234218:
    LoadSS(c, 0, R32(c.esi + 0x42Cu));  // 00234218 movss xmm0, dword ptr [esi+0x42C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esi + 0x504u, c.eax);  // 00234223 mov [esi+0x504], eax
    if (fa > fb) {  // 00234229 jbe 0x00234230
        c.eax = c.eax | 0x1u;  // 0023422B or eax, 0x01
        goto loc_00234233;  // 0023422E jmp 0x00234233
    }
    c.eax = c.eax & 0xFFFFFFFEu;  // 00234230 and eax, 0xFFFFFFFE
loc_00234233:
    x87_push(c, double(F(c.esi + 0x438u)));  // 00234233 fld [esi+0x438]
    LoadSS(c, 2, R32(0x83EBA8u));  // 00234239 movss xmm2, dword ptr [0x0083EBA8]
    W32(c.esi + 0x504u, c.eax);  // 00234241 mov [esi+0x504], eax
    c.eax = R32(c.esi + 0x420u);  // 00234247 mov eax, [esi+0x420]
    { uint32_t ea = (uint32_t)(c.eax); double s = (double)kernel::G<float>(ea); double d = ST_a3_r19(c, 0); ST_a3_r19(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023424D fmul [eax]
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0023424F movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x43Cu));  // 00234254 mulss xmm0, [esi+0x43C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x830670u));  // 0023425C mulss xmm0, [0x00830670]
    { ST_a3_r19(c, 0) = std::fabs(ST_a3_r19(c, 0)); }  // 00234264 fabs
    W32(c.esi + 0x4C8u, c.xmm[0].u[0]);  // 00234266 movss [esi+0x4C8], xmm0
    FstpF_a3_r19(c, c.esi + 0x4C4u);  // 0023426E fstp [esi+0x4C4]
    c.edx = R32(c.eax + 0x68u);  // 00234274 mov edx, [eax+0x68]
    c.ecx = 0x2u;  // 00234277 mov ecx, 0x02
    if (c.edx == c.ecx) {  // 0023427E jnz 0x00234299
        LoadSS(c, 3, R32(c.esi + 0x42Cu));  // 00234280 movss xmm3, dword ptr [esi+0x42C]
        if (c.xmm[3].f[0] > c.xmm[1].f[0]) {  // 0023428B jbe 0x00234291
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0023428D mulss xmm0, xmm2
        }
        W32(c.esi + 0x4C8u, c.xmm[0].u[0]);  // 00234291 movss [esi+0x4C8], xmm0
    }
    LoadSS(c, 0, R32(c.esi + 0x42Cu));  // 00234299 movss xmm0, dword ptr [esi+0x42C]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_002342BE;  // 002342A4 jnbe 0x002342BE
    LoadSS(c, 0, R32(c.esi + 0x424u));  // 002342A6 movss xmm0, dword ptr [esi+0x424]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_002342BE;  // 002342B1 jnbe 0x002342BE
    c.edx = R32(c.esi + 0x504u);  // 002342B3 mov edx, [esi+0x504]
    c.edx = c.edx | 0x10u;  // 002342B9 or edx, 0x10
    goto loc_002342C7;  // 002342BC jmp 0x002342C7
loc_002342BE:
    c.edx = R32(c.esi + 0x504u);  // 002342BE mov edx, [esi+0x504]
    c.edx = c.edx & 0xFFFFFFEFu;  // 002342C4 and edx, 0xFFFFFFEF
loc_002342C7:
    W32(c.esi + 0x504u, c.edx);  // 002342C7 mov [esi+0x504], edx
    LoadSS(c, 0, R32(c.eax + 0x4Cu));  // 002342CD movss xmm0, dword ptr [eax+0x4C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002342D2 mulss xmm0, xmm2
    W32(c.esi + 0x4D4u, c.xmm[0].u[0]);  // 002342D6 movss [esi+0x4D4], xmm0
    LoadSS(c, 0, R32(c.esi + 0x428u));  // 002342DE movss xmm0, dword ptr [esi+0x428]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    c.eax = c.edx;  // 002342E9 mov eax, edx
    if (fa > fb) {  // 002342EB jbe 0x002342F1
        c.eax = c.eax | c.ecx;  // 002342ED or eax, ecx
        goto loc_002342F4;  // 002342EF jmp 0x002342F4
    }
    c.eax = c.eax & 0xFFFFFFFDu;  // 002342F1 and eax, 0xFFFFFFFD
loc_002342F4:
    fa = c.xmm[1].f[0]; fb = F(c.esi + 0x424u);
    W32(c.esi + 0x504u, c.eax);  // 002342FB mov [esi+0x504], eax
    if (fa > fb) {  // 00234301 jbe 0x00234308
        c.eax = c.eax | 0x8u;  // 00234303 or eax, 0x08
        goto loc_0023430B;  // 00234306 jmp 0x0023430B
    }
    c.eax = c.eax & 0xFFFFFFF7u;  // 00234308 and eax, 0xFFFFFFF7
loc_0023430B:
    W32(c.esi + 0x504u, c.eax);  // 0023430B mov [esi+0x504], eax
    CallAt(c, 0x002255D0, 0x00234316);  // 00234311 call 0x002255D0
    if ((uint32_t(R8(c.esi + 0x450u)) & 0x1u) == 0) {  // 0023431D jnz 0x00234326
        c.eax = c.esi;  // 0023431F mov eax, esi
        CallAt(c, 0x002256B0, 0x00234326);  // 00234321 call 0x002256B0
    }
    c.esi = Pop(c);  // 00234326 pop esi
    return Ret(c, 0x4);  // 00234327 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00216390) { decomp::Actor_BuildAimTrace(ctx); }
DECOMP_FUNC(00216770) { decomp::Actor_BuildAimTrace2(ctx); }
DECOMP_FUNC(0021EE00) { decomp::Actor_ThinkCombatState(ctx); }
DECOMP_FUNC(002341F0) { decomp::Vehicle_UpdateMotionFlags(ctx); }
