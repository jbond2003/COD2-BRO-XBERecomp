// anim / nal_math: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <vector>

// ---- from anim_script.cpp ----
// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {


// packed SSE values as the game's code handles them, lane by lane, with the instructions it uses
struct V4 {
    uint32_t u[4] = {};
    float f(int i) const { return std::bit_cast<float>(u[i]); }
    static V4 Load(uint32_t addr) {
        V4 v;
        for (int i = 0; i < 4; i++) v.u[i] = at<uint32_t>(addr, uint32_t(i) * 4);
        return v;
    }
    static V4 Reg(int r) {
        V4 v;
        for (int i = 0; i < 4; i++) v.u[i] = t_ctx->xmm[r].u[i];
        return v;
    }
    void Store(uint32_t addr) const {
        for (int i = 0; i < 4; i++) at<uint32_t>(addr, uint32_t(i) * 4) = u[i];
    }
    void ToReg(int r) const {
        for (int i = 0; i < 4; i++) t_ctx->xmm[r].u[i] = u[i];
    }
};
V4 Scalar(float x) {
    V4 v;
    v.u[0] = Bits(x);
    return v;
}
V4 Shufps(const V4& d, const V4& s, uint32_t imm) {
    V4 r;
    r.u[0] = d.u[imm & 3];
    r.u[1] = d.u[(imm >> 2) & 3];
    r.u[2] = s.u[(imm >> 4) & 3];
    r.u[3] = s.u[(imm >> 6) & 3];
    return r;
}
V4 Addps(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f(i) + b.f(i);
        r.u[i] = Bits(x);
    }
    return r;
}
V4 Subps(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f(i) - b.f(i);
        r.u[i] = Bits(x);
    }
    return r;
}
V4 Mulps(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f(i) * b.f(i);
        r.u[i] = Bits(x);
    }
    return r;
}

}  // namespace

// a rotation (quaternion at src) and translation (src+0x10, 3 floats) as a 3x4 matrix (out, the fourth column 0
// and +0x3c 1)
void AnimQuatPos_ToMatrix(uint32_t out, uint32_t src) {
    at<float>(out, 0x1C) = 0.0f;
    at<float>(out, 0x0C) = 0.0f;
    at<float>(out, 0x2C) = 0.0f;
    at<float>(out, 0x3C) = g(0x0083EB20);
    at<uint32_t>(out, 0x30) = at<uint32_t>(src, 0x10);
    at<uint32_t>(out, 0x34) = at<uint32_t>(src, 0x14);
    at<uint32_t>(out, 0x38) = at<uint32_t>(src, 0x18);
}



// Mat44_MultiplyInPlace: m (ecx; four rows of 4 floats, the last the translation) times b (second argument): each
// row of m becomes x * b0 + y * b1 + z * b2 (the last also + b3), written back to m and copied to out (first
// argument); xmm0..xmm6 as the game leaves them
void Mat44_MultiplyInPlace(uint32_t out, uint32_t b, uint32_t m) {
    const V4 b0 = V4::Load(b);
    const V4 b1 = V4::Load(b + 0x10);
    const V4 b2 = V4::Load(b + 0x20);
    const V4 m0 = V4::Load(m);
    const V4 m1 = V4::Load(m + 0x10);
    const V4 m2 = V4::Load(m + 0x20);
    const V4 m3 = V4::Load(m + 0x30);
    V4 row[3];
    V4 x5, x6;
    const V4* in[3] = {&m0, &m1, &m2};
    for (int i = 0; i < 3; i++) {
        V4 r = Mulps(b0, Shufps(*in[i], *in[i], 0x00));
        x6 = Mulps(b1, Shufps(*in[i], *in[i], 0x55));
        r = Addps(r, x6);
        x5 = Shufps(*in[i], *in[i], 0xAA);
        r = Addps(r, Mulps(b2, x5));
        row[i] = r;
    }
    const V4 b3 = V4::Load(b + 0x30);
    V4 x1 = Mulps(b0, Shufps(m3, m3, 0x00));
    x1 = Addps(b3, x1);
    const V4 x4 = Shufps(m3, m3, 0x55);
    x1 = Addps(x1, Mulps(b1, x4));
    const V4 x3 = Shufps(m3, m3, 0xAA);
    const V4 x0 = Mulps(b2, x3);
    x1 = Addps(x1, x0);
    row[0].Store(m);
    row[1].Store(m + 0x10);
    row[2].Store(m + 0x20);
    x1.Store(m + 0x30);
    row[0].Store(out);
    row[1].Store(out + 0x10);
    row[2].Store(out + 0x20);
    x1.Store(out + 0x30);
    x0.ToReg(0), x1.ToReg(1), m3.ToReg(2), x3.ToReg(3), x4.ToReg(4), x5.ToReg(5), x6.ToReg(6);
}

// Quat_Slerp (cdecl): out (unaligned) the blend of the aligned quaternions a and b at t: weights (1-t, t), or
// (1-t, -t) when their dot is negative; away from a dot of 1 ([0x0083efd8]) each weight w becomes sin(w*angle) /
// sin(angle) from a polynomial for the angle (two ranges split at [0x0083eb24], the upper one through an x87 sqrt)
// and a packed sine polynomial ([0x0082e850]); xmm0-xmm7 as the game leaves them
void Quat_Slerp(uint32_t out, uint32_t qa, uint32_t qb, float t) {
    V4 x[8];
    for (int r = 0; r < 8; r++) x[r] = V4::Reg(r);
    auto ss = [&](int d, char op, float s) {
        const float a = x[d].f(0);
        const float r = op == '+' ? a + s : op == '-' ? a - s : op == '*' ? a * s : a / s;
        x[d].u[0] = Bits(r);
    };
    x[7] = V4::Load(qa);
    x[6] = V4::Load(qb);
    x[0] = Mulps(x[7], x[6]);
    x[1] = Shufps(x[0], x[0], 0x0E);
    x[0] = Addps(x[0], x[1]);
    x[1] = Shufps(x[0], x[0], 0x01);
    ss(0, '+', x[1].f(0));
    x[1] = V4{};
    const float dot = x[0].f(0);
    x[4] = Scalar(dot);
    const float one = g(0x0083EB20);
    x[0] = Scalar(one);
    V4 w;
    if (0.0f > dot) {
        x[2] = Scalar(t);
        w.u[3] = x[1].u[0];
        x[3] = x[1];
        ss(0, '-', x[2].f(0));
        ss(3, '-', x[2].f(0));
        ss(1, '-', x[4].f(0));
        w.u[2] = Bits(one);
        w.u[1] = x[3].u[0];
        w.u[0] = x[0].u[0];
        x[4] = x[1];
    } else {
        w.u[3] = x[1].u[0];
        x[1] = Scalar(t);
        w.u[2] = x[0].u[0];
        ss(0, '-', x[1].f(0));
        w.u[1] = x[1].u[0];
        w.u[0] = x[0].u[0];
    }
    x[0] = w;
    x[1] = Scalar(g(0x0083EFD8));
    if (x[1].f(0) > x[4].f(0)) {
        x[1] = Scalar(g(0x0083EB24));
        if (x[1].f(0) > x[4].f(0)) {
            x[5] = x[4];
            ss(5, '*', x[4].f(0));
            x[2] = x[5];
            ss(2, '*', x[4].f(0));
            x[3] = x[2];
            ss(2, '*', g(0x0083EE9C));
            ss(3, '*', x[5].f(0));
            x[1] = x[3];
            ss(3, '*', g(0x0083EE98));
            ss(1, '*', x[5].f(0));
            ss(1, '*', g(0x0083EFD4));
            ss(1, '-', x[3].f(0));
            ss(1, '-', x[2].f(0));
            ss(1, '-', x[4].f(0));
            ss(1, '+', g(0x0083EE88));
        } else {
            const double d = X87(double(one) - double(x[4].f(0)));
            const double m = X87(d * double(g(0x0083EB24)));
            const float r = float(X87(std::sqrt(m)));
            x[4] = Scalar(r);
            x[5] = x[4];
            ss(5, '*', x[4].f(0));
            x[2] = x[5];
            ss(2, '*', x[4].f(0));
            ss(4, '*', g(0x0083EBA8));
            x[3] = x[2];
            ss(2, '*', g(0x0083EE90));
            ss(3, '*', x[5].f(0));
            x[1] = x[3];
            ss(3, '*', g(0x0083ED2C));
            ss(1, '*', x[5].f(0));
            ss(1, '*', g(0x0083EFD0));
            ss(1, '+', x[3].f(0));
            ss(1, '+', x[2].f(0));
            ss(1, '+', x[4].f(0));
        }
        x[4] = V4::Load(0x0082E850);
        x[1] = Shufps(x[1], x[1], 0x00);
        x[0] = Mulps(x[0], x[1]);
        x[1] = Mulps(x[0], x[0]);
        x[2] = x[1];
        x[3] = x[1];
        x[2] = Mulps(x[2], x[0]);
        x[3] = Mulps(x[3], x[2]);
        x[1] = Mulps(x[1], x[3]);
        x[5] = Shufps(x[4], x[4], 0xAA);
        x[1] = Mulps(x[1], x[5]);
        x[0] = Addps(x[0], x[1]);
        x[1] = Shufps(x[4], x[4], 0x55);
        x[3] = Mulps(x[3], x[1]);
        x[1] = Shufps(x[4], x[4], 0x00);
        x[2] = Mulps(x[2], x[1]);
        x[0] = Addps(x[0], x[3]);
        x[0] = Addps(x[0], x[2]);
        x[1] = Shufps(x[0], x[0], 0xAA);
        for (int i = 0; i < 4; i++) {
            const float q = x[0].f(i) / x[1].f(i);
            x[0].u[i] = Bits(q);
        }
    }
    x[1] = Shufps(x[0], x[0], 0x00);
    x[7] = Mulps(x[7], x[1]);
    x[2] = Shufps(x[0], x[0], 0x55);
    x[1] = x[7];
    x[6] = Mulps(x[6], x[2]);
    x[1] = Addps(x[1], x[6]);
    x[1].Store(out);
    for (int r = 0; r < 8; r++) x[r].ToReg(r);
}

// Quat_FromAxis3 (cdecl): out (aligned) the quaternion of the rotation matrix m (three aligned rows), from its
// trace past [0x0083efb8] or else its largest diagonal element: the root of 1 plus that sum (x87), the
// differences and sums of the off-diagonal pairs scaled by [0x0083eb24] over the root; xmm0-xmm5 as the game
// leaves them
void Quat_FromAxis3(uint32_t out, uint32_t m) {
    V4 x[6];
    for (int r = 0; r < 6; r++) x[r] = V4::Reg(r);
    auto ss = [&](int d, char op, float s) {
        const float a = x[d].f(0);
        const float r = op == '+' ? a + s : a - s;
        x[d].u[0] = Bits(r);
    };
    auto root = [&](float v) {
        const double sq = X87(std::sqrt(double(v)));
        return float(X87(double(g(0x0083EB24)) / sq));
    };
    const float one = g(0x0083EB20);
    x[2] = Scalar(at<float>(m, 0x28));
    x[1] = Scalar(at<float>(m, 0x14));
    x[0] = Scalar(at<float>(m, 0x00));
    x[3] = x[2];
    ss(3, '+', x[1].f(0));
    ss(3, '+', x[0].f(0));
    // comiss/jb: a NaN takes the diagonal branches
    const float trace = x[3].f(0), bound = g(0x0083EFB8);
    const bool by_trace = !(trace < bound) && trace == trace && bound == bound;
    if (by_trace) {
        ss(3, '+', one);
        const float r = root(x[3].f(0));
        x[1] = V4::Load(m);
        x[4] = V4::Load(m + 0x10);
        x[0] = Shufps(x[1], x[1], 0x55);
        x[2] = x[0];
        x[5] = Shufps(x[1], x[1], 0xAA);
        x[0] = Subps(x[4], x[2]);
        x[2] = V4::Load(m + 0x20);
        x[1] = Subps(x[5], x[2]);
        x[5] = Shufps(x[4], x[4], 0xAA);
        x[2] = Subps(x[2], x[5]);
        x[3] = Shufps(x[3], x[3], 0x00);
        x[2] = Shufps(x[2], x[1], 0x01);
        x[0] = Shufps(x[0], x[3], 0x00);
        x[2] = Shufps(x[2], x[0], 0x88);
        x[4] = Scalar(r);
        x[4] = Shufps(x[4], x[4], 0x00);
        x[2] = Mulps(x[2], x[4]);
        x[2].Store(out);
        for (int i = 0; i < 6; i++) x[i].ToReg(i);
        return;
    }
    if (x[1].f(0) > x[0].f(0) && x[1].f(0) > x[2].f(0)) {
        ss(1, '-', x[0].f(0));
        ss(1, '-', x[2].f(0));
        ss(1, '+', one);
        const float r = root(x[1].f(0));
        x[3] = V4::Load(m);
        x[2] = V4::Load(m + 0x20);
        x[0] = Shufps(x[3], x[3], 0xAA);
        x[4] = x[0];
        x[0] = V4::Load(m + 0x10);
        x[5] = Shufps(x[0], x[0], 0xAA);
        x[4] = Subps(x[4], x[2]);
        x[2] = Addps(x[2], x[5]);
        x[5] = Shufps(x[3], x[3], 0x55);
        x[0] = Addps(x[0], x[5]);
        x[2] = Shufps(x[2], x[4], 0x01);
        x[1] = Shufps(x[1], x[1], 0x00);
        x[3] = Scalar(r);
    } else if (!(x[1].f(0) > x[0].f(0)) && x[0].f(0) > x[2].f(0)) {
        ss(0, '-', x[1].f(0));
        ss(0, '-', x[2].f(0));
        ss(0, '+', one);
        const float r = root(x[0].f(0));
        x[1] = V4::Load(m + 0x10);
        x[2] = V4::Load(m + 0x20);
        x[3] = Shufps(x[1], x[1], 0xAA);
        x[4] = Subps(x[2], x[3]);
        x[3] = V4::Load(m);
        x[5] = Shufps(x[3], x[3], 0xAA);
        x[2] = Addps(x[2], x[5]);
        x[5] = Shufps(x[3], x[3], 0x55);
        x[1] = Addps(x[1], x[5]);
        x[2] = Shufps(x[2], x[4], 0x10);
        x[0] = Shufps(x[0], x[0], 0x00);
        x[3] = Scalar(r);
    } else {
        ss(2, '-', x[0].f(0));
        ss(2, '-', x[1].f(0));
        ss(2, '+', one);
        x[0] = x[2];
        const float r = root(x[0].f(0));
        x[1] = V4::Load(m);
        x[4] = V4::Load(m + 0x10);
        x[3] = V4::Load(m + 0x20);
        x[2] = Shufps(x[1], x[1], 0x55);
        x[5] = Subps(x[4], x[2]);
        x[2] = Shufps(x[4], x[4], 0xAA);
        x[4] = Addps(x[3], x[2]);
        x[2] = Shufps(x[1], x[1], 0xAA);
        x[3] = Addps(x[3], x[2]);
        x[0] = Shufps(x[0], x[0], 0x00);
        x[3] = Shufps(x[3], x[4], 0x10);
        x[0] = Shufps(x[0], x[5], 0x00);
        x[3] = Shufps(x[3], x[0], 0x88);
        x[1] = Scalar(r);
        x[1] = Shufps(x[1], x[1], 0x00);
        x[3] = Mulps(x[3], x[1]);
        x[3].Store(out);
        for (int i = 0; i < 6; i++) x[i].ToReg(i);
        return;
    }
    x[0] = Shufps(x[0], x[1], 0x00);
    x[3] = Shufps(x[3], x[3], 0x00);
    x[0] = Shufps(x[0], x[2], 0x88);
    x[0] = Mulps(x[0], x[3]);
    x[0].Store(out);
    for (int i = 0; i < 6; i++) x[i].ToReg(i);
}
}  // namespace

// the matrix in ecx, the quaternion popped by the callee
DECOMP_FUNC(0001C890) {
    ctx.eax = ctx.ecx;
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 0x2C);
    ctx.edx = ctx.eax + 0x20;
    ctx.esp += 8;
}

// out, the point and the matrix on the stack; out in eax
DECOMP_FUNC(0001C9F0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// out in eax, the source in ecx
DECOMP_FUNC(0001CBE0) {
    decomp::AnimQuatPos_ToMatrix(ctx.eax, ctx.ecx);
    const uint32_t src = ctx.ecx;
    ctx.ecx = decomp::at<uint32_t>(src, 0x18);
    ctx.edx = decomp::at<uint32_t>(src, 0x14);
    decomp::ReturnCdecl(ctx);
}

// the matrix in ecx; out and b popped by the callee; out in eax
DECOMP_FUNC(0001C5B0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::Mat44_MultiplyInPlace(out, decomp::Arg(ctx, 1), ctx.ecx);
    ctx.eax = out;
    ctx.ecx = out + 0x30;
    ctx.edx = decomp::at<uint32_t>(out, 0x3C);
    ctx.esp += 12;
}

// out, a, b and t on the stack (cdecl); eax out, ecx a
DECOMP_FUNC(0001C3B0) {
    decomp::Quat_Slerp(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::ArgF(ctx, 3));
    ctx.ecx = decomp::Arg(ctx, 1);
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// out and the matrix on the stack (cdecl); eax out
DECOMP_FUNC(000262A0) {
    decomp::Quat_FromAxis3(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// ---- from nal_math.cpp ----
// The NAL animation library's math: 4x4 matrices from rows, rigid inverses and the quaternion+translation transforms.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// Mat44_FromRows: the matrix (ecx) from four rows of 4 dwords
void Mat44_FromRows(uint32_t m, uint32_t r0, uint32_t r1, uint32_t r2, uint32_t r3) {
    const uint32_t rows[4] = {r0, r1, r2, r3};
    for (uint32_t r = 0; r < 4; r++)
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(m, r * 16 + i) = at<uint32_t>(rows[r], i);
}

// Mat44_InverseRigid: the inverse of a rigid matrix (ecx: rotation rows, translation at +0x30) into out: the
// rotation transposed and the translation turned back and negated, the last column (0, 0, 0, 1); xmm0..xmm6 as
// the game leaves them
void Mat44_InverseRigid(uint32_t m, uint32_t out) {
    float r[12];
    for (uint32_t i = 0; i < 12; i++) r[i] = at<float>(m, (i / 3) * 0x10 + (i % 3) * 4);
    const float tx = at<float>(m, 0x30);
    const float ty = at<float>(m, 0x34);
    const float tz = at<float>(m, 0x38);
    float w[3];
    float s1 = 0, s2 = 0, s3 = 0;
    for (int k = 0; k < 3; k++) {
        // row k of the transposed rotation is column k: r[k], r[3 + k], r[6 + k]
        s1 = tz * r[k * 3 + 2];
        s3 = ty * r[k * 3 + 1];
        s1 = s1 + s3;
        s2 = tx * r[k * 3 + 0];
        s1 = s1 + s2;
        w[k] = 0.0f - s1;
    }
    const uint32_t one = title_global<uint32_t>(0x0083EB20);
    for (uint32_t k = 0; k < 3; k++) {
        for (uint32_t j = 0; j < 3; j++) at<float>(out, k * 0x10 + j * 4) = r[j * 3 + k];
        at<uint32_t>(out, k * 0x10 + 0x0C) = 0;
    }
    for (uint32_t k = 0; k < 3; k++) at<float>(out, 0x30 + k * 4) = w[k];
    at<uint32_t>(out, 0x3C) = one;
    auto set = [](int reg, float v) {
        for (int i = 0; i < 4; i++) t_ctx->xmm[reg].u[i] = 0;
        t_ctx->xmm[reg].u[0] = Bits(v);
    };
    set(0, w[2]), set(1, s1), set(2, s2), set(3, s3), set(4, r[6]), set(5, r[7]), set(6, r[8]);
}

}  // namespace

// out in ecx, the four rows popped by the callee; out in eax
DECOMP_FUNC(000260D0) {
    const uint32_t m = ctx.ecx;
    decomp::Mat44_FromRows(m, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.eax = m;
    ctx.ecx = decomp::at<uint32_t>(m, 0x3C);
    ctx.edx = decomp::at<uint32_t>(m, 0x38);
    ctx.esp += 4 + 0x10;
}

// the matrix in ecx, out popped by the callee; out in eax
DECOMP_FUNC(00086AE0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::Mat44_InverseRigid(ctx.ecx, out);
    ctx.eax = out;
    ctx.ecx = out + 0x30;
    ctx.edx = decomp::at<uint32_t>(out, 0x3C);
    ctx.esp += 8;
}
