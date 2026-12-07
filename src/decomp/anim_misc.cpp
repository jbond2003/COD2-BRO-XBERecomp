// Animation leftovers, decompiled: a model's root transform from its animation tree, and an animation tree's set up
// (its animations registered and reset).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// DObj_GetAnimRootTransform (cdecl: the 8-float out, the model): out set to the identity rotation (0, 0, 0, 1) and no
// move, its last float the word the game's frame never wrote (its copy reads one word past its locals); then when
// the model has an animation tree (+0x20) whose first used part's (+0x38, slots from +0x24) model (+8, +0x38) and
// the tree's own (+0x68) are both of the root type 0x903fdc, the tree's root transform copied (0x86d30, the tree in ecx). eax as the
// game's code leaves it
uint32_t DObj_GetAnimRootTransform(uint32_t out, uint32_t obj) {
    const uint32_t entry = t_ctx->esp;
    const uint32_t frame = ((entry - 4) & 0xFFFFFFF0u) - 0x24;  // the game's aligned frame
    const uint32_t unwritten = kernel::R32(frame + 0x20);
    at<float>(out, 0) = 0.0f;
    at<float>(out, 4) = 0.0f;
    at<float>(out, 8) = 0.0f;
    at<float>(out, 0x0C) = g(0x0083EB20);
    at<float>(out, 0x10) = 0.0f;
    at<float>(out, 0x14) = 0.0f;
    at<float>(out, 0x18) = 0.0f;
    at<uint32_t>(out, 0x1C) = unwritten;
    uint32_t eax = at<uint32_t>(obj, 0x20);
    if (eax == 0) return eax;
    const uint32_t parts = at<uint32_t>(obj, 0x38);
    uint32_t i = 0;
    while (at<uint32_t>(parts, 0x24 + i * 4) == 0) i++;
    eax = at<uint32_t>(at<uint32_t>(at<uint32_t>(parts, 0x24 + i * 4), 8), 0x38);
    if (eax == 0) return eax;
    const uint32_t root = title_global<uint32_t>(0x00903FDC);
    if (at<uint32_t>(eax, 0) != root) return eax;
    eax = at<uint32_t>(obj, 0x68);
    if (eax == 0) return eax;
    const uint32_t tree = at<uint32_t>(eax, 0);
    if (tree == 0 || at<uint32_t>(tree, 0) != root) return eax;
    // the game's pushes (ebx, esi, edi) below its aligned frame
    t_ctx->esp = frame - 12;
    const uint32_t r = CallRegs(0x00086D30, {{&X86Context::ecx, tree}, {&X86Context::edx, out}}, {eax, out});
    t_ctx->esp = entry;
    return r;
}

// AnimTree_Setup (ebx the tree's index into the tree table 0x95f524 +4, an index past the end taken as 0; the keep
// flag): the tree's name handle made in the game's frame (0x11060), each of its animations (+8, 0x38 bytes each)
// registered through the game import table (0x95f49c +0x858: the handle, the tree, the animation's name and its
// index) and its times (+0x24, +0x2c) cleared, reset (0x2b7e40) unless kept; the tree reset too (0x2b7ad0) unless kept.
// eax as the game's code leaves it
uint32_t AnimTree_Setup(uint32_t index, uint8_t keep) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t table = at<uint32_t>(title_global<uint32_t>(0x0095F524), 4);
    const uint32_t i = index < at<uint32_t>(table, 0) ? index : 0;
    const uint32_t tree = at<uint32_t>(table, 4) + i * 12;
    const uint32_t handle = entry - 0x20;
    c.esp = entry - 0x28;  // sub esp 0x20, push ebp, edi
    CallRegs(0x00011060, {{&X86Context::ecx, handle}, {&X86Context::ebx, index}}, {at<uint32_t>(tree, 0)});
    for (uint32_t n = 0; n < at<uint32_t>(tree, 4); n++) {
        c.esp = entry - 0x2C;  // push esi
        const uint32_t k = n < at<uint32_t>(tree, 4) ? n : 0;
        const uint32_t anim = at<uint32_t>(tree, 8) + k * 0x38;
        const uint32_t imports = title_global<uint32_t>(0x0095F49C);
        CallRegs(at<uint32_t>(imports, 0x858), {{&X86Context::ecx, imports}, {&X86Context::eax, kernel::R32(handle)}, {&X86Context::edx, at<uint32_t>(anim, 0)}, {&X86Context::ebx, index}, {&X86Context::esi, anim}},
                 {kernel::R32(handle), index, at<uint32_t>(anim, 0), n});
        at<uint32_t>(anim, 0x2C) = 0;
        at<uint32_t>(anim, 0x24) = 0;
        if (keep == 0) CallRegs(0x002B7E40, {{&X86Context::ebx, index}, {&X86Context::esi, anim}}, {anim});
    }
    c.esp = entry - 0x28;
    uint32_t eax = (at<uint32_t>(tree, 4) & ~0xFFu) | keep;
    if (keep == 0) eax = CallRegs(0x002B7AD0, {{&X86Context::ebx, index}, {&X86Context::edi, tree}}, {tree, 0});
    c.esp = entry;
    return eax;
}

}  // namespace
}  // namespace decomp

// cdecl: the out and the model; xmm0 left 0 and xmm1 the identity rotation, as the game's code leaves them
DECOMP_FUNC(002B7BA0) {
    ctx.eax = decomp::DObj_GetAnimRootTransform(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0, ctx.xmm[1].u[i] = 0;
    ctx.xmm[1].f[3] = decomp::g(0x0083EB20);
    decomp::ReturnCdecl(ctx);
}

// the tree's index in ebx; the keep flag (cdecl)
DECOMP_FUNC(002FC670) {
    ctx.eax = decomp::AnimTree_Setup(ctx.ebx, uint8_t(decomp::Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}
