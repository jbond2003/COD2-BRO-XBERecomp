// script / runtime, agent 2 round 51: a script thread's entry
// (functions dropped in earlier rounds because they drive the host's sound, device, files or memory; checked with every
// such call stood in). Drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line
// keeps the instruction it comes from): the same registers, pushes and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Scr_ThreadEntry (001FA400): (ecx the thread object) runs the thread's function (its vtable +4) inside an SEH frame, from Scr_ResumeThread
void Scr_ThreadEntry(X86Context& c) {
    Push(c, c.ebp);  // 001FA400 push ebp
    c.ebp = c.esp;  // 001FA401 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 001FA403 push 0xFFFFFFFF
    Push(c, 0x3723B0u);  // 001FA405 push 0x3723B0
    c.eax = R32(c.fs_base);  // 001FA40A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001FA410 push eax
    W32(c.fs_base, c.esp);  // 001FA411 mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001FA418 push ecx
    Push(c, c.ebx);  // 001FA419 push ebx
    Push(c, c.esi);  // 001FA41A push esi
    Push(c, c.edi);  // 001FA41B push edi
    W32(c.ebp - 0x10u, c.esp);  // 001FA41C mov [ebp-0x10], esp
    W32(c.ebp - 0x4u, 0x0u);  // 001FA41F mov dword ptr [ebp-0x04], 0x00
    c.eax = R32(c.ecx);  // 001FA426 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x4u), 0x001FA42B);  // 001FA428 call [eax+0x04]
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 001FA42B mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.ecx = R32(c.ebp - 0xCu);  // 001FA432 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 001FA435 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 001FA43C pop edi
    c.esi = Pop(c);  // 001FA43D pop esi
    c.ebx = Pop(c);  // 001FA43E pop ebx
    c.esp = c.ebp;  // 001FA43F mov esp, ebp
    c.ebp = Pop(c);  // 001FA441 pop ebp
    return Ret(c);  // 001FA442 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001FA400) { decomp::Scr_ThreadEntry(ctx); }
