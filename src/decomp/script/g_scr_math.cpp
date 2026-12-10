// script / g_scr_math: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <cmath>

// ---- from g_scr_math.cpp ----
// The script math builtins: the small math functions the compiled level scripts call through the script interface
// (cdecl, floats in and the answer on the x87 stack, as the game's x87 code leaves it), the script's random numbers
// and its int / float conversions.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kSinCos = 0x000110F0;       // SinCos(eax sin, ecx cos, radians)
constexpr uint32_t kVectoAngles = 0x002A0850;  // vectoangles(esi vector, edi angles)
constexpr uint32_t kCrtSqrt = 0x0033ACF4;      // the C library's __CIsqrt: its argument and result on the x87 stack
constexpr uint32_t kCrtAcos = 0x001F0FF4;      // __CIacos, the same way
constexpr uint32_t kCrtAsin = 0x001F1D6C;      // __CIasin
constexpr uint32_t kSeed = 0x008D5A70;         // the script's random seed
constexpr uint32_t kUndefinedFloat = 0x00922EAC;  // the script's undefined float and int
constexpr uint32_t kUndefinedInt = 0x00922EC0;

// the x87 status word's C2 flag, which fsin, fcos and fptan clear
void ClearC2() { t_ctx->fsw &= uint16_t(~0x400u); }

// SinCos of radians into two floats of game memory
void SinCos(float radians, uint32_t sine, uint32_t cosine) {
    CallRegs(kSinCos, {{&X86Context::eax, sine}, {&X86Context::ecx, cosine}}, {Bits(radians)});
}

// a square root through the game's C library, as the game's own code takes it
double CrtSqrt(double x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, x);
    Call(kCrtSqrt, {});
    const double result = X87_ST(0);
    x87_pop(ctx);
    return result;
}

// (x * x + y * y) + z * z on the x87
double LengthSquared(uint32_t v) {
    const double x = at<float>(v, 0), y = at<float>(v, 4), z = at<float>(v, 8);
    const double xx = X87(x * x);
    const double yy = X87(y * y);
    const double sum = X87(xx + yy);
    const double zz = X87(z * z);
    return X87(sum + zz);
}

// |b - a|^2 with the differences rounded to floats: (dz dz + dy dy) + dx dx on the x87
double DistanceSquared(uint32_t a, uint32_t b) {
    const float dx = float(X87(double(at<float>(b, 0)) - double(at<float>(a, 0))));
    const float dy = float(X87(double(at<float>(b, 4)) - double(at<float>(a, 4))));
    const float dz = float(X87(double(at<float>(b, 8)) - double(at<float>(a, 8))));
    const double zz = X87(double(dz) * double(dz));
    const double yy = X87(double(dy) * double(dy));
    const double sum = X87(zz + yy);
    const double xx = X87(double(dx) * double(dx));
    return X87(sum + xx);
}

// the script's random step: the seed moves on (seed * 214013 + 2531011) and its bits 17 to 31 are the result (0 to
// 32767)
uint32_t NextRandom() {
    const uint32_t seed = title_global<uint32_t>(kSeed) * 0x343FDu + 0x269EC3u;
    title_global<uint32_t>(kSeed) = seed;
    return seed >> 17;
}

// from + (to - from) * r / 32768 on the x87, rounded to a float (the game's fild of r cannot be negative, so its
// 2^32 correction never applies)
float RandomBetween(float from, float to, uint32_t r) {
    double v = X87(double(to) - double(from));
    v = X87(v * double(float(int32_t(r))));
    v = X87(v / double(g(0x0083EBC8)));
    return float(X87(v + double(from)));
}

// the series both halves of Scr_Atan2 use: s + c3 s^3 + c5 s^5 + c7 s^7 (s below 0.5), in the game's order
float AtanSmall(float s) {
    const float s2 = s * s;
    const float s3 = s2 * s;
    const float s5 = s3 * s2;
    const float s7 = s5 * s2;
    const float c7 = s7 * g(0x0083EE94);
    const float c5 = s5 * g(0x0083EE98);
    const float c3 = s3 * g(0x0083EE9C);
    float v = c7 + c5;
    v = v + c3;
    return v + s;
}

// the other form, for s from 0.5: t = sqrt(|(1 - s) / 2|) on the x87, then
// c0 - 2 t + c3 t^3 ... as the game sums it, in the game's order
float AtanLarge(float s) {
    double h = X87(double(g(0x0083EB20)) - double(s));
    h = X87(h * double(g(0x0083EB24)));
    const float t = float(X87(std::sqrt(std::fabs(h))));
    const float t2 = t * t;
    const float t3 = t2 * t;
    const float twice = t * g(0x0083EBA8);
    const float t5 = t3 * t2;
    const float t7 = t5 * t2;
    const float c7 = t7 * g(0x0083EE8C);
    const float c5 = t5 * g(0x0083ED2C);
    const float c3 = t3 * g(0x0083EE90);
    float v = c7 - c5;
    v = v - c3;
    v = v - twice;
    return v + g(0x0083EE88);
}
}  // namespace

// cos, sin and tan of x (radians) on the x87
double Scr_Cos(float x) {
    ClearC2();
    return std::cos(double(x));
}
double Scr_Sin(float x) {
    ClearC2();
    return std::sin(double(x));
}
double Scr_Tan(float x) {
    ClearC2();
    return std::tan(double(x));
}

// |x|
double Scr_Abs(float x) { return std::fabs(double(x)); }

// the square root of x
double Scr_Sqrt(float x) { return X87(std::sqrt(double(x))); }

// atan(x) (fpatan of x / 1)
double Scr_Atan(float x) { return std::atan2(double(x), 1.0); }

// the natural logarithm of x (fyl2x with ln 2)
double Scr_Log(float x) { return 0.693147180559945309417 * std::log2(double(x)); }

// a . b, summed z, y, x
double Scr_VectorDot(uint32_t a, uint32_t b) {
    const double zz = X87(double(at<float>(a, 8)) * double(at<float>(b, 8)));
    const double yy = X87(double(at<float>(a, 4)) * double(at<float>(b, 4)));
    const double sum = X87(zz + yy);
    const double xx = X87(double(at<float>(a, 0)) * double(at<float>(b, 0)));
    return X87(sum + xx);
}

// |v|^2 and |v|
double Scr_LengthSquared(uint32_t v) { return LengthSquared(v); }
double Scr_Length(uint32_t v) { return X87(std::sqrt(LengthSquared(v))); }

// |b - a|, rounded to a float (the game keeps it in b's argument slot, slot). The square root runs with a in ecx and
// b in eax, and its eax is the game's
float Scr_Distance(uint32_t a, uint32_t b, uint32_t slot, uint32_t& eax) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, DistanceSquared(a, b));
    eax = CallRegs(kCrtSqrt, {{&X86Context::eax, b}, {&X86Context::ecx, a}}, {});
    const float d = float(X87_ST(0));
    x87_pop(ctx);
    title_global<float>(slot) = d;
    return d;
}

// |b - a|^2
double Scr_DistanceSquared(uint32_t a, uint32_t b) { return DistanceSquared(a, b); }

// whether c is farther from a than b is: |a - c|^2 > |a - b|^2 (SSE; false when either is not a number)
bool Scr_Closer(uint32_t a, uint32_t b, uint32_t c) {
    const auto dist2 = [a](uint32_t p) {
        const float dx = at<float>(a, 0) - at<float>(p, 0);
        const float dy = at<float>(a, 4) - at<float>(p, 4);
        const float dz = at<float>(a, 8) - at<float>(p, 8);
        const float xx = dx * dx;
        const float yy = dy * dy;
        float sum = dz * dz;
        sum = sum + yy;
        return sum + xx;
    };
    const float to_b = dist2(b);
    const float to_c = dist2(c);
    return to_c > to_b;
}

// out = v / |v|: v copied to out first, its length on the x87 rounded to a float (kept in v's argument slot, slot),
// then each part times 1 / length in SSE
void Scr_VectorNormalize(uint32_t out, uint32_t v, uint32_t slot) {
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(out, i) = at<uint32_t>(v, i);
    const float length = float(X87(std::sqrt(LengthSquared(out))));
    title_global<float>(slot) = length;
    const float inverse = g(0x0083EB20) / length;
    for (uint32_t i = 0; i < 12; i += 4) at<float>(out, i) = at<float>(out, i) * inverse;
}

// the angles of the direction v
uint32_t Scr_VectorToAngles(uint32_t angles, uint32_t v) {
    return CallRegs(kVectoAngles, {{&X86Context::edi, angles}, {&X86Context::esi, v}}, {});
}

// sin and cos of degrees (degrees * pi * 1/180 in SSE, then SinCos); returns the radians the game leaves in ecx
float Scr_SinCosDegrees(float degrees, uint32_t sine, uint32_t cosine) {
    float radians = degrees * g(0x0083ED00);
    radians = radians * g(0x0083ECFC);
    SinCos(radians, sine, cosine);
    return radians;
}

// a random int from 0 to n - 1: (r * n) >> 15
int32_t Scr_RandomInt(int32_t n) {
    const uint32_t r = NextRandom();
    return int32_t(r * uint32_t(n)) >> 15;
}

// a random int from the smaller of a and b up to the larger (not reaching it)
int32_t Scr_RandomIntRange(int32_t a, int32_t b) {
    const uint32_t r = NextRandom();
    if (b > a) return Wrap(uint32_t(int32_t(r * (uint32_t(b) - uint32_t(a))) >> 15) + uint32_t(a));
    return Wrap(uint32_t(int32_t(r * (uint32_t(a) - uint32_t(b))) >> 15) + uint32_t(b));
}

// a random float from 0 to max
float Scr_RandomFloat(float max) { return RandomBetween(g(0x0083EAFC), max, NextRandom()); }

// a random float between a and b, in either order
float Scr_RandomFloatRange(float a, float b) {
    const uint32_t r = NextRandom();
    if (a >= b) return RandomBetween(b, a, r);
    return RandomBetween(a, b, r);
}

// atan2(y, x) without the C library: 0 when |y| + |x| is 0; otherwise the smaller of |y|, |x| over their length,
// a series below 0.5 and the half-angle form above, turned into the right quadrant
float Scr_Atan2(float y, float x) {
    const float ay = std::fabs(y), ax = std::fabs(x);
    const double sum = X87(double(ay) + double(ax));
    if (g(0x0083ED20) == sum) return g(0x0083EAFC);
    double len = X87(double(y) * double(y));
    const double xx = X87(double(x) * double(x));
    len = X87(len + xx);
    len = X87(std::sqrt(len));
    const float inverse = float(X87(double(g(0x0083EB20)) / len));
    float v;
    if (ay > ax) {
        // closer to the y axis: pi/2 less the angle from it
        const float s = inverse * ax;
        v = g(0x0083ED0C) - (g(0x0083EB24) > s ? AtanSmall(s) : AtanLarge(s));
    } else {
        const float s = inverse * ay;
        v = g(0x0083EB24) > s ? AtanSmall(s) : AtanLarge(s);
    }
    if (0.0f > x) v = g(0x0083ED00) - v;
    if (0.0f > y) v = 0.0f - v;
    return v;
}

// acos and asin of x through the game's C library (the result stays on the x87 stack)
void Scr_Acos(float x) {
    x87_push(*t_ctx, double(x));
    Call(kCrtAcos, {});
}
void Scr_Asin(float x) {
    x87_push(*t_ctx, double(x));
    Call(kCrtAsin, {});
}

// a script float as an int, truncated; the script's undefined float becomes its undefined int
int32_t Scr_FloatToInt(uint32_t out, float value) {
    int32_t v;
    if (value == g(kUndefinedFloat)) v = title_global<int32_t>(kUndefinedInt);
    else v = sse_cvtt(value);
    at<int32_t>(out, 0) = v;
    return v;
}

// a script int as a float; the script's undefined int becomes its undefined float. The game keeps a converted value
// in the int's argument slot, slot.
float Scr_IntToFloat(uint32_t out, int32_t value, uint32_t slot) {
    float f;
    if (value == title_global<int32_t>(kUndefinedInt)) {
        f = g(kUndefinedFloat);
    } else {
        f = float(value);
        title_global<float>(slot) = f;
    }
    at<float>(out, 0) = f;
    return f;
}

// the up vector of angles (degrees): (cos roll sin pitch, -sin roll, cos roll cos pitch); the game keeps cos roll in
// the angles' argument slot, slot
float Scr_AnglesToUp(uint32_t out, uint32_t angles, uint32_t slot) {
    GuestArray<float, 3> sc({});  // sin pitch, sin roll, cos pitch
    SinCos(at<float>(angles, 0) * g(0x0083EDD8), sc.addr(), sc.addr() + 8);
    SinCos(at<float>(angles, 8) * g(0x0083EDD8), sc.addr() + 4, slot);
    const float cr = g(slot);
    at<float>(out, 0) = cr * g(sc.addr());
    const float z = cr * g(sc.addr() + 8);
    at<float>(out, 4) = 0.0f - g(sc.addr() + 4);
    at<float>(out, 8) = z;
    return z;
}

// the forward vector of angles (degrees): (cos pitch cos yaw, cos pitch sin yaw, -sin pitch); cos pitch kept in slot
float Scr_AnglesToForward(uint32_t out, uint32_t angles, uint32_t slot) {
    GuestArray<float, 3> sc({});  // cos yaw, sin yaw, sin pitch
    SinCos(at<float>(angles, 4) * g(0x0083EDD8), sc.addr() + 4, sc.addr());
    SinCos(at<float>(angles, 0) * g(0x0083EDD8), sc.addr() + 8, slot);
    const float cp = g(slot);
    at<float>(out, 4) = cp * g(sc.addr() + 4);
    const float z = 0.0f - g(sc.addr() + 8);
    at<float>(out, 0) = cp * g(sc.addr());
    at<float>(out, 8) = z;
    return z;
}

// the right vector of angles (degrees), pitch left out: (cos roll sin yaw, -cos roll cos yaw, -sin roll); cos roll
// kept in slot
float Scr_AnglesToRight(uint32_t out, uint32_t angles, uint32_t slot) {
    GuestArray<float, 3> sc({});  // sin yaw, cos yaw, sin roll
    SinCos(at<float>(angles, 4) * g(0x0083EDD8), sc.addr(), sc.addr() + 4);
    SinCos(at<float>(angles, 8) * g(0x0083EDD8), sc.addr() + 8, slot);
    const float cr = g(slot);
    at<float>(out, 0) = cr * g(sc.addr());
    const float ccy = cr * g(sc.addr() + 4);
    const float z = 0.0f - g(sc.addr() + 8);
    at<float>(out, 4) = 0.0f - ccy;
    at<float>(out, 8) = z;
    return ccy;
}
}  // namespace
namespace {

// the answer pushed on the x87 stack, as the game's builtins return it
void PushX87(X86Context& ctx, double v) { x87_push(ctx, v); }

// a float result the game stores and reloads: on the x87 stack, and in xmm0 where the game leaves it there
void SetXmm0(X86Context& ctx, float v) {
    ctx.xmm[0].f[0] = v;
}
}  // namespace

DECOMP_FUNC(00011000) {
    PushX87(ctx, decomp::Scr_Cos(decomp::ArgF(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00011020) {
    PushX87(ctx, decomp::Scr_Sin(decomp::ArgF(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00011030) {
    PushX87(ctx, decomp::Scr_Tan(decomp::ArgF(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00011010) {
    PushX87(ctx, decomp::Scr_Abs(decomp::ArgF(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F62C0) {
    PushX87(ctx, decomp::Scr_Sqrt(decomp::ArgF(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013A00) {
    PushX87(ctx, decomp::Scr_Atan(decomp::ArgF(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00014470) {
    PushX87(ctx, decomp::Scr_Log(decomp::ArgF(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// a and b on the stack (eax, ecx hold them after, as in the game)
DECOMP_FUNC(00013ED0) {
    ctx.eax = decomp::Arg(ctx, 0);
    ctx.ecx = decomp::Arg(ctx, 1);
    PushX87(ctx, decomp::Scr_VectorDot(ctx.eax, ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013EA0) {
    ctx.eax = decomp::Arg(ctx, 0);
    PushX87(ctx, decomp::Scr_LengthSquared(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013E70) {
    ctx.eax = decomp::Arg(ctx, 0);
    PushX87(ctx, decomp::Scr_Length(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013EF0) {
    ctx.ecx = decomp::Arg(ctx, 0);
    ctx.eax = decomp::Arg(ctx, 1);
    uint32_t eax = 0;
    PushX87(ctx, decomp::Scr_Distance(ctx.ecx, ctx.eax, ctx.esp + 8, eax));
    ctx.eax = eax;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013F50) {
    ctx.ecx = decomp::Arg(ctx, 0);
    ctx.eax = decomp::Arg(ctx, 1);
    PushX87(ctx, decomp::Scr_DistanceSquared(ctx.ecx, ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the answer in eax
DECOMP_FUNC(00013FA0) {
    const uint32_t a = decomp::Arg(ctx, 0);
    ctx.ecx = decomp::Arg(ctx, 2);
    ctx.eax = decomp::Scr_Closer(a, decomp::Arg(ctx, 1), ctx.ecx) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00014030) {
    ctx.eax = decomp::Arg(ctx, 0);
    const uint32_t v = decomp::Arg(ctx, 1);
    ctx.ecx = decomp::at<uint32_t>(v, 8);
    ctx.edx = ctx.eax;
    decomp::Scr_VectorNormalize(ctx.eax, v, ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000140B0) {
    ctx.eax = decomp::Scr_VectorToAngles(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// eax and ecx left as the game leaves them: the sine's address and the radians
DECOMP_FUNC(00014440) {
    const uint32_t sine = decomp::Arg(ctx, 1);
    ctx.ecx = decomp::Bits(decomp::Scr_SinCosDegrees(decomp::ArgF(ctx, 0), sine, decomp::Arg(ctx, 2)));
    ctx.eax = sine;
    decomp::ReturnCdecl(ctx);
}

// the answers in eax
DECOMP_FUNC(000142F0) {
    ctx.eax = uint32_t(decomp::Scr_RandomInt(int32_t(decomp::Arg(ctx, 0))));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00014370) {
    ctx.eax = uint32_t(decomp::Scr_RandomIntRange(int32_t(decomp::Arg(ctx, 0)), int32_t(decomp::Arg(ctx, 1))));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00014320) {
    PushX87(ctx, decomp::Scr_RandomFloat(decomp::ArgF(ctx, 0)));
    ctx.eax = decomp::title_global<uint32_t>(decomp::kSeed) >> 17;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000143B0) {
    PushX87(ctx, decomp::Scr_RandomFloatRange(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1)));
    ctx.eax = decomp::title_global<uint32_t>(decomp::kSeed) >> 17;
    SetXmm0(ctx, decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013A10) {
    const float v = decomp::Scr_Atan2(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1));
    PushX87(ctx, v);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000139E0) {
    decomp::Scr_Acos(decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000139F0) {
    decomp::Scr_Asin(decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// out in ecx, the value on the stack (the function pops it); the answer in eax
DECOMP_FUNC(0011A750) {
    ctx.eax = uint32_t(decomp::Scr_FloatToInt(ctx.ecx, decomp::ArgF(ctx, 0)));
    ctx.esp += 8;
}

// out in ecx, the value on the stack (the function pops it); the answer on the x87 stack and in xmm0
DECOMP_FUNC(0011B470) {
    ctx.eax = decomp::Arg(ctx, 0);
    const float f = decomp::Scr_IntToFloat(ctx.ecx, int32_t(ctx.eax), ctx.esp + 4);
    SetXmm0(ctx, f);
    PushX87(ctx, f);
    ctx.esp += 8;
}

// out and angles on the stack; eax ends as out, xmm0 as the last product, as in the game
DECOMP_FUNC(000140D0) {
    ctx.eax = decomp::Arg(ctx, 0);
    SetXmm0(ctx, decomp::Scr_AnglesToUp(ctx.eax, decomp::Arg(ctx, 1), ctx.esp + 8));
    ctx.ecx = ctx.esp + 8;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000141E0) {
    ctx.eax = decomp::Arg(ctx, 0);
    SetXmm0(ctx, decomp::Scr_AnglesToForward(ctx.eax, decomp::Arg(ctx, 1), ctx.esp + 8));
    ctx.ecx = ctx.esp + 8;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00014150) {
    ctx.eax = decomp::Arg(ctx, 0);
    SetXmm0(ctx, decomp::Scr_AnglesToRight(ctx.eax, decomp::Arg(ctx, 1), ctx.esp + 8));
    ctx.ecx = ctx.esp + 8;
    decomp::ReturnCdecl(ctx);
}
