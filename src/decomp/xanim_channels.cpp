// An animation clip's channels: a channel found by its two names (the channel's and its bone's) among the clip's
// channel groups, and the data of a found channel reached by walking an instance's decoders through the groups.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi, ebp and esp kept)
uint32_t CallScratch(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// the game's esp for the calls of a function with a frame of its own, so the locals it hands out sit where the game's do
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

// two 32-byte names equal word by word
bool SameName(uint32_t a, uint32_t b) {
    for (uint32_t i = 0; i < 32; i += 4)
        if (at<uint32_t>(a, i) != at<uint32_t>(b, i)) return false;
    return true;
}

}  // namespace

// NAL_Clip_FindChannelByName: a channel of the clip (edi) by its name (32 bytes at name, against the channels'
// records of 40 bytes from +0x80) and its bone's name (bone, against the bone names of 48 bytes from +0x74, the
// channel's +0x20 the bone). The groups (+0x84 of them, 48 bytes from +0x88, their channel counts +0x28) are walked
// with the channels counted on across them. A found channel's group decoder (+0x20) gets its first virtual call and
// the handle (the clip, the group, the channel's index in it) is written to out; out's last word, and with nothing
// found the three after a cleared first, are copied from words of the frame the game never wrote. The answer the
// group (eax)
uint32_t NAL_Clip_FindChannelByName(uint32_t clip, uint32_t out, uint32_t bone, uint32_t name, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t L = entry - 0x1C;
    at<uint32_t>(out, 0) = 0;
    at<uint32_t>(out, 4) = at<uint32_t>(L, 0x10);
    at<uint32_t>(out, 8) = at<uint32_t>(L, 0x14);
    at<uint32_t>(out, 0xC) = at<uint32_t>(L, 0x18);
    at<uint32_t>(L, 0) = 0;
    at<uint32_t>(L, 4) = 0;
    ctx.ecx = out;
    ctx.edx = at<uint32_t>(L, 0x18);
    if (int32_t(at<uint32_t>(clip, 0x84)) <= 0) return 0;
    uint32_t ptr = at<uint32_t>(clip, 0x88) + 0x28;
    at<uint32_t>(L, 8) = ptr;
    for (;;) {
        const int32_t count = int32_t(at<uint32_t>(ptr, 0));
        if (count > 0) {
            uint32_t rec = at<uint32_t>(clip, 0x80) + at<uint32_t>(L, 0) * 40;
            for (int32_t j = 0; j < count; j++, rec += 40) {
                if (SameName(name, rec) &&
                    SameName(bone, at<uint32_t>(clip, 0x74) + at<uint32_t>(rec, 0x20) * 48)) {
                    const uint32_t off = at<uint32_t>(L, 4) * 48;
                    const uint32_t groups = at<uint32_t>(clip, 0x88);
                    const uint32_t obj = at<uint32_t>(groups + off, 0x20);
                    const uint32_t vt = at<uint32_t>(obj, 0);
                    {
                        GameEsp game(entry - 0x28);
                        CallScratch(at<uint32_t>(vt, 0), {{&X86Context::eax, vt}, {&X86Context::ecx, obj},
                                                          {&X86Context::edx, groups}, {&X86Context::ebx, uint32_t(j)},
                                                          {&X86Context::esi, off}, {&X86Context::edi, clip},
                                                          {&X86Context::ebp, at<uint32_t>(bone, 0x1C)}}, {});
                    }
                    const uint32_t group = at<uint32_t>(clip, 0x88) + off;
                    ctx.ecx = out;
                    ctx.edx = at<uint32_t>(L, 0x18);
                    at<uint32_t>(out, 0) = clip;
                    at<uint32_t>(out, 4) = group;
                    at<uint32_t>(out, 8) = uint32_t(j);
                    at<uint32_t>(out, 0xC) = ctx.edx;
                    return group;
                }
                at<uint32_t>(L, 0) = at<uint32_t>(L, 0) + 1;
            }
        }
        const uint32_t g = at<uint32_t>(L, 4) + 1;
        ptr += 0x30;
        at<uint32_t>(L, 4) = g;
        at<uint32_t>(L, 8) = ptr;
        ctx.ecx = g;
        ctx.edx = at<uint32_t>(clip, 0x84);
        if (!(int32_t(g) < int32_t(ctx.edx))) return ptr;
    }
}

// NAL_Clip_FindChannelData: the data of a channel (handle: +4 its group, +8 its index) for an anim instance (ebx: its
// clip +0x30, data cursor +0x50, present channel bits +0x54): each group's decoder (+0x20) starts the group with its
// virtual calls +0x50, +0x54, +0x58 on a cursor on the frame; each present channel (bit +0x24 + index) that is not
// the one sought is skipped (+0x5c). The answer the cursor at the channel, 0 when it is not found
uint32_t NAL_Clip_FindChannelData(uint32_t inst, uint32_t handle, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t cursor = entry - 0xC;
    at<uint32_t>(cursor, 0) = at<uint32_t>(inst, 0x50);
    const uint32_t clip = at<uint32_t>(inst, 0x30);
    uint32_t group = at<uint32_t>(clip, 0x88);
    at<uint32_t>(entry - 8, 0) = 0;
    if (int32_t(at<uint32_t>(clip, 0x84)) <= 0) return 0;
    GameEsp game(entry - 0x18);
    uint32_t edi = ctx.edi;
    auto vcall = [&](uint32_t slot) {
        const uint32_t obj = at<uint32_t>(group, 0x20);
        const uint32_t vt = at<uint32_t>(obj, 0);
        CallScratch(at<uint32_t>(vt, slot), {{&X86Context::eax, cursor}, {&X86Context::ecx, obj}, {&X86Context::edx, vt},
                                             {&X86Context::ebx, inst}, {&X86Context::esi, group},
                                             {&X86Context::edi, edi}, {&X86Context::ebp, clip}}, {cursor});
    };
    for (;;) {
        vcall(0x50);
        vcall(0x54);
        vcall(0x58);
        edi = 0;
        for (; int32_t(edi) < int32_t(at<uint32_t>(group, 0x28)); edi++) {
            const int32_t bit = int32_t(at<uint32_t>(group, 0x24) + edi);
            const uint32_t mask = 1u << (uint32_t(bit) & 0x1F);
            at<uint32_t>(entry - 4, 0) = mask;
            const int32_t word = int32_t(uint32_t(bit) + (uint32_t(bit >> 31) & 0x1F)) >> 5;
            ctx.edx = mask;
            if (!(at<uint32_t>(at<uint32_t>(inst, 0x54) + uint32_t(word) * 4, 0) & mask)) continue;
            if (at<uint32_t>(handle, 4) == group && at<uint32_t>(handle, 8) == edi) return at<uint32_t>(cursor, 0);
            vcall(0x5C);
        }
        const uint32_t g = at<uint32_t>(entry - 8, 0) + 1;
        group += 0x30;
        at<uint32_t>(entry - 8, 0) = g;
        ctx.ecx = at<uint32_t>(clip, 0x84);
        if (!(int32_t(g) < int32_t(ctx.ecx))) return 0;
    }
}

}  // namespace decomp

// the clip in edi; out, the bone's name and the channel's name on the stack (the function pops them); the answer in
// eax
DECOMP_FUNC(00022BE0) {
    using decomp::Arg;
    ctx.eax = decomp::NAL_Clip_FindChannelByName(ctx.edi, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    ctx.esp += 16;
}

// the instance in ebx, the channel's handle on the stack (the function pops it); the answer in eax
DECOMP_FUNC(00022D10) {
    ctx.eax = decomp::NAL_Clip_FindChannelData(ctx.ebx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}
