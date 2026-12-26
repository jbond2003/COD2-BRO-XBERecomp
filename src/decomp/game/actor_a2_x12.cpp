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

// Path_AdvanceAlong (001FAC60)
// moves the path's current point (+0x3cc, the leg left +0x3c8) along toward the origin's projection on the path's
// direction (+0x39c): back to the last point still ahead (from point +0x380 - 2 down to +0x386), then onto its leg
// by the ratio of the two projections; the point indexes +0x380 and +0x384 follow
void Path_AdvanceAlong(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x380u)))));  // 001FAC60 movsx edx, word ptr [eax+0x380]
    Push(c, c.ebp);  // 001FAC67 push ebp
    c.ebp = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x386u)))));  // 001FAC68 movsx ebp, word ptr [eax+0x386]
    c.edx = c.edx - 0x2u;  // 001FAC6F sub edx, 0x02
    ua = c.edx; ub = c.ebp;
    Push(c, c.edi);  // 001FAC74 push edi
    c.edi = 0x1u;  // 001FAC75 mov edi, 0x01
    if (int32_t(ua) < int32_t(ub)) goto loc_001FAE6B;  // 001FAC7A jl 0x001FAE6B
    c.xmm[2] = X86Xmm{};  // 001FAC80 xorps xmm2, xmm2
    c.ecx = c.edx;  // 001FAC83 mov ecx, edx
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 001FAC85 imul ecx, ecx, 0x1C
    c.ecx = c.ecx + c.eax;  // 001FAC88 add ecx, eax
    Push(c, c.esi);  // 001FAC8A push esi
    goto loc_001FAC90;  // 001FAC8B jmp 0x001FAC90
loc_001FAC90:
    LoadSS(c, 1, R32(c.ecx));  // 001FAC90 movss xmm1, dword ptr [ecx]
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 001FAC94 movss xmm0, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x4u);  // 001FAC99 subss xmm0, [ebx+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx);  // 001FAC9E subss xmm1, [ebx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x3A0u));  // 001FACA2 mulss xmm0, [eax+0x3A0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x39Cu));  // 001FACAA mulss xmm1, [eax+0x39C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FACB2 addss xmm0, xmm1
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) {  // 001FACB9 jb 0x001FACD0
        c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x386u)))));  // 001FACBB movsx esi, word ptr [eax+0x386]
        c.edx = c.edx - 1u;  // 001FACC2 dec edx
        c.ecx = c.ecx - 0x1Cu;  // 001FACC3 sub ecx, 0x1C
        c.edi = 0u;  // 001FACC6 xor edi, edi
        if (int32_t(c.edx) >= int32_t(c.esi)) goto loc_001FAC90;  // 001FACCA jnl 0x001FAC90
        c.esi = Pop(c);  // 001FACCC pop esi
        c.edi = Pop(c);  // 001FACCD pop edi
        c.ebp = Pop(c);  // 001FACCE pop ebp
        return Ret(c);  // 001FACCF ret
    }
    c.esi = c.edx + 0x1u;  // 001FACD0 lea esi, [edx+0x01]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x1Cu));  // 001FACD3 imul esi, esi, 0x1C
    c.esi = c.esi + c.eax;  // 001FACD6 add esi, eax
    if (c.edi == 0) {  // 001FACDA jnz 0x001FACEC
        LoadSS(c, 2, R32(c.esi));  // 001FACDC movss xmm2, dword ptr [esi]
        LoadSS(c, 1, R32(c.esi + 0x4u));  // 001FACE0 movss xmm1, dword ptr [esi+0x04]
        LoadSS(c, 3, R32(c.ecx + 0x14u));  // 001FACE5 movss xmm3, dword ptr [ecx+0x14]
        goto loc_001FAD04;  // 001FACEA jmp 0x001FAD04
    }
    LoadSS(c, 2, R32(c.eax + 0x3CCu));  // 001FACEC movss xmm2, dword ptr [eax+0x3CC]
    LoadSS(c, 1, R32(c.eax + 0x3D0u));  // 001FACF4 movss xmm1, dword ptr [eax+0x3D0]
    LoadSS(c, 3, R32(c.eax + 0x3C8u));  // 001FACFC movss xmm3, dword ptr [eax+0x3C8]
loc_001FAD04:
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx);  // 001FAD04 subss xmm2, [ebx]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x4u);  // 001FAD08 subss xmm1, [ebx+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x39Cu));  // 001FAD0D mulss xmm2, [eax+0x39C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x3A0u));  // 001FAD15 mulss xmm1, [eax+0x3A0]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 001FAD1D addss xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 001FAD21 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 001FAD24 subss xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 001FAD28 divss xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 001FAD2C movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 001FAD2F mulss xmm0, xmm3
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) {  // 001FAD36 jb 0x001FAD6F
        if (int32_t(c.edx) <= int32_t(c.ebp)) goto loc_001FAE6A;  // 001FAD3A jle 0x001FAE6A
        c.esi = R32(c.ecx);  // 001FAD40 mov esi, [ecx]
        W32(c.eax + 0x3CCu, c.esi);  // 001FAD42 mov [eax+0x3CC], esi
        c.esi = R32(c.ecx + 0x4u);  // 001FAD48 mov esi, [ecx+0x04]
        W32(c.eax + 0x3D0u, c.esi);  // 001FAD4B mov [eax+0x3D0], esi
        c.ecx = R32(c.ecx + 0x8u);  // 001FAD51 mov ecx, [ecx+0x08]
        c.edx = c.edx - 1u;  // 001FAD54 dec edx
        W32(c.eax + 0x3D4u, c.ecx);  // 001FAD55 mov [eax+0x3D4], ecx
        c.ecx = c.edx;  // 001FAD5B mov ecx, edx
        c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 001FAD5D imul ecx, ecx, 0x1C
        c.ecx = R32(c.ecx + c.eax * 1 + 0x14u);  // 001FAD60 mov ecx, [ecx+eax*1+0x14]
        W32(c.eax + 0x3C8u, c.ecx);  // 001FAD64 mov [eax+0x3C8], ecx
        goto loc_001FAE1E;  // 001FAD6A jmp 0x001FAE1E
    }
    ua = c.edi;
    LoadSS(c, 2, R32(c.ecx + 0xCu));  // 001FAD71 movss xmm2, dword ptr [ecx+0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001FAD76 mulss xmm2, xmm0
    if (ua == 0) {  // 001FAD7A jnz 0x001FADC0
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esi));  // 001FAD7C addss xmm2, [esi]
        W32(c.eax + 0x3CCu, c.xmm[2].u[0]);  // 001FAD80 movss [eax+0x3CC], xmm2
        LoadSS(c, 2, R32(c.ecx + 0x10u));  // 001FAD88 movss xmm2, dword ptr [ecx+0x10]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001FAD8D mulss xmm2, xmm0
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esi + 0x4u));  // 001FAD91 addss xmm2, [esi+0x04]
        W32(c.eax + 0x3D0u, c.xmm[2].u[0]);  // 001FAD96 movss [eax+0x3D0], xmm2
        LoadSS(c, 2, R32(c.ecx + 0x8u));  // 001FAD9E movss xmm2, dword ptr [ecx+0x08]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x8u);  // 001FADA3 subss xmm2, [esi+0x08]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FADA8 mulss xmm2, xmm1
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esi + 0x8u));  // 001FADAC addss xmm2, [esi+0x08]
        W32(c.eax + 0x3D4u, c.xmm[2].u[0]);  // 001FADB1 movss [eax+0x3D4], xmm2
        LoadSS(c, 1, R32(c.ecx + 0x14u));  // 001FADB9 movss xmm1, dword ptr [ecx+0x14]
        goto loc_001FAE12;  // 001FADBE jmp 0x001FAE12
    }
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x3CCu));  // 001FADC0 addss xmm2, [eax+0x3CC]
    W32(c.eax + 0x3CCu, c.xmm[2].u[0]);  // 001FADC8 movss [eax+0x3CC], xmm2
    LoadSS(c, 2, R32(c.ecx + 0x10u));  // 001FADD0 movss xmm2, dword ptr [ecx+0x10]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001FADD5 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x3D0u));  // 001FADD9 addss xmm2, [eax+0x3D0]
    W32(c.eax + 0x3D0u, c.xmm[2].u[0]);  // 001FADE1 movss [eax+0x3D0], xmm2
    LoadSS(c, 2, R32(c.ecx + 0x8u));  // 001FADE9 movss xmm2, dword ptr [ecx+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x3D4u);  // 001FADEE subss xmm2, [eax+0x3D4]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FADF6 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x3D4u));  // 001FADFA addss xmm2, [eax+0x3D4]
    LoadSS(c, 1, R32(c.eax + 0x3C8u));  // 001FAE02 movss xmm1, dword ptr [eax+0x3C8]
    W32(c.eax + 0x3D4u, c.xmm[2].u[0]);  // 001FAE0A movss [eax+0x3D4], xmm2
loc_001FAE12:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 001FAE12 subss xmm1, xmm0
    W32(c.eax + 0x3C8u, c.xmm[1].u[0]);  // 001FAE16 movss [eax+0x3C8], xmm1
loc_001FAE1E:
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0x384u)));  // 001FAE1E mov cx, word ptr [eax+0x384]
    if (int16_t((c.ecx & 0xFFFF)) < 0) {  // 001FAE28 jnl 0x001FAE38
        c.esi = Pop(c);  // 001FAE2A pop esi
        c.edx = c.edx + 0x2u;  // 001FAE2B add edx, 0x02
        c.edi = Pop(c);  // 001FAE2E pop edi
        W16(c.eax + 0x380u, uint16_t((c.edx & 0xFFFF)));  // 001FAE2F mov word ptr [eax+0x380], dx
        c.ebp = Pop(c);  // 001FAE36 pop ebp
        return Ret(c);  // 001FAE37 ret
    }
    SetLow16(c.ecx, (c.ecx & 0xFFFF) - uint32_t(R16(c.eax + 0x380u)));  // 001FAE38 sub cx, word ptr [eax+0x380]
    W16(c.eax + 0x384u, uint16_t((c.ecx & 0xFFFF)));  // 001FAE3F mov word ptr [eax+0x384], cx
    c.ecx = c.edx + 0x2u;  // 001FAE46 lea ecx, [edx+0x02]
    W16(c.eax + 0x384u, uint16_t(uint32_t(R16(c.eax + 0x384u)) + (c.ecx & 0xFFFF)));  // 001FAE49 add word ptr [eax+0x384], cx
    ua = uint32_t(R16(c.eax + 0x384u)); ub = 0x0u;
    W16(c.eax + 0x380u, uint16_t((c.ecx & 0xFFFF)));  // 001FAE58 mov word ptr [eax+0x380], cx
    if (int16_t(ua) >= int16_t(ub)) goto loc_001FAE6A;  // 001FAE5F jnl 0x001FAE6A
    W16(c.eax + 0x384u, uint16_t(0x0u));  // 001FAE61 mov word ptr [eax+0x384], 0x00
loc_001FAE6A:
    c.esi = Pop(c);  // 001FAE6A pop esi
loc_001FAE6B:
    c.edi = Pop(c);  // 001FAE6B pop edi
    c.ebp = Pop(c);  // 001FAE6C pop ebp
    return Ret(c);  // 001FAE6D ret
}

// Actor_AdvanceMoveHistory (001FB8B0)
// ages the move history: from the slot after the current one round to the one before it, each slot's move is
// scaled by c / (c + 1) for c = 1, 2, ...; the current slot (+0x1394) moves on by one (of 10); eax as the game
// leaves it
void Actor_AdvanceMoveHistory(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    LoadSS(c, 1, R32(0x83EB20u));  // 001FB8B0 movss xmm1, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 001FB8B8 push esi
    Push(c, c.edi);  // 001FB8B9 push edi
    c.edi = R32(c.ebx + 0x1394u);  // 001FB8BA mov edi, [ebx+0x1394]
    c.eax = c.edi + 0x1u;  // 001FB8C0 lea eax, [edi+0x01]
    c.ecx = 0xAu;  // 001FB8C3 mov ecx, 0x0A
    c.ecx = c.ecx - c.eax;  // 001FB8C8 sub ecx, eax
    ua = c.ecx; ub = 0x4u;
    c.xmm[0] = c.xmm[1];  // 001FB8CD movaps xmm0, xmm1
    c.edx = c.eax;  // 001FB8D0 mov edx, eax
    if (int32_t(ua) < int32_t(ub)) goto loc_001FB992;  // 001FB8D2 jl 0x001FB992
    c.esi = 0x6u;  // 001FB8D8 mov esi, 0x06
    c.esi = c.esi - c.edx;  // 001FB8DD sub esi, edx
    c.esi = c.esi >> 2u;  // 001FB8DF shr esi, 0x02
    c.esi = c.esi + 1u;  // 001FB8E2 inc esi
    c.ecx = c.ebx + c.edx * 8 + 0x139Cu;  // 001FB8E3 lea ecx, [ebx+edx*8+0x139C]
    c.edx = c.edx + c.esi * 4;  // 001FB8EA lea edx, [edx+esi*4]
    // 001FB8ED lea ecx, [ecx] (filler)
loc_001FB8F0:
    LoadSS(c, 3, R32(c.ecx - 0x4u));  // 001FB8F0 movss xmm3, dword ptr [ecx-0x04]
    c.xmm[2] = c.xmm[0];  // 001FB8F5 movaps xmm2, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FB8F8 addss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 001FB8FC divss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FB900 mulss xmm3, xmm2
    W32(c.ecx - 0x4u, c.xmm[3].u[0]);  // 001FB904 movss [ecx-0x04], xmm3
    LoadSS(c, 3, R32(c.ecx));  // 001FB909 movss xmm3, dword ptr [ecx]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FB90D mulss xmm3, xmm2
    W32(c.ecx, c.xmm[3].u[0]);  // 001FB911 movss [ecx], xmm3
    c.xmm[2] = c.xmm[0];  // 001FB915 movaps xmm2, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FB918 addss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 001FB91C divss xmm2, xmm0
    c.xmm[3] = c.xmm[2];  // 001FB920 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx + 0x4u));  // 001FB923 mulss xmm3, [ecx+0x04]
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);  // 001FB928 movss [ecx+0x04], xmm3
    LoadSS(c, 3, R32(c.ecx + 0x8u));  // 001FB92D movss xmm3, dword ptr [ecx+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FB932 mulss xmm3, xmm2
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);  // 001FB936 movss [ecx+0x08], xmm3
    LoadSS(c, 3, R32(c.ecx + 0xCu));  // 001FB93B movss xmm3, dword ptr [ecx+0x0C]
    c.xmm[2] = c.xmm[0];  // 001FB940 movaps xmm2, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FB943 addss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 001FB947 divss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FB94B mulss xmm3, xmm2
    W32(c.ecx + 0xCu, c.xmm[3].u[0]);  // 001FB94F movss [ecx+0x0C], xmm3
    LoadSS(c, 3, R32(c.ecx + 0x10u));  // 001FB954 movss xmm3, dword ptr [ecx+0x10]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FB959 mulss xmm3, xmm2
    W32(c.ecx + 0x10u, c.xmm[3].u[0]);  // 001FB95D movss [ecx+0x10], xmm3
    c.xmm[2] = c.xmm[0];  // 001FB962 movaps xmm2, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FB965 addss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 001FB969 divss xmm2, xmm0
    c.xmm[3] = c.xmm[2];  // 001FB96D movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx + 0x14u));  // 001FB970 mulss xmm3, [ecx+0x14]
    W32(c.ecx + 0x14u, c.xmm[3].u[0]);  // 001FB975 movss [ecx+0x14], xmm3
    LoadSS(c, 3, R32(c.ecx + 0x18u));  // 001FB97A movss xmm3, dword ptr [ecx+0x18]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FB97F mulss xmm3, xmm2
    W32(c.ecx + 0x18u, c.xmm[3].u[0]);  // 001FB983 movss [ecx+0x18], xmm3
    c.ecx = c.ecx + 0x20u;  // 001FB988 add ecx, 0x20
    c.esi = c.esi - 1u;  // 001FB98B dec esi
    if (c.esi != 0) goto loc_001FB8F0;  // 001FB98C jnz 0x001FB8F0
loc_001FB992:
    if (int32_t(c.edx) >= int32_t(0xAu)) goto loc_001FB9DB;  // 001FB995 jnl 0x001FB9DB
    c.esi = 0xAu;  // 001FB997 mov esi, 0x0A
    c.ecx = c.ebx + c.edx * 8 + 0x139Cu;  // 001FB99C lea ecx, [ebx+edx*8+0x139C]
    c.esi = c.esi - c.edx;  // 001FB9A3 sub esi, edx
    goto loc_001FB9B0;  // 001FB9A5 jmp 0x001FB9B0
loc_001FB9B0:
    LoadSS(c, 3, R32(c.ecx - 0x4u));  // 001FB9B0 movss xmm3, dword ptr [ecx-0x04]
    c.xmm[2] = c.xmm[0];  // 001FB9B5 movaps xmm2, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FB9B8 addss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 001FB9BC divss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FB9C0 mulss xmm3, xmm2
    W32(c.ecx - 0x4u, c.xmm[3].u[0]);  // 001FB9C4 movss [ecx-0x04], xmm3
    LoadSS(c, 3, R32(c.ecx));  // 001FB9C9 movss xmm3, dword ptr [ecx]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FB9CD mulss xmm3, xmm2
    W32(c.ecx, c.xmm[3].u[0]);  // 001FB9D1 movss [ecx], xmm3
    c.ecx = c.ecx + 0x8u;  // 001FB9D5 add ecx, 0x08
    c.esi = c.esi - 1u;  // 001FB9D8 dec esi
    if (c.esi != 0) goto loc_001FB9B0;  // 001FB9D9 jnz 0x001FB9B0
loc_001FB9DB:
    c.esi = 0u;  // 001FB9DB xor esi, esi
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_001FBAA3;  // 001FB9E0 jl 0x001FBAA3
    c.edx = c.edi - 0x4u;  // 001FB9E6 lea edx, [edi-0x04]
    c.edx = c.edx >> 2u;  // 001FB9E9 shr edx, 0x02
    c.edx = c.edx + 1u;  // 001FB9EC inc edx
    c.ecx = c.ebx + 0x139Cu;  // 001FB9ED lea ecx, [ebx+0x139C]
    c.esi = c.edx * 4;  // 001FB9F3 lea esi, [edx*4]
    // 001FB9FA lea ebx, [ebx] (filler)
loc_001FBA00:
    LoadSS(c, 3, R32(c.ecx - 0x4u));  // 001FBA00 movss xmm3, dword ptr [ecx-0x04]
    c.xmm[2] = c.xmm[0];  // 001FBA05 movaps xmm2, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FBA08 addss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 001FBA0C divss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FBA10 mulss xmm3, xmm2
    W32(c.ecx - 0x4u, c.xmm[3].u[0]);  // 001FBA14 movss [ecx-0x04], xmm3
    LoadSS(c, 3, R32(c.ecx));  // 001FBA19 movss xmm3, dword ptr [ecx]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FBA1D mulss xmm3, xmm2
    W32(c.ecx, c.xmm[3].u[0]);  // 001FBA21 movss [ecx], xmm3
    LoadSS(c, 3, R32(c.ecx + 0x4u));  // 001FBA25 movss xmm3, dword ptr [ecx+0x04]
    c.xmm[2] = c.xmm[0];  // 001FBA2A movaps xmm2, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FBA2D addss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 001FBA31 divss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FBA35 mulss xmm3, xmm2
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);  // 001FBA39 movss [ecx+0x04], xmm3
    LoadSS(c, 3, R32(c.ecx + 0x8u));  // 001FBA3E movss xmm3, dword ptr [ecx+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FBA43 mulss xmm3, xmm2
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);  // 001FBA47 movss [ecx+0x08], xmm3
    c.xmm[2] = c.xmm[0];  // 001FBA4C movaps xmm2, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FBA4F addss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 001FBA53 divss xmm2, xmm0
    c.xmm[3] = c.xmm[2];  // 001FBA57 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx + 0xCu));  // 001FBA5A mulss xmm3, [ecx+0x0C]
    W32(c.ecx + 0xCu, c.xmm[3].u[0]);  // 001FBA5F movss [ecx+0x0C], xmm3
    LoadSS(c, 3, R32(c.ecx + 0x10u));  // 001FBA64 movss xmm3, dword ptr [ecx+0x10]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FBA69 mulss xmm3, xmm2
    W32(c.ecx + 0x10u, c.xmm[3].u[0]);  // 001FBA6D movss [ecx+0x10], xmm3
    LoadSS(c, 3, R32(c.ecx + 0x14u));  // 001FBA72 movss xmm3, dword ptr [ecx+0x14]
    c.xmm[2] = c.xmm[0];  // 001FBA77 movaps xmm2, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FBA7A addss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 001FBA7E divss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FBA82 mulss xmm3, xmm2
    W32(c.ecx + 0x14u, c.xmm[3].u[0]);  // 001FBA86 movss [ecx+0x14], xmm3
    LoadSS(c, 3, R32(c.ecx + 0x18u));  // 001FBA8B movss xmm3, dword ptr [ecx+0x18]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FBA90 mulss xmm3, xmm2
    W32(c.ecx + 0x18u, c.xmm[3].u[0]);  // 001FBA94 movss [ecx+0x18], xmm3
    c.ecx = c.ecx + 0x20u;  // 001FBA99 add ecx, 0x20
    c.edx = c.edx - 1u;  // 001FBA9C dec edx
    if (c.edx != 0) goto loc_001FBA00;  // 001FBA9D jnz 0x001FBA00
loc_001FBAA3:
    if (int32_t(c.esi) >= int32_t(c.edi)) goto loc_001FBAD6;  // 001FBAA5 jnl 0x001FBAD6
    c.ecx = c.ebx + c.esi * 8 + 0x139Cu;  // 001FBAA7 lea ecx, [ebx+esi*8+0x139C]
    c.edi = c.edi - c.esi;  // 001FBAAE sub edi, esi
loc_001FBAB0:
    c.xmm[2] = c.xmm[0];  // 001FBAB0 movaps xmm2, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FBAB3 addss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 001FBAB7 divss xmm2, xmm0
    c.xmm[3] = c.xmm[2];  // 001FBABB movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx - 0x4u));  // 001FBABE mulss xmm3, [ecx-0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx));  // 001FBAC3 mulss xmm2, [ecx]
    W32(c.ecx - 0x4u, c.xmm[3].u[0]);  // 001FBAC7 movss [ecx-0x04], xmm3
    W32(c.ecx, c.xmm[2].u[0]);  // 001FBACC movss [ecx], xmm2
    c.ecx = c.ecx + 0x8u;  // 001FBAD0 add ecx, 0x08
    c.edi = c.edi - 1u;  // 001FBAD3 dec edi
    if (c.edi != 0) goto loc_001FBAB0;  // 001FBAD4 jnz 0x001FBAB0
loc_001FBAD6:
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001FBAD6 cdq
    c.ecx = 0xAu;  // 001FBAD7 mov ecx, 0x0A
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1FBADC, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1FBADC, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1FBADC, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001FBADC idiv ecx
    c.edi = Pop(c);  // 001FBADE pop edi
    c.esi = Pop(c);  // 001FBADF pop esi
    W32(c.ebx + 0x1394u, c.edx);  // 001FBAE0 mov [ebx+0x1394], edx
    return Ret(c);  // 001FBAE6 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(001FAC60) { decomp::exact::Path_AdvanceAlong(ctx); }
DECOMP_FUNC(001FB8B0) { decomp::exact::Actor_AdvanceMoveHistory(ctx); }
