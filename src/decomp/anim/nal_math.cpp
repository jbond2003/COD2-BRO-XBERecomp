// anim / nal_math: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"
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
V4 Xorps(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) r.u[i] = a.u[i] ^ b.u[i];
    return r;
}

// the rotation rows of a unit quaternion (16-byte aligned: x, y, z, w) into m +0, +0x10, +0x20, the shared SSE
// steps of 0x1C890 and 0x1CBE0; xmm0..xmm7 as the game leaves them
void QuatRows(uint32_t m, uint32_t quat) {
    V4 x0 = V4::Load(quat);
    V4 x5 = V4::Load(0x0082E6B0);
    V4 x1 = Addps(x0, x0);
    V4 x2 = Shufps(x1, x1, 0xFF);
    V4 x3 = x2;
    x2 = Mulps(x0, x3);
    x3 = Xorps(V4::Load(0x0082E0B0), x2);
    V4 x4 = Shufps(x2, x2, 0xFF);
    x4 = Subps(x4, x5);
    V4 x6 = Shufps(x0, x0, 0x00);
    V4 x7 = Mulps(x1, x6);
    x5 = Shufps(x4, x3, 0x20);
    x5 = Shufps(x5, x2, 0x58);
    x5 = Addps(x5, x7);
    const V4 row0tmp = x5;
    x5 = Shufps(x2, x4, 0x02);
    x6 = Shufps(x5, x3, 0x08);
    x3 = Shufps(x3, x2, 0x01);
    x2 = Shufps(x0, x0, 0xAA);
    x5 = Shufps(x0, x0, 0x55);
    x0 = row0tmp;
    x7 = x1;
    x1 = Mulps(x1, x2);
    x2 = x0;
    x3 = Shufps(x3, x4, 0x08);
    x3 = Addps(x3, x1);
    x1 = V4::Load(0x0082E6A0);
    x2 = Shufps(x2, x1, 0x0A);
    x0 = Shufps(x0, x2, 0x84);
    x0.Store(m);
    x7 = Mulps(x7, x5);
    x6 = Addps(x6, x7);
    x0 = Shufps(x6, x1, 0x0A);
    x6 = Shufps(x6, x0, 0x84);
    x6.Store(m + 0x10);
    x0 = Shufps(x3, x1, 0x0A);
    x3 = Shufps(x3, x0, 0x84);
    x3.Store(m + 0x20);
    x0.ToReg(0), x1.ToReg(1), x2.ToReg(2), x3.ToReg(3), x4.ToReg(4), x5.ToReg(5), x6.ToReg(6), x7.ToReg(7);
}
}  // namespace

// a unit quaternion (the argument, 16-byte aligned: x, y, z, w) as the rows of a 3x4 matrix (ecx; rows 16 bytes,
// the fourth column 0 and +0x3c 1), in the game's SSE steps
void AnimQuat_ToMatrix(uint32_t m, uint32_t quat) {
    at<float>(m, 0x1C) = 0.0f;
    at<float>(m, 0x0C) = 0.0f;
    at<float>(m, 0x38) = 0.0f;
    at<float>(m, 0x34) = 0.0f;
    at<float>(m, 0x30) = 0.0f;
    at<float>(m, 0x2C) = 0.0f;
    at<float>(m, 0x3C) = g(0x0083EB20);
    QuatRows(m, quat);
}

// a rotation (quaternion at src) and translation (src+0x10, 3 floats) as a 3x4 matrix (out, the fourth column 0
// and +0x3c 1)
void AnimQuatPos_ToMatrix(uint32_t out, uint32_t src) {
    at<float>(out, 0x1C) = 0.0f;
    at<float>(out, 0x0C) = 0.0f;
    at<float>(out, 0x2C) = 0.0f;
    at<float>(out, 0x3C) = g(0x0083EB20);
    QuatRows(out, src);
    at<uint32_t>(out, 0x30) = at<uint32_t>(src, 0x10);
    at<uint32_t>(out, 0x34) = at<uint32_t>(src, 0x14);
    at<uint32_t>(out, 0x38) = at<uint32_t>(src, 0x18);
}

// the point (second argument, 4 floats) through the matrix (third argument: rows at +0, +0x10, +0x20, the
// translation at +0x30) into out (first argument, 3 floats); xmm0..xmm3 as the game leaves them
void AnimMatrix_TransformPoint(uint32_t out, uint32_t point, uint32_t m) {
    V4 x0 = V4::Load(point);
    V4 x2 = V4::Load(m);
    V4 x3 = V4::Load(m + 0x10);
    V4 x1 = Shufps(x0, x0, 0x00);
    x2 = Mulps(x2, x1);
    x1 = Addps(V4::Load(m + 0x30), x2);
    x2 = Shufps(x0, x0, 0x55);
    x3 = Mulps(x3, x2);
    x2 = Shufps(x0, x0, 0xAA);
    x0 = Mulps(V4::Load(m + 0x20), x2);
    x1 = Addps(x1, x3);
    x1 = Addps(x1, x0);
    at<uint32_t>(out, 0) = x1.u[0];
    at<uint32_t>(out, 4) = x1.u[1];
    at<uint32_t>(out, 8) = x1.u[2];
    Scalar(x1.f(2)).ToReg(0);
    x1.ToReg(1), x2.ToReg(2), x3.ToReg(3);
}


// two rotation+translation transforms (16-byte aligned quaternion, then translation at +0x10) combined into out:
// the quaternion product of a and b, and a's translation turned by b's rotation plus b's translation
void AnimTransform_Multiply(uint32_t out, uint32_t a, uint32_t b) {
    const V4 x0in = V4::Load(b);
    const V4 x1 = V4::Load(a);
    V4 x2 = Mulps(x1, x0in);
    V4 x3 = Shufps(x2, x2, 0x4E);
    x3 = Addps(x3, x2);
    x2 = Shufps(x1, x1, 0xC9);
    const V4 x4a = Mulps(x2, x0in);
    x2 = Shufps(x0in, x0in, 0xC9);
    V4 x5 = Mulps(x1, x2);
    x2 = Subps(x5, x4a);
    V4 x4 = V4::Load(0x008375D0);
    x5 = Shufps(x3, x3, 0x11);
    x5 = Addps(x5, x3);
    x3 = Shufps(x2, x2, 0xC9);
    x2 = Shufps(x0in, x0in, 0xFF);
    x5 = Mulps(x5, x4);
    x4 = Mulps(x1, x2);
    x2 = Shufps(x1, x1, 0xFF);
    V4 x0 = Mulps(x0in, x2);
    x0 = Addps(x0, x4);
    x0 = Addps(x0, x3);
    x0 = Subps(x0, x5);
    GuestArray<uint32_t, 4> quat({x0.u[0], x0.u[1], x0.u[2], x0.u[3]});
    GuestArray<uint32_t, 16> matrix({});
    GuestArray<uint32_t, 4> point({});
    AnimQuat_ToMatrix(matrix.addr(), b);
    AnimMatrix_TransformPoint(point.addr(), a + 0x10, matrix.addr());
    float s0 = at<float>(point.addr(), 0);
    float s1 = at<float>(point.addr(), 4);
    float s2 = at<float>(point.addr(), 8);
    s0 = s0 + at<float>(b, 0x10);
    s1 = s1 + at<float>(b, 0x14);
    s2 = s2 + at<float>(b, 0x18);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(quat.addr(), i * 4);
    at<float>(out, 0x10) = s0;
    at<float>(out, 0x14) = s1;
    at<float>(out, 0x18) = s2;
    Scalar(s0).ToReg(0), Scalar(s1).ToReg(1), Scalar(s2).ToReg(2);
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
    decomp::AnimQuat_ToMatrix(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.eax = ctx.ecx;
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 0x2C);
    ctx.edx = ctx.eax + 0x20;
    ctx.esp += 8;
}

// out, the point and the matrix on the stack; out in eax
DECOMP_FUNC(0001C9F0) {
    decomp::AnimMatrix_TransformPoint(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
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

// out, a and b on the stack; out in eax
DECOMP_FUNC(0001CAE0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::AnimTransform_Multiply(out, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.eax = out;
    ctx.ecx = out;
    ctx.edx = decomp::at<uint32_t>(out, 0x0C);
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

void AnimQuat_ToMatrix(uint32_t m, uint32_t quat);                         // anim_script.cpp
void AnimMatrix_TransformPoint(uint32_t out, uint32_t point, uint32_t m);  // anim_script.cpp
void AnimTransform_Multiply(uint32_t out, uint32_t a, uint32_t b);         // anim_script.cpp

// QuatTrans_Inverse: the inverse of a rotation (ecx: quaternion, 16-byte aligned) and translation (+0x10, 3 floats)
// into out: the conjugate (times the sign mask at 0x007c3460), and the negated translation turned by it
void QuatTrans_Inverse(uint32_t src, uint32_t out) {
    uint32_t q[4];
    for (uint32_t i = 0; i < 4; i++) {
        const float x = at<float>(src, i * 4) * title_global<float>(0x007C3460 + i * 4);
        q[i] = Bits(x);
    }
    GuestArray<uint32_t, 4> quat({q[0], q[1], q[2], q[3]});
    GuestArray<uint32_t, 16> matrix({});
    AnimQuat_ToMatrix(matrix.addr(), quat.addr());
    const float nx = 0.0f - at<float>(src, 0x10);
    const float ny = 0.0f - at<float>(src, 0x14);
    const float nz = 0.0f - at<float>(src, 0x18);
    GuestArray<uint32_t, 4> point({Bits(nx), Bits(ny), Bits(nz), 0});
    GuestArray<uint32_t, 4> moved({});
    AnimMatrix_TransformPoint(moved.addr(), point.addr(), matrix.addr());
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = q[i];
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(out, 0x10 + i * 4) = at<uint32_t>(moved.addr(), i * 4);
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

// QuatTrans_Power: a rotation and translation (second argument: quaternion, then 3 floats at +0x10) composed with
// itself power (third argument) times by squaring, from the identity (0x00909850), into out (first argument)
void QuatTrans_Power(uint32_t out, uint32_t qt, uint32_t power) {
    GuestArray<uint32_t, 8> result({});
    GuestArray<uint32_t, 8> base({});
    GuestArray<uint32_t, 8> product({});
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(base.addr(), i) = at<uint32_t>(qt, i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(base.addr(), 0x10 + i) = at<uint32_t>(qt, 0x10 + i);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(result.addr(), i) = title_global<uint32_t>(0x00909850 + i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(result.addr(), 0x10 + i) = title_global<uint32_t>(0x00909860 + i);
    int32_t n = int32_t(power);
    while (n != 0) {
        if (n & 1) {
            AnimTransform_Multiply(product.addr(), result.addr(), base.addr());
            for (uint32_t i = 0; i < 32; i += 4) at<uint32_t>(result.addr(), i) = at<uint32_t>(product.addr(), i);
        }
        n >>= 1;
        AnimTransform_Multiply(product.addr(), base.addr(), base.addr());
        for (uint32_t i = 0; i < 32; i += 4) at<uint32_t>(base.addr(), i) = at<uint32_t>(product.addr(), i);
    }
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(result.addr(), i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(out, 0x10 + i) = at<uint32_t>(result.addr(), 0x10 + i);
    for (int i = 0; i < 4; i++) t_ctx->xmm[0].u[i] = 0;
    t_ctx->xmm[0].u[0] = at<uint32_t>(out, 0x18);
}

// NAL_IK_TwoBoneAngles (cdecl, 13 arguments from args): the target (third) seen from the joint: the point (second)
// through the matrix (first) into p (eighth), the direction to the target into dir (ninth) normalised, its length
// over the eighth argument's slot; the cosines len*a + dir_scale*c (fourth to seventh floats: a b c d) into the
// eleventh and thirteenth clamped to [-1, 1], their sines (x87) into the tenth and twelfth
void NAL_IK_TwoBoneAngles(uint32_t args) {
    auto arg = [&](uint32_t i) { return at<uint32_t>(args, i * 4); };
    {
        GuestArray<uint32_t, 3> local({});
        AnimMatrix_TransformPoint(local.addr(), arg(1), arg(0));
        const uint32_t p = arg(7);
        for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(p, i) = at<uint32_t>(local.addr(), i);
    }
    const uint32_t t = arg(2), p = arg(7), dir = arg(8);
    const float dx = at<float>(t, 0) - at<float>(p, 0);
    const float dy = at<float>(t, 4) - at<float>(p, 4);
    const float dz = at<float>(t, 8) - at<float>(p, 8);
    at<float>(dir, 0) = dx;
    at<float>(dir, 4) = dy;
    at<float>(dir, 8) = dz;
    const float z = at<float>(dir, 8);
    const float y = at<float>(dir, 4);
    const float x = at<float>(dir, 0);
    const double xx = X87(double(x) * double(x));
    const double yy = X87(double(y) * double(y));
    double sum = X87(xx + yy);
    const double zz = X87(double(z) * double(z));
    sum = X87(sum + zz);
    const double len = X87(std::sqrt(sum));
    at<float>(args, 7 * 4) = float(len);
    const float one = g(0x0083EB20);
    const float lenf = at<float>(args, 7 * 4);
    const float scale = one / lenf;
    const float nx = at<float>(dir, 0) * scale;
    const float ny = at<float>(dir, 4) * scale;
    const float nz = at<float>(dir, 8) * scale;
    at<float>(dir, 0) = nx;
    at<float>(dir, 4) = ny;
    at<float>(dir, 8) = nz;
    const float c1a = lenf * at<float>(args, 3 * 4);
    const float c2a = lenf * at<float>(args, 4 * 4);
    const float c1b = scale * at<float>(args, 5 * 4);
    const float c2b = scale * at<float>(args, 6 * 4);
    const float c1 = c1a + c1b;
    at<float>(arg(10), 0) = c1;
    const float c2 = c2a + c2b;
    at<float>(arg(12), 0) = c2;
    const float lo = g(0x0083EB34);
    // comiss: a NaN keeps its value
    const float v1 = at<float>(arg(10), 0);
    at<float>(arg(10), 0) = v1 > one ? one : lo > v1 ? lo : v1;
    const float v2 = at<float>(arg(12), 0);
    float xmm2 = one, xmm1;
    if (v2 > one) xmm1 = one;
    else {
        xmm2 = v2;
        xmm1 = lo > v2 ? lo : v2;
    }
    at<float>(arg(12), 0) = xmm1;
    const double s1 = X87(double(at<float>(arg(10), 0)) * double(at<float>(arg(10), 0)));
    at<float>(arg(9), 0) = float(X87(std::sqrt(X87(double(one) - s1))));
    const double s2 = X87(double(at<float>(arg(12), 0)) * double(at<float>(arg(12), 0)));
    at<float>(arg(11), 0) = float(X87(std::sqrt(X87(double(one) - s2))));
    X86Context& c = *t_ctx;
    for (int r = 0; r < 5; r++) for (int i = 1; i < 4; i++) c.xmm[r].u[i] = 0;
    c.xmm[0].f[0] = v2;
    c.xmm[1].f[0] = xmm1;
    c.xmm[2].f[0] = xmm2;
    c.xmm[3].f[0] = c1;
    c.xmm[4].f[0] = c1b;
}
}  // namespace

// out in ecx, the four rows popped by the callee; out in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Mat44_FromRows: the matrix (ecx) from four rows of 4 dwords
static void Mat44_FromRows(X86Context& c) {
    c.eax = c.ecx;  // 000260D0 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 000260D2 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx);  // 000260D6 mov edx, [ecx]
    W32(c.eax, c.edx);  // 000260D8 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 000260DA mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000260DD mov [eax+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 000260E0 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 000260E3 mov [eax+0x08], edx
    c.ecx = R32(c.ecx + 0xCu);  // 000260E6 mov ecx, [ecx+0x0C]
    W32(c.eax + 0xCu, c.ecx);  // 000260E9 mov [eax+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 000260EC mov ecx, [esp+0x08]
    c.edx = R32(c.ecx);  // 000260F0 mov edx, [ecx]
    W32(c.eax + 0x10u, c.edx);  // 000260F2 mov [eax+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 000260F5 mov edx, [ecx+0x04]
    W32(c.eax + 0x14u, c.edx);  // 000260F8 mov [eax+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 000260FB mov edx, [ecx+0x08]
    W32(c.eax + 0x18u, c.edx);  // 000260FE mov [eax+0x18], edx
    c.ecx = R32(c.ecx + 0xCu);  // 00026101 mov ecx, [ecx+0x0C]
    W32(c.eax + 0x1Cu, c.ecx);  // 00026104 mov [eax+0x1C], ecx
    c.ecx = R32(c.esp + 0xCu);  // 00026107 mov ecx, [esp+0x0C]
    c.edx = R32(c.ecx);  // 0002610B mov edx, [ecx]
    W32(c.eax + 0x20u, c.edx);  // 0002610D mov [eax+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 00026110 mov edx, [ecx+0x04]
    W32(c.eax + 0x24u, c.edx);  // 00026113 mov [eax+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 00026116 mov edx, [ecx+0x08]
    W32(c.eax + 0x28u, c.edx);  // 00026119 mov [eax+0x28], edx
    c.ecx = R32(c.ecx + 0xCu);  // 0002611C mov ecx, [ecx+0x0C]
    W32(c.eax + 0x2Cu, c.ecx);  // 0002611F mov [eax+0x2C], ecx
    c.ecx = R32(c.esp + 0x10u);  // 00026122 mov ecx, [esp+0x10]
    c.edx = R32(c.ecx);  // 00026126 mov edx, [ecx]
    W32(c.eax + 0x30u, c.edx);  // 00026128 mov [eax+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0002612B mov edx, [ecx+0x04]
    W32(c.eax + 0x34u, c.edx);  // 0002612E mov [eax+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 00026131 mov edx, [ecx+0x08]
    W32(c.eax + 0x38u, c.edx);  // 00026134 mov [eax+0x38], edx
    c.ecx = R32(c.ecx + 0xCu);  // 00026137 mov ecx, [ecx+0x0C]
    W32(c.eax + 0x3Cu, c.ecx);  // 0002613A mov [eax+0x3C], ecx
    return Ret(c, 0x10);  // 0002613D ret 0x10
}
}  // namespace decomp::exact
DECOMP_FUNC(000260D0) { decomp::exact::Mat44_FromRows(ctx); }

// the source in ecx, out popped by the callee; out in eax
DECOMP_FUNC(0008D730) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::QuatTrans_Inverse(ctx.ecx, out);
    ctx.eax = out;
    ctx.ecx = decomp::at<uint32_t>(out, 0x18);
    ctx.edx = decomp::at<uint32_t>(out, 0x14);
    ctx.esp += 8;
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

// out, the transform and the power on the stack; out in eax
DECOMP_FUNC(0008D7E0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::QuatTrans_Power(out, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.eax = out;
    ctx.ecx = out;
    ctx.edx = decomp::at<uint32_t>(out, 0x0C);
    decomp::ReturnCdecl(ctx);
}

// the arguments on the stack (cdecl); eax, ecx and edx the cosine and sine pointers as the game leaves them
DECOMP_FUNC(000930B0) {
    decomp::NAL_IK_TwoBoneAngles(ctx.esp + 4);
    ctx.eax = decomp::Arg(ctx, 11);
    ctx.ecx = decomp::Arg(ctx, 12);
    ctx.edx = decomp::Arg(ctx, 9);
    decomp::ReturnCdecl(ctx);
}
