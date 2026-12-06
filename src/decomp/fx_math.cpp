// The effects system's vector math, decompiled: a vector rotated by a quaternion, a matrix from a quaternion and a
// translation, a box's eight corners, the particle actions' arc tangent and a weighted random pick from a list of
// parameter choices.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Every product and sum is one statement in the game's operand order (the first operand the one the game's
// instruction writes), so NaN inputs come out as the game's do.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

struct Vec4 {
    float v[4];
};

Vec4 Load4(uint32_t addr) {
    Vec4 r;
    for (uint32_t i = 0; i < 4; i++) r.v[i] = at<float>(addr, i * 4);
    return r;
}
void Store4(uint32_t addr, const Vec4& a) {
    for (uint32_t i = 0; i < 4; i++) at<float>(addr, i * 4) = a.v[i];
}
Vec4 Splat(float f) { return {{f, f, f, f}}; }
Vec4 Mul(const Vec4& a, const Vec4& b) {
    Vec4 r;
    for (int i = 0; i < 4; i++) r.v[i] = a.v[i] * b.v[i];
    return r;
}
Vec4 Add(const Vec4& a, const Vec4& b) {
    Vec4 r;
    for (int i = 0; i < 4; i++) r.v[i] = a.v[i] + b.v[i];
    return r;
}
Vec4 Sub(const Vec4& a, const Vec4& b) {
    Vec4 r;
    for (int i = 0; i < 4; i++) r.v[i] = a.v[i] - b.v[i];
    return r;
}
void SetXmm(int r, const Vec4& a) {
    for (int i = 0; i < 4; i++) t_ctx->xmm[r].f[i] = a.v[i];
}
void SetXmmScalar(int r, float f) {
    t_ctx->xmm[r] = {};
    t_ctx->xmm[r].f[0] = f;
}

// Quat_RotateVector: the vector (three floats, in place) rotated by the quaternion q (x, y, z, w): q * (v, 0) * the
// conjugate of q, the conjugate's parts taken as 0 - each. The game leaves the second result (before its last sum) in
// its argument's slot (arg_slot). edx the quaternion's w bits
void Quat_RotateVector(uint32_t q, uint32_t vec, uint32_t arg_slot) {
    const float zero = 0.0f;
    const float q0 = at<float>(q, 0), q1 = at<float>(q, 4), q2 = at<float>(q, 8), q3 = at<float>(q, 0xC);
    const float v0 = at<float>(vec, 0), v1 = at<float>(vec, 4), v2 = at<float>(vec, 8);
    const float nq0 = zero - q0;
    const float nq2 = zero - q2;
    // the product q * (v, 0)
    float t = v2 * q1;
    float a = v0 * q3;
    a = a + t;
    t = q0 * zero;
    a = a + t;
    t = q2 * v1;
    a = a - t;
    float b = v1 * q3;
    t = q0 * v2;
    b = b - t;
    t = q2 * v0;
    b = b + t;
    t = q1 * zero;
    b = b + t;
    float c = q0 * v1;
    t = v2 * q3;
    c = c + t;
    const float nq1 = zero - q1;
    t = v0 * q1;
    c = c - t;
    t = q2 * zero;
    c = c + t;
    float d = q3 * zero;
    t = q0 * v0;
    d = d - t;
    t = v1 * q1;
    d = d - t;
    t = q2 * at<float>(vec, 8);
    d = d - t;
    // times the conjugate
    float x = b * nq2;
    t = q3 * a;
    x = x + t;
    t = d * nq0;
    x = x + t;
    t = c * nq1;
    x = x - t;
    float y = d * nq1;
    t = nq2 * a;
    float z = d * nq2;
    y = y - t;
    t = q3 * b;
    float u = b * nq0;
    y = y + t;
    float w = nq1 * a;
    z = z + w;
    z = z - u;
    float s = c * nq0;
    kernel::W32(arg_slot, Bits(y));
    float r = q3 * c;
    y = y + s;
    z = z + r;
    at<float>(vec, 0) = x;
    at<float>(vec, 4) = y;
    at<float>(vec, 8) = z;
    t_ctx->edx = Bits(q3);
}

// Mat44_FromQuatTranslation: a 4x4 matrix (out, rows of four floats) from the quaternion q scaled by 0x83f1f0 (its
// parts x, y, z, w) and the translation row (four floats copied as the last row). The first three rows' fourth float
// is the row's first, as the game's packing leaves it. eax the last row, ecx and edx its last two words, the xmm
// registers as the game leaves them
void Mat44_FromQuatTranslation(uint32_t out, uint32_t q, uint32_t translation) {
    X86Context& c = *t_ctx;
    const float k = g(0x0083F1F0);
    const float one = g(0x0083EB20);
    float y = at<float>(q, 4), z = at<float>(q, 8), x = at<float>(q, 0), w = at<float>(q, 0xC);
    y = y * k;
    x = x * k;
    z = z * k;
    w = w * k;
    const float yy = y * y;
    float r00 = one - yy;
    const float zz = z * z;
    r00 = r00 - zz;
    const float xy = x * y;
    const float xz = x * z;
    const float wy = w * y;
    const float wz = w * z;
    const float zy = z * y;
    const float xx = x * x;
    const float r02 = wy + xz;
    const float r20 = xz - wy;
    const float wx = w * x;
    float one_xx = one - xx;
    const float r01 = xy - wz;
    const float r10 = wz + xy;
    const Vec4 row0 = {{r00, r01, r02, r00}};
    const float r12 = zy - wx;
    const float r11 = one_xx - zz;
    const float r22 = one_xx - yy;
    const Vec4 row1 = {{r10, r11, r12, r10}};
    Store4(out + 0x10, row1);
    const float r21 = wx + zy;
    const Vec4 row2 = {{r20, r21, r22, r20}};
    Store4(out + 0x20, row2);
    Store4(out, row0);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out + 0x30, i * 4) = at<uint32_t>(translation, i * 4);
    c.eax = out + 0x30;
    c.edx = at<uint32_t>(translation, 8);
    c.ecx = at<uint32_t>(translation, 0xC);
    SetXmm(0, row2);
    SetXmmScalar(1, r22);
    SetXmm(2, row1);
    SetXmmScalar(3, r21);
    SetXmmScalar(4, r20);
    SetXmmScalar(5, r10);
    SetXmm(6, row0);
    SetXmmScalar(7, r01);
}

// FxBox_GetCorners: a box's (min, max: four floats each) eight corners (out, four floats each): min, min plus the
// size along each axis (0x7c87b0, 0x7c87c0, 0x7c87d0: the axes), max less it along each, and max. eax the last
// corner, ecx and edx max's first two words, the xmm registers as the game leaves them
void FxBox_GetCorners(uint32_t box, uint32_t out) {
    X86Context& c = *t_ctx;
    const Vec4 lo = Load4(box), hi = Load4(box + 0x10);
    const Vec4 ax = Load4(0x007C87B0), ay = Load4(0x007C87C0), az = Load4(0x007C87D0);
    const Vec4 size = Sub(hi, lo);
    Store4(out, lo);
    const Vec4 dx = Splat(size.v[0]), dy = Splat(size.v[1]), dz = Splat(size.v[2]);
    Store4(out + 0x10, Add(lo, Mul(ax, dx)));
    Store4(out + 0x20, Add(lo, Mul(ay, dy)));
    Store4(out + 0x30, Add(lo, Mul(az, dz)));
    const Vec4 c4 = Sub(hi, Mul(ax, dx));
    Store4(out + 0x40, c4);
    const Vec4 c5 = Sub(hi, Mul(ay, dy));
    Store4(out + 0x50, c5);
    const Vec4 zstep = Mul(az, dz);
    const Vec4 c6 = Sub(hi, zstep);
    Store4(out + 0x60, c6);
    Store4(out + 0x70, hi);
    c.eax = out + 0x70;
    c.ecx = Bits(hi.v[0]);
    c.edx = Bits(hi.v[1]);
    SetXmm(0, zstep);
    SetXmm(1, dz);
    SetXmm(2, c6);
    SetXmm(3, c5);
    SetXmm(4, c4);
    SetXmm(5, dz);
}


// the arc tangent's polynomial on the reduced ratio r (below 0x83eb24: r + r^3 k9c + r^5 k98 + r^7 k94) or else on
// t = sqrt(|(1 - r) * 0x83eb24|) (0x83ee88 - (t k^a8 + t^3 k90 + t^5 k2c - t^7 k8c)); the half the game measures
// from 0x83ed0c (flip) has it subtracted from there. r_slot is the frame word the game keeps r and t in
float AtanPoly(float r, bool flip, uint32_t r_slot) {
    X86Context& c = *t_ctx;
    kernel::W32(r_slot, Bits(r));
    float x0, x1, x2, x3, x4;
    if (g(0x0083EB24) > r) {
        x4 = r;
        x3 = r * r;
        float r3 = x3 * r;
        x2 = r3;
        r3 = r3 * g(0x0083EE9C);
        x2 = x2 * x3;
        float r7 = x2;
        x2 = x2 * g(0x0083EE98);
        r7 = r7 * x3;
        r7 = r7 * g(0x0083EE94);
        r7 = r7 + x2;
        r7 = r7 + r3;
        r7 = r7 + r;
        if (flip) {
            x1 = r7;
            x0 = g(0x0083ED0C) - x1;
        } else {
            x1 = r3;
            x0 = r7;
        }
    } else {
        double d = X87(double(g(0x0083EB20)) - double(r));
        d = X87(d * double(g(0x0083EB24)));
        const float t = float(X87(std::sqrt(std::fabs(d))));
        kernel::W32(r_slot, Bits(t));
        x3 = t;
        x4 = t * t;
        float t3 = x4 * t;
        x3 = x3 * g(0x0083EBA8);
        x2 = t3;
        t3 = t3 * g(0x0083EE90);
        x2 = x2 * x4;
        float t7 = x2;
        x2 = x2 * g(0x0083ED2C);
        t7 = t7 * x4;
        t7 = t7 * g(0x0083EE8C);
        t7 = t7 - x2;
        t7 = t7 - t3;
        t7 = t7 - x3;
        t7 = t7 + g(0x0083EE88);
        if (flip) {
            x1 = t7;
            x0 = g(0x0083ED0C) - x1;
        } else {
            x1 = t3;
            x0 = t7;
        }
    }
    const float regs[5] = {x0, x1, x2, x3, x4};
    for (int i = 0; i < 5; i++) SetXmmScalar(i, regs[i]);
    (void)c;
    return x0;
}

// apsAtan2: the angle of (x, y) in radians by a polynomial (y over the length when y is the smaller, else x over it,
// measured from 0x83ed0c), x negative taking it from 0x7c8cc0 and y negative negating it; 0 when |y| + |x| is
// 0x83ed20. The result is pushed on the x87 stack and left in x's argument slot (x_slot); ah as the game's lahf after
// the first compare leaves it, xmm0 to xmm4 as its math leaves them. frame is the game's frame (three words)
void apsAtan2(float y, float x, uint32_t x_slot, uint32_t frame) {
    X86Context& c = *t_ctx;
    const float ax = std::fabs(x);
    const float ay = std::fabs(y);
    kernel::W32(frame + 4, Bits(ax));
    kernel::W32(frame, Bits(ay));
    const double sum = X87(double(ay) + double(ax));
    const double limit = double(g(0x0083ED20));
    const bool nan = sum != sum || limit != limit;
    const uint32_t ah = ((nan || limit == sum) ? 0x40u : 0u) | (nan ? 4u : 0u) | 2u | ((nan || limit < sum) ? 1u : 0u);
    c.eax = (c.eax & 0xFFFF00FFu) | (ah << 8);
    if (!nan && limit == sum) {
        c.xmm[0] = {};
        kernel::W32(x_slot, 0);
        x87_push(c, 0.0);
        return;
    }
    const double yy = X87(double(y) * double(y));
    const double xx = X87(double(x) * double(x));
    const double len = X87(std::sqrt(X87(yy + xx)));
    const float inv = float(X87(double(g(0x0083EB20)) / len));
    kernel::W32(frame + 8, Bits(inv));
    float angle;
    if (ay > ax) {
        const float r = inv * ax;
        angle = AtanPoly(r, true, frame);
    } else {
        const float r = inv * ay;
        angle = AtanPoly(r, false, frame);
    }
    c.xmm[1] = {};
    if (0.0f > x) {
        float f = g(0x007C8CC0);
        f = f - angle;
        c.xmm[2] = {};
        c.xmm[2].f[0] = f;
        angle = f;
    }
    if (0.0f > y) {
        float f = 0.0f;
        f = f - angle;
        c.xmm[1].f[0] = f;
        angle = f;
    }
    c.xmm[0].f[0] = angle;
    kernel::W32(x_slot, Bits(angle));
    x87_push(c, double(angle));
}

// ParamChoiceList_PickRandom: one of a list's choices (list: +0 the count, +4 on the choices) picked at random by
// weight: a choice's weight is its parameter set's field 0x21 (the set's +0x20 field defs, +0x1e their count; its
// value index in the choice's +0 table, the value at the def's +8), 1.0 when it has none; the first 32 weights are
// kept in the game's frame (frame: 0x80 bytes below the return address, the weights from +0xc). The game's rand
// (0x8d5a70) scaled by (sum - 0x83eafc) / 0x83ebc8 plus 0x83eafc at the x87 precision picks the choice whose
// running sum passes it, else the last. ecx the count - 1, edx the list, xmm0 to xmm3 as the game leaves them
uint32_t ParamChoiceList_PickRandom(uint32_t list, uint32_t frame) {
    X86Context& c = *t_ctx;
    const float one = g(0x0083EB20);
    const uint32_t count = at<uint32_t>(list, 0);
    float sum = 0.0f;
    float weight = 0.0f;
    kernel::W32(frame + 8, 0);
    uint32_t stored = 0;
    float x2 = 0.0f;
    if (count != 0) {
        x2 = one;
        for (uint32_t k = 0; k < count; k++) {
            const uint32_t choice = at<uint32_t>(list, 4 + k * 4);
            const uint32_t set = at<uint32_t>(choice, 4);
            const uint32_t defs = uint32_t(at<uint16_t>(set, 0x1E));
            uint32_t j = 0;
            for (; j < defs; j++)
                if (at<uint16_t>(at<uint32_t>(at<uint32_t>(set, 0x20), j * 4), 0) == 0x21) break;
            if (j >= defs) j = 0xFFFFFFFFu;
            const int32_t field = int16_t(uint16_t(j));
            weight = one;
            if (field != -1) {
                const int32_t value = at<int16_t>(at<uint32_t>(choice, 0), uint32_t(field) * 2);
                if (value != -1) {
                    const uint32_t def = at<uint32_t>(at<uint32_t>(set, 0x20), uint32_t(uint16_t(field)) * 4);
                    const uint32_t p = at<uint32_t>(def, 8) + uint32_t(uint16_t(value)) * 4;
                    if (p != 0) weight = at<float>(p, 0);
                }
            }
            if (int32_t(stored) < 0x20) {
                at<float>(frame + 0xC, stored * 4) = weight;
                stored++;
                kernel::W32(frame + 8, stored);
            }
            weight = weight + sum;
            sum = weight;
        }
    }
    at<float>(frame, 4) = sum;
    uint32_t seed = title_global<uint32_t>(0x008D5A70);
    seed = seed * 0x343FDu + 0x269EC3u;
    title_global<uint32_t>(0x008D5A70) = seed;
    const float r = float(int32_t(seed >> 17));
    at<float>(frame, 0) = r;
    double d = X87(double(sum) - double(g(0x0083EAFC)));
    d = X87(d * double(r));
    d = X87(d / double(g(0x0083EBC8)));
    d = X87(d + double(g(0x0083EAFC)));
    const float pick = float(d);
    at<float>(frame, 4) = pick;
    const uint32_t last = count - 1;
    float acc = 0.0f;
    float x1 = sum;
    uint32_t result = 0;
    bool found = false;
    if (last != 0) {
        x1 = pick;
        uint32_t i = 0;
        do {
            if (pick >= acc) {
                x2 = at<float>(frame + 0xC, i * 4);
                x2 = x2 + acc;
                if (x2 > pick) {
                    result = at<uint32_t>(list, 4 + i * 4);
                    found = true;
                    break;
                }
            }
            x2 = at<float>(frame + 0xC, i * 4);
            i++;
            x2 = x2 + acc;
            acc = x2;
        } while (i < last);
    }
    if (!found) result = at<uint32_t>(list, at<uint32_t>(list, 0) * 4);
    c.ecx = last;
    c.edx = list;
    SetXmmScalar(0, acc);
    SetXmmScalar(1, x1);
    SetXmmScalar(2, x2);
    c.xmm[3] = {};
    return result;
}


// FX_AxesFromForward: two axes at right angles to a unit forward vector (edi): right (esi) is (f2, -f0, f1) with its
// part along forward taken out (r - (f . r) f), then normalized unless its length (__CIsqrt, as a float) is
// 0x83eafc exactly; up (ebx) is right x forward. Every value read from memory where the game reads it
void FX_AxesFromForward(uint32_t f, uint32_t r, uint32_t up) {
    X86Context& ctx = *t_ctx;
    at<float>(r, 4) = 0.0f - at<float>(f, 0);
    at<uint32_t>(r, 8) = at<uint32_t>(f, 4);
    at<uint32_t>(r, 0) = at<uint32_t>(f, 8);
    float d = at<float>(f, 0) * at<float>(r, 0);
    float t = at<float>(f, 8) * at<float>(r, 8);
    d = d + t;
    t = at<float>(r, 4) * at<float>(f, 4);
    d = d + t;
    const float neg = 0.0f - d;
    t = at<float>(f, 0) * neg;
    at<float>(r, 0) = t + at<float>(r, 0);
    t = at<float>(f, 4) * neg;
    at<float>(r, 4) = t + at<float>(r, 4);
    t = at<float>(f, 8) * neg;
    const float r2 = t + at<float>(r, 8);
    const float r0 = at<float>(r, 0), r1 = at<float>(r, 4);
    at<float>(r, 8) = r2;
    float sq = r2 * r2;
    t = r0 * r0;
    sq = sq + t;
    t = r1 * r1;
    sq = sq + t;
    x87_push(ctx, double(sq));
    Call(0x0033ACF4, {});  // __CIsqrt
    const float len = float(X87_ST(0));
    x87_pop(ctx);
    if (!(len == g(0x0083EAFC))) {
        const float inv = g(0x0083EB20) / len;
        at<float>(r, 0) = at<float>(r, 0) * inv;
        at<float>(r, 4) = at<float>(r, 4) * inv;
        at<float>(r, 8) = at<float>(r, 8) * inv;
    }
    float a = at<float>(r, 4) * at<float>(f, 8);
    float b = at<float>(r, 8) * at<float>(f, 4);
    at<float>(up, 0) = a - b;
    a = at<float>(r, 8) * at<float>(f, 0);
    b = at<float>(f, 8) * at<float>(r, 0);
    at<float>(up, 4) = a - b;
    a = at<float>(f, 4) * at<float>(r, 0);
    b = at<float>(r, 4) * at<float>(f, 0);
    at<float>(up, 8) = a - b;
}


// Quat_FromEuler: three angles to a quaternion: each made by Quat_FromAxisAngle (0x9fe70) about its axis (0x7c87b0,
// 0x7c87c0, 0x7c87d0, each times 0x7c8790 lane by lane), z first, then x, then y, all in the game's 16-aligned frame
// below the entry esp, at the game's esp for each call; then y * (x * z), every product and sum in the game's order
void Quat_FromEuler(uint32_t out, uint32_t x_angle, uint32_t y_angle, uint32_t z_angle) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = ((entry - 4) & ~15u) - 0x40;
    const float one = g(0x007C8790);
    // the quaternion about an axis (0x7c87d0 etc.) by an angle into the frame at q; the axis built at axis
    const auto about = [&](uint32_t q, uint32_t axis_const, uint32_t axis, uint32_t angle) {
        for (uint32_t i = 0; i < 4; i++) at<float>(axis, i * 4) = g(axis_const + i * 4) * one;
        ctx.esp = frame;
        CallReg(&X86Context::ecx, q, 0x0009FE70, {axis, angle});
    };
    for (uint32_t i = 0; i < 4; i++) at<float>(frame + 0x10, i * 4) = one;
    about(frame, 0x007C87D0, frame + 0x20, z_angle);
    about(frame + 0x20, 0x007C87B0, frame + 0x30, x_angle);
    about(frame + 0x10, 0x007C87C0, frame + 0x30, y_angle);
    ctx.esp = entry;
    float a[4], b[4], c[4];
    for (uint32_t i = 0; i < 4; i++) {
        a[i] = at<float>(frame, i * 4);         // z
        b[i] = at<float>(frame + 0x20, i * 4);  // x
        c[i] = at<float>(frame + 0x10, i * 4);  // y
    }
    float t0 = b[2] * a[1];
    float p = a[3] * b[0];
    t0 = t0 + p;
    p = b[3] * a[0];
    t0 = t0 + p;
    p = a[2] * b[1];
    t0 = t0 - p;
    float t1 = b[1] * a[3];
    p = b[2] * a[0];
    t1 = t1 - p;
    p = a[1] * b[3];
    t1 = t1 + p;
    p = a[2] * b[0];
    t1 = t1 + p;
    float t2 = b[2] * a[3];
    p = b[1] * a[0];
    t2 = t2 + p;
    p = a[1] * b[0];
    t2 = t2 - p;
    p = a[2] * b[3];
    t2 = t2 + p;
    float t3 = b[3] * a[3];
    p = b[0] * a[0];
    t3 = t3 - p;
    p = b[1] * a[1];
    t3 = t3 - p;
    p = b[2] * a[2];
    t3 = t3 - p;
    float r0 = c[2] * t1;
    p = c[3] * t0;
    r0 = r0 + p;
    p = t3 * c[0];
    r0 = r0 + p;
    p = c[1] * t2;
    r0 = r0 - p;
    float r1 = c[1] * t3;
    p = c[2] * t0;
    r1 = r1 - p;
    p = c[3] * t1;
    r1 = r1 + p;
    p = t2 * c[0];
    r1 = r1 + p;
    float r2 = c[2] * t3;
    p = c[1] * t0;
    r2 = r2 + p;
    p = t1 * c[0];
    r2 = r2 - p;
    p = c[3] * t2;
    r2 = r2 + p;
    float r3 = c[3] * t3;
    p = t0 * c[0];
    r3 = r3 - p;
    p = c[1] * t1;
    r3 = r3 - p;
    p = c[2] * t2;
    r3 = r3 - p;
    at<float>(frame + 0x2C, 0) = t3;
    at<float>(frame, 0) = r0;
    at<float>(frame, 4) = r1;
    at<float>(frame, 8) = r2;
    at<float>(frame, 0xC) = r3;
    at<float>(out, 0) = r0;
    at<float>(out, 4) = r1;
    at<float>(out, 8) = r2;
    at<float>(out, 0xC) = r3;
    ctx.eax = out;
    ctx.ecx = out;
}

}  // namespace
}  // namespace decomp

// the quaternion in ecx, the vector on the stack (ret 4)
DECOMP_FUNC(0009F6C0) {
    const uint32_t vec = decomp::Arg(ctx, 0);
    decomp::Quat_RotateVector(ctx.ecx, vec, ctx.esp + 4);
    ctx.eax = vec;
    ctx.esp += 4 + 4;
}

// the matrix, the quaternion and the translation on the stack
DECOMP_FUNC(0009FA80) {
    decomp::Mat44_FromQuatTranslation(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the box and the corners on the stack
DECOMP_FUNC(0009F880) {
    decomp::FxBox_GetCorners(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// y and x on the stack; the result on the x87 stack
DECOMP_FUNC(000A4AC0) {
    decomp::apsAtan2(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), ctx.esp + 8, ctx.esp - 0xC);
    decomp::ReturnCdecl(ctx);
}

// the list on the stack
DECOMP_FUNC(00298F50) {
    ctx.eax = decomp::ParamChoiceList_PickRandom(decomp::Arg(ctx, 0), ctx.esp - 0x8C);
    decomp::ReturnCdecl(ctx);
}

// forward in edi, right in esi, up in ebx
DECOMP_FUNC(0029A430) {
    decomp::FX_AxesFromForward(ctx.edi, ctx.esi, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the quaternion out and the x, y and z angles on the stack; eax and ecx out
DECOMP_FUNC(000A00F0) {
    decomp::Quat_FromEuler(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}
