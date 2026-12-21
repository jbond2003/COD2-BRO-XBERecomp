// script / ORAN mission section, agent 2 round 48: oran level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// std_vector_Xlen_ORAN_4B1D30 (004B1D30): throws the vector length error: std_string_AssignN ("vector<T> too long"), std_exception_CtorString, then LIBCMT::_CxxThrowException (never returns; an SEH frame)
void std_vector_Xlen_ORAN_4B1D30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B1D30 push 0xFFFFFFFF
    Push(c, 0x343248u);  // 004B1D32 push 0x343248
    c.eax = R32(c.fs_base);  // 004B1D37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B1D3D push eax
    W32(c.fs_base, c.esp);  // 004B1D3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 004B1D45 sub esp, 0x44
    Push(c, 0x12u);  // 004B1D48 push 0x12
    Push(c, 0x831834u);  // 004B1D4A push 0x831834
    c.ecx = c.esp + 0x8u;  // 004B1D4F lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0xFu);  // 004B1D53 mov dword ptr [esp+0x20], 0x0F
    W32(c.esp + 0x1Cu, 0x0u);  // 004B1D5B mov dword ptr [esp+0x1C], 0x00
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 004B1D63 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x00015920, 0x004B1D6D);  // 004B1D68 call 0x00015920
    c.eax = c.esp;  // 004B1D6D lea eax, [esp]
    Push(c, c.eax);  // 004B1D70 push eax
    c.ecx = c.esp + 0x20u;  // 004B1D71 lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, 0x0u);  // 004B1D75 mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x00013D90, 0x004B1D82);  // 004B1D7D call 0x00013D90
    Push(c, 0x895AF4u);  // 004B1D82 push 0x895AF4
    c.ecx = c.esp + 0x20u;  // 004B1D87 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004B1D8B push ecx
    W32(c.esp + 0x24u, 0x7F7784u);  // 004B1D8C mov dword ptr [esp+0x24], 0x7F7784
    CallAt(c, 0x001F2302, 0x004B1D99);  // 004B1D94 call 0x001F2302
    x86_trap(c, 0x4B1D99, "int3");  // 004B1D99 int3
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B1D30) { decomp::std_vector_Xlen_ORAN_4B1D30(ctx); }
