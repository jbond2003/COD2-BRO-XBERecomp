// The camera shake's noise, decompiled: a shake channel's value at the current time, a sum of octaves of 1D
// gradient noise, and a shake's scale by the camera's distance.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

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

// CameraShake_SetDistanceScale (ebx the shake's origin or none; the shake and a range, ret 8): the shake's scale
// (+0x2c) is the global shake scale (0x964b80) over a distance: without an origin twice the scale (0x83eba8); else
// the camera's distance (the view matrix 0x62250's translation less the origin; the length by rsqrtss and one
// Newton step, a zero or NaN square kept as is) times the range, at least twice the scale; a distance of 0 gives the
// scale itself. Its frame is 16-aligned below the entry; answers the shake
uint32_t CameraShake_SetDistanceScale(uint32_t origin, uint32_t shake, float range) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = ((entry - 4) & ~15u) - 0x68;  // push ebp, the aligned frame
    ctx.esp = a - 8;                                 // push esi, edi
    const float scale = title_global<float>(0x00964B80);
    title_global<float>(a + 4) = scale;
    float d;
    if (origin == 0) {
        d = scale * g(0x0083EBA8);
    } else {
        const uint32_t view = Call(0x00062250, {});
        for (uint32_t k = 0; k < 0x40; k += 4) kernel::W32(a + 0x28 + k, at<uint32_t>(view, k));
        float v[3];
        for (uint32_t i = 0; i < 3; i++) {
            v[i] = title_global<float>(a + 0x58 + i * 4) - at<float>(origin, i * 4);
            v[i] = v[i] * v[i];
        }
        float square = v[0] + v[1];
        square = square + v[2];
        for (int i = 0; i < 4; i++) ctx.xmm[2].f[i] = v[1];  // xmm2 as the game leaves it (the y lane spread)
        const float zero = g(0x0082E680);
        float distance = square;
        if (!(square == zero || square != square || zero != zero)) {
            for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].u[i] = at<uint32_t>(0x0082E670, i * 4);
            const float y = 1.0f / std::sqrt(square);  // rsqrtss, exact as recompiled
            const float sy = square * y;
            const float syy = sy * y;
            float h = g(0x0082E660) - syy;
            h = h * sy;
            distance = h * g(0x0082E670);
            // xmm3 as the game leaves it: s y y, then the other lanes of the squared difference
            ctx.xmm[3].f[0] = syy;
            ctx.xmm[3].f[1] = v[1];
            ctx.xmm[3].f[2] = v[2];
            const float w = title_global<float>(a + 0x64) - at<float>(origin, 0x0C);
            ctx.xmm[3].f[3] = w * w;
        }
        d = distance * range;
        const float least = scale * g(0x0083EBA8);
        if (least > d) d = least;
    }
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0, ctx.xmm[1].u[i] = 0;
    const float zero = g(0x0083EAFC);
    if (d == zero) {  // ordered equal
        ctx.xmm[0].f[0] = g(0x0083EB20);
        at<float>(shake, 0x2C) = ctx.xmm[0].f[0];
        ctx.xmm[1].f[0] = scale * at<float>(shake, 0x2C);
    } else {
        ctx.xmm[0].f[0] = d;
        for (int i = 0; i < 4; i++) ctx.xmm[2].u[i] = 0;
        ctx.xmm[2].f[0] = g(0x0083EB20) / d;
        at<float>(shake, 0x2C) = ctx.xmm[2].f[0];
        ctx.xmm[1].f[0] = scale * ctx.xmm[2].f[0];
    }
    at<float>(shake, 0x2C) = ctx.xmm[1].f[0];
    ctx.esp = entry;
    return shake;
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

// the origin in ebx; the shake and the range (ret 8)
DECOMP_FUNC(002C94D0) {
    ctx.eax = decomp::CameraShake_SetDistanceScale(ctx.ebx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}
