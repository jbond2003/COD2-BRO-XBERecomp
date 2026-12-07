// The camera shake's noise, decompiled: a shake channel's value at the current time, a sum of octaves of 1D
// gradient noise.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kPerm = 0x0093E758;  // the noise's permutation (256 ints)
constexpr uint32_t kGrad = 0x0093EFF0;  // its gradients (floats)

// CameraShake_NoiseSample (edi the channel: +0 its phase, +4 its octaves, +8 its speed, +0xc its amplitude): a phase
// outside 0..0x83ee50 is drawn again (rand, kept in 0..0x3fff as the game's signed remainder does); t is the time
// (0x97253c, ms) times 0x83eb4c times the speed plus the phase. Each octave i (1..octaves) samples the noise at i t
// (an x87 product at the game's precision, the table made first when 0x95f560 is 0): the lattice cell's two
// gradients blended by the smooth curve (c1 - c2 f) f f, scaled by the octave's weight (1, then times 0x83eb24 each
// octave) and summed. Answers the sum times the amplitude
float CameraShake_NoiseSample(uint32_t channel) {
    if (0.0f > at<float>(channel, 0) || at<float>(channel, 0) > g(0x0083EE50)) {
        int32_t r = int32_t(Call(0x001EFCC0, {}) & 0x80003FFFu);
        if (r < 0) r = int32_t((uint32_t(r - 1) | 0xFFFFC000u) + 1);
        at<float>(channel, 0) = float(r);
    }
    float t = float(title_global<int32_t>(0x0097253C)) * g(0x0083EB4C);
    t = t * at<float>(channel, 8);
    t = t + at<float>(channel, 0);
    float sum = 0.0f;
    float weight = g(0x0083EB20);
    for (uint32_t i = 1; i <= at<uint32_t>(channel, 4); i++) {
        double n = double(int32_t(i));
        if (int32_t(i) < 0) n = X87(n + double(g(0x0083EB2C)));
        const float x = float(X87(n * double(t)));
        if (title_global<uint32_t>(0x0095F560) == 0) Call(0x002A7DA0, {});
        float f = x + g(0x0083ED4C);
        const int32_t cell = sse_cvtt(f);
        const uint32_t i0 = uint32_t(cell) & 0xFF;
        f = f - float(cell);
        const float g0 = title_global<float>(kGrad + title_global<uint32_t>(kPerm + i0 * 4) * 4);
        const uint32_t i1 = (i0 + 1) & 0xFF;
        const float g1 = title_global<float>(kGrad + title_global<uint32_t>(kPerm + i1 * 4) * 4);
        const float k = f * g(0x0083EBA8);
        float b = f - g(0x0083EB20);
        b = b * g1;
        const float a = g0 * f;
        b = b - a;
        float s = g(0x0083EC9C) - k;
        s = s * f;
        s = s * f;
        b = b * s;
        b = b + a;
        b = b * weight;
        sum = b + sum;
        weight = weight * g(0x0083EB24);
    }
    return at<float>(channel, 0x0C) * sum;
}

}  // namespace
}  // namespace decomp

// the channel in edi; the answer in xmm0, eax the octaves as the game's loop leaves it
DECOMP_FUNC(002B7060) {
    const float v = decomp::CameraShake_NoiseSample(ctx.edi);
    ctx.eax = decomp::at<uint32_t>(ctx.edi, 4);
    ctx.xmm[0].f[0] = v;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}
