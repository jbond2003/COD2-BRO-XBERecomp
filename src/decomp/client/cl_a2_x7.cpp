// client/cl: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// CL_GetServerCommand (002D59F0)
// CL_GetServerCommand: server command n (its text 0x931608 + (n & 63) * 0x80, the last run 0x931604) tokenized
// (Cmd_TokenizeString, eax the text, 0); "cs" changes a configstring (tokenized again with 3 around
// CL_ConfigstringModified); "clientLevelShot" queues the level shot's commands (Cbuf_AddText, eax) unless the cvar
// 0x93fcf0 is 0, which returns 0. 1 otherwise
void CL_GetServerCommand(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 002D59F0 push ebx
    c.ebx = c.eax;  // 002D59F1 mov ebx, eax
    c.ebx = c.ebx & 0x3Fu;  // 002D59F3 and ebx, 0x3F
    Push(c, c.esi);  // 002D59F6 push esi
    c.ebx = c.ebx << 7u;  // 002D59F7 shl ebx, 0x07
    Push(c, c.edi);  // 002D59FA push edi
    c.ebx = c.ebx + 0x931608u;  // 002D59FB add ebx, 0x931608
    W32(0x931604u, c.eax);  // 002D5A01 mov [0x00931604], eax
    Push(c, 0x0u);  // 002D5A06 push 0x00
    c.eax = c.ebx;  // 002D5A08 mov eax, ebx
    CallAt(c, 0x002AA8B0, 0x002D5A0F);  // 002D5A0A call 0x002AA8B0
    c.eax = R32(0x934248u);  // 002D5A0F mov eax, [0x00934248]
    c.esp = c.esp + 0x4u;  // 002D5A14 add esp, 0x04
    ua = c.eax;
    c.eax = 0x82DFEBu;  // 002D5A19 mov eax, 0x82DFEB
    if (int32_t(ua) != 0) {  // 002D5A1E jbe 0x002D5A25
        c.eax = R32(0x92DF90u);  // 002D5A20 mov eax, [0x0092DF90]
    }
    c.edi = 0x8352E8u;  // 002D5A25 mov edi, 0x8352E8
    c.esi = c.eax;  // 002D5A2A mov esi, eax
    c.ecx = 0x3u;  // 002D5A2C mov ecx, 0x03
    c.edx = 0u;  // 002D5A31 xor edx, edx
    ua = c.edx;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 002D5A35 jnz 0x002D5A5A
        Push(c, 0x3u);  // 002D5A37 push 0x03
        c.eax = c.ebx;  // 002D5A39 mov eax, ebx
        CallAt(c, 0x002AA8B0, 0x002D5A40);  // 002D5A3B call 0x002AA8B0
        CallAt(c, 0x002CD690, 0x002D5A45);  // 002D5A40 call 0x002CD690
        Push(c, 0x3u);  // 002D5A45 push 0x03
        c.eax = c.ebx;  // 002D5A47 mov eax, ebx
        CallAt(c, 0x002AA8B0, 0x002D5A4E);  // 002D5A49 call 0x002AA8B0
        c.esp = c.esp + 0x8u;  // 002D5A4E add esp, 0x08
        c.edi = Pop(c);  // 002D5A51 pop edi
        c.esi = Pop(c);  // 002D5A52 pop esi
        c.eax = 0x1u;  // 002D5A53 mov eax, 0x01
        c.ebx = Pop(c);  // 002D5A58 pop ebx
        return Ret(c);  // 002D5A59 ret
    }
    c.esi = c.eax;  // 002D5A5A mov esi, eax
    c.edi = 0x8352D8u;  // 002D5A5C mov edi, 0x8352D8
    c.ecx = 0x10u;  // 002D5A61 mov ecx, 0x10
    c.eax = 0u;  // 002D5A66 xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    if (ua == 0) {  // 002D5A6A jnz 0x002D5A89
        c.ecx = R32(0x93FCF0u);  // 002D5A6C mov ecx, [0x0093FCF0]
        c.eax = R32(c.ecx + 0x20u);  // 002D5A72 mov eax, [ecx+0x20]
        if (c.eax == 0) {  // 002D5A77 jnz 0x002D5A7F
            c.edi = Pop(c);  // 002D5A79 pop edi
            c.esi = Pop(c);  // 002D5A7A pop esi
            c.eax = 0u;  // 002D5A7B xor eax, eax
            c.ebx = Pop(c);  // 002D5A7D pop ebx
            return Ret(c);  // 002D5A7E ret
        }
        c.eax = 0x8352A4u;  // 002D5A7F mov eax, 0x8352A4
        CallAt(c, 0x002AABB0, 0x002D5A89);  // 002D5A84 call 0x002AABB0
    }
    c.edi = Pop(c);  // 002D5A89 pop edi
    c.esi = Pop(c);  // 002D5A8A pop esi
    c.eax = 0x1u;  // 002D5A8B mov eax, 0x01
    c.ebx = Pop(c);  // 002D5A90 pop ebx
    return Ret(c);  // 002D5A91 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002D59F0) { decomp::exact::CL_GetServerCommand(ctx); }
