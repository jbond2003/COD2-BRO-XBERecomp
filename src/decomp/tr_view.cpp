// The renderer's view setup (tr_main): the projection matrix, the view frustum's planes, the cull planes and portal
// bevels, the model-view orientations of the viewer and of an entity, and a polygon clipped to a plane.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The view parameters (tr.viewParms) are at 0x0095e3a0: +0 the origin, +0xc, +0x18, +0x24 the axis, +0x7c the world
// orientation; +0x124 and +0x128 the fields of view (degrees), +0x134 the projection matrix, +0x178 the frustum
// (four planes of 0x14 bytes: the normal, the distance, the type and the sign bits). The current orientation (tr.or, 0x7c
// bytes: origin, axis, view origin, model matrix) is at 0x0095e568.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kOne = 0x0083EB20;        // 1.0f
constexpr uint32_t kSinCos = 0x000110F0;     // SinCos (angle; eax the sine, ecx the cosine out)
constexpr uint32_t kMultMatrix = 0x002352C0;  // myGLMultMatrix (eax a, ecx b, edx out)

// an angle of the x87 code: a field of view divided by 0x0083eb60 and times 0x0083ed0c (degrees to radians, halved)
float HalfFovRadians(uint32_t fov) {
    const double d = X87(double(title_global<float>(fov)) / double(g(0x0083EB60)));
    return float(X87(d * double(g(0x0083ED0C))));
}

// tan of a field of view as the x87 code takes it (fptan of the angle times 0x0083ecf0)
float FovTan(uint32_t fov) {
    const double a = X87(double(title_global<float>(fov)) * double(g(0x0083ECF0)));
    return float(std::tan(a));
}

// a * b, then + c, rounded at each step (two statements: no fused multiply-add)
float Mad(float a, float b, float c) {
    const float p = a * b;
    return p + c;
}

}  // namespace

// R_SetupProjection: the projection matrix (0x0095e4d4..0x0095e510) from the fields of view (0x0095e5f8 x,
// 0x0095e5f4 y); the far plane at 0x0095e514 (0x0083eb7c with bit 0 of 0x0095e600 set, else the far-plane cvar
// 0x0095e378's value, 0x0083eb78 for 0), the near value the cvar 0x0095e7e0 times 0x0083ec5c. Returns the near cvar
uint32_t R_SetupProjection(uint32_t& ecx) {
    float zfar;
    if (title_global<uint8_t>(0x0095E600) & 1) {
        zfar = g(0x0083EB7C);
    } else {
        ecx = title_global<uint32_t>(0x0095E378);
        zfar = at<float>(ecx, 0x1C);
        if (zfar == 0.0f) zfar = g(0x0083EB78);
    }
    const uint32_t near_cvar = title_global<uint32_t>(0x0095E7E0);
    const float tx = FovTan(0x0095E5F8);
    title_global<float>(0x0095E514) = zfar;
    const float zn = at<float>(near_cvar, 0x1C) * g(0x0083EC5C);
    for (uint32_t a : {0x0095E4E4u, 0x0095E504u, 0x0095E4D8u, 0x0095E508u, 0x0095E4DCu, 0x0095E4ECu})
        title_global<float>(a) = 0.0f;
    title_global<float>(0x0095E50C) = zn;
    for (uint32_t a : {0x0095E4E0u, 0x0095E4F0u, 0x0095E510u}) title_global<float>(a) = 0.0f;
    float xmin = 0.0f - tx;
    const float width = tx - xmin;
    xmin = xmin + tx;
    const float ty = FovTan(0x0095E5F4);
    float ymin = 0.0f - ty;
    const float height = ty - ymin;
    ymin = ymin + ty;
    const float ih = g(kOne) / height;
    const float two = g(0x0083EBA8);
    title_global<float>(0x0095E4F4) = ymin * ih;
    const float iw = g(kOne) / width;
    title_global<float>(0x0095E4F8) = xmin * iw;
    title_global<float>(0x0095E4D4) = ih * two;
    title_global<float>(0x0095E4E8) = iw * two;
    title_global<float>(0x0095E4FC) = g(0x0083EB34);
    title_global<float>(0x0095E500) = g(0x0083EB34);
    return near_cvar;
}

// R_SetupFrustum: the four side planes of the view frustum (0x0095e518, each 0x14 bytes): each normal the view's
// forward axis times the sine of half the field of view plus a side axis times its cosine (left and right from the
// x field of view and the left axis, then bottom and top from y and the up axis), the distance the normal dot the view
// origin, the type 3 and the sign bits. eax the end of the planes, cl and dl as the game leaves them
void R_SetupFrustum(uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    GuestArray<float, 2> sc({});
    const uint32_t slot = sc.addr();
    const uint32_t vp = 0x0095E3A0;
    auto f = [](uint32_t a) { return title_global<float>(a); };
    auto set = [](uint32_t a, float v) { title_global<float>(a) = v; };
    // sine at slot, cosine at slot + 4
    CallRegs(kSinCos, {{&X86Context::eax, slot}, {&X86Context::ecx, slot + 4}}, {Bits(HalfFovRadians(vp + 0x124))});
    {
        const float s = at<float>(slot, 0), c = at<float>(slot, 4);
        const float x0 = f(vp + 0xC) * s, x2 = f(vp + 0x14) * s, x1 = f(vp + 0x10) * s;
        set(0x0095E518, Mad(f(vp + 0x18), c, x0));
        set(0x0095E51C, Mad(f(vp + 0x1C), c, x1));
        set(0x0095E520, Mad(f(vp + 0x20), c, x2));
        const float nc = 0.0f - c;
        set(0x0095E52C, Mad(nc, f(vp + 0x18), x0));
        set(0x0095E530, Mad(nc, f(vp + 0x1C), x1));
        set(0x0095E534, Mad(nc, f(vp + 0x20), x2));
    }
    const float ya = HalfFovRadians(vp + 0x128);
    CallRegs(kSinCos, {{&X86Context::eax, slot}, {&X86Context::ecx, slot + 4}}, {Bits(ya)});
    {
        const float s = at<float>(slot, 0), c = at<float>(slot, 4);
        const float y1 = f(vp + 0x10) * s, y0 = f(vp + 0xC) * s, y2 = f(vp + 0x14) * s;
        set(0x0095E540, Mad(f(vp + 0x24), c, y0));
        set(0x0095E544, Mad(f(vp + 0x28), c, y1));
        set(0x0095E548, Mad(f(vp + 0x2C), c, y2));
        const float nc = 0.0f - c;
        set(0x0095E554, Mad(nc, f(vp + 0x24), y0));
        set(0x0095E558, Mad(nc, f(vp + 0x28), y1));
        set(0x0095E55C, Mad(nc, f(vp + 0x2C), y2));
    }
    uint8_t bits = 0;
    for (uint32_t p = 0x0095E518; p < 0x0095E568; p += 0x14) {
        at<uint8_t>(p, 0x10) = 3;
        float d = at<float>(p, 8) * f(vp + 8);
        const float b = at<float>(p, 4) * f(vp + 4);
        d = d + b;
        const float a = f(vp) * at<float>(p, 0);
        d = d + a;
        at<float>(p, 0xC) = d;
        bits = 0;
        if (0.0f > at<float>(p, 0)) bits = 1;
        if (0.0f > at<float>(p, 4)) bits |= 2;
        if (0.0f > at<float>(p, 8)) bits |= 4;
        at<uint8_t>(p, 0x11) = bits;
    }
    eax = 0x0095E570;
    ecx = (ecx & ~0xFFu) | bits;
    edx = (edx & ~0xFFu) | 3;
}

// R_RotateForEntity: an entity's (eax) orientation (esi): its origin (+0xbc) and axis (+0x94), the model matrix
// (+0x3c) its matrix times the view's (edi, its world orientation's matrix at +0xb8), and the view origin (+0x30) the
// view's origin (edi +0) in the entity's axis
void R_RotateForEntity(uint32_t ent, uint32_t orient, uint32_t view) {
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(orient, i * 4) = at<uint32_t>(ent, 0xBC + i * 4);
    for (uint32_t i = 0; i < 9; i++) at<uint32_t>(orient, 0xC + i * 4) = at<uint32_t>(ent, 0x94 + i * 4);
    {
        GuestArray<float, 16> m({});
        const uint32_t gm = m.addr();
        for (uint32_t col = 0; col < 3; col++) {
            at<float>(gm, col * 16 + 0) = at<float>(orient, 0xC + col * 12);
            at<float>(gm, col * 16 + 4) = at<float>(orient, 0x10 + col * 12);
            at<float>(gm, col * 16 + 8) = at<float>(orient, 0x14 + col * 12);
            at<float>(gm, col * 16 + 12) = 0.0f;
        }
        for (uint32_t i = 0; i < 3; i++) at<float>(gm, 0x30 + i * 4) = at<float>(orient, i * 4);
        at<float>(gm, 0x3C) = g(kOne);
        CallRegs(kMultMatrix, {{&X86Context::eax, gm}, {&X86Context::ecx, view + 0xB8}, {&X86Context::edx, orient + 0x3C}}, {});
    }
    auto o = [&](uint32_t off) { return at<float>(orient, off); };
    const float d0 = at<float>(view, 0) - o(0);
    const float d2 = at<float>(view, 8) - o(8);
    const float d1 = at<float>(view, 4) - o(4);
    float v = o(0xC) * d0;
    float t = o(0x14) * d2;
    v = v + t;
    t = d1 * o(0x10);
    at<float>(orient, 0x30) = v + t;
    v = o(0x1C) * d1;
    t = o(0x18) * d0;
    v = v + t;
    t = d2 * o(0x20);
    at<float>(orient, 0x34) = v + t;
    v = o(0x2C) * d2;
    t = o(0x28) * d1;
    v = v + t;
    t = o(0x24) * d0;
    at<float>(orient, 0x38) = v + t;
}

// R_RotateForViewer: the current orientation (0x0095e568) reset to the identity at the view origin, its model matrix
// the view's transform (the view axis through the camera shake 0x2c9270, thiscall on 0x00964b80, then the origin
// moved into it) times the flip matrix 0x008db150, then copied to the view's world orientation (0x0095e41c)
void R_RotateForViewer() {
    const uint32_t vp = 0x0095E3A0, orient = 0x0095E568;
    for (uint32_t i = 0; i < 0x1F; i++) title_global<uint32_t>(orient + i * 4) = 0;
    const float one = g(kOne);
    title_global<float>(orient + 0xC) = one;
    title_global<float>(orient + 0x1C) = one;
    title_global<float>(orient + 0x2C) = one;
    const float o0 = title_global<float>(vp), o1 = title_global<float>(vp + 4), o2 = title_global<float>(vp + 8);
    title_global<float>(orient + 0x30) = o0;
    title_global<float>(orient + 0x34) = o1;
    title_global<float>(orient + 0x38) = o2;
    GuestArray<float, 12> axis({});
    const uint32_t a = axis.addr();
    for (uint32_t r = 0; r < 3; r++)
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(a, r * 16 + i * 4) = title_global<uint32_t>(vp + 0xC + r * 12 + i * 4);
    CallReg(&X86Context::ecx, 0x00964B80, 0x002C9270, {a});
    GuestArray<float, 16> m({});
    const uint32_t gm = m.addr();
    for (uint32_t r = 0; r < 3; r++) {
        const float x = at<float>(a, r * 16), y = at<float>(a, r * 16 + 4), z = at<float>(a, r * 16 + 8);
        at<float>(gm, r * 4) = x;
        at<float>(gm, 16 + r * 4) = y;
        at<float>(gm, 32 + r * 4) = z;
        float d = z * o2;
        const float b = y * o1;
        d = d + b;
        const float c = x * o0;
        d = d + c;
        at<float>(gm, 48 + r * 4) = 0.0f - d;
    }
    at<float>(gm, 12) = 0.0f;
    at<float>(gm, 28) = 0.0f;
    at<float>(gm, 44) = 0.0f;
    at<float>(gm, 60) = one;
    CallRegs(kMultMatrix, {{&X86Context::eax, gm}, {&X86Context::ecx, 0x008DB150}, {&X86Context::edx, orient + 0x3C}}, {});
    for (uint32_t i = 0; i < 0x1F; i++) title_global<uint32_t>(0x0095E41C + i * 4) = title_global<uint32_t>(orient + i * 4);
}

// R_SetupPortalBevels: the view's model-view-projection (the world orientation's model matrix 0x0095e458 times the
// projection 0x0095e4d4), inverted into 0x0095e318 by 0x294610 (eax the matrix, ecx the out), and stored transposed
// at 0x0095e2d8
void R_SetupPortalBevels() {
    GuestArray<float, 16> m({});
    const uint32_t gm = m.addr();
    for (uint32_t col = 0; col < 4; col++) {
        for (uint32_t row = 0; row < 4; row++) {
            const uint32_t w = 0x0095E458 + row * 16, p = 0x0095E4D4 + col * 4;
            float v = at<float>(w, 0xC) * title_global<float>(p + 0x30);
            float t = at<float>(w, 0) * title_global<float>(p);
            v = v + t;
            t = at<float>(w, 4) * title_global<float>(p + 0x10);
            v = v + t;
            t = title_global<float>(p + 0x20) * at<float>(w, 8);
            at<float>(gm, row * 16 + col * 4) = v + t;
        }
    }
    CallRegs(0x00294610, {{&X86Context::eax, gm}, {&X86Context::ecx, 0x0095E318}}, {});
    for (uint32_t col = 0; col < 4; col++)
        for (uint32_t row = 0; row < 4; row++)
            title_global<uint32_t>(0x0095E2D8 + col * 16 + row * 4) = at<uint32_t>(gm, row * 16 + col * 4);
}

namespace {
// a cull plane's type byte: 0 for a component that is +0 or reads negative as an integer, else 0xc; plus `add`
uint8_t PlaneType(float v, uint8_t add) { return uint8_t((int32_t(Bits(v)) > 0 ? 0xC : 0) + add); }
}  // namespace

// R_SetupCullPlanes: the cull planes when the cull cvar (0x0095e6cc, +0x20) is off or a reset is pending
// (0x008ff018): the view's planes set up again (0x237940), the near plane at 0x0095e29c (the forward axis, its
// distance the axis dot the origin less 0x0083ebf8 and 0x0083eb88; the origin kept at 0x0095e240), the far plane at
// 0x0095e2b0 (the negated axis, at the larger of the far cvar and 0x0095e2cc; none at or below 0x0083eafc), the
// near plane's pointer 0x0095e2c4 (0x0095e4b0 with 0x0095e4a8 set). With the portal cvar (0x0095e6e0) above
// 0x0083eafc, the portal bevels
void R_SetupCullPlanes() {
    if (title_global<uint32_t>(0x008FF018) == 0 && at<uint32_t>(title_global<uint32_t>(0x0095E6CC), 0x20) != 0) return;
    title_global<uint32_t>(0x008FF018) = 0;
    Call(0x00237940, {});
    auto f = [](uint32_t a) { return title_global<float>(a); };
    const float f0 = f(0x0095E3AC), f1 = f(0x0095E3B0), f2 = f(0x0095E3B4);
    title_global<float>(0x0095E29C) = f0;
    title_global<uint8_t>(0x0095E2AC) = PlaneType(f0, 0);
    title_global<float>(0x0095E2A0) = f1;
    title_global<float>(0x0095E244) = f(0x0095E3A4);
    title_global<uint8_t>(0x0095E2AD) = PlaneType(f1, 4);
    title_global<float>(0x0095E2A4) = f2;
    float d = f2 * f(0x0095E3A8);
    float t = f1 * f(0x0095E3A4);
    d = d + t;
    t = f0 * f(0x0095E3A0);
    d = d + t;
    d = d - g(0x0083EBF8);
    d = d - g(0x0083EB88);
    title_global<uint8_t>(0x0095E2AE) = PlaneType(f2, 8);
    title_global<float>(0x0095E248) = f(0x0095E3A8);
    title_global<float>(0x0095E240) = f(0x0095E3A0);
    title_global<float>(0x0095E2A8) = d;
    title_global<uint32_t>(0x0095E2C4) = title_global<uint32_t>(0x0095E4A8) ? 0x0095E4B0 : 0x0095E29C;
    float zfar = at<float>(title_global<uint32_t>(0x0095E378), 0x1C);
    if (f(0x0095E2CC) > zfar) zfar = f(0x0095E2CC);
    if (zfar > g(0x0083EAFC)) {
        const float m1 = g(0x0083EB34);
        const float b0 = f0 * m1, b1 = f1 * m1, b2 = f2 * m1;
        title_global<float>(0x0095E2B0) = b0;
        title_global<float>(0x0095E2B4) = b1;
        title_global<float>(0x0095E2B8) = b2;
        float e = b2 * f(0x0095E3A8);
        float u = b1 * f(0x0095E3A4);
        e = e + u;
        u = b0 * f(0x0095E3A0);
        e = e + u;
        e = e - zfar;
        e = e - g(0x0083EB88);
        title_global<uint8_t>(0x0095E2C0) = PlaneType(b0, 0);
        title_global<uint8_t>(0x0095E2C1) = PlaneType(b1, 4);
        title_global<uint8_t>(0x0095E2C2) = PlaneType(b2, 8);
        title_global<float>(0x0095E2BC) = e;
        title_global<uint32_t>(0x0095E2C8) = 0x0095E2B0;
    } else {
        title_global<uint32_t>(0x0095E2C8) = 0;
    }
    if (at<float>(title_global<uint32_t>(0x0095E6E0), 0x1C) > g(0x0083EAFC)) R_SetupPortalBevels();
}

// R_ClipPolygonToPlane: a polygon (`points`, 16 bytes each, `count` points at the pointer) clipped to a plane's front
// (`plane`: the normal and the distance): each point's distance, its side (1 below 0x0083eef4, 0 above
// 0x0083eb88, 2 between). None in front: the count 0, returns 0; none behind: returns the points as they are. Else
// the points kept (in front or on the plane) and the crossings of edges that change side (at most 32) go to `out`;
// the count set to them. Returns out
uint32_t R_ClipPolygonToPlane(uint32_t plane, uint32_t points, uint32_t count, uint32_t out) {
    float dists[34];
    uint32_t sides[34];
    const int32_t n = at<int32_t>(count, 0);
    uint32_t front = 0, back = 0;
    int32_t i = 0;
    for (; i < at<int32_t>(count, 0); i++) {
        const uint32_t p = points + uint32_t(i) * 16;
        float d = at<float>(p, 8) * at<float>(plane, 8);
        float t = at<float>(p, 0) * at<float>(plane, 0);
        d = d + t;
        t = at<float>(p, 4) * at<float>(plane, 4);
        d = d + t;
        d = d - at<float>(plane, 0xC);
        dists[i] = d;
        sides[i] = 2;
        if (g(0x0083EEF4) > d) {
            sides[i] = 1;
            back++;
        } else if (d > g(0x0083EB88)) {
            sides[i] = 0;
            front++;
        }
    }
    if (n <= 0 || front == 0) {
        at<uint32_t>(count, 0) = 0;
        return 0;
    }
    if (back == 0) return points;
    sides[i] = sides[0];
    dists[i] = dists[0];
    uint32_t k = 0, o = out;
    for (int32_t j = 0; j < at<int32_t>(count, 0); j++) {
        const uint32_t p = points + uint32_t(j) * 16;
        const uint32_t s = sides[j];
        if (s == 2 || s == 0) {
            for (uint32_t c = 0; c < 12; c += 4) at<uint32_t>(o, c) = at<uint32_t>(p, c);
            k++;
            o += 16;
            if (s == 2) continue;
        }
        if (sides[j + 1] == 2 || sides[j + 1] == s) continue;
        const uint32_t q = points + uint32_t((j + 1) % at<int32_t>(count, 0)) * 16;
        const float diff = dists[j] - dists[j + 1];
        const float t = dists[j] / diff;
        for (uint32_t c = 0; c < 12; c += 4) {
            float v = at<float>(q, c) - at<float>(p, c);
            v = v * t;
            at<float>(o, c) = v + at<float>(p, c);
        }
        o += 16;
        if (++k == 32) break;
    }
    at<uint32_t>(count, 0) = k;
    return out;
}

}  // namespace decomp

// R_SetupProjection (no arguments): eax the near cvar, ecx the far cvar when it was read
DECOMP_FUNC(00236FB0) {
    ctx.eax = decomp::R_SetupProjection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// R_SetupFrustum (no arguments)
DECOMP_FUNC(0023F130) {
    decomp::R_SetupFrustum(ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// R_RotateForEntity (eax the entity, esi the orientation, edi the view)
DECOMP_FUNC(00237120) {
    decomp::R_RotateForEntity(ctx.eax, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// R_RotateForViewer (no arguments): ecx 0 after the copy
DECOMP_FUNC(0023F380) {
    decomp::R_RotateForViewer();
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// R_SetupPortalBevels and R_SetupCullPlanes (no arguments)
DECOMP_FUNC(002377D0) {
    decomp::R_SetupPortalBevels();
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002388C0) {
    decomp::R_SetupCullPlanes();
    decomp::ReturnCdecl(ctx);
}

// R_ClipPolygonToPlane (eax the plane; points, count, out; cdecl): eax the points kept
DECOMP_FUNC(0023BB70) {
    using decomp::Arg;
    ctx.eax = decomp::R_ClipPolygonToPlane(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}
