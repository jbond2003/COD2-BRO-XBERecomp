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

// Actor_ResetPath (001FFDE0)
// the actor's path (+0x3c0, 0xf7 words) cleared, its lookahead (+0x3b4) back to the default, +0x38c of the path and
// +0x7c4 of the actor 0
void Actor_ResetPath(X86Context& c) {
    LoadSS(c, 0, R32(0x83EBC8u));  // 001FFDE0 movss xmm0, dword ptr [0x0083EBC8]
    c.edx = c.esi + 0x3C0u;  // 001FFDE8 lea edx, [esi+0x3C0]
    Push(c, c.edi);  // 001FFDEE push edi
    c.eax = 0u;  // 001FFDEF xor eax, eax
    c.ecx = 0xF7u;  // 001FFDF1 mov ecx, 0xF7
    c.edi = c.edx;  // 001FFDF6 mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 001FFDF8 rep stosd
    W32(c.edx + 0x3B4u, c.xmm[0].u[0]);  // 001FFDFA movss [edx+0x3B4], xmm0
    W32(c.edx + 0x38Cu, c.eax);  // 001FFE02 mov [edx+0x38C], eax
    W32(c.esi + 0x7C4u, c.eax);  // 001FFE08 mov [esi+0x7C4], eax
    c.edi = Pop(c);  // 001FFE0E pop edi
    return Ret(c);  // 001FFE0F ret
}

// Actor_FindSlotIndex (00200300)
// the index of the entity's slot (by the entity's +0x224) in the 16 slots of 0x1c bytes at 0x9881c8, 0 when none;
// the slot (or the end) in end
void Actor_FindSlotIndex(X86Context& c) {
    c.edx = R32(c.ecx + 0x224u);  // 00200300 mov edx, [ecx+0x224]
    c.eax = 0u;  // 00200306 xor eax, eax
    c.ecx = 0x9881C8u;  // 00200308 mov ecx, 0x9881C8
    // 0020030D lea ecx, [ecx] (filler)
loc_00200310:
    if (R32(c.ecx) != c.edx) {  // 00200312 jz 0x00200322
        c.ecx = c.ecx + 0x1Cu;  // 00200314 add ecx, 0x1C
        c.eax = c.eax + 1u;  // 00200317 inc eax
        if (int32_t(c.ecx) < int32_t(0x988388u)) goto loc_00200310;  // 0020031E jl 0x00200310
        c.eax = 0u;  // 00200320 xor eax, eax
    }
    return Ret(c);  // 00200322 ret
}

// Actor_FindSlotIndex_00200330 (00200330)
// the index of the entity's slot (by the entity's +0x224) in the 16 slots of 0x1c bytes at 0x9881c8, 0 when none;
// the slot (or the end) in end
void Actor_FindSlotIndex_00200330(X86Context& c) {
    c.edx = R32(c.eax + 0x224u);  // 00200330 mov edx, [eax+0x224]
    c.ecx = 0u;  // 00200336 xor ecx, ecx
    c.eax = 0x9881C8u;  // 00200338 mov eax, 0x9881C8
    // 0020033D lea ecx, [ecx] (filler)
loc_00200340:
    if (R32(c.eax) != c.edx) {  // 00200342 jz 0x00200351
        c.eax = c.eax + 0x1Cu;  // 00200344 add eax, 0x1C
        c.ecx = c.ecx + 1u;  // 00200347 inc ecx
        if (int32_t(c.eax) < int32_t(0x988388u)) goto loc_00200340;  // 0020034D jl 0x00200340
        c.ecx = 0u;  // 0020034F xor ecx, ecx
    }
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 00200351 imul ecx, ecx, 0x1C
    W32(c.ecx + 0x9881C8u, 0x0u);  // 00200354 mov dword ptr [ecx+0x9881C8], 0x00
    return Ret(c);  // 0020035E ret
}

// Path_CrossesBadPlace (00200E20)
// the path crosses the bad place: some link between two of its points (from the end) is in it
void Path_CrossesBadPlace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00200E20 push ebx
    Push(c, c.ebp);  // 00200E21 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00200E22 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00200E26 push esi
    Push(c, c.edi);  // 00200E27 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x380u)))));  // 00200E28 movsx edi, word ptr [eax+0x380]
    ua = c.edi; ub = 0x2u;
    c.edi = c.edi - 0x2u;  // 00200E2F sub edi, 0x02
    if (int32_t(ua - ub) < 0) goto loc_00200E7A;  // 00200E32 js 0x00200E7A
    c.ebx = R32(0x95F4F4u);  // 00200E34 mov ebx, [0x0095F4F4]
    c.ecx = c.edi;  // 00200E3A mov ecx, edi
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 00200E3C imul ecx, ecx, 0x1C
    c.esi = c.ecx + c.eax * 1 + 0x34u;  // 00200E3F lea esi, [ecx+eax*1+0x34]
loc_00200E43:
    SetLow16(c.eax, uint32_t(R16(c.esi - 0x1Cu)));  // 00200E43 mov ax, word ptr [esi-0x1C]
    ua = (c.eax & 0xFFFF);
    c.ecx = c.esi - 0x1Cu;  // 00200E4A lea ecx, [esi-0x1C]
    if (ua == 0) goto loc_00200E72;  // 00200E4D jz 0x00200E72
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_00200E72;  // 00200E53 jz 0x00200E72
    SetLow16(c.eax, uint32_t(R16(c.esi)));  // 00200E55 mov ax, word ptr [esi]
    if ((c.eax & 0xFFFF) == 0) goto loc_00200E72;  // 00200E5B jz 0x00200E72
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_00200E72;  // 00200E61 jz 0x00200E72
    Push(c, c.ebp);  // 00200E63 push ebp
    Push(c, c.ecx);  // 00200E64 push ecx
    c.eax = c.esi;  // 00200E65 mov eax, esi
    c.edx = c.ebx;  // 00200E67 mov edx, ebx
    CallAt(c, 0x002B96C0, 0x00200E6E);  // 00200E69 call 0x002B96C0
    if ((c.eax & 0xFF) != 0) goto loc_00200E83;  // 00200E70 jnz 0x00200E83
loc_00200E72:
    c.edi = c.edi - 1u;  // 00200E72 dec edi
    c.esi = c.esi - 0x1Cu;  // 00200E73 sub esi, 0x1C
    if (int32_t(c.edi) >= 0) goto loc_00200E43;  // 00200E78 jnl 0x00200E43
loc_00200E7A:
    c.edi = Pop(c);  // 00200E7A pop edi
    c.esi = Pop(c);  // 00200E7B pop esi
    c.ebp = Pop(c);  // 00200E7C pop ebp
    c.eax = 0u;  // 00200E7D xor eax, eax
    c.ebx = Pop(c);  // 00200E7F pop ebx
    return Ret(c, 0x4);  // 00200E80 ret 0x04
loc_00200E83:
    c.edi = Pop(c);  // 00200E83 pop edi
    c.esi = Pop(c);  // 00200E84 pop esi
    c.ebp = Pop(c);  // 00200E85 pop ebp
    c.eax = 0x1u;  // 00200E86 mov eax, 0x01
    c.ebx = Pop(c);  // 00200E8B pop ebx
    return Ret(c, 0x4);  // 00200E8C ret 0x04
}

// Path_TrimAtGoal (00200E90)
// trims the path's end at the goal (a point, radius r in the xy plane, half height h along z; the height's stack
// slot is the game's scratch): 0 when the path's end (+0x3cc) is outside the goal; otherwise the last segment from
// the end back that leaves the goal is found, the fraction t where it enters the goal (the circle crossing, or the
// height crossing when that is later), and the points before it dropped (0x1fed20). A segment entered at its very
// end (t at least 0.995) or at the corner before the lookahead (+0x386) is dropped whole; otherwise point 0 moves to
// t along the segment, its length (+0x14) and the start (+0x390) follow, the lookahead distance (+0x3b8) shrinks by
// what was cut, and a two-point path whose start reaches the end in 2D becomes the end alone; 1 when kept
void Path_TrimAtGoal(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0xCu;  // 00200E90 sub esp, 0x0C
    Push(c, c.ebx);  // 00200E93 push ebx
    Push(c, c.esi);  // 00200E94 push esi
    c.esi = c.eax;  // 00200E95 mov esi, eax
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x380u)));  // 00200E97 mov ax, word ptr [esi+0x380]
    c.ebx = 0u;  // 00200E9E xor ebx, ebx
    ua = (c.eax & 0xFFFF); ub = (c.ebx & 0xFFFF);
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[4].f[0]);  // 00200EA3 mulss xmm4, xmm4
    if (ua == ub) {  // 00200EA7 jnz 0x00200EB6
        c.esi = Pop(c);  // 00200EA9 pop esi
        c.eax = 0x1u;  // 00200EAA mov eax, 0x01
        c.ebx = Pop(c);  // 00200EAF pop ebx
        c.esp = c.esp + 0xCu;  // 00200EB0 add esp, 0x0C
        return Ret(c, 0x4);  // 00200EB3 ret 0x04
    }
    LoadSS(c, 1, R32(c.edx + 0x4u));  // 00200EB6 movss xmm1, dword ptr [edx+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x3D0u);  // 00200EBB subss xmm1, [esi+0x3D0]
    LoadSS(c, 0, R32(c.edx));  // 00200EC3 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x3CCu);  // 00200EC7 subss xmm0, [esi+0x3CC]
    LoadSS(c, 2, R32(c.edx + 0x8u));  // 00200ECF movss xmm2, dword ptr [edx+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x3D4u);  // 00200ED4 subss xmm2, [esi+0x3D4]
    Push(c, c.ebp);  // 00200EDC push ebp
    c.xmm[3] = c.xmm[1];  // 00200EDD movaps xmm3, xmm1
    c.ebp = c.esi + 0x3CCu;  // 00200EE0 lea ebp, [esi+0x3CC]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00200EE6 mulss xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00200EEA movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00200EED mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00200EF1 addss xmm3, xmm1
    if (c.xmm[3].f[0] > c.xmm[4].f[0]) goto loc_00201271;  // 00200EF8 jnbe 0x00201271
    LoadSS(c, 7, R32(c.esp + 0x1Cu));  // 00200EFE movss xmm7, dword ptr [esp+0x1C]
    c.xmm[6] = c.xmm[7];  // 00200F04 movaps xmm6, xmm7
    c.xmm[0] = c.xmm[2];  // 00200F07 movaps xmm0, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00200F0A mulss xmm6, xmm7
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00200F0E mulss xmm0, xmm2
    if (c.xmm[0].f[0] > c.xmm[6].f[0]) goto loc_00201271;  // 00200F15 jnbe 0x00201271
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00200F1B movsx eax, ax
    ua = c.eax; ub = 0x2u;
    c.eax = c.eax - 0x2u;  // 00200F1E sub eax, 0x02
    if (int32_t(ua - ub) < 0) goto loc_00201263;  // 00200F21 js 0x00201263
    c.ecx = c.eax;  // 00200F27 mov ecx, eax
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 00200F29 imul ecx, ecx, 0x1C
    c.ecx = c.ecx + c.esi * 1 + 0x8u;  // 00200F2C lea ecx, [ecx+esi*1+0x08]
    goto loc_00200F40;  // 00200F30 jmp 0x00200F40
loc_00200F32:
    LoadSS(c, 7, R32(c.esp + 0x1Cu));  // 00200F32 movss xmm7, dword ptr [esp+0x1C]
    goto loc_00200F40;  // 00200F38 jmp 0x00200F40
loc_00200F40:
    LoadSS(c, 2, R32(c.edx));  // 00200F40 movss xmm2, dword ptr [edx]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx - 0x8u);  // 00200F44 subss xmm2, [ecx-0x08]
    LoadSS(c, 3, R32(c.edx + 0x4u));  // 00200F49 movss xmm3, dword ptr [edx+0x04]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx - 0x4u);  // 00200F4E subss xmm3, [ecx-0x04]
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 00200F53 movss xmm1, dword ptr [edx+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);  // 00200F58 subss xmm1, [ecx]
    c.xmm[0] = c.xmm[3];  // 00200F5C movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00200F5F mulss xmm0, xmm3
    c.xmm[5] = c.xmm[2];  // 00200F63 movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 00200F66 mulss xmm5, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 00200F6A addss xmm0, xmm5
    c.xmm[5] = X86Xmm{};  // 00200F6E xorps xmm5, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00200F71 subss xmm0, xmm4
    if (c.xmm[5].f[0] >= c.xmm[0].f[0]) {  // 00200F78 jb 0x00200FA2
        c.xmm[7] = c.xmm[1];  // 00200F7A movaps xmm7, xmm1
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 00200F7D mulss xmm7, xmm1
        if (c.xmm[6].f[0] >= c.xmm[7].f[0]) {  // 00200F84 jb 0x00200F9C
            c.eax = c.eax - 1u;  // 00200F86 dec eax
            c.ecx = c.ecx - 0x1Cu;  // 00200F87 sub ecx, 0x1C
            if (int32_t(c.eax) >= int32_t(c.ebx)) goto loc_00200F32;  // 00200F8C jnl 0x00200F32
            c.ebp = Pop(c);  // 00200F8E pop ebp
            c.esi = Pop(c);  // 00200F8F pop esi
            c.eax = 0x1u;  // 00200F90 mov eax, 0x01
            c.ebx = Pop(c);  // 00200F95 pop ebx
            c.esp = c.esp + 0xCu;  // 00200F96 add esp, 0x0C
            return Ret(c, 0x4);  // 00200F99 ret 0x04
        }
        LoadSS(c, 7, R32(c.esp + 0x1Cu));  // 00200F9C movss xmm7, dword ptr [esp+0x1C]
    }
    if (!(c.xmm[0].f[0] > c.xmm[5].f[0])) goto loc_0020103A;  // 00200FA5 jbe 0x0020103A
    LoadSS(c, 6, R32(0x83EEF4u));  // 00200FAB movss xmm6, dword ptr [0x0083EEF4]
    c.edx = c.eax;  // 00200FB3 mov edx, eax
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x1Cu));  // 00200FB5 imul edx, edx, 0x1C
    LoadSS(c, 4, R32(c.edx + c.esi * 1 + 0x10u));  // 00200FB8 movss xmm4, dword ptr [edx+esi*1+0x10]
    c.ecx = c.edx + c.esi * 1;  // 00200FBE lea ecx, [edx+esi*1]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00200FC1 mulss xmm4, xmm3
    LoadSS(c, 3, R32(c.ecx + 0xCu));  // 00200FC5 movss xmm3, dword ptr [ecx+0x0C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00200FCA mulss xmm3, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00200FCE addss xmm4, xmm3
    c.xmm[2] = c.xmm[4];  // 00200FD2 movaps xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00200FD5 mulss xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00200FD9 subss xmm2, xmm0
    fa = c.xmm[5].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 00200FE0 movss [esp+0x1C], xmm2
    if (!(fa > fb)) goto loc_00200FF3;  // 00200FE6 jbe 0x00200FF3
    if (!(c.xmm[2].f[0] > c.xmm[6].f[0])) goto loc_00200FF3;  // 00200FEB jbe 0x00200FF3
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 00200FED movss [esp+0x1C], xmm5
loc_00200FF3:
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00200FF3 fld [esp+0x1C]
    LoadSS(c, 2, R32(0x83EB20u));  // 00200FF7 movss xmm2, dword ptr [0x0083EB20]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00200FFF fsqrt
    c.xmm[2].f[0] = c.xmm[2].f[0] / F(c.ecx + 0x14u);  // 00201001 divss xmm2, [ecx+0x14]
    c.xmm[0] = c.xmm[5];  // 00201006 movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00201009 subss xmm0, xmm4
    FstpF(c, c.esp + 0x1Cu);  // 0020100D fstp [esp+0x1C]
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 00201011 movss xmm3, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00201017 subss xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0020101B mulss xmm0, xmm2
    fa = c.xmm[6].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00201022 movss [esp+0x1C], xmm0
    if (!(fa > fb)) goto loc_00201046;  // 00201028 jbe 0x00201046
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 0020102A subss xmm3, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0020102E mulss xmm3, xmm2
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 00201032 movss [esp+0x1C], xmm3
    goto loc_00201040;  // 00201038 jmp 0x00201040
loc_0020103A:
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0020103A movss [esp+0x1C], xmm5
loc_00201040:
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00201040 movss xmm0, dword ptr [esp+0x1C]
loc_00201046:
    if (c.xmm[1].f[0] > c.xmm[7].f[0]) {  // 00201049 jbe 0x00201058
        c.ecx = c.eax;  // 0020104B mov ecx, eax
        c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 0020104D imul ecx, ecx, 0x1C
        c.ecx = c.ecx + c.esi;  // 00201050 add ecx, esi
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 00201052 subss xmm1, xmm7
        goto loc_00201070;  // 00201056 jmp 0x00201070
    }
    c.xmm[2] = c.xmm[5];  // 00201058 movaps xmm2, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[7].f[0];  // 0020105B subss xmm2, xmm7
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_0020108C;  // 00201062 jbe 0x0020108C
    c.edx = c.eax;  // 00201064 mov edx, eax
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x1Cu));  // 00201066 imul edx, edx, 0x1C
    c.ecx = c.edx + c.esi * 1;  // 00201069 lea ecx, [edx+esi*1]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 0020106C addss xmm1, xmm7
loc_00201070:
    LoadSS(c, 2, R32(c.ecx + 0x24u));  // 00201070 movss xmm2, dword ptr [ecx+0x24]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x8u);  // 00201075 subss xmm2, [ecx+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 0020107A divss xmm1, xmm2
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0020108C;  // 00201081 jbe 0x0020108C
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00201083 movss [esp+0x1C], xmm1
    c.xmm[0] = c.xmm[1];  // 00201089 movaps xmm0, xmm1
loc_0020108C:
    LoadSS(c, 1, R32(0x83EB88u));  // 0020108C movss xmm1, dword ptr [0x0083EB88]
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_0020125E;  // 00201097 jnb 0x0020125E
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x388u)))));  // 0020109D movsx ecx, word ptr [esi+0x388]
    if (c.ecx != c.eax) goto loc_002010D8;  // 002010A6 jnz 0x002010D8
    LoadSS(c, 1, R32(c.esi + 0x3B8u));  // 002010A8 movss xmm1, dword ptr [esi+0x3B8]
    c.edx = c.eax;  // 002010B0 mov edx, eax
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x1Cu));  // 002010B2 imul edx, edx, 0x1C
    LoadSS(c, 2, R32(c.edx + c.esi * 1 + 0x14u));  // 002010B5 movss xmm2, dword ptr [edx+esi*1+0x14]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002010BB mulss xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002010BF subss xmm1, xmm2
    fa = c.xmm[5].f[0]; fb = c.xmm[1].f[0];
    W32(c.esi + 0x3B8u, c.xmm[1].u[0]);  // 002010C6 movss [esi+0x3B8], xmm1
    if (!(fa > fb)) goto loc_002010D8;  // 002010CE jbe 0x002010D8
    W32(c.esi + 0x3B8u, c.xmm[5].u[0]);  // 002010D0 movss [esi+0x3B8], xmm5
loc_002010D8:
    if (c.xmm[0].f[0] >= F(0x83EEF0u)) goto loc_0020125D;  // 002010DF jnb 0x0020125D
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x386u)))));  // 002010E5 movsx ecx, word ptr [esi+0x386]
    c.ecx = c.ecx - 1u;  // 002010EC dec ecx
    if (c.ecx == c.eax) goto loc_0020125D;  // 002010EF jz 0x0020125D
    Push(c, c.edi);  // 002010F5 push edi
    CallAt(c, 0x001FED20, 0x002010FB);  // 002010F6 call 0x001FED20
    SetLow16(c.edi, uint32_t(R16(c.esi + 0x380u)));  // 002010FB mov di, word ptr [esi+0x380]
    ua = (c.edi & 0xFFFF); ub = 0x1u;
    W16(c.esi + 0x18u, uint16_t((c.ebx & 0xFFFF)));  // 00201106 mov word ptr [esi+0x18], bx
    if (int16_t(ua) <= int16_t(ub)) goto loc_0020124E;  // 0020110A jle 0x0020124E
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00201110 movss xmm0, dword ptr [esp+0x20]
    LoadSS(c, 2, R32(c.esi + 0x1Cu));  // 00201116 movss xmm2, dword ptr [esi+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi);  // 0020111B subss xmm2, [esi]
    LoadSS(c, 3, R32(c.esi + 0x20u));  // 0020111F movss xmm3, dword ptr [esi+0x20]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esi + 0x4u);  // 00201124 subss xmm3, [esi+0x04]
    LoadSS(c, 4, R32(c.esi + 0x24u));  // 00201129 movss xmm4, dword ptr [esi+0x24]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esi + 0x8u);  // 0020112E subss xmm4, [esi+0x08]
    c.eax = c.esi + 0x1Cu;  // 00201133 lea eax, [esi+0x1C]
    c.xmm[1] = c.xmm[0];  // 00201136 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00201139 mulss xmm1, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi));  // 0020113D addss xmm1, [esi]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00201141 movss [esp+0x10], xmm1
    W32(c.esi, c.xmm[1].u[0]);  // 00201147 movss [esi], xmm1
    c.xmm[1] = c.xmm[0];  // 0020114B movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0020114E mulss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x4u));  // 00201152 addss xmm1, [esi+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00201157 mulss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 0020115B addss xmm0, [esi+0x08]
    c.ecx = c.esi;  // 00201160 mov ecx, esi
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00201162 movss [esp+0x14], xmm1
    W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 00201168 movss [esi+0x04], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0020116D movss [esp+0x20], xmm0
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00201173 movss [esi+0x08], xmm0
    CallAt(c, 0x00297800, 0x0020117D);  // 00201178 call 0x00297800
    x87_push(c, double(F(c.esi + 0x14u)));  // 0020117D fld [esi+0x14]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00201180 movss xmm0, dword ptr [esp+0x10]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s)); }  // 00201186 fsub st0, st1
    c.ecx = R32(c.esi + 0x3BCu);  // 00201188 mov ecx, [esi+0x3BC]
    W32(c.esi + 0x390u, c.xmm[0].u[0]);  // 0020118E movss [esi+0x390], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00201196 movss xmm0, dword ptr [esp+0x14]
    FstpF(c, c.esp + 0x18u);  // 0020119C fstp [esp+0x18]
    c.ecx = c.ecx & 0xFFFFFFFBu;  // 002011A0 and ecx, 0xFFFFFFFB
    ua = uint32_t(R16(c.esi + 0x388u)); ub = (c.ebx & 0xFFFF);
    FstpF(c, c.esi + 0x14u);  // 002011AA fstp [esi+0x14]
    W32(c.esi + 0x394u, c.xmm[0].u[0]);  // 002011AD movss [esi+0x394], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002011B5 movss xmm0, dword ptr [esp+0x20]
    W32(c.esi + 0x398u, c.xmm[0].u[0]);  // 002011BB movss [esi+0x398], xmm0
    W32(c.esi + 0x3BCu, c.ecx);  // 002011C3 mov [esi+0x3BC], ecx
    W32(c.esi + 0x3D8u, c.ebx);  // 002011C9 mov [esi+0x3D8], ebx
    if (ua != ub) goto loc_002011F7;  // 002011CF jnz 0x002011F7
    LoadSS(c, 0, R32(c.esi + 0x3B8u));  // 002011D1 movss xmm0, dword ptr [esi+0x3B8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 002011D9 subss xmm0, [esp+0x18]
    c.xmm[1] = X86Xmm{};  // 002011DF xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x3B8u, c.xmm[0].u[0]);  // 002011E5 movss [esi+0x3B8], xmm0
    if (!(fa > fb)) goto loc_002011F7;  // 002011ED jbe 0x002011F7
    W32(c.esi + 0x3B8u, c.xmm[1].u[0]);  // 002011EF movss [esi+0x3B8], xmm1
loc_002011F7:
    if ((c.edi & 0xFFFF) != 0x2u) goto loc_0020124E;  // 002011FB jnz 0x0020124E
    c.eax = c.ebp;  // 002011FD mov eax, ebp
    c.ecx = c.esi;  // 002011FF mov ecx, esi
    CallAt(c, 0x00297800, 0x00201206);  // 00201201 call 0x00297800
    { uint32_t ea = (uint32_t)(c.esi + 0x3C8u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 00201206 fst [esi+0x3C8]
    x87_push(c, double(F(0x83EAFCu)));  // 0020120C fld [0x0083EAFC]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00201212 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00201214 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00201216 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00201218 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020124E;  // 0020121C jp 0x0020124E
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0020121E movss xmm0, dword ptr [esp+0x20]
    W32(c.esi + 0x3D4u, c.xmm[0].u[0]);  // 00201224 movss [esi+0x3D4], xmm0
    c.xmm[0] = X86Xmm{};  // 0020122C xorps xmm0, xmm0
    W16(c.esi + 0x380u, uint16_t(0x1u));  // 0020122F mov word ptr [esi+0x380], 0x01
    W16(c.esi + 0x384u, uint16_t((c.ebx & 0xFFFF)));  // 00201238 mov word ptr [esi+0x384], bx
    W16(c.esi + 0x388u, uint16_t((c.ebx & 0xFFFF)));  // 0020123F mov word ptr [esi+0x388], bx
    W32(c.esi + 0x3B8u, c.xmm[0].u[0]);  // 00201246 movss [esi+0x3B8], xmm0
loc_0020124E:
    c.edi = Pop(c);  // 0020124E pop edi
    c.ebp = Pop(c);  // 0020124F pop ebp
    c.esi = Pop(c);  // 00201250 pop esi
    c.eax = 0x1u;  // 00201251 mov eax, 0x01
    c.ebx = Pop(c);  // 00201256 pop ebx
    c.esp = c.esp + 0xCu;  // 00201257 add esp, 0x0C
    return Ret(c, 0x4);  // 0020125A ret 0x04
loc_0020125D:
    c.eax = c.eax + 1u;  // 0020125D inc eax
loc_0020125E:
    CallAt(c, 0x001FED20, 0x00201263);  // 0020125E call 0x001FED20
loc_00201263:
    c.ebp = Pop(c);  // 00201263 pop ebp
    c.esi = Pop(c);  // 00201264 pop esi
    c.eax = 0x1u;  // 00201265 mov eax, 0x01
    c.ebx = Pop(c);  // 0020126A pop ebx
    c.esp = c.esp + 0xCu;  // 0020126B add esp, 0x0C
    return Ret(c, 0x4);  // 0020126E ret 0x04
loc_00201271:
    c.ebp = Pop(c);  // 00201271 pop ebp
    c.esi = Pop(c);  // 00201272 pop esi
    c.eax = 0u;  // 00201273 xor eax, eax
    c.ebx = Pop(c);  // 00201275 pop ebx
    c.esp = c.esp + 0xCu;  // 00201276 add esp, 0x0C
    return Ret(c, 0x4);  // 00201279 ret 0x04
}

// Actor_Exposed_StartReacquire (00201380)
// the exposed state's reacquire: in mode 1 with the enemy's record (+0x86c) still in the future the actor goes to
// cover (set transition 1); then substate 0xca with its times; eax as the game leaves it
void Actor_Exposed_StartReacquire(X86Context& c) {
    Push(c, c.edi);  // 00201380 push edi
    c.edi = 0x1u;  // 00201381 mov edi, 0x01
    if (c.eax != c.edi) goto loc_002013EB;  // 00201388 jnz 0x002013EB
    c.eax = R32(c.esi + 0x4u);  // 0020138A mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x3Cu);  // 0020138D mov ecx, [eax+0x3C]
    c.ecx = c.ecx - R32(0x985378u);  // 00201390 sub ecx, [0x00985378]
    c.eax = 0x2AAAAAABu;  // 00201396 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0020139B imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0020139D sar edx, 0x04
    c.eax = c.edx;  // 002013A0 mov eax, edx
    c.eax = c.eax >> 31u;  // 002013A2 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002013A5 add eax, edx
    c.ecx = c.eax + c.eax * 4;  // 002013A7 lea ecx, [eax+eax*4]
    c.eax = R32(0x98540Cu);  // 002013AA mov eax, [0x0098540C]
    c.ecx = c.ecx << 4u;  // 002013AF shl ecx, 0x04
    c.edx = R32(c.ecx + c.esi * 1 + 0x86Cu);  // 002013B2 mov edx, [ecx+esi*1+0x86C]
    if (int32_t(c.edx) <= int32_t(c.eax)) goto loc_002013EB;  // 002013BB jle 0x002013EB
    c.eax = R32(c.esi + 0xA0u);  // 002013BD mov eax, [esi+0xA0]
    W32(c.esi + c.eax * 8 + 0x38u, c.edi);  // 002013C3 mov [esi+eax*8+0x38], edi
    c.ecx = R32(c.esi + 0xA0u);  // 002013C7 mov ecx, [esi+0xA0]
    W32(c.esi + c.ecx * 8 + 0x3Cu, c.edi);  // 002013CD mov [esi+ecx*8+0x3C], edi
    W32(c.esi + 0xA0u, R32(c.esi + 0xA0u) + 1u);  // 002013D1 inc [esi+0xA0]
    c.eax = c.esi;  // 002013D7 mov eax, esi
    CallAt(c, 0x001FD860, 0x002013DE);  // 002013D9 call 0x001FD860
    c.edx = R32(c.esi + 0xBCu);  // 002013DE mov edx, [esi+0xBC]
    W32(c.esi + c.edx * 4 + 0xA4u, c.edi);  // 002013E4 mov [esi+edx*4+0xA4], edi
loc_002013EB:
    W32(c.esi + 0x28u, 0xCAu);  // 002013EB mov dword ptr [esi+0x28], 0xCA
    c.eax = R32(0x98540Cu);  // 002013F2 mov eax, [0x0098540C]
    c.eax = c.eax + 1u;  // 002013F7 inc eax
    W32(c.esi + 0x2Cu, c.eax);  // 002013F8 mov [esi+0x2C], eax
    c.ecx = R32(0x98540Cu);  // 002013FB mov ecx, [0x0098540C]
    c.ecx = c.ecx + 0x1F5u;  // 00201401 add ecx, 0x1F5
    W32(c.esi + 0x34u, c.ecx);  // 00201407 mov [esi+0x34], ecx
    c.edi = Pop(c);  // 0020140A pop edi
    return Ret(c);  // 0020140B ret
}

// Actor_Cover_NodeClaimRevoked (00201430)
// the cover state's NodeClaimRevoked: the claimed node released; a cover actor (top state 1) is set to cover again; 1
void Actor_Cover_NodeClaimRevoked(X86Context& c) {
    Push(c, c.ecx);  // 00201430 push ecx
    Push(c, c.esi);  // 00201431 push esi
    Push(c, c.edi);  // 00201432 push edi
    c.esi = c.ecx;  // 00201433 mov esi, ecx
    c.ecx = R32(c.esi + 0x4u);  // 00201435 mov ecx, [esi+0x04]
    W16(c.esp + 0x8u, uint16_t(0x0u));  // 00201438 mov word ptr [esp+0x08], 0x00
    c.eax = R32(c.esp + 0x8u);  // 0020143F mov eax, [esp+0x08]
    Push(c, c.eax);  // 00201443 push eax
    Push(c, c.ecx);  // 00201444 push ecx
    CallAt(c, 0x00200960, 0x0020144A);  // 00201445 call 0x00200960
    c.edx = R32(c.esi + 0xBCu);  // 0020144A mov edx, [esi+0xBC]
    c.eax = R32(c.esi + c.edx * 4 + 0xA4u);  // 00201450 mov eax, [esi+edx*4+0xA4]
    c.edi = 0x1u;  // 00201457 mov edi, 0x01
    if (c.eax == c.edi) {  // 0020145E jnz 0x0020148E
        c.eax = R32(c.esi + 0xA0u);  // 00201460 mov eax, [esi+0xA0]
        W32(c.esi + c.eax * 8 + 0x38u, c.edi);  // 00201466 mov [esi+eax*8+0x38], edi
        c.ecx = R32(c.esi + 0xA0u);  // 0020146A mov ecx, [esi+0xA0]
        W32(c.esi + c.ecx * 8 + 0x3Cu, c.edi);  // 00201470 mov [esi+ecx*8+0x3C], edi
        W32(c.esi + 0xA0u, R32(c.esi + 0xA0u) + 1u);  // 00201474 inc [esi+0xA0]
        c.eax = c.esi;  // 0020147A mov eax, esi
        CallAt(c, 0x001FD860, 0x00201481);  // 0020147C call 0x001FD860
        c.edx = R32(c.esi + 0xBCu);  // 00201481 mov edx, [esi+0xBC]
        W32(c.esi + c.edx * 4 + 0xA4u, c.edi);  // 00201487 mov [esi+edx*4+0xA4], edi
    }
    c.eax = c.edi;  // 0020148E mov eax, edi
    c.edi = Pop(c);  // 00201490 pop edi
    c.esi = Pop(c);  // 00201491 pop esi
    c.ecx = Pop(c);  // 00201492 pop ecx
    return Ret(c);  // 00201493 ret
}

// Actor_Cover_Pain (002014A0)
// the cover state's Pain: an allied actor hurt by other than an ally marks its claimed node (+0x48) unusable for its
// team for 5 s; eax as the game leaves it
void Actor_Cover_Pain(X86Context& c) {
    Push(c, c.esi);  // 002014A0 push esi
    c.esi = c.ecx;  // 002014A1 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 002014A3 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 002014A6 mov ecx, [eax+0x04]
    Push(c, c.edi);  // 002014A9 push edi
    c.edi = 0x1u;  // 002014AA mov edi, 0x01
    if (c.ecx != c.edi) goto loc_002014EB;  // 002014B1 jnz 0x002014EB
    c.ecx = R32(c.edx + 0x244u);  // 002014B3 mov ecx, [edx+0x244]
    if (c.ecx != 0) {  // 002014BB jz 0x002014C2
        if (R32(c.ecx + 0x4u) == c.edi) goto loc_002014EB;  // 002014C0 jz 0x002014EB
    }
    c.eax = c.eax + 0x48u;  // 002014C2 add eax, 0x48
    CallAt(c, 0x00014480, 0x002014CA);  // 002014C5 call 0x00014480
    if ((c.eax & 0xFF) == 0) goto loc_002014EB;  // 002014CC jz 0x002014EB
    c.eax = R32(0x98540Cu);  // 002014CE mov eax, [0x0098540C]
    c.esi = R32(c.esi + 0x4u);  // 002014D3 mov esi, [esi+0x04]
    c.edi = c.eax + 0x1388u;  // 002014D6 lea edi, [eax+0x1388]
    c.eax = c.esi + 0x48u;  // 002014DC lea eax, [esi+0x48]
    CallAt(c, 0x002BA010, 0x002014E4);  // 002014DF call 0x002BA010
    c.ecx = R32(c.esi + 0x4u);  // 002014E4 mov ecx, [esi+0x04]
    W32(c.eax + c.ecx * 4 + 0x14u, c.edi);  // 002014E7 mov [eax+ecx*4+0x14], edi
loc_002014EB:
    c.edi = Pop(c);  // 002014EB pop edi
    c.esi = Pop(c);  // 002014EC pop esi
    return Ret(c, 0x14);  // 002014ED ret 0x14
}

// Actor_AnimCustom_Start (00201990)
// the anim custom state's Start: the path cleared, +0x26c = 1; 0
void Actor_AnimCustom_Start(X86Context& c) {
    Push(c, c.ebx);  // 00201990 push ebx
    Push(c, c.esi);  // 00201991 push esi
    Push(c, c.edi);  // 00201992 push edi
    c.edi = c.ecx;  // 00201993 mov edi, ecx
    c.ebx = R32(c.edi);  // 00201995 mov ebx, [edi]
    c.esi = c.edi + 0x3C0u;  // 00201997 lea esi, [edi+0x3C0]
    c.ebx = c.ebx + 0x140u;  // 0020199D add ebx, 0x140
    CallAt(c, 0x001FEE70, 0x002019A8);  // 002019A3 call 0x001FEE70
    c.eax = 0u;  // 002019A8 xor eax, eax
    W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));  // 002019AA mov word ptr [esi+0x380], ax
    W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));  // 002019B1 mov word ptr [esi+0x382], ax
    W32(c.edi + 0x7C4u, c.eax);  // 002019B8 mov [edi+0x7C4], eax
    W8(c.edi + 0x26Cu, uint8_t(0x1u));  // 002019BE mov byte ptr [edi+0x26C], 0x01
    c.edi = Pop(c);  // 002019C5 pop edi
    c.esi = Pop(c);  // 002019C6 pop esi
    c.ebx = Pop(c);  // 002019C7 pop ebx
    return Ret(c);  // 002019C8 ret
}

// BadPlace_ClearCrossingPaths (00201E00)
// every actor with a path whose path crosses the bad place of its sentient's team (0x200e20) has it dropped
void BadPlace_ClearCrossingPaths(X86Context& c) {
    Push(c, c.ebp);  // 00201E00 push ebp
    Push(c, c.esi);  // 00201E01 push esi
    Push(c, c.edi);  // 00201E02 push edi
    c.esi = c.esi | 0xFFFFFFFFu;  // 00201E03 or esi, 0xFFFFFFFF
    CallAt(c, 0x001FC0C0, 0x00201E0B);  // 00201E06 call 0x001FC0C0
    c.edi = c.eax;  // 00201E0B mov edi, eax
    c.ebp = 0u;  // 00201E0D xor ebp, ebp
    if (c.edi == c.ebp) goto loc_00201E67;  // 00201E11 jz 0x00201E67
    Push(c, c.ebx);  // 00201E13 push ebx
loc_00201E14:
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) <= int16_t((c.ebp & 0xFFFF))) goto loc_00201E56;  // 00201E1B jle 0x00201E56
    c.eax = R32(c.edi + 0x4u);  // 00201E1D mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 00201E20 mov ecx, [eax+0x04]
    c.esi = c.edi + 0x3C0u;  // 00201E23 lea esi, [edi+0x3C0]
    Push(c, c.ecx);  // 00201E29 push ecx
    c.eax = c.esi;  // 00201E2A mov eax, esi
    CallAt(c, 0x00200E20, 0x00201E31);  // 00201E2C call 0x00200E20
    if (c.eax == 0) goto loc_00201E56;  // 00201E33 jz 0x00201E56
    c.ebx = R32(c.edi);  // 00201E35 mov ebx, [edi]
    c.ebx = c.ebx + 0x140u;  // 00201E37 add ebx, 0x140
    CallAt(c, 0x001FEE70, 0x00201E42);  // 00201E3D call 0x001FEE70
    W16(c.esi + 0x380u, uint16_t((c.ebp & 0xFFFF)));  // 00201E42 mov word ptr [esi+0x380], bp
    W16(c.esi + 0x382u, uint16_t((c.ebp & 0xFFFF)));  // 00201E49 mov word ptr [esi+0x382], bp
    W32(c.edi + 0x7C4u, c.ebp);  // 00201E50 mov [edi+0x7C4], ebp
loc_00201E56:
    c.esi = c.esi | 0xFFFFFFFFu;  // 00201E56 or esi, 0xFFFFFFFF
    c.eax = c.edi;  // 00201E59 mov eax, edi
    CallAt(c, 0x001FC060, 0x00201E60);  // 00201E5B call 0x001FC060
    c.edi = c.eax;  // 00201E60 mov edi, eax
    if (c.edi != c.ebp) goto loc_00201E14;  // 00201E64 jnz 0x00201E14
    c.ebx = Pop(c);  // 00201E66 pop ebx
loc_00201E67:
    c.edi = Pop(c);  // 00201E67 pop edi
    c.esi = Pop(c);  // 00201E68 pop esi
    c.ebp = Pop(c);  // 00201E69 pop ebp
    return Ret(c);  // 00201E6A ret
}

// Actor_ReleaseNodeClaim (00201E70)
// releases the claim of the actor's sentient on its node: Sentient_SetClaimedNode (0x200a00, the sentient in ebx)
// to the null handle, from the game's pushed slot (the actor in ecx with its low word cleared); its eax
void Actor_ReleaseNodeClaim(X86Context& c) {
    Push(c, c.ecx);  // 00201E70 push ecx
    Push(c, c.ebx);  // 00201E71 push ebx
    c.ebx = R32(c.ecx + 0x4u);  // 00201E72 mov ebx, [ecx+0x04]
    W16(c.esp + 0x4u, uint16_t(0x0u));  // 00201E75 mov word ptr [esp+0x04], 0x00
    c.eax = R32(c.esp + 0x4u);  // 00201E7C mov eax, [esp+0x04]
    Push(c, c.eax);  // 00201E80 push eax
    CallAt(c, 0x00200A00, 0x00201E86);  // 00201E81 call 0x00200A00
    c.ebx = Pop(c);  // 00201E86 pop ebx
    c.ecx = Pop(c);  // 00201E87 pop ecx
    return Ret(c);  // 00201E88 ret
}

// Actor_StateTouch (00202A10)
// the turret, noncombat and lmg states' Touch: a toucher with a sentient (+0x244) has its position recorded; eax
// as the game leaves it (the record, or as it came)
void Actor_StateTouch(X86Context& c) {
    Push(c, c.esi);  // 00202A10 push esi
    c.esi = c.ecx;  // 00202A11 mov esi, ecx
    c.ecx = R32(c.edx + 0x244u);  // 00202A13 mov ecx, [edx+0x244]
    if (c.ecx != 0) {  // 00202A1B jz 0x00202A22
        CallAt(c, 0x00200050, 0x00202A22);  // 00202A1D call 0x00200050
    }
    c.esi = Pop(c);  // 00202A22 pop esi
    return Ret(c);  // 00202A23 ret
}

// Actor_StateTouch_00202A50 (00202A50)
// the turret, noncombat and lmg states' Touch: a toucher with a sentient (+0x244) has its position recorded; eax
// as the game leaves it (the record, or as it came)
void Actor_StateTouch_00202A50(X86Context& c) {
    Push(c, c.esi);  // 00202A50 push esi
    c.esi = c.ecx;  // 00202A51 mov esi, ecx
    c.ecx = R32(c.edx + 0x244u);  // 00202A53 mov ecx, [edx+0x244]
    if (c.ecx != 0) {  // 00202A5B jz 0x00202A62
        CallAt(c, 0x00200050, 0x00202A62);  // 00202A5D call 0x00200050
    }
    c.esi = Pop(c);  // 00202A62 pop esi
    return Ret(c);  // 00202A63 ret
}

// Actor_Exposed_NodeClaimRevoked (00202AE0)
// the exposed state's NodeClaimRevoked: the claimed node released, the path cleared; an exposed actor (bottom state
// 2) in substate 0xd3 (+0x28) starts to reacquire (mode 1); 1
void Actor_Exposed_NodeClaimRevoked(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00202AE0 push ecx
    Push(c, c.ebx);  // 00202AE1 push ebx
    Push(c, c.ebp);  // 00202AE2 push ebp
    Push(c, c.esi);  // 00202AE3 push esi
    Push(c, c.edi);  // 00202AE4 push edi
    c.ebp = 0u;  // 00202AE5 xor ebp, ebp
    c.edi = c.ecx;  // 00202AE7 mov edi, ecx
    c.ecx = R32(c.edi + 0x4u);  // 00202AE9 mov ecx, [edi+0x04]
    W16(c.esp + 0x10u, uint16_t((c.ebp & 0xFFFF)));  // 00202AEC mov word ptr [esp+0x10], bp
    c.eax = R32(c.esp + 0x10u);  // 00202AF1 mov eax, [esp+0x10]
    Push(c, c.eax);  // 00202AF5 push eax
    Push(c, c.ecx);  // 00202AF6 push ecx
    CallAt(c, 0x00200960, 0x00202AFC);  // 00202AF7 call 0x00200960
    c.ebx = R32(c.edi);  // 00202AFC mov ebx, [edi]
    c.esi = c.edi + 0x3C0u;  // 00202AFE lea esi, [edi+0x3C0]
    c.ebx = c.ebx + 0x140u;  // 00202B04 add ebx, 0x140
    CallAt(c, 0x001FEE70, 0x00202B0F);  // 00202B0A call 0x001FEE70
    W16(c.esi + 0x380u, uint16_t((c.ebp & 0xFFFF)));  // 00202B0F mov word ptr [esi+0x380], bp
    W16(c.esi + 0x382u, uint16_t((c.ebp & 0xFFFF)));  // 00202B16 mov word ptr [esi+0x382], bp
    ua = R32(c.edi + 0xA4u); ub = 0x2u;
    W32(c.edi + 0x7C4u, c.ebp);  // 00202B24 mov [edi+0x7C4], ebp
    if (ua == ub) {  // 00202B2A jnz 0x00202B41
        ua = R32(c.edi + 0x28u); ub = 0xD3u;
        c.eax = 0x1u;  // 00202B33 mov eax, 0x01
        if (ua != ub) goto loc_00202B46;  // 00202B38 jnz 0x00202B46
        c.esi = c.edi;  // 00202B3A mov esi, edi
        CallAt(c, 0x00201380, 0x00202B41);  // 00202B3C call 0x00201380
    }
    c.eax = 0x1u;  // 00202B41 mov eax, 0x01
loc_00202B46:
    c.edi = Pop(c);  // 00202B46 pop edi
    c.esi = Pop(c);  // 00202B47 pop esi
    c.ebp = Pop(c);  // 00202B48 pop ebp
    c.ebx = Pop(c);  // 00202B49 pop ebx
    c.ecx = Pop(c);  // 00202B4A pop ecx
    return Ret(c);  // 00202B4B ret
}

// Actor_EventAttacked (00202BA0)
// an event: Actor_WasAttackedBy and the attacker's position, unless the actor's entity has flag 0x10000000
void Actor_EventAttacked(X86Context& c) {
    Push(c, c.esi);  // 00202BA0 push esi
    c.esi = c.eax;  // 00202BA1 mov esi, eax
    c.eax = R32(c.esi);  // 00202BA3 mov eax, [esi]
    if (c.eax != 0) {  // 00202BA7 jz 0x00202BB5
        if ((R32(c.eax + 0x2A4u) & 0x10000000u) != 0) goto loc_00202BC5;  // 00202BB3 jnz 0x00202BC5
    }
    c.eax = c.edi;  // 00202BB5 mov eax, edi
    c.ecx = c.esi;  // 00202BB7 mov ecx, esi
    CallAt(c, 0x001FB3F0, 0x00202BBE);  // 00202BB9 call 0x001FB3F0
    c.ecx = c.edi;  // 00202BBE mov ecx, edi
    CallAt(c, 0x00200050, 0x00202BC5);  // 00202BC0 call 0x00200050
loc_00202BC5:
    c.esi = Pop(c);  // 00202BC5 pop esi
    return Ret(c);  // 00202BC6 ret
}

// Actor_MoveToFreeNodeNear (00202CE0)
// the entity (an actor's or not) is put on a free path node (+4 is 0) near the node given: a free linked node
// (int16 count +0x62, 12-byte links from +0x64, the handle in each link's first word) of the node, else the walk
// goes on from its first linked node, at most 8 steps in all (counted at 0x0095f70c, which the caller zeroes). The
// entity's origins (+0x20, +0x140) become the node's (+0x44) and its +0x14 and +0x2c vectors 0; an actor's +0x2a0
// and +0x2c4 vectors are zeroed, its path cleared and +0x7df set to 0; its sentient's +0x5a byte cleared. 1 when
// placed; eax (only al is the answer) as the game leaves it
void Actor_MoveToFreeNodeNear(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00202CE0 push ebp
    c.ebp = c.esp;  // 00202CE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00202CE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 00202CE6 sub esp, 0x14
    ua = R32(0x95F70Cu); ub = 0x8u;
    c.eax = R32(c.ebp + 0xCu);  // 00202CF0 mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 00202CF3 push ebx
    Push(c, c.esi);  // 00202CF4 push esi
    Push(c, c.edi);  // 00202CF5 push edi
    if (int32_t(ua) > int32_t(ub)) goto loc_00202DB8;  // 00202CF6 jnle 0x00202DB8
    c.ebx = R32(0x95F4F4u);  // 00202CFC mov ebx, [0x0095F4F4]
loc_00202D02:
    c.edx = R32(0x95F70Cu);  // 00202D02 mov edx, [0x0095F70C]
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x62u)))));  // 00202D08 movsx edi, word ptr [eax+0x62]
    c.edx = c.edx + 1u;  // 00202D0C inc edx
    W32(0x95F70Cu, c.edx);  // 00202D0D mov [0x0095F70C], edx
    c.edx = 0u;  // 00202D13 xor edx, edx
    if (int32_t(c.edi) <= 0) goto loc_00202D62;  // 00202D17 jle 0x00202D62
    c.esi = R32(c.eax + 0x64u);  // 00202D19 mov esi, [eax+0x64]
    // 00202D1C lea esp, [esp] (filler)
loc_00202D20:
    SetLow16(c.eax, uint32_t(R16(c.esi)));  // 00202D20 mov ax, word ptr [esi]
    if ((c.eax & 0xFFFF) == 0) goto loc_00202D57;  // 00202D26 jz 0x00202D57
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_00202D57;  // 00202D2C jz 0x00202D57
    c.ecx = 0u;  // 00202D2E xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 00202D30 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 00202D33 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 00202D37 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 00202D38 movzx ecx, cx
    c.ecx = R32(c.ebx + c.ecx * 4 + 0x8u);  // 00202D3B mov ecx, [ebx+ecx*4+0x08]
    if (c.ecx == 0) goto loc_00202D57;  // 00202D41 jz 0x00202D57
    c.eax = c.eax & 0x1FFu;  // 00202D43 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00202D48 shl eax, 0x07
    c.eax = c.eax + R32(c.ecx + 0x10u);  // 00202D4B add eax, [ecx+0x10]
    if (c.eax == 0) goto loc_00202D57;  // 00202D4E jz 0x00202D57
    c.ecx = R32(c.eax + 0x4u);  // 00202D50 mov ecx, [eax+0x04]
    if (c.ecx == 0) goto loc_00202DC1;  // 00202D55 jz 0x00202DC1
loc_00202D57:
    c.edx = c.edx + 1u;  // 00202D57 inc edx
    c.esi = c.esi + 0xCu;  // 00202D58 add esi, 0x0C
    if (int32_t(c.edx) < int32_t(c.edi)) goto loc_00202D20;  // 00202D5D jl 0x00202D20
    c.eax = R32(c.ebp + 0xCu);  // 00202D5F mov eax, [ebp+0x0C]
loc_00202D62:
    c.esi = 0u;  // 00202D62 xor esi, esi
    c.edx = 0u;  // 00202D64 xor edx, edx
loc_00202D66:
    if (int32_t(c.esi) >= int32_t(c.edi)) goto loc_00202DB8;  // 00202D68 jnl 0x00202DB8
    c.eax = R32(c.eax + 0x64u);  // 00202D6A mov eax, [eax+0x64]
    c.eax = c.eax + c.edx;  // 00202D6D add eax, edx
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 00202D6F mov ax, word ptr [eax]
    if ((c.eax & 0xFFFF) == 0) goto loc_00202D9F;  // 00202D75 jz 0x00202D9F
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_00202D9F;  // 00202D7B jz 0x00202D9F
    c.ecx = 0u;  // 00202D7D xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 00202D7F mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 00202D82 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 00202D86 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 00202D87 movzx ecx, cx
    c.ecx = R32(c.ebx + c.ecx * 4 + 0x8u);  // 00202D8A mov ecx, [ebx+ecx*4+0x08]
    if (c.ecx == 0) goto loc_00202D9F;  // 00202D90 jz 0x00202D9F
    c.eax = c.eax & 0x1FFu;  // 00202D92 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00202D97 shl eax, 0x07
    c.eax = c.eax + R32(c.ecx + 0x10u);  // 00202D9A add eax, [ecx+0x10]
    if (c.eax != 0) goto loc_00202DA8;  // 00202D9D jnz 0x00202DA8
loc_00202D9F:
    c.eax = R32(c.ebp + 0xCu);  // 00202D9F mov eax, [ebp+0x0C]
    c.esi = c.esi + 1u;  // 00202DA2 inc esi
    c.edx = c.edx + 0xCu;  // 00202DA3 add edx, 0x0C
    goto loc_00202D66;  // 00202DA6 jmp 0x00202D66
loc_00202DA8:
    ua = R32(0x95F70Cu); ub = 0x8u;
    W32(c.ebp + 0xCu, c.eax);  // 00202DAF mov [ebp+0x0C], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_00202D02;  // 00202DB2 jle 0x00202D02
loc_00202DB8:
    SetLow8(c.eax, 0u);  // 00202DB8 xor al, al
    c.edi = Pop(c);  // 00202DBA pop edi
    c.esi = Pop(c);  // 00202DBB pop esi
    c.ebx = Pop(c);  // 00202DBC pop ebx
    c.esp = c.ebp;  // 00202DBD mov esp, ebp
    c.ebp = Pop(c);  // 00202DBF pop ebp
    return Ret(c);  // 00202DC0 ret
loc_00202DC1:
    LoadSS(c, 1, R32(c.eax + 0x4Cu));  // 00202DC1 movss xmm1, dword ptr [eax+0x4C]
    LoadSS(c, 0, R32(c.eax + 0x44u));  // 00202DC6 movss xmm0, dword ptr [eax+0x44]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00202DCB movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.eax + 0x48u));  // 00202DD1 movss xmm1, dword ptr [eax+0x48]
    c.eax = R32(c.ebp + 0x8u);  // 00202DD6 mov eax, [ebp+0x08]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00202DD9 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00202DDF movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00202DE5 movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 00202DEB movaps xmm0, [esp+0x10]
    M128(c.esp + 0x10u) = c.xmm[0];  // 00202DF0 movaps [esp+0x10], xmm0
    c.xmm[0] = X86Xmm{};  // 00202DF5 xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00202DF8 movss xmm1, dword ptr [esp+0x10]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 00202DFE movss xmm2, dword ptr [esp+0x14]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 00202E04 movss xmm3, dword ptr [esp+0x18]
    W32(c.eax + 0x20u, c.xmm[1].u[0]);  // 00202E0A movss [eax+0x20], xmm1
    W32(c.eax + 0x24u, c.xmm[2].u[0]);  // 00202E0F movss [eax+0x24], xmm2
    W32(c.eax + 0x28u, c.xmm[3].u[0]);  // 00202E14 movss [eax+0x28], xmm3
    W32(c.eax + 0x14u, 0x0u);  // 00202E19 mov dword ptr [eax+0x14], 0x00
    W32(c.eax + 0x18u, 0x0u);  // 00202E20 mov dword ptr [eax+0x18], 0x00
    W32(c.eax + 0x1Cu, 0x0u);  // 00202E27 mov dword ptr [eax+0x1C], 0x00
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 00202E2E movss [eax+0x34], xmm0
    W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 00202E33 movss [eax+0x30], xmm0
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 00202E38 movss [eax+0x2C], xmm0
    W32(c.eax + 0x140u, c.xmm[1].u[0]);  // 00202E3D movss [eax+0x140], xmm1
    W32(c.eax + 0x144u, c.xmm[2].u[0]);  // 00202E45 movss [eax+0x144], xmm2
    W32(c.eax + 0x148u, c.xmm[3].u[0]);  // 00202E4D movss [eax+0x148], xmm3
    c.ecx = R32(c.eax + 0x240u);  // 00202E55 mov ecx, [eax+0x240]
    if (c.ecx != 0) {  // 00202E5D jz 0x00202EF1
        W32(c.ecx + 0x2A8u, c.xmm[0].u[0]);  // 00202E63 movss [ecx+0x2A8], xmm0
        c.edx = R32(c.eax + 0x240u);  // 00202E6B mov edx, [eax+0x240]
        W32(c.edx + 0x2A4u, c.xmm[0].u[0]);  // 00202E71 movss [edx+0x2A4], xmm0
        c.ecx = R32(c.eax + 0x240u);  // 00202E79 mov ecx, [eax+0x240]
        W32(c.ecx + 0x2A0u, c.xmm[0].u[0]);  // 00202E7F movss [ecx+0x2A0], xmm0
        c.edx = R32(c.eax + 0x240u);  // 00202E87 mov edx, [eax+0x240]
        W32(c.edx + 0x2CCu, c.xmm[0].u[0]);  // 00202E8D movss [edx+0x2CC], xmm0
        c.ecx = R32(c.eax + 0x240u);  // 00202E95 mov ecx, [eax+0x240]
        W32(c.ecx + 0x2C8u, c.xmm[0].u[0]);  // 00202E9B movss [ecx+0x2C8], xmm0
        c.edx = R32(c.eax + 0x240u);  // 00202EA3 mov edx, [eax+0x240]
        W32(c.edx + 0x2C4u, c.xmm[0].u[0]);  // 00202EA9 movss [edx+0x2C4], xmm0
        c.edi = R32(c.eax + 0x240u);  // 00202EB1 mov edi, [eax+0x240]
        c.ebx = R32(c.edi);  // 00202EB7 mov ebx, [edi]
        c.esi = c.edi + 0x3C0u;  // 00202EB9 lea esi, [edi+0x3C0]
        c.ebx = c.ebx + 0x140u;  // 00202EBF add ebx, 0x140
        CallAt(c, 0x001FEE70, 0x00202ECA);  // 00202EC5 call 0x001FEE70
        c.ecx = R32(c.ebp + 0x8u);  // 00202ECA mov ecx, [ebp+0x08]
        c.eax = 0u;  // 00202ECD xor eax, eax
        W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));  // 00202ECF mov word ptr [esi+0x380], ax
        W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));  // 00202ED6 mov word ptr [esi+0x382], ax
        W32(c.edi + 0x7C4u, c.eax);  // 00202EDD mov [edi+0x7C4], eax
        c.edx = R32(c.ecx + 0x240u);  // 00202EE3 mov edx, [ecx+0x240]
        W8(c.edx + 0x7DFu, uint8_t((c.eax & 0xFF)));  // 00202EE9 mov byte ptr [edx+0x7DF], al
        c.eax = c.ecx;  // 00202EEF mov eax, ecx
    }
    c.eax = R32(c.eax + 0x244u);  // 00202EF1 mov eax, [eax+0x244]
    if (c.eax != 0) {  // 00202EF9 jz 0x00202EFF
        W8(c.eax + 0x5Au, uint8_t(0x0u));  // 00202EFB mov byte ptr [eax+0x5A], 0x00
    }
    c.edi = Pop(c);  // 00202EFF pop edi
    c.esi = Pop(c);  // 00202F00 pop esi
    SetLow8(c.eax, 0x1u);  // 00202F01 mov al, 0x01
    c.ebx = Pop(c);  // 00202F03 pop ebx
    c.esp = c.ebp;  // 00202F04 mov esp, ebp
    c.ebp = Pop(c);  // 00202F06 pop ebp
    return Ret(c);  // 00202F07 ret
}

// Actor_FreeAllCorpses (002031E0)
// every corpse slot in use (the first word of the 0x1c-byte slots at 0x9881c8, as many as 0x985418 counts) has its
// entity freed (0x2be420, the entity of the handle or 0 when stale); eax the count as last read
void Actor_FreeAllCorpses(X86Context& c) {
    c.eax = R32(0x985418u);  // 002031E0 mov eax, [0x00985418]
    Push(c, c.esi);  // 002031E5 push esi
    c.esi = 0u;  // 002031E6 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_00203238;  // 002031EA jle 0x00203238
    Push(c, c.ebx);  // 002031EC push ebx
    Push(c, c.edi);  // 002031ED push edi
    c.edi = 0x9881C8u;  // 002031EE mov edi, 0x9881C8
loc_002031F3:
    c.ecx = R32(c.edi);  // 002031F3 mov ecx, [edi]
    if (c.ecx == 0) goto loc_00203229;  // 002031F7 jz 0x00203229
    c.eax = c.ecx;  // 002031F9 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002031FB and eax, 0xFFF
    c.edx = 0u;  // 00203200 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0020321E;  // 00203207 jnl 0x0020321E
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 00203209 mov ebx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00203210 shr ecx, 0x0C
    if (c.ecx != c.ebx) goto loc_0020321E;  // 00203215 jnz 0x0020321E
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00203217 mov edx, [eax*8+0x97A968]
loc_0020321E:
    Push(c, 0x0u);  // 0020321E push 0x00
    Push(c, c.edx);  // 00203220 push edx
    CallAt(c, 0x002BE420, 0x00203226);  // 00203221 call 0x002BE420
    c.esp = c.esp + 0x8u;  // 00203226 add esp, 0x08
loc_00203229:
    c.eax = R32(0x985418u);  // 00203229 mov eax, [0x00985418]
    c.esi = c.esi + 1u;  // 0020322E inc esi
    c.edi = c.edi + 0x1Cu;  // 0020322F add edi, 0x1C
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002031F3;  // 00203234 jl 0x002031F3
    c.edi = Pop(c);  // 00203236 pop edi
    c.ebx = Pop(c);  // 00203237 pop ebx
loc_00203238:
    c.esi = Pop(c);  // 00203238 pop esi
    return Ret(c);  // 00203239 ret
}

// List_AppendNew (00203240)
// a new node (0x20 bytes, built by 0x2028a0 from a and b) appended to the list (a count, its sentinel at +8, the last
// node at +0xc): node {next = the sentinel, prev = the old last}; the node in eax
void List_AppendNew(X86Context& c) {
    Push(c, 0x20u);  // 00203240 push 0x20
    CallAt(c, 0x00042C10, 0x00203247);  // 00203242 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00203247 add esp, 0x04
    if (c.eax != 0) {  // 0020324C jz 0x00203262
        c.ecx = R32(c.esp + 0x4u);  // 0020324E mov ecx, [esp+0x04]
        Push(c, c.edi);  // 00203252 push edi
        Push(c, c.ecx);  // 00203253 push ecx
        c.ecx = R32(c.esp + 0x10u);  // 00203254 mov ecx, [esp+0x10]
        c.edi = c.eax;  // 00203258 mov edi, eax
        CallAt(c, 0x002028A0, 0x0020325F);  // 0020325A call 0x002028A0
        c.edi = Pop(c);  // 0020325F pop edi
        goto loc_00203264;  // 00203260 jmp 0x00203264
    }
    c.eax = 0u;  // 00203262 xor eax, eax
loc_00203264:
    c.edx = c.esi + 0x8u;  // 00203264 lea edx, [esi+0x08]
    W32(c.eax, c.edx);  // 00203267 mov [eax], edx
    c.ecx = R32(c.esi + 0xCu);  // 00203269 mov ecx, [esi+0x0C]
    W32(c.eax + 0x4u, c.ecx);  // 0020326C mov [eax+0x04], ecx
    W32(c.ecx, c.eax);  // 0020326F mov [ecx], eax
    W32(c.esi + 0xCu, c.eax);  // 00203271 mov [esi+0x0C], eax
    W32(c.esi, R32(c.esi) + 1u);  // 00203274 inc [esi]
    return Ret(c, 0x8);  // 00203276 ret 0x08
}

// Actor_UpdateCoverValidity (00204610)
// whether the actor's cover at the node still holds against the threat (0x002038b0, which may change the node
// argument); +0x820 = the node argument when it does, else 0; 1
void Actor_UpdateCoverValidity(X86Context& c) {
    c.eax = c.esp + 0x4u;  // 00204610 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00204614 push eax
    c.eax = R32(c.esp + 0x8u);  // 00204615 mov eax, [esp+0x08]
    Push(c, c.ecx);  // 00204619 push ecx
    c.edx = c.esi;  // 0020461A mov edx, esi
    CallAt(c, 0x002038B0, 0x00204621);  // 0020461C call 0x002038B0
    c.ecx = R32(c.esp + 0x4u);  // 00204621 mov ecx, [esp+0x04]
    c.eax = 0u - c.eax;  // 00204625 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 00204627 sbb eax, eax
    c.eax = c.eax & c.ecx;  // 00204629 and eax, ecx
    W32(c.esi + 0x820u, c.eax);  // 0020462B mov [esi+0x820], eax
    c.eax = 0x1u;  // 00204631 mov eax, 0x01
    return Ret(c, 0x4);  // 00204636 ret 0x04
}

// BadPlace_Alloc (00205B20): a bad place by name: an existing one of that name freed, a free slot found and its name
// assigned (in: ECX, EAX)
void BadPlace_Alloc(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00205B20 push ebx
    Push(c, c.esi);  // 00205B21 push esi
    c.ebx = c.ecx;  // 00205B22 mov ebx, ecx
    c.esi = c.eax;  // 00205B24 mov esi, eax
    c.eax = R32(c.ebx);  // 00205B26 mov eax, [ebx]
    ua = c.eax;
    Push(c, c.edi);  // 00205B2A push edi
    if (ua == 0) goto loc_00205B37;  // 00205B2B jz 0x00205B37
    c.eax = c.eax + 0x6u;  // 00205B2D add eax, 0x06
    if (c.eax == 0) goto loc_00205B37;  // 00205B30 jz 0x00205B37
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00205B41;  // 00205B35 jnz 0x00205B41
loc_00205B37:
    CallAt(c, 0x001FB4E0, 0x00205B3C);  // 00205B37 call 0x001FB4E0
    CallAt(c, 0x00205760, 0x00205B41);  // 00205B3C call 0x00205760
loc_00205B41:
    ua = c.esi;
    c.eax = R32(0x98540Cu);  // 00205B43 mov eax, [0x0098540C]
    c.edi = c.eax + c.esi * 1;  // 00205B48 lea edi, [eax+esi*1]
    if (int32_t(ua) <= 0) {  // 00205B4B jnle 0x00205B62
        c.eax = R32(c.ebx);  // 00205B4D mov eax, [ebx]
        if (c.eax == 0) goto loc_00205B8F;  // 00205B51 jz 0x00205B8F
        c.eax = c.eax + 0x6u;  // 00205B53 add eax, 0x06
        if (c.eax == 0) goto loc_00205B8F;  // 00205B56 jz 0x00205B8F
        if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00205B8F;  // 00205B5B jz 0x00205B8F
        c.edi = 0x7FFFFFFFu;  // 00205B5D mov edi, 0x7FFFFFFF
    }
    c.ecx = 0u;  // 00205B62 xor ecx, ecx
    c.eax = 0x98A578u;  // 00205B64 mov eax, 0x98A578
    // 00205B69 lea esp, [esp] (filler)
loc_00205B70:
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00205B95;  // 00205B73 jz 0x00205B95
    c.eax = c.eax + 0x28u;  // 00205B75 add eax, 0x28
    c.ecx = c.ecx + 1u;  // 00205B78 inc ecx
    if (int32_t(c.eax) < int32_t(0x98AA78u)) goto loc_00205B70;  // 00205B7E jl 0x00205B70
    Push(c, 0x20u);  // 00205B80 push 0x20
    Push(c, 0x83D354u);  // 00205B82 push 0x83D354
    CallAt(c, 0x002A93D0, 0x00205B8C);  // 00205B87 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 00205B8C add esp, 0x08
loc_00205B8F:
    c.edi = Pop(c);  // 00205B8F pop edi
    c.esi = Pop(c);  // 00205B90 pop esi
    c.eax = 0u;  // 00205B91 xor eax, eax
    c.ebx = Pop(c);  // 00205B93 pop ebx
    return Ret(c);  // 00205B94 ret
loc_00205B95:
    c.esi = c.ecx + c.ecx * 4;  // 00205B95 lea esi, [ecx+ecx*4]
    c.esi = c.esi << 3u;  // 00205B98 shl esi, 0x03
    Push(c, c.ebx);  // 00205B9B push ebx
    c.ecx = c.esi + 0x98A574u;  // 00205B9C lea ecx, [esi+0x98A574]
    CallAt(c, 0x0011D600, 0x00205BA7);  // 00205BA2 call 0x0011D600
    c.eax = c.esi + 0x98A570u;  // 00205BA7 lea eax, [esi+0x98A570]
    W32(c.eax, c.edi);  // 00205BAD mov [eax], edi
    c.edi = Pop(c);  // 00205BAF pop edi
    c.esi = Pop(c);  // 00205BB0 pop esi
    c.ebx = Pop(c);  // 00205BB1 pop ebx
    return Ret(c);  // 00205BB2 ret
}

// Actor_MeleeAttack (0020FD20): the actor's melee: the fire origin and the eye, the direction to the target and the
// melee trace (in: EAX, EBX)
void Actor_MeleeAttack(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x4Cu;  // 0020FD20 sub esp, 0x4C
    Push(c, c.ebp);  // 0020FD23 push ebp
    Push(c, c.edi);  // 0020FD24 push edi
    c.edi = c.eax;  // 0020FD25 mov edi, eax
    c.eax = R32(0x98540Cu);  // 0020FD27 mov eax, [0x0098540C]
    ua = R32(c.edi + 0xE8u); ub = c.eax;
    c.ebp = R32(c.edi);  // 0020FD32 mov ebp, [edi]
    if (ua == ub) goto loc_0020FE15;  // 0020FD34 jz 0x0020FE15
    c.ecx = R32(0x95F4D8u);  // 0020FD3A mov ecx, [0x0095F4D8]
    Push(c, c.ebx);  // 0020FD40 push ebx
    Push(c, c.esi);  // 0020FD41 push esi
    c.esi = R32(0x95F4D4u);  // 0020FD42 mov esi, [0x0095F4D4]
    W32(c.edi + 0xE8u, c.eax);  // 0020FD48 mov [edi+0xE8], eax
    c.eax = 0u;  // 0020FD4E xor eax, eax
    if (int32_t(c.esi) < 0) goto loc_0020FD6D;  // 0020FD52 jl 0x0020FD6D
    c.edx = R32(c.edi + 0xF0u);  // 0020FD54 mov edx, [edi+0xF0]
    // 0020FD5A lea ebx, [ebx] (filler)
loc_0020FD60:
    c.ebx = R32(c.ecx + c.eax * 4);  // 0020FD60 mov ebx, [ecx+eax*4]
    if (c.edx == R32(c.ebx + 0x4u)) goto loc_0020FD6F;  // 0020FD66 jz 0x0020FD6F
    c.eax = c.eax + 1u;  // 0020FD68 inc eax
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_0020FD60;  // 0020FD6B jle 0x0020FD60
loc_0020FD6D:
    SetLow8(c.eax, 0u);  // 0020FD6D xor al, al
loc_0020FD6F:
    c.ebx = (c.eax & 0xFF);  // 0020FD6F movzx ebx, al
    c.eax = R32(c.ecx + c.ebx * 4);  // 0020FD72 mov eax, [ecx+ebx*4]
    W32(c.esp + 0x58u, c.eax);  // 0020FD75 mov [esp+0x58], eax
    c.esi = c.esp + 0x1Cu;  // 0020FD79 lea esi, [esp+0x1C]
    c.eax = c.edi;  // 0020FD7D mov eax, edi
    CallAt(c, 0x002076E0, 0x0020FD84);  // 0020FD7F call 0x002076E0
    CallAt(c, 0x002061B0, 0x0020FD89);  // 0020FD84 call 0x002061B0
    LoadSS(c, 0, R32(c.edi + 0x1B4u));  // 0020FD89 movss xmm0, dword ptr [edi+0x1B4]
    c.ecx = R32(c.edi + 0x4u);  // 0020FD91 mov ecx, [edi+0x04]
    c.eax = R32(c.ecx + 0x3Cu);  // 0020FD94 mov eax, [ecx+0x3C]
    ua = c.eax;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0020FD99 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.edi + 0x1B8u));  // 0020FD9F movss xmm0, dword ptr [edi+0x1B8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0020FDA7 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.edi + 0x1BCu));  // 0020FDAD movss xmm0, dword ptr [edi+0x1BC]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0020FDB5 movss [esp+0x48], xmm0
    if (ua != 0) {  // 0020FDBB jz 0x0020FE01
        c.ecx = c.esp + 0x10u;  // 0020FDBD lea ecx, [esp+0x10]
        CallAt(c, 0x002066E0, 0x0020FDC6);  // 0020FDC1 call 0x002066E0
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 0020FDC6 movss xmm0, dword ptr [esp+0x10]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 0020FDCC subss xmm0, [esp+0x40]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0020FDD2 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 0020FDD8 movss xmm0, dword ptr [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 0020FDDE subss xmm0, [esp+0x44]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0020FDE4 movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 0020FDEA movss xmm0, dword ptr [esp+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 0020FDF0 subss xmm0, [esp+0x48]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0020FDF6 movss [esp+0x24], xmm0
        CallAt(c, 0x00297770, 0x0020FE01);  // 0020FDFC call 0x00297770
    }
    W8(c.ebp + 0x3u, uint8_t((c.ebx & 0xFF)));  // 0020FE01 mov byte ptr [ebp+0x03], bl
    c.edx = R32(c.edi);  // 0020FE04 mov edx, [edi]
    Push(c, c.edx);  // 0020FE06 push edx
    c.eax = c.esp + 0x20u;  // 0020FE07 lea eax, [esp+0x20]
    CallAt(c, 0x00265C10, 0x0020FE10);  // 0020FE0B call 0x00265C10
    c.esp = c.esp + 0x4u;  // 0020FE10 add esp, 0x04
    c.esi = Pop(c);  // 0020FE13 pop esi
    c.ebx = Pop(c);  // 0020FE14 pop ebx
loc_0020FE15:
    c.edi = Pop(c);  // 0020FE15 pop edi
    c.ebp = Pop(c);  // 0020FE16 pop ebp
    c.esp = c.esp + 0x4Cu;  // 0020FE17 add esp, 0x4C
    return Ret(c);  // 0020FE1A ret
}

// Actor_CheckGrenadeThrow (002117C0): whether the actor throws a grenade at its enemy now
void Actor_CheckGrenadeThrow(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 002117C0 sub esp, 0x18
    Push(c, c.ebp);  // 002117C3 push ebp
    c.ebp = R32(c.esp + 0x20u);  // 002117C4 mov ebp, [esp+0x20]
    c.eax = R32(c.ebp + 0x4u);  // 002117C8 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x3Cu);  // 002117CB mov ecx, [eax+0x3C]
    if (c.ecx == 0) goto loc_002117F0;  // 002117D0 jz 0x002117F0
    c.xmm[0] = X86Xmm{};  // 002117D2 xorps xmm0, xmm0
    if (c.xmm[0].f[0] >= F(0x94D450u)) goto loc_002117F0;  // 002117DC jnb 0x002117F0
    c.eax = R32(c.ebp + 0x1310u);  // 002117DE mov eax, [ebp+0x1310]
    if (c.eax == 0) goto loc_00211802;  // 002117E6 jz 0x00211802
    c.eax = R32(c.esp + 0x38u);  // 002117E8 mov eax, [esp+0x38]
    if (c.eax != 0) goto loc_00211802;  // 002117EE jnz 0x00211802
loc_002117F0:
    c.ecx = c.esp + 0x2Cu;  // 002117F0 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x002117F9);  // 002117F4 call 0x0011D640
    c.eax = 0u;  // 002117F9 xor eax, eax
    c.ebp = Pop(c);  // 002117FB pop ebp
    c.esp = c.esp + 0x18u;  // 002117FC add esp, 0x18
    return Ret(c, 0x1C);  // 002117FF ret 0x1C
loc_00211802:
    c.eax = R32(c.ecx);  // 00211802 mov eax, [ecx]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 00211804 movss xmm0, dword ptr [eax+0x140]
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 0021180C movss xmm1, dword ptr [eax+0x144]
    LoadSS(c, 2, R32(c.eax + 0x148u));  // 00211814 movss xmm2, dword ptr [eax+0x148]
    Push(c, c.ebx);  // 0021181C push ebx
    c.eax = c.esp + 0x14u;  // 0021181D lea eax, [esp+0x14]
    CallAt(c, 0x001FDFD0, 0x00211826);  // 00211821 call 0x001FDFD0
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 00211826 movss xmm3, dword ptr [esp+0x14]
    c.ecx = R32(c.ebp + 0x131Cu);  // 0021182C mov ecx, [ebp+0x131C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00211832 addss xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00211836 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0021183C addss xmm0, xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00211840 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00211846 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0021184C addss xmm0, xmm2
    Push(c, c.ebp);  // 00211850 push ebp
    c.ebx = c.esp + 0xCu;  // 00211851 lea ebx, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 00211855 movss [esp+0x0C], xmm3
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0021185B movss [esp+0x14], xmm0
    CallAt(c, 0x001FF030, 0x00211866);  // 00211861 call 0x001FF030
    if (c.eax == 0) {  // 00211868 jnz 0x0021187D
        c.ecx = c.esp + 0x30u;  // 0021186A lea ecx, [esp+0x30]
        CallAt(c, 0x0011D640, 0x00211873);  // 0021186E call 0x0011D640
        c.ebx = Pop(c);  // 00211873 pop ebx
        c.eax = 0u;  // 00211874 xor eax, eax
        c.ebp = Pop(c);  // 00211876 pop ebp
        c.esp = c.esp + 0x18u;  // 00211877 add esp, 0x18
        return Ret(c, 0x1C);  // 0021187A ret 0x1C
    }
    c.edx = R32(c.esp + 0x28u);  // 0021187D mov edx, [esp+0x28]
    c.ebx = R32(c.esp + 0x2Cu);  // 00211881 mov ebx, [esp+0x2C]
    Push(c, c.esi);  // 00211885 push esi
    c.esi = R32(c.esp + 0x38u);  // 00211886 mov esi, [esp+0x38]
    Push(c, c.edi);  // 0021188A push edi
    c.ecx = c.esp + 0x1Cu;  // 0021188B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0021188F push ecx
    Push(c, c.edx);  // 00211890 push edx
    c.edi = c.esp + 0x18u;  // 00211891 lea edi, [esp+0x18]
    CallAt(c, 0x001FF110, 0x0021189A);  // 00211895 call 0x001FF110
    c.eax = c.esp + 0x38u;  // 0021189A lea eax, [esp+0x38]
    Push(c, 0x984B90u);  // 0021189E push 0x984B90
    Push(c, c.eax);  // 002118A3 push eax
    CallAt(c, 0x0011D820, 0x002118A9);  // 002118A4 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002118A9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 002118AE jz 0x002118C2
        c.ecx = R32(c.esp + 0x40u);  // 002118B0 mov ecx, [esp+0x40]
        Push(c, c.ebp);  // 002118B4 push ebp
        c.edx = c.esp + 0x20u;  // 002118B5 lea edx, [esp+0x20]
        c.eax = c.esi;  // 002118B9 mov eax, esi
        CallAt(c, 0x0020FB40, 0x002118C0);  // 002118BB call 0x0020FB40
        goto loc_002118EC;  // 002118C0 jmp 0x002118EC
    }
    c.ecx = c.esp + 0x38u;  // 002118C2 lea ecx, [esp+0x38]
    Push(c, 0x984B94u);  // 002118C6 push 0x984B94
    Push(c, c.ecx);  // 002118CB push ecx
    CallAt(c, 0x0011D820, 0x002118D1);  // 002118CC call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002118D1 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0021191C;  // 002118D6 jz 0x0021191C
    c.edx = R32(c.esp + 0x40u);  // 002118D8 mov edx, [esp+0x40]
    Push(c, c.ebp);  // 002118DC push ebp
    c.esi = 0u;  // 002118DD xor esi, esi
loc_002118DF:
    c.eax = R32(c.esp + 0x40u);  // 002118DF mov eax, [esp+0x40]
    c.ecx = c.esp + 0x20u;  // 002118E3 lea ecx, [esp+0x20]
    CallAt(c, 0x0020FC20, 0x002118EC);  // 002118E7 call 0x0020FC20
loc_002118EC:
    c.esi = c.eax;  // 002118EC mov esi, eax
    if (c.esi != 0) goto loc_00211907;  // 002118F0 jnz 0x00211907
loc_002118F2:
    c.eax = R32(c.esp + 0x40u);  // 002118F2 mov eax, [esp+0x40]
    c.esi = R32(c.esp + 0x3Cu);  // 002118F6 mov esi, [esp+0x3C]
    Push(c, c.eax);  // 002118FA push eax
    Push(c, c.ebp);  // 002118FB push ebp
    c.edi = c.esp + 0x24u;  // 002118FC lea edi, [esp+0x24]
    CallAt(c, 0x0020F860, 0x00211905);  // 00211900 call 0x0020F860
    c.esi = c.eax;  // 00211905 mov esi, eax
loc_00211907:
    c.ecx = c.esp + 0x38u;  // 00211907 lea ecx, [esp+0x38]
    CallAt(c, 0x0011D640, 0x00211910);  // 0021190B call 0x0011D640
    c.edi = Pop(c);  // 00211910 pop edi
    c.eax = c.esi;  // 00211911 mov eax, esi
    c.esi = Pop(c);  // 00211913 pop esi
    c.ebx = Pop(c);  // 00211914 pop ebx
    c.ebp = Pop(c);  // 00211915 pop ebp
    c.esp = c.esp + 0x18u;  // 00211916 add esp, 0x18
    return Ret(c, 0x1C);  // 00211919 ret 0x1C
loc_0021191C:
    c.edx = c.esp + 0x38u;  // 0021191C lea edx, [esp+0x38]
    Push(c, 0x984B88u);  // 00211920 push 0x984B88
    Push(c, c.edx);  // 00211925 push edx
    CallAt(c, 0x0011D820, 0x0021192B);  // 00211926 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0021192B add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00211930 jz 0x0021193E
        c.edx = R32(c.esp + 0x40u);  // 00211932 mov edx, [esp+0x40]
        Push(c, c.ebp);  // 00211936 push ebp
        c.esi = 0x1u;  // 00211937 mov esi, 0x01
        goto loc_002118DF;  // 0021193C jmp 0x002118DF
    }
    c.eax = R32(c.esp + 0x38u);  // 0021193E mov eax, [esp+0x38]
    if (c.eax != 0) {  // 00211944 jz 0x00211959
        c.eax = c.eax + 0x6u;  // 00211946 add eax, 0x06
        Push(c, c.eax);  // 00211949 push eax
        Push(c, 0x83D068u);  // 0021194A push 0x83D068
        CallAt(c, 0x002A93D0, 0x00211954);  // 0021194F call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 00211954 add esp, 0x08
        goto loc_002118F2;  // 00211957 jmp 0x002118F2
    }
    c.eax = 0u;  // 00211959 xor eax, eax
    Push(c, c.eax);  // 0021195B push eax
    Push(c, 0x83D068u);  // 0021195C push 0x83D068
    CallAt(c, 0x002A93D0, 0x00211966);  // 00211961 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 00211966 add esp, 0x08
    goto loc_002118F2;  // 00211969 jmp 0x002118F2
}

// Path_StartAwayFromGrenadeInsidePlanes (00218EE0): the A* search away from a grenade inside the boundary planes,
// from each start node in turn (in: EAX, EDX, ECX, EDI)
void Path_StartAwayFromGrenadeInsidePlanes(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x28u;  // 00218EE0 sub esp, 0x28
    LoadSS(c, 0, R32(0x83EB34u));  // 00218EE3 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00218EEB movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00218EF1 movss xmm0, dword ptr [eax]
    W32(c.esp, c.xmm[0].u[0]);  // 00218EF5 movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00218EFA movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00218EFF movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00218F05 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[1] = c.xmm[0];  // 00218F0B movaps xmm1, xmm0
    c.eax = 0u;  // 00218F0E xor eax, eax
    ua = c.edx;
    Push(c, c.esi);  // 00218F12 push esi
    c.esi = R32(c.esp + 0x38u);  // 00218F13 mov esi, [esp+0x38]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00218F17 mulss xmm1, xmm0
    W32(c.esp + 0x1Cu, 0x0u);  // 00218F1B mov dword ptr [esp+0x1C], 0x00
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00218F23 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00218F29 movss [esp+0x10], xmm1
    W32(c.esp + 0x20u, c.edx);  // 00218F2F mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.ecx);  // 00218F33 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edi);  // 00218F37 mov [esp+0x28], edi
    if (int32_t(ua) <= 0) goto loc_00218F64;  // 00218F3B jle 0x00218F64
    // 00218F3D lea ecx, [ecx] (filler)
loc_00218F40:
    LoadSS(c, 0, R32(c.ecx + c.eax * 8 + 0x4u));  // 00218F40 movss xmm0, dword ptr [ecx+eax*8+0x04]
    LoadSS(c, 1, R32(c.ecx + c.eax * 8));  // 00218F46 movss xmm1, dword ptr [ecx+eax*8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x48u));  // 00218F4B mulss xmm0, [esi+0x48]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x44u));  // 00218F50 mulss xmm1, [esi+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00218F55 addss xmm0, xmm1
    if (c.xmm[0].f[0] > F(c.edi + c.eax * 4)) goto loc_00218F91;  // 00218F5D jnbe 0x00218F91
    c.eax = c.eax + 1u;  // 00218F5F inc eax
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00218F40;  // 00218F62 jl 0x00218F40
loc_00218F64:
    c.ecx = R32(c.esp + 0x44u);  // 00218F64 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x3Cu);  // 00218F68 mov edx, [esp+0x3C]
    c.eax = c.esp + 0x4u;  // 00218F6C lea eax, [esp+0x04]
    Push(c, c.eax);  // 00218F70 push eax
    c.eax = R32(c.esp + 0x38u);  // 00218F71 mov eax, [esp+0x38]
    Push(c, c.ecx);  // 00218F75 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 00218F76 mov ecx, [esp+0x38]
    Push(c, 0x0u);  // 00218F7A push 0x00
    Push(c, 0x0u);  // 00218F7C push 0x00
    Push(c, c.esi);  // 00218F7E push esi
    Push(c, c.edx);  // 00218F7F push edx
    Push(c, c.eax);  // 00218F80 push eax
    Push(c, c.ecx);  // 00218F81 push ecx
    CallAt(c, 0x00217A30, 0x00218F87);  // 00218F82 call 0x00217A30
    c.esp = c.esp + 0x20u;  // 00218F87 add esp, 0x20
    c.esi = Pop(c);  // 00218F8A pop esi
    c.esp = c.esp + 0x28u;  // 00218F8B add esp, 0x28
    return Ret(c, 0x18);  // 00218F8E ret 0x18
loc_00218F91:
    c.eax = 0u;  // 00218F91 xor eax, eax
    c.esi = Pop(c);  // 00218F93 pop esi
    c.esp = c.esp + 0x28u;  // 00218F94 add esp, 0x28
    return Ret(c, 0x18);  // 00218F97 ret 0x18
}

// Actor_Grenade_TakeCover (0021AC70): grenade reaction: run to cover from the grenade (in: ECX, EDI, EAX)
void Actor_Grenade_TakeCover(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0021AC70 push ecx
    Push(c, c.ebx);  // 0021AC71 push ebx
    c.ebx = 0u;  // 0021AC72 xor ebx, ebx
    ua = uint32_t(R16(c.edi + 0x740u)); ub = (c.ebx & 0xFFFF);
    Push(c, c.esi);  // 0021AC7B push esi
    if (int16_t(ua) > int16_t(ub)) goto loc_0021AD6D;  // 0021AC7C jnle 0x0021AD6D
    c.edx = R32(c.edi + 0x4u);  // 0021AC82 mov edx, [edi+0x04]
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x48u)));  // 0021AC85 mov ax, word ptr [edx+0x48]
    if ((c.eax & 0xFFFF) != (c.ebx & 0xFFFF)) {  // 0021AC8C jz 0x0021AC94
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_0021AC98;  // 0021AC92 jnz 0x0021AC98
    }
    c.eax = 0u;  // 0021AC94 xor eax, eax
    goto loc_0021ACC4;  // 0021AC96 jmp 0x0021ACC4
loc_0021AC98:
    c.esi = R32(0x95F4F4u);  // 0021AC98 mov esi, [0x0095F4F4]
    c.ecx = 0u;  // 0021AC9E xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 0021ACA0 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 0021ACA3 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 0021ACA7 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 0021ACA8 movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 0021ACAB mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == c.ebx) {  // 0021ACB1 jnz 0x0021ACB7
        c.eax = 0u;  // 0021ACB3 xor eax, eax
        goto loc_0021ACC4;  // 0021ACB5 jmp 0x0021ACC4
    }
    c.esi = R32(c.ecx + 0x10u);  // 0021ACB7 mov esi, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 0021ACBA and eax, 0x1FF
    c.eax = c.eax << 7u;  // 0021ACBF shl eax, 0x07
    c.eax = c.eax + c.esi;  // 0021ACC2 add eax, esi
loc_0021ACC4:
    c.edx = R32(c.edx + 0x3Cu);  // 0021ACC4 mov edx, [edx+0x3C]
    c.ecx = c.esp + 0x8u;  // 0021ACC7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0021ACCB push ecx
    Push(c, c.edx);  // 0021ACCC push edx
    c.edx = c.edi;  // 0021ACCD mov edx, edi
    CallAt(c, 0x002038B0, 0x0021ACD4);  // 0021ACCF call 0x002038B0
    if (c.eax != 0) {  // 0021ACD6 jz 0x0021ACE4
        c.eax = R32(c.esp + 0x8u);  // 0021ACD8 mov eax, [esp+0x08]
        W32(c.edi + 0x820u, c.eax);  // 0021ACDC mov [edi+0x820], eax
        goto loc_0021ACEA;  // 0021ACE2 jmp 0x0021ACEA
    }
    W32(c.edi + 0x820u, c.ebx);  // 0021ACE4 mov [edi+0x820], ebx
loc_0021ACEA:
    if (R32(c.edi + 0x820u) == c.ebx) goto loc_0021AD32;  // 0021ACF0 jz 0x0021AD32
    c.ecx = R32(c.edi);  // 0021ACF2 mov ecx, [edi]
    c.ecx = c.ecx + 0x140u;  // 0021ACF4 add ecx, 0x140
    c.edx = c.edi;  // 0021ACFA mov edx, edi
    CallAt(c, 0x0020C9C0, 0x0021AD01);  // 0021ACFC call 0x0020C9C0
    if (c.eax == 0) goto loc_0021AD32;  // 0021AD03 jz 0x0021AD32
    W32(c.edi + 0x28u, 0x25Cu);  // 0021AD05 mov dword ptr [edi+0x28], 0x25C
    c.ecx = R32(0x98540Cu);  // 0021AD0C mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 0021AD12 inc ecx
    W32(c.edi + 0x2Cu, c.ecx);  // 0021AD13 mov [edi+0x2C], ecx
    c.edx = R32(0x98540Cu);  // 0021AD16 mov edx, [0x0098540C]
    c.edx = c.edx + 0x1F5u;  // 0021AD1C add edx, 0x1F5
    c.eax = c.edi;  // 0021AD22 mov eax, edi
    W32(c.edi + 0x34u, c.edx);  // 0021AD24 mov [edi+0x34], edx
    CallAt(c, 0x00204F80, 0x0021AD2C);  // 0021AD27 call 0x00204F80
    c.esi = Pop(c);  // 0021AD2C pop esi
    c.eax = 0u;  // 0021AD2D xor eax, eax
    c.ebx = Pop(c);  // 0021AD2F pop ebx
    c.ecx = Pop(c);  // 0021AD30 pop ecx
    return Ret(c);  // 0021AD31 ret
loc_0021AD32:
    W32(c.edi + 0x28u, 0x25Au);  // 0021AD32 mov dword ptr [edi+0x28], 0x25A
    c.eax = R32(0x98540Cu);  // 0021AD39 mov eax, [0x0098540C]
    c.eax = c.eax + 1u;  // 0021AD3E inc eax
    W32(c.edi + 0x2Cu, c.eax);  // 0021AD3F mov [edi+0x2C], eax
    c.ecx = R32(0x98540Cu);  // 0021AD42 mov ecx, [0x0098540C]
    c.ecx = c.ecx + 0x1F5u;  // 0021AD48 add ecx, 0x1F5
    c.esi = 0x987BC8u;  // 0021AD4E mov esi, 0x987BC8
    c.eax = c.edi;  // 0021AD53 mov eax, edi
    W32(c.edi + 0x34u, c.ecx);  // 0021AD55 mov [edi+0x34], ecx
    W32(c.edi + 0x12Cu, 0x1u);  // 0021AD58 mov dword ptr [edi+0x12C], 0x01
    CallAt(c, 0x00203DE0, 0x0021AD67);  // 0021AD62 call 0x00203DE0
    c.esi = Pop(c);  // 0021AD67 pop esi
    c.eax = 0u;  // 0021AD68 xor eax, eax
    c.ebx = Pop(c);  // 0021AD6A pop ebx
    c.ecx = Pop(c);  // 0021AD6B pop ecx
    return Ret(c);  // 0021AD6C ret
loc_0021AD6D:
    Push(c, c.ebx);  // 0021AD6D push ebx
    c.eax = c.edi;  // 0021AD6E mov eax, edi
    W32(c.edi + 0x12Cu, 0x4u);  // 0021AD70 mov dword ptr [edi+0x12C], 0x04
    W8(c.edi + 0x7DFu, uint8_t((c.ebx & 0xFF)));  // 0021AD7A mov byte ptr [edi+0x7DF], bl
    W32(c.edi + 0x7C0u, c.ebx);  // 0021AD80 mov [edi+0x7C0], ebx
    CallAt(c, 0x00214C80, 0x0021AD8B);  // 0021AD86 call 0x00214C80
    ua = c.eax; ub = c.ebx;
    c.eax = c.eax - c.ebx;  // 0021AD8B sub eax, ebx
    if (ua == ub) goto loc_0021ADEE;  // 0021AD8D jz 0x0021ADEE
    c.eax = c.eax - 1u;  // 0021AD8F dec eax
    if (c.eax == 0) goto loc_0021ADE0;  // 0021AD90 jz 0x0021ADE0
    c.eax = c.eax - 1u;  // 0021AD92 dec eax
    if (c.eax != 0) goto loc_0021ADA1;  // 0021AD93 jnz 0x0021ADA1
    Push(c, 0x987BB8u);  // 0021AD95 push 0x987BB8
    c.eax = c.edi;  // 0021AD9A mov eax, edi
    CallAt(c, 0x00201A80, 0x0021ADA1);  // 0021AD9C call 0x00201A80
loc_0021ADA1:
    if (R32(c.edi + 0x1390u) == c.ebx) {  // 0021ADA7 jnz 0x0021ADB1
        if (R32(c.edi + 0x7C8u) == c.ebx) goto loc_0021ADDA;  // 0021ADAF jz 0x0021ADDA
    }
    c.ebx = R32(c.edi);  // 0021ADB1 mov ebx, [edi]
    c.esi = c.edi + 0x3C0u;  // 0021ADB3 lea esi, [edi+0x3C0]
    c.ebx = c.ebx + 0x140u;  // 0021ADB9 add ebx, 0x140
    CallAt(c, 0x001FEE70, 0x0021ADC4);  // 0021ADBF call 0x001FEE70
    c.eax = 0u;  // 0021ADC4 xor eax, eax
    W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));  // 0021ADC6 mov word ptr [esi+0x380], ax
    W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));  // 0021ADCD mov word ptr [esi+0x382], ax
    W32(c.edi + 0x7C4u, c.eax);  // 0021ADD4 mov [edi+0x7C4], eax
loc_0021ADDA:
    c.esi = Pop(c);  // 0021ADDA pop esi
    c.eax = 0u;  // 0021ADDB xor eax, eax
    c.ebx = Pop(c);  // 0021ADDD pop ebx
    c.ecx = Pop(c);  // 0021ADDE pop ecx
    return Ret(c);  // 0021ADDF ret
loc_0021ADE0:
    c.esi = 0x987BB8u;  // 0021ADE0 mov esi, 0x987BB8
    c.eax = c.edi;  // 0021ADE5 mov eax, edi
    CallAt(c, 0x00203DE0, 0x0021ADEC);  // 0021ADE7 call 0x00203DE0
    goto loc_0021ADA1;  // 0021ADEC jmp 0x0021ADA1
loc_0021ADEE:
    Push(c, 0x987BB8u);  // 0021ADEE push 0x987BB8
    c.eax = c.edi;  // 0021ADF3 mov eax, edi
    CallAt(c, 0x00201A10, 0x0021ADFA);  // 0021ADF5 call 0x00201A10
    goto loc_0021ADA1;  // 0021ADFA jmp 0x0021ADA1
}

// Actor_Grenade_ClaimBestCover (0021C810): the best cover node from a grenade claimed
void Actor_Grenade_ClaimBestCover(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0021C810 push ebx
    Push(c, c.ebp);  // 0021C811 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0021C812 mov ebp, [esp+0x0C]
    c.eax = R32(c.ebp + 0x818u);  // 0021C816 mov eax, [ebp+0x818]
    ua = c.eax;
    Push(c, c.esi);  // 0021C81E push esi
    Push(c, c.edi);  // 0021C81F push edi
    if (ua == 0) goto loc_0021C995;  // 0021C820 jz 0x0021C995
loc_0021C826:
    c.esi = R32(c.ebp + 0x818u);  // 0021C826 mov esi, [ebp+0x818]
    c.esi = c.esi - 1u;  // 0021C82C dec esi
    c.eax = c.esi;  // 0021C82D mov eax, esi
    W32(c.ebp + 0x818u, c.esi);  // 0021C82F mov [ebp+0x818], esi
    c.esi = R32(c.ebp + c.eax * 4 + 0x7F0u);  // 0021C835 mov esi, [ebp+eax*4+0x7F0]
    Push(c, c.ebp);  // 0021C83C push ebp
    c.eax = c.esi;  // 0021C83D mov eax, esi
    CallAt(c, 0x0021B390, 0x0021C844);  // 0021C83F call 0x0021B390
    if (c.eax != 0) goto loc_0021C99E;  // 0021C846 jnz 0x0021C99E
    c.ebx = R32(c.ebp + 0x4u);  // 0021C84C mov ebx, [ebp+0x04]
    SetLow16(c.eax, uint32_t(R16(c.esi)));  // 0021C84F mov ax, word ptr [esi]
    if ((c.eax & 0xFFFF) != uint32_t(R16(c.ebx + 0x48u))) goto loc_0021C95F;  // 0021C856 jnz 0x0021C95F
    if (uint32_t(R16(c.ebx + 0x48u)) == 0x0u) goto loc_0021C95F;  // 0021C861 jz 0x0021C95F
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x48u)));  // 0021C867 mov ax, word ptr [ebx+0x48]
    ua = (c.eax & 0xFFFF);
    c.edi = R32(0x95F4F4u);  // 0021C86E mov edi, [0x0095F4F4]
    if (ua == 0) goto loc_0021C8E4;  // 0021C874 jz 0x0021C8E4
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_0021C8E4;  // 0021C87A jz 0x0021C8E4
    c.ecx = 0u;  // 0021C87C xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 0021C87E mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 0021C881 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 0021C885 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 0021C886 movzx ecx, cx
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);  // 0021C889 mov ecx, [edi+ecx*4+0x08]
    if (c.ecx == 0) goto loc_0021C8E4;  // 0021C88F jz 0x0021C8E4
    c.edx = R32(c.ecx + 0x10u);  // 0021C891 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 0021C894 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 0021C899 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 0021C89C add eax, edx
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 0021C89E mov [esp+0x14], eax
    if (ua == 0) goto loc_0021C8E4;  // 0021C8A2 jz 0x0021C8E4
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x48u)));  // 0021C8A4 mov ax, word ptr [ebx+0x48]
    if ((c.eax & 0xFFFF) != 0) {  // 0021C8AB jz 0x0021C8B3
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_0021C8B7;  // 0021C8B1 jnz 0x0021C8B7
    }
    c.eax = 0u;  // 0021C8B3 xor eax, eax
    goto loc_0021C8DD;  // 0021C8B5 jmp 0x0021C8DD
loc_0021C8B7:
    c.edx = 0u;  // 0021C8B7 xor edx, edx
    SetLow16(c.edx, (c.eax & 0xFFFF));  // 0021C8B9 mov dx, ax
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);  // 0021C8BC shr dx, 0x09
    c.edx = c.edx - 1u;  // 0021C8C0 dec edx
    c.ecx = (c.edx & 0xFFFF);  // 0021C8C1 movzx ecx, dx
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);  // 0021C8C4 mov ecx, [edi+ecx*4+0x08]
    if (c.ecx == 0) {  // 0021C8CA jnz 0x0021C8D0
        c.eax = 0u;  // 0021C8CC xor eax, eax
        goto loc_0021C8DD;  // 0021C8CE jmp 0x0021C8DD
    }
    c.edx = R32(c.ecx + 0x10u);  // 0021C8D0 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 0021C8D3 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 0021C8D8 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 0021C8DB add eax, edx
loc_0021C8DD:
    c.edx = c.eax;  // 0021C8DD mov edx, eax
    CallAt(c, 0x002BA1C0, 0x0021C8E4);  // 0021C8DF call 0x002BA1C0
loc_0021C8E4:
    W16(c.ebx + 0x48u, uint16_t(0x0u));  // 0021C8E4 mov word ptr [ebx+0x48], 0x00
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x48u)));  // 0021C8EA mov ax, word ptr [ebx+0x48]
    if ((c.eax & 0xFFFF) == 0) goto loc_0021C95F;  // 0021C8F1 jz 0x0021C95F
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_0021C95F;  // 0021C8F7 jz 0x0021C95F
    c.ecx = 0u;  // 0021C8F9 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 0021C8FB mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 0021C8FE shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 0021C902 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 0021C903 movzx ecx, cx
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);  // 0021C906 mov ecx, [edi+ecx*4+0x08]
    if (c.ecx == 0) goto loc_0021C95F;  // 0021C90C jz 0x0021C95F
    c.edx = R32(c.ecx + 0x10u);  // 0021C90E mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 0021C911 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 0021C916 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 0021C919 add eax, edx
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 0021C91B mov [esp+0x14], eax
    if (ua == 0) goto loc_0021C95F;  // 0021C91F jz 0x0021C95F
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x48u)));  // 0021C921 mov ax, word ptr [ebx+0x48]
    if ((c.eax & 0xFFFF) != 0) {  // 0021C928 jz 0x0021C930
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_0021C934;  // 0021C92E jnz 0x0021C934
    }
    c.ecx = 0u;  // 0021C930 xor ecx, ecx
    goto loc_0021C958;  // 0021C932 jmp 0x0021C958
loc_0021C934:
    c.edx = 0u;  // 0021C934 xor edx, edx
    SetLow16(c.edx, (c.eax & 0xFFFF));  // 0021C936 mov dx, ax
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);  // 0021C939 shr dx, 0x09
    c.edx = c.edx - 1u;  // 0021C93D dec edx
    c.ecx = (c.edx & 0xFFFF);  // 0021C93E movzx ecx, dx
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);  // 0021C941 mov ecx, [edi+ecx*4+0x08]
    if (c.ecx == 0) goto loc_0021C958;  // 0021C947 jz 0x0021C958
    c.edx = R32(c.ecx + 0x10u);  // 0021C949 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 0021C94C and eax, 0x1FF
    c.eax = c.eax << 7u;  // 0021C951 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 0021C954 add eax, edx
    c.ecx = c.eax;  // 0021C956 mov ecx, eax
loc_0021C958:
    c.eax = c.ebx;  // 0021C958 mov eax, ebx
    CallAt(c, 0x002BA360, 0x0021C95F);  // 0021C95A call 0x002BA360
loc_0021C95F:
    c.eax = R32(c.ebp + 0x4u);  // 0021C95F mov eax, [ebp+0x04]
    if (R32(c.esi + 0x4u) != c.eax) {  // 0021C965 jz 0x0021C97B
        c.edx = R32(c.eax + 0x4u);  // 0021C967 mov edx, [eax+0x04]
        c.ecx = R32(0x98540Cu);  // 0021C96A mov ecx, [0x0098540C]
        if (int32_t(c.ecx) <= int32_t(R32(c.esi + c.edx * 4 + 0x8u))) goto loc_0021C987;  // 0021C974 jle 0x0021C987
        if (int32_t(c.ecx) <= int32_t(R32(c.esi + 0x8u))) goto loc_0021C987;  // 0021C979 jle 0x0021C987
    }
    c.eax = R32(c.eax + 0x4u);  // 0021C97B mov eax, [eax+0x04]
    Push(c, c.eax);  // 0021C97E push eax
    CallAt(c, 0x002BA0D0, 0x0021C984);  // 0021C97F call 0x002BA0D0
    c.esp = c.esp + 0x4u;  // 0021C984 add esp, 0x04
loc_0021C987:
    c.eax = R32(c.ebp + 0x818u);  // 0021C987 mov eax, [ebp+0x818]
    if (c.eax != 0) goto loc_0021C826;  // 0021C98F jnz 0x0021C826
loc_0021C995:
    c.edi = Pop(c);  // 0021C995 pop edi
    c.esi = Pop(c);  // 0021C996 pop esi
    c.ebp = Pop(c);  // 0021C997 pop ebp
    c.eax = 0u;  // 0021C998 xor eax, eax
    c.ebx = Pop(c);  // 0021C99A pop ebx
    return Ret(c, 0x4);  // 0021C99B ret 0x04
loc_0021C99E:
    c.edx = R32(c.ebp + 0x4u);  // 0021C99E mov edx, [ebp+0x04]
    c.ecx = 0u;  // 0021C9A1 xor ecx, ecx
    SetLow16(c.ecx, uint32_t(R16(c.esi)));  // 0021C9A3 mov cx, word ptr [esi]
    Push(c, c.ecx);  // 0021C9A6 push ecx
    Push(c, c.edx);  // 0021C9A7 push edx
    CallAt(c, 0x00200960, 0x0021C9AD);  // 0021C9A8 call 0x00200960
    c.edi = Pop(c);  // 0021C9AD pop edi
    c.esi = Pop(c);  // 0021C9AE pop esi
    W32(c.ebp + 0x818u, 0x0u);  // 0021C9AF mov dword ptr [ebp+0x818], 0x00
    c.ebp = Pop(c);  // 0021C9B9 pop ebp
    c.eax = 0x1u;  // 0021C9BA mov eax, 0x01
    c.ebx = Pop(c);  // 0021C9BF pop ebx
    return Ret(c, 0x4);  // 0021C9C0 ret 0x04
}

// Actor_Cover_FindBetterCover (0021D590): a better cover node than the actor's (in: ECX, EAX)
void Actor_Cover_FindBetterCover(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0021D590 push ecx
    Push(c, c.ebx);  // 0021D591 push ebx
    c.ebx = c.eax;  // 0021D592 mov ebx, eax
    c.ecx = R32(c.ebx + 0x4u);  // 0021D594 mov ecx, [ebx+0x04]
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x48u)));  // 0021D597 mov ax, word ptr [ecx+0x48]
    ua = (c.eax & 0xFFFF);
    Push(c, c.esi);  // 0021D59E push esi
    if (ua == 0) goto loc_0021D6CD;  // 0021D59F jz 0x0021D6CD
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_0021D6CD;  // 0021D5A9 jz 0x0021D6CD
    c.esi = R32(0x95F4F4u);  // 0021D5AF mov esi, [0x0095F4F4]
    c.edx = 0u;  // 0021D5B5 xor edx, edx
    SetLow16(c.edx, (c.eax & 0xFFFF));  // 0021D5B7 mov dx, ax
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);  // 0021D5BA shr dx, 0x09
    c.edx = c.edx - 1u;  // 0021D5BE dec edx
    c.edx = (c.edx & 0xFFFF);  // 0021D5BF movzx edx, dx
    c.edx = R32(c.esi + c.edx * 4 + 0x8u);  // 0021D5C2 mov edx, [esi+edx*4+0x08]
    if (c.edx == 0) goto loc_0021D6CD;  // 0021D5C8 jz 0x0021D6CD
    c.esi = R32(c.edx + 0x10u);  // 0021D5CE mov esi, [edx+0x10]
    c.eax = c.eax & 0x1FFu;  // 0021D5D1 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 0021D5D6 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 0021D5D9 add eax, esi
    ua = c.eax;
    W32(c.esp + 0x8u, c.eax);  // 0021D5DB mov [esp+0x08], eax
    if (ua == 0) goto loc_0021D6CD;  // 0021D5DF jz 0x0021D6CD
    c.eax = R32(c.ebx + 0x8u);  // 0021D5E5 mov eax, [ebx+0x08]
    if (R32(c.ebx + 0xA4u) != c.eax) goto loc_0021D6CD;  // 0021D5EE jnz 0x0021D6CD
    if (c.eax != 0x1u) goto loc_0021D6CD;  // 0021D5F7 jnz 0x0021D6CD
    c.eax = R32(c.ecx + 0x3Cu);  // 0021D5FD mov eax, [ecx+0x3C]
    if (c.eax == 0) goto loc_0021D6CD;  // 0021D602 jz 0x0021D6CD
    c.eax = R32(c.ecx + 0x18u);  // 0021D608 mov eax, [ecx+0x18]
    Push(c, c.edi);  // 0021D60B push edi
    SetLow16(c.edi, uint32_t(R16(c.ecx + 0x48u)));  // 0021D60C mov di, word ptr [ecx+0x48]
    Push(c, 0x201640u);  // 0021D610 push 0x201640
    Push(c, 0x201F60u);  // 0021D615 push 0x201F60
    Push(c, 0x42A00000u);  // 0021D61A push 0x42A00000
    Push(c, c.eax);  // 0021D61F push eax
    c.ecx = c.ecx + 0xCu;  // 0021D620 add ecx, 0x0C
    Push(c, c.ecx);  // 0021D623 push ecx
    c.eax = 0x1FFCu;  // 0021D624 mov eax, 0x1FFC
    CallAt(c, 0x001FFE10, 0x0021D62E);  // 0021D629 call 0x001FFE10
    c.eax = R32(c.ebx + 0x818u);  // 0021D62E mov eax, [ebx+0x818]
    if (c.eax == 0) goto loc_0021D65C;  // 0021D636 jz 0x0021D65C
    c.eax = 0u;  // 0021D638 xor eax, eax
    c.ecx = c.ebx;  // 0021D63A mov ecx, ebx
    CallAt(c, 0x0021C9D0, 0x0021D641);  // 0021D63C call 0x0021C9D0
    if (c.eax != 0) goto loc_0021D65C;  // 0021D643 jnz 0x0021D65C
loc_0021D645:
    c.eax = R32(c.ebx + 0x818u);  // 0021D645 mov eax, [ebx+0x818]
    if (c.eax == 0) goto loc_0021D65C;  // 0021D64D jz 0x0021D65C
    c.eax = 0u;  // 0021D64F xor eax, eax
    c.ecx = c.ebx;  // 0021D651 mov ecx, ebx
    CallAt(c, 0x0021C9D0, 0x0021D658);  // 0021D653 call 0x0021C9D0
    if (c.eax == 0) goto loc_0021D645;  // 0021D65A jz 0x0021D645
loc_0021D65C:
    c.esi = R32(c.ebx + 0x4u);  // 0021D65C mov esi, [ebx+0x04]
    ua = uint32_t(R16(c.esi + 0x48u)); ub = (c.edi & 0xFFFF);
    c.eax = c.esi + 0x48u;  // 0021D663 lea eax, [esi+0x48]
    c.edi = Pop(c);  // 0021D666 pop edi
    if (ua == ub) goto loc_0021D6A7;  // 0021D667 jz 0x0021D6A7
    Push(c, 0x1u);  // 0021D669 push 0x01
    Push(c, 0x0u);  // 0021D66B push 0x00
    Push(c, 0x0u);  // 0021D66D push 0x00
    CallAt(c, 0x002BA010, 0x0021D674);  // 0021D66F call 0x002BA010
    Push(c, c.eax);  // 0021D674 push eax
    CallAt(c, 0x00219E60, 0x0021D67A);  // 0021D675 call 0x00219E60
    if (c.eax == 0) goto loc_0021D69E;  // 0021D67C jz 0x0021D69E
    W32(c.ebx + 0x28u, 0x64u);  // 0021D67E mov dword ptr [ebx+0x28], 0x64
    c.ecx = R32(0x98540Cu);  // 0021D685 mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 0021D68B inc ecx
    W32(c.ebx + 0x2Cu, c.ecx);  // 0021D68C mov [ebx+0x2C], ecx
    c.edx = R32(0x98540Cu);  // 0021D68F mov edx, [0x0098540C]
    c.edx = c.edx + 0x1F5u;  // 0021D695 add edx, 0x1F5
    W32(c.ebx + 0x34u, c.edx);  // 0021D69B mov [ebx+0x34], edx
loc_0021D69E:
    c.esi = Pop(c);  // 0021D69E pop esi
    c.eax = 0x1u;  // 0021D69F mov eax, 0x01
    c.ebx = Pop(c);  // 0021D6A4 pop ebx
    c.ecx = Pop(c);  // 0021D6A5 pop ecx
    return Ret(c);  // 0021D6A6 ret
loc_0021D6A7:
    CallAt(c, 0x002BA010, 0x0021D6AC);  // 0021D6A7 call 0x002BA010
    c.ecx = R32(c.esi + 0x3Cu);  // 0021D6AC mov ecx, [esi+0x3C]
    Push(c, c.eax);  // 0021D6AF push eax
    c.esi = c.ebx;  // 0021D6B0 mov esi, ebx
    CallAt(c, 0x00204610, 0x0021D6B7);  // 0021D6B2 call 0x00204610
    c.eax = R32(c.ebx + 0x820u);  // 0021D6B7 mov eax, [ebx+0x820]
    if (c.eax != 0) goto loc_0021D69E;  // 0021D6BF jnz 0x0021D69E
    c.esi = 0x2u;  // 0021D6C1 mov esi, 0x02
    c.eax = c.ebx;  // 0021D6C6 mov eax, ebx
    CallAt(c, 0x00200110, 0x0021D6CD);  // 0021D6C8 call 0x00200110
loc_0021D6CD:
    c.esi = Pop(c);  // 0021D6CD pop esi
    c.eax = 0u;  // 0021D6CE xor eax, eax
    c.ebx = Pop(c);  // 0021D6D0 pop ebx
    c.ecx = Pop(c);  // 0021D6D1 pop ecx
    return Ret(c);  // 0021D6D2 ret
}

// Actor_Exposed_ReacquirePathTrim (0021F920): exposed state: combat when it can, else the path trimmed from the eye
// and walked or run (in: EDI)
void Actor_Exposed_ReacquirePathTrim(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = c.edi;  // 0021F920 mov eax, edi
    CallAt(c, 0x0021E7C0, 0x0021F927);  // 0021F922 call 0x0021E7C0
    if ((c.eax & 0xFF) != 0) goto loc_0021F9C9;  // 0021F929 jnz 0x0021F9C9
    Push(c, c.esi);  // 0021F92F push esi
    c.esi = c.edi;  // 0021F930 mov esi, edi
    CallAt(c, 0x0020D110, 0x0021F937);  // 0021F932 call 0x0020D110
    if (c.eax != 0) goto loc_0021F9C8;  // 0021F939 jnz 0x0021F9C8
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) <= int16_t((c.eax & 0xFFFF))) goto loc_0021F9AE;  // 0021F946 jle 0x0021F9AE
    Push(c, c.eax);  // 0021F948 push eax
    c.eax = c.edi;  // 0021F949 mov eax, edi
    W32(c.edi + 0x12Cu, 0x4u);  // 0021F94B mov dword ptr [edi+0x12C], 0x04
    CallAt(c, 0x00214C80, 0x0021F95A);  // 0021F955 call 0x00214C80
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0021F95A sub eax, 0x00
    if (ua == ub) goto loc_0021F9A0;  // 0021F95D jz 0x0021F9A0
    c.eax = c.eax - 1u;  // 0021F95F dec eax
    if (c.eax == 0) goto loc_0021F992;  // 0021F960 jz 0x0021F992
    c.eax = c.eax - 1u;  // 0021F962 dec eax
    if (c.eax != 0) goto loc_0021F971;  // 0021F963 jnz 0x0021F971
    Push(c, 0x987BB8u);  // 0021F965 push 0x987BB8
    c.eax = c.edi;  // 0021F96A mov eax, edi
    CallAt(c, 0x00201A80, 0x0021F971);  // 0021F96C call 0x00201A80
loc_0021F971:
    W32(c.edi + 0x28u, 0xD3u);  // 0021F971 mov dword ptr [edi+0x28], 0xD3
    c.eax = R32(0x98540Cu);  // 0021F978 mov eax, [0x0098540C]
    c.eax = c.eax + 1u;  // 0021F97D inc eax
    W32(c.edi + 0x2Cu, c.eax);  // 0021F97E mov [edi+0x2C], eax
    c.ecx = R32(0x98540Cu);  // 0021F981 mov ecx, [0x0098540C]
    c.ecx = c.ecx + 0x1F5u;  // 0021F987 add ecx, 0x1F5
    W32(c.edi + 0x34u, c.ecx);  // 0021F98D mov [edi+0x34], ecx
    c.esi = Pop(c);  // 0021F990 pop esi
    return Ret(c);  // 0021F991 ret
loc_0021F992:
    c.esi = 0x987BB8u;  // 0021F992 mov esi, 0x987BB8
    c.eax = c.edi;  // 0021F997 mov eax, edi
    CallAt(c, 0x00203DE0, 0x0021F99E);  // 0021F999 call 0x00203DE0
    goto loc_0021F971;  // 0021F99E jmp 0x0021F971
loc_0021F9A0:
    Push(c, 0x987BB8u);  // 0021F9A0 push 0x987BB8
    c.eax = c.edi;  // 0021F9A5 mov eax, edi
    CallAt(c, 0x00201A10, 0x0021F9AC);  // 0021F9A7 call 0x00201A10
    goto loc_0021F971;  // 0021F9AC jmp 0x0021F971
loc_0021F9AE:
    W32(c.edi + 0x28u, R32(c.edi + 0x28u) + 1u);  // 0021F9AE inc [edi+0x28]
    c.edx = R32(0x98540Cu);  // 0021F9B1 mov edx, [0x0098540C]
    c.edx = c.edx + 1u;  // 0021F9B7 inc edx
    W32(c.edi + 0x2Cu, c.edx);  // 0021F9B8 mov [edi+0x2C], edx
    c.eax = R32(0x98540Cu);  // 0021F9BB mov eax, [0x0098540C]
    c.eax = c.eax + 0x1F5u;  // 0021F9C0 add eax, 0x1F5
    W32(c.edi + 0x34u, c.eax);  // 0021F9C5 mov [edi+0x34], eax
loc_0021F9C8:
    c.esi = Pop(c);  // 0021F9C8 pop esi
loc_0021F9C9:
    return Ret(c);  // 0021F9C9 ret
}

// Path_InitAfterLoad (002C0B80): the path data (esi) relocated after its load (0x2B9870) with the path loading flags
// set; 0 when g_connectpaths is set or the node table (+0x194) is missing or not version 9; else each of its entries
// rebased onto its data (+0x18 pointers, +0x1C base), 1 (in: ESI, EDI)
void Path_InitAfterLoad(X86Context& c) {
    c.ecx = c.esi;  // 002C0B80 mov ecx, esi
    CallAt(c, 0x002B9870, 0x002C0B87);  // 002C0B82 call 0x002B9870
    Push(c, 0x0u);  // 002C0B87 push 0x00
    Push(c, 0x82E098u);  // 002C0B89 push 0x82E098
    Push(c, 0x833A4Cu);  // 002C0B8E push 0x833A4C
    W8(0x986015u, uint8_t(0x0u));  // 002C0B93 mov byte ptr [0x00986015], 0x00
    W8(0x986014u, uint8_t(0x1u));  // 002C0B9A mov byte ptr [0x00986014], 0x01
    W8(0x986016u, uint8_t(0x0u));  // 002C0BA1 mov byte ptr [0x00986016], 0x00
    CallAt(c, 0x0029C2D0, 0x002C0BAD);  // 002C0BA8 call 0x0029C2D0
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 002C0BAD movss xmm0, dword ptr [eax+0x1C]
    c.esp = c.esp + 0xCu;  // 002C0BB2 add esp, 0x0C
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002C0BBC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C0BD1;  // 002C0BC0 jp 0x002C0BD1
    c.ecx = R32(c.esi + 0x194u);  // 002C0BC2 mov ecx, [esi+0x194]
    if (c.ecx == 0) goto loc_002C0BD1;  // 002C0BCA jz 0x002C0BD1
    if (R32(c.ecx) == 0x9u) goto loc_002C0BD4;  // 002C0BCF jz 0x002C0BD4
loc_002C0BD1:
    SetLow8(c.eax, 0u);  // 002C0BD1 xor al, al
    return Ret(c);  // 002C0BD3 ret
loc_002C0BD4:
    c.edx = R32(c.ecx + 0xCu);  // 002C0BD4 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 002C0BD7 xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_002C0C05;  // 002C0BDB jle 0x002C0C05
    Push(c, c.edi);  // 002C0BDD push edi
    // 002C0BDE mov edi, edi (filler)
loc_002C0BE0:
    c.ecx = R32(c.esi + 0x194u);  // 002C0BE0 mov ecx, [esi+0x194]
    c.edx = R32(c.ecx + 0x18u);  // 002C0BE6 mov edx, [ecx+0x18]
    c.ecx = R32(c.ecx + 0x1Cu);  // 002C0BE9 mov ecx, [ecx+0x1C]
    c.edi = R32(c.edx + c.eax * 4);  // 002C0BEC mov edi, [edx+eax*4]
    c.edx = c.edx + c.eax * 4;  // 002C0BEF lea edx, [edx+eax*4]
    c.edi = c.edi + c.ecx;  // 002C0BF2 add edi, ecx
    W32(c.edx, c.edi);  // 002C0BF4 mov [edx], edi
    c.edx = R32(c.esi + 0x194u);  // 002C0BF6 mov edx, [esi+0x194]
    c.ecx = R32(c.edx + 0xCu);  // 002C0BFC mov ecx, [edx+0x0C]
    c.eax = c.eax + 1u;  // 002C0BFF inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002C0BE0;  // 002C0C02 jl 0x002C0BE0
    c.edi = Pop(c);  // 002C0C04 pop edi
loc_002C0C05:
    W8(0x986014u, uint8_t(0x0u));  // 002C0C05 mov byte ptr [0x00986014], 0x00
    SetLow8(c.eax, 0x1u);  // 002C0C0C mov al, 0x01
    return Ret(c);  // 002C0C0E ret
}

// PathNode_ResolveAllAnimScripts (002C5FF0): every path node's anim script names resolved (in: EDI)
void PathNode_ResolveAllAnimScripts(X86Context& c) {
    c.eax = R32(c.edi + 0x194u);  // 002C5FF0 mov eax, [edi+0x194]
    if (c.eax == 0) goto loc_002C6029;  // 002C5FF8 jz 0x002C6029
    c.ecx = R32(c.eax + 0xCu);  // 002C5FFA mov ecx, [eax+0x0C]
    Push(c, c.esi);  // 002C5FFD push esi
    c.esi = 0u;  // 002C5FFE xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_002C6028;  // 002C6002 jle 0x002C6028
    Push(c, c.ebx);  // 002C6004 push ebx
    c.ebx = c.edi + 0x8u;  // 002C6005 lea ebx, [edi+0x08]
loc_002C6008:
    if (R32(c.ebx) != 0x0u) {  // 002C600B jz 0x002C6016
        c.ecx = c.esi;  // 002C600D mov ecx, esi
        c.eax = c.edi;  // 002C600F mov eax, edi
        CallAt(c, 0x002C0950, 0x002C6016);  // 002C6011 call 0x002C0950
    }
    c.eax = R32(c.edi + 0x194u);  // 002C6016 mov eax, [edi+0x194]
    c.ecx = R32(c.eax + 0xCu);  // 002C601C mov ecx, [eax+0x0C]
    c.esi = c.esi + 1u;  // 002C601F inc esi
    c.ebx = c.ebx + 0x4u;  // 002C6020 add ebx, 0x04
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_002C6008;  // 002C6025 jl 0x002C6008
    c.ebx = Pop(c);  // 002C6027 pop ebx
loc_002C6028:
    c.esi = Pop(c);  // 002C6028 pop esi
loc_002C6029:
    return Ret(c);  // 002C6029 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(001FFDE0) { decomp::exact::Actor_ResetPath(ctx); }
DECOMP_FUNC(00200300) { decomp::exact::Actor_FindSlotIndex(ctx); }
DECOMP_FUNC(00200330) { decomp::exact::Actor_FindSlotIndex_00200330(ctx); }
DECOMP_FUNC(00200E20) { decomp::exact::Path_CrossesBadPlace(ctx); }
DECOMP_FUNC(00200E90) { decomp::exact::Path_TrimAtGoal(ctx); }
DECOMP_FUNC(00201380) { decomp::exact::Actor_Exposed_StartReacquire(ctx); }
DECOMP_FUNC(00201430) { decomp::exact::Actor_Cover_NodeClaimRevoked(ctx); }
DECOMP_FUNC(002014A0) { decomp::exact::Actor_Cover_Pain(ctx); }
DECOMP_FUNC(00201990) { decomp::exact::Actor_AnimCustom_Start(ctx); }
DECOMP_FUNC(00201E00) { decomp::exact::BadPlace_ClearCrossingPaths(ctx); }
DECOMP_FUNC(00201E70) { decomp::exact::Actor_ReleaseNodeClaim(ctx); }
DECOMP_FUNC(00202A10) { decomp::exact::Actor_StateTouch(ctx); }
DECOMP_FUNC(00202A50) { decomp::exact::Actor_StateTouch_00202A50(ctx); }
DECOMP_FUNC(00202AE0) { decomp::exact::Actor_Exposed_NodeClaimRevoked(ctx); }
DECOMP_FUNC(00202BA0) { decomp::exact::Actor_EventAttacked(ctx); }
DECOMP_FUNC(00202CE0) { decomp::exact::Actor_MoveToFreeNodeNear(ctx); }
DECOMP_FUNC(002031E0) { decomp::exact::Actor_FreeAllCorpses(ctx); }
DECOMP_FUNC(00203240) { decomp::exact::List_AppendNew(ctx); }
DECOMP_FUNC(00204610) { decomp::exact::Actor_UpdateCoverValidity(ctx); }
DECOMP_FUNC(00205B20) { decomp::exact::BadPlace_Alloc(ctx); }
DECOMP_FUNC(0020FD20) { decomp::exact::Actor_MeleeAttack(ctx); }
DECOMP_FUNC(002117C0) { decomp::exact::Actor_CheckGrenadeThrow(ctx); }
DECOMP_FUNC(00218EE0) { decomp::exact::Path_StartAwayFromGrenadeInsidePlanes(ctx); }
DECOMP_FUNC(0021AC70) { decomp::exact::Actor_Grenade_TakeCover(ctx); }
DECOMP_FUNC(0021C810) { decomp::exact::Actor_Grenade_ClaimBestCover(ctx); }
DECOMP_FUNC(0021D590) { decomp::exact::Actor_Cover_FindBetterCover(ctx); }
DECOMP_FUNC(0021F920) { decomp::exact::Actor_Exposed_ReacquirePathTrim(ctx); }
DECOMP_FUNC(002C0B80) { decomp::exact::Path_InitAfterLoad(ctx); }
DECOMP_FUNC(002C5FF0) { decomp::exact::PathNode_ResolveAllAnimScripts(ctx); }
