// NGL's lights and light sets: a projector added to the current light set, a mesh's light set chosen and its lights
// near the mesh gathered, a simple instance's record added, and a projector's six box planes built, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A light set (the current one at 0x00902e44) keeps eight lists, one per light group, each a list of lights linked
// through the light's own word for that group (+0 .. +0x1c) and ending at the set itself; +0x20 starts the list of the
// lights a mesh uses, linked through +0x20, and +0x30 .. +0x4c start the projector lists. A light has its kind at
// +0x28 (0 a point light, 1 a directional one) and its data at +0x2c (a point light's centre, +0x24 its radius).
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kLightSet = 0x00902E44;    // the current light set
constexpr uint32_t kFrameMemory = 0x009025A8;  // the frame memory's next free byte

}  // namespace

// nglLightSetAddProjector: a projector (0x30 bytes of frame memory, 16-aligned: +0x24 its flags, +0x28 and +0x2c
// the two values given) put at the head of the current set's projector list of each group whose bit (24 + group) is
// set in its flags. eax the projector (0 when frame memory ran out at address 0)
uint32_t nglLightSetAddProjector(uint32_t a, uint32_t b, uint32_t flags) {
    const uint32_t p = (title_global<uint32_t>(kFrameMemory) + 0xF) & ~0xFu;
    title_global<uint32_t>(kFrameMemory) = p + 0x30;
    if (!p) return 0;
    at<uint32_t>(p, 0x2C) = b;
    at<uint32_t>(p, 0x28) = a;
    at<uint32_t>(p, 0x24) = flags;
    for (uint32_t k = 0; k < 8; k++) {
        if (!(flags & (0x1000000u << k))) continue;
        const uint32_t set = title_global<uint32_t>(kLightSet);
        at<uint32_t>(p, k * 4) = at<uint32_t>(set, 0x30 + k * 4);
        at<uint32_t>(title_global<uint32_t>(kLightSet), 0x30 + k * 4) = p;
    }
    return p;
}

// nglSelectMeshLightSet: the light set for a mesh node (its 64-bit light mask at +0x8c: its own set at +8 + index
// when the mask has the current index's bit 0x902914, else the scene's +0x314), made current with its mesh list
// empty; then each light of the node's group (the mesh +0x88, its byte +7 less one) put on that list when it is
// directional, or a point light whose radius plus the mesh's (+0x30) reaches the mesh's centre (+0x20) moved by the
// node's matrix
void nglSelectMeshLightSet(uint32_t node) {
    const uint32_t shift = title_global<uint32_t>(0x00902914);
    const uint32_t lo = 1u << (shift & 31), hi = (lo & 0x80000000u) ? 0xFFFFFFFFu : 0;
    const uint32_t mask = at<uint32_t>(node, 0x8C);
    uint32_t set;
    if ((at<uint32_t>(mask, 0) & lo) == lo && (at<uint32_t>(mask, 4) & hi) == hi)
        set = at<uint32_t>(mask + shift * 4, 8);
    else
        set = at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x314);
    title_global<uint32_t>(kLightSet) = set;
    at<uint32_t>(set, 0x20) = set;
    const uint32_t mesh = at<uint32_t>(node, 0x88);
    const uint32_t group = uint32_t(at<uint8_t>(mesh, 7)) - 1;
    if (group == 0xFFFFFFFF) return;
    const float x = at<float>(mesh, 0x20), y = at<float>(mesh, 0x24), z = at<float>(mesh, 0x28);
    float p[4];
    for (uint32_t i = 0; i < 4; i++) {
        const float tx = at<float>(node, i * 4) * x;
        float s = at<float>(node, 0x30 + i * 4) + tx;
        const float ty = at<float>(node, 0x10 + i * 4) * y;
        s = s + ty;
        const float tz = at<float>(node, 0x20 + i * 4) * z;
        s = s + tz;
        p[i] = s;
    }
    uint32_t head = title_global<uint32_t>(kLightSet);
    for (uint32_t light = at<uint32_t>(head, group * 4); light != head; light = at<uint32_t>(light, group * 4)) {
        const uint32_t kind = at<uint32_t>(light, 0x28);
        if (kind == 0) {
            const uint32_t c = at<uint32_t>(light, 0x2C);
            float d[3];
            for (uint32_t i = 0; i < 3; i++) {
                const float t = at<float>(c, i * 4) - p[i];
                d[i] = t * t;
            }
            float dist = d[0] + d[1];
            dist = dist + d[2];
            const float r = at<float>(c, 0x24) + at<float>(mesh, 0x30);
            const float rr = r * r;
            if (!(rr >= dist)) continue;
        } else if (kind != 1) {
            continue;
        }
        at<uint32_t>(light, 0x20) = at<uint32_t>(head, 0x20);
        at<uint32_t>(title_global<uint32_t>(kLightSet), 0x20) = light;
        head = title_global<uint32_t>(kLightSet);
    }
}

// cdSimpleInstance_AddInstance: a record (0x80 bytes) put last on a simple instance list (ecx: +0xc the count, +0x10
// the records): the matrix's 16 words, its third row replaced by the cross product of the first two (the game's
// shuffled SSE form), +0x40 the scale, +0x50 the colour, +0x60 the frame's first row and +0x70 its last row plus its
// second and third rows times 0x83ec24
void cdSimpleInstance_AddInstance(uint32_t list, uint32_t m, float scale, uint32_t color, uint32_t frame) {
    const uint32_t rec = (at<uint32_t>(list, 0xC) << 7) + at<uint32_t>(list, 0x10);
    for (uint32_t i = 0; i < 16; i++) at<uint32_t>(rec, i * 4) = at<uint32_t>(m, i * 4);
    float a[4], b[4];
    for (uint32_t i = 0; i < 4; i++) a[i] = at<float>(m, i * 4), b[i] = at<float>(m, 0x10 + i * 4);
    static constexpr int kShuf[4] = {1, 2, 0, 3};  // shufps 0xc9
    float c[4];
    for (int i = 0; i < 4; i++) {
        const float p = a[kShuf[i]] * b[i];
        const float q = a[i] * b[kShuf[i]];
        c[i] = q - p;
    }
    for (int i = 0; i < 4; i++) at<float>(rec, 0x20 + i * 4) = c[kShuf[i]];
    at<float>(rec, 0x40) = scale;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(rec, 0x50 + i * 4) = at<uint32_t>(color, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(rec, 0x60 + i * 4) = at<uint32_t>(frame, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(rec, 0x70 + i * 4) = at<uint32_t>(frame, 0x30 + i * 4);
    const float k = g(0x0083EC24);
    for (uint32_t i = 0; i < 4; i++) {
        const float t = at<float>(frame, 0x20 + i * 4) * k;
        at<float>(rec, 0x70 + i * 4) = at<float>(rec, 0x70 + i * 4) + t;
    }
    for (uint32_t i = 0; i < 4; i++) {
        const float t = at<float>(frame, 0x10 + i * 4) * k;
        at<float>(rec, 0x70 + i * 4) = at<float>(rec, 0x70 + i * 4) + t;
    }
    at<uint32_t>(list, 0xC) += 1;
}

namespace {

// the game's packed SSE lanes (four floats)
struct Lanes {
    float v[4];
};

Lanes Load(uint32_t p) {
    Lanes r;
    for (uint32_t i = 0; i < 4; i++) r.v[i] = at<float>(p, i * 4);
    return r;
}

void Store(uint32_t p, const Lanes& a) {
    for (uint32_t i = 0; i < 4; i++) at<float>(p, i * 4) = a.v[i];
}

// the cross product in the game's shuffled form: t = a * b.yzxw - a.yzxw * b, then t.yzxw (lane 3 a.w b.w - a.w b.w)
Lanes Cross(const Lanes& a, const Lanes& b) {
    static constexpr int kShuf[4] = {1, 2, 0, 3};  // shufps 0xc9
    float t[4];
    for (int i = 0; i < 4; i++) {
        const float q = a.v[i] * b.v[kShuf[i]];
        const float p = a.v[kShuf[i]] * b.v[i];
        t[i] = q - p;
    }
    Lanes r;
    for (int i = 0; i < 4; i++) r.v[i] = t[kShuf[i]];
    return r;
}

// lanes 0 to 2 of a times b, summed ((x + y) + z)
float Dot3(const Lanes& a, const Lanes& b) {
    float s = a.v[0] * b.v[0];
    const float y = a.v[1] * b.v[1];
    const float z = a.v[2] * b.v[2];
    s = s + y;
    s = s + z;
    return s;
}

// one over the length of a's first three lanes: 0x7beb40 when their square is 0, else rsqrtss of the square's
// absolute value (mask 0x7beac0) and one Newton step ((0x7beb00 - (r r) |sq|) r) 0x7beb10
float InverseLength(const Lanes& a) {
    const float sq = Dot3(a, a);
    if (sq == 0.0f) return g(0x007BEB40);
    const float m = std::bit_cast<float>(~title_global<uint32_t>(0x007BEAC0) & Bits(sq));
    const float r = 1.0f / std::sqrt(m);  // rsqrtss, exact as recompiled
    float e = r * r;
    e = e * m;
    float n = g(0x007BEB00) - e;
    n = n * r;
    n = n * g(0x007BEB10);
    return n;
}

// one pair of planes from an edge's raw normal: n the normal made unit, the plane (n.xyz, w 0x7beb40) - K (n . corner)
// and its opposite, the plane's lanes with their bits flipped by the mask 0x7beac0, plus K (n . far); K at 0x7beba0
void PlanePair(const Lanes& raw, const Lanes& corner, const Lanes& far, Lanes& plane, Lanes& opposite) {
    const float s = InverseLength(raw);
    Lanes n;
    for (int i = 0; i < 4; i++) n.v[i] = raw.v[i] * s;
    const float d = Dot3(n, corner);
    const float e = Dot3(n, far);
    const float base[4] = {n.v[0], n.v[1], n.v[2], g(0x007BEB40)};
    for (uint32_t i = 0; i < 4; i++) {
        const float k = g(0x007BEBA0 + i * 4);
        const float kd = k * d;
        plane.v[i] = base[i] - kd;
        const float neg = std::bit_cast<float>(title_global<uint32_t>(0x007BEAC0 + i * 4) ^ Bits(plane.v[i]));
        const float ke = k * e;
        opposite.v[i] = neg + ke;
    }
}

}  // namespace

// nglBuildProjectorPlanes: a projector's box as six planes (out, 0x60 bytes) from its frame (in: three axis rows and
// the corner at +0x30). Each pair of axes gives a normal (row 0 x row 1, row 1 x row 2, row 2 x row 0) made unit; its
// plane goes through the corner and the opposite one through the corner moved along the third axis: +0x40/+0x50
// from rows 0 and 1, +0x20/+0x30 from rows 1 and 2, +0x10/+0x00 from rows 2 and 0
void nglBuildProjectorPlanes(uint32_t out, uint32_t in) {
    const Lanes r0 = Load(in), r1 = Load(in + 0x10), r2 = Load(in + 0x20), r3 = Load(in + 0x30);
    Lanes p01, q01, p12, q12, p20, q20;
    PlanePair(Cross(r0, r1), r3, r2, p01, q01);
    PlanePair(Cross(r1, r2), r3, r0, p12, q12);
    PlanePair(Cross(r2, r0), r3, r1, p20, q20);
    Store(out + 0x40, p01);
    Store(out + 0x50, q01);
    Store(out + 0x20, p12);
    Store(out + 0x30, q12);
    Store(out, q20);
    Store(out + 0x10, p20);
}

}  // namespace decomp

// nglLightSetAddProjector (a, b, flags; cdecl): eax the projector
DECOMP_FUNC(0006F6A0) {
    ctx.eax = decomp::nglLightSetAddProjector(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// nglSelectMeshLightSet (node; cdecl)
DECOMP_FUNC(0006FE00) {
    decomp::nglSelectMeshLightSet(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdSimpleInstance_AddInstance (ecx the list; matrix, scale, colour, frame; ret 0x10): eax the list
DECOMP_FUNC(000463C0) {
    decomp::cdSimpleInstance_AddInstance(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::Arg(ctx, 2),
                                         decomp::Arg(ctx, 3));
    ctx.eax = ctx.ecx;
    ctx.esp += 4 + 0x10;
}

// nglBuildProjectorPlanes (out, frame; cdecl): eax out + 0x10
DECOMP_FUNC(00070B00) {
    decomp::nglBuildProjectorPlanes(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.eax = decomp::Arg(ctx, 0) + 0x10;
    decomp::ReturnCdecl(ctx);
}
