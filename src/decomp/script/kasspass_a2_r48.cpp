// script / KASSPASS mission section, agent 2 round 48: kasspass level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// std_vector_Xlen_KASSPASS_52DF60 (0052DF60): throws the vector length error: std_string_AssignN ("vector<T> too long"), std_exception_CtorString, then LIBCMT::_CxxThrowException (never returns; an SEH frame)
void std_vector_Xlen_KASSPASS_52DF60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052DF60 push 0xFFFFFFFF
    Push(c, 0x349268u);  // 0052DF62 push 0x349268
    c.eax = R32(c.fs_base);  // 0052DF67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052DF6D push eax
    W32(c.fs_base, c.esp);  // 0052DF6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 0052DF75 sub esp, 0x44
    Push(c, 0x12u);  // 0052DF78 push 0x12
    Push(c, 0x831834u);  // 0052DF7A push 0x831834
    c.ecx = c.esp + 0x8u;  // 0052DF7F lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0xFu);  // 0052DF83 mov dword ptr [esp+0x20], 0x0F
    W32(c.esp + 0x1Cu, 0x0u);  // 0052DF8B mov dword ptr [esp+0x1C], 0x00
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 0052DF93 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x00015920, 0x0052DF9D);  // 0052DF98 call 0x00015920
    c.eax = c.esp;  // 0052DF9D lea eax, [esp]
    Push(c, c.eax);  // 0052DFA0 push eax
    c.ecx = c.esp + 0x20u;  // 0052DFA1 lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, 0x0u);  // 0052DFA5 mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x00013D90, 0x0052DFB2);  // 0052DFAD call 0x00013D90
    Push(c, 0x895AF4u);  // 0052DFB2 push 0x895AF4
    c.ecx = c.esp + 0x20u;  // 0052DFB7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0052DFBB push ecx
    W32(c.esp + 0x24u, 0x7F7784u);  // 0052DFBC mov dword ptr [esp+0x24], 0x7F7784
    CallAt(c, 0x001F2302, 0x0052DFC9);  // 0052DFC4 call 0x001F2302
    x86_trap(c, 0x52DFC9, "int3");  // 0052DFC9 int3
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0052DF60) { decomp::std_vector_Xlen_KASSPASS_52DF60(ctx); }
