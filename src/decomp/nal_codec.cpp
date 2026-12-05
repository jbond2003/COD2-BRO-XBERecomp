// The NAL animation library's channel codecs: the channel classes' state, fixup and skip steps and the small
// value conversions they use.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

namespace {

// a cursor (in its slot) aligned up to `align`, then moved by `step` for each of the group's channels (+0x28, read
// again each time). The slot
uint32_t AlignAndStep(uint32_t group, uint32_t slot, uint32_t align, uint32_t step) {
    at<uint32_t>(slot, 0) = (at<uint32_t>(slot, 0) + align - 1) & ~(align - 1);
    for (uint32_t i = 0; int32_t(i) < int32_t(at<uint32_t>(group, 0x28)); i++) at<uint32_t>(slot, 0) += step;
    return slot;
}

}  // namespace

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

// NAL_Float3_Fixup: group, cursor slot and one more popped; the cursor aligned to 4, then 12 per channel
DECOMP_FUNC(0007D700) {
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 4, 0x0C);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 0x0C;
}

// NAL_Quat_Fixup: as NAL_Float3_Fixup, aligned to 16, 16 per channel
DECOMP_FUNC(00081C80) {
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x10);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 0x0C;
}

// NAL_PosOri_Fixup: as NAL_Float3_Fixup, aligned to 16, 0x20 per channel
DECOMP_FUNC(000829C0) {
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x20);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 0x0C;
}

// NAL_Packed8Float1_SkipStatic: the context {-, group, &stream A} on the stack (cdecl): stream A aligned to 4, then
// 8 per channel ({bias, scale} records); &stream A in eax
DECOMP_FUNC(0007D650) {
    const uint32_t context = decomp::Arg(ctx, 0);
    ctx.eax = decomp::AlignAndStep(decomp::at<uint32_t>(context, 0x04), decomp::at<uint32_t>(context, 0x08), 4, 8);
    ctx.edx = context;
    decomp::ReturnCdecl(ctx);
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

// the FreeState / Fixup slots (stdcall: group, cursor slot[, -]): the cursor aligned, then stepped per channel;
// the slot in eax
DECOMP_FUNC(0007DAD0) {  // NAL_Float3_FreeState: aligned to 4, 12 per channel
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 4, 0x0C);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00081F00) {  // NAL_Quat_FreeState: aligned to 16, 16 per channel
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x10);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00082E80) {  // the loop twin of NAL_PosOri_InitState: aligned to 16, 0x20 per channel
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x20);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(000834D0) {  // NAL_Packed16EntropyIKSpin_Fixup: aligned to 16, 0x50 per channel, three arguments
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x50);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 0x0C;
}

DECOMP_FUNC(00083B60) {  // NAL_Packed16EntropyIKSpin_FreeState: aligned to 16, 0x50 per channel
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x50);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 8;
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
