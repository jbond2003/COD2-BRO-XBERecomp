// anim / nal_pose: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <cmath>

// ---- from nal_pose.cpp ----
// The NAL animation library's pose code: the two-bone IK chain's matrices.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// a packed SSE value, lane by lane as the game's mulps/addps/shufps compute it (the destination operand first)
struct Lanes {
    float v[4] = {};
};
Lanes Mul(const Lanes& a, const Lanes& b) {
    Lanes r;
    for (int i = 0; i < 4; i++) {
        const float x = a.v[i] * b.v[i];
        r.v[i] = x;
    }
    return r;
}
Lanes Add(const Lanes& a, const Lanes& b) {
    Lanes r;
    for (int i = 0; i < 4; i++) {
        const float x = a.v[i] + b.v[i];
        r.v[i] = x;
    }
    return r;
}
Lanes Splat(const Lanes& a, int lane) { return Lanes{{a.v[lane], a.v[lane], a.v[lane], a.v[lane]}}; }
void ToReg(int r, const Lanes& a) {
    for (int i = 0; i < 4; i++) t_ctx->xmm[r].f[i] = a.v[i];
}
}  // namespace

// NAL_IK_BuildChainMatrices (cdecl): the two-bone chain's matrices from the solved angles: the frame A = rows (dir,
// m = n x dir, n = (dir x pole) normalised through an x87 root, origin with w 1); upper = B * A with B turning by
// angle a (sine, cosine) twisted about x by t, lower = C * A with C turning by b and sitting length along B's x.
// Rows 0-2 of a product are A0*x + A1*y + A2*z, row 3 A3 + A0*x + A1*y + A2*z; xmm0-xmm6 as the game leaves them
void NAL_IK_BuildChainMatrices(float length, float sin_a, float cos_a, float sin_b, float cos_b, uint32_t origin,
                               uint32_t dir, uint32_t pole, float sin_t, float cos_t, uint32_t upper, uint32_t lower) {
    auto d = [&](uint32_t i) { return at<float>(dir, i * 4); };
    auto p = [&](uint32_t i) { return at<float>(pole, i * 4); };
    const float zero = 0.0f, one = g(0x0083EB20);
    const float t0 = p(2) * d(1);
    const float t1 = d(2) * p(1);
    const float c0 = t0 - t1;
    const float t2 = d(2) * p(0);
    const float t3 = d(0) * p(2);
    const float c1 = t2 - t3;
    const float t4 = d(0) * p(1);
    const float t5 = p(0) * d(1);
    const float c2 = t4 - t5;
    const double s0 = X87(double(c0) * double(c0));
    const double s1 = X87(double(c1) * double(c1));
    double sum = X87(s0 + s1);
    const double s2 = X87(double(c2) * double(c2));
    sum = X87(sum + s2);
    const double root = X87(std::sqrt(sum));
    const float inv = float(X87(double(one) / root));
    const float n2 = c2 * inv;
    const float n0 = inv * c0;
    const float n1 = inv * c1;
    const float u0 = d(2) * n1;
    const float u1 = n2 * d(1);
    const float m0 = u0 - u1;
    const float u2 = d(2) * n0;
    const float u3 = d(0) * n1;
    const float u4 = d(0) * n2;
    const float m1 = u4 - u2;
    const float u5 = n0 * d(1);
    const float m2 = u5 - u3;
    const Lanes A[4] = {{{d(0), d(1), d(2), zero}},
                        {{m0, m1, m2, zero}},
                        {{n0, n1, n2, zero}},
                        {{at<float>(origin, 0), at<float>(origin, 4), at<float>(origin, 8), one}}};
    const float neg_sin_t = zero - sin_t;
    const float neg_sin_a = zero - sin_a;
    const Lanes B[4] = {{{cos_a, sin_a * cos_t, sin_a * sin_t, zero}},
                        {{neg_sin_a, cos_a * cos_t, cos_a * sin_t, zero}},
                        {{zero, neg_sin_t, cos_t, zero}},
                        {{zero, zero, zero, one}}};
    const float reach = length * sin_a;
    const float sbc = sin_b * cos_t;
    const float sbs = sin_b * sin_t;
    const Lanes C[4] = {{{cos_b, zero - sbc, zero - sbs, zero}},
                        {{sin_b, cos_b * cos_t, cos_b * sin_t, zero}},
                        {{zero, neg_sin_t, cos_t, zero}},
                        {{length * cos_a, reach * cos_t, reach * sin_t, one}}};
    auto product = [&](const Lanes (&M)[4], uint32_t out) {
        Lanes row3;
        for (int r = 0; r < 4; r++) {
            const Lanes x = Mul(A[0], Splat(M[r], 0));
            Lanes acc = r == 3 ? Add(A[3], x) : x;
            acc = Add(acc, Mul(A[1], Splat(M[r], 1)));
            acc = Add(acc, Mul(A[2], Splat(M[r], 2)));
            for (int i = 0; i < 4; i++) at<float>(out, uint32_t(r * 16 + i * 4)) = acc.v[i];
            row3 = acc;
        }
        return row3;
    };
    product(B, upper);
    const Lanes row3 = product(C, lower);
    ToReg(0, row3);
    ToReg(1, Splat(C[3], 2));
    ToReg(2, Mul(A[2], Splat(C[3], 2)));
    ToReg(3, C[3]);
    ToReg(4, Splat(C[3], 1));
    ToReg(5, Splat(C[2], 2));
    ToReg(6, Mul(A[1], Splat(C[2], 1)));
}
}  // namespace

// the twelve arguments on the stack (cdecl); eax the lower matrix's last row, ecx and edx its last two words
DECOMP_FUNC(00093250) {
    using decomp::Arg;
    using decomp::ArgF;
    decomp::NAL_IK_BuildChainMatrices(ArgF(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ArgF(ctx, 4), Arg(ctx, 5),
                                      Arg(ctx, 6), Arg(ctx, 7), ArgF(ctx, 8), ArgF(ctx, 9), Arg(ctx, 10), Arg(ctx, 11));
    const uint32_t last = Arg(ctx, 11) + 0x30;
    ctx.eax = last;
    ctx.ecx = decomp::at<uint32_t>(last, 8);
    ctx.edx = decomp::at<uint32_t>(last, 12);
    decomp::ReturnCdecl(ctx);
}
