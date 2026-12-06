// The NGL renderer's matrices: the orthographic, off-centre, viewport, screen-to-clip and target-scale matrices, a
// mesh node's world matrix (its scale taken out), its cached world inverse and its view depth, the camera matrix and
// the viewport set on the current scene, and a colour packed from four floats.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A matrix is four rows of four floats (0x40 bytes). The current scene is at 0x0090259c: +0x150 its view matrix,
// +0x2f8 its render target (+0x10 and +0x14 the width and height, +0x28 bit 2 the back buffer).
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kScene = 0x0090259C;  // the current scene
constexpr uint32_t kOne = 0x0083EB20;    // 1.0f
constexpr uint32_t kHalf = 0x0083EB24;   // 0.5f

struct Vec4 {
    float v[4];
};

// a row of the matrix at `out`
void Row(uint32_t out, uint32_t row, float a, float b, float c, float d) {
    at<float>(out, row * 16 + 0) = a;
    at<float>(out, row * 16 + 4) = b;
    at<float>(out, row * 16 + 8) = c;
    at<float>(out, row * 16 + 12) = d;
}
void Row(uint32_t out, uint32_t row, const Vec4& r) { Row(out, row, r.v[0], r.v[1], r.v[2], r.v[3]); }

Vec4 Load(uint32_t addr) {
    Vec4 r;
    for (int i = 0; i < 4; i++) r.v[i] = at<float>(addr, i * 4);
    return r;
}

// a row times one value (mulps with a splat), and two rows added (addps)
Vec4 Mul(const Vec4& a, float s) {
    Vec4 r;
    for (int i = 0; i < 4; i++) r.v[i] = a.v[i] * s;
    return r;
}
Vec4 Add(const Vec4& a, const Vec4& b) {
    Vec4 r;
    for (int i = 0; i < 4; i++) r.v[i] = a.v[i] + b.v[i];
    return r;
}

// a render target's width or height as the game reads it: an unsigned value through the x87 (fild, 2^32 added when
// it reads negative), the result as a float
double TargetSize(uint32_t value) {
    double d = double(int32_t(value));
    if (int32_t(value) < 0) d = X87(d + double(g(0x0083EB2C)));
    return d;
}

// a rigid transform's inverse into `dst`: rows 0..2 the 3x3 transposed (each w the z row's value, as the game's
// shuffles leave it), row 3 the translation negated (xor the sign mask at `mask`) times them
void RigidInverse(const uint32_t world[16], uint32_t mask, uint32_t dst) {
    auto f = [&](int i) { return std::bit_cast<float>(world[i]); };
    const Vec4 r0 = {{f(0), f(4), f(8), f(8)}};
    const Vec4 r1 = {{f(1), f(5), f(9), f(9)}};
    const Vec4 r2 = {{f(2), f(6), f(10), f(10)}};
    Vec4 n;
    for (int i = 0; i < 4; i++) n.v[i] = std::bit_cast<float>(world[12 + i] ^ title_global<uint32_t>(mask + i * 4));
    const Vec4 c = Mul(r2, n.v[2]);
    const Vec4 b = Mul(r1, n.v[1]);
    const Vec4 t = Add(Add(Mul(r0, n.v[0]), b), c);
    Row(dst, 0, r0);
    Row(dst, 1, r1);
    Row(dst, 2, r2);
    Row(dst, 3, t);
}

// a value clamped to -1 (0x0083eb34) .. 1 as the game compares (a NaN kept)
float ClampUnit(float v) {
    if (g(0x0083EB34) > v) return g(0x0083EB34);
    return v > g(kOne) ? g(kOne) : v;
}

// the current scene's target size as floats: the back buffer's from nglGetScreenWidth and nglGetScreenHeight
// (0x64640, 0x64650), any other's from its fields through the x87
void SceneTargetSize(float& w, float& h) {
    const uint32_t target = at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8);
    if (at<uint8_t>(target, 0x28) & 4) {
        w = float(int32_t(Call(0x00064640, {})));
        h = float(int32_t(Call(0x00064650, {})));
    } else {
        w = float(TargetSize(at<uint32_t>(target, 0x10)));
        h = float(TargetSize(at<uint32_t>(target, 0x14)));
    }
}

}  // namespace

// nglMatrixOrtho: an orthographic projection with x and y scales and the depth range near..far mapped to 0..1
uint32_t nglMatrixOrtho(uint32_t out, float x_scale, float y_scale, float near_z, float far_z) {
    const float one = g(kOne);
    const float depth = far_z - near_z;
    const float a = one / depth;
    const float an = a * near_z;
    const float b = 0.0f - an;
    Row(out, 0, x_scale, 0.0f, 0.0f, 0.0f);
    Row(out, 1, 0.0f, y_scale, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, a, 0.0f);
    Row(out, 3, 0.0f, 0.0f, b, one);
    return out;
}

// nglMatrixOrthoOffCenter: the rectangle left..right, bottom..top mapped to -1..1 (the scale 2 at 0x0083eba8)
uint32_t nglMatrixOrthoOffCenter(uint32_t out, float left, float bottom, float right, float top) {
    const float one = g(kOne);
    const float height = top - bottom;
    const float ysum = bottom + top;
    const float yoff = ysum / height;
    const float width = right - left;
    const float ty = 0.0f - yoff;
    const float xsum = left + right;
    const float xoff = xsum / width;
    const float tx = 0.0f - xoff;
    const float two = g(0x0083EBA8);
    const float sy = two / height;
    const float sx = two / width;
    Row(out, 0, sx, 0.0f, 0.0f, 0.0f);
    Row(out, 1, 0.0f, sy, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, one, 0.0f);
    Row(out, 3, tx, ty, 0.0f, one);
    return out;
}

// nglMatrixViewport: clip space onto the rectangle x0..x1, y0..y1 (y down). The game's own rows: the x scale is also
// in row 0's w and the x centre in row 3's w (not 1)
uint32_t nglMatrixViewport(uint32_t out, float x0, float y0, float x1, float y1) {
    const float half = g(kHalf);
    const float xs = x0 + x1;
    const float cx = xs * half;
    const float ys = y0 + y1;
    const float cy = ys * half;
    const float one = g(kOne);
    const float yd = y0 - y1;
    const float sy = yd * half;
    const float xd = x1 - x0;
    const float sx = xd * half;
    Row(out, 0, sx, 0.0f, 0.0f, sx);
    Row(out, 1, 0.0f, sy, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, one, 0.0f);
    Row(out, 3, cx, cy, 0.0f, cx);
    return out;
}

// nglMatrixScreenToClip: screen pixels to clip space for the current scene's target: half its size (the back buffer's
// fixed half size at 0x0083ec64 and 0x0083eed4), the offset at 0x0083eb34 (-1)
uint32_t nglMatrixScreenToClip(uint32_t out) {
    const uint32_t target = at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8);
    float hw, hh;
    if (at<uint8_t>(target, 0x28) & 4) {
        hw = g(0x0083EC64);
        hh = g(0x0083EED4);
    } else {
        hw = float(X87(TargetSize(at<uint32_t>(target, 0x10)) * double(g(kHalf))));
        hh = float(X87(TargetSize(at<uint32_t>(target, 0x14)) * double(g(kHalf))));
    }
    const float one = g(kOne);
    const float off = g(0x0083EB34);
    const float sy = one / hh;
    const float sx = one / hw;
    Row(out, 0, sx, 0.0f, 0.0f, 0.0f);
    Row(out, 1, 0.0f, sy, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, one, 0.0f);
    Row(out, 3, off, off, 0.0f, one);
    return out;
}

// nglMatrixTargetScale: a target's half size times a scale (x, y; z the offset added to both), the back buffer's
// size from nglGetScreenWidth and nglGetScreenHeight (0x64640, 0x64650). Row 2's z is 0x0083eee8
uint32_t nglMatrixTargetScale(uint32_t out, uint32_t target, uint32_t scale) {
    float w, h;
    if (at<uint8_t>(target, 0x28) & 4) {
        w = float(int32_t(Call(0x00064640, {})));
        h = float(int32_t(Call(0x00064650, {})));
    } else {
        w = float(TargetSize(at<uint32_t>(target, 0x10)));
        h = float(TargetSize(at<uint32_t>(target, 0x14)));
    }
    const float half = g(kHalf);
    float sx = at<float>(scale, 0) * w;
    float sy = at<float>(scale, 4) * h;
    sy = sy * half;
    const float ty = at<float>(scale, 8) + sy;
    sx = sx * half;
    const float tx = at<float>(scale, 8) + sx;
    Row(out, 0, sx, 0.0f, 0.0f, 0.0f);
    Row(out, 1, 0.0f, sy, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, g(0x0083EEE8), 0.0f);
    Row(out, 3, tx, ty, 0.0f, g(kOne));
    return out;
}

// nglNode_CalcWorldMatrix: a mesh node's world matrix (the node's first 0x40 bytes) into `out`; a node whose
// instance (+0x90) has bit 1 set has its scale (the instance's +0x10) divided out of rows 0..2 (the reciprocal
// refined once: (2 - r * s) * r, the 2s at 0x007b4770). Returns out
uint32_t nglNode_CalcWorldMatrix(uint32_t node, uint32_t out) {
    const uint32_t inst = at<uint32_t>(node, 0x90);
    uint32_t m[16];
    if (at<uint8_t>(inst, 0) & 2) {
        const Vec4 s = Load(inst + 0x10), two = Load(0x007B4770);
        Vec4 inv;
        for (int i = 0; i < 4; i++) {
            const float r = 1.0f / s.v[i];
            const float rs = r * s.v[i];
            const float d = two.v[i] - rs;
            inv.v[i] = d * r;
        }
        for (int row = 0; row < 3; row++) {
            const Vec4 v = Mul(Load(node + row * 16), inv.v[row]);
            for (int i = 0; i < 4; i++) m[row * 4 + i] = Bits(v.v[i]);
        }
        for (int i = 0; i < 4; i++) m[12 + i] = at<uint32_t>(node, 0x30 + i * 4);
    } else {
        for (int i = 0; i < 16; i++) m[i] = at<uint32_t>(node, i * 4);
    }
    for (int i = 0; i < 16; i++) at<uint32_t>(out, i * 4) = m[i];
    return out;
}

// nglNode_GetWorldInverse: a mesh node's world inverse into `out`, made once a frame and kept at +0x80 (0x40 bytes
// from the frame memory at 0x009025a8, 64-aligned; the sign mask 0x007b4740). Returns out
uint32_t nglNode_GetWorldInverse(uint32_t node, uint32_t out) {
    if (at<uint32_t>(node, 0x80) == 0) {
        const uint32_t p = (title_global<uint32_t>(0x009025A8) + 0x3F) & 0xFFFFFFC0u;
        title_global<uint32_t>(0x009025A8) = p + 0x40;
        at<uint32_t>(node, 0x80) = p;
        uint32_t world[16];
        {
            GuestArray<uint32_t, 16> tmp({});
            nglNode_CalcWorldMatrix(node, tmp.addr());
            for (int i = 0; i < 16; i++) world[i] = at<uint32_t>(tmp.addr(), i * 4);
        }
        RigidInverse(world, 0x007B4740, at<uint32_t>(node, 0x80));
    }
    const uint32_t src = at<uint32_t>(node, 0x80);
    for (int i = 0; i < 16; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(src, i * 4);
    return out;
}

// nglNode_ViewDepth: a node's (ecx) view depth: its position (+0x10's +0x10) through its matrix (+0xc), then the
// scene's view matrix, the z plus its radius (+0x10's +0x20), on the x87 stack. eax, ecx and edx as the game leaves
// them
double nglNode_ViewDepth(uint32_t node, uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    const uint32_t m = at<uint32_t>(node, 0xC);
    const uint32_t p = at<uint32_t>(node, 0x10);
    const Vec4 v = Load(p + 0x10);
    Vec4 w = Add(Load(m + 0x30), Mul(Load(m), v.v[0]));
    w = Add(w, Mul(Load(m + 0x10), v.v[1]));
    w = Add(w, Mul(Load(m + 0x20), v.v[2]));
    const uint32_t view = title_global<uint32_t>(kScene) + 0x150;
    Vec4 s = Add(Load(view + 0x30), Mul(Load(view), w.v[0]));
    s = Add(s, Mul(Load(view + 0x10), w.v[1]));
    s = Add(s, Mul(Load(view + 0x20), w.v[2]));
    eax = at<uint32_t>(view, 0x3C), ecx = p, edx = at<uint32_t>(view, 0x38);
    return X87(double(s.v[2]) + double(at<float>(p, 0x20)));
}

// nglVec4ToColor: a colour (ecx, r g b a floats) packed as A8R8G8B8: each 255 at 1 or above, 0 at 0 or below, else
// times 255 (0x0083eb8c) plus 0.5 through the C library's _ftol
uint32_t nglVec4ToColor(uint32_t color) {
    X86Context& ctx = *t_ctx;
    uint32_t c[4];
    const uint32_t order[4] = {0, 4, 8, 0xC};
    for (int i = 0; i < 4; i++) {
        const float v = at<float>(color, order[i]);
        if (v >= g(kOne)) {
            c[i] = 0xFF;
        } else if (0.0f >= v) {
            c[i] = 0;
        } else {
            const double x = X87(double(v) * double(g(0x0083EB8C)));
            x87_push(ctx, X87(x + double(g(kHalf))));
            c[i] = Call(0x001F0BF4, {});  // _ftol
        }
    }
    return (((((c[3] << 8) | c[0]) << 8) | c[1]) << 8) | c[2];
}

// nglSetCameraMatrix: the current scene's view matrix (+0x150) the inverse of the camera's (the sign mask
// 0x007bc420), then the scene updated (nglUpdateScene 0x5fc90, 1)
void nglSetCameraMatrix(uint32_t m) {
    uint32_t world[16];
    for (int i = 0; i < 16; i++) world[i] = at<uint32_t>(m, i * 4);
    RigidInverse(world, 0x007BC420, title_global<uint32_t>(kScene) + 0x150);
    Call(0x0005FC90, {1});
}

// nglSetViewportNormalized: the current scene's viewport from -1..1 coordinates: each clamped into +0x338..+0x344,
// the pixel rectangle (+0x318 x0, +0x31c y0, +0x320 x1, +0x324 y1) from the unclamped ones ((v + 1) / 2 times the
// target's size, plus 0.5, truncated), then the scene updated. The game's x87 path leaves the height (a float) in
// the first argument's slot (`arg0`)
void nglSetViewportNormalized(float x0, float y0, float x1, float y1, uint32_t arg0) {
    at<float>(title_global<uint32_t>(kScene), 0x338) = ClampUnit(x0);
    at<float>(title_global<uint32_t>(kScene), 0x33C) = ClampUnit(y0);
    at<float>(title_global<uint32_t>(kScene), 0x340) = ClampUnit(x1);
    at<float>(title_global<uint32_t>(kScene), 0x344) = ClampUnit(y1);
    const uint32_t target = at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8);
    float w, h;
    SceneTargetSize(w, h);
    if (!(at<uint8_t>(target, 0x28) & 4)) at<float>(arg0, 0) = h;
    const float one = g(kOne), half = g(kHalf);
    auto pixel = [&](float v, float size) {
        float r = v + one;
        r = r * half;
        r = r * size;
        r = r + half;
        return sse_cvtt(r);
    };
    const uint32_t scene = title_global<uint32_t>(kScene);
    at<int32_t>(scene, 0x318) = pixel(x0, w);
    at<int32_t>(scene, 0x320) = pixel(x1, w);
    at<int32_t>(scene, 0x31C) = pixel(y0, h);
    at<int32_t>(scene, 0x324) = pixel(y1, h);
    Call(0x0005FC90, {1});
}

// nglSetViewportRect: the current scene's viewport from a pixel rectangle: each edge mapped to -1..1 by the target's
// size (into +0x328..+0x334), the scene updated, then nglSetViewportNormalized on them. The game leaves the mapped
// y1, y0 and x1 in its first three argument slots (`args`)
void nglSetViewportRect(float x0, float y0, float x1, float y1, uint32_t args) {
    float w, h;
    SceneTargetSize(w, h);
    const float one = g(kOne), two = g(0x0083EBA8);
    const float iw = one / w;
    float a = iw * x0;
    float c = x1 + one;
    c = c * iw;
    const float ih = one / h;
    a = a * two;
    a = a - one;
    at<float>(title_global<uint32_t>(kScene), 0x328) = a;
    float b = ih * y0;
    b = b * two;
    b = b - one;
    at<float>(title_global<uint32_t>(kScene), 0x32C) = b;
    float d = y1 + one;
    c = c * two;
    c = c - one;
    d = d * ih;
    at<float>(title_global<uint32_t>(kScene), 0x330) = c;
    d = d * two;
    d = d - one;
    at<float>(args, 0) = d;
    at<float>(args, 4) = b;
    at<float>(args, 8) = c;
    at<float>(title_global<uint32_t>(kScene), 0x334) = d;
    Call(0x0005FC90, {1});
    Call(0x000619A0, {Bits(a), Bits(b), Bits(c), Bits(d)});
}

}  // namespace decomp

// the matrices: cdecl, eax the matrix
DECOMP_FUNC(0005ED60) {
    using decomp::ArgF;
    ctx.eax = decomp::nglMatrixOrtho(decomp::Arg(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ArgF(ctx, 4));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0005EEA0) {
    using decomp::ArgF;
    ctx.eax = decomp::nglMatrixOrthoOffCenter(decomp::Arg(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ArgF(ctx, 4));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0005F1B0) {
    using decomp::ArgF;
    ctx.eax = decomp::nglMatrixViewport(decomp::Arg(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ArgF(ctx, 4));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0005F010) {
    ctx.eax = decomp::nglMatrixScreenToClip(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00073CE0) {
    using decomp::Arg;
    ctx.eax = decomp::nglMatrixTargetScale(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// nglNode_CalcWorldMatrix (ecx the node, out; ret 4): eax out, ecx 0 after the copy
DECOMP_FUNC(000495D0) {
    ctx.eax = decomp::nglNode_CalcWorldMatrix(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.ecx = 0;
    ctx.esp += 4 + 4;
}

// nglNode_GetWorldInverse (ecx the node, out; ret 4): eax out, ecx 0 after the copy
DECOMP_FUNC(00049750) {
    ctx.eax = decomp::nglNode_GetWorldInverse(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.ecx = 0;
    ctx.esp += 4 + 4;
}

// nglNode_ViewDepth (ecx the node): the depth on the x87 stack
DECOMP_FUNC(00046DF0) {
    const double depth = decomp::nglNode_ViewDepth(ctx.ecx, ctx.eax, ctx.ecx, ctx.edx);
    x87_push(ctx, depth);
    decomp::ReturnCdecl(ctx);
}

// nglVec4ToColor (ecx the colour): eax the packed colour
DECOMP_FUNC(00073750) {
    ctx.eax = decomp::nglVec4ToColor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// nglSetCameraMatrix (matrix; cdecl)
DECOMP_FUNC(00061DC0) {
    decomp::nglSetCameraMatrix(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglSetViewportNormalized and nglSetViewportRect (x0, y0, x1, y1; cdecl)
DECOMP_FUNC(000619A0) {
    using decomp::ArgF;
    decomp::nglSetViewportNormalized(ArgF(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00061B70) {
    using decomp::ArgF;
    decomp::nglSetViewportRect(ArgF(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

namespace decomp {

// nglGetMatrix: one of the current scene's matrices copied out, the scene brought up to date first when stale
// (+0x3b8, nglUpdateScene 0x5fc90): 0 its +0xd0 and 2 its +0x150 (the view) as affine matrices (each row's w from
// 0x007bc4a0, the last row's from 0x007bc4b0), 1 its +0x110 and 3 its +0x190 as they are; any other the identity
// (0x007bc4d0..0x007bc4f0 times 1, the last row 0x007bc600). xmm0 left as the game leaves it (the last row moved
// through it)
void nglGetMatrix(uint32_t out, uint32_t which, X86Context& ctx) {
    uint32_t scene = title_global<uint32_t>(kScene);
    if (at<uint8_t>(scene, 0x3B8)) {
        Call(0x0005FC90, {0});
        scene = title_global<uint32_t>(kScene);
    }
    if (which == 0 || which == 2) {
        const uint32_t m = scene + (which == 0 ? 0xD0 : 0x150);
        uint32_t rows[16];
        for (uint32_t i = 0; i < 16; i++) rows[i] = at<uint32_t>(m, i * 4);
        for (uint32_t r = 0; r < 4; r++) {
            for (uint32_t i = 0; i < 3; i++) at<uint32_t>(out, r * 16 + i * 4) = rows[r * 4 + i];
            at<uint32_t>(out, r * 16 + 12) = title_global<uint32_t>(r < 3 ? 0x007BC4A0 : 0x007BC4B0);
        }
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = at<uint32_t>(out, 0x30 + i * 4);
    } else if (which == 1 || which == 3) {
        const uint32_t m = scene + (which == 1 ? 0x110 : 0x190);
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(out, i) = at<uint32_t>(m, i);
    } else {
        const uint32_t rows[3] = {0x007BC4D0, 0x007BC4E0, 0x007BC4F0};
        for (uint32_t r = 0; r < 3; r++) {
            const float one = g(0x007BC4B0);
            float v[4];
            for (uint32_t i = 0; i < 4; i++) v[i] = g(rows[r] + i * 4) * one;
            for (uint32_t i = 0; i < 4; i++) at<float>(out, r * 16 + i * 4) = v[i];
            for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = Bits(v[i]);
        }
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, 0x30 + i) = title_global<uint32_t>(0x007BC600 + i);
    }
}

}  // namespace decomp

// nglGetMatrix (out, which; cdecl): eax the matrix
DECOMP_FUNC(00061F30) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::nglGetMatrix(out, decomp::Arg(ctx, 1), ctx);
    ctx.eax = out;
    decomp::ReturnCdecl(ctx);
}
