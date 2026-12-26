// effects/fx: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// FxSystem_UpdateSortKey (00094FC0)
// a system's (ecx) sort key (+0x50): the nearest of its emitters' depths (+0xb8, from 0x7c5004) truncated and held
// to 0..0xffffff in the low bits, its definition's priority (+0x68, made positive) in the top seven, and bit 24 set
// unless the system has flag 2 of +0x4e
void FxSystem_UpdateSortKey(X86Context& c) {
    c.eax = R32(c.ecx + 0x54u);  // 00094FC0 mov eax, [ecx+0x54]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x5Au)))));  // 00094FC3 movsx edx, word ptr [ecx+0x5A]
    LoadSS(c, 1, R32(0x7C5004u));  // 00094FC7 movss xmm1, dword ptr [0x007C5004]
    Push(c, c.esi);  // 00094FCF push esi
    c.esi = c.eax;  // 00094FD0 mov esi, eax
    c.esi = c.esi + c.edx * 4;  // 00094FD2 lea esi, [esi+edx*4]
    if (c.eax == c.esi) goto loc_00094FFD;  // 00094FD7 jz 0x00094FFD
    // 00094FD9 lea esp, [esp] (filler)
loc_00094FE0:
    c.edx = R32(c.eax);  // 00094FE0 mov edx, [eax]
    if (c.edx == 0) goto loc_00094FF6;  // 00094FE4 jz 0x00094FF6
    LoadSS(c, 0, R32(c.edx + 0xB8u));  // 00094FE6 movss xmm0, dword ptr [edx+0xB8]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00094FF6;  // 00094FF1 jbe 0x00094FF6
    c.xmm[1] = c.xmm[0];  // 00094FF3 movaps xmm1, xmm0
loc_00094FF6:
    c.eax = c.eax + 0x4u;  // 00094FF6 add eax, 0x04
    if (c.eax != c.esi) goto loc_00094FE0;  // 00094FFB jnz 0x00094FE0
loc_00094FFD:
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00094FFD cvttss2si eax, xmm1
    if (int32_t(c.eax) < 0) {  // 00095003 jnl 0x00095009
        c.eax = 0u;  // 00095005 xor eax, eax
        goto loc_00095015;  // 00095007 jmp 0x00095015
    }
    if (int32_t(c.eax) < int32_t(0xFFFFFFu)) goto loc_00095015;  // 0009500E jl 0x00095015
    c.eax = 0xFFFFFFu;  // 00095010 mov eax, 0xFFFFFF
loc_00095015:
    c.edx = R32(c.ecx + 0x50u);  // 00095015 mov edx, [ecx+0x50]
    c.edx = c.edx ^ c.eax;  // 00095018 xor edx, eax
    c.eax = R32(c.ecx + 0x50u);  // 0009501A mov eax, [ecx+0x50]
    c.edx = c.edx & 0xFFFFFFu;  // 0009501D and edx, 0xFFFFFF
    c.eax = c.eax ^ c.edx;  // 00095023 xor eax, edx
    W32(c.ecx + 0x50u, c.eax);  // 00095025 mov [ecx+0x50], eax
    c.esi = c.eax;  // 00095028 mov esi, eax
    c.eax = R32(c.ecx + 0x48u);  // 0009502A mov eax, [ecx+0x48]
    c.eax = R32(c.eax + 0x68u);  // 0009502D mov eax, [eax+0x68]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00095030 cdq
    c.eax = c.eax ^ c.edx;  // 00095031 xor eax, edx
    c.eax = c.eax - c.edx;  // 00095033 sub eax, edx
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x4Eu)))));  // 00095035 movsx edx, word ptr [ecx+0x4E]
    c.eax = c.eax << 25u;  // 00095039 shl eax, 0x19
    c.esi = c.esi & 0xFFFFFFu;  // 0009503C and esi, 0xFFFFFF
    c.edx = c.edx << 23u;  // 00095042 shl edx, 0x17
    c.eax = c.eax | c.esi;  // 00095045 or eax, esi
    c.edx = ~c.edx;  // 00095047 not edx
    c.eax = c.eax & 0xFEFFFFFFu;  // 00095049 and eax, 0xFEFFFFFF
    c.edx = c.edx & 0x1000000u;  // 0009504E and edx, 0x1000000
    c.eax = c.eax | c.edx;  // 00095054 or eax, edx
    W32(c.ecx + 0x50u, c.eax);  // 00095056 mov [ecx+0x50], eax
    c.esi = Pop(c);  // 00095059 pop esi
    return Ret(c);  // 0009505A ret
}

// apsActionLife_Apply (000A0970)
// a life action: each particle from `begin` to `end` (the stride the data's +0x88) whose age (byte +0x95) is past
// its life (byte +0x96) is killed (0x971d0), after spawning its death effects (0x9c9e0 on the spawner 0x909f10,
// with its spawn data, byte +0x91 when the data has flag 0x20 of +0x84) when the spawner has any (+8). The stride
// is kept in the data argument's own stack slot, and the life's offset in the first argument's.
void apsActionLife_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 000A0970 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 000A0971 mov ebx, [esp+0x10]
    c.ecx = R32(c.ebx + 0x88u);  // 000A0975 mov ecx, [ebx+0x88]
    c.edx = uint32_t(R8(c.ebx + 0x95u));  // 000A097B movzx edx, byte ptr [ebx+0x95]
    c.eax = uint32_t(R8(c.ebx + 0x96u));  // 000A0982 movzx eax, byte ptr [ebx+0x96]
    Push(c, c.ebp);  // 000A0989 push ebp
    Push(c, c.esi);  // 000A098A push esi
    c.ebp = 0u;  // 000A098B xor ebp, ebp
    ua = uint32_t(R8(c.ebx + 0x84u)); ub = 0x20u;
    Push(c, c.edi);  // 000A0994 push edi
    W32(c.esp + 0x1Cu, c.ecx);  // 000A0995 mov [esp+0x1C], ecx
    if ((ua & ub) != 0) {  // 000A0999 jz 0x000A09A2
        c.ebp = uint32_t(R8(c.ebx + 0x91u));  // 000A099B movzx ebp, byte ptr [ebx+0x91]
    }
    c.esi = R32(0x909F10u);  // 000A09A2 mov esi, [0x00909F10]
    c.edi = R32(c.esi + 0x8u);  // 000A09A8 mov edi, [esi+0x08]
    c.esi = R32(c.esp + 0x14u);  // 000A09AB mov esi, [esp+0x14]
    ua = c.edi;
    c.edi = R32(c.esp + 0x18u);  // 000A09B1 mov edi, [esp+0x18]
    if (ua == 0) goto loc_000A0A03;  // 000A09B5 jz 0x000A0A03
    if (c.esi == c.edi) goto loc_000A0A32;  // 000A09B9 jz 0x000A0A32
    c.edx = c.edx - c.eax;  // 000A09BB sub edx, eax
    c.edi = c.eax + c.esi * 1;  // 000A09BD lea edi, [eax+esi*1]
    W32(c.esp + 0x14u, c.edx);  // 000A09C0 mov [esp+0x14], edx
    c.ebp = c.ebp - c.eax;  // 000A09C4 sub ebp, eax
loc_000A09C6:
    LoadSS(c, 0, R32(c.edx + c.edi * 1));  // 000A09C6 movss xmm0, dword ptr [edx+edi*1]
    if (c.xmm[0].f[0] > F(c.edi)) {  // 000A09CE jbe 0x000A09F0
        c.ecx = R32(0x909F10u);  // 000A09D0 mov ecx, [0x00909F10]
        Push(c, c.esi);  // 000A09D6 push esi
        c.eax = c.edi + c.ebp * 1;  // 000A09D7 lea eax, [edi+ebp*1]
        Push(c, c.eax);  // 000A09DA push eax
        CallAt(c, 0x0009C9E0, 0x000A09E0);  // 000A09DB call 0x0009C9E0
        Push(c, c.esi);  // 000A09E0 push esi
        c.ecx = c.ebx;  // 000A09E1 mov ecx, ebx
        CallAt(c, 0x000971D0, 0x000A09E8);  // 000A09E3 call 0x000971D0
        c.ecx = R32(c.esp + 0x1Cu);  // 000A09E8 mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x14u);  // 000A09EC mov edx, [esp+0x14]
    }
    c.eax = R32(c.esp + 0x18u);  // 000A09F0 mov eax, [esp+0x18]
    c.esi = c.esi + c.ecx;  // 000A09F4 add esi, ecx
    c.edi = c.edi + c.ecx;  // 000A09F6 add edi, ecx
    if (c.esi != c.eax) goto loc_000A09C6;  // 000A09FA jnz 0x000A09C6
    c.edi = Pop(c);  // 000A09FC pop edi
    c.esi = Pop(c);  // 000A09FD pop esi
    c.ebp = Pop(c);  // 000A09FE pop ebp
    c.ebx = Pop(c);  // 000A09FF pop ebx
    return Ret(c, 0x18);  // 000A0A00 ret 0x18
loc_000A0A03:
    if (c.esi == c.edi) goto loc_000A0A32;  // 000A0A05 jz 0x000A0A32
    c.ebp = c.edx;  // 000A0A07 mov ebp, edx
    c.edi = c.eax + c.esi * 1;  // 000A0A09 lea edi, [eax+esi*1]
    c.ebp = c.ebp - c.eax;  // 000A0A0C sub ebp, eax
    // 000A0A0E mov edi, edi (filler)
loc_000A0A10:
    LoadSS(c, 0, R32(c.edi + c.ebp * 1));  // 000A0A10 movss xmm0, dword ptr [edi+ebp*1]
    if (c.xmm[0].f[0] > F(c.edi)) {  // 000A0A18 jbe 0x000A0A26
        Push(c, c.esi);  // 000A0A1A push esi
        c.ecx = c.ebx;  // 000A0A1B mov ecx, ebx
        CallAt(c, 0x000971D0, 0x000A0A22);  // 000A0A1D call 0x000971D0
        c.ecx = R32(c.esp + 0x1Cu);  // 000A0A22 mov ecx, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x18u);  // 000A0A26 mov eax, [esp+0x18]
    c.esi = c.esi + c.ecx;  // 000A0A2A add esi, ecx
    c.edi = c.edi + c.ecx;  // 000A0A2C add edi, ecx
    if (c.esi != c.eax) goto loc_000A0A10;  // 000A0A30 jnz 0x000A0A10
loc_000A0A32:
    c.edi = Pop(c);  // 000A0A32 pop edi
    c.esi = Pop(c);  // 000A0A33 pop esi
    c.ebp = Pop(c);  // 000A0A34 pop ebp
    c.ebx = Pop(c);  // 000A0A35 pop ebx
    return Ret(c, 0x18);  // 000A0A36 ret 0x18
}

// apsActionRandomFadeInOut_Apply (000A10A0)
// a random fade-in-out action (ecx: its params +4 → +8 the fade-in point, +0xc the fade-out point): like the
// alpha fade-in-out, with each particle's own alpha (byte +0x98)
void apsActionRandomFadeInOut_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 000A10A0 sub esp, 0x08
    c.eax = R32(c.ecx + 0x4u);  // 000A10A3 mov eax, [ecx+0x04]
    LoadSS(c, 7, R32(c.eax + 0x8u));  // 000A10A6 movss xmm7, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 000A10AB movss xmm0, dword ptr [eax+0x0C]
    c.eax = R32(c.esp + 0x14u);  // 000A10B0 mov eax, [esp+0x14]
    LoadSS(c, 4, R32(0x83EB20u));  // 000A10B4 movss xmm4, dword ptr [0x0083EB20]
    c.ecx = R32(c.esp + 0x10u);  // 000A10BC mov ecx, [esp+0x10]
    c.edx = uint32_t(R8(c.eax + 0x96u));  // 000A10C0 movzx edx, byte ptr [eax+0x96]
    Push(c, c.ebx);  // 000A10C7 push ebx
    c.ebx = uint32_t(R8(c.eax + 0x95u));  // 000A10C8 movzx ebx, byte ptr [eax+0x95]
    Push(c, c.ebp);  // 000A10CF push ebp
    c.ebp = uint32_t(R8(c.eax + 0x98u));  // 000A10D0 movzx ebp, byte ptr [eax+0x98]
    Push(c, c.esi);  // 000A10D7 push esi
    c.esi = R32(c.esp + 0x18u);  // 000A10D8 mov esi, [esp+0x18]
    ua = c.esi; ub = c.ecx;
    Push(c, c.edi);  // 000A10DE push edi
    c.edi = uint32_t(R8(c.eax + 0x90u));  // 000A10DF movzx edi, byte ptr [eax+0x90]
    c.eax = R32(c.eax + 0x88u);  // 000A10E6 mov eax, [eax+0x88]
    c.xmm[1] = c.xmm[4];  // 000A10EC movaps xmm1, xmm4
    c.xmm[6] = c.xmm[4];  // 000A10EF movaps xmm6, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000A10F2 subss xmm1, xmm0
    c.xmm[5] = c.xmm[4];  // 000A10F6 movaps xmm5, xmm4
    W32(c.esp + 0x10u, c.xmm[7].u[0]);  // 000A10F9 movss [esp+0x10], xmm7
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000A10FF movss [esp+0x14], xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] / c.xmm[7].f[0];  // 000A1105 divss xmm6, xmm7
    c.xmm[5].f[0] = c.xmm[5].f[0] / c.xmm[1].f[0];  // 000A1109 divss xmm5, xmm1
    if (ua == ub) goto loc_000A1181;  // 000A110D jz 0x000A1181
    c.ebx = c.ebx - c.edx;  // 000A110F sub ebx, edx
    c.ebp = c.ebp - c.edx;  // 000A1111 sub ebp, edx
    c.ecx = c.edx + c.esi * 1;  // 000A1113 lea ecx, [edx+esi*1]
    c.edi = c.edi - c.edx;  // 000A1116 sub edi, edx
    goto loc_000A1120;  // 000A1118 jmp 0x000A1120
loc_000A111A:
    LoadSS(c, 7, R32(c.esp + 0x10u));  // 000A111A movss xmm7, dword ptr [esp+0x10]
loc_000A1120:
    LoadSS(c, 1, R32(c.ebx + c.ecx * 1));  // 000A1120 movss xmm1, dword ptr [ebx+ecx*1]
    LoadSS(c, 3, R32(c.ecx));  // 000A1125 movss xmm3, dword ptr [ecx]
    LoadSS(c, 2, R32(c.ecx + c.ebp * 1));  // 000A1129 movss xmm2, dword ptr [ecx+ebp*1]
    c.xmm[0] = c.xmm[1];  // 000A112E movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 000A1131 divss xmm0, xmm3
    if (c.xmm[7].f[0] > c.xmm[0].f[0]) {  // 000A1138 jbe 0x000A1147
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000A113A mulss xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000A113E mulss xmm0, xmm6
        c.xmm[1] = c.xmm[0];  // 000A1142 movaps xmm1, xmm0
        goto loc_000A1170;  // 000A1145 jmp 0x000A1170
    }
    LoadSS(c, 7, R32(c.esp + 0x14u));  // 000A1147 movss xmm7, dword ptr [esp+0x14]
    if (c.xmm[7].f[0] > c.xmm[0].f[0]) {  // 000A1150 jbe 0x000A1157
        c.xmm[1] = c.xmm[2];  // 000A1152 movaps xmm1, xmm2
        goto loc_000A1170;  // 000A1155 jmp 0x000A1170
    }
    if (c.xmm[3].f[0] > c.xmm[1].f[0]) {  // 000A115A jbe 0x000A116D
        c.xmm[1] = c.xmm[4];  // 000A115C movaps xmm1, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000A115F subss xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000A1163 mulss xmm1, xmm2
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 000A1167 mulss xmm1, xmm5
        goto loc_000A1170;  // 000A116B jmp 0x000A1170
    }
    c.xmm[1] = X86Xmm{};  // 000A116D xorps xmm1, xmm1
loc_000A1170:
    c.edx = R32(c.esp + 0x20u);  // 000A1170 mov edx, [esp+0x20]
    W32(c.edi + c.ecx * 1, c.xmm[1].u[0]);  // 000A1174 movss [edi+ecx*1], xmm1
    c.esi = c.esi + c.eax;  // 000A1179 add esi, eax
    c.ecx = c.ecx + c.eax;  // 000A117B add ecx, eax
    if (c.esi != c.edx) goto loc_000A111A;  // 000A117F jnz 0x000A111A
loc_000A1181:
    c.edi = Pop(c);  // 000A1181 pop edi
    c.esi = Pop(c);  // 000A1182 pop esi
    c.ebp = Pop(c);  // 000A1183 pop ebp
    c.ebx = Pop(c);  // 000A1184 pop ebx
    c.esp = c.esp + 0x8u;  // 000A1185 add esp, 0x08
    return Ret(c, 0x18);  // 000A1188 ret 0x18
}

// apsActionAngularDrag_Apply (000A1580)
// an angular drag action (ecx: its rate +4 → +8): the float at byte +0x99 of each particle from `begin` to `end`
// (the stride the data's +0x88) scaled by a cubic in minus rate times the time (0x7c90b8, 0x83eb24, 0x83eb20);
// eax and ecx left at the end, xmm0 the factor
void apsActionAngularDrag_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.ecx + 0x4u);  // 000A1580 mov ecx, [ecx+0x04]
    c.eax = R32(c.esp + 0xCu);  // 000A1583 mov eax, [esp+0x0C]
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 000A1587 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 000A158C mulss xmm0, [esp+0x18]
    c.ecx = uint32_t(R8(c.eax + 0x99u));  // 000A1592 movzx ecx, byte ptr [eax+0x99]
    c.edx = R32(c.eax + 0x88u);  // 000A1599 mov edx, [eax+0x88]
    c.xmm[1] = X86Xmm{};  // 000A159F xorps xmm1, xmm1
    c.eax = R32(c.esp + 0x4u);  // 000A15A2 mov eax, [esp+0x04]
    LoadSS(c, 2, R32(0x83EB20u));  // 000A15A6 movss xmm2, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000A15AE subss xmm1, xmm0
    Push(c, c.esi);  // 000A15B2 push esi
    c.esi = R32(c.esp + 0xCu);  // 000A15B3 mov esi, [esp+0x0C]
    c.xmm[0] = c.xmm[1];  // 000A15B7 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7C90B8u));  // 000A15BA mulss xmm0, [0x007C90B8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 000A15C2 addss xmm0, [0x0083EB24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000A15CA mulss xmm0, xmm1
    c.eax = c.eax + c.ecx;  // 000A15CE add eax, ecx
    c.ecx = c.ecx + c.esi;  // 000A15D0 add ecx, esi
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000A15D4 addss xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000A15D8 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000A15DC addss xmm0, xmm2
    c.esi = Pop(c);  // 000A15E0 pop esi
    if (ua == ub) goto loc_000A15F5;  // 000A15E1 jz 0x000A15F5
loc_000A15E3:
    LoadSS(c, 1, R32(c.eax));  // 000A15E3 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000A15E7 mulss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 000A15EB movss [eax], xmm1
    c.eax = c.eax + c.edx;  // 000A15EF add eax, edx
    if (c.eax != c.ecx) goto loc_000A15E3;  // 000A15F3 jnz 0x000A15E3
loc_000A15F5:
    return Ret(c, 0x18);  // 000A15F5 ret 0x18
}

// apsActionPositionMove_Apply (000A1B60)
// a position move action: the position (+0, three floats) of each particle from `begin` to `end` (the stride the
// data's +0x88) moved by its velocity (byte +0x97) times the time, four lanes at once with the fourth kept
void apsActionPositionMove_Apply(X86Context& c) {
    Push(c, c.ebp);  // 000A1B60 push ebp
    c.ebp = c.esp;  // 000A1B61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A1B63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xCu;  // 000A1B66 sub esp, 0x0C
    c.ecx = R32(c.ebp + 0x10u);  // 000A1B69 mov ecx, [ebp+0x10]
    c.edx = R32(c.ecx + 0x88u);  // 000A1B6C mov edx, [ecx+0x88]
    c.ecx = uint32_t(R8(c.ecx + 0x97u));  // 000A1B72 movzx ecx, byte ptr [ecx+0x97]
    c.eax = R32(c.ebp + 0x8u);  // 000A1B79 mov eax, [ebp+0x08]
    Push(c, c.esi);  // 000A1B7C push esi
    c.esi = R32(c.ebp + 0xCu);  // 000A1B7D mov esi, [ebp+0x0C]
    c.ecx = c.ecx + c.eax;  // 000A1B80 add ecx, eax
    if (c.eax == c.esi) goto loc_000A1BB1;  // 000A1B84 jz 0x000A1BB1
    LoadSS(c, 2, R32(c.ebp + 0x1Cu));  // 000A1B86 movss xmm2, dword ptr [ebp+0x1C]
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000A1B8B shufps xmm2, xmm2, 0x00
loc_000A1B90:
    c.xmm[1] = M128(c.ecx);  // 000A1B90 movups xmm1, [ecx]
    c.xmm[0] = M128(c.eax);  // 000A1B93 movups xmm0, [eax]
    MulPs(c.xmm[1], c.xmm[2]);  // 000A1B96 mulps xmm1, xmm2
    AddPs(c.xmm[0], c.xmm[1]);  // 000A1B99 addps xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 000A1B9C movss xmm1, dword ptr [eax+0x0C]
    M128(c.eax) = c.xmm[0];  // 000A1BA1 movups [eax], xmm0
    W32(c.eax + 0xCu, c.xmm[1].u[0]);  // 000A1BA4 movss [eax+0x0C], xmm1
    c.eax = c.eax + c.edx;  // 000A1BA9 add eax, edx
    c.ecx = c.ecx + c.edx;  // 000A1BAB add ecx, edx
    if (c.eax != c.esi) goto loc_000A1B90;  // 000A1BAF jnz 0x000A1B90
loc_000A1BB1:
    c.esi = Pop(c);  // 000A1BB1 pop esi
    c.esp = c.ebp;  // 000A1BB2 mov esp, ebp
    c.ebp = Pop(c);  // 000A1BB4 pop ebp
    return Ret(c, 0x18);  // 000A1BB5 ret 0x18
}

// CameraShake_AllocSlot (002A7F70)
// a free camera-shake slot of a set (edx): the first of its five 0x40-byte slots (from +0xc) whose in-use flag
// (+0x3c) is clear, zeroed and marked in use; 0 when none is free
void CameraShake_AllocSlot(X86Context& c) {
    c.eax = 0u;  // 002A7F70 xor eax, eax
    c.ecx = c.edx + 0x48u;  // 002A7F72 lea ecx, [edx+0x48]
    Push(c, c.edi);  // 002A7F75 push edi
loc_002A7F76:
    if (R32(c.ecx) != 0x0u) {  // 002A7F79 jz 0x002A7F88
        c.eax = c.eax + 1u;  // 002A7F7B inc eax
        c.ecx = c.ecx + 0x40u;  // 002A7F7C add ecx, 0x40
        if (int32_t(c.eax) < int32_t(0x5u)) goto loc_002A7F76;  // 002A7F82 jl 0x002A7F76
        c.eax = 0u;  // 002A7F84 xor eax, eax
        c.edi = Pop(c);  // 002A7F86 pop edi
        return Ret(c);  // 002A7F87 ret
    }
    c.eax = c.eax << 6u;  // 002A7F88 shl eax, 0x06
    c.edx = c.eax + c.edx * 1 + 0xCu;  // 002A7F8B lea edx, [eax+edx*1+0x0C]
    if (c.edx == 0) {  // 002A7F91 jnz 0x002A7F97
        c.eax = 0u;  // 002A7F93 xor eax, eax
        c.edi = Pop(c);  // 002A7F95 pop edi
        return Ret(c);  // 002A7F96 ret
    }
    c.eax = 0u;  // 002A7F97 xor eax, eax
    c.ecx = 0x10u;  // 002A7F99 mov ecx, 0x10
    c.edi = c.edx;  // 002A7F9E mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 002A7FA0 rep stosd
    W32(c.edx, c.eax);  // 002A7FA2 mov [edx], eax
    W32(c.edx + 0x3Cu, 0x1u);  // 002A7FA4 mov dword ptr [edx+0x3C], 0x01
    c.eax = c.edx;  // 002A7FAB mov eax, edx
    c.edi = Pop(c);  // 002A7FAD pop edi
    return Ret(c);  // 002A7FAE ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00094FC0) { decomp::exact::FxSystem_UpdateSortKey(ctx); }
DECOMP_FUNC(000A0970) { decomp::exact::apsActionLife_Apply(ctx); }
DECOMP_FUNC(000A10A0) { decomp::exact::apsActionRandomFadeInOut_Apply(ctx); }
DECOMP_FUNC(000A1580) { decomp::exact::apsActionAngularDrag_Apply(ctx); }
DECOMP_FUNC(000A1B60) { decomp::exact::apsActionPositionMove_Apply(ctx); }
DECOMP_FUNC(002A7F70) { decomp::exact::CameraShake_AllocSlot(ctx); }
