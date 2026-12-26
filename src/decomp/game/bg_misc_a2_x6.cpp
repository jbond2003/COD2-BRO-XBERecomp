// game/bg_misc: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// PM_AddTouchEnt (002BCDA0)
// adds an entity number to pm's touch list (+0x7c count, +0x80 numbers, 32 at most) unless it is 0 or already there
void PM_AddTouchEnt(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002BCDA0 push esi
    c.esi = R32(c.esp + 0x8u);  // 002BCDA1 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_002BCDDF;  // 002BCDA7 jz 0x002BCDDF
    c.eax = R32(0x92EFF4u);  // 002BCDA9 mov eax, [0x0092EFF4]
    Push(c, c.edi);  // 002BCDAE push edi
    c.edi = R32(c.eax + 0x7Cu);  // 002BCDAF mov edi, [eax+0x7C]
    if (c.edi == 0x20u) goto loc_002BCDDE;  // 002BCDB5 jz 0x002BCDDE
    c.edx = 0u;  // 002BCDB7 xor edx, edx
    ua = c.edi;
    Push(c, c.ebx);  // 002BCDBB push ebx
    if (int32_t(ua) <= 0) goto loc_002BCDD3;  // 002BCDBC jle 0x002BCDD3
    c.ecx = c.eax + 0x80u;  // 002BCDBE lea ecx, [eax+0x80]
loc_002BCDC4:
    if (R32(c.ecx) == c.esi) goto loc_002BCDDD;  // 002BCDC6 jz 0x002BCDDD
    c.ebx = R32(c.eax + 0x7Cu);  // 002BCDC8 mov ebx, [eax+0x7C]
    c.edx = c.edx + 1u;  // 002BCDCB inc edx
    c.ecx = c.ecx + 0x4u;  // 002BCDCC add ecx, 0x04
    if (int32_t(c.edx) < int32_t(c.ebx)) goto loc_002BCDC4;  // 002BCDD1 jl 0x002BCDC4
loc_002BCDD3:
    W32(c.eax + c.edi * 4 + 0x80u, c.esi);  // 002BCDD3 mov [eax+edi*4+0x80], esi
    W32(c.eax + 0x7Cu, R32(c.eax + 0x7Cu) + 1u);  // 002BCDDA inc [eax+0x7C]
loc_002BCDDD:
    c.ebx = Pop(c);  // 002BCDDD pop ebx
loc_002BCDDE:
    c.edi = Pop(c);  // 002BCDDE pop edi
loc_002BCDDF:
    c.esi = Pop(c);  // 002BCDDF pop esi
    return Ret(c);  // 002BCDE0 ret
}

// BG_PlayerStateToEntityState (002BCF90)
// the player state into its entity state: origin, angles, the lean (+0x78 as a signed byte), the newest predictable
// event's parameter, and every external event since the last call (+0xe8 up to +0xc4) that is not only predicted;
// the predictable-only list is searched up to its first value <= 0, and an event is added only when that value is
// below 0
void BG_PlayerStateToEntityState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002BCF90 push ecx
    c.edx = 0x1u;  // 002BCF91 mov edx, 0x01
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 002BCF96 mov byte ptr [eax], dl
    W32(c.eax + 0x14u, c.edx);  // 002BCF98 mov [eax+0x14], edx
    Push(c, c.ebx);  // 002BCF9B push ebx
    Push(c, c.esi);  // 002BCF9C push esi
    c.esi = R32(c.ecx);  // 002BCF9D mov esi, [ecx]
    W32(c.eax + 0x20u, c.esi);  // 002BCF9F mov [eax+0x20], esi
    c.esi = R32(c.ecx + 0x4u);  // 002BCFA2 mov esi, [ecx+0x04]
    W32(c.eax + 0x24u, c.esi);  // 002BCFA5 mov [eax+0x24], esi
    c.esi = R32(c.ecx + 0x8u);  // 002BCFA8 mov esi, [ecx+0x08]
    W32(c.eax + 0x28u, c.esi);  // 002BCFAB mov [eax+0x28], esi
    W32(c.eax + 0x38u, c.edx);  // 002BCFAE mov [eax+0x38], edx
    c.edx = R32(c.ecx + 0x9Cu);  // 002BCFB1 mov edx, [ecx+0x9C]
    W32(c.eax + 0x44u, c.edx);  // 002BCFB7 mov [eax+0x44], edx
    c.edx = R32(c.ecx + 0xA0u);  // 002BCFBA mov edx, [ecx+0xA0]
    W32(c.eax + 0x48u, c.edx);  // 002BCFC0 mov [eax+0x48], edx
    c.edx = R32(c.ecx + 0xA4u);  // 002BCFC3 mov edx, [ecx+0xA4]
    W32(c.eax + 0x4Cu, c.edx);  // 002BCFC9 mov [eax+0x4C], edx
    c.edx = R32(c.ecx + 0x78u);  // 002BCFCC mov edx, [ecx+0x78]
    ua = c.edx; ub = 0x80u;
    Push(c, c.edi);  // 002BCFD5 push edi
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002BCFD6 cvtsi2ss xmm0, edx
    if (int32_t(ua) > int32_t(ub)) {  // 002BCFDA jle 0x002BCFE4
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECF4u);  // 002BCFDC subss xmm0, [0x0083ECF4]
    }
    W32(c.eax + 0x94u, c.xmm[0].u[0]);  // 002BCFE4 movss [eax+0x94], xmm0
    c.edx = R32(c.ecx + 0xC0u);  // 002BCFEC mov edx, [ecx+0xC0]
    W32(c.eax + 0x10u, c.edx);  // 002BCFF2 mov [eax+0x10], edx
    c.esi = R32(c.ecx + 0xFCu);  // 002BCFF5 mov esi, [ecx+0xFC]
    c.edx = R32(c.ecx + 0xC4u);  // 002BCFFB mov edx, [ecx+0xC4]
    c.edi = c.esi;  // 002BD001 mov edi, esi
    ua = c.edi; ub = c.edx;
    c.edi = c.edi - c.edx;  // 002BD003 sub edi, edx
    if (int32_t(ua - ub) < 0) {  // 002BD005 jns 0x002BD034
        c.edi = c.edx;  // 002BD007 mov edi, edx
        c.edi = c.edi - c.esi;  // 002BD009 sub edi, esi
        if (int32_t(c.edi) > int32_t(0x4u)) {  // 002BD00E jle 0x002BD019
            c.edx = c.edx + 0xFFFFFFFCu;  // 002BD010 add edx, 0xFFFFFFFC
            W32(c.ecx + 0xFCu, c.edx);  // 002BD013 mov [ecx+0xFC], edx
        }
        c.edx = R32(c.ecx + 0xFCu);  // 002BD019 mov edx, [ecx+0xFC]
        c.edx = c.edx & 0x3u;  // 002BD01F and edx, 0x03
        SetLow8(c.edx, uint32_t(R8(c.ecx + c.edx * 4 + 0xD8u)));  // 002BD022 mov dl, byte ptr [ecx+edx*4+0xD8]
        W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));  // 002BD029 mov byte ptr [eax+0x04], dl
        W32(c.ecx + 0xFCu, R32(c.ecx + 0xFCu) + 1u);  // 002BD02C inc [ecx+0xFC]
        goto loc_002BD038;  // 002BD032 jmp 0x002BD038
    }
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 002BD034 mov byte ptr [eax+0x04], 0x00
loc_002BD038:
    c.ebx = R32(c.ecx + 0xE8u);  // 002BD038 mov ebx, [ecx+0xE8]
    ua = c.ebx; ub = R32(c.ecx + 0xC4u);
    W32(c.esp + 0xCu, c.ebx);  // 002BD044 mov [esp+0x0C], ebx
    if (ua == ub) goto loc_002BD0E8;  // 002BD048 jz 0x002BD0E8
    Push(c, c.ebp);  // 002BD04E push ebp
    c.ebp = R32(0x8D2188u);  // 002BD04F mov ebp, [0x008D2188]
    goto loc_002BD060;  // 002BD055 jmp 0x002BD060
loc_002BD060:
    c.edi = c.ebx;  // 002BD060 mov edi, ebx
    c.edi = c.edi & 0x3u;  // 002BD062 and edi, 0x03
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.edi * 4 + 0xC8u)));  // 002BD065 mov dl, byte ptr [ecx+edi*4+0xC8]
    c.esi = 0u;  // 002BD06C xor esi, esi
    if (int32_t(R32(c.ebp)) <= int32_t(c.esi)) goto loc_002BD091;  // 002BD071 jle 0x002BD091
    c.ebx = (c.edx & 0xFF);  // 002BD073 movzx ebx, dl
    c.edx = R32(c.ebp);  // 002BD076 mov edx, [ebp]
    // 002BD079 lea esp, [esp] (filler)
loc_002BD080:
    if (c.edx != c.ebx) {  // 002BD082 jz 0x002BD08D
        c.edx = R32(c.ebp + c.esi * 4 + 0x4u);  // 002BD084 mov edx, [ebp+esi*4+0x04]
        c.esi = c.esi + 1u;  // 002BD088 inc esi
        if (int32_t(c.edx) > 0) goto loc_002BD080;  // 002BD08B jnle 0x002BD080
    }
    c.ebx = R32(c.esp + 0x10u);  // 002BD08D mov ebx, [esp+0x10]
loc_002BD091:
    if (int32_t(R32(c.ebp + c.esi * 4)) < int32_t(0x0u)) {  // 002BD096 jnl 0x002BD0D4
        SetLow8(c.edx, uint32_t(R8(c.ecx + c.edi * 4 + 0xC8u)));  // 002BD098 mov dl, byte ptr [ecx+edi*4+0xC8]
        c.esi = R32(c.eax + 0xB0u);  // 002BD09F mov esi, [eax+0xB0]
        c.esi = c.esi & 0x3u;  // 002BD0A5 and esi, 0x03
        W8(c.esi + c.eax * 1 + 0xB4u, uint8_t((c.edx & 0xFF)));  // 002BD0A8 mov byte ptr [esi+eax*1+0xB4], dl
        c.edx = R32(c.eax + 0xB0u);  // 002BD0AF mov edx, [eax+0xB0]
        W32(c.esp + 0x10u, c.ecx);  // 002BD0B5 mov [esp+0x10], ecx
        SetLow8(c.ecx, uint32_t(R8(c.ecx + c.edi * 4 + 0xD8u)));  // 002BD0B9 mov cl, byte ptr [ecx+edi*4+0xD8]
        c.edx = c.edx & 0x3u;  // 002BD0C0 and edx, 0x03
        W8(c.edx + c.eax * 1 + 0xB8u, uint8_t((c.ecx & 0xFF)));  // 002BD0C3 mov byte ptr [edx+eax*1+0xB8], cl
        W32(c.eax + 0xB0u, R32(c.eax + 0xB0u) + 1u);  // 002BD0CA inc [eax+0xB0]
        c.ecx = R32(c.esp + 0x10u);  // 002BD0D0 mov ecx, [esp+0x10]
    }
    c.edx = R32(c.ecx + 0xC4u);  // 002BD0D4 mov edx, [ecx+0xC4]
    c.ebx = c.ebx + 1u;  // 002BD0DA inc ebx
    ua = c.ebx; ub = c.edx;
    W32(c.esp + 0x10u, c.ebx);  // 002BD0DD mov [esp+0x10], ebx
    if (ua != ub) goto loc_002BD060;  // 002BD0E1 jnz 0x002BD060
    c.ebp = Pop(c);  // 002BD0E7 pop ebp
loc_002BD0E8:
    c.edx = R32(c.ecx + 0xC4u);  // 002BD0E8 mov edx, [ecx+0xC4]
    W32(c.ecx + 0xE8u, c.edx);  // 002BD0EE mov [ecx+0xE8], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x80u)));  // 002BD0F4 mov dl, byte ptr [ecx+0x80]
    c.edi = Pop(c);  // 002BD0FA pop edi
    W8(c.eax + 0x3u, uint8_t((c.edx & 0xFF)));  // 002BD0FB mov byte ptr [eax+0x03], dl
    c.ecx = R32(c.ecx + 0x60u);  // 002BD0FE mov ecx, [ecx+0x60]
    c.esi = Pop(c);  // 002BD101 pop esi
    W32(c.eax + 0xCu, c.ecx);  // 002BD102 mov [eax+0x0C], ecx
    c.ebx = Pop(c);  // 002BD105 pop ebx
    c.ecx = Pop(c);  // 002BD106 pop ecx
    return Ret(c);  // 002BD107 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002BCDA0) { decomp::exact::PM_AddTouchEnt(ctx); }
DECOMP_FUNC(002BCF90) { decomp::exact::BG_PlayerStateToEntityState(ctx); }
