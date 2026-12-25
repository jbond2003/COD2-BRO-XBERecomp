// anim / nal_codec, agent 1 round 95: the decoder's sizes
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// NalEntropy_SkipSizes (00080010): (the decoder) the two sizes rounded up to 4 and moved past the words this track holds
void NalEntropy_SkipSizes(X86Context& c) {
    bool f_8003D = false, f_8004C = false;
    c.ecx = R32(c.esp + 0x4u);  // 00080010 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx + 0xCu);  // 00080014 mov edx, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x8u);  // 00080017 mov eax, [ecx+0x08]
    Push(c, c.esi);  // 0008001A push esi
    c.esi = R32(c.edx);  // 0008001B mov esi, [edx]
    c.esi = c.esi + 0x3u;  // 0008001D add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 00080020 and esi, 0xFFFFFFFC
    c.esi = c.esi + 0x4u;  // 00080023 add esi, 0x04
    W32(c.edx, c.esi);  // 00080026 mov [edx], esi
    c.edx = R32(c.eax);  // 00080028 mov edx, [eax]
    c.edx = c.edx + 0x3u;  // 0008002A add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0008002D and edx, 0xFFFFFFFC
    W32(c.eax, c.edx);  // 00080030 mov [eax], edx
    c.esi = R32(c.ecx + 0x4u);  // 00080032 mov esi, [ecx+0x04]
    Push(c, c.edi);  // 00080035 push edi
    c.edi = R32(c.esi + 0x28u);  // 00080036 mov edi, [esi+0x28]
    c.edx = 0u;  // 00080039 xor edx, edx
    f_8003D = int32_t(c.edi) <= 0;  // 0008003B test edi, edi (the flags 0008003D uses)
    if (f_8003D) goto loc_0008004E;  // 0008003D jle 0x0008004E
loc_00080040:
    W32(c.eax, R32(c.eax) + 0x4u);  // 00080040 add dword ptr [eax], 0x04
    c.esi = R32(c.ecx + 0x4u);  // 00080043 mov esi, [ecx+0x04]
    c.edi = R32(c.esi + 0x28u);  // 00080046 mov edi, [esi+0x28]
    c.edx = c.edx + 1u;  // 00080049 inc edx
    f_8004C = int32_t(c.edx) < int32_t(c.edi);  // 0008004A cmp edx, edi (the flags 0008004C uses)
    if (f_8004C) goto loc_00080040;  // 0008004C jl 0x00080040
loc_0008004E:
    c.edi = Pop(c);  // 0008004E pop edi
    c.esi = Pop(c);  // 0008004F pop esi
    return Ret(c);  // 00080050 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00080010) { decomp::NalEntropy_SkipSizes(ctx); }
