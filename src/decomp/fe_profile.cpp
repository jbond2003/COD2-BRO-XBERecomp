// The create profile screen's keyboard, decompiled: its letter keys switched between lower and upper case.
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

// CreateProfileMenu_ToggleCase: the keyboard's case flag (+0x1a8) flipped and its 26 letter keys (items 10 to 35 of
// the menu's +4) given their letter (+0x30 text): lower case when the flag was set, else upper. The one-letter text
// is built in the game's own frame (a word below the return address, its slot first holding ecx), so the keys get
// the same pointer; eax and edx as the last call leaves them, ecx that frame word
void CreateProfileMenu_ToggleCase(uint32_t menu) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t slot = entry - 4;  // the game's push ecx
    kernel::W32(slot, c.ecx);
    kernel::G<uint8_t>(entry - 1) = 0;
    const uint32_t text = entry - 2;
    const bool was_lower = at<uint8_t>(menu, 0x1A8) != 0;
    at<uint8_t>(menu, 0x1A8) = was_lower ? 0 : 1;
    c.esp = entry - 8;  // the game's depth at its calls (push ecx, push ebx)
    for (uint32_t key = 10; key <= 0x23; key++) {
        kernel::G<uint8_t>(text) = uint8_t(key + (was_lower ? 0x57 : 0x37));
        const uint32_t item = at<uint32_t>(at<uint32_t>(menu, 4), key * 4);
        const uint32_t vt = at<uint32_t>(item, 0);
        if (was_lower)
            CallLeave(at<uint32_t>(vt, 0x30), {{&X86Context::ecx, item}, {&X86Context::edx, vt}, {&X86Context::eax, text}},
                      {text});
        else
            CallLeave(at<uint32_t>(vt, 0x30), {{&X86Context::ecx, item}, {&X86Context::eax, vt}, {&X86Context::edx, text}},
                      {text});
    }
    c.esp = entry;
    c.ecx = kernel::R32(slot);
}

}  // namespace
}  // namespace decomp

// the menu in esi
DECOMP_FUNC(0030D4C0) {
    decomp::CreateProfileMenu_ToggleCase(ctx.esi);
    decomp::ReturnCdecl(ctx);
}
