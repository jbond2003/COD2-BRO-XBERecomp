// renderer/ngl_debug: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// DebugDraw_MakeTriangle (0024F790)
// a debug triangle (three corners of four words) from its corners: a at +0, b at +0x10, c at +0x20, copied word by
// word in that order
void DebugDraw_MakeTriangle(X86Context& c) {
    Push(c, c.ebp);  // 0024F790 push ebp
    c.ebp = c.esp;  // 0024F791 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0024F793 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x30u;  // 0024F796 sub esp, 0x30
    SetLow8(c.eax, uint32_t(R8(0x95F688u)));  // 0024F799 mov al, byte ptr [0x0095F688]
    if ((c.eax & 0xFF) != 0) {  // 0024F7A0 jz 0x0024F7BE
        c.eax = R32(c.ebp + 0x8u);  // 0024F7A2 mov eax, [ebp+0x08]
        Push(c, c.eax);  // 0024F7A5 push eax
        c.ecx = c.esp + 0x4u;  // 0024F7A6 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0024F7AA push ecx
        c.ecx = R32(c.ebp + 0xCu);  // 0024F7AB mov ecx, [ebp+0x0C]
        CallAt(c, 0x00027D60, 0x0024F7B3);  // 0024F7AE call 0x00027D60
        Push(c, c.eax);  // 0024F7B3 push eax
        c.eax = 0x97A8B0u;  // 0024F7B4 mov eax, 0x97A8B0
        CallAt(c, 0x000282B0, 0x0024F7BE);  // 0024F7B9 call 0x000282B0
    }
    c.esp = c.ebp;  // 0024F7BE mov esp, ebp
    c.ebp = Pop(c);  // 0024F7C0 pop ebp
    return Ret(c);  // 0024F7C1 ret
}

// addr (0024F7D0)
// DebugDraw_AddLineIfEnabled (ecx a, eax b, xmm0 the float between; cdecl): with debug drawing on the line put on
// the line queue (0x984ce0); eax the record, xmm0 b's last word
void addr(X86Context& c) {
    Push(c, c.ebp);  // 0024F7D0 push ebp
    c.ebp = c.esp;  // 0024F7D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0024F7D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x30u;  // 0024F7D6 sub esp, 0x30
    SetLow8(c.edx, uint32_t(R8(0x95F688u)));  // 0024F7D9 mov dl, byte ptr [0x0095F688]
    if ((c.edx & 0xFF) != 0) {  // 0024F7E1 jz 0x0024F83C
        c.edx = R32(c.ecx);  // 0024F7E3 mov edx, [ecx]
        W32(c.esp, c.edx);  // 0024F7E5 mov [esp], edx
        c.edx = R32(c.ecx + 0x4u);  // 0024F7E8 mov edx, [ecx+0x04]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0024F7EB movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(c.eax));  // 0024F7F1 movss xmm0, dword ptr [eax]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0024F7F5 movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(c.eax + 0x4u));  // 0024F7FB movss xmm0, dword ptr [eax+0x04]
        W32(c.esp + 0x4u, c.edx);  // 0024F800 mov [esp+0x04], edx
        c.edx = R32(c.ecx + 0x8u);  // 0024F804 mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 0024F807 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0024F80A movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 0024F810 movss xmm0, dword ptr [eax+0x08]
        W32(c.esp + 0x8u, c.edx);  // 0024F815 mov [esp+0x08], edx
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0024F819 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(c.eax + 0xCu));  // 0024F81F movss xmm0, dword ptr [eax+0x0C]
        c.edx = c.esp;  // 0024F824 lea edx, [esp]
        Push(c, c.edx);  // 0024F827 push edx
        c.eax = 0x984CE0u;  // 0024F828 mov eax, 0x984CE0
        W32(c.esp + 0x10u, c.ecx);  // 0024F82D mov [esp+0x10], ecx
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0024F831 movss [esp+0x24], xmm0
        CallAt(c, 0x00028160, 0x0024F83C);  // 0024F837 call 0x00028160
    }
    c.esp = c.ebp;  // 0024F83C mov esp, ebp
    c.ebp = Pop(c);  // 0024F83E pop ebp
    return Ret(c);  // 0024F83F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0024F790) { decomp::exact::DebugDraw_MakeTriangle(ctx); }
DECOMP_FUNC(0024F7D0) { decomp::exact::addr(ctx); }
