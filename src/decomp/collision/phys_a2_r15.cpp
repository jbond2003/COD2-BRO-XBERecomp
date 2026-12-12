// agent 2, round 15: the physics pair tree's insert, drafted by tools/decomp/draft.py and reviewed against the game's
// listing, register for register (src/decomp/regs.h), the carry of its pair compares written by hand; checked with
// hand-built trees (tools/decomp/tests/a2_r15.h).
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// PhysPairTree_Insert (000B60B0): (&link), this in ecx (+0x10 the pair to insert, +0x14 the node found or made): an AVL
// insert of the pair (two words compared in turn, unsigned) below the node at link: an empty link gets a new node
// (0xB5F90) and 1 is returned; an equal pair stops with its node at +0x14 and 0; else the insert goes left (node +0)
// or right (+4) by recursion, and when the subtree grew the node's balance (+8) is moved one way, rebalanced by the
// rotations 0xB5A00 and 0xB5A50 when it passes -1 or 1; returns 1 for a new node, 0 when the pair was there or the
// subtree did not grow, else the node's balance after the change (ret 4)
void PhysPairTree_Insert(X86Context& c) {
    uint32_t ua = 0;
    bool cf = false;
    Push(c, c.ebx);  // 000B60B0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 000B60B1 mov ebx, [esp+0x08]
    c.eax = R32(c.ebx);  // 000B60B5 mov eax, [ebx]
    ua = c.eax;
    Push(c, c.esi);  // 000B60B9 push esi
    c.esi = c.ecx;  // 000B60BA mov esi, ecx
    if (ua == 0) goto loc_000B6188;  // 000B60BC jz 0x000B6188
    c.edx = R32(c.esi + 0x10u);  // 000B60C2 mov edx, [esi+0x10]
    c.ecx = R32(c.edx);  // 000B60C5 mov ecx, [edx]
    Push(c, c.edi);  // 000B60C7 push edi
    c.edi = R32(c.eax + 0xCu);  // 000B60C8 mov edi, [eax+0x0C]
    cf = c.ecx < c.edi;  // 000B60CB cmp ecx, edi
    if (c.ecx == c.edi) {  // 000B60CD jnz 0x000B60D7
        c.ecx = R32(c.edx + 0x4u);  // 000B60CF mov ecx, [edx+0x04]
        c.edi = R32(c.eax + 0x10u);  // 000B60D2 mov edi, [eax+0x10]
        cf = c.ecx < c.edi;  // 000B60D5 cmp ecx, edi
    }
    c.ecx = cf ? 0xFFFFFFFFu : 0u;  // 000B60D7 sbb ecx, ecx
    c.ecx = 0u - c.ecx;  // 000B60D9 neg ecx
    if (c.ecx == 0) goto loc_000B611F;  // 000B60DD jz 0x000B611F
    Push(c, c.eax);  // 000B60DF push eax
    c.ecx = c.esi;  // 000B60E0 mov ecx, esi
    CallAt(c, 0x000B60B0, 0x000B60E7);  // 000B60E2 call 0x000B60B0
    if (c.eax == 0) goto loc_000B6180;  // 000B60E9 jz 0x000B6180
    c.eax = R32(c.ebx);  // 000B60EF mov eax, [ebx]
    W32(c.eax + 0x8u, R32(c.eax + 0x8u) - 1u);  // 000B60F1 dec [eax+0x08]
    c.eax = R32(c.ebx);  // 000B60F4 mov eax, [ebx]
    if (int32_t(R32(c.eax + 0x8u)) >= int32_t(0xFFFFFFFFu)) goto loc_000B6114;  // 000B60FA jnl 0x000B6114
    c.edx = R32(c.eax);  // 000B60FC mov edx, [eax]
    if (R32(c.edx + 0x8u) == 0x1u) {  // 000B6102 jnz 0x000B610C
        Push(c, c.eax);  // 000B6104 push eax
        c.ecx = c.esi;  // 000B6105 mov ecx, esi
        CallAt(c, 0x000B5A50, 0x000B610C);  // 000B6107 call 0x000B5A50
    }
    Push(c, c.ebx);  // 000B610C push ebx
    c.ecx = c.esi;  // 000B610D mov ecx, esi
    CallAt(c, 0x000B5A00, 0x000B6114);  // 000B610F call 0x000B5A00
loc_000B6114:
    c.eax = R32(c.ebx);  // 000B6114 mov eax, [ebx]
    c.eax = R32(c.eax + 0x8u);  // 000B6116 mov eax, [eax+0x08]
    c.edi = Pop(c);  // 000B6119 pop edi
    c.esi = Pop(c);  // 000B611A pop esi
    c.ebx = Pop(c);  // 000B611B pop ebx
    return Ret(c, 0x4);  // 000B611C ret 0x04
loc_000B611F:
    c.ecx = R32(c.edx);  // 000B611F mov ecx, [edx]
    c.edi = R32(c.eax + 0xCu);  // 000B6121 mov edi, [eax+0x0C]
    cf = c.edi < c.ecx;  // 000B6124 cmp edi, ecx
    if (c.edi == c.ecx) {  // 000B6126 jnz 0x000B6130
        c.ecx = R32(c.edx + 0x4u);  // 000B6128 mov ecx, [edx+0x04]
        c.edi = R32(c.eax + 0x10u);  // 000B612B mov edi, [eax+0x10]
        cf = c.edi < c.ecx;  // 000B612E cmp edi, ecx
    }
    c.ecx = cf ? 0xFFFFFFFFu : 0u;  // 000B6130 sbb ecx, ecx
    c.ecx = 0u - c.ecx;  // 000B6132 neg ecx
    if (c.ecx != 0) {  // 000B6136 jz 0x000B617D
        c.eax = c.eax + 0x4u;  // 000B6138 add eax, 0x04
        Push(c, c.eax);  // 000B613B push eax
        c.ecx = c.esi;  // 000B613C mov ecx, esi
        CallAt(c, 0x000B60B0, 0x000B6143);  // 000B613E call 0x000B60B0
        if (c.eax == 0) goto loc_000B6180;  // 000B6145 jz 0x000B6180
        c.eax = R32(c.ebx);  // 000B6147 mov eax, [ebx]
        W32(c.eax + 0x8u, R32(c.eax + 0x8u) + 1u);  // 000B6149 inc [eax+0x08]
        c.eax = R32(c.ebx);  // 000B614C mov eax, [ebx]
        if (int32_t(R32(c.eax + 0x8u)) <= int32_t(0x1u)) goto loc_000B6114;  // 000B6152 jle 0x000B6114
        c.edx = R32(c.eax + 0x4u);  // 000B6154 mov edx, [eax+0x04]
        c.ecx = R32(c.edx + 0x8u);  // 000B6157 mov ecx, [edx+0x08]
        c.eax = c.eax + 0x4u;  // 000B615A add eax, 0x04
        if (c.ecx == 0xFFFFFFFFu) {  // 000B6160 jnz 0x000B616A
            Push(c, c.eax);  // 000B6162 push eax
            c.ecx = c.esi;  // 000B6163 mov ecx, esi
            CallAt(c, 0x000B5A00, 0x000B616A);  // 000B6165 call 0x000B5A00
        }
        Push(c, c.ebx);  // 000B616A push ebx
        c.ecx = c.esi;  // 000B616B mov ecx, esi
        CallAt(c, 0x000B5A50, 0x000B6172);  // 000B616D call 0x000B5A50
        c.eax = R32(c.ebx);  // 000B6172 mov eax, [ebx]
        c.eax = R32(c.eax + 0x8u);  // 000B6174 mov eax, [eax+0x08]
        c.edi = Pop(c);  // 000B6177 pop edi
        c.esi = Pop(c);  // 000B6178 pop esi
        c.ebx = Pop(c);  // 000B6179 pop ebx
        return Ret(c, 0x4);  // 000B617A ret 0x04
    }
    W32(c.esi + 0x14u, c.eax);  // 000B617D mov [esi+0x14], eax
loc_000B6180:
    c.edi = Pop(c);  // 000B6180 pop edi
    c.esi = Pop(c);  // 000B6181 pop esi
    c.eax = 0u;  // 000B6182 xor eax, eax
    c.ebx = Pop(c);  // 000B6184 pop ebx
    return Ret(c, 0x4);  // 000B6185 ret 0x04
loc_000B6188:
    c.ecx = R32(c.esi + 0x10u);  // 000B6188 mov ecx, [esi+0x10]
    Push(c, c.ecx);  // 000B618B push ecx
    c.ecx = c.esi;  // 000B618C mov ecx, esi
    CallAt(c, 0x000B5F90, 0x000B6193);  // 000B618E call 0x000B5F90
    W32(c.ebx, c.eax);  // 000B6193 mov [ebx], eax
    W32(c.esi + 0x14u, c.eax);  // 000B6195 mov [esi+0x14], eax
    c.esi = Pop(c);  // 000B6198 pop esi
    c.eax = 0x1u;  // 000B6199 mov eax, 0x01
    c.ebx = Pop(c);  // 000B619E pop ebx
    return Ret(c, 0x4);  // 000B619F ret 0x04
}
}  // namespace
}  // namespace decomp

DECOMP_FUNC(000B60B0) { decomp::PhysPairTree_Insert(ctx); }
