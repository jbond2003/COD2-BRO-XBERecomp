// The mesh builder's index strips.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

uint32_t AnimScript_AppendIndices(uint32_t list, uint32_t count, uint32_t base);  // anim_script.cpp

// nglMeshBuilder_AddStrip: a strip of count indices (first argument) from the builder's next vertex (its vertex
// count divided by the stride, second argument), appended by nglMeshBuilder_AddIndexRun (0x1D230, in anim_script.cpp
// as AnimScript_AppendIndices); after the first strip, joined to the last one by repeated indices (two, or three to
// keep the winding). The count's stack slot ends as the indices added; eax and ecx as the game leaves them
void nglMeshBuilder_AddStrip(uint32_t count, uint32_t stride, uint32_t count_slot, uint32_t& eax, uint32_t& ecx) {
    eax = title_global<uint32_t>(0x00902960) / stride;
    const uint32_t buf = title_global<uint32_t>(0x0090296C);
    const uint32_t mesh = title_global<uint32_t>(0x00902930);
    eax += at<uint32_t>(mesh, 0x40);
    uint32_t added = count;
    if (at<uint32_t>(mesh, 0x2C) != 0) {
        const bool even = (~title_global<uint8_t>(0x00902958) & 1) != 0;
        at<uint32_t>(count_slot, 0) = even ? count + 2 : count + 3;
        uint32_t n = title_global<uint32_t>(0x00902964);
        at<uint16_t>(buf, n * 2) = at<uint16_t>(buf, n * 2 - 2);
        n = title_global<uint32_t>(0x00902964) + 1;
        title_global<uint32_t>(0x00902964) = n;
        at<uint16_t>(buf, n * 2) = uint16_t(eax);
        n = title_global<uint32_t>(0x00902964) + 1;
        title_global<uint32_t>(0x00902964) = n;
        if (!even) {
            at<uint16_t>(buf, n * 2) = uint16_t(eax);
            title_global<uint32_t>(0x00902964) += 1;
        }
        AnimScript_AppendIndices(buf, count, eax);
        added = at<uint32_t>(count_slot, 0);
    } else {
        AnimScript_AppendIndices(buf, count, eax);
    }
    title_global<uint32_t>(0x00902958) = count;
    ecx = at<uint32_t>(mesh, 0x2C) + added;
    eax = at<uint32_t>(mesh, 0x40) + count;
    at<uint32_t>(mesh, 0x2C) = ecx;
    at<uint32_t>(mesh, 0x40) = eax;
}

}  // namespace decomp

// the count and the stride on the stack
DECOMP_FUNC(0001D280) {
    decomp::nglMeshBuilder_AddStrip(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 4, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

