// renderer/ngl: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Manager_DeletingDtor (00085A10)
// a manager's deleting destructor (the NGL and animation managers: thiscall, the flags on the stack): its tree at +4
// destroyed (`tree_dtor`, ecx the tree), its vtable set back to its base class's, and the manager itself freed
// (Mem_AlignedFree 0x939b0, cdecl) when bit 0 of the flags is set. Returns the manager
void Manager_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00085A10 push esi
    c.esi = c.ecx;  // 00085A11 mov esi, ecx
    c.ecx = c.esi + 0x4u;  // 00085A13 lea ecx, [esi+0x04]
    CallAt(c, 0x00083C60, 0x00085A1B);  // 00085A16 call 0x00083C60
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x8381F0u);  // 00085A20 mov dword ptr [esi], 0x8381F0
    if ((ua & ub) != 0) {  // 00085A26 jz 0x00085A31
        Push(c, c.esi);  // 00085A28 push esi
        CallAt(c, 0x000939B0, 0x00085A2E);  // 00085A29 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00085A2E add esp, 0x04
    }
    c.eax = c.esi;  // 00085A31 mov eax, esi
    c.esi = Pop(c);  // 00085A33 pop esi
    return Ret(c, 0x4);  // 00085A34 ret 0x04
}

// Manager_DeletingDtor_00085A40 (00085A40)
// a manager's deleting destructor (the NGL and animation managers: thiscall, the flags on the stack): its tree at +4
// destroyed (`tree_dtor`, ecx the tree), its vtable set back to its base class's, and the manager itself freed
// (Mem_AlignedFree 0x939b0, cdecl) when bit 0 of the flags is set. Returns the manager
void Manager_DeletingDtor_00085A40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00085A40 push esi
    c.esi = c.ecx;  // 00085A41 mov esi, ecx
    c.ecx = c.esi + 0x4u;  // 00085A43 lea ecx, [esi+0x04]
    CallAt(c, 0x00083CA0, 0x00085A4B);  // 00085A46 call 0x00083CA0
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x838160u);  // 00085A50 mov dword ptr [esi], 0x838160
    if ((ua & ub) != 0) {  // 00085A56 jz 0x00085A61
        Push(c, c.esi);  // 00085A58 push esi
        CallAt(c, 0x000939B0, 0x00085A5E);  // 00085A59 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00085A5E add esp, 0x04
    }
    c.eax = c.esi;  // 00085A61 mov eax, esi
    c.esi = Pop(c);  // 00085A63 pop esi
    return Ret(c, 0x4);  // 00085A64 ret 0x04
}

// Manager_DeletingDtor_00085A70 (00085A70)
// a manager's deleting destructor (the NGL and animation managers: thiscall, the flags on the stack): its tree at +4
// destroyed (`tree_dtor`, ecx the tree), its vtable set back to its base class's, and the manager itself freed
// (Mem_AlignedFree 0x939b0, cdecl) when bit 0 of the flags is set. Returns the manager
void Manager_DeletingDtor_00085A70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00085A70 push esi
    c.esi = c.ecx;  // 00085A71 mov esi, ecx
    c.ecx = c.esi + 0x4u;  // 00085A73 lea ecx, [esi+0x04]
    CallAt(c, 0x00083C60, 0x00085A7B);  // 00085A76 call 0x00083C60
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x8380F4u);  // 00085A80 mov dword ptr [esi], 0x8380F4
    if ((ua & ub) != 0) {  // 00085A86 jz 0x00085A91
        Push(c, c.esi);  // 00085A88 push esi
        CallAt(c, 0x000939B0, 0x00085A8E);  // 00085A89 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00085A8E add esp, 0x04
    }
    c.eax = c.esi;  // 00085A91 mov eax, esi
    c.esi = Pop(c);  // 00085A93 pop esi
    return Ret(c, 0x4);  // 00085A94 ret 0x04
}

// Manager_DeletingDtor_00085AA0 (00085AA0)
// a manager's deleting destructor (the NGL and animation managers: thiscall, the flags on the stack): its tree at +4
// destroyed (`tree_dtor`, ecx the tree), its vtable set back to its base class's, and the manager itself freed
// (Mem_AlignedFree 0x939b0, cdecl) when bit 0 of the flags is set. Returns the manager
void Manager_DeletingDtor_00085AA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00085AA0 push esi
    c.esi = c.ecx;  // 00085AA1 mov esi, ecx
    c.ecx = c.esi + 0x4u;  // 00085AA3 lea ecx, [esi+0x04]
    CallAt(c, 0x00083CA0, 0x00085AAB);  // 00085AA6 call 0x00083CA0
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x838294u);  // 00085AB0 mov dword ptr [esi], 0x838294
    if ((ua & ub) != 0) {  // 00085AB6 jz 0x00085AC1
        Push(c, c.esi);  // 00085AB8 push esi
        CallAt(c, 0x000939B0, 0x00085ABE);  // 00085AB9 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00085ABE add esp, 0x04
    }
    c.eax = c.esi;  // 00085AC1 mov eax, esi
    c.esi = Pop(c);  // 00085AC3 pop esi
    return Ret(c, 0x4);  // 00085AC4 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00085A10) { decomp::exact::Manager_DeletingDtor(ctx); }
DECOMP_FUNC(00085A40) { decomp::exact::Manager_DeletingDtor_00085A40(ctx); }
DECOMP_FUNC(00085A70) { decomp::exact::Manager_DeletingDtor_00085A70(ctx); }
DECOMP_FUNC(00085AA0) { decomp::exact::Manager_DeletingDtor_00085AA0(ctx); }
