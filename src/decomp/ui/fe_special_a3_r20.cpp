// ui / fe_special, agent 3 round 20: small functions (0x31AF10).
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

// FE_SpecialSelect (0031AF10): (ret 4) 0x316320, the current menu's +0x48 set from the argument, +0x4C cleared and the
// menu sent on
void FE_SpecialSelect(X86Context& c) {
    Push(c, 0x0u);  // 0031AF10 push 0x00
    W8(0x95F91Au, uint8_t(0x0u));  // 0031AF12 mov byte ptr [0x0095F91A], 0x00
    CallAt(c, 0x00316320, 0x0031AF1E);  // 0031AF19 call 0x00316320
    c.eax = R32(0x95F8F8u);  // 0031AF1E mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0031AF23 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x34u);  // 0031AF26 mov edx, [ecx+0x34]
    c.eax = R32(c.esp + 0x8u);  // 0031AF29 mov eax, [esp+0x08]
    W32(c.edx + 0x48u, c.eax);  // 0031AF2D mov [edx+0x48], eax
    c.ecx = R32(0x95F8F8u);  // 0031AF30 mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx + 0x4u);  // 0031AF36 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x34u);  // 0031AF39 mov eax, [edx+0x34]
    W8(c.eax + 0x4Cu, uint8_t(0x0u));  // 0031AF3C mov byte ptr [eax+0x4C], 0x00
    c.ecx = R32(0x95F8F8u);  // 0031AF40 mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx);  // 0031AF46 mov edx, [ecx]
    c.esp = c.esp + 0x4u;  // 0031AF48 add esp, 0x04
    W32(c.esp + 0x4u, 0xDu);  // 0031AF4B mov dword ptr [esp+0x04], 0x0D
    return Jump(c, R32(c.edx + 0xCu));  // 0031AF53 jmp [edx+0x0C]
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0031AF10) { decomp::FE_SpecialSelect(ctx); }
