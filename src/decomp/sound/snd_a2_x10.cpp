// sound/snd: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SndBank_AddLoadRequest (000C5B90)
// a bank load request added for `file` (-1: eax -1) in the first free slot of the 12 at 0x8bd770: its handle the
// slot's next generation (a multiple of 12 above the old one, plus the slot) << 16 | 0xffff, the owner, file, offset
// and callback kept, the request number from 0x90a93c, state 1; eax the handle, -1 when no slot is free
void SndBank_AddLoadRequest(X86Context& c) {
    Push(c, c.edi);  // 000C5B90 push edi
    c.edi = R32(c.esp + 0xCu);  // 000C5B91 mov edi, [esp+0x0C]
    if (c.edi == 0xFFFFFFFFu) {  // 000C5B98 jnz 0x000C5B9E
        c.eax = c.eax | c.edi;  // 000C5B9A or eax, edi
        c.edi = Pop(c);  // 000C5B9C pop edi
        return Ret(c);  // 000C5B9D ret
    }
    Push(c, c.esi);  // 000C5B9E push esi
    c.esi = 0u;  // 000C5B9F xor esi, esi
    c.ecx = 0x8BD770u;  // 000C5BA1 mov ecx, 0x8BD770
loc_000C5BA6:
    c.eax = R32(c.ecx + 0x4u);  // 000C5BA6 mov eax, [ecx+0x04]
    if (c.eax != 0) {  // 000C5BAB jz 0x000C5BBF
        c.ecx = c.ecx + 0x20u;  // 000C5BAD add ecx, 0x20
        c.esi = c.esi + 1u;  // 000C5BB0 inc esi
        if (int32_t(c.ecx) < int32_t(0x8BD8F0u)) goto loc_000C5BA6;  // 000C5BB7 jl 0x000C5BA6
        c.esi = Pop(c);  // 000C5BB9 pop esi
        c.eax = c.eax | 0xFFFFFFFFu;  // 000C5BBA or eax, 0xFFFFFFFF
        c.edi = Pop(c);  // 000C5BBD pop edi
        return Ret(c);  // 000C5BBE ret
    }
    c.edx = uint32_t(R16(c.ecx + 0x2u));  // 000C5BBF movzx edx, word ptr [ecx+0x02]
    c.eax = 0xAAAAAAABu;  // 000C5BC3 mov eax, 0xAAAAAAAB
    { const uint64_t p = uint64_t(c.eax) * c.edx; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 000C5BC8 mul edx
    c.edx = c.edx >> 3u;  // 000C5BCA shr edx, 0x03
    c.edx = c.edx + 1u;  // 000C5BCD inc edx
    c.eax = c.edx + c.edx * 2;  // 000C5BCE lea eax, [edx+edx*2]
    c.edx = R32(c.esp + 0xCu);  // 000C5BD1 mov edx, [esp+0x0C]
    c.eax = c.eax << 18u;  // 000C5BD5 shl eax, 0x12
    W32(c.ecx + 0x8u, c.edx);  // 000C5BD8 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x14u);  // 000C5BDB mov edx, [esp+0x14]
    c.eax = c.eax & 0x7FFF0000u;  // 000C5BDF and eax, 0x7FFF0000
    c.esi = c.esi << 16u;  // 000C5BE4 shl esi, 0x10
    W32(c.ecx + 0x10u, c.edx);  // 000C5BE7 mov [ecx+0x10], edx
    c.edx = R32(0x90A93Cu);  // 000C5BEA mov edx, [0x0090A93C]
    c.eax = c.eax + c.esi;  // 000C5BF0 add eax, esi
    c.eax = c.eax | 0xFFFFu;  // 000C5BF2 or eax, 0xFFFF
    W32(c.ecx + 0x14u, c.edx);  // 000C5BF7 mov [ecx+0x14], edx
    c.edx = c.edx + 1u;  // 000C5BFA inc edx
    W32(0x90A93Cu, c.edx);  // 000C5BFB mov [0x0090A93C], edx
    c.edx = R32(c.esp + 0x18u);  // 000C5C01 mov edx, [esp+0x18]
    c.esi = Pop(c);  // 000C5C05 pop esi
    W32(c.ecx + 0xCu, c.edi);  // 000C5C06 mov [ecx+0x0C], edi
    W32(c.ecx, c.eax);  // 000C5C09 mov [ecx], eax
    W32(c.ecx + 0x4u, 0x1u);  // 000C5C0B mov dword ptr [ecx+0x04], 0x01
    W32(c.ecx + 0x18u, 0x0u);  // 000C5C12 mov dword ptr [ecx+0x18], 0x00
    W32(c.ecx + 0x1Cu, c.edx);  // 000C5C19 mov [ecx+0x1C], edx
    c.edi = Pop(c);  // 000C5C1C pop edi
    return Ret(c);  // 000C5C1D ret
}

// SndMem_Compact (000C8180)
// the sound memory's block table (0x91f548, 64 sizes, bit 31 freed) tidied: freed blocks dropped from the top of the
// low stack (0x8bed08, last used index) and the bottom of the high stack (0x8bed04, first used index); `low` gets the
// low blocks' total, `high` the memory size less the high blocks; eax (and 0x91f650) the space between
void SndMem_Compact(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x8BED08u);  // 000C8180 mov eax, [0x008BED08]
    c.ecx = R32(0x91F64Cu);  // 000C8185 mov ecx, [0x0091F64C]
    Push(c, c.ebx);  // 000C818B push ebx
    Push(c, c.esi);  // 000C818C push esi
    Push(c, c.edi);  // 000C818D push edi
    c.edi = 0u;  // 000C818E xor edi, edi
    c.edx = 0u;  // 000C8190 xor edx, edx
    ua = c.eax; ub = c.edi;
    c.esi = 0x80000000u;  // 000C8194 mov esi, 0x80000000
    if (int32_t(ua) < int32_t(ub)) goto loc_000C81B3;  // 000C8199 jl 0x000C81B3
    goto loc_000C81A0;  // 000C819B jmp 0x000C81A0
loc_000C81A0:
    if ((R32(c.eax * 4 + 0x91F548u) & c.esi) == 0) goto loc_000C81B3;  // 000C81A7 jz 0x000C81B3
    c.eax = c.eax - 1u;  // 000C81A9 dec eax
    ua = c.eax;
    W32(c.eax * 4 + 0x91F54Cu, c.edi);  // 000C81AA mov [eax*4+0x91F54C], edi
    if (int32_t(ua) >= 0) goto loc_000C81A0;  // 000C81B1 jns 0x000C81A0
loc_000C81B3:
    ua = c.eax; ub = c.edi;
    W32(0x8BED08u, c.eax);  // 000C81B5 mov [0x008BED08], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_000C81D2;  // 000C81BA jl 0x000C81D2
    // 000C81BC lea esp, [esp] (filler)
loc_000C81C0:
    c.ebx = R32(c.eax * 4 + 0x91F548u);  // 000C81C0 mov ebx, [eax*4+0x91F548]
    c.ebx = c.ebx & 0x7FFFFFFFu;  // 000C81C7 and ebx, 0x7FFFFFFF
    c.edx = c.edx + c.ebx;  // 000C81CD add edx, ebx
    c.eax = c.eax - 1u;  // 000C81CF dec eax
    if (int32_t(c.eax) >= 0) goto loc_000C81C0;  // 000C81D0 jns 0x000C81C0
loc_000C81D2:
    c.eax = R32(0x8BED04u);  // 000C81D2 mov eax, [0x008BED04]
    if (int32_t(c.eax) >= int32_t(0x40u)) goto loc_000C81F6;  // 000C81DA jnl 0x000C81F6
    // 000C81DC lea esp, [esp] (filler)
loc_000C81E0:
    if ((R32(c.eax * 4 + 0x91F548u) & c.esi) == 0) goto loc_000C81F6;  // 000C81E7 jz 0x000C81F6
    W32(c.eax * 4 + 0x91F548u, c.edi);  // 000C81E9 mov [eax*4+0x91F548], edi
    c.eax = c.eax + 1u;  // 000C81F0 inc eax
    if (int32_t(c.eax) < int32_t(0x40u)) goto loc_000C81E0;  // 000C81F4 jl 0x000C81E0
loc_000C81F6:
    ua = c.eax; ub = 0x40u;
    W32(0x8BED04u, c.eax);  // 000C81F9 mov [0x008BED04], eax
    if (int32_t(ua) >= int32_t(ub)) goto loc_000C8224;  // 000C81FE jnl 0x000C8224
    c.eax = c.eax * 4 + 0x91F548u;  // 000C8200 lea eax, [eax*4+0x91F548]
    goto loc_000C8210;  // 000C8207 jmp 0x000C8210
loc_000C8210:
    c.esi = R32(c.eax);  // 000C8210 mov esi, [eax]
    c.esi = c.esi & 0x7FFFFFFFu;  // 000C8212 and esi, 0x7FFFFFFF
    c.eax = c.eax + 0x4u;  // 000C8218 add eax, 0x04
    c.ecx = c.ecx - c.esi;  // 000C821B sub ecx, esi
    if (int32_t(c.eax) < int32_t(0x91F648u)) goto loc_000C8210;  // 000C8222 jl 0x000C8210
loc_000C8224:
    c.eax = R32(c.esp + 0x10u);  // 000C8224 mov eax, [esp+0x10]
    if (c.eax != c.edi) {  // 000C822A jz 0x000C822E
        W32(c.eax, c.edx);  // 000C822C mov [eax], edx
    }
    c.eax = R32(c.esp + 0x14u);  // 000C822E mov eax, [esp+0x14]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 000C8234 pop edi
    c.esi = Pop(c);  // 000C8235 pop esi
    c.ebx = Pop(c);  // 000C8236 pop ebx
    if (ua != ub) {  // 000C8237 jz 0x000C823B
        W32(c.eax, c.ecx);  // 000C8239 mov [eax], ecx
    }
    c.ecx = c.ecx - c.edx;  // 000C823B sub ecx, edx
    c.eax = c.ecx;  // 000C823D mov eax, ecx
    W32(0x91F650u, c.eax);  // 000C823F mov [0x0091F650], eax
    return Ret(c);  // 000C8244 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000C5B90) { decomp::exact::SndBank_AddLoadRequest(ctx); }
DECOMP_FUNC(000C8180) { decomp::exact::SndMem_Compact(ctx); }
