// qcommon / zlib, agent 1 round 95: a dictionary set
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// inflate_set_dictionary (0005AD50): (the blocks' state, the dictionary, its size) a dictionary copied to the start of the window (+0x28), the read and the write place set behind it
void inflate_set_dictionary(X86Context& c) {
    c.edx = R32(c.esp + 0xCu);  // 0005AD50 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x4u);  // 0005AD54 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 0005AD58 push ebx
    Push(c, c.esi);  // 0005AD59 push esi
    c.esi = R32(c.esp + 0x10u);  // 0005AD5A mov esi, [esp+0x10]
    Push(c, c.edi);  // 0005AD5E push edi
    c.edi = R32(c.eax + 0x28u);  // 0005AD5F mov edi, [eax+0x28]
    c.ecx = c.edx;  // 0005AD62 mov ecx, edx
    c.ebx = c.ecx;  // 0005AD64 mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 0005AD66 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 0005AD69 rep movsd
    c.ecx = c.ebx;  // 0005AD6B mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 0005AD6D and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0005AD70 rep movsb
    c.ecx = R32(c.eax + 0x28u);  // 0005AD72 mov ecx, [eax+0x28]
    c.edi = Pop(c);  // 0005AD75 pop edi
    c.ecx = c.ecx + c.edx;  // 0005AD76 add ecx, edx
    c.esi = Pop(c);  // 0005AD78 pop esi
    W32(c.eax + 0x34u, c.ecx);  // 0005AD79 mov [eax+0x34], ecx
    W32(c.eax + 0x30u, c.ecx);  // 0005AD7C mov [eax+0x30], ecx
    c.ebx = Pop(c);  // 0005AD7F pop ebx
    return Ret(c);  // 0005AD80 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0005AD50) { decomp::inflate_set_dictionary(ctx); }
