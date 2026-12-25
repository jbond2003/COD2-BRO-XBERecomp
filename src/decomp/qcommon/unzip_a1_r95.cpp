// qcommon / unzip, agent 1 round 95: the zip's first file
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// unzGoToFirstFile (00057210): (the zip file) the zip's first file made the current one and its header read; -102 without a zip
void unzGoToFirstFile(X86Context& c) {
    Push(c, c.esi);  // 00057210 push esi
    c.esi = R32(c.esp + 0x8u);  // 00057211 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 00057217 jnz 0x00057220
        c.eax = 0xFFFFFF9Au;  // 00057219 mov eax, 0xFFFFFF9A
        c.esi = Pop(c);  // 0005721E pop esi
        return Ret(c);  // 0005721F ret
    }
    c.eax = R32(c.esi + 0x24u);  // 00057220 mov eax, [esi+0x24]
    Push(c, 0x0u);  // 00057223 push 0x00
    Push(c, 0x0u);  // 00057225 push 0x00
    Push(c, 0x0u);  // 00057227 push 0x00
    Push(c, 0x0u);  // 00057229 push 0x00
    Push(c, 0x0u);  // 0005722B push 0x00
    Push(c, 0x0u);  // 0005722D push 0x00
    c.ecx = c.esi + 0x78u;  // 0005722F lea ecx, [esi+0x78]
    Push(c, c.ecx);  // 00057232 push ecx
    c.edx = c.esi + 0x28u;  // 00057233 lea edx, [esi+0x28]
    W32(c.esi + 0x14u, c.eax);  // 00057236 mov [esi+0x14], eax
    Push(c, c.edx);  // 00057239 push edx
    c.eax = c.esi;  // 0005723A mov eax, esi
    W32(c.esi + 0x10u, 0x0u);  // 0005723C mov dword ptr [esi+0x10], 0x00
    CallAt(c, 0x00056E10, 0x00057248);  // 00057243 call 0x00056E10
    c.ecx = 0u;  // 00057248 xor ecx, ecx
    c.esp = c.esp + 0x20u;  // 0005724A add esp, 0x20
    SetLow8(c.ecx, (c.eax == 0) ? 1u : 0u);  // 0005724F setz cl
    W32(c.esi + 0x18u, c.ecx);  // 00057252 mov [esi+0x18], ecx
    c.esi = Pop(c);  // 00057255 pop esi
    return Ret(c);  // 00057256 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00057210) { decomp::unzGoToFirstFile(ctx); }
