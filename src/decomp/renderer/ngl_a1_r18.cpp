// renderer / ngl, agent 1 round 18: the poly vertex list's writer, reference and range test, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses
// as the game. Named from their vtables, callees and data.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// nglPolyVertexList_NewWriter (000296B0): (ecx the list; out, ret 4) a writer record on the stack (the vtable 0x83BE3C, the list, index 0) cloned through that vtable's +4 (nglPolyVertexWriter_Clone, called from 0x83BE40); the clone written to out; returns out
void nglPolyVertexList_NewWriter(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 000296B0 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 000296B3 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 000296B7 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 000296BA mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x83BE3Cu);  // 000296C2 mov dword ptr [esp], 0x83BE3C
    CallAt(c, R32(0x83BE40u), 0x000296CF);  // 000296C9 call [0x0083BE40]
    c.ecx = R32(c.esp + 0x10u);  // 000296CF mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 000296D3 mov [ecx], eax
    c.eax = c.ecx;  // 000296D5 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 000296D7 add esp, 0x0C
    return Ret(c, 0x4);  // 000296DA ret 0x04
}

// nglPolyVertexList_NewRef (000296E0): (the list, ret 4) an 8-byte reference (Mem_AlignedAlloc) with the vtable 0x83BE78 and the list at +4; returns it
void nglPolyVertexList_NewRef(X86Context& c) {
    Push(c, 0x0u);  // 000296E0 push 0x00
    Push(c, 0x4u);  // 000296E2 push 0x04
    Push(c, 0x8u);  // 000296E4 push 0x08
    CallAt(c, 0x00093950, 0x000296EB);  // 000296E6 call 0x00093950
    c.esp = c.esp + 0xCu;  // 000296EB add esp, 0x0C
    if (c.eax != 0) {  // 000296F0 jz 0x00029702
        c.ecx = R32(c.esp + 0x4u);  // 000296F2 mov ecx, [esp+0x04]
        W32(c.eax, 0x83BE78u);  // 000296F6 mov dword ptr [eax], 0x83BE78
        W32(c.eax + 0x4u, c.ecx);  // 000296FC mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 000296FF ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 00029702 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00029706 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 00029709 ret 0x04
}

// nglPolyVertexWriter_InRange (00029740): (ecx the writer) 1 when its index (+8) is below the vertex count (+0x40) of its list's (+4, +4) record, unsigned; else 0
void nglPolyVertexWriter_InRange(X86Context& c) {
    c.eax = R32(c.ecx + 0x4u);  // 00029740 mov eax, [ecx+0x04]
    c.edx = R32(c.eax + 0x4u);  // 00029743 mov edx, [eax+0x04]
    c.eax = R32(c.ecx + 0x8u);  // 00029746 mov eax, [ecx+0x08]
    c.eax = (c.eax < R32(c.edx + 0x40u)) ? 0xFFFFFFFFu : 0u;  // 0002974C sbb eax, eax
    c.eax = 0u - c.eax;  // 0002974E neg eax
    return Ret(c);  // 00029750 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000296B0) { decomp::nglPolyVertexList_NewWriter(ctx); }
DECOMP_FUNC(000296E0) { decomp::nglPolyVertexList_NewRef(ctx); }
DECOMP_FUNC(00029740) { decomp::nglPolyVertexWriter_InRange(ctx); }
