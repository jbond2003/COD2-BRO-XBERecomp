// The client game's view: camera shakes, shell shock, the view's place and angles. Adapted from cg_view.cpp of
// SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his.
// Each function was checked against the game's own code; where his version adds a feature of his engine, this one
// keeps the game's behaviour.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kCalcCameraShakeSlot = 0x0027D2F0;  // CG_CalcCameraShakeSlot(eax shake)
constexpr uint32_t kShakes = 0x0097300C;               // the 4 camera shakes, 0x24 bytes each

}  // namespace

// shell shock's screen blend (0x00973a58) and the two blurs (0x00961778, 0x0096177c) from the shell shock parameters:
// full strength until the last +0x6c ms of duration, then easing back to none; nothing without +0x68
void CG_ShellShockScreenParams(int32_t elapsed, uint32_t params, int32_t duration) {
    float& blend = title_global<float>(0x00973A58);
    float& blur0 = title_global<float>(0x00961778);
    float& blur1 = title_global<float>(0x0096177C);
    const auto full = [&] {
        blend = at<float>(params, 0x70);
        blur0 = at<float>(params, 0x74);
        blur1 = at<float>(params, 0x78);
    };
    const int32_t remaining = Wrap(uint32_t(duration) - uint32_t(elapsed));
    const int32_t fade = at<int32_t>(params, 0x6C);
    if (at<uint32_t>(params, 0x68) && remaining >= fade) return full();
    if (!at<uint32_t>(params, 0x68) || remaining <= 0) {
        blend = g(0x0083EB20);
        blur0 = 0.0f;
        blur1 = 0.0f;
        return;
    }
    const float f = float(remaining) / float(fade);
    const float one = g(0x0083EB20);
    if (f == one) return full();
    const float eased = (at<float>(params, 0x70) - one) * f;
    blend = eased + one;
    const float inverse = one / f;
    blur0 = at<float>(params, 0x74) * inverse;
    blur1 = at<float>(params, 0x78) * inverse;
}

// a new camera shake at origin: {start, scale, duration, radius, origin, strength, ...}; it takes a free slot (not
// started yet or finished), else the weakest one if that is weaker than this shake
void CG_StartShakeCamera(uint32_t origin, float scale, int32_t duration, float radius) {
    if (0.0f >= scale) return;
    if (!title_global<uint32_t>(0x009496B4)) return;
    const int32_t now = title_global<int32_t>(0x0097253C);
    GuestArray<uint32_t, 9> shake({uint32_t(now), Bits(scale), Bits(float(duration)), Bits(radius),
                                   at<uint32_t>(origin, 0), at<uint32_t>(origin, 4), at<uint32_t>(origin, 8)});
    CallEax(kCalcCameraShakeSlot, shake.addr(), {});
    int32_t slot = 0;
    for (; slot < 4; slot++) {
        const uint32_t s = kShakes + slot * 0x24;
        const int32_t start = at<int32_t>(s, 0);
        if (start > now) break;
        const float end = float(start) + at<float>(s, 8);
        if (float(now) >= end) break;
    }
    if (slot == 4) {
        float strength = at<float>(shake.addr(), 0x1C);
        for (int32_t i = 0; i < 3; i++) {
            const float other = at<float>(kShakes + i * 0x24, 0x1C);
            if (strength > other) {
                strength = other;
                slot = i;
            }
        }
        if (strength > at<float>(kShakes + 3 * 0x24, 0x1C))
            slot = 3;
        else if (slot == 4)
            return;
    }
    std::memcpy(kernel::HostPtr(kShakes + slot * 0x24), kernel::HostPtr(shake.addr()), 0x24);
}

}  // namespace decomp

// elapsed in edx, the parameters in ecx, the duration on the stack
DECOMP_FUNC(00278ED0) {
    decomp::CG_ShellShockScreenParams(int32_t(ctx.edx), ctx.ecx, int32_t(decomp::Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// the origin in eax, the scale in xmm0; the duration and radius on the stack
DECOMP_FUNC(0027FE10) {
    decomp::CG_StartShakeCamera(ctx.eax, ctx.xmm[0].f[0], int32_t(decomp::Arg(ctx, 0)), decomp::ArgF(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
