// script / g_scr_math: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <cmath>
#include "decomp/regs.h"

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

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void Scr_Asin(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 000139F0 fld [esp+0x04]
    CallAt(c, 0x001F1D6C, 0x000139F9);  // 000139F4 call 0x001F1D6C
    return Ret(c);  // 000139F9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000139F0) { decomp::exact::Scr_Asin(ctx); }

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

// ---- from a1_r28.cpp ----
// Agent 1, round 28: small functions from 0x103780 to 0x11FFF0: the spectrum analysis helpers the sound code calls
// (band tables, fast log2 and exp2, peak picking, bit reversal copies for the FFT, a Park-Miller generator), and the
// mission script runtime: calls through the script interface (the function pointers at 0x922150..0x922F00 the
// mission sections use), script string formatting, key table callbacks, waits, and the per mission Level classes'
// destructors (their names come from the game's own RTTI, e.g. tunisia_wad::Level).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. x87 code keeps the game's stack and precision
// steps (x87_prec) as the recompiled code does. Script strings hold a pointer to their rep, whose text starts at +6.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// ScrObj_GetVec3_AB8 (00119AF0): a vector from the object's handle through the script interface (0x922AB8), copied to the result
void ScrObj_GetVec3_AB8(X86Context& c) {
    c.eax = R32(c.ecx);  // 00119AF0 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 00119AF2 sub esp, 0x0C
    Push(c, c.esi);  // 00119AF5 push esi
    Push(c, c.eax);  // 00119AF6 push eax
    c.ecx = c.esp + 0x8u;  // 00119AF7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00119AFB push ecx
    CallAt(c, R32(0x922AB8u), 0x00119B02);  // 00119AFC call [0x00922AB8]
    c.esi = R32(c.eax);  // 00119B02 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 00119B04 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 00119B08 mov edx, ecx
    W32(c.edx, c.esi);  // 00119B0A mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00119B0C mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00119B0F mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 00119B12 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00119B15 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 00119B18 mov [edx+0x08], eax
    c.eax = c.ecx;  // 00119B1B mov eax, ecx
    c.esi = Pop(c);  // 00119B1D pop esi
    c.esp = c.esp + 0xCu;  // 00119B1E add esp, 0x0C
    return Ret(c, 0x4);  // 00119B21 ret 0x04
}

// ScrObj_GetVec3_AC0 (00119B30): a vector from the object's handle through the script interface (0x922AC0), copied to the result
void ScrObj_GetVec3_AC0(X86Context& c) {
    c.eax = R32(c.ecx);  // 00119B30 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 00119B32 sub esp, 0x0C
    Push(c, c.esi);  // 00119B35 push esi
    Push(c, c.eax);  // 00119B36 push eax
    c.ecx = c.esp + 0x8u;  // 00119B37 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00119B3B push ecx
    CallAt(c, R32(0x922AC0u), 0x00119B42);  // 00119B3C call [0x00922AC0]
    c.esi = R32(c.eax);  // 00119B42 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 00119B44 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 00119B48 mov edx, ecx
    W32(c.edx, c.esi);  // 00119B4A mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00119B4C mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00119B4F mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 00119B52 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00119B55 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 00119B58 mov [edx+0x08], eax
    c.eax = c.ecx;  // 00119B5B mov eax, ecx
    c.esi = Pop(c);  // 00119B5D pop esi
    c.esp = c.esp + 0xCu;  // 00119B5E add esp, 0x0C
    return Ret(c, 0x4);  // 00119B61 ret 0x04
}

// ScrObj_GetVec3_AF0 (00119C50): a vector from the object's handle through the script interface (0x922AF0), copied to the result
void ScrObj_GetVec3_AF0(X86Context& c) {
    c.eax = R32(c.ecx);  // 00119C50 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 00119C52 sub esp, 0x0C
    Push(c, c.esi);  // 00119C55 push esi
    Push(c, c.eax);  // 00119C56 push eax
    c.ecx = c.esp + 0x8u;  // 00119C57 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00119C5B push ecx
    CallAt(c, R32(0x922AF0u), 0x00119C62);  // 00119C5C call [0x00922AF0]
    c.esi = R32(c.eax);  // 00119C62 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 00119C64 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 00119C68 mov edx, ecx
    W32(c.edx, c.esi);  // 00119C6A mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00119C6C mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00119C6F mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 00119C72 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00119C75 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 00119C78 mov [edx+0x08], eax
    c.eax = c.ecx;  // 00119C7B mov eax, ecx
    c.esi = Pop(c);  // 00119C7D pop esi
    c.esp = c.esp + 0xCu;  // 00119C7E add esp, 0x0C
    return Ret(c, 0x4);  // 00119C81 ret 0x04
}

// ScrObj_GetString_B18 (00119D00): a script string from the object's handle through the script interface (0x922B18), copied to the result
void ScrObj_GetString_B18(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119D00 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119D02 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119D0D push eax
    W32(c.fs_base, c.esp);  // 00119D0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119D15 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119D18 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119D1F mov eax, [ecx]
    Push(c, c.esi);  // 00119D21 push esi
    Push(c, c.eax);  // 00119D22 push eax
    c.ecx = c.esp + 0xCu;  // 00119D23 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119D27 push ecx
    CallAt(c, R32(0x922B18u), 0x00119D2E);  // 00119D28 call [0x00922B18]
    c.esp = c.esp + 0x8u;  // 00119D2E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119D31 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119D35 push eax
    c.ecx = c.esi;  // 00119D36 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119D38 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119D45);  // 00119D40 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x8u;  // 00119D45 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119D49 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119D51 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119D5B);  // 00119D56 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119D5B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119D5F mov eax, esi
    c.esi = Pop(c);  // 00119D61 pop esi
    W32(c.fs_base, c.ecx);  // 00119D62 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119D69 add esp, 0x14
    return Ret(c, 0x4);  // 00119D6C ret 0x04
}

// ScrObj_SetVec3_B24 (00119D70): passes a vector by value with the object's handle to the script interface (0x922B24)
void ScrObj_SetVec3_B24(X86Context& c) {
    c.ecx = R32(c.ecx);  // 00119D70 mov ecx, [ecx]
    Push(c, c.esi);  // 00119D72 push esi
    c.esi = R32(c.esp + 0x8u);  // 00119D73 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00119D77 push edi
    c.esp = c.esp - 0xCu;  // 00119D78 sub esp, 0x0C
    c.eax = c.esi;  // 00119D7B mov eax, esi
    c.edi = R32(c.eax);  // 00119D7D mov edi, [eax]
    c.edx = c.esp;  // 00119D7F mov edx, esp
    W32(c.edx, c.edi);  // 00119D81 mov [edx], edi
    c.edi = R32(c.eax + 0x4u);  // 00119D83 mov edi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00119D86 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.edi);  // 00119D89 mov [edx+0x04], edi
    Push(c, c.ecx);  // 00119D8C push ecx
    W32(c.edx + 0x8u, c.eax);  // 00119D8D mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x00119D96);  // 00119D90 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00119D96 add esp, 0x10
    c.edi = Pop(c);  // 00119D99 pop edi
    c.eax = c.esi;  // 00119D9A mov eax, esi
    c.esi = Pop(c);  // 00119D9C pop esi
    return Ret(c, 0x4);  // 00119D9D ret 0x04
}

// ScrObj_SetString_B54 (00119EC0): passes a copy of a script string with the object's handle to the script interface (0x922B54)
void ScrObj_SetString_B54(X86Context& c) {
    Push(c, c.ecx);  // 00119EC0 push ecx
    Push(c, c.esi);  // 00119EC1 push esi
    Push(c, c.edi);  // 00119EC2 push edi
    c.edi = R32(c.esp + 0x10u);  // 00119EC3 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 00119EC7 push ecx
    c.esi = c.ecx;  // 00119EC8 mov esi, ecx
    c.ecx = c.esp;  // 00119ECA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00119ECC mov [esp+0x0C], esp
    Push(c, c.edi);  // 00119ED0 push edi
    CallAt(c, 0x0011D5E0, 0x00119ED6);  // 00119ED1 call 0x0011D5E0   <<ScriptString_Copy
    c.eax = R32(c.esi);  // 00119ED6 mov eax, [esi]
    Push(c, c.eax);  // 00119ED8 push eax
    CallAt(c, R32(0x922B54u), 0x00119EDF);  // 00119ED9 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00119EDF add esp, 0x08
    c.eax = c.edi;  // 00119EE2 mov eax, edi
    c.edi = Pop(c);  // 00119EE4 pop edi
    c.esi = Pop(c);  // 00119EE5 pop esi
    c.ecx = Pop(c);  // 00119EE6 pop ecx
    return Ret(c, 0x4);  // 00119EE7 ret 0x04
}

// ScrObj_SetHandle_B8C (00119F60): passes a handle with the object's handle to the script interface (0x922B8C)
void ScrObj_SetHandle_B8C(X86Context& c) {
    c.ecx = R32(c.ecx);  // 00119F60 mov ecx, [ecx]
    Push(c, c.esi);  // 00119F62 push esi
    c.esi = R32(c.esp + 0x8u);  // 00119F63 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 00119F67 mov eax, [esi]
    Push(c, c.eax);  // 00119F69 push eax
    Push(c, c.ecx);  // 00119F6A push ecx
    CallAt(c, R32(0x922B8Cu), 0x00119F71);  // 00119F6B call [0x00922B8C]
    c.esp = c.esp + 0x8u;  // 00119F71 add esp, 0x08
    c.eax = c.esi;  // 00119F74 mov eax, esi
    c.esi = Pop(c);  // 00119F76 pop esi
    return Ret(c, 0x4);  // 00119F77 ret 0x04
}

// ScrObj_GetHandle_B90 (00119FA0): a handle from the object's handle through the script interface (0x922B90)
void ScrObj_GetHandle_B90(X86Context& c) {
    c.eax = R32(c.ecx);  // 00119FA0 mov eax, [ecx]
    Push(c, c.eax);  // 00119FA2 push eax
    CallAt(c, R32(0x922B90u), 0x00119FA9);  // 00119FA3 call [0x00922B90]
    c.ecx = R32(c.esp + 0x8u);  // 00119FA9 mov ecx, [esp+0x08]
    W32(c.ecx, c.eax);  // 00119FAD mov [ecx], eax
    c.esp = c.esp + 0x4u;  // 00119FAF add esp, 0x04
    c.eax = c.ecx;  // 00119FB2 mov eax, ecx
    return Ret(c, 0x4);  // 00119FB4 ret 0x04
}

// ScrObj_SetVec3_BA4 (00119FC0): passes a vector by value with the object's handle to the script interface (0x922BA4)
void ScrObj_SetVec3_BA4(X86Context& c) {
    c.ecx = R32(c.ecx);  // 00119FC0 mov ecx, [ecx]
    Push(c, c.esi);  // 00119FC2 push esi
    c.esi = R32(c.esp + 0x8u);  // 00119FC3 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00119FC7 push edi
    c.esp = c.esp - 0xCu;  // 00119FC8 sub esp, 0x0C
    c.eax = c.esi;  // 00119FCB mov eax, esi
    c.edi = R32(c.eax);  // 00119FCD mov edi, [eax]
    c.edx = c.esp;  // 00119FCF mov edx, esp
    W32(c.edx, c.edi);  // 00119FD1 mov [edx], edi
    c.edi = R32(c.eax + 0x4u);  // 00119FD3 mov edi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00119FD6 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.edi);  // 00119FD9 mov [edx+0x04], edi
    Push(c, c.ecx);  // 00119FDC push ecx
    W32(c.edx + 0x8u, c.eax);  // 00119FDD mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00119FE6);  // 00119FE0 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00119FE6 add esp, 0x10
    c.edi = Pop(c);  // 00119FE9 pop edi
    c.eax = c.esi;  // 00119FEA mov eax, esi
    c.esi = Pop(c);  // 00119FEC pop esi
    return Ret(c, 0x4);  // 00119FED ret 0x04
}

// ScrObj_SetString_C44 (0011A140): passes a copy of a script string with the object's handle to the script interface (0x922C44)
void ScrObj_SetString_C44(X86Context& c) {
    Push(c, c.ecx);  // 0011A140 push ecx
    Push(c, c.esi);  // 0011A141 push esi
    Push(c, c.edi);  // 0011A142 push edi
    c.edi = R32(c.esp + 0x10u);  // 0011A143 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 0011A147 push ecx
    c.esi = c.ecx;  // 0011A148 mov esi, ecx
    c.ecx = c.esp;  // 0011A14A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0011A14C mov [esp+0x0C], esp
    Push(c, c.edi);  // 0011A150 push edi
    CallAt(c, 0x0011D5E0, 0x0011A156);  // 0011A151 call 0x0011D5E0   <<ScriptString_Copy
    c.eax = R32(c.esi);  // 0011A156 mov eax, [esi]
    Push(c, c.eax);  // 0011A158 push eax
    CallAt(c, R32(0x922C44u), 0x0011A15F);  // 0011A159 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0011A15F add esp, 0x08
    c.eax = c.edi;  // 0011A162 mov eax, edi
    c.edi = Pop(c);  // 0011A164 pop edi
    c.esi = Pop(c);  // 0011A165 pop esi
    c.ecx = Pop(c);  // 0011A166 pop ecx
    return Ret(c, 0x4);  // 0011A167 ret 0x04
}

// ScrObj_SetHandle_D0C (0011A1E0): passes a handle with the object's handle to the script interface (0x922D0C)
void ScrObj_SetHandle_D0C(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011A1E0 mov ecx, [ecx]
    Push(c, c.esi);  // 0011A1E2 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011A1E3 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011A1E7 mov eax, [esi]
    Push(c, c.eax);  // 0011A1E9 push eax
    Push(c, c.ecx);  // 0011A1EA push ecx
    CallAt(c, R32(0x922D0Cu), 0x0011A1F1);  // 0011A1EB call [0x00922D0C]
    c.esp = c.esp + 0x8u;  // 0011A1F1 add esp, 0x08
    c.eax = c.esi;  // 0011A1F4 mov eax, esi
    c.esi = Pop(c);  // 0011A1F6 pop esi
    return Ret(c, 0x4);  // 0011A1F7 ret 0x04
}

// ScrObj_SetHandle_D14 (0011A200): passes a handle with the object's handle to the script interface (0x922D14)
void ScrObj_SetHandle_D14(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011A200 mov ecx, [ecx]
    Push(c, c.esi);  // 0011A202 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011A203 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011A207 mov eax, [esi]
    Push(c, c.eax);  // 0011A209 push eax
    Push(c, c.ecx);  // 0011A20A push ecx
    CallAt(c, R32(0x922D14u), 0x0011A211);  // 0011A20B call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 0011A211 add esp, 0x08
    c.eax = c.esi;  // 0011A214 mov eax, esi
    c.esi = Pop(c);  // 0011A216 pop esi
    return Ret(c, 0x4);  // 0011A217 ret 0x04
}

// ScrObj_SetHandle_D24 (0011A220): passes a handle with the object's handle to the script interface (0x922D24)
void ScrObj_SetHandle_D24(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011A220 mov ecx, [ecx]
    Push(c, c.esi);  // 0011A222 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011A223 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011A227 mov eax, [esi]
    Push(c, c.eax);  // 0011A229 push eax
    Push(c, c.ecx);  // 0011A22A push ecx
    CallAt(c, R32(0x922D24u), 0x0011A231);  // 0011A22B call [0x00922D24]
    c.esp = c.esp + 0x8u;  // 0011A231 add esp, 0x08
    c.eax = c.esi;  // 0011A234 mov eax, esi
    c.esi = Pop(c);  // 0011A236 pop esi
    return Ret(c, 0x4);  // 0011A237 ret 0x04
}

// ScrObj_SetString_D2C (0011A240): passes a copy of a script string with the object's handle to the script interface (0x922D2C)
void ScrObj_SetString_D2C(X86Context& c) {
    Push(c, c.ecx);  // 0011A240 push ecx
    Push(c, c.esi);  // 0011A241 push esi
    Push(c, c.edi);  // 0011A242 push edi
    c.edi = R32(c.esp + 0x10u);  // 0011A243 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 0011A247 push ecx
    c.esi = c.ecx;  // 0011A248 mov esi, ecx
    c.ecx = c.esp;  // 0011A24A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0011A24C mov [esp+0x0C], esp
    Push(c, c.edi);  // 0011A250 push edi
    CallAt(c, 0x0011D5E0, 0x0011A256);  // 0011A251 call 0x0011D5E0   <<ScriptString_Copy
    c.eax = R32(c.esi);  // 0011A256 mov eax, [esi]
    Push(c, c.eax);  // 0011A258 push eax
    CallAt(c, R32(0x922D2Cu), 0x0011A25F);  // 0011A259 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0011A25F add esp, 0x08
    c.eax = c.edi;  // 0011A262 mov eax, edi
    c.edi = Pop(c);  // 0011A264 pop edi
    c.esi = Pop(c);  // 0011A265 pop esi
    c.ecx = Pop(c);  // 0011A266 pop ecx
    return Ret(c, 0x4);  // 0011A267 ret 0x04
}

// ScrObj_SetHandle_D6C (0011A270): passes a handle with the object's handle to the script interface (0x922D6C)
void ScrObj_SetHandle_D6C(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011A270 mov ecx, [ecx]
    Push(c, c.esi);  // 0011A272 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011A273 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011A277 mov eax, [esi]
    Push(c, c.eax);  // 0011A279 push eax
    Push(c, c.ecx);  // 0011A27A push ecx
    CallAt(c, R32(0x922D6Cu), 0x0011A281);  // 0011A27B call [0x00922D6C]
    c.esp = c.esp + 0x8u;  // 0011A281 add esp, 0x08
    c.eax = c.esi;  // 0011A284 mov eax, esi
    c.esi = Pop(c);  // 0011A286 pop esi
    return Ret(c, 0x4);  // 0011A287 ret 0x04
}

// ScrObj_SetHandle_DF4 (0011A290): passes a handle with the object's handle to the script interface (0x922DF4)
void ScrObj_SetHandle_DF4(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011A290 mov ecx, [ecx]
    Push(c, c.esi);  // 0011A292 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011A293 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011A297 mov eax, [esi]
    Push(c, c.eax);  // 0011A299 push eax
    Push(c, c.ecx);  // 0011A29A push ecx
    CallAt(c, R32(0x922DF4u), 0x0011A2A1);  // 0011A29B call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 0011A2A1 add esp, 0x08
    c.eax = c.esi;  // 0011A2A4 mov eax, esi
    c.esi = Pop(c);  // 0011A2A6 pop esi
    return Ret(c, 0x4);  // 0011A2A7 ret 0x04
}

// ScrIface_Free (0011A2B0): tail jump to the script interface's free (0x92292C)
void ScrIface_Free(X86Context& c) {
    return Jump(c, R32(0x92292Cu));  // 0011A2B0 jmp [0x0092292C]
}

// AeThreadFunctor_DeletingDtor (0011A2C0): AeThreadFunctor's destructor (vtable 0x7F48D4), freed when the flag asks
void AeThreadFunctor_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 0011A2C5 push esi
    c.esi = c.ecx;  // 0011A2C6 mov esi, ecx
    W32(c.esi, 0x7F48D4u);  // 0011A2C8 mov dword ptr [esi], 0x7F48D4
    if ((ua & ub) != 0) {  // 0011A2CE jz 0x0011A2DA
        Push(c, c.esi);  // 0011A2D0 push esi
        CallAt(c, R32(0x92292Cu), 0x0011A2D7);  // 0011A2D1 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0011A2D7 add esp, 0x04
    }
    c.eax = c.esi;  // 0011A2DA mov eax, esi
    c.esi = Pop(c);  // 0011A2DC pop esi
    return Ret(c, 0x4);  // 0011A2DD ret 0x04
}

// ScrIface_Call1CC (0011A310): the script interface's 0x9221CC with two arguments and two zeros, the result stored (0 when none)
void ScrIface_Call1CC(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 0011A310 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0011A314 mov ecx, [esp+0x08]
    Push(c, 0x0u);  // 0011A318 push 0x00
    Push(c, 0x0u);  // 0011A31A push 0x00
    Push(c, c.eax);  // 0011A31C push eax
    Push(c, c.ecx);  // 0011A31D push ecx
    CallAt(c, R32(0x9221CCu), 0x0011A324);  // 0011A31E call [0x009221CC]
    c.ecx = c.eax;  // 0011A324 mov ecx, eax
    c.eax = R32(c.esp + 0x14u);  // 0011A326 mov eax, [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0011A32A add esp, 0x10
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.eax, c.ecx);  // 0011A330 mov [eax], ecx
    if (ua == ub) {  // 0011A332 jnz 0x0011A33A
        W32(c.eax, 0x0u);  // 0011A334 mov dword ptr [eax], 0x00
    }
    return Ret(c);  // 0011A33A ret
}

// ScrIface_Call1D0 (0011A340): the script interface's 0x9221D0 with two arguments and two zeros, the result stored
void ScrIface_Call1D0(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0011A340 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0011A344 mov ecx, [esp+0x08]
    Push(c, 0x0u);  // 0011A348 push 0x00
    Push(c, 0x0u);  // 0011A34A push 0x00
    Push(c, c.eax);  // 0011A34C push eax
    Push(c, c.ecx);  // 0011A34D push ecx
    CallAt(c, R32(0x9221D0u), 0x0011A354);  // 0011A34E call [0x009221D0]
    c.ecx = R32(c.esp + 0x14u);  // 0011A354 mov ecx, [esp+0x14]
    W32(c.ecx, c.eax);  // 0011A358 mov [ecx], eax
    c.esp = c.esp + 0x10u;  // 0011A35A add esp, 0x10
    c.eax = c.ecx;  // 0011A35D mov eax, ecx
    return Ret(c);  // 0011A35F ret
}

// ScrIface_Call2FC (0011A360): the script interface's 0x9222FC with six arguments, the result stored
void ScrIface_Call2FC(X86Context& c) {
    c.eax = R32(c.esp + 0x1Cu);  // 0011A360 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 0011A364 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 0011A368 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0011A36C push eax
    c.eax = R32(c.esp + 0x14u);  // 0011A36D mov eax, [esp+0x14]
    Push(c, c.ecx);  // 0011A371 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0011A372 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 0011A376 push edx
    c.edx = R32(c.esp + 0x14u);  // 0011A377 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0011A37B push eax
    Push(c, c.ecx);  // 0011A37C push ecx
    Push(c, c.edx);  // 0011A37D push edx
    CallAt(c, R32(0x9222FCu), 0x0011A384);  // 0011A37E call [0x009222FC]
    c.ecx = R32(c.esp + 0x1Cu);  // 0011A384 mov ecx, [esp+0x1C]
    W32(c.ecx, c.eax);  // 0011A388 mov [ecx], eax
    c.esp = c.esp + 0x18u;  // 0011A38A add esp, 0x18
    c.eax = c.ecx;  // 0011A38D mov eax, ecx
    return Ret(c);  // 0011A38F ret
}

// ScrIface_Jump4FC (0011A3E0): tail jump to the script interface's 0x9224FC with the two handles read through their pointers
void ScrIface_Jump4FC(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011A3E0 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0011A3E4 mov edx, [esp+0x04]
    c.ecx = R32(c.eax);  // 0011A3E8 mov ecx, [eax]
    c.eax = R32(c.edx);  // 0011A3EA mov eax, [edx]
    W32(c.esp + 0x8u, c.ecx);  // 0011A3EC mov [esp+0x08], ecx
    W32(c.esp + 0x4u, c.eax);  // 0011A3F0 mov [esp+0x04], eax
    return Jump(c, R32(0x9224FCu));  // 0011A3F4 jmp [0x009224FC]
}

// ScrIface_Call520 (0011A400): the script interface's 0x922520 with a handle and a value, the result stored
void ScrIface_Call520(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 0011A400 mov ecx, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 0011A404 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 0011A408 mov eax, [eax]
    Push(c, c.ecx);  // 0011A40A push ecx
    Push(c, c.eax);  // 0011A40B push eax
    CallAt(c, R32(0x922520u), 0x0011A412);  // 0011A40C call [0x00922520]
    c.ecx = R32(c.esp + 0xCu);  // 0011A412 mov ecx, [esp+0x0C]
    W32(c.ecx, c.eax);  // 0011A416 mov [ecx], eax
    c.esp = c.esp + 0x8u;  // 0011A418 add esp, 0x08
    c.eax = c.ecx;  // 0011A41B mov eax, ecx
    return Ret(c);  // 0011A41D ret
}

// ScrIface_Call52C (0011A420): the script interface's 0x92252C with two handles, the result stored
void ScrIface_Call52C(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0011A420 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 0011A424 mov eax, [eax]
    c.ecx = R32(c.esp + 0x8u);  // 0011A426 mov ecx, [esp+0x08]
    c.ecx = R32(c.ecx);  // 0011A42A mov ecx, [ecx]
    Push(c, c.eax);  // 0011A42C push eax
    Push(c, c.ecx);  // 0011A42D push ecx
    CallAt(c, R32(0x92252Cu), 0x0011A434);  // 0011A42E call [0x0092252C]
    c.ecx = R32(c.esp + 0xCu);  // 0011A434 mov ecx, [esp+0x0C]
    W32(c.ecx, c.eax);  // 0011A438 mov [ecx], eax
    c.esp = c.esp + 0x8u;  // 0011A43A add esp, 0x08
    c.eax = c.ecx;  // 0011A43D mov eax, ecx
    return Ret(c);  // 0011A43F ret
}

// ScrIface_Jump530 (0011A440): tail jump to the script interface's 0x922530 with the two handles read through their pointers
void ScrIface_Jump530(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011A440 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0011A444 mov ecx, [esp+0x04]
    c.eax = R32(c.eax);  // 0011A448 mov eax, [eax]
    c.ecx = R32(c.ecx);  // 0011A44A mov ecx, [ecx]
    W32(c.esp + 0x8u, c.eax);  // 0011A44C mov [esp+0x08], eax
    W32(c.esp + 0x4u, c.ecx);  // 0011A450 mov [esp+0x04], ecx
    return Jump(c, R32(0x922530u));  // 0011A454 jmp [0x00922530]
}

// ScrIface_Call5E4 (0011A460): the script interface's 0x9225E4 with two handles, four arguments and a 1
void ScrIface_Call5E4(X86Context& c) {
    c.eax = R32(c.esp + 0x1Cu);  // 0011A460 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 0011A464 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 0011A468 mov edx, [esp+0x14]
    Push(c, 0x1u);  // 0011A46C push 0x01
    Push(c, c.eax);  // 0011A46E push eax
    c.eax = R32(c.esp + 0x18u);  // 0011A46F mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0011A473 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0011A474 mov ecx, [esp+0x18]
    Push(c, c.edx);  // 0011A478 push edx
    c.edx = R32(c.esp + 0x18u);  // 0011A479 mov edx, [esp+0x18]
    Push(c, c.eax);  // 0011A47D push eax
    c.eax = R32(c.edx);  // 0011A47E mov eax, [edx]
    Push(c, c.ecx);  // 0011A480 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0011A481 mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx);  // 0011A485 mov edx, [ecx]
    Push(c, c.eax);  // 0011A487 push eax
    Push(c, c.edx);  // 0011A488 push edx
    CallAt(c, R32(0x9225E4u), 0x0011A48F);  // 0011A489 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 0011A48F add esp, 0x20
    return Ret(c);  // 0011A492 ret
}

// ScrIface_GetVec3_61C (0011A4A0): a vector (preset to the undefined float) from the script interface's 0x92261C, copied to the result
void ScrIface_GetVec3_61C(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0011A4A0 sub esp, 0x0C
    c.eax = R32(c.esp + 0x18u);  // 0011A4A3 mov eax, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 0011A4A7 mov edx, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 0011A4AB movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0011A4B3 push eax
    c.eax = R32(c.edx);  // 0011A4B4 mov eax, [edx]
    c.ecx = c.esp + 0x4u;  // 0011A4B6 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011A4BA push ecx
    Push(c, c.eax);  // 0011A4BB push eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0011A4BC movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0011A4C2 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0011A4C8 movss [esp+0x14], xmm0
    CallAt(c, R32(0x92261Cu), 0x0011A4D4);  // 0011A4CE call [0x0092261C]
    c.eax = R32(c.esp + 0x1Cu);  // 0011A4D4 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0xCu);  // 0011A4D8 mov edx, [esp+0x0C]
    c.ecx = c.eax;  // 0011A4DC mov ecx, eax
    W32(c.ecx, c.edx);  // 0011A4DE mov [ecx], edx
    c.edx = R32(c.esp + 0x10u);  // 0011A4E0 mov edx, [esp+0x10]
    W32(c.ecx + 0x4u, c.edx);  // 0011A4E4 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x14u);  // 0011A4E7 mov edx, [esp+0x14]
    W32(c.ecx + 0x8u, c.edx);  // 0011A4EB mov [ecx+0x08], edx
    c.esp = c.esp + 0x18u;  // 0011A4EE add esp, 0x18
    return Ret(c);  // 0011A4F1 ret
}

// ScrIface_GetVec3_620 (0011A500): a vector (preset to the undefined float) from the script interface's 0x922620, copied to the result
void ScrIface_GetVec3_620(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0011A500 sub esp, 0x0C
    c.eax = R32(c.esp + 0x18u);  // 0011A503 mov eax, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 0011A507 mov edx, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 0011A50B movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0011A513 push eax
    c.eax = R32(c.edx);  // 0011A514 mov eax, [edx]
    c.ecx = c.esp + 0x4u;  // 0011A516 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011A51A push ecx
    Push(c, c.eax);  // 0011A51B push eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0011A51C movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0011A522 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0011A528 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922620u), 0x0011A534);  // 0011A52E call [0x00922620]
    c.eax = R32(c.esp + 0x1Cu);  // 0011A534 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0xCu);  // 0011A538 mov edx, [esp+0x0C]
    c.ecx = c.eax;  // 0011A53C mov ecx, eax
    W32(c.ecx, c.edx);  // 0011A53E mov [ecx], edx
    c.edx = R32(c.esp + 0x10u);  // 0011A540 mov edx, [esp+0x10]
    W32(c.ecx + 0x4u, c.edx);  // 0011A544 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x14u);  // 0011A547 mov edx, [esp+0x14]
    W32(c.ecx + 0x8u, c.edx);  // 0011A54B mov [ecx+0x08], edx
    c.esp = c.esp + 0x18u;  // 0011A54E add esp, 0x18
    return Ret(c);  // 0011A551 ret
}

// ScrIface_Call238 (0011A5D0): the script interface's 0x922238 with two arguments
void ScrIface_Call238(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011A5D0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0011A5D4 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 0011A5D8 push eax
    Push(c, c.ecx);  // 0011A5D9 push ecx
    CallAt(c, R32(0x922238u), 0x0011A5E0);  // 0011A5DA call [0x00922238]
    c.esp = c.esp + 0x8u;  // 0011A5E0 add esp, 0x08
    return Ret(c);  // 0011A5E3 ret
}

// ScrIface_Call26C (0011A5F0): the script interface's 0x92226C with two arguments
void ScrIface_Call26C(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011A5F0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0011A5F4 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 0011A5F8 push eax
    Push(c, c.ecx);  // 0011A5F9 push ecx
    CallAt(c, R32(0x92226Cu), 0x0011A600);  // 0011A5FA call [0x0092226C]
    c.esp = c.esp + 0x8u;  // 0011A600 add esp, 0x08
    return Ret(c);  // 0011A603 ret
}

// ScrIface_GetVec3_284 (0011A610): a vector (preset to the undefined float) from the script interface's 0x922284, copied to the result
void ScrIface_GetVec3_284(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0011A610 sub esp, 0x0C
    c.eax = R32(c.esp + 0x14u);  // 0011A613 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 0011A617 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0011A61F push eax
    c.ecx = c.esp + 0x4u;  // 0011A620 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011A624 push ecx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0011A625 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0011A62B movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0011A631 movss [esp+0x10], xmm0
    CallAt(c, R32(0x922284u), 0x0011A63D);  // 0011A637 call [0x00922284]
    c.eax = R32(c.esp + 0x18u);  // 0011A63D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x8u);  // 0011A641 mov ecx, [esp+0x08]
    c.edx = c.eax;  // 0011A645 mov edx, eax
    W32(c.edx, c.ecx);  // 0011A647 mov [edx], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0011A649 mov ecx, [esp+0x0C]
    W32(c.edx + 0x4u, c.ecx);  // 0011A64D mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0011A650 mov ecx, [esp+0x10]
    W32(c.edx + 0x8u, c.ecx);  // 0011A654 mov [edx+0x08], ecx
    c.esp = c.esp + 0x14u;  // 0011A657 add esp, 0x14
    return Ret(c);  // 0011A65A ret
}

// ScrIface_CallVa2B4 (0011A730): the script interface's 0x9222B4 with three arguments and a pointer to the rest (a format)
void ScrIface_CallVa2B4(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 0011A730 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0011A734 mov edx, [esp+0x08]
    c.eax = c.esp + 0x10u;  // 0011A738 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0011A73C push eax
    c.eax = R32(c.esp + 0x8u);  // 0011A73D mov eax, [esp+0x08]
    Push(c, c.ecx);  // 0011A741 push ecx
    Push(c, c.edx);  // 0011A742 push edx
    Push(c, c.eax);  // 0011A743 push eax
    CallAt(c, R32(0x9222B4u), 0x0011A74A);  // 0011A744 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 0011A74A add esp, 0x10
    return Ret(c);  // 0011A74D ret
}

// ScrIface_NotifyName (0011A780): hashes a name (Scr_HashName) and passes it with the object's handle to the script interface (0x9221A4)
void ScrIface_NotifyName(X86Context& c) {
    Push(c, c.ecx);  // 0011A780 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0011A781 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0011A785 push eax
    c.ecx = c.esp + 0x4u;  // 0011A786 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011A78A push ecx
    CallAt(c, 0x0011D890, 0x0011A790);  // 0011A78B call 0x0011D890   <<Scr_HashName
    c.edx = R32(c.eax);  // 0011A790 mov edx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 0011A792 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 0011A796 mov ecx, [eax]
    Push(c, c.edx);  // 0011A798 push edx
    Push(c, c.ecx);  // 0011A799 push ecx
    CallAt(c, R32(0x9221A4u), 0x0011A7A0);  // 0011A79A call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 0011A7A0 add esp, 0x14
    return Ret(c);  // 0011A7A3 ret
}

// ScrIface_Call20C (0011A7B0): the script interface's 0x92220C with a handle, two arguments and a zero
void ScrIface_Call20C(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 0011A7B0 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0011A7B4 mov edx, [esp+0x08]
    c.eax = R32(c.esp + 0x4u);  // 0011A7B8 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 0011A7BC mov eax, [eax]
    Push(c, 0x0u);  // 0011A7BE push 0x00
    Push(c, c.ecx);  // 0011A7C0 push ecx
    Push(c, c.edx);  // 0011A7C1 push edx
    Push(c, c.eax);  // 0011A7C2 push eax
    CallAt(c, R32(0x92220Cu), 0x0011A7C9);  // 0011A7C3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0011A7C9 add esp, 0x10
    return Ret(c);  // 0011A7CC ret
}

// ScrIface_Test214 (0011A860): 1 when the script interface's 0x922214 returns non zero for the handle
void ScrIface_Test214(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011A860 mov eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 0011A864 mov ecx, [eax]
    Push(c, c.ecx);  // 0011A866 push ecx
    CallAt(c, R32(0x922214u), 0x0011A86D);  // 0011A867 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0011A86D add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0011A872 setnz al
    return Ret(c);  // 0011A875 ret
}

// ScrString_FromCall458CE0 (0011A880): a script string filled by 0x458CE0 from two arguments, copied to the result
void ScrString_FromCall458CE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A880 push 0xFFFFFFFF
    Push(c, 0x33DD41u);  // 0011A882 push 0x33DD41
    c.eax = R32(c.fs_base);  // 0011A887 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A88D push eax
    W32(c.fs_base, c.esp);  // 0011A88E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A895 sub esp, 0x08
    Push(c, c.esi);  // 0011A898 push esi
    Push(c, 0x0u);  // 0011A899 push 0x00
    c.ecx = c.esp + 0x8u;  // 0011A89B lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, 0x0u);  // 0011A89F mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D5D0, 0x0011A8AC);  // 0011A8A7 call 0x0011D5D0   <<ScriptString_FromRep
    c.eax = c.esp + 0x24u;  // 0011A8AC lea eax, [esp+0x24]
    Push(c, c.eax);  // 0011A8B0 push eax
    c.ecx = c.esp + 0x24u;  // 0011A8B1 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0011A8B5 push ecx
    c.edx = c.esp + 0xCu;  // 0011A8B6 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0011A8BA push edx
    W32(c.esp + 0x20u, 0x1u);  // 0011A8BB mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x00458CE0, 0x0011A8C8);  // 0011A8C3 call 0x00458CE0
    c.esi = R32(c.esp + 0x28u);  // 0011A8C8 mov esi, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 0011A8CC add esp, 0x0C
    c.eax = c.esp + 0x4u;  // 0011A8CF lea eax, [esp+0x04]
    Push(c, c.eax);  // 0011A8D3 push eax
    c.ecx = c.esi;  // 0011A8D4 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0011A8DB);  // 0011A8D6 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x4u;  // 0011A8DB lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, 0x1u);  // 0011A8DF mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A8E7 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A8F1);  // 0011A8EC call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A8F1 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A8F5 mov eax, esi
    c.esi = Pop(c);  // 0011A8F7 pop esi
    W32(c.fs_base, c.ecx);  // 0011A8F8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A8FF add esp, 0x14
    return Ret(c);  // 0011A902 ret
}

// AnimWadAnim_DeletingDtor (0011AA70): anim_wad::Anim's destructor (0x11A9B0), freed when the flag asks
void AnimWadAnim_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011AA70 push esi
    c.esi = c.ecx;  // 0011AA71 mov esi, ecx
    CallAt(c, 0x0011A9B0, 0x0011AA78);  // 0011AA73 call 0x0011A9B0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011AA7D jz 0x0011AA88
        Push(c, c.esi);  // 0011AA7F push esi
        CallAt(c, 0x002F5E10, 0x0011AA85);  // 0011AA80 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011AA85 add esp, 0x04
    }
    c.eax = c.esi;  // 0011AA88 mov eax, esi
    c.esi = Pop(c);  // 0011AA8A pop esi
    return Ret(c, 0x4);  // 0011AA8B ret 0x04
}

// AnimWadLevel_DeletingDtor (0011AD10): anim_wad::Level's destructor (0x11AB50), freed when the flag asks
void AnimWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011AD10 push esi
    c.esi = c.ecx;  // 0011AD11 mov esi, ecx
    CallAt(c, 0x0011AB50, 0x0011AD18);  // 0011AD13 call 0x0011AB50
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011AD1D jz 0x0011AD28
        Push(c, c.esi);  // 0011AD1F push esi
        CallAt(c, 0x002F5E10, 0x0011AD25);  // 0011AD20 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011AD25 add esp, 0x04
    }
    c.eax = c.esi;  // 0011AD28 mov eax, esi
    c.esi = Pop(c);  // 0011AD2A pop esi
    return Ret(c, 0x4);  // 0011AD2B ret 0x04
}

// UtilWadLevel_DeletingDtor (0011B0F0): util_wad::Level's destructor (0x11AD40), freed when the flag asks
void UtilWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011B0F0 push esi
    c.esi = c.ecx;  // 0011B0F1 mov esi, ecx
    CallAt(c, 0x0011AD40, 0x0011B0F8);  // 0011B0F3 call 0x0011AD40
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011B0FD jz 0x0011B108
        Push(c, c.esi);  // 0011B0FF push esi
        CallAt(c, 0x002F5E10, 0x0011B105);  // 0011B100 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B105 add esp, 0x04
    }
    c.eax = c.esi;  // 0011B108 mov eax, esi
    c.esi = Pop(c);  // 0011B10A pop esi
    return Ret(c, 0x4);  // 0011B10B ret 0x04
}

// ScrObj_GetVec3_AF8 (0011B240): a vector from the object's handle through the script interface (0x922AF8), copied to the result
void ScrObj_GetVec3_AF8(X86Context& c) {
    c.eax = R32(c.ecx);  // 0011B240 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 0011B242 sub esp, 0x0C
    Push(c, c.esi);  // 0011B245 push esi
    Push(c, c.eax);  // 0011B246 push eax
    c.ecx = c.esp + 0x8u;  // 0011B247 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011B24B push ecx
    CallAt(c, R32(0x922AF8u), 0x0011B252);  // 0011B24C call [0x00922AF8]
    c.esi = R32(c.eax);  // 0011B252 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 0011B254 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 0011B258 mov edx, ecx
    W32(c.edx, c.esi);  // 0011B25A mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 0011B25C mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0011B25F mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 0011B262 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0011B265 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 0011B268 mov [edx+0x08], eax
    c.eax = c.ecx;  // 0011B26B mov eax, ecx
    c.esi = Pop(c);  // 0011B26D pop esi
    c.esp = c.esp + 0xCu;  // 0011B26E add esp, 0x0C
    return Ret(c, 0x4);  // 0011B271 ret 0x04
}

// ScrObj_GetField_AECB47FD (0011B280): the object's field 0xAECB47FD through the script interface (0x922980)
void ScrObj_GetField_AECB47FD(X86Context& c) {
    c.eax = R32(c.ecx);  // 0011B280 mov eax, [ecx]
    Push(c, 0xAECB47FDu);  // 0011B282 push 0xAECB47FD
    Push(c, c.eax);  // 0011B287 push eax
    CallAt(c, R32(0x922980u), 0x0011B28E);  // 0011B288 call [0x00922980]
    c.ecx = R32(c.esp + 0xCu);  // 0011B28E mov ecx, [esp+0x0C]
    W32(c.ecx, c.eax);  // 0011B292 mov [ecx], eax
    c.esp = c.esp + 0x8u;  // 0011B294 add esp, 0x08
    c.eax = c.ecx;  // 0011B297 mov eax, ecx
    return Ret(c, 0x4);  // 0011B299 ret 0x04
}

// ScrObj_SetString_C1C (0011B2A0): passes a copy of a script string with the object's handle to the script interface (0x922C1C)
void ScrObj_SetString_C1C(X86Context& c) {
    Push(c, c.ecx);  // 0011B2A0 push ecx
    Push(c, c.esi);  // 0011B2A1 push esi
    Push(c, c.edi);  // 0011B2A2 push edi
    c.edi = R32(c.esp + 0x10u);  // 0011B2A3 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 0011B2A7 push ecx
    c.esi = c.ecx;  // 0011B2A8 mov esi, ecx
    c.ecx = c.esp;  // 0011B2AA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0011B2AC mov [esp+0x0C], esp
    Push(c, c.edi);  // 0011B2B0 push edi
    CallAt(c, 0x0011D5E0, 0x0011B2B6);  // 0011B2B1 call 0x0011D5E0   <<ScriptString_Copy
    c.eax = R32(c.esi);  // 0011B2B6 mov eax, [esi]
    Push(c, c.eax);  // 0011B2B8 push eax
    CallAt(c, R32(0x922C1Cu), 0x0011B2BF);  // 0011B2B9 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0011B2BF add esp, 0x08
    c.eax = c.edi;  // 0011B2C2 mov eax, edi
    c.edi = Pop(c);  // 0011B2C4 pop edi
    c.esi = Pop(c);  // 0011B2C5 pop esi
    c.ecx = Pop(c);  // 0011B2C6 pop ecx
    return Ret(c, 0x4);  // 0011B2C7 ret 0x04
}

// ScrIface_GetVec3_280 (0011B340): a vector (preset to the undefined float) from the script interface's 0x922280, copied to the result
void ScrIface_GetVec3_280(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0011B340 sub esp, 0x0C
    c.eax = R32(c.esp + 0x14u);  // 0011B343 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 0011B347 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0011B34F push eax
    c.ecx = c.esp + 0x4u;  // 0011B350 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0011B354 push ecx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0011B355 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0011B35B movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0011B361 movss [esp+0x10], xmm0
    CallAt(c, R32(0x922280u), 0x0011B36D);  // 0011B367 call [0x00922280]
    c.eax = R32(c.esp + 0x18u);  // 0011B36D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x8u);  // 0011B371 mov ecx, [esp+0x08]
    c.edx = c.eax;  // 0011B375 mov edx, eax
    W32(c.edx, c.ecx);  // 0011B377 mov [edx], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0011B379 mov ecx, [esp+0x0C]
    W32(c.edx + 0x4u, c.ecx);  // 0011B37D mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0011B380 mov ecx, [esp+0x10]
    W32(c.edx + 0x8u, c.ecx);  // 0011B384 mov [edx+0x08], ecx
    c.esp = c.esp + 0x14u;  // 0011B387 add esp, 0x14
    return Ret(c);  // 0011B38A ret
}

// ScrIface_GetVec3_328 (0011B390): a vector from the script interface's 0x922328, copied to the result
void ScrIface_GetVec3_328(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011B390 mov eax, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 0011B394 sub esp, 0x0C
    Push(c, c.esi);  // 0011B397 push esi
    Push(c, c.eax);  // 0011B398 push eax
    c.ecx = c.esp + 0x8u;  // 0011B399 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011B39D push ecx
    CallAt(c, R32(0x922328u), 0x0011B3A4);  // 0011B39E call [0x00922328]
    c.esi = R32(c.eax);  // 0011B3A4 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1Cu);  // 0011B3A6 mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 0011B3AA mov edx, ecx
    W32(c.edx, c.esi);  // 0011B3AC mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 0011B3AE mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0011B3B1 mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 0011B3B4 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0011B3B7 add esp, 0x08
    W32(c.edx + 0x8u, c.eax);  // 0011B3BA mov [edx+0x08], eax
    c.eax = c.ecx;  // 0011B3BD mov eax, ecx
    c.esi = Pop(c);  // 0011B3BF pop esi
    c.esp = c.esp + 0xCu;  // 0011B3C0 add esp, 0x0C
    return Ret(c);  // 0011B3C3 ret
}

// ScrIface_CallString3B8 (0011B3D0): the script interface's 0x9223B8 with three arguments and a script string, which it then releases
void ScrIface_CallString3B8(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0011B3D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0011B3D6 push 0xFFFFFFFF
    Push(c, 0x343118u);  // 0011B3D8 push 0x343118
    Push(c, c.eax);  // 0011B3DD push eax
    W32(c.fs_base, c.esp);  // 0011B3DE mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x1Cu);  // 0011B3E5 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x14u);  // 0011B3E9 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0011B3ED push eax
    c.eax = R32(c.esp + 0x14u);  // 0011B3EE mov eax, [esp+0x14]
    c.ecx = c.esp + 0x1Cu;  // 0011B3F2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0011B3F6 push ecx
    Push(c, c.edx);  // 0011B3F7 push edx
    Push(c, c.eax);  // 0011B3F8 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0011B3F9 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9223B8u), 0x0011B407);  // 0011B401 call [0x009223B8]
    c.esp = c.esp + 0x10u;  // 0011B407 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0011B40A lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0011B40E mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0011B41B);  // 0011B416 call 0x0011D640
    c.ecx = R32(c.esp);  // 0011B41B mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0011B41E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0011B425 add esp, 0x0C
    return Ret(c);  // 0011B428 ret
}

// ScrIface_CallVec3_49C (0011B430): the script interface's 0x92249C with a vector's three values
void ScrIface_CallVec3_49C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011B430 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0011B434 mov ecx, [eax+0x08]
    c.edx = R32(c.eax + 0x4u);  // 0011B437 mov edx, [eax+0x04]
    c.eax = R32(c.eax);  // 0011B43A mov eax, [eax]
    Push(c, c.ecx);  // 0011B43C push ecx
    Push(c, c.edx);  // 0011B43D push edx
    Push(c, c.eax);  // 0011B43E push eax
    CallAt(c, R32(0x92249Cu), 0x0011B445);  // 0011B43F call [0x0092249C]
    c.esp = c.esp + 0xCu;  // 0011B445 add esp, 0x0C
    return Ret(c);  // 0011B448 ret
}

// ScrIface_Call4A4Notify (0011B450): the script interface's 0x9224A4 with a handle and 0, then 0x11E780 with the handle
void ScrIface_Call4A4Notify(X86Context& c) {
    Push(c, c.esi);  // 0011B450 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011B451 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 0011B455 push 0x00
    Push(c, c.esi);  // 0011B457 push esi
    CallAt(c, R32(0x9224A4u), 0x0011B45E);  // 0011B458 call [0x009224A4]
    Push(c, c.esi);  // 0011B45E push esi
    CallAt(c, 0x0011E780, 0x0011B464);  // 0011B45F call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0011B464 add esp, 0x0C
    c.esi = Pop(c);  // 0011B467 pop esi
    return Ret(c);  // 0011B468 ret
}

// ScrIface_Call20C_Zero (0011B4B0): the script interface's 0x92220C with a handle, an argument and two zeros
void ScrIface_Call20C_Zero(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 0011B4B0 mov ecx, [esp+0x08]
    c.eax = R32(c.esp + 0x4u);  // 0011B4B4 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 0011B4B8 mov eax, [eax]
    Push(c, 0x0u);  // 0011B4BA push 0x00
    Push(c, 0x0u);  // 0011B4BC push 0x00
    Push(c, c.ecx);  // 0011B4BE push ecx
    Push(c, c.eax);  // 0011B4BF push eax
    CallAt(c, R32(0x92220Cu), 0x0011B4C6);  // 0011B4C0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0011B4C6 add esp, 0x10
    return Ret(c);  // 0011B4C9 ret
}

// Wad_Thunk4B1DA0 (0011B540): tail jump to 0x4B1DA0
void Wad_Thunk4B1DA0(X86Context& c) {
    return Jump(c, 0x004B1DA0);  // 0011B540 jmp 0x004B1DA0
}

// OranWadLevel_DeletingDtor (0011B550): oran_wad::Level's destructor (0x11B570), freed when the flag asks
void OranWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011B550 push esi
    c.esi = c.ecx;  // 0011B551 mov esi, ecx
    CallAt(c, 0x0011B570, 0x0011B558);  // 0011B553 call 0x0011B570
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011B55D jz 0x0011B568
        Push(c, c.esi);  // 0011B55F push esi
        CallAt(c, 0x002F5E10, 0x0011B565);  // 0011B560 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B565 add esp, 0x04
    }
    c.eax = c.esi;  // 0011B568 mov eax, esi
    c.esi = Pop(c);  // 0011B56A pop esi
    return Ret(c, 0x4);  // 0011B56B ret 0x04
}

// ScrObj_SetField_FEFDB41B (0011B7D0): sets the object's field 0xFEFDB41B through the script interface (0x92297C)
void ScrObj_SetField_FEFDB41B(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011B7D0 mov ecx, [ecx]
    Push(c, c.esi);  // 0011B7D2 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011B7D3 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011B7D7 mov eax, [esi]
    Push(c, c.eax);  // 0011B7D9 push eax
    Push(c, 0xFEFDB41Bu);  // 0011B7DA push 0xFEFDB41B
    Push(c, c.ecx);  // 0011B7DF push ecx
    CallAt(c, R32(0x92297Cu), 0x0011B7E6);  // 0011B7E0 call [0x0092297C]
    c.esp = c.esp + 0xCu;  // 0011B7E6 add esp, 0x0C
    c.eax = c.esi;  // 0011B7E9 mov eax, esi
    c.esi = Pop(c);  // 0011B7EB pop esi
    return Ret(c, 0x4);  // 0011B7EC ret 0x04
}

// ScrObj_GetField_FEFDB41B (0011B7F0): the object's field 0xFEFDB41B through the script interface (0x922980)
void ScrObj_GetField_FEFDB41B(X86Context& c) {
    c.eax = R32(c.ecx);  // 0011B7F0 mov eax, [ecx]
    Push(c, 0xFEFDB41Bu);  // 0011B7F2 push 0xFEFDB41B
    Push(c, c.eax);  // 0011B7F7 push eax
    CallAt(c, R32(0x922980u), 0x0011B7FE);  // 0011B7F8 call [0x00922980]
    c.ecx = R32(c.esp + 0xCu);  // 0011B7FE mov ecx, [esp+0x0C]
    W32(c.ecx, c.eax);  // 0011B802 mov [ecx], eax
    c.esp = c.esp + 0x8u;  // 0011B804 add esp, 0x08
    c.eax = c.ecx;  // 0011B807 mov eax, ecx
    return Ret(c, 0x4);  // 0011B809 ret 0x04
}

// ScrObj_SetHandle_D94 (0011B810): passes a handle with the object's handle to the script interface (0x922D94)
void ScrObj_SetHandle_D94(X86Context& c) {
    c.ecx = R32(c.ecx);  // 0011B810 mov ecx, [ecx]
    Push(c, c.esi);  // 0011B812 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011B813 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0011B817 mov eax, [esi]
    Push(c, c.eax);  // 0011B819 push eax
    Push(c, c.ecx);  // 0011B81A push ecx
    CallAt(c, R32(0x922D94u), 0x0011B821);  // 0011B81B call [0x00922D94]
    c.esp = c.esp + 0x8u;  // 0011B821 add esp, 0x08
    c.eax = c.esi;  // 0011B824 mov eax, esi
    c.esi = Pop(c);  // 0011B826 pop esi
    return Ret(c, 0x4);  // 0011B827 ret 0x04
}

// TunisiaWadLevel_DeletingDtor (0011B870): tunisia_wad::Level's destructor (0x11B890), freed when the flag asks
void TunisiaWadLevel_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0011B870 push esi
    c.esi = c.ecx;  // 0011B871 mov esi, ecx
    CallAt(c, 0x0011B890, 0x0011B878);  // 0011B873 call 0x0011B890
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0011B87D jz 0x0011B888
        Push(c, c.esi);  // 0011B87F push esi
        CallAt(c, 0x002F5E10, 0x0011B885);  // 0011B880 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B885 add esp, 0x04
    }
    c.eax = c.esi;  // 0011B888 mov eax, esi
    c.esi = Pop(c);  // 0011B88A pop esi
    return Ret(c, 0x4);  // 0011B88B ret 0x04
}

// TunisiaWadLevel_Dtor (0011B890): tunisia_wad::Level's destructor: frees its eight script buffers, then util_wad::Level's (0x11AD40)
void TunisiaWadLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011B890 push 0xFFFFFFFF
    Push(c, 0x345E0Au);  // 0011B892 push 0x345E0A
    c.eax = R32(c.fs_base);  // 0011B897 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011B89D push eax
    W32(c.fs_base, c.esp);  // 0011B89E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011B8A5 push ecx
    Push(c, c.esi);  // 0011B8A6 push esi
    c.esi = c.ecx;  // 0011B8A7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011B8A9 mov [esp+0x04], esi
    W32(c.esi, 0x7FF7D4u);  // 0011B8AD mov dword ptr [esi], 0x7FF7D4
    c.eax = R32(c.esi + 0x940u);  // 0011B8B3 mov eax, [esi+0x940]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x7u);  // 0011B8BB mov dword ptr [esp+0x10], 0x07
    if (ua != 0) {  // 0011B8C3 jz 0x0011B8CE
        Push(c, c.eax);  // 0011B8C5 push eax
        CallAt(c, 0x002F5E10, 0x0011B8CB);  // 0011B8C6 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B8CB add esp, 0x04
    }
    c.eax = R32(c.esi + 0x934u);  // 0011B8CE mov eax, [esi+0x934]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x6u));  // 0011B8D6 mov byte ptr [esp+0x10], 0x06
    if (ua != 0) {  // 0011B8DB jz 0x0011B8E6
        Push(c, c.eax);  // 0011B8DD push eax
        CallAt(c, 0x002F5E10, 0x0011B8E3);  // 0011B8DE call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B8E3 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x90Cu);  // 0011B8E6 mov eax, [esi+0x90C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x5u));  // 0011B8EE mov byte ptr [esp+0x10], 0x05
    if (ua != 0) {  // 0011B8F3 jz 0x0011B8FE
        Push(c, c.eax);  // 0011B8F5 push eax
        CallAt(c, 0x002F5E10, 0x0011B8FB);  // 0011B8F6 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B8FB add esp, 0x04
    }
    c.eax = R32(c.esi + 0x8DCu);  // 0011B8FE mov eax, [esi+0x8DC]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x4u));  // 0011B906 mov byte ptr [esp+0x10], 0x04
    if (ua != 0) {  // 0011B90B jz 0x0011B916
        Push(c, c.eax);  // 0011B90D push eax
        CallAt(c, 0x002F5E10, 0x0011B913);  // 0011B90E call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B913 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x8C8u);  // 0011B916 mov eax, [esi+0x8C8]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011B91E mov byte ptr [esp+0x10], 0x03
    if (ua != 0) {  // 0011B923 jz 0x0011B92E
        Push(c, c.eax);  // 0011B925 push eax
        CallAt(c, 0x002F5E10, 0x0011B92B);  // 0011B926 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B92B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x878u);  // 0011B92E mov eax, [esi+0x878]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011B936 mov byte ptr [esp+0x10], 0x02
    if (ua != 0) {  // 0011B93B jz 0x0011B946
        Push(c, c.eax);  // 0011B93D push eax
        CallAt(c, 0x002F5E10, 0x0011B943);  // 0011B93E call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B943 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x85Cu);  // 0011B946 mov eax, [esi+0x85C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011B94E mov byte ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0011B953 jz 0x0011B95E
        Push(c, c.eax);  // 0011B955 push eax
        CallAt(c, 0x002F5E10, 0x0011B95B);  // 0011B956 call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B95B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x84Cu);  // 0011B95E mov eax, [esi+0x84C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011B966 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0011B96B jz 0x0011B976
        Push(c, c.eax);  // 0011B96D push eax
        CallAt(c, 0x002F5E10, 0x0011B973);  // 0011B96E call 0x002F5E10   <<Scr_Free
        c.esp = c.esp + 0x4u;  // 0011B973 add esp, 0x04
    }
    c.ecx = c.esi;  // 0011B976 mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011B978 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011B985);  // 0011B980 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011B985 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011B989 pop esi
    W32(c.fs_base, c.ecx);  // 0011B98A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011B991 add esp, 0x10
    return Ret(c);  // 0011B994 ret
}

// ScrObj_GetString_AB0 (0011B9A0): a script string from the object's handle through the script interface (0x922AB0), copied to the result
void ScrObj_GetString_AB0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011B9A0 push 0xFFFFFFFF
    Push(c, 0x345E61u);  // 0011B9A2 push 0x345E61
    c.eax = R32(c.fs_base);  // 0011B9A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011B9AD push eax
    W32(c.fs_base, c.esp);  // 0011B9AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011B9B5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011B9B8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011B9BF mov eax, [ecx]
    Push(c, c.esi);  // 0011B9C1 push esi
    Push(c, c.eax);  // 0011B9C2 push eax
    c.ecx = c.esp + 0xCu;  // 0011B9C3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011B9C7 push ecx
    CallAt(c, R32(0x922AB0u), 0x0011B9CE);  // 0011B9C8 call [0x00922AB0]
    c.esp = c.esp + 0x8u;  // 0011B9CE add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011B9D1 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011B9D5 push eax
    c.ecx = c.esi;  // 0011B9D6 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011B9D8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011B9E5);  // 0011B9E0 call 0x0011D5E0   <<ScriptString_Copy
    c.ecx = c.esp + 0x8u;  // 0011B9E5 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011B9E9 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011B9F1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011B9FB);  // 0011B9F6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011B9FB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011B9FF mov eax, esi
    c.esi = Pop(c);  // 0011BA01 pop esi
    W32(c.fs_base, c.ecx);  // 0011BA02 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011BA09 add esp, 0x14
    return Ret(c, 0x4);  // 0011BA0C ret 0x04
}

// ScrObj_SetHandle_D74 (0011BA10): passes a handle with the object's handle to the script interface (0x922D74)
void ScrObj_SetHandle_D74(X86Context& c) {
    Push(c, c.esi);  // 0011BA10 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011BA11 mov esi, [esp+0x08]
    c.edx = R32(c.esi);  // 0011BA15 mov edx, [esi]
    Push(c, c.ecx);  // 0011BA17 push ecx
    c.eax = c.esp;  // 0011BA18 mov eax, esp
    W32(c.eax, c.edx);  // 0011BA1A mov [eax], edx
    c.eax = R32(c.ecx);  // 0011BA1C mov eax, [ecx]
    Push(c, c.eax);  // 0011BA1E push eax
    CallAt(c, R32(0x922D74u), 0x0011BA25);  // 0011BA1F call [0x00922D74]
    c.esp = c.esp + 0x8u;  // 0011BA25 add esp, 0x08
    c.eax = c.esi;  // 0011BA28 mov eax, esi
    c.esi = Pop(c);  // 0011BA2A pop esi
    return Ret(c, 0x4);  // 0011BA2B ret 0x04
}

// ScrIface_GetVec3_524 (0011BA30): a vector (preset to the undefined float) from the script interface's 0x922524 for a handle, copied to the result
void ScrIface_GetVec3_524(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0011BA30 sub esp, 0x0C
    c.ecx = R32(c.esp + 0x14u);  // 0011BA33 mov ecx, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 0011BA37 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.ecx);  // 0011BA3F mov edx, [ecx]
    c.eax = c.esp;  // 0011BA41 lea eax, [esp]
    Push(c, c.eax);  // 0011BA44 push eax
    Push(c, c.edx);  // 0011BA45 push edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0011BA46 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0011BA4C movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0011BA52 movss [esp+0x10], xmm0
    CallAt(c, R32(0x922524u), 0x0011BA5E);  // 0011BA58 call [0x00922524]
    c.eax = R32(c.esp + 0x18u);  // 0011BA5E mov eax, [esp+0x18]
    c.edx = R32(c.esp + 0x8u);  // 0011BA62 mov edx, [esp+0x08]
    c.ecx = c.eax;  // 0011BA66 mov ecx, eax
    W32(c.ecx, c.edx);  // 0011BA68 mov [ecx], edx
    c.edx = R32(c.esp + 0xCu);  // 0011BA6A mov edx, [esp+0x0C]
    W32(c.ecx + 0x4u, c.edx);  // 0011BA6E mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x10u);  // 0011BA71 mov edx, [esp+0x10]
    W32(c.ecx + 0x8u, c.edx);  // 0011BA75 mov [ecx+0x08], edx
    c.esp = c.esp + 0x14u;  // 0011BA78 add esp, 0x14
    return Ret(c);  // 0011BA7B ret
}
}  // namespace
DECOMP_FUNC(00119AF0) { decomp::ScrObj_GetVec3_AB8(ctx); }
DECOMP_FUNC(00119B30) { decomp::ScrObj_GetVec3_AC0(ctx); }
DECOMP_FUNC(00119C50) { decomp::ScrObj_GetVec3_AF0(ctx); }
DECOMP_FUNC(00119D00) { decomp::ScrObj_GetString_B18(ctx); }
DECOMP_FUNC(00119D70) { decomp::ScrObj_SetVec3_B24(ctx); }
DECOMP_FUNC(00119EC0) { decomp::ScrObj_SetString_B54(ctx); }
DECOMP_FUNC(00119F60) { decomp::ScrObj_SetHandle_B8C(ctx); }
DECOMP_FUNC(00119FA0) { decomp::ScrObj_GetHandle_B90(ctx); }
DECOMP_FUNC(00119FC0) { decomp::ScrObj_SetVec3_BA4(ctx); }
DECOMP_FUNC(0011A140) { decomp::ScrObj_SetString_C44(ctx); }
DECOMP_FUNC(0011A1E0) { decomp::ScrObj_SetHandle_D0C(ctx); }
DECOMP_FUNC(0011A200) { decomp::ScrObj_SetHandle_D14(ctx); }
DECOMP_FUNC(0011A220) { decomp::ScrObj_SetHandle_D24(ctx); }
DECOMP_FUNC(0011A240) { decomp::ScrObj_SetString_D2C(ctx); }
DECOMP_FUNC(0011A270) { decomp::ScrObj_SetHandle_D6C(ctx); }
DECOMP_FUNC(0011A290) { decomp::ScrObj_SetHandle_DF4(ctx); }
DECOMP_FUNC(0011A2B0) { decomp::ScrIface_Free(ctx); }
DECOMP_FUNC(0011A2C0) { decomp::AeThreadFunctor_DeletingDtor(ctx); }
DECOMP_FUNC(0011A310) { decomp::ScrIface_Call1CC(ctx); }
DECOMP_FUNC(0011A340) { decomp::ScrIface_Call1D0(ctx); }
DECOMP_FUNC(0011A360) { decomp::ScrIface_Call2FC(ctx); }
DECOMP_FUNC(0011A3E0) { decomp::ScrIface_Jump4FC(ctx); }
DECOMP_FUNC(0011A400) { decomp::ScrIface_Call520(ctx); }
DECOMP_FUNC(0011A420) { decomp::ScrIface_Call52C(ctx); }
DECOMP_FUNC(0011A440) { decomp::ScrIface_Jump530(ctx); }
DECOMP_FUNC(0011A460) { decomp::ScrIface_Call5E4(ctx); }
DECOMP_FUNC(0011A4A0) { decomp::ScrIface_GetVec3_61C(ctx); }
DECOMP_FUNC(0011A500) { decomp::ScrIface_GetVec3_620(ctx); }
DECOMP_FUNC(0011A5D0) { decomp::ScrIface_Call238(ctx); }
DECOMP_FUNC(0011A5F0) { decomp::ScrIface_Call26C(ctx); }
DECOMP_FUNC(0011A610) { decomp::ScrIface_GetVec3_284(ctx); }
DECOMP_FUNC(0011A730) { decomp::ScrIface_CallVa2B4(ctx); }
DECOMP_FUNC(0011A780) { decomp::ScrIface_NotifyName(ctx); }
DECOMP_FUNC(0011A7B0) { decomp::ScrIface_Call20C(ctx); }
DECOMP_FUNC(0011A860) { decomp::ScrIface_Test214(ctx); }
DECOMP_FUNC(0011A880) { decomp::ScrString_FromCall458CE0(ctx); }
DECOMP_FUNC(0011AA70) { decomp::AnimWadAnim_DeletingDtor(ctx); }
DECOMP_FUNC(0011AD10) { decomp::AnimWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011B0F0) { decomp::UtilWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011B240) { decomp::ScrObj_GetVec3_AF8(ctx); }
DECOMP_FUNC(0011B280) { decomp::ScrObj_GetField_AECB47FD(ctx); }
DECOMP_FUNC(0011B2A0) { decomp::ScrObj_SetString_C1C(ctx); }
DECOMP_FUNC(0011B340) { decomp::ScrIface_GetVec3_280(ctx); }
DECOMP_FUNC(0011B390) { decomp::ScrIface_GetVec3_328(ctx); }
DECOMP_FUNC(0011B3D0) { decomp::ScrIface_CallString3B8(ctx); }
DECOMP_FUNC(0011B430) { decomp::ScrIface_CallVec3_49C(ctx); }
DECOMP_FUNC(0011B450) { decomp::ScrIface_Call4A4Notify(ctx); }
DECOMP_FUNC(0011B4B0) { decomp::ScrIface_Call20C_Zero(ctx); }
DECOMP_FUNC(0011B540) { decomp::Wad_Thunk4B1DA0(ctx); }
DECOMP_FUNC(0011B550) { decomp::OranWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011B7D0) { decomp::ScrObj_SetField_FEFDB41B(ctx); }
DECOMP_FUNC(0011B7F0) { decomp::ScrObj_GetField_FEFDB41B(ctx); }
DECOMP_FUNC(0011B810) { decomp::ScrObj_SetHandle_D94(ctx); }
DECOMP_FUNC(0011B870) { decomp::TunisiaWadLevel_DeletingDtor(ctx); }
DECOMP_FUNC(0011B890) { decomp::TunisiaWadLevel_Dtor(ctx); }
DECOMP_FUNC(0011B9A0) { decomp::ScrObj_GetString_AB0(ctx); }
DECOMP_FUNC(0011BA10) { decomp::ScrObj_SetHandle_D74(ctx); }
DECOMP_FUNC(0011BA30) { decomp::ScrIface_GetVec3_524(ctx); }

// ---- a1 round 8 ----
// Agent 1, round 8: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// ScrClass_007fceb4_Dtor (0011B570): a script class's destructor: its arrays freed (Scr_Free), its hash map and its member object destroyed
void ScrClass_007fceb4_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011B570 push 0xFFFFFFFF
    Push(c, 0x3433FCu);  // 0011B572 push 0x3433FC
    c.eax = R32(c.fs_base);  // 0011B577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011B57D push eax
    W32(c.fs_base, c.esp);  // 0011B57E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011B585 push ecx
    Push(c, c.esi);  // 0011B586 push esi
    c.esi = c.ecx;  // 0011B587 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011B589 mov [esp+0x04], esi
    W32(c.esi, 0x7FCEB4u);  // 0011B58D mov dword ptr [esi], 0x7FCEB4
    c.eax = R32(c.esi + 0x9D8u);  // 0011B593 mov eax, [esi+0x9D8]
    ua = c.eax;
    W32(c.esp + 0x10u, 0xEu);  // 0011B59B mov dword ptr [esp+0x10], 0x0E
    if (ua != 0) {  // 0011B5A3 jz 0x0011B5AE
        Push(c, c.eax);  // 0011B5A5 push eax
        CallAt(c, 0x002F5E10, 0x0011B5AB);  // 0011B5A6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B5AB add esp, 0x04
    }
    c.eax = R32(c.esi + 0x9C0u);  // 0011B5AE mov eax, [esi+0x9C0]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0xDu));  // 0011B5B6 mov byte ptr [esp+0x10], 0x0D
    if (ua != 0) {  // 0011B5BB jz 0x0011B5C6
        Push(c, c.eax);  // 0011B5BD push eax
        CallAt(c, 0x002F5E10, 0x0011B5C3);  // 0011B5BE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B5C3 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x9ACu);  // 0011B5C6 mov eax, [esi+0x9AC]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0xCu));  // 0011B5CE mov byte ptr [esp+0x10], 0x0C
    if (ua != 0) {  // 0011B5D3 jz 0x0011B5DE
        Push(c, c.eax);  // 0011B5D5 push eax
        CallAt(c, 0x002F5E10, 0x0011B5DB);  // 0011B5D6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B5DB add esp, 0x04
    }
    c.eax = R32(c.esi + 0x99Cu);  // 0011B5DE mov eax, [esi+0x99C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0xBu));  // 0011B5E6 mov byte ptr [esp+0x10], 0x0B
    if (ua != 0) {  // 0011B5EB jz 0x0011B5F6
        Push(c, c.eax);  // 0011B5ED push eax
        CallAt(c, 0x002F5E10, 0x0011B5F3);  // 0011B5EE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B5F3 add esp, 0x04
    }
    Push(c, c.ebx);  // 0011B5F6 push ebx
    Push(c, c.edi);  // 0011B5F7 push edi
    c.edi = R32(c.esi + 0x974u);  // 0011B5F8 mov edi, [esi+0x974]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0xAu));  // 0011B600 mov byte ptr [esp+0x18], 0x0A
    if (ua == 0) goto loc_0011B63C;  // 0011B605 jz 0x0011B63C
    c.eax = R32(c.esi + 0x97Cu);  // 0011B607 mov eax, [esi+0x97C]
    c.eax = c.eax + c.eax * 2;  // 0011B60D lea eax, [eax+eax*2]
    c.ebx = c.edi + c.eax * 8;  // 0011B610 lea ebx, [edi+eax*8]
    if (c.edi == c.ebx) goto loc_0011B62D;  // 0011B615 jz 0x0011B62D
loc_0011B617:
    c.eax = R32(c.edi);  // 0011B617 mov eax, [edi]
    if (c.eax != 0) {  // 0011B61B jz 0x0011B626
        Push(c, c.eax);  // 0011B61D push eax
        CallAt(c, 0x002F5E10, 0x0011B623);  // 0011B61E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B623 add esp, 0x04
    }
    c.edi = c.edi + 0x18u;  // 0011B626 add edi, 0x18
    if (c.edi != c.ebx) goto loc_0011B617;  // 0011B62B jnz 0x0011B617
loc_0011B62D:
    c.ecx = R32(c.esi + 0x974u);  // 0011B62D mov ecx, [esi+0x974]
    Push(c, c.ecx);  // 0011B633 push ecx
    CallAt(c, 0x002F5E10, 0x0011B639);  // 0011B634 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011B639 add esp, 0x04
loc_0011B63C:
    c.eax = R32(c.esi + 0x93Cu);  // 0011B63C mov eax, [esi+0x93C]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x9u));  // 0011B644 mov byte ptr [esp+0x18], 0x09
    if (ua != 0) {  // 0011B649 jz 0x0011B654
        Push(c, c.eax);  // 0011B64B push eax
        CallAt(c, 0x002F5E10, 0x0011B651);  // 0011B64C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B651 add esp, 0x04
    }
    c.edi = R32(c.esi + 0x930u);  // 0011B654 mov edi, [esi+0x930]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x8u));  // 0011B65C mov byte ptr [esp+0x18], 0x08
    if (ua == 0) goto loc_0011B698;  // 0011B661 jz 0x0011B698
    c.eax = R32(c.esi + 0x938u);  // 0011B663 mov eax, [esi+0x938]
    c.edx = c.eax + c.eax * 2;  // 0011B669 lea edx, [eax+eax*2]
    c.ebx = c.edi + c.edx * 8;  // 0011B66C lea ebx, [edi+edx*8]
    if (c.edi == c.ebx) goto loc_0011B689;  // 0011B671 jz 0x0011B689
loc_0011B673:
    c.eax = R32(c.edi);  // 0011B673 mov eax, [edi]
    if (c.eax != 0) {  // 0011B677 jz 0x0011B682
        Push(c, c.eax);  // 0011B679 push eax
        CallAt(c, 0x002F5E10, 0x0011B67F);  // 0011B67A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B67F add esp, 0x04
    }
    c.edi = c.edi + 0x18u;  // 0011B682 add edi, 0x18
    if (c.edi != c.ebx) goto loc_0011B673;  // 0011B687 jnz 0x0011B673
loc_0011B689:
    c.eax = R32(c.esi + 0x930u);  // 0011B689 mov eax, [esi+0x930]
    Push(c, c.eax);  // 0011B68F push eax
    CallAt(c, 0x002F5E10, 0x0011B695);  // 0011B690 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011B695 add esp, 0x04
loc_0011B698:
    c.eax = R32(c.esi + 0x908u);  // 0011B698 mov eax, [esi+0x908]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x7u));  // 0011B6A0 mov byte ptr [esp+0x18], 0x07
    if (ua != 0) {  // 0011B6A5 jz 0x0011B6B0
        Push(c, c.eax);  // 0011B6A7 push eax
        CallAt(c, 0x002F5E10, 0x0011B6AD);  // 0011B6A8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B6AD add esp, 0x04
    }
    c.eax = R32(c.esi + 0x8F4u);  // 0011B6B0 mov eax, [esi+0x8F4]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x6u));  // 0011B6B8 mov byte ptr [esp+0x18], 0x06
    if (ua != 0) {  // 0011B6BD jz 0x0011B6C8
        Push(c, c.eax);  // 0011B6BF push eax
        CallAt(c, 0x002F5E10, 0x0011B6C5);  // 0011B6C0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B6C5 add esp, 0x04
    }
    c.edi = R32(c.esi + 0x8E4u);  // 0011B6C8 mov edi, [esi+0x8E4]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x5u));  // 0011B6D0 mov byte ptr [esp+0x18], 0x05
    if (ua == 0) goto loc_0011B70C;  // 0011B6D5 jz 0x0011B70C
    c.eax = R32(c.esi + 0x8ECu);  // 0011B6D7 mov eax, [esi+0x8EC]
    c.ecx = c.eax + c.eax * 2;  // 0011B6DD lea ecx, [eax+eax*2]
    c.ebx = c.edi + c.ecx * 8;  // 0011B6E0 lea ebx, [edi+ecx*8]
    if (c.edi == c.ebx) goto loc_0011B6FD;  // 0011B6E5 jz 0x0011B6FD
loc_0011B6E7:
    c.eax = R32(c.edi);  // 0011B6E7 mov eax, [edi]
    if (c.eax != 0) {  // 0011B6EB jz 0x0011B6F6
        Push(c, c.eax);  // 0011B6ED push eax
        CallAt(c, 0x002F5E10, 0x0011B6F3);  // 0011B6EE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B6F3 add esp, 0x04
    }
    c.edi = c.edi + 0x18u;  // 0011B6F6 add edi, 0x18
    if (c.edi != c.ebx) goto loc_0011B6E7;  // 0011B6FB jnz 0x0011B6E7
loc_0011B6FD:
    c.edx = R32(c.esi + 0x8E4u);  // 0011B6FD mov edx, [esi+0x8E4]
    Push(c, c.edx);  // 0011B703 push edx
    CallAt(c, 0x002F5E10, 0x0011B709);  // 0011B704 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011B709 add esp, 0x04
loc_0011B70C:
    c.eax = R32(c.esi + 0x8D8u);  // 0011B70C mov eax, [esi+0x8D8]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x4u));  // 0011B714 mov byte ptr [esp+0x18], 0x04
    if (ua != 0) {  // 0011B719 jz 0x0011B724
        Push(c, c.eax);  // 0011B71B push eax
        CallAt(c, 0x002F5E10, 0x0011B721);  // 0011B71C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B721 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x8C8u);  // 0011B724 mov eax, [esi+0x8C8]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x3u));  // 0011B72C mov byte ptr [esp+0x18], 0x03
    if (ua != 0) {  // 0011B731 jz 0x0011B73C
        Push(c, c.eax);  // 0011B733 push eax
        CallAt(c, 0x002F5E10, 0x0011B739);  // 0011B734 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B739 add esp, 0x04
    }
    c.edi = R32(c.esi + 0x8A0u);  // 0011B73C mov edi, [esi+0x8A0]
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 0011B744 mov byte ptr [esp+0x18], 0x02
    if (ua == 0) goto loc_0011B785;  // 0011B749 jz 0x0011B785
    c.eax = R32(c.esi + 0x8A8u);  // 0011B74B mov eax, [esi+0x8A8]
    c.eax = c.eax + c.eax * 2;  // 0011B751 lea eax, [eax+eax*2]
    c.ebx = c.edi + c.eax * 8;  // 0011B754 lea ebx, [edi+eax*8]
    if (c.edi == c.ebx) goto loc_0011B776;  // 0011B759 jz 0x0011B776
    goto loc_0011B760;  // 0011B75B jmp 0x0011B760
loc_0011B760:
    c.eax = R32(c.edi);  // 0011B760 mov eax, [edi]
    if (c.eax != 0) {  // 0011B764 jz 0x0011B76F
        Push(c, c.eax);  // 0011B766 push eax
        CallAt(c, 0x002F5E10, 0x0011B76C);  // 0011B767 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B76C add esp, 0x04
    }
    c.edi = c.edi + 0x18u;  // 0011B76F add edi, 0x18
    if (c.edi != c.ebx) goto loc_0011B760;  // 0011B774 jnz 0x0011B760
loc_0011B776:
    c.ecx = R32(c.esi + 0x8A0u);  // 0011B776 mov ecx, [esi+0x8A0]
    Push(c, c.ecx);  // 0011B77C push ecx
    CallAt(c, 0x002F5E10, 0x0011B782);  // 0011B77D call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011B782 add esp, 0x04
loc_0011B785:
    c.ecx = c.esi + 0x860u;  // 0011B785 lea ecx, [esi+0x860]
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 0011B78B mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x004B1DA0, 0x0011B795);  // 0011B790 call 0x004B1DA0
    c.eax = R32(c.esi + 0x840u);  // 0011B795 mov eax, [esi+0x840]
    ua = c.eax;
    c.edi = Pop(c);  // 0011B79D pop edi
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011B79E mov byte ptr [esp+0x14], 0x00
    c.ebx = Pop(c);  // 0011B7A3 pop ebx
    if (ua != 0) {  // 0011B7A4 jz 0x0011B7AF
        Push(c, c.eax);  // 0011B7A6 push eax
        CallAt(c, 0x002F5E10, 0x0011B7AC);  // 0011B7A7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B7AC add esp, 0x04
    }
    c.ecx = c.esi;  // 0011B7AF mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011B7B1 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011B7BE);  // 0011B7B9 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011B7BE mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011B7C2 pop esi
    W32(c.fs_base, c.ecx);  // 0011B7C3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011B7CA add esp, 0x10
    return Ret(c);  // 0011B7CD ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(0011B570) { decomp::ScrClass_007fceb4_Dtor(ctx); }
