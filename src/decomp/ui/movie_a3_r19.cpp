// ui / movie, agent 3 round 19: small functions (0x30FF00, 0x30FF40, 0x30FF50, 0x30FF80, 0x30FFB0, 0x30FFE0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// Movie_ReadFloat (0030FF00): (esi the reader, ecx the buffer) the next four bytes read as a float into xmm0
void Movie_ReadFloat(X86Context& c) {
    Push(c, c.ecx);  // 0030FF00 push ecx
    c.eax = R32(c.esi);  // 0030FF01 mov eax, [esi]
    c.edx = 0u;  // 0030FF03 xor edx, edx
    SetHigh8(c.edx, uint32_t(R8(c.eax + c.ecx * 1 + 0x3u)));  // 0030FF05 mov dh, byte ptr [eax+ecx*1+0x03]
    Push(c, c.edi);  // 0030FF09 push edi
    c.edi = uint32_t(R8(c.eax + c.ecx * 1 + 0x1u));  // 0030FF0A movzx edi, byte ptr [eax+ecx*1+0x01]
    SetLow8(c.edx, uint32_t(R8(c.eax + c.ecx * 1 + 0x2u)));  // 0030FF0F mov dl, byte ptr [eax+ecx*1+0x02]
    c.ecx = uint32_t(R8(c.eax + c.ecx * 1));  // 0030FF13 movzx ecx, byte ptr [eax+ecx*1]
    c.edx = c.edx << 8u;  // 0030FF17 shl edx, 0x08
    c.edx = c.edx | c.edi;  // 0030FF1A or edx, edi
    c.edx = c.edx << 8u;  // 0030FF1C shl edx, 0x08
    c.edx = c.edx | c.ecx;  // 0030FF1F or edx, ecx
    W32(c.esp + 0x4u, c.edx);  // 0030FF21 mov [esp+0x04], edx
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0030FF25 movss xmm0, dword ptr [esp+0x04]
    c.eax = c.eax + 0x4u;  // 0030FF2B add eax, 0x04
    W32(c.esi, c.eax);  // 0030FF2E mov [esi], eax
    c.edi = Pop(c);  // 0030FF30 pop edi
    c.ecx = Pop(c);  // 0030FF31 pop ecx
    return Ret(c);  // 0030FF32 ret
}

// Movie_ReadByte (0030FF40): (edx the reader, eax the buffer) the next byte read
void Movie_ReadByte(X86Context& c) {
    c.ecx = R32(c.edx);  // 0030FF40 mov ecx, [edx]
    SetLow8(c.eax, uint32_t(R8(c.ecx + c.eax * 1)));  // 0030FF42 mov al, byte ptr [ecx+eax*1]
    c.ecx = c.ecx + 1u;  // 0030FF45 inc ecx
    W32(c.edx, c.ecx);  // 0030FF46 mov [edx], ecx
    return Ret(c);  // 0030FF48 ret
}

// Movie_ReadInt (0030FF50): (esi the reader, eax the buffer) the next four bytes read as an int
void Movie_ReadInt(X86Context& c) {
    c.ecx = R32(c.esi);  // 0030FF50 mov ecx, [esi]
    c.edx = 0u;  // 0030FF52 xor edx, edx
    SetHigh8(c.edx, uint32_t(R8(c.ecx + c.eax * 1 + 0x3u)));  // 0030FF54 mov dh, byte ptr [ecx+eax*1+0x03]
    Push(c, c.edi);  // 0030FF58 push edi
    c.edi = uint32_t(R8(c.ecx + c.eax * 1 + 0x1u));  // 0030FF59 movzx edi, byte ptr [ecx+eax*1+0x01]
    c.ecx = c.ecx + 0x4u;  // 0030FF5E add ecx, 0x04
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1 - 0x2u)));  // 0030FF61 mov dl, byte ptr [ecx+eax*1-0x02]
    c.eax = uint32_t(R8(c.ecx + c.eax * 1 - 0x4u));  // 0030FF65 movzx eax, byte ptr [ecx+eax*1-0x04]
    W32(c.esi, c.ecx);  // 0030FF6A mov [esi], ecx
    c.edx = c.edx << 8u;  // 0030FF6C shl edx, 0x08
    c.edx = c.edx | c.edi;  // 0030FF6F or edx, edi
    c.edx = c.edx << 8u;  // 0030FF71 shl edx, 0x08
    c.eax = c.eax | c.edx;  // 0030FF74 or eax, edx
    c.edi = Pop(c);  // 0030FF76 pop edi
    return Ret(c);  // 0030FF77 ret
}

// Movie_FindTrack (0030FF80): (ecx the movie) the index of the matching pointer in its +0xC list of +0x14 entries; -1
// when absent
void Movie_FindTrack(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 0030FF80 mov edx, [ecx+0x0C]
    Push(c, c.edi);  // 0030FF83 push edi
    c.edi = R32(c.ecx + 0x14u);  // 0030FF84 mov edi, [ecx+0x14]
    c.ecx = c.edx;  // 0030FF87 mov ecx, edx
    c.eax = c.edx;  // 0030FF89 mov eax, edx
    c.ecx = c.ecx + c.edi * 4;  // 0030FF8B lea ecx, [ecx+edi*4]
    if (c.eax == c.ecx) goto loc_0030FF9D;  // 0030FF90 jz 0x0030FF9D
loc_0030FF92:
    if (c.esi == R32(c.eax)) goto loc_0030FFA2;  // 0030FF94 jz 0x0030FFA2
    c.eax = c.eax + 0x4u;  // 0030FF96 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0030FF92;  // 0030FF9B jnz 0x0030FF92
loc_0030FF9D:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0030FF9D or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 0030FFA0 pop edi
    return Ret(c);  // 0030FFA1 ret
loc_0030FFA2:
    c.eax = c.eax - c.edx;  // 0030FFA2 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0030FFA4 sar eax, 0x02
    c.edi = Pop(c);  // 0030FFA7 pop edi
    return Ret(c);  // 0030FFA8 ret
}

// Movie_FindFrame (0030FFB0): (ecx the list) the index of the matching pointer among its +8 entries; -1 when absent
void Movie_FindFrame(X86Context& c) {
    c.edx = R32(c.ecx);  // 0030FFB0 mov edx, [ecx]
    c.ecx = R32(c.ecx + 0x8u);  // 0030FFB2 mov ecx, [ecx+0x08]
    c.eax = c.edx;  // 0030FFB5 mov eax, edx
    c.ecx = c.edx + c.ecx * 4;  // 0030FFB7 lea ecx, [edx+ecx*4]
    if (c.eax == c.ecx) goto loc_0030FFCB;  // 0030FFBC jz 0x0030FFCB
    c.edi = c.edi;  // 0030FFBE mov edi, edi
loc_0030FFC0:
    if (c.esi == R32(c.eax)) goto loc_0030FFCF;  // 0030FFC2 jz 0x0030FFCF
    c.eax = c.eax + 0x4u;  // 0030FFC4 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0030FFC0;  // 0030FFC9 jnz 0x0030FFC0
loc_0030FFCB:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0030FFCB or eax, 0xFFFFFFFF
    return Ret(c);  // 0030FFCE ret
loc_0030FFCF:
    c.eax = c.eax - c.edx;  // 0030FFCF sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0030FFD1 sar eax, 0x02
    return Ret(c);  // 0030FFD4 ret
}

// Movie_BroadcastToTracks (0030FFE0): (edi the list; ret 4) method 4 of each entry called with the argument
void Movie_BroadcastToTracks(X86Context& c) {
    c.eax = R32(c.edi + 0x8u);  // 0030FFE0 mov eax, [edi+0x08]
    Push(c, c.esi);  // 0030FFE3 push esi
    c.esi = 0u;  // 0030FFE4 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00310004;  // 0030FFE8 jbe 0x00310004
    Push(c, c.ebx);  // 0030FFEA push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0030FFEB mov ebx, [esp+0x0C]
loc_0030FFF0:
    c.eax = R32(c.edi);  // 0030FFF0 mov eax, [edi]
    c.ecx = R32(c.eax + c.esi * 4);  // 0030FFF2 mov ecx, [eax+esi*4]
    c.edx = R32(c.ecx);  // 0030FFF5 mov edx, [ecx]
    Push(c, c.ebx);  // 0030FFF7 push ebx
    CallAt(c, R32(c.edx + 0x4u), 0x0030FFFB);  // 0030FFF8 call [edx+0x04]
    c.eax = R32(c.edi + 0x8u);  // 0030FFFB mov eax, [edi+0x08]
    c.esi = c.esi + 1u;  // 0030FFFE inc esi
    if (c.esi < c.eax) goto loc_0030FFF0;  // 00310001 jb 0x0030FFF0
    c.ebx = Pop(c);  // 00310003 pop ebx
loc_00310004:
    c.esi = Pop(c);  // 00310004 pop esi
    return Ret(c, 0x4);  // 00310005 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030FF00) { decomp::Movie_ReadFloat(ctx); }
DECOMP_FUNC(0030FF40) { decomp::Movie_ReadByte(ctx); }
DECOMP_FUNC(0030FF50) { decomp::Movie_ReadInt(ctx); }
DECOMP_FUNC(0030FF80) { decomp::Movie_FindTrack(ctx); }
DECOMP_FUNC(0030FFB0) { decomp::Movie_FindFrame(ctx); }
DECOMP_FUNC(0030FFE0) { decomp::Movie_BroadcastToTracks(ctx); }
