// collision / phys, agent 1 round 95: a constraint's correction
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// PhysConstraint_ApplySplit (000C0000): (ecx the constraint) the correction split between the constraint's two bodies (0xBF0B0) and applied to each (0xBF960)
void PhysConstraint_ApplySplit(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 000C0000 sub esp, 0x0C
    Push(c, c.esi);  // 000C0003 push esi
    c.esi = R32(c.ecx + 0xB0u);  // 000C0004 mov esi, [ecx+0xB0]
    Push(c, c.edi);  // 000C000A push edi
    c.edi = R32(c.ecx + 0xB4u);  // 000C000B mov edi, [ecx+0xB4]
    c.eax = c.esp + 0xCu;  // 000C0011 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 000C0015 push eax
    c.edx = c.esp + 0xCu;  // 000C0016 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 000C001A push edx
    CallAt(c, 0x000BF0B0, 0x000C0020);  // 000C001B call 0x000BF0B0
    if ((c.eax & 0xFF) != 0) {  // 000C0022 jz 0x000C0074
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 000C0024 movss xmm0, dword ptr [esp+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x68u);  // 000C002A subss xmm0, [esi+0x68]
        c.eax = c.esp + 0x10u;  // 000C002F lea eax, [esp+0x10]
        Push(c, c.eax);  // 000C0033 push eax
        c.ecx = c.esi;  // 000C0034 mov ecx, esi
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000C0036 movss [esp+0x14], xmm0
        CallAt(c, 0x000BF960, 0x000C0041);  // 000C003C call 0x000BF960
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 000C0041 movss xmm0, dword ptr [esp+0x08]
        W32(c.esi + 0x68u, c.xmm[0].u[0]);  // 000C0047 movss [esi+0x68], xmm0
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 000C004C movss xmm0, dword ptr [esp+0x0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x68u);  // 000C0052 subss xmm0, [edi+0x68]
        c.ecx = c.esp + 0x10u;  // 000C0057 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 000C005B push ecx
        c.ecx = c.edi;  // 000C005C mov ecx, edi
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000C005E movss [esp+0x14], xmm0
        CallAt(c, 0x000BF960, 0x000C0069);  // 000C0064 call 0x000BF960
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 000C0069 movss xmm0, dword ptr [esp+0x0C]
        W32(c.edi + 0x68u, c.xmm[0].u[0]);  // 000C006F movss [edi+0x68], xmm0
    }
    c.edi = Pop(c);  // 000C0074 pop edi
    c.esi = Pop(c);  // 000C0075 pop esi
    c.esp = c.esp + 0xCu;  // 000C0076 add esp, 0x0C
    return Ret(c);  // 000C0079 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000C0000) { decomp::PhysConstraint_ApplySplit(ctx); }
