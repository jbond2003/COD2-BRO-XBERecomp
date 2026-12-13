// agent 2, round 18: physics shape stubs before the support functions, drafted by tools/decomp/draft.py and reviewed
// against the game's listing, register for register (src/decomp/regs.h); checked with made-up cases
// (tools/decomp/tests/a2_r18.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// PhysShape7CC6C0_DeletingDtor (000ACBD0): (flags), this in ecx: the vtable set to 0x7cc6c0, the object freed
// (0x11050) when bit 0 of flags is set; returns this (ret 4)
void PhysShape7CC6C0_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 000ACBD5 push esi
    c.esi = c.ecx;  // 000ACBD6 mov esi, ecx
    W32(c.esi, 0x7CC6C0u);  // 000ACBD8 mov dword ptr [esi], 0x7CC6C0
    if ((ua & ub) != 0) {  // 000ACBDE jz 0x000ACBE9
        Push(c, c.esi);  // 000ACBE0 push esi
        CallAt(c, 0x00011050, 0x000ACBE6);  // 000ACBE1 call 0x00011050
        c.esp = c.esp + 0x4u;  // 000ACBE6 add esp, 0x04
    }
    c.eax = c.esi;  // 000ACBE9 mov eax, esi
    c.esi = Pop(c);  // 000ACBEB pop esi
    return Ret(c, 0x4);  // 000ACBEC ret 0x04
}

// PhysShape_GetVec10 (000ACBF0): (out, unused), this in ecx: the four words at +0x10 copied to out; returns out (ret
// 8)
void PhysShape_GetVec10(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000ACBF0 mov eax, [esp+0x04]
    c.ecx = c.ecx + 0x10u;  // 000ACBF4 add ecx, 0x10
    Push(c, c.esi);  // 000ACBF7 push esi
    c.esi = R32(c.ecx);  // 000ACBF8 mov esi, [ecx]
    c.edx = c.eax;  // 000ACBFA mov edx, eax
    W32(c.edx, c.esi);  // 000ACBFC mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 000ACBFE mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 000ACC01 mov [edx+0x04], esi
    c.esi = R32(c.ecx + 0x8u);  // 000ACC04 mov esi, [ecx+0x08]
    W32(c.edx + 0x8u, c.esi);  // 000ACC07 mov [edx+0x08], esi
    c.ecx = R32(c.ecx + 0xCu);  // 000ACC0A mov ecx, [ecx+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 000ACC0D mov [edx+0x0C], ecx
    c.esi = Pop(c);  // 000ACC10 pop esi
    return Ret(c, 0x8);  // 000ACC11 ret 0x08
}

// PhysShape_NoContactA (000ACC20): (4 args): al 0 (ret 0x10)
void PhysShape_NoContactA(X86Context& c) {
    SetLow8(c.eax, 0u);  // 000ACC20 xor al, al
    return Ret(c, 0x10);  // 000ACC22 ret 0x10
}

// PhysShape_NoContactB (000ACC30): (4 args): al 0 (ret 0x10)
void PhysShape_NoContactB(X86Context& c) {
    SetLow8(c.eax, 0u);  // 000ACC30 xor al, al
    return Ret(c, 0x10);  // 000ACC32 ret 0x10
}

// PhysShape_NoContact5 (000ACC40): (5 args): al 0 (ret 0x14)
void PhysShape_NoContact5(X86Context& c) {
    SetLow8(c.eax, 0u);  // 000ACC40 xor al, al
    return Ret(c, 0x14);  // 000ACC42 ret 0x14
}

// PhysShape_NoContactC (000ACC50): (4 args): al 0 (ret 0x10)
void PhysShape_NoContactC(X86Context& c) {
    SetLow8(c.eax, 0u);  // 000ACC50 xor al, al
    return Ret(c, 0x10);  // 000ACC52 ret 0x10
}

// PhysShape_NoContact2 (000ACC60): (2 args): al 0 (ret 8)
void PhysShape_NoContact2(X86Context& c) {
    SetLow8(c.eax, 0u);  // 000ACC60 xor al, al
    return Ret(c, 0x8);  // 000ACC62 ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000ACBD0) { decomp::PhysShape7CC6C0_DeletingDtor(ctx); }
DECOMP_FUNC(000ACBF0) { decomp::PhysShape_GetVec10(ctx); }
DECOMP_FUNC(000ACC20) { decomp::PhysShape_NoContactA(ctx); }
DECOMP_FUNC(000ACC30) { decomp::PhysShape_NoContactB(ctx); }
DECOMP_FUNC(000ACC40) { decomp::PhysShape_NoContact5(ctx); }
DECOMP_FUNC(000ACC50) { decomp::PhysShape_NoContactC(ctx); }
DECOMP_FUNC(000ACC60) { decomp::PhysShape_NoContact2(ctx); }
