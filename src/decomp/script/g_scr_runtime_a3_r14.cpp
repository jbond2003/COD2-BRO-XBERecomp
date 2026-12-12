// script / g_scr_runtime, agent 3 round 14: the script VM's register save (0x2F5690).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with made-up cases (tools/decomp/tests/a3_n14.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// Scr_SaveContext (002F5690): the caller's registers and flags saved (pushad, pushfd) and the ten words copied into the
// block the argument points to (flags, edi, esi, ebp, the esp before the pushad, ebx, edx, ecx, eax, the return
// address); every register and flag left as it was
void Scr_SaveContext(X86Context& c) {
    {  // 002F5690 pushad
        const uint32_t s = c.esp;
        Push(c, c.eax), Push(c, c.ecx), Push(c, c.edx), Push(c, c.ebx), Push(c, s), Push(c, c.ebp), Push(c, c.esi);
        Push(c, c.edi);
    }
    // 002F5691 pushfd: the flags as the translated code keeps them (cf, pf, zf, sf, of; IF set; df; the other bits)
    Push(c, c.cf | 2u | c.pf << 2 | c.zf << 6 | c.sf << 7 | 0x200u | c.df << 10 | c.of << 11 | c.xflags);
    c.eax = R32(c.esp + 0x28u);  // 002F5692 mov eax, [esp+0x28]
    c.ecx = R32(c.esp);  // 002F5696 mov ecx, [esp]
    W32(c.eax, c.ecx);  // 002F5699 mov [eax], ecx
    c.ecx = R32(c.esp + 0x4u);  // 002F569B mov ecx, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 002F569F mov [eax+0x04], ecx
    c.ecx = R32(c.esp + 0x8u);  // 002F56A2 mov ecx, [esp+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 002F56A6 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0xCu);  // 002F56A9 mov ecx, [esp+0x0C]
    W32(c.eax + 0xCu, c.ecx);  // 002F56AD mov [eax+0x0C], ecx
    c.ecx = R32(c.esp + 0x10u);  // 002F56B0 mov ecx, [esp+0x10]
    W32(c.eax + 0x10u, c.ecx);  // 002F56B4 mov [eax+0x10], ecx
    c.ecx = R32(c.esp + 0x14u);  // 002F56B7 mov ecx, [esp+0x14]
    W32(c.eax + 0x14u, c.ecx);  // 002F56BB mov [eax+0x14], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002F56BE mov ecx, [esp+0x18]
    W32(c.eax + 0x18u, c.ecx);  // 002F56C2 mov [eax+0x18], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 002F56C5 mov ecx, [esp+0x1C]
    W32(c.eax + 0x1Cu, c.ecx);  // 002F56C9 mov [eax+0x1C], ecx
    c.ecx = R32(c.esp + 0x20u);  // 002F56CC mov ecx, [esp+0x20]
    W32(c.eax + 0x20u, c.ecx);  // 002F56D0 mov [eax+0x20], ecx
    c.ecx = R32(c.esp + 0x24u);  // 002F56D3 mov ecx, [esp+0x24]
    W32(c.eax + 0x24u, c.ecx);  // 002F56D7 mov [eax+0x24], ecx
    { uint32_t f = kernel::G<uint32_t>(c.esp); c.esp += 4; c.df = (f >> 10) & 1; c.xflags = f & 0x240000u; }  // 002F56DA popfd
    { uint32_t s = c.esp; c.edi = kernel::G<uint32_t>(s); c.esi = kernel::G<uint32_t>(s + 4); c.ebp = kernel::G<uint32_t>(s + 8); c.ebx = kernel::G<uint32_t>(s + 16); c.edx = kernel::G<uint32_t>(s + 20); c.ecx = kernel::G<uint32_t>(s + 24); c.eax = kernel::G<uint32_t>(s + 28); c.esp = s + 32; }  // 002F56DB popad
    return Ret(c);  // 002F56DC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002F5690) { decomp::Scr_SaveContext(ctx); }
