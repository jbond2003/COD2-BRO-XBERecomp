// client / cl, agent 3 round 17: small functions (0x2AB890, 0x2AC6A0, 0x30FDB0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// Com_EndConsoleLine (002AB890): the current console line (0x92F5FC, 64 lines of 0x80) ended with a newline
void Com_EndConsoleLine(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x92F5F4u);  // 002AB890 mov eax, [0x0092F5F4]
    c.eax = c.eax & 0x3Fu;  // 002AB895 and eax, 0x3F
    c.eax = c.eax << 7u;  // 002AB898 shl eax, 0x07
    c.edx = c.eax;  // 002AB89B mov edx, eax
    c.eax = c.edx + 0x92F5FCu;  // 002AB89D lea eax, [edx+0x92F5FC]
    Push(c, c.esi);  // 002AB8A3 push esi
    c.esi = c.eax + 0x1u;  // 002AB8A4 lea esi, [eax+0x01]
loc_002AB8A7:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AB8A7 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AB8A9 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AB8A7;  // 002AB8AC jnz 0x002AB8A7
    c.eax = c.eax - c.esi;  // 002AB8AE sub eax, esi
    ua = c.eax; ub = 0xFFu;
    c.esi = Pop(c);  // 002AB8B5 pop esi
    if (int32_t(ua) >= int32_t(ub)) {  // 002AB8B6 jl 0x002AB8BD
        c.eax = 0xFEu;  // 002AB8B8 mov eax, 0xFE
    }
    W8(c.edx + c.eax * 1 + 0x92F5FCu, uint8_t(0xAu));  // 002AB8BD mov byte ptr [edx+eax*1+0x92F5FC], 0x0A
    W8(c.edx + c.eax * 1 + 0x92F5FDu, uint8_t(0x0u));  // 002AB8C5 mov byte ptr [edx+eax*1+0x92F5FD], 0x00
    return Ret(c);  // 002AB8CD ret
}

// CL_ClearPendingCommand (0030FDB0): 0x95F470 and 0x95F474 cleared
void CL_ClearPendingCommand(X86Context& c) {
    c.eax = 0u;  // 0030FDB0 xor eax, eax
    W32(0x95F470u, c.eax);  // 0030FDB2 mov [0x0095F470], eax
    W32(0x95F474u, c.eax);  // 0030FDB7 mov [0x0095F474], eax
    return Ret(c);  // 0030FDBC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002AB890) { decomp::Com_EndConsoleLine(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// CL_FindBindings (002AC6A0): (edx the table, edi the out) the bindings of a command collected
static void CL_FindBindings(X86Context& c) {
    if (c.esi < 0x1u) goto loc_002AC6D1;  // 002AC6A3 jb 0x002AC6D1
    c.eax = R32(c.edx + 0x560u);  // 002AC6A5 mov eax, [edx+0x560]
    c.ecx = R32(c.edx + 0x568u);  // 002AC6AB mov ecx, [edx+0x568]
    c.ecx = c.ecx + c.ecx * 2;  // 002AC6B1 lea ecx, [ecx+ecx*2]
    c.edx = c.eax;  // 002AC6B4 mov edx, eax
    c.edx = c.edx + c.ecx * 4;  // 002AC6B6 lea edx, [edx+ecx*4]
    if (c.eax == c.edx) goto loc_002AC6D1;  // 002AC6BB jz 0x002AC6D1
    c.ecx = c.ecx;  // 002AC6BD lea ecx, [ecx]
loc_002AC6C0:
    c.ecx = R32(c.eax);  // 002AC6C0 mov ecx, [eax]
    if (c.ecx != 0) {  // 002AC6C4 jz 0x002AC6CA
        if (c.ecx == c.ebx) goto loc_002AC6D4;  // 002AC6C8 jz 0x002AC6D4
    }
    c.eax = c.eax + 0xCu;  // 002AC6CA add eax, 0x0C
    if (c.eax != c.edx) goto loc_002AC6C0;  // 002AC6CF jnz 0x002AC6C0
loc_002AC6D1:
    SetLow8(c.eax, 0u);  // 002AC6D1 xor al, al
    return Ret(c);  // 002AC6D3 ret
loc_002AC6D4:
    c.ecx = R32(c.eax + 0x4u);  // 002AC6D4 mov ecx, [eax+0x04]
    W32(c.edi, c.ecx);  // 002AC6D7 mov [edi], ecx
    c.ecx = 0x1u;  // 002AC6D9 mov ecx, 0x01
    if (c.esi <= c.ecx) goto loc_002AC6F7;  // 002AC6E0 jbe 0x002AC6F7
loc_002AC6E2:
    c.edx = R32(c.eax + 0xCu);  // 002AC6E2 mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 002AC6E5 add eax, 0x0C
    if (c.edx != 0) goto loc_002AC6D1;  // 002AC6EA jnz 0x002AC6D1
    c.edx = R32(c.eax + 0x4u);  // 002AC6EC mov edx, [eax+0x04]
    W32(c.edi + c.ecx * 4, c.edx);  // 002AC6EF mov [edi+ecx*4], edx
    c.ecx = c.ecx + 1u;  // 002AC6F2 inc ecx
    if (c.ecx < c.esi) goto loc_002AC6E2;  // 002AC6F5 jb 0x002AC6E2
loc_002AC6F7:
    SetLow8(c.eax, 0x1u);  // 002AC6F7 mov al, 0x01
    return Ret(c);  // 002AC6F9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AC6A0) { decomp::exact::CL_FindBindings(ctx); }
DECOMP_FUNC(0030FDB0) { decomp::CL_ClearPendingCommand(ctx); }
