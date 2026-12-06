// The client's user command buttons, decompiled: the key buttons held or pressed since the last command set as the
// command's button bits.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// CL_CmdButtons: each key button (kbutton_t, 0x18 bytes: +0 held, +4 pressed since the last command; the pressed
// flag cleared) sets its bit in the command's buttons (+4, +5): the seven at 0x934030 bits 0 to 6 of +4, the seven at
// 0x9340f0 bits 0 to 6 of +5; bit 7 of +4 when 0x92eff0 is set and 0x92bdf4 is not, bit 2 of +5 when 0x961770 is set.
// ecx 0, edx the first button's held word with its low byte 0x40
void CL_CmdButtons(uint32_t cmd) {
    for (uint32_t row = 0; row < 2; row++) {
        const uint32_t first = row == 0 ? 0x00934030u : 0x009340F0u;
        for (uint32_t i = 0; i < 7; i++) {
            const uint32_t button = first + i * 0x18;
            if (title_global<uint32_t>(button) != 0 || title_global<uint32_t>(button + 4) != 0)
                at<uint8_t>(cmd, 4 + row) |= uint8_t(1u << i);
            title_global<uint32_t>(button + 4) = 0;
        }
    }
    if (title_global<uint32_t>(0x0092EFF0) != 0 && title_global<uint32_t>(0x0092BDF4) == 0) at<uint8_t>(cmd, 4) |= 0x80;
    if (title_global<uint32_t>(0x00961770) != 0) at<uint8_t>(cmd, 5) |= 0x04;
    t_ctx->ecx = 0;
    t_ctx->edx = (title_global<uint32_t>(0x00934030) & ~0xFFu) | 0x40;
}

}  // namespace
}  // namespace decomp

// the command in eax
DECOMP_FUNC(002ABC30) {
    decomp::CL_CmdButtons(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
