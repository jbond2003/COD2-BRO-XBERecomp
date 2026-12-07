// The ocean's height at a point: the sum of a wave set's four waves, worked out four lanes at a time as the game's
// packed SSE code does it (its own polynomial sine, reciprocals with one Newton step), decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A wave set (0xd0 bytes at 0x00901b30, four of them): +0 the base height, +0x50 and +0x60 the four waves' origins
// (x, y pairs), then one float per wave: +0x70 direction (degrees), +0x80 falloff, +0x90 length, +0xa0 amplitude,
// +0xb0 phase, +0xc0 speed.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kWaveSets = 0x00901B30;  // the four wave sets, 0xd0 bytes each
constexpr uint32_t kWaveTime = 0x00901E90;  // the ocean's clock (seconds)
constexpr uint32_t kPi = 0x007B3390;        // pi
constexpr uint32_t k180 = 0x0083EB60;       // 180
constexpr uint32_t k3PiOver2 = 0x0083EFE0;  // 3 pi / 2: sin(a + 3 pi / 2) is -cos(a)
constexpr uint32_t kRound = 0x00897920;     // 4 x 1.5 * 2^23: (v + it) - it rounds v to an integer
constexpr uint32_t kSignMask = 0x007B3270;  // 4 x -0.0
constexpr uint32_t kInv2Pi = 0x007B33A0;    // 4 x 1 / (2 pi)
constexpr uint32_t kHalf = 0x007B33B0;      // 4 x 0.5
constexpr uint32_t kQuarter = 0x007B33C0;   // 4 x 0.25
constexpr uint32_t kSin1 = 0x007B33D0;      // the sine's odd polynomial in the turn fraction: x, x^3, ... x^9
constexpr uint32_t kSin3 = 0x007B33E0;
constexpr uint32_t kSin5 = 0x007B33F0;
constexpr uint32_t kSin7 = 0x007B3400;
constexpr uint32_t kSin9 = 0x007B3410;
constexpr uint32_t kOne = 0x0083EB20;   // 1
constexpr uint32_t kZero = 0x0083EAFC;  // 0
constexpr uint32_t kTwo = 0x0083EBA8;   // 2
constexpr uint32_t kTwos = 0x007B32A0;  // 4 x 2
constexpr uint32_t kOnes = 0x007B3290;  // 4 x 1

// the packed operations, lane by lane as the game's instructions do them (a is the destination operand)
X86Xmm Load(uint32_t va) { return kernel::G<X86Xmm>(va); }
X86Xmm Splat(float v) { return X86Xmm{.f = {v, v, v, v}}; }
X86Xmm Add(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] + b.f[i];
    return r;
}
X86Xmm Sub(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] - b.f[i];
    return r;
}
X86Xmm Mul(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] * b.f[i];
    return r;
}
X86Xmm Div(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] / b.f[i];
    return r;
}
X86Xmm Max(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_max(a.f[i], b.f[i]);
    return r;
}
X86Xmm Min(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_min(a.f[i], b.f[i]);
    return r;
}
// rcpps, as the recompiler gives it (an exact 1 / x)
X86Xmm Rcp(const X86Xmm& a) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = 1.0f / a.f[i];
    return r;
}
X86Xmm AndNot(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = ~a.u[i] & b.u[i];
    return r;
}
X86Xmm Xor(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = a.u[i] ^ b.u[i];
    return r;
}
// shufps a, b, imm: lanes 0 and 1 from a, 2 and 3 from b
X86Xmm Shuf(const X86Xmm& a, const X86Xmm& b, uint32_t imm) {
    X86Xmm r;
    r.u[0] = a.u[imm & 3];
    r.u[1] = a.u[(imm >> 2) & 3];
    r.u[2] = b.u[(imm >> 4) & 3];
    r.u[3] = b.u[(imm >> 6) & 3];
    return r;
}

// the game's packed sine: the angle folded to a quarter-turn fraction u in [-1/4, 1/4], then an odd polynomial in u,
// summed from the highest power down. The game leaves its registers as they are at the end; the caller picks them up.
struct Sine {
    X86Xmm u, u4, u3c, u7c, sum;  // sum is sin without its first term u * kSin1 (added last, by the caller's order)
};
Sine SinPoly(const X86Xmm& v, const X86Xmm& sign) {
    const X86Xmm turns = Mul(Xor(sign, AndNot(sign, v)), Load(kInv2Pi));  // -|v| / 2 pi
    X86Xmm w = Sub(turns, Load(kRound));
    w = Add(w, Load(kRound));
    w = Sub(w, turns);
    w = Sub(w, Load(kHalf));
    Sine s;
    s.u = Sub(AndNot(sign, w), Load(kQuarter));
    const X86Xmm u2 = Mul(s.u, s.u);
    s.u4 = Mul(u2, u2);
    const X86Xmm u3 = Mul(s.u, u2);
    const X86Xmm u5 = Mul(s.u, s.u4);
    const X86Xmm u9 = Mul(u5, s.u4);
    const X86Xmm u7 = Mul(u3, s.u4);
    s.u3c = Mul(u3, Load(kSin3));
    s.u7c = Mul(u7, Load(kSin7));
    s.sum = Add(Mul(u9, Load(kSin9)), s.u7c);
    s.sum = Add(s.sum, Mul(u5, Load(kSin5)));
    s.sum = Add(s.sum, s.u3c);
    return s;
}

// the aligned frame's 16-byte rows, as the game leaves them
struct Frame {
    X86Xmm amp, speed, dist, two, result, rcp_length, pi, rcp_falloff, time, length;
};

}  // namespace

// Water_GetHeight: the height of wave set `index`'s ocean at (x, y): its base height plus, for each of the four waves,
// amplitude (kept only where the amplitude rounds to 1 or more) * (1 - min(1, distance / max(1, falloff))) *
// sin(pi * 2 * (phase - (speed * time - round(speed)) + distance / max(1, length))), where distance is how far (x, y)
// lies from the wave's origin along its direction. Returns the set's address (the game's eax) and fills `frame` and
// `regs` with what the game's registers and aligned frame hold at its end.
float Water_GetHeight(uint32_t index, uint32_t x, uint32_t y, Frame& f, X86Xmm regs[8], uint32_t& set_out) {
    const uint32_t set = index * 0xD0u + kWaveSets;
    set_out = set;
    const X86Xmm sign = Load(kSignMask);
    f.time = Splat(g(kWaveTime));
    f.pi = Splat(g(kPi));
    const X86Xmm radians = Div(Mul(at<X86Xmm>(set, 0x70), f.pi), Splat(g(k180)));

    // the four directions' (sin(a + 3 pi / 2), sin(a)) pairs: waves 0 and 1, then 2 and 3
    const float c = g(k3PiOver2);
    const X86Xmm quarter = X86Xmm{.f = {c, 0.0f, c, 0.0f}};
    const X86Xmm r01 = Shuf(Shuf(radians, radians, 0x00), Shuf(radians, radians, 0x11), 0x88);
    const Sine sa = SinPoly(Add(r01, quarter), sign);
    const X86Xmm r23 = Shuf(Shuf(radians, radians, 0x22), Shuf(radians, radians, 0x33), 0x88);
    const Sine sb = SinPoly(Add(r23, quarter), sign);

    const X86Xmm one = Splat(g(kOne));
    f.length = Max(one, at<X86Xmm>(set, 0x90));
    const X86Xmm falloff_max = Max(one, at<X86Xmm>(set, 0x80));
    f.rcp_falloff = Rcp(falloff_max);
    f.rcp_length = Rcp(f.length);
    const X86Xmm zero = Splat(g(kZero));
    const X86Xmm amplitude = at<X86Xmm>(set, 0xA0);
    const X86Xmm amp_rounded = Sub(Add(amplitude, Load(kRound)), Load(kRound));
    f.amp = Mul(amplitude, Min(one, Max(zero, amp_rounded)));

    // distance along each direction: (x - ox) * sin(a + 3 pi / 2) + (y - oy) * sin(a)
    const X86Xmm xy = X86Xmm{.u = {x, y, x, y}};
    const X86Xmm dirs_a = Add(sa.sum, Mul(sa.u, Load(kSin1)));
    const X86Xmm dirs_b = Add(sb.sum, Mul(sb.u, Load(kSin1)));
    const X86Xmm pa = Mul(Sub(xy, at<X86Xmm>(set, 0x50)), dirs_a);
    const X86Xmm pb = Mul(Sub(xy, at<X86Xmm>(set, 0x60)), dirs_b);
    const X86Xmm pb3 = Add(pb, Shuf(pb, pb, 0xFF));
    const X86Xmm pb1 = Add(pb, Shuf(pb, pb, 0x55));
    const X86Xmm pa3 = Add(pa, Shuf(pa, pa, 0xFF));
    const X86Xmm pa1 = Add(pa, Shuf(pa, pa, 0x55));
    const X86Xmm db = Shuf(pb1, pb3, 0x20);
    const X86Xmm dist = Shuf(Shuf(pa1, pa3, 0x20), db, 0x88);  // a0 + a1, a2 + a3, b0 + b1, b2 + b3
    f.dist = AndNot(sign, dist);
    f.speed = at<X86Xmm>(set, 0xC0);
    f.two = Splat(g(kTwo));

    // 1 / max(1, length) with one Newton step, then the wave's phase
    const X86Xmm length_nr = Mul(f.rcp_length, f.length);
    const X86Xmm inv_length = Mul(Sub(Load(kTwos), length_nr), f.rcp_length);
    const X86Xmm along = Mul(f.dist, inv_length);
    const X86Xmm speed_rounded = Sub(Add(f.speed, Load(kRound)), Load(kRound));
    const X86Xmm cycles = Sub(Mul(f.speed, Shuf(f.time, f.time, 0x00)), speed_rounded);
    X86Xmm phase = Sub(at<X86Xmm>(set, 0xB0), cycles);
    phase = Add(phase, along);
    phase = Mul(phase, f.two);
    phase = Mul(phase, f.pi);
    const Sine sw = SinPoly(phase, sign);
    const X86Xmm sw_u1 = Mul(sw.u, Load(kSin1));
    const X86Xmm wave = Add(sw.sum, sw_u1);

    // the falloff: 1 - clamp(distance / max(1, falloff), 0, 1), with the same Newton step
    const X86Xmm falloff_nr = Mul(f.rcp_falloff, falloff_max);
    const X86Xmm inv_falloff = Mul(Sub(Load(kTwos), falloff_nr), f.rcp_falloff);
    const X86Xmm ratio = Min(one, Mul(f.dist, inv_falloff));
    const X86Xmm clamped = Max(zero, ratio);
    const X86Xmm scale = Mul(Sub(Load(kOnes), clamped), f.amp);
    const X86Xmm heights = Mul(wave, scale);

    // (h0 + h2) + (h1 + h3), then the base height
    X86Xmm sum = Add(heights, Shuf(heights, heights, 0x0E));
    const X86Xmm sum1 = Shuf(sum, sum, 0x01);
    sum.f[0] = sum.f[0] + sum1.f[0];
    const X86Xmm base = at<X86Xmm>(set, 0x00);
    sum.f[0] = sum.f[0] + base.f[0];
    f.result = sum;

    regs[0] = sum;
    regs[1] = base;
    regs[2] = scale;
    regs[3] = ratio;
    regs[4] = falloff_nr;
    regs[5] = wave;
    regs[6] = zero;
    regs[7] = sw.u7c;
    return sum.f[0];
}

}  // namespace decomp

// (index, x, y) on the stack; the height on the x87 stack. The game's aligned frame below its saved ebp and its
// registers (eax the wave set, ecx and edx the amplitude row's last two words, xmm0-7) are left as it leaves them.
DECOMP_FUNC(00044EE0) {
    decomp::Frame f;
    X86Xmm regs[8];
    uint32_t set = 0;
    const float h = decomp::Water_GetHeight(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), f, regs, set);
    const uint32_t ebp = ctx.esp - 4;
    kernel::W32(ebp, ctx.ebp);
    const uint32_t frame = (ebp & 0xFFFFFFF0u) - 0xA0u;
    const X86Xmm* rows[10] = {&f.amp, &f.speed, &f.dist, &f.two, &f.result,
                              &f.rcp_length, &f.pi, &f.rcp_falloff, &f.time, &f.length};
    for (uint32_t i = 0; i < 10; i++) kernel::G<X86Xmm>(frame + i * 0x10) = *rows[i];
    for (int i = 0; i < 8; i++) ctx.xmm[i] = regs[i];
    ctx.eax = set;
    ctx.edx = decomp::at<uint32_t>(set, 0xA8);
    ctx.ecx = decomp::at<uint32_t>(set, 0xAC);
    x87_push(ctx, double(h));
    decomp::ReturnCdecl(ctx);
}
