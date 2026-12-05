// The NAL animation library's channel codecs: the channel classes' state, fixup and skip steps and the small
// value conversions they use.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

// NAL_PosOri_InitState: the state space of a position+orientation group: the cursor (second argument's slot)
// aligned to 16, then 0x20 per channel (the group's +0x28). The aligned cursor
uint32_t NAL_PosOri_InitState(uint32_t group, uint32_t slot) {
    const uint32_t aligned = (at<uint32_t>(slot, 0) + 0x0F) & ~0x0Fu;
    at<uint32_t>(slot, 0) = aligned;
    at<uint32_t>(slot, 0) = (at<uint32_t>(group, 0x28) << 5) + aligned;
    return aligned;
}

}  // namespace decomp

// type tag of the position+orientation class
DECOMP_FUNC(0007BE80) {
    ctx.eax = 0x00909824;
    decomp::ReturnCdecl(ctx);
}

// group and cursor slot popped by the callee
DECOMP_FUNC(00082920) {
    const uint32_t slot = decomp::Arg(ctx, 1);
    ctx.eax = decomp::NAL_PosOri_InitState(decomp::Arg(ctx, 0), slot);
    ctx.ecx = slot;
    ctx.edx = decomp::at<uint32_t>(slot, 0);
    ctx.esp += 4 + 8;
}

// the channel classes' small slots: type tags and value sizes (no arguments)
DECOMP_FUNC(0007BE30) {
    ctx.eax = 0x00909820;  // type tag of the Float3 classes
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BE70) {
    ctx.eax = 0x00909826;  // type tag of the Float4 classes
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BE40) {
    ctx.eax = 0x0C;  // value size of the Float3 classes
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BE60) {
    ctx.eax = 4;  // alignment of the 4-aligned classes
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BE90) {
    ctx.eax = 0x20;  // value size of the position+orientation class
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BEC0) {
    ctx.eax = 0x10;  // value size (and alignment) of the 16-aligned classes
    decomp::ReturnCdecl(ctx);
}

// the cursor helpers (stdcall, the cursor's slot; the slot in eax): moved by 8, 4 or 0x20, or aligned to 16 or 4
DECOMP_FUNC(0007D250) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::at<uint32_t>(ctx.eax, 0) += 8;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0007DB60) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::at<uint32_t>(ctx.eax, 0) += 4;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000829B0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::at<uint32_t>(ctx.eax, 0) += 0x20;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00082FE0) {
    ctx.eax = decomp::Arg(ctx, 0);
    ctx.ecx = (decomp::at<uint32_t>(ctx.eax, 0) + 0x0F) & ~0x0Fu;
    decomp::at<uint32_t>(ctx.eax, 0) = ctx.ecx;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000834B0) {
    ctx.eax = decomp::Arg(ctx, 0);
    ctx.ecx = (decomp::at<uint32_t>(ctx.eax, 0) + 3) & ~3u;
    decomp::at<uint32_t>(ctx.eax, 0) = ctx.ecx;
    ctx.esp += 4 + 4;
}

// the InitState slots (stdcall: group, cursor slot): the cursor aligned, then moved over the channels' state at
// once (the group's +0x28 times the size); eax the new cursor (12-byte Float3) or the aligned start
DECOMP_FUNC(0007DAB0) {  // NAL_Float3_InitState
    const uint32_t slot = decomp::Arg(ctx, 1);
    const uint32_t aligned = (decomp::at<uint32_t>(slot, 0) + 3) & ~3u;
    decomp::at<uint32_t>(slot, 0) = aligned;
    ctx.edx = decomp::at<uint32_t>(decomp::Arg(ctx, 0), 0x28) * 3;
    ctx.eax = aligned + ctx.edx * 4;
    decomp::at<uint32_t>(slot, 0) = ctx.eax;
    ctx.ecx = slot;
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00081EE0) {  // NAL_Quat_InitState
    const uint32_t slot = decomp::Arg(ctx, 1);
    const uint32_t aligned = (decomp::at<uint32_t>(slot, 0) + 0x0F) & ~0x0Fu;
    decomp::at<uint32_t>(slot, 0) = aligned;
    ctx.edx = (decomp::at<uint32_t>(decomp::Arg(ctx, 0), 0x28) << 4) + aligned;
    decomp::at<uint32_t>(slot, 0) = ctx.edx;
    ctx.eax = aligned;
    ctx.ecx = slot;
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00083CE0) {  // NAL_Packed16EntropyIKSpin_InitState
    const uint32_t slot = decomp::Arg(ctx, 1);
    const uint32_t aligned = (decomp::at<uint32_t>(slot, 0) + 0x0F) & ~0x0Fu;
    decomp::at<uint32_t>(slot, 0) = aligned;
    ctx.edx = ((decomp::at<uint32_t>(decomp::Arg(ctx, 0), 0x28) * 5) << 4) + aligned;
    decomp::at<uint32_t>(slot, 0) = ctx.edx;
    ctx.eax = aligned;
    ctx.ecx = slot;
    ctx.esp += 4 + 8;
}
