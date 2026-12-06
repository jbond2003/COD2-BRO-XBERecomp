// The renderer's debug drawing: a debug triangle's corners filled in, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

// a debug triangle (three corners of four words) from its corners: a at +0, b at +0x10, c at +0x20, copied word by
// word in that order
void DebugDraw_MakeTriangle(uint32_t out, uint32_t a, uint32_t b, uint32_t c) {
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(a, i);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, 0x10 + i) = at<uint32_t>(b, i);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, 0x20 + i) = at<uint32_t>(c, i);
}

}  // namespace decomp

// DebugDraw_MakeTriangle (out, a; edx b, ecx c; ret 8): eax out, ecx c's last word, edx its third
DECOMP_FUNC(00027D60) {
    const uint32_t out = decomp::Arg(ctx, 0), c = ctx.ecx;
    decomp::DebugDraw_MakeTriangle(out, decomp::Arg(ctx, 1), ctx.edx, c);
    ctx.eax = out, ctx.edx = decomp::at<uint32_t>(c, 8), ctx.ecx = decomp::at<uint32_t>(c, 0xC);
    ctx.esp += 4 + 8;
}
