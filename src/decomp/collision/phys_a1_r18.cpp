// collision / phys, agent 1 round 18: the physics shapes' small methods and the ragdoll contact clear, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses
// as the game. Named from their vtables, callees and data.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// PhysCounter_Add (0001B950): (ecx the object; n, ret 4) n added to +4
void PhysCounter_Add(X86Context& c) {
    c.edx = R32(c.ecx + 0x4u);  // 0001B950 mov edx, [ecx+0x04]
    c.eax = R32(c.esp + 0x4u);  // 0001B953 mov eax, [esp+0x04]
    c.edx = c.edx + c.eax;  // 0001B957 add edx, eax
    W32(c.ecx + 0x4u, c.edx);  // 0001B959 mov [ecx+0x04], edx
    return Ret(c, 0x4);  // 0001B95C ret 0x04
}

// PhysShape_GetQuat (0001B9B0): (ecx the shape; out, ret 8) the four words at +0x10 copied to out
void PhysShape_GetQuat(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0001B9B0 mov eax, [esp+0x04]
    c.ecx = c.ecx + 0x10u;  // 0001B9B4 add ecx, 0x10
    Push(c, c.esi);  // 0001B9B7 push esi
    c.esi = R32(c.ecx);  // 0001B9B8 mov esi, [ecx]
    c.edx = c.eax;  // 0001B9BA mov edx, eax
    W32(c.edx, c.esi);  // 0001B9BC mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0001B9BE mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0001B9C1 mov [edx+0x04], esi
    c.esi = R32(c.ecx + 0x8u);  // 0001B9C4 mov esi, [ecx+0x08]
    W32(c.edx + 0x8u, c.esi);  // 0001B9C7 mov [edx+0x08], esi
    c.ecx = R32(c.ecx + 0xCu);  // 0001B9CA mov ecx, [ecx+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 0001B9CD mov [edx+0x0C], ecx
    c.esi = Pop(c);  // 0001B9D0 pop esi
    return Ret(c, 0x8);  // 0001B9D1 ret 0x08
}

// PhysShape_ReturnFalse5 (0001BDA0): al 0 (five arguments popped)
void PhysShape_ReturnFalse5(X86Context& c) {
    SetLow8(c.eax, 0u);  // 0001BDA0 xor al, al
    return Ret(c, 0x14);  // 0001BDA2 ret 0x14
}

// PhysShape_ReturnFalse4 (0001BDB0): al 0 (four arguments popped)
void PhysShape_ReturnFalse4(X86Context& c) {
    SetLow8(c.eax, 0u);  // 0001BDB0 xor al, al
    return Ret(c, 0x10);  // 0001BDB2 ret 0x10
}

// PhysShape_GetType6 (0001BE30): eax 6 (the shape's type)
void PhysShape_GetType6(X86Context& c) {
    c.eax = 0x6u;  // 0001BE30 mov eax, 0x06
    return Ret(c);  // 0001BE35 ret
}

// PhysShape_NewRef (0001F170): (the target, ret 4) an 8-byte reference (Mem_AlignedAlloc) with the vtable 0x832760 and the target at +4; returns it
void PhysShape_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 0001F170 push 0x00
    Push(c, 0x4u);  // 0001F172 push 0x04
    Push(c, 0x8u);  // 0001F174 push 0x08
    CallAt(c, 0x00093950, 0x0001F17B);  // 0001F176 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0001F17B add esp, 0x0C
    if (c.eax != 0) {  // 0001F180 jz 0x0001F192
        c.ecx = R32(c.esp + 0x4u);  // 0001F182 mov ecx, [esp+0x04]
        W32(c.eax, 0x832760u);  // 0001F186 mov dword ptr [eax], 0x832760
        W32(c.eax + 0x4u, c.ecx);  // 0001F18C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0001F18F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 0001F192 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0001F196 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0001F199 ret 0x04
}

// PhysShapeIter_InRange (0001F1D0): (ecx the iterator) 1 when the index (+4) is below the count (+0x40) of its owner's (+8, +4) list, unsigned; else 0
void PhysShapeIter_InRange(X86Context& c) {
    c.eax = R32(c.ecx + 0x8u);  // 0001F1D0 mov eax, [ecx+0x08]
    c.edx = R32(c.eax + 0x4u);  // 0001F1D3 mov edx, [eax+0x04]
    c.eax = R32(c.ecx + 0x4u);  // 0001F1D6 mov eax, [ecx+0x04]
    c.eax = (c.eax < R32(c.edx + 0x40u)) ? 0xFFFFFFFFu : 0u;  // 0001F1DC sbb eax, eax
    c.eax = 0u - c.eax;  // 0001F1DE neg eax
    return Ret(c);  // 0001F1E0 ret
}

// Ragdoll_ClearContacts (0002ABB0): (eax the ragdoll) the nine contact words +0x4A0..+0x4C0 cleared (each written only when not already 0, the last always)
void Ragdoll_ClearContacts(X86Context& c) {
    c.edx = R32(c.eax + 0x4A0u);  // 0002ABB0 mov edx, [eax+0x4A0]
    c.ecx = 0u;  // 0002ABB6 xor ecx, ecx
    if (c.edx != c.ecx) {  // 0002ABBA jz 0x0002ABC2
        W32(c.eax + 0x4A0u, c.ecx);  // 0002ABBC mov [eax+0x4A0], ecx
    }
    if (R32(c.eax + 0x4A4u) != c.ecx) {  // 0002ABC8 jz 0x0002ABD0
        W32(c.eax + 0x4A4u, c.ecx);  // 0002ABCA mov [eax+0x4A4], ecx
    }
    if (R32(c.eax + 0x4A8u) != c.ecx) {  // 0002ABD6 jz 0x0002ABDE
        W32(c.eax + 0x4A8u, c.ecx);  // 0002ABD8 mov [eax+0x4A8], ecx
    }
    if (R32(c.eax + 0x4ACu) != c.ecx) {  // 0002ABE4 jz 0x0002ABEC
        W32(c.eax + 0x4ACu, c.ecx);  // 0002ABE6 mov [eax+0x4AC], ecx
    }
    if (R32(c.eax + 0x4B0u) != c.ecx) {  // 0002ABF2 jz 0x0002ABFA
        W32(c.eax + 0x4B0u, c.ecx);  // 0002ABF4 mov [eax+0x4B0], ecx
    }
    if (R32(c.eax + 0x4B4u) != c.ecx) {  // 0002AC00 jz 0x0002AC08
        W32(c.eax + 0x4B4u, c.ecx);  // 0002AC02 mov [eax+0x4B4], ecx
    }
    if (R32(c.eax + 0x4B8u) != c.ecx) {  // 0002AC0E jz 0x0002AC16
        W32(c.eax + 0x4B8u, c.ecx);  // 0002AC10 mov [eax+0x4B8], ecx
    }
    if (R32(c.eax + 0x4BCu) != c.ecx) {  // 0002AC1C jz 0x0002AC24
        W32(c.eax + 0x4BCu, c.ecx);  // 0002AC1E mov [eax+0x4BC], ecx
    }
    W32(c.eax + 0x4C0u, c.ecx);  // 0002AC24 mov [eax+0x4C0], ecx
    return Ret(c);  // 0002AC2A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0001B950) { decomp::PhysCounter_Add(ctx); }
DECOMP_FUNC(0001B9B0) { decomp::PhysShape_GetQuat(ctx); }
DECOMP_FUNC(0001BDA0) { decomp::PhysShape_ReturnFalse5(ctx); }
DECOMP_FUNC(0001BDB0) { decomp::PhysShape_ReturnFalse4(ctx); }
DECOMP_FUNC(0001BE30) { decomp::PhysShape_GetType6(ctx); }
DECOMP_FUNC(0001F170) { decomp::PhysShape_NewRef(ctx); }
DECOMP_FUNC(0001F1D0) { decomp::PhysShapeIter_InRange(ctx); }
DECOMP_FUNC(0002ABB0) { decomp::Ragdoll_ClearContacts(ctx); }
