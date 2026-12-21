// script / LIBEATOR mission section, agent 2 round 48: libeator level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// std_vector_Xlen_LIBEATOR_5B4FB0 (005B4FB0): throws the vector length error: std_string_AssignN ("vector<T> too long"), std_exception_CtorString, then LIBCMT::_CxxThrowException (never returns; an SEH frame)
void std_vector_Xlen_LIBEATOR_5B4FB0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B4FB0 push 0xFFFFFFFF
    Push(c, 0x34E068u);  // 005B4FB2 push 0x34E068
    c.eax = R32(c.fs_base);  // 005B4FB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B4FBD push eax
    W32(c.fs_base, c.esp);  // 005B4FBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 005B4FC5 sub esp, 0x44
    Push(c, 0x12u);  // 005B4FC8 push 0x12
    Push(c, 0x831834u);  // 005B4FCA push 0x831834
    c.ecx = c.esp + 0x8u;  // 005B4FCF lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0xFu);  // 005B4FD3 mov dword ptr [esp+0x20], 0x0F
    W32(c.esp + 0x1Cu, 0x0u);  // 005B4FDB mov dword ptr [esp+0x1C], 0x00
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 005B4FE3 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x00015920, 0x005B4FED);  // 005B4FE8 call 0x00015920
    c.eax = c.esp;  // 005B4FED lea eax, [esp]
    Push(c, c.eax);  // 005B4FF0 push eax
    c.ecx = c.esp + 0x20u;  // 005B4FF1 lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, 0x0u);  // 005B4FF5 mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x00013D90, 0x005B5002);  // 005B4FFD call 0x00013D90
    Push(c, 0x895AF4u);  // 005B5002 push 0x895AF4
    c.ecx = c.esp + 0x20u;  // 005B5007 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005B500B push ecx
    W32(c.esp + 0x24u, 0x7F7784u);  // 005B500C mov dword ptr [esp+0x24], 0x7F7784
    CallAt(c, 0x001F2302, 0x005B5019);  // 005B5014 call 0x001F2302
    x86_trap(c, 0x5B5019, "int3");  // 005B5019 int3
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B4FB0) { decomp::std_vector_Xlen_LIBEATOR_5B4FB0(ctx); }
