// The common engine's maths helpers: two bounding spheres merged, a 3x4 rotation matrix from an axis and the sine
// and cosine of its angle, from a rotation vector and between two vectors, a quaternion from a rotation vector, a
// quaternion to a 4x4 matrix and back, a rigid 4x4 matrix inverted, a fast arc cosine, a ray's fraction to a plane,
// angle differences wrapped into [-180, 180] (one angle, two angles against the view's, three against another set),
// 2D and 3D distances, the pitch of a plane along a yaw, a rotation matrix's angles, a general 4x4 matrix inverted,
// a vector's angles (vectoangles, and its copy without the wrap to [0, 360)), the noise tables made, and a
// vector's yaw (two ways) and pitch.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kOne = 0x0083EB20;      // 1.0f
constexpr uint32_t kHalf = 0x0083EB24;     // 0.5f
constexpr uint32_t k180 = 0x0083EB60;      // 180.0f
constexpr uint32_t k360 = 0x0083EBCC;      // 360.0f
constexpr uint32_t kMinus180 = 0x0083EBD0; // -180.0f
constexpr uint32_t k360d = 0x0083ED40;     // 360.0 (double), the fmod divisor
constexpr uint32_t kTinyLen = 0x0083EFFC;  // below this length a rotation is the identity
constexpr uint32_t kZero = 0x0083ED20;     // 0.0f
constexpr uint32_t kTwo = 0x0083EBA8;      // 2.0f
constexpr uint32_t k90 = 0x0083EB64;       // 90.0f
constexpr uint32_t k270 = 0x0083EFCC;      // 270.0f
constexpr uint32_t kMinus90 = 0x0083EFC8;  // -90.0f
constexpr uint32_t kHalfPi = 0x0083ED0C;   // pi / 2
constexpr uint32_t kPi = 0x0083ED00;       // pi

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

// fmod(x, y) through the game's C library (__CIfmod 0x0033acda: x and y on the x87 stack, the result left there);
// eax, ecx and edx as it leaves them
double CrtFmod(double x, double y) {
    X86Context& c = *t_ctx;
    x87_push(c, x);
    x87_push(c, y);
    CallScratch(0x0033ACDA, {}, {});
    const double r = c.st[c.top & 7];
    x87_pop(c);
    return r;
}

// the square root of an x87 value through the game's C library (__CIsqrt 0x0033acf4); eax, ecx and edx as it leaves
// them
double CrtSqrt(double x) {
    X86Context& c = *t_ctx;
    x87_push(c, x);
    CallScratch(0x0033ACF4, {}, {});
    const double r = c.st[c.top & 7];
    x87_pop(c);
    return r;
}

void SetLanes(X86Xmm& x, float a, float b, float c, float d) {
    x.f[0] = a, x.f[1] = b, x.f[2] = c, x.f[3] = d;
}

// an angle difference a - b (x87, at the game's precision) taken mod 360 and stored as a float, then brought into
// [-180, 180] by one step of 360 each way (the game's SSE compares); xmm0 the answer and xmm1 -180
float AngleDiff180(float a, float b, float& raw) {
    raw = float(CrtFmod(X87(double(a) - double(b)), title_global<double>(k360d)));
    float v = raw;
    if (v > g(k180)) v = v - g(k360);
    if (g(kMinus180) > v) v = v + g(k360);
    SetLanes(t_ctx->xmm[0], v, 0.0f, 0.0f, 0.0f);
    SetLanes(t_ctx->xmm[1], g(kMinus180), 0.0f, 0.0f, 0.0f);
    return v;
}

// the SSE length of a 4-lane vector's first three lanes as the game takes it: x*x + y*y + z*z, and when that is not
// equal to the constant's first lane (zero), its square root by rsqrtss and one Newton step with the two constants
// (the recompiled rsqrtss is exact, and so is this one); an equal or not-a-number sum is returned as it is
float SseLength(float x, float y, float z, uint32_t zero, uint32_t three, uint32_t half, bool* copied = nullptr) {
    const float xx = x * x, yy = y * y, zz = z * z;
    float sum = xx + yy;
    sum = sum + zz;
    if (copied) *copied = sum == g(zero) || sum != sum;
    if (sum == g(zero) || sum != sum) return sum;
    const float r = 1.0f / std::sqrt(sum);
    const float x0 = sum * r;
    const float x4 = x0 * r;
    float v = g(three) - x4;
    v = v * x0;
    v = v * g(half);
    return v;
}

// one cofactor of a 4x4 inverse: (p1 + p2 + p3) - (q1 + q2 + q3), each sum left to right
float Cofactor(float p1, float p2, float p3, float q1, float q2, float q3) {
    float p = p1 + p2;
    p = p + p3;
    float q = q1 + q2;
    q = q + q3;
    return p - q;
}

}  // namespace

// Sphere_Merge: the sphere (centre a, 16 bytes aligned, radius *ra) grown to hold the sphere b, rb: b replaces it when
// it holds a and is larger, nothing changes when a holds b; else the new radius is half the distance plus both radii
// (x87) and the centre half of a + b plus the distance's step (the radius difference over the distance) along a to
// b. eax and edx as the game leaves them
void Sphere_Merge(X86Context& c, uint32_t a, uint32_t ra, uint32_t b, float rb) {
    float d[4], sq[4];
    for (int i = 0; i < 4; i++) d[i] = at<float>(b, i * 4) - at<float>(a, i * 4);
    for (int i = 0; i < 4; i++) sq[i] = d[i] * d[i];
    float dist2 = sq[0] + sq[1];
    dist2 = dist2 + sq[2];
    const float dr = rb - at<float>(ra, 0);
    const float dr2 = dr * dr;
    if (!(dr2 < dist2 || dr2 != dr2 || dist2 != dist2)) {
        c.eax = b;
        if (rb > at<float>(ra, 0)) {
            for (int i = 0; i < 4; i++) at<uint32_t>(a, i * 4) = at<uint32_t>(b, i * 4);
            c.eax = at<uint32_t>(b, 12);
            at<float>(ra, 0) = rb;
        }
        return;
    }
    const double dist = X87(std::sqrt(double(dist2)));
    double r = X87(dist + double(at<float>(ra, 0)));
    r = X87(r + double(rb));
    r = X87(r * double(g(kHalf)));
    at<float>(ra, 0) = float(r);
    const float step = float(X87(double(dr) / dist));
    float av[4], bv[4];
    for (int i = 0; i < 4; i++) av[i] = at<float>(a, i * 4), bv[i] = at<float>(b, i * 4);
    c.edx = at<uint32_t>(b, 8);
    c.eax = at<uint32_t>(b, 12);
    for (int i = 0; i < 4; i++) {
        const float sum = bv[i] + av[i];
        const float along = step * d[i];
        const float centre = sum + along;
        at<float>(a, i * 4) = g(kHalf) * centre;
    }
}

// Mat34_FromAxisSinCos: the 3x4 rotation matrix (rows of four floats) about the unit axis (16 bytes) by the angle of
// sine s and cosine co, each term as the game's SSE takes it (t = 1 - co: xx*t + co, xy*t + z*s, xz*t - y*s, ...);
// each row's fourth float repeats its first. eax the third row, ecx and edx its last two floats
void Mat34_FromAxisSinCos(X86Context& c, uint32_t out, const float axis[4], float s, float co) {
    const float t = g(kOne) - co;
    const float a0 = axis[0], a1 = axis[1], a2 = axis[2];
    const float p00 = a0 * a0, p01 = a0 * a1, p02 = a0 * a2, p12 = a1 * a2, p11 = a1 * a1, p22 = a2 * a2;
    const float t00 = p00 * t, t01 = p01 * t, t02 = p02 * t, t12 = p12 * t, t11 = p11 * t, t22 = p22 * t;
    const float s0 = a0 * s, s1 = a1 * s, s2 = a2 * s;
    const float row0[4] = {t00 + co, s2 + t01, t02 - s1, t00 + co};
    const float row1[4] = {t01 - s2, t11 + co, s0 + t12, t01 - s2};
    const float row2[4] = {s1 + t02, t12 - s0, t22 + co, s1 + t02};
    for (int i = 0; i < 4; i++) {
        at<float>(out, i * 4) = row0[i];
        at<float>(out, 0x10 + i * 4) = row1[i];
        at<float>(out, 0x20 + i * 4) = row2[i];
    }
    c.eax = out + 0x20;
    c.ecx = at<uint32_t>(out, 0x28);
    c.edx = at<uint32_t>(out, 0x2C);
}

// Mat34_FromRotationVector: the rotation about v (16 bytes) by its length times scale (x87): the identity
// (Matrix_Identity) when the length is below 0x0083effc; else the axis v over its length and the sine and cosine of
// the angle (the recompiled fsin and fcos)
void Mat34_FromRotationVector(X86Context& c, uint32_t out, uint32_t v, float scale) {
    float vv[4];
    for (int i = 0; i < 4; i++) vv[i] = at<float>(v, i * 4);
    const float len = SseLength(vv[0], vv[1], vv[2], 0x007CD650, 0x007CD630, 0x007CD640);
    if (g(kTinyLen) > len) {
        CallScratch(0x0001C140, {}, {out});
        return;
    }
    const double angle = X87(double(len) * double(scale));
    const float inv = g(kOne) / len;
    float axis[4];
    for (int i = 0; i < 4; i++) axis[i] = inv * vv[i];
    const float co = float(std::cos(angle));
    const float s = float(std::sin(angle));
    Mat34_FromAxisSinCos(c, out, axis, s, co);
}

// Mat34_RotationBetweenVectors: the rotation taking a to b (16 bytes each): about their cross product, the identity
// (Matrix_Identity) when its squared length is below 0x0083effc; the sine and cosine from the cross product's length
// and the dot product over their joint length (x87)
void Mat34_RotationBetweenVectors(X86Context& c, uint32_t out, uint32_t a, uint32_t b) {
    float av[4], bv[4];
    for (int i = 0; i < 4; i++) av[i] = at<float>(a, i * 4), bv[i] = at<float>(b, i * 4);
    // (a1 b2 - a2 b1, a2 b0 - a0 b2, a0 b1 - a1 b0) from the game's two shuffled products
    const float m0 = av[0] * bv[1], n0 = av[1] * bv[0];
    const float m1 = av[1] * bv[2], n1 = av[2] * bv[1];
    const float m2 = av[2] * bv[0], n2 = av[0] * bv[2];
    const float m3 = av[3] * bv[3], n3 = av[3] * bv[3];
    const float cross[4] = {m1 - n1, m2 - n2, m0 - n0, m3 - n3};
    const float c0 = cross[0] * cross[0], c1 = cross[1] * cross[1], c2 = cross[2] * cross[2];
    float len2 = c0 + c1;
    len2 = len2 + c2;
    if (g(kTinyLen) > len2) {
        CallScratch(0x0001C140, {}, {out});
        return;
    }
    const float len = float(X87(std::sqrt(double(len2))));
    const float inv = float(X87(double(g(kOne)) / double(len)));
    float axis[4];
    for (int i = 0; i < 4; i++) axis[i] = cross[i] * inv;
    const float p0 = av[0] * bv[0], p1 = av[1] * bv[1], p2 = av[2] * bv[2];
    float dot = p0 + p1;
    dot = dot + p2;
    const double dd = X87(double(dot) * double(dot));
    const double ll = X87(double(len) * double(len));
    const float norm = float(X87(std::sqrt(X87(dd + ll))));
    const float k = g(kOne) / norm;
    Mat34_FromAxisSinCos(c, out, axis, k * len, k * dot);
}

// Quat_FromRotationVector: the quaternion of the rotation about v (16 bytes) by its length: the identity (0, 0, 0,
// 1) for a zero length; else the axis times the sine of half the length and the cosine, normalized by their x87
// length (the recompiled fsin and fcos). The out quaternion is written as the game writes it, so an out that is v
// reads the parts already written. ah as lahf leaves it after the zero test
void Quat_FromRotationVector(X86Context& c, uint32_t out, uint32_t v) {
    float vv[4];
    for (int i = 0; i < 4; i++) vv[i] = at<float>(v, i * 4);
    bool copied = false;
    const float len = SseLength(vv[0], vv[1], vv[2], 0x0082E680, 0x0082E660, 0x0082E670, &copied);
    // a zero or not-a-number squared length is copied through the frame, its last lane (w * w) left in eax; then lahf
    // after the ucomiss of the length with 0
    if (copied) c.eax = Bits(vv[3] * vv[3]);
    const uint32_t ah = len != len ? 0x47 : len < 0.0f ? 0x03 : len == 0.0f ? 0x42 : 0x02;
    c.eax = (c.eax & 0xFFFF00FFu) | (ah << 8);
    if (len == 0.0f) {
        at<float>(out, 8) = 0.0f;
        at<float>(out, 4) = 0.0f;
        at<float>(out, 0) = 0.0f;
        at<uint32_t>(out, 12) = title_global<uint32_t>(kOne);
        return;
    }
    const double half = X87(double(len) * double(g(kHalf)));
    const float inv = g(kOne) / len;
    const float s = float(std::sin(half));
    const float co = float(std::cos(half));
    const float q0 = s * (vv[0] * inv);
    at<float>(out, 0) = q0;
    const float q1 = s * (at<float>(v, 4) * inv);
    at<float>(out, 4) = q1;
    const float q2 = s * (at<float>(v, 8) * inv);
    double sum = X87(double(q2) * double(q2));
    sum = X87(sum + X87(double(q1) * double(q1)));
    sum = X87(sum + X87(double(co) * double(co)));
    sum = X87(sum + X87(double(q0) * double(q0)));
    const float norm = float(X87(std::sqrt(sum)));
    const float k = g(kOne) / norm;
    at<float>(out, 0) = k * q0;
    at<float>(out, 4) = k * q1;
    at<float>(out, 8) = k * q2;
    at<float>(out, 12) = k * co;
}

// Mat44_InverseRigid_2: the inverse of a rigid 4x4 matrix (rows of four floats): the rotation transposed (each row's
// fourth float the third row's matching one) and the translation the transposed rows times the old one, its signs
// flipped by the mask 0x0082e0b0; an out that is in goes through a frame copy. eax, ecx and edx the translation's
// last three words (ecx 0 after the copy)
void Mat44_InverseRigid_2(X86Context& c, uint32_t out, uint32_t in) {
    if (out == in) {
        GuestArray<uint32_t, 16> tmp({});
        Mat44_InverseRigid_2(c, tmp.addr(), in);
        for (uint32_t i = 0; i < 16; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(tmp.addr(), i * 4);
        c.ecx = 0;
        return;
    }
    uint32_t r[12];
    for (uint32_t i = 0; i < 12; i++) r[i] = at<uint32_t>(in, i * 4);
    const uint32_t t[12] = {r[0], r[4], r[8], r[8], r[1], r[5], r[9], r[9], r[2], r[6], r[10], r[10]};
    for (uint32_t i = 0; i < 12; i++) at<uint32_t>(out, i * 4) = t[i];
    float tr[3];
    for (uint32_t i = 0; i < 3; i++) tr[i] = at<float>(in, 0x30 + i * 4);
    uint32_t res[4];
    for (uint32_t i = 0; i < 4; i++) {
        const float x = at<float>(out, i * 4) * tr[0];
        const float y = at<float>(out, 0x10 + i * 4) * tr[1];
        const float z = at<float>(out, 0x20 + i * 4) * tr[2];
        float sum = x + y;
        sum = sum + z;
        res[i] = Bits(sum) ^ title_global<uint32_t>(0x0082E0B0 + i * 4);
    }
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, 0x30 + i * 4) = res[i];
    c.eax = res[1], c.ecx = res[2], c.edx = res[3];
}

// FastAcos: the arc cosine of x by the game's polynomials: below 0x0083eb24 in size the odd series in |x|, else the
// one in sqrt((1 - |x|) / 2) (x87); the series (negated for a negative x) kept in x's stack slot and taken from
// 0x0083ed0c in x87, which is the answer; xmm0 the series, xmm1 its negation or 0
double FastAcos(uint32_t slot) {
    const float x = at<float>(slot, 0);
    const float a = std::fabs(x);
    float r;
    if (g(kHalf) > a) {
        const float a2 = a * a;
        const float a3 = a2 * a;
        const float a5 = a3 * a2;
        const float a7 = a5 * a2;
        const float t1 = a3 * g(0x0083EE9C);
        const float t2 = a5 * g(0x0083EE98);
        r = a7 * g(0x0083EE94);
        r = r + t2;
        r = r + t1;
        r = r + a;
    } else {
        double d = X87(double(g(kOne)) - double(a));
        d = X87(d * double(g(kHalf)));
        const float s = float(X87(std::sqrt(std::fabs(d))));
        const float s2 = s * s;
        const float s3 = s2 * s;
        const float s5 = s3 * s2;
        const float s7 = s5 * s2;
        const float t3 = s * g(0x0083EBA8);
        const float t1 = s3 * g(0x0083EE90);
        const float t2 = s5 * g(0x0083ED2C);
        r = s7 * g(0x0083EE8C);
        r = r - t2;
        r = r - t1;
        r = r - t3;
        r = r + g(0x0083EE88);
    }
    SetLanes(t_ctx->xmm[0], r, 0.0f, 0.0f, 0.0f);
    SetLanes(t_ctx->xmm[1], 0.0f, 0.0f, 0.0f, 0.0f);
    if (0.0f > x) r = 0.0f - r, t_ctx->xmm[1].f[0] = r;
    at<float>(slot, 0) = r;
    return X87(double(g(0x0083ED0C)) - double(r));
}

// RayPlaneIntersectFrac: the ray's fraction for the plane through q with normal n (16 bytes each), as the game takes
// it: n.(p - q) over n.dir; the constant 0x007cc950 when |n.dir| is below 0x0083ed50
double RayPlaneIntersectFrac(uint32_t p, uint32_t n, uint32_t q, uint32_t dir) {
    float nv[4];
    for (int i = 0; i < 4; i++) nv[i] = at<float>(n, i * 4);
    const float d0 = nv[0] * at<float>(dir, 0), d1 = nv[1] * at<float>(dir, 4), d2 = nv[2] * at<float>(dir, 8);
    float denom = d0 + d1;
    denom = denom + d2;
    if (g(0x0083ED50) > std::fabs(denom)) return double(g(0x007CC950));
    float e[3];
    for (int i = 0; i < 3; i++) e[i] = nv[i] * (at<float>(p, i * 4) - at<float>(q, i * 4));
    float num = e[0] + e[1];
    num = num + e[2];
    return double(num / denom);
}

// AnglesNormalize180: out = a - b by component (edi a, esi b), each wrapped into [-180, 180]; the last raw
// difference kept in out's stack slot. ecx b's last word, edx a's last word
void AnglesNormalize180(X86Context& c, uint32_t a, uint32_t b, uint32_t slot) {
    const uint32_t out = at<uint32_t>(slot, 0);
    float raw = 0.0f;
    for (uint32_t i = 0; i < 3; i++) {
        const float v = AngleDiff180(at<float>(a, i * 4), at<float>(b, i * 4), raw);
        at<float>(slot, 0) = raw;
        at<float>(out, i * 4) = v;
    }
    c.ecx = at<uint32_t>(b, 8);
}

// Angles2Normalize180: the pitch and yaw (esi) made relative to the view's 0x00972c10 and wrapped into [-180, 180];
// ecx the yaw's raw difference
void Angles2Normalize180(X86Context& c, uint32_t angles) {
    float raw = 0.0f;
    for (uint32_t i = 0; i < 2; i++) {
        const float v = AngleDiff180(at<float>(angles, i * 4), title_global<float>(0x00972C10 + i * 4), raw);
        at<float>(angles, i * 4) = v;
    }
    c.ecx = Bits(raw);
}

// Q_fmod: a - b wrapped into [-180, 180] (the raw difference kept in a's stack slot); xmm0 the answer, xmm1 360 and
// xmm2 -180
void Q_fmod(X86Context& c, uint32_t slot) {
    float raw = 0.0f;
    const float v = AngleDiff180(at<float>(slot, 0), at<float>(slot, 4), raw);
    at<float>(slot, 0) = raw;
    SetLanes(c.xmm[0], v, 0.0f, 0.0f, 0.0f);
    SetLanes(c.xmm[1], g(k360), 0.0f, 0.0f, 0.0f);
    SetLanes(c.xmm[2], g(kMinus180), 0.0f, 0.0f, 0.0f);
}

// Vec2Distance and Vec3Distance: the distance between a (eax) and b (ecx), the differences stored as floats and their
// squares summed in x87 from the last, the square root through the C library, stored as a float
double VecDistance(uint32_t a, uint32_t b, uint32_t n) {
    float d[3];
    for (uint32_t i = 0; i < n; i++) d[i] = float(X87(double(at<float>(a, i * 4)) - double(at<float>(b, i * 4))));
    double sum = X87(double(d[n - 1]) * double(d[n - 1]));
    for (uint32_t i = n - 1; i-- > 0;) sum = X87(sum + X87(double(d[i]) * double(d[i])));
    return double(float(CrtSqrt(sum)));
}

// Plane_PitchAlongYaw: the pitch (Vec3_PitchDegrees, in xmm0) of the yaw's direction (FastSinCos of the yaw in
// radians, x87; the radians and the cosine kept in the yaw's stack slot) projected onto the plane of normal n (eax):
// the direction minus n times its dot with n over n's squared length
void Plane_PitchAlongYaw(X86Context& c, uint32_t n, uint32_t slot) {
    at<float>(slot, 0) = float(X87(double(at<float>(slot, 0)) * double(g(0x0083EDD8))));
    GuestArray<float, 4> dir({});
    CallScratch(0x000110F0, {{&X86Context::eax, dir.addr()}, {&X86Context::ecx, slot}}, {at<uint32_t>(slot, 0)});
    const float b = at<float>(dir.addr(), 0), a = at<float>(slot, 0);
    const float n0 = at<float>(n, 0), n1 = at<float>(n, 4), n2 = at<float>(n, 8);
    const float n11 = n1 * n1, n00 = n0 * n0, n22 = n2 * n2;
    float len2 = n00 + n11;
    len2 = len2 + n22;
    const float inv = g(kOne) / len2;
    const float zero = 0.0f;
    float d = n0 * a;
    const float e = b * n1;
    d = d + e;
    const float f = n2 * zero;
    d = d + f;
    d = d * inv;
    float k0 = n0 * inv;
    float k1 = inv * n1;
    float k2 = inv * n2;
    k0 = k0 * d, k1 = k1 * d, k2 = k2 * d;
    at<float>(dir.addr(), 0) = a - k0;
    at<float>(dir.addr(), 4) = b - k1;
    at<float>(dir.addr(), 8) = zero - k2;
    CallScratch(0x002A11F0, {{&X86Context::esi, dir.addr()}}, {});
}

// Quat_ToMat44: the 4x4 matrix of the quaternion q (x, y, z, w; scaled by 0x0083eba8 over its squared length) with
// the translation t (16 bytes; 0x0082e290 when there is none) as its last row; each rotation row's fourth float
// repeats its first, as the game's reused frame slots leave it. eax and edx the last row's last two words, ecx its
// address
void Quat_ToMat44(X86Context& c, uint32_t out, uint32_t t, uint32_t q) {
    const float x = at<float>(q, 0), y = at<float>(q, 4), z = at<float>(q, 8), w = at<float>(q, 12);
    const float ww = w * w, xx = x * x, yy = y * y, zz = z * z;
    float n = ww + xx;
    n = n + yy;
    n = n + zz;
    const float s = g(0x0083EBA8) / n;
    const float XX = xx * s, YY = yy * s, ZZ = zz * s;
    const float yx = y * x, ys = y * s, xs = x * s, sw = s * w;
    const float XY = yx * s, YW = ys * w, XZ = xs * z, XW = xs * w, WZ = sw * z, YZ = ys * z;
    const float zy = ZZ + YY, zx = ZZ + XX, yx2 = YY + XX;
    const float r00 = g(0x0083EB20) - zy;
    const float row0[4] = {r00, WZ + XY, XZ - YW, r00};
    const float a = XY - WZ;
    const float row1[4] = {a, g(0x0083EB20) - zx, YZ + XW, a};
    const float b = YW + XZ;
    const float row2[4] = {b, YZ - XW, g(0x0083EB20) - yx2, b};
    for (uint32_t i = 0; i < 4; i++) {
        at<float>(out, i * 4) = row0[i];
        at<float>(out, 0x10 + i * 4) = row1[i];
        at<float>(out, 0x20 + i * 4) = row2[i];
    }
    const uint32_t src = t ? t : 0x0082E290;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, 0x30 + i * 4) = at<uint32_t>(src, i * 4);
    c.eax = at<uint32_t>(src, 8), c.edx = at<uint32_t>(src, 12), c.ecx = out + 0x30;
}

// Mat44_ToQuatTranslation: the 4x4 matrix's translation (its last row) into t when there is one, and its rotation's
// quaternion into q: from the trace when it is not below 0x0083eafc, else from the largest diagonal term (x87 square
// roots); the trace sum and then the root kept in q's stack slot. Answers whether the quaternion's x87 length is
// within 0x0083ed50 of 1. ecx the first two diagonal terms' sum, edx 0 off the trace path
uint32_t Mat44_ToQuatTranslation(X86Context& c, uint32_t m, uint32_t t, uint32_t slot) {
    const uint32_t q = at<uint32_t>(slot, 0);
    if (t)
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(t, i * 4) = at<uint32_t>(m, 0x30 + i * 4);
    auto M = [&](uint32_t i) { return at<float>(m, i * 4); };
    const float t1 = M(5) + M(10);
    const float tr = t1 + M(0);
    at<float>(slot, 0) = tr;
    const double one = double(g(0x0083EB20)), half = double(g(0x0083EB24));
    // the root of v + 1 kept in the slot, half of it into q[slot_index], and 0.5 over the kept root
    auto root = [&](double v, uint32_t index) {
        const double r = X87(std::sqrt(X87(v + one)));
        at<float>(slot, 0) = float(r);
        at<float>(q, index * 4) = float(X87(r * half));
        return g(0x0083EB24) / at<float>(slot, 0);
    };
    float k = 0.0f, last = 0.0f;
    if (!(tr < g(0x0083EAFC) || tr != tr)) {
        k = root(double(tr), 3);
        at<float>(q, 0) = (M(6) - M(9)) * k;
        at<float>(q, 4) = (M(8) - M(2)) * k;
        last = (M(1) - M(4)) * k;
        at<float>(q, 8) = last;
    } else {
        uint32_t i = M(5) > M(0) ? 1 : 0;
        if (M(10) > M(i * 5)) i = 2;
        c.edx = 0;
        if (i == 2) {
            k = root(X87(double(M(10)) - X87(double(M(5)) + double(M(0)))), 2);
            at<float>(q, 0) = (M(8) + M(2)) * k;
            at<float>(q, 4) = (M(9) + M(6)) * k;
            last = (M(1) - M(4)) * k;
        } else if (i == 1) {
            k = root(X87(double(M(5)) - X87(double(M(0)) + double(M(10)))), 1);
            at<float>(q, 8) = (M(9) + M(6)) * k;
            at<float>(q, 0) = (M(4) + M(1)) * k;
            last = (M(8) - M(2)) * k;
        } else {
            k = root(X87(double(M(0)) - double(t1)), 0);
            at<float>(q, 4) = (M(4) + M(1)) * k;
            at<float>(q, 8) = (M(8) + M(2)) * k;
            last = (M(6) - M(9)) * k;
        }
        at<float>(q, 12) = last;
    }
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0, c.xmm[1].u[i] = 0;
    c.xmm[0].f[0] = k, c.xmm[1].f[0] = last;
    const double q0 = at<float>(q, 0), q1 = at<float>(q, 4), q2 = at<float>(q, 8), q3 = at<float>(q, 12);
    double sum = X87(X87(q0 * q0) + X87(q1 * q1));
    sum = X87(sum + X87(q2 * q2));
    sum = X87(sum + X87(q3 * q3));
    const double d = std::fabs(X87(one - X87(std::sqrt(sum))));
    c.ecx = Bits(t1);
    return double(g(0x0083ED50)) > d ? 1 : 0;
}

// MatrixToAngles and AxisToAngles: the angles of a rotation's axes (the forward axis at m, the left axis at
// m + left): pitch and yaw from the forward axis (vectoangles 0x002a0850), then the roll from the left axis turned
// back by the yaw and the pitch (FastSinCos of each in radians, x87, as the game passes them through its frame) and
// its pitch (vectopitch 0x002a0ea0, in xmm0), flipped through 180 when the turned axis points down. eax, ecx and edx
// as vectopitch leaves them
void MatrixToAngles(X86Context& c, uint32_t angles, uint32_t m, uint32_t left) {
    CallScratch(0x002A0850, {{&X86Context::eax, angles}, {&X86Context::ecx, m}, {&X86Context::esi, m},
                             {&X86Context::edi, angles}}, {});
    const float l0 = at<float>(m, left), l1 = at<float>(m, left + 4), l2 = at<float>(m, left + 8);
    const double c_rad = double(g(0x0083ED00)), c_180 = double(g(0x0083EB60));
    GuestArray<float, 4> sc({});  // the frame's two FastSinCos outputs: +0 the first lane, +4 the second
    const uint32_t first = sc.addr(), second = sc.addr() + 4;
    const float yaw = float(X87(X87(-double(at<float>(angles, 4)) * c_rad) / c_180));
    CallScratch(0x000110F0, {{&X86Context::eax, first}, {&X86Context::ecx, second}}, {Bits(yaw)});
    const float p1 = at<float>(second, 0), p0 = at<float>(first, 0);
    const float a1 = p1 * l0, a2 = p0 * l1, b1 = p1 * l1, b2 = p0 * l0;
    const float u = a1 - a2, v1 = b1 + b2;
    const float pitch = float(X87(X87(-double(at<float>(angles, 0)) * c_rad) / c_180));
    CallScratch(0x000110F0, {{&X86Context::eax, first}, {&X86Context::ecx, second}}, {Bits(pitch)});
    const float q0 = at<float>(first, 0), q1 = at<float>(second, 0);
    const float e1 = u * q1, e2 = q0 * l2, f1 = q1 * l2, f2 = u * q0;
    GuestArray<float, 4> vec({e1 + e2, v1, f1 - f2});
    CallScratch(0x002A0EA0, {{&X86Context::esi, vec.addr()}}, {});
    const float r = c.xmm[0].f[0];
    for (int i = 0; i < 4; i++) c.xmm[1].u[i] = 0;
    if (0.0f > v1) {
        c.xmm[1].f[0] = 0.0f > r ? g(0x0083EB60) : g(0x0083EBD0);
        c.xmm[1].f[0] = c.xmm[1].f[0] + r;
    } else {
        c.xmm[1].f[0] = 0.0f - r;
    }
    at<float>(angles, 8) = c.xmm[1].f[0];
}

// MatrixInverse4x4: the inverse of a general 4x4 matrix (rows of four floats) by cofactors (Intel's SSE sample):
// products of pairs from the last two columns of the lower rows give the first two output rows, products from the
// first two columns of the upper rows the last two; each is the transposed cofactor. The determinant is the first input
// column against the first output row, and every output word is scaled by 1.0 (0x0083eb20) over it. All of in is read
// before out is written, so out may be in. eax out + 0x48, ecx 0, xmm0 the last output word, xmm1 the scale
void MatrixInverse4x4(X86Context& c, uint32_t in, uint32_t out) {
    float m[16];
    for (uint32_t i = 0; i < 16; i++) m[i] = at<float>(in, i * 4);
    // pairs from rows 1 to 3, columns 2 and 3
    const float p0 = m[15] * m[10], p1 = m[11] * m[14], p2 = m[6] * m[15], p3 = m[7] * m[14];
    const float p4 = m[6] * m[11], p5 = m[7] * m[10], p6 = m[2] * m[15], p7 = m[3] * m[14];
    const float p8 = m[2] * m[11], p9 = m[3] * m[10], p10 = m[2] * m[7], p11 = m[3] * m[6];
    float r[16];
    r[0] = Cofactor(m[13] * p4, m[9] * p3, m[5] * p0, m[13] * p5, m[9] * p2, m[5] * p1);
    r[1] = Cofactor(m[13] * p9, m[9] * p6, m[1] * p1, m[13] * p8, m[9] * p7, m[1] * p0);
    r[2] = Cofactor(m[13] * p10, m[5] * p7, m[1] * p2, m[13] * p11, m[5] * p6, m[1] * p3);
    r[3] = Cofactor(m[9] * p11, m[5] * p8, m[1] * p5, m[9] * p10, m[5] * p9, m[1] * p4);
    r[4] = Cofactor(m[12] * p5, m[8] * p2, m[4] * p1, m[12] * p4, m[8] * p3, m[4] * p0);
    r[5] = Cofactor(m[12] * p8, m[0] * p0, m[8] * p7, m[12] * p9, m[0] * p1, m[8] * p6);
    r[6] = Cofactor(m[12] * p11, m[0] * p3, m[4] * p6, m[12] * p10, m[0] * p2, m[4] * p7);
    r[7] = Cofactor(m[0] * p4, m[8] * p10, m[4] * p9, m[0] * p5, m[8] * p11, m[4] * p8);
    // pairs from rows 0 to 3, columns 0 and 1
    const float q0 = m[8] * m[13], q1 = m[12] * m[9], q2 = m[4] * m[13], q3 = m[12] * m[5];
    const float q4 = m[4] * m[9], q5 = m[8] * m[5], q6 = m[0] * m[13], q7 = m[12] * m[1];
    const float q8 = m[0] * m[9], q9 = m[8] * m[1], q10 = m[0] * m[5], q11 = m[4] * m[1];
    r[8] = Cofactor(q3 * m[11], m[7] * q0, q4 * m[15], m[7] * q1, q2 * m[11], q5 * m[15]);
    r[9] = Cofactor(m[3] * q1, q6 * m[11], q9 * m[15], q7 * m[11], m[3] * q0, q8 * m[15]);
    r[10] = Cofactor(q7 * m[7], m[3] * q2, q10 * m[15], m[3] * q3, q6 * m[7], q11 * m[15]);
    r[11] = Cofactor(m[3] * q5, q8 * m[7], q11 * m[11], m[3] * q4, q9 * m[7], q10 * m[11]);
    r[12] = Cofactor(q5 * m[14], m[6] * q1, q2 * m[10], q4 * m[14], m[6] * q0, q3 * m[10]);
    r[13] = Cofactor(q8 * m[14], m[2] * q0, q7 * m[10], q9 * m[14], m[2] * q1, q6 * m[10]);
    r[14] = Cofactor(m[2] * q3, q6 * m[6], q11 * m[14], q7 * m[6], m[2] * q2, q10 * m[14]);
    r[15] = Cofactor(m[2] * q4, q9 * m[6], q10 * m[10], m[2] * q5, q8 * m[6], q11 * m[10]);
    for (uint32_t i = 0; i < 16; i++) at<float>(out, i * 4) = r[i];
    // the determinant, from the output as written (out may be in)
    const float d2 = at<float>(out, 8) * m[8];
    const float d3 = at<float>(out, 12) * m[12];
    const float d0 = m[0] * at<float>(out, 0);
    const float d1 = at<float>(out, 4) * m[4];
    float det = d2 + d3;
    det = det + d0;
    det = det + d1;
    const float scale = g(kOne) / det;
    float last = 0.0f;
    for (uint32_t i = 0; i < 16; i++) {
        float& v = at<float>(out, i * 4);
        last = (i & 3) == 3 ? scale * v : v * scale;  // the fourth word of each row as scale times it
        v = last;
    }
    c.eax = out + 0x48;
    c.ecx = 0;
    c.xmm[0].u[0] = Bits(last), c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    c.xmm[1].u[0] = Bits(scale), c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
}

namespace {

// eax after a compare of a with b (ucomiss, or fucomip at double width) and lahf: ah holds ZF, PF, bit 1 and CF
uint32_t LahfCompareD(uint32_t eax, double a, double b) {
    const bool nan = a != a || b != b;
    const uint32_t ah = ((nan || a == b) ? 0x40u : 0u) | (nan ? 4u : 0u) | 2u | ((nan || a < b) ? 1u : 0u);
    return (eax & 0xFFFF00FFu) | (ah << 8);
}

// vectoangles' SSE registers xmm0..xmm4: each write fills the low lane and clears the other three, as every write in
// the game's code does (movss from memory, movaps from a register already so, xorps, or a scalar op on one)
struct VecRegs {
    X86Context& c;
    float operator[](int i) const { return c.xmm[i].f[0]; }
    void set(int i, float v) { SetLanes(c.xmm[i], v, 0.0f, 0.0f, 0.0f); }
};

// the arc sine of t (0 <= t < 0.5, 0x0083eb24) by its odd series t + t^3 c3 + t^5 c5 + t^7 c7 (SSE); xmm0 the
// answer, xmm1 to xmm3 as the game leaves them
void AsinSmall(VecRegs& x, float t) {
    x.set(2, t * t);
    x.set(0, x[2] * t);              // t^3
    x.set(1, x[0]);
    x.set(0, x[0] * g(0x0083EE9C));
    x.set(1, x[1] * x[2]);           // t^5
    x.set(3, x[1]);
    x.set(1, x[1] * g(0x0083EE98));
    x.set(3, x[3] * x[2]);           // t^7
    x.set(3, x[3] * g(0x0083EE94));
    x.set(1, x[1] + x[3]);
    x.set(0, x[0] + x[1]);
    x.set(0, x[0] + t);
}

// the arc sine of t (t >= 0.5, or not a number) as pi/2 (0x0083ee88) less the series in s = sqrt(|(1 - t) / 2|)
// (x87 for s, through the C library's square root); xmm0 and xmm4 the answer, xmm1 to xmm3 as the game leaves them
void AsinLarge(VecRegs& x, float t) {
    double d = X87(double(g(kOne)) - double(t));
    d = X87(d * double(g(kHalf)));
    const float half_gap = std::fabs(float(d));
    const float s = float(CrtSqrt(double(half_gap)));
    x.set(2, s);
    x.set(3, s * s);
    x.set(0, x[3] * s);              // s^3
    x.set(2, s * g(kTwo));
    x.set(1, x[0]);
    x.set(0, x[0] * g(0x0083EE90));
    x.set(1, x[1] * x[3]);           // s^5
    x.set(4, x[1]);
    x.set(1, x[1] * g(0x0083ED2C));
    x.set(4, x[4] * x[3]);           // s^7
    x.set(4, x[4] * g(0x0083EE8C));
    x.set(4, x[4] - x[1]);
    x.set(4, x[4] - x[0]);
    x.set(4, x[4] - x[2]);
    x.set(4, x[4] + g(0x0083EE88));
    x.set(0, x[4]);
}

// the arc sine of the smaller of a and b (both >= 0) over len, the hypotenuse: t = (1 / len) times it, then the
// series by t's size. When a > b, the angle from b's axis: pi/2 less it. The answer in xmm0 and, when from_b_axis,
// also in xmm1
float AtanFromAsin(VecRegs& x, float a, float b, float len) {
    const float inv = float(X87(double(g(kOne)) / double(len)));
    x.set(0, a);
    x.set(1, b);
    x.set(4, inv);
    const bool from_b_axis = a > b;
    x.set(4, x[4] * (from_b_axis ? b : a));
    const float t = x[4];
    x.set(0, g(kHalf));
    if (g(kHalf) > t) AsinSmall(x, t);
    else AsinLarge(x, t);
    if (from_b_axis) {
        x.set(1, g(kHalfPi));
        x.set(1, x[1] - x[0]);
        x.set(0, x[1]);
    }
    return x[0];
}

}  // namespace

// vectoangles: the pitch, yaw and roll (0) in degrees of the vector v (esi) into angles (edi; it may be v). A
// vector along z (x and y both 0) gets yaw 0 and pitch 270 (up, z > 0) or 90. Otherwise each angle is an arc
// tangent built from the game's arc sine series: the yaw of (x, y), then the pitch of z against the length of (x, y),
// each skipped (0) when the two sizes add to 0 (0x0083ed20), turned into its quadrant, scaled to degrees (180 and
// -180 over pi) and brought to [0, 360). Square roots go through the C library (__CIsqrt), x87 sums at the game's
// precision. eax as the last lahf leaves it (after ecx = y and the square roots' eax, ecx and edx; edx = z), xmm0
// the yaw, xmm1 0, xmm2 to xmm4 as the series leave them
void VecToAngles(X86Context& c, uint32_t v, uint32_t angles) {
    VecRegs x{c};
    const float vx = at<float>(v, 0), vy = at<float>(v, 4), vz = at<float>(v, 8);
    x.set(0, vy);
    x.set(1, 0.0f);
    c.eax = LahfCompareD(c.eax, vy, 0.0);
    float yaw = 0.0f, pitch;
    bool straight = false;
    if (vy == 0.0f) {
        x.set(0, vx);
        c.eax = LahfCompareD(c.eax, vx, 0.0);
        straight = vx == 0.0f;
    }
    if (straight) {
        x.set(0, vz);
        x.set(0, vz > 0.0f ? g(k270) : g(k90));
        pitch = x[0];
    } else {
        // the yaw: atan2(y, x)
        c.eax = Bits(vx);
        c.ecx = Bits(vy);
        const float ax = float(std::fabs(double(vx)));
        const float ay = float(std::fabs(double(vy)));
        const double sum = X87(double(ay) + double(ax));
        c.eax = LahfCompareD(c.eax, double(g(kZero)), sum);
        if (double(g(kZero)) == sum) {
            x.set(0, x[1]);
        } else {
            const double yy = X87(double(vy) * double(vy));
            const double xx = X87(double(vx) * double(vx));
            const float len = float(CrtSqrt(X87(yy + xx)));
            x.set(1, AtanFromAsin(x, ay, ax, len));
            x.set(0, 0.0f);
            if (0.0f > vx) {
                x.set(2, g(kPi) - x[1]);
                x.set(1, x[2]);
            }
            if (0.0f > vy) {
                x.set(0, x[0] - x[1]);
                x.set(1, x[0]);
            }
            x.set(0, x[1]);
            x.set(1, 0.0f);
        }
        x.set(0, x[0] * g(k180));
        x.set(0, x[0] / g(kPi));
        yaw = x[0];
        if (x[1] > x[0]) {
            x.set(0, x[0] + g(k360));
            yaw = x[0];
        }
        // the pitch: atan2(z, the length in the plane)
        x.set(0, vy);
        x.set(1, vx);
        x.set(2, x[0]);
        x.set(2, x[2] * x[0]);
        x.set(0, x[1]);
        x.set(0, x[0] * x[1]);
        x.set(2, x[2] + x[0]);
        const float flat = float(CrtSqrt(double(x[2])));
        c.edx = Bits(vz);
        const float ah = float(std::fabs(double(flat)));
        const float az = float(std::fabs(double(vz)));
        const double sum2 = X87(double(az) + double(ah));
        c.eax = LahfCompareD(c.eax, double(g(kZero)), sum2);
        if (double(g(kZero)) == sum2) {
            x.set(0, 0.0f);
        } else {
            const double zz = X87(double(vz) * double(vz));
            const double ff = X87(double(flat) * double(flat));
            const float len = float(CrtSqrt(X87(zz + ff)));
            AtanFromAsin(x, az, ah, len);
            x.set(1, 0.0f);
            if (0.0f > flat) {
                x.set(2, g(kPi) - x[0]);
                x.set(0, x[2]);
            }
            if (0.0f > vz) {
                x.set(1, x[1] - x[0]);
                x.set(0, x[1]);
            }
        }
        x.set(0, x[0] * g(kMinus180));
        x.set(0, x[0] / g(kPi));
        x.set(1, 0.0f);
        if (x[1] > x[0]) x.set(0, x[0] + g(k360));
        pitch = x[0];
    }
    at<float>(angles, 0) = pitch;
    x.set(0, yaw);
    at<float>(angles, 4) = yaw;
    at<float>(angles, 8) = x[1];
}

// vectoangles_2: vectoangles (above) without the wrap to [0, 360): the pitch, yaw and roll (0) in degrees of the
// vector v (esi) into angles (edi; it may be v), each in (-180, 180]. A vector along z (x and y both 0) gets yaw 0 and
// pitch -90 (up, z > 0, 0x0083efc8) or 90. The same arc tangents as vectoangles, but the game keeps the vector's y
// in xmm1 and the zero in xmm0 at the start, the yaw on the stack instead of xmm0, and leaves xmm0 0, xmm1 the pitch
// and xmm2 the yaw at the end. eax as the last lahf leaves it (after ecx = y and the square roots' eax, ecx and edx;
// edx = z), xmm3 and xmm4 as the series leave them
void VecToAngles2(X86Context& c, uint32_t v, uint32_t angles) {
    VecRegs x{c};
    const float vx = at<float>(v, 0), vy = at<float>(v, 4), vz = at<float>(v, 8);
    x.set(1, vy);
    x.set(0, 0.0f);
    c.eax = LahfCompareD(c.eax, vy, 0.0);
    bool straight = false;
    if (vy == 0.0f) {
        x.set(1, vx);
        c.eax = LahfCompareD(c.eax, vx, 0.0);
        straight = vx == 0.0f;
    }
    if (straight) {
        x.set(1, vz);
        x.set(2, x[0]);
        x.set(1, vz > 0.0f ? g(kMinus90) : g(k90));
        at<float>(angles, 0) = x[1];
        at<float>(angles, 4) = x[2];
        at<float>(angles, 8) = x[0];
        return;
    }
    // the yaw: atan2(y, x); xmm0 is still 0 when the two sizes add to 0
    c.eax = Bits(vx);
    c.ecx = Bits(vy);
    const float ax = float(std::fabs(double(vx)));
    const float ay = float(std::fabs(double(vy)));
    const double sum = X87(double(ay) + double(ax));
    c.eax = LahfCompareD(c.eax, double(g(kZero)), sum);
    if (double(g(kZero)) != sum) {
        const double yy = X87(double(vy) * double(vy));
        const double xx = X87(double(vx) * double(vx));
        const float len = float(CrtSqrt(X87(yy + xx)));
        x.set(1, AtanFromAsin(x, ay, ax, len));
        x.set(0, 0.0f);
        if (0.0f > vx) {
            x.set(2, g(kPi) - x[1]);
            x.set(1, x[2]);
        }
        if (0.0f > vy) {
            x.set(0, x[0] - x[1]);
            x.set(1, x[0]);
        }
        x.set(0, x[1]);
    }
    x.set(0, x[0] * g(k180));
    x.set(0, x[0] / g(kPi));
    const float yaw = x[0];
    // the pitch: atan2(z, the length in the plane)
    x.set(1, vx);
    x.set(0, vy);
    x.set(2, x[0]);
    x.set(2, x[2] * x[0]);
    x.set(0, x[1]);
    x.set(0, x[0] * x[1]);
    x.set(2, x[2] + x[0]);
    const float flat = float(CrtSqrt(double(x[2])));
    c.edx = Bits(vz);
    const float ah = float(std::fabs(double(flat)));
    const float az = float(std::fabs(double(vz)));
    const double sum2 = X87(double(az) + double(ah));
    c.eax = LahfCompareD(c.eax, double(g(kZero)), sum2);
    if (double(g(kZero)) == sum2) {
        x.set(0, 0.0f);
    } else {
        const double zz = X87(double(vz) * double(vz));
        const double ff = X87(double(flat) * double(flat));
        const float len = float(CrtSqrt(X87(zz + ff)));
        AtanFromAsin(x, az, ah, len);
        x.set(1, 0.0f);
        if (0.0f > flat) {
            x.set(2, g(kPi) - x[0]);
            x.set(0, x[2]);
        }
        if (0.0f > vz) {
            x.set(1, x[1] - x[0]);
            x.set(0, x[1]);
        }
    }
    x.set(0, x[0] * g(kMinus180));
    x.set(0, x[0] / g(kPi));
    x.set(2, yaw);
    x.set(1, x[0]);
    x.set(0, 0.0f);
    at<float>(angles, 0) = x[1];
    at<float>(angles, 4) = x[2];
    at<float>(angles, 8) = x[0];
}


// Noise_Init: the noise tables, made once (0x95f560): the permutation (0x93e758) 0..255 and the gradients (0x93eff0)
// each a C library rand() % 512 - 256 times 0x83ebe4; the permutation shuffled from the top (each entry swapped with
// rand() % 256), then both tables' first 258 entries copied after their 256 (0x93eb58, 0x93f3f0). eax 0x408, ecx and
// edx the last words copied, xmm0's low lane the last gradient made (cvtsi2ss leaves the rest)
void Noise_Init() {
    X86Context& c = *t_ctx;
    c.eax = title_global<uint32_t>(0x0095F560);
    if (c.eax) return;
    title_global<uint32_t>(0x0095F560) = 1;
    constexpr uint32_t perm = 0x0093E758, grad = 0x0093EFF0;
    for (uint32_t i = 0; i < 0x100; i++) {
        title_global<uint32_t>(perm + i * 4) = i;
        const int32_t r = int32_t(CallScratch(0x001EFCC0, {}, {})) % 512 - 0x100;
        const float v = float(r) * g(0x0083EBE4);
        c.xmm[0].f[0] = v;
        title_global<float>(grad + i * 4) = v;
    }
    for (uint32_t i = 0xFF; i != 0; i--) {
        const uint32_t old = title_global<uint32_t>(perm + i * 4);
        const int32_t r = int32_t(CallScratch(0x001EFCC0, {}, {})) % 256;
        title_global<uint32_t>(perm + i * 4) = title_global<uint32_t>(perm + uint32_t(r) * 4);
        title_global<uint32_t>(perm + uint32_t(r) * 4) = old;
    }
    for (uint32_t k = 0; k < 0x102; k++) {
        title_global<uint32_t>(perm + 0x400 + k * 4) = title_global<uint32_t>(perm + k * 4);
        title_global<uint32_t>(grad + 0x400 + k * 4) = title_global<uint32_t>(grad + k * 4);
    }
    c.eax = 0x408;
    c.ecx = title_global<uint32_t>(grad + 0x404);
    c.edx = title_global<uint32_t>(perm + 0x404);
}


namespace {

// xmm r set to a float with its other lanes cleared
void Ss(int r, float v) {
    X86Xmm& x = t_ctx->xmm[r];
    x.f[0] = v;
    x.u[1] = x.u[2] = x.u[3] = 0;
}

// the angle of (x, y) in radians in xmm0 (vectoyaw's and vectopitch's shared body, x and y on its frame): with
// |x| + |y| (x87) equal to 0x83ed20 nothing (false, xmm0 left, ah 0x42 in eax); else the smaller of |x|, |y| over
// the length (x87 through __CIsqrt and 1 / length) taken through the game's arc sine polynomials (small below 0.5,
// else through the square root of (1 - t) / 2), from pi/2 (0x83ed0c) when |y| is the larger, then into the quadrant:
// from pi (0x83ed00) for x below 0, negated for y below 0. xmm1 to xmm4, eax, ecx and edx as the game leaves them
bool VecAtan2(float x, float y) {
    X86Context& ctx = *t_ctx;
    const float ax = float(std::fabs(double(x)));
    const float ay = float(std::fabs(double(y)));
    const double sum = X87(double(ay) + double(ax));
    x87_push(ctx, sum);
    x87_push(ctx, double(g(0x0083ED20)));
    const bool zero = g(0x0083ED20) == sum;
    x87_pop(ctx);
    x87_pop(ctx);
    if (zero) {
        ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
        return false;
    }
    const double yy = X87(double(y) * double(y));
    const double xx = X87(double(x) * double(x));
    const float len = float(CrtSqrt(X87(yy + xx)));
    const float inv = float(X87(double(g(0x0083EB20)) / double(len)));
    const bool flip = ay > ax;
    Ss(0, ay);
    Ss(1, ax);
    const float t = inv * (flip ? ax : ay);
    Ss(4, t);
    float angle;
    if (g(0x0083EB24) > t) {
        const float t2 = t * t;
        const float t3 = t2 * t;
        float a = t3 * g(0x0083EE9C);
        const float t5 = t3 * t2;
        float b = t5 * g(0x0083EE98);
        const float t7 = t5 * t2;
        const float c = t7 * g(0x0083EE94);
        b = b + c;
        a = a + b;
        a = a + t;
        Ss(1, b);
        Ss(2, t2);
        Ss(3, c);
        if (flip) {
            Ss(4, a);
            angle = g(0x0083ED0C) - a;
        } else {
            angle = a;
        }
    } else {
        double d = X87(double(g(0x0083EB20)) - double(t));
        d = X87(d * double(g(0x0083EB24)));
        float f = float(d);
        f = float(std::fabs(double(f)));
        const float sq = float(CrtSqrt(double(f)));
        const float s2 = sq * sq;
        const float s3 = s2 * sq;
        const float k = sq * g(0x0083EBA8);
        const float a = s3 * g(0x0083EE90);
        const float s5 = s3 * s2;
        const float b = s5 * g(0x0083ED2C);
        const float s7 = s5 * s2;
        float r = s7 * g(0x0083EE8C);
        r = r - b;
        r = r - a;
        r = r - k;
        r = r + g(0x0083EE88);
        Ss(1, b);
        Ss(2, k);
        Ss(3, s2);
        Ss(4, r);
        angle = flip ? g(0x0083ED0C) - r : r;
    }
    Ss(0, angle);
    Ss(1, 0.0f);
    if (0.0f > x) {
        angle = g(0x0083ED00) - angle;
        Ss(2, angle);
    }
    if (0.0f > y) {
        angle = 0.0f - angle;
        Ss(1, angle);
    }
    Ss(0, angle);
    return true;
}

}  // namespace

// vectoyaw: a vector's yaw in degrees in [0, 360) (xmm0): 0 for no x and y, or when |x| + |y| is 0x83ed20; else its
// angle (VecAtan2) times 180 (0x83eb60) over pi, 360 (0x83ebcc) added below 0. xmm1 0
void vectoyaw(uint32_t v) {
    X86Context& ctx = *t_ctx;
    const float y = at<float>(v, 4), x = at<float>(v, 0);
    for (int i = 0; i < 4; i++) ctx.xmm[1].u[i] = 0;
    if (y == 0.0f && x == 0.0f) {
        ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
        ctx.xmm[0] = ctx.xmm[1];
        return;
    }
    ctx.eax = at<uint32_t>(v, 0), ctx.ecx = at<uint32_t>(v, 4);
    if (!VecAtan2(x, y)) Ss(0, 0.0f);
    float a = ctx.xmm[0].f[0] * g(0x0083EB60);
    a = a / g(0x0083ED00);
    Ss(1, 0.0f);
    if (0.0f > a) a = a + g(0x0083EBCC);
    Ss(0, a);
}

// vectoyaw_2: the same without the wrap: (-180, 180]. 0 for no x and y (xmm1 left the coordinate last tested), or
// when |x| + |y| is 0x83ed20
void vectoyaw_2(uint32_t v) {
    X86Context& ctx = *t_ctx;
    const float y = at<float>(v, 4), x = at<float>(v, 0);
    Ss(0, 0.0f);
    Ss(1, y);
    if (y == 0.0f) {
        Ss(1, x);
        if (x == 0.0f) {
            ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
            return;
        }
    }
    ctx.eax = at<uint32_t>(v, 0), ctx.ecx = at<uint32_t>(v, 4);
    if (VecAtan2(x, y)) {
        float a = ctx.xmm[0].f[0] * g(0x0083EB60);
        a = a / g(0x0083ED00);
        Ss(0, a);
    } else {
        float a = 0.0f * g(0x0083EB60);
        a = a / g(0x0083ED00);
        Ss(0, a);
    }
}

// vectopitch: a vector's pitch in degrees (xmm0): straight up or down (0x83efc8 for z above 0, else 0x83eb64) with
// no x and y; else the angle of (forward, z), forward the length of x and y (__CIsqrt), times 0x83ebd0 over pi
void vectopitch(uint32_t v) {
    X86Context& ctx = *t_ctx;
    Ss(0, 0.0f);
    Ss(1, at<float>(v, 4));
    if (at<float>(v, 4) == 0.0f) {
        Ss(1, at<float>(v, 0));
        if (at<float>(v, 0) == 0.0f) {
            ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
            Ss(1, at<float>(v, 8));
            Ss(0, at<float>(v, 8) > 0.0f ? g(0x0083EFC8) : g(0x0083EB64));
            return;
        }
    }
    const float y = at<float>(v, 4), x = at<float>(v, 0);
    float sq = y * y;
    const float xx = x * x;
    sq = sq + xx;
    Ss(0, xx);
    Ss(1, x);
    Ss(2, sq);
    const float forward = float(CrtSqrt(double(sq)));
    ctx.eax = at<uint32_t>(v, 8);
    float a = 0.0f;
    if (VecAtan2(forward, at<float>(v, 8))) a = ctx.xmm[0].f[0];
    a = a * g(0x0083EBD0);
    a = a / g(0x0083ED00);
    Ss(0, a);
}

}  // namespace decomp

using decomp::Arg;

// Sphere_Merge: the centre in ecx, the radius's address in edx, the other centre in eax, its radius on the stack
DECOMP_FUNC(0002A230) {
    decomp::Sphere_Merge(ctx, ctx.ecx, ctx.edx, ctx.eax, decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// Mat34_FromAxisSinCos: out, the axis, the sine and the cosine on the stack
DECOMP_FUNC(000B8ED0) {
    float axis[4];
    for (uint32_t i = 0; i < 4; i++) axis[i] = decomp::at<float>(Arg(ctx, 1), i * 4);
    decomp::Mat34_FromAxisSinCos(ctx, Arg(ctx, 0), axis, decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Mat34_FromRotationVector: out, the vector and the scale on the stack
DECOMP_FUNC(000B9080) {
    decomp::Mat34_FromRotationVector(ctx, Arg(ctx, 0), Arg(ctx, 1), decomp::ArgF(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// Mat34_RotationBetweenVectors: out, a and b on the stack
DECOMP_FUNC(000B9180) {
    decomp::Mat34_RotationBetweenVectors(ctx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// Quat_FromRotationVector: the quaternion in ecx, the vector in edx
DECOMP_FUNC(002C90C0) {
    decomp::Quat_FromRotationVector(ctx, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// Mat44_InverseRigid_2: out and in on the stack
DECOMP_FUNC(00029E30) {
    decomp::Mat44_InverseRigid_2(ctx, Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// FastAcos: x on the stack; the answer in st0
DECOMP_FUNC(000A7570) {
    const double r = decomp::FastAcos(ctx.esp + 4);
    x87_push(ctx, r);
    decomp::ReturnCdecl(ctx);
}

// RayPlaneIntersectFrac: p, n, q and dir on the stack; the answer in st0
DECOMP_FUNC(000AFF30) {
    const double r = decomp::RayPlaneIntersectFrac(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    x87_push(ctx, r);
    decomp::ReturnCdecl(ctx);
}

// AnglesNormalize180: a in edi, b in esi, out on the stack
DECOMP_FUNC(0029A060) {
    decomp::AnglesNormalize180(ctx, ctx.edi, ctx.esi, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// Angles2Normalize180: the angles in esi
DECOMP_FUNC(002789F0) {
    decomp::Angles2Normalize180(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// Q_fmod: a and b on the stack; the answer in xmm0
DECOMP_FUNC(002974A0) {
    decomp::Q_fmod(ctx, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// Vec2Distance: a in eax, b in ecx; the answer in st0
DECOMP_FUNC(00297800) {
    const double r = decomp::VecDistance(ctx.eax, ctx.ecx, 2);
    x87_push(ctx, r);
    decomp::ReturnCdecl(ctx);
}

// Vec3Distance: a in eax, b in ecx; the answer in st0
DECOMP_FUNC(00297840) {
    const double r = decomp::VecDistance(ctx.eax, ctx.ecx, 3);
    x87_push(ctx, r);
    decomp::ReturnCdecl(ctx);
}

// Plane_PitchAlongYaw: the normal in eax, the yaw on the stack; the answer in xmm0
DECOMP_FUNC(002A4440) {
    decomp::Plane_PitchAlongYaw(ctx, ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// Quat_ToMat44: out in ecx, the translation in edx (or 0), the quaternion on the stack (removed by the function)
DECOMP_FUNC(002BDC80) {
    decomp::Quat_ToMat44(ctx, ctx.ecx, ctx.edx, Arg(ctx, 0));
    ctx.esp += 8;
}

// Mat44_ToQuatTranslation: the matrix in eax, the translation out in edx (or 0), the quaternion on the stack (removed
// by the function); the answer in eax
DECOMP_FUNC(002AE350) {
    ctx.eax = decomp::Mat44_ToQuatTranslation(ctx, ctx.eax, ctx.edx, ctx.esp + 4);
    ctx.esp += 8;
}

// MatrixToAngles: the angles in eax, the 4x4 matrix in ecx (its rows 16 bytes apart)
DECOMP_FUNC(002A26A0) {
    decomp::MatrixToAngles(ctx, ctx.eax, ctx.ecx, 0x10);
    decomp::ReturnCdecl(ctx);
}

// AxisToAngles: the angles in eax, the axes in ecx (three vectors of three floats)
DECOMP_FUNC(002A27F0) {
    decomp::MatrixToAngles(ctx, ctx.eax, ctx.ecx, 0x0C);
    decomp::ReturnCdecl(ctx);
}

// MatrixInverse4x4: in in eax, out in ecx
DECOMP_FUNC(00294610) {
    decomp::MatrixInverse4x4(ctx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// vectoangles: the vector in esi, the angles out in edi
DECOMP_FUNC(002A0850) {
    decomp::VecToAngles(ctx, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// vectoangles_2: the vector in esi, the angles out in edi
DECOMP_FUNC(002A0210) {
    decomp::VecToAngles2(ctx, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002A7DA0) {
    decomp::Noise_Init();
    decomp::ReturnCdecl(ctx);
}

// the vector in ecx; the yaw in xmm0
DECOMP_FUNC(002A1830) {
    decomp::vectoyaw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002A1540) {
    decomp::vectoyaw_2(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
// the vector in esi; the pitch in xmm0
DECOMP_FUNC(002A0EA0) {
    decomp::vectopitch(ctx.esi);
    decomp::ReturnCdecl(ctx);
}
