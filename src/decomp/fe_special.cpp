// The chapter menu's hidden unlock, decompiled: a button pressed in the right order on the chapter screen.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// a call that leaves eax, ecx and edx as the callee leaves them (the caller reads them on); the regs set first
uint32_t CallLeave(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

uint32_t Vtable(uint32_t object) { return at<uint32_t>(object, 0); }

// ChapterMenu_OnButton100: with the sequence armed (+0x1b0), the step (+0x1b4) at 8 or 10 moves on; at 12 every
// chapter is opened: the chapter reached 0x8dce44 set to 14 and the unlock flag 0x8dce54 set, then each of the 14
// lock pictures (+0x3c on) hidden (+0x7c with 0) and each item (the menu's +4) enabled (+0x20 with 0). The registers
// as the last call leaves them, or eax the step
void ChapterMenu_OnButton100(uint32_t menu) {
    X86Context& c = *t_ctx;
    if (at<uint8_t>(menu, 0x1B0) == 0) {
        c.eax = (c.eax & ~0xFFu) | 0;
        return;
    }
    const uint32_t step = at<uint32_t>(menu, 0x1B4);
    c.eax = step;
    if (step == 8 || step == 10) {
        at<uint32_t>(menu, 0x1B4) = step + 1;
        c.eax = step + 1;
        return;
    }
    if (step != 12) return;
    title_global<uint32_t>(0x008DCE44) = 0x0E;
    title_global<uint8_t>(0x008DCE54) = 1;
    for (uint32_t i = 0; i < 14; i++) {
        const uint32_t lock = at<uint32_t>(menu, 0x3C + i * 4);
        CallLeave(at<uint32_t>(Vtable(lock), 0x7C), {{&X86Context::ecx, lock}, {&X86Context::eax, Vtable(lock)}}, {0});
        const uint32_t item = at<uint32_t>(at<uint32_t>(menu, 4), i * 4);
        CallLeave(at<uint32_t>(Vtable(item), 0x20), {{&X86Context::ecx, item}, {&X86Context::edx, Vtable(item)}}, {0});
    }
}

}  // namespace
}  // namespace decomp

// the menu in ecx, the button on the stack (ret 4)
DECOMP_FUNC(0030CC20) {
    decomp::ChapterMenu_OnButton100(ctx.ecx);
    ctx.esp += 4 + 4;
}
