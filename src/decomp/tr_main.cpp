// The renderer front end's small functions (the refexport table GetRefAPI fills at 0x0098f220): the scene and frame
// lists cleared, the far cull distance, the world map, entities put on the frame's lists, the stubs this build leaves
// empty, culling against the view, levels of detail, the world's cells, fog and text, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The frame's back end data (its pointer at 0x008db128) starts with two entity lists, each a count and a list head
// whose first node points back at the head: +0 the count of the scene's entities, +4..+0xc their head (+8 the first
// node, +0xc the last), +0x10 the count of the view model entities, +0x14..+0x1c their head. A reference entity is
// linked through the node 0x80 bytes before it: +0 the next, +4 the previous, +0xec a flag, +0xf0 its cell.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kBackEnd = 0x008DB128;  // the frame's back end data
constexpr uint32_t kFarCull = 0x0095E2CC;  // the far cull distance set by the client (float)

// the game's stack depth for the life of the scope (its pushes before a call)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

// a node put last on a list (its head at `head`, the count at `count`), its flag cleared and its cell set.
// Returns the old last node
uint32_t LinkEntity(uint32_t node, uint32_t cell, uint32_t head, uint32_t count) {
    at<uint8_t>(node, 0xEC) = 0;
    at<uint32_t>(node, 0xF0) = cell;
    at<uint32_t>(node, 0) = head + 4;
    const uint32_t last = at<uint32_t>(head, 8);
    at<uint32_t>(node, 4) = last;
    at<uint32_t>(last, 0) = node;
    at<uint32_t>(head, 8) = node;
    at<uint32_t>(count, 0) += 1;
    return last;
}

// an xmm register's four lanes as the game's code leaves them
void SetXmm(X86Context& ctx, int reg, uint32_t l0, uint32_t l1 = 0, uint32_t l2 = 0, uint32_t l3 = 0) {
    ctx.xmm[reg].u[0] = l0, ctx.xmm[reg].u[1] = l1, ctx.xmm[reg].u[2] = l2, ctx.xmm[reg].u[3] = l3;
}

constexpr uint32_t kCrtSqrt = 0x0033ACF4;  // the C library's __CIsqrt: its argument and result on the x87 stack

}  // namespace

// the scene cleared for a new view: the counts of entities, lights and polygons put back to where this frame's
// earlier scenes ended
void RE_ClearScene() {
    title_global<uint32_t>(0x0095E6BC) = title_global<uint32_t>(0x0095E628);
    title_global<uint32_t>(0x0095E710) = title_global<uint32_t>(0x0095E60C);
    title_global<uint32_t>(0x0095E6F4) = title_global<uint32_t>(0x0095E738);
}

// the frame's lists emptied (each head pointing at itself) and every scene count cleared
void R_ClearFrameLists() {
    const uint32_t be = title_global<uint32_t>(kBackEnd);
    at<uint32_t>(be, 4) = be + 8;
    at<uint32_t>(be, 0xC) = be + 4;
    at<uint32_t>(be, 8) = 0;
    at<uint32_t>(be, 0) = 0;
    at<uint32_t>(be, 0x14) = be + 0x18;
    at<uint32_t>(be, 0x1C) = be + 0x14;
    title_global<uint32_t>(0x0095E708) = 0;
    title_global<uint32_t>(0x0095E628) = 0;
    title_global<uint32_t>(0x0095E6BC) = 0;
    title_global<uint32_t>(0x0095E60C) = 0;
    title_global<uint32_t>(0x0095E710) = 0;
    at<uint32_t>(be, 0x10) = 0;
    at<uint32_t>(be, 0x18) = 0;
    title_global<uint32_t>(0x0095E738) = 0;
    title_global<uint32_t>(0x0095E6F4) = 0;
    title_global<uint32_t>(0x0095E6E8) = 0;
}

// the far cull distance: none (0) unless above 0
void RE_SetFarCullDist(float dist) {
    title_global<float>(kFarCull) = 0.0f >= dist ? 0.0f : dist;
}

// the far cull distance in use: the client's when it is beyond the view's own (+0x1c of the view at 0x0095e378)
float RE_GetFarCullDist() {
    const float view = at<float>(title_global<uint32_t>(0x0095E378), 0x1C);
    const float far = title_global<float>(kFarCull);
    return far > view ? far : view;
}

// the world map: the world data block (0x00988bd8) made current, given the map's load handle
void RE_LoadWorldMap() {
    title_global<uint32_t>(0x0095E608) = 0x00988BD8;
    title_global<uint32_t>(0x00988CD8) = title_global<uint32_t>(0x0095F6B8);
}

// the view model's entity put last on the frame's view model list, in no cell, while the renderer is up
// (0x0095e390). Returns the node, 0 when the renderer is down; `last` the old last node
uint32_t R_AddViewModelRefEntity(uint32_t ent, uint32_t& last) {
    if (!title_global<uint32_t>(0x0095E390)) return 0;
    const uint32_t node = ent - 0x80;
    const uint32_t be = title_global<uint32_t>(kBackEnd);
    last = LinkEntity(node, 0, be + 0x14, be + 0x10);
    return node;
}

// an entity put last on the frame's scene list in a cell, while the renderer is up; its type (+0) must be below 16
// (ri.Error at 0x0095e634 otherwise). Returns the node, 0 when the renderer is down; `last` the old last node
uint32_t R_AddRefEntityToScene(uint32_t ent, uint32_t cell, uint32_t& last) {
    if (!title_global<uint32_t>(0x0095E390)) return 0;
    const int32_t type = at<int32_t>(ent, 0);
    if (type < 0 || type >= 0x10) Call(title_global<uint32_t>(0x0095E634), {1, 0x0083BEF8, uint32_t(type)});
    const uint32_t node = ent - 0x80;
    const uint32_t be = title_global<uint32_t>(kBackEnd);
    last = LinkEntity(node, cell, be + 4, be);
    return node;
}

// an entity's orientation: the model types 0, 1 and 2 (+0x80) get it worked out by R_RotateForEntity (0x237120:
// eax the entity, esi the out, edi the view); any other has the view's own (0x7c bytes at +0x7c) copied. Returns
// the eax R_RotateForEntity leaves, the entity after a copy
uint32_t R_SetupEntityOrientation(uint32_t ent, uint32_t view, uint32_t out) {
    const uint32_t type = at<uint32_t>(ent, 0x80);
    if (type == 1 || type == 2 || type == 0) {
        StackDepth push_esi_edi(8);
        return CallRegs(0x00237120, {{&X86Context::eax, ent}, {&X86Context::esi, out}, {&X86Context::edi, view}}, {});
    }
    for (uint32_t i = 0; i < 0x7C; i += 4) at<uint32_t>(out, i) = at<uint32_t>(view, 0x7C + i);
    return ent;
}

// a string's printed length: a color code (^ and a digit) is not counted, nor is the character after it (the game's
// loop steps past it). `end` the byte the count stopped at (past a terminator that ends a color code)
uint32_t Q_PrintStrlen(uint32_t str, uint32_t& end) {
    uint32_t p = str;
    uint32_t count = 0;
    if (at<uint8_t>(p, 0)) {
        uint8_t c;
        do {
            bool code = false;
            if (at<uint8_t>(p, 0) == '^') {
                const int8_t next = at<int8_t>(p, 1);
                if (next && next != '^' && next >= '0' && next <= '9') code = true;
            }
            if (code) {
                p += 2;
            } else {
                count++;
            }
            c = at<uint8_t>(p, 1);
            p++;
        } while (c);
    }
    end = p;
    return count;
}

// a point and radius against the view's four side planes (0x0095e518, 0x14 bytes each: the normal and its distance
// at +0xc), unless culling is off (+0x20 of the cvar at 0x0095e6c8): 2 wholly behind one plane, 1 crossing one, 0 in
// view (1 when culling is off)
struct CullResult {
    uint32_t result;
    uint32_t clipped;  // edx
    bool tested;       // a plane was tested: xmm0 the last distance, xmm1 minus the radius, xmm3 the last product
    float dist, neg_radius, product;
};
CullResult R_CullPointAndRadius(uint32_t point, float radius) {
    CullResult r{};
    if (at<uint32_t>(title_global<uint32_t>(0x0095E6C8), 0x20)) {
        r.result = 1;
        return r;
    }
    r.tested = true;
    r.neg_radius = 0.0f - radius;
    for (uint32_t plane = 0x0095E518; plane < 0x0095E568; plane += 0x14) {
        float d = at<float>(plane, 0) * at<float>(point, 0);
        float t = at<float>(plane, 8) * at<float>(point, 8);
        d = d + t;
        t = at<float>(point, 4) * at<float>(plane, 4);
        d = d + t;
        d = d - at<float>(plane, 0xC);
        r.dist = d, r.product = t;
        if (r.neg_radius > d) {
            r.result = 2;
            return r;
        }
        if (radius >= d) r.clipped = 1;
    }
    r.result = r.clipped != 0;
    return r;
}

// a point in the entity's space (the matrix at 0x0095e568: its origin, then three axes) put in the world, then culled
// as R_CullPointAndRadius. `local` the world point's three floats (the game's stack); xmm0 and xmm1 as the last
// sums leave them when no plane is tested
CullResult R_CullLocalPointAndRadius(uint32_t point, float radius, uint32_t local, float& last_sum, float& last_product) {
    const float x = at<float>(point, 0), y = at<float>(point, 4), z = at<float>(point, 8);
    float out[3];
    for (uint32_t i = 0; i < 3; i++) {
        float s = x * g(0x0095E574 + i * 4);
        float t = g(0x0095E58C + i * 4) * z;
        s = s + t;
        t = g(0x0095E580 + i * 4) * y;
        s = s + t;
        s = s + g(0x0095E568 + i * 4);
        out[i] = s;
        last_sum = s, last_product = t;
    }
    for (uint32_t i = 0; i < 3; i++) at<float>(local, i * 4) = out[i];
    return R_CullPointAndRadius(local, radius);
}

// an entity's level of detail distance: its distance from the view origin (0x0095e3a0) scaled by the LOD scale and
// bias (0x0095e4d0, 0x0095e4cc), divided by the entity's own scale (+0x38) unless that is 0; x87 at the game's
// precision, the distance through the C library's square root. `flags` the ah lahf leaves from the scale's compare,
// `eax` the square root's
float R_EntityLodDistance(uint32_t ent, uint8_t& flags, uint32_t& eax) {
    X86Context& ctx = *t_ctx;
    const float dx = float(X87(double(g(0x0095E3A0)) - double(at<float>(ent, 0x3C))));
    const float dy = float(X87(double(g(0x0095E3A4)) - double(at<float>(ent, 0x40))));
    const float dz = float(X87(double(g(0x0095E3A8)) - double(at<float>(ent, 0x44))));
    double sum = X87(double(dz) * double(dz));
    sum = X87(sum + X87(double(dy) * double(dy)));
    sum = X87(sum + X87(double(dx) * double(dx)));
    float dist;
    {
        StackDepth locals(0x10);
        x87_push(ctx, sum);
        eax = Call(kCrtSqrt, {});
        dist = float(X87_ST(0));
        x87_pop(ctx);
    }
    const float scale = at<float>(ent, 0x38), zero = g(0x0083EAFC);
    flags = scale != scale || zero != zero ? 0x47 : scale < zero ? 0x03 : scale == zero ? 0x42 : 0x02;
    float lod = float(X87(X87(double(g(0x0095E4D0)) * double(dist)) + double(g(0x0095E4CC))));
    if (!(scale == zero)) lod = lod / scale;
    return lod;
}

// a model's level of detail distance for a radius: the distance from the view origin to the model's center (+0x30,
// the square root by the game's rsqrtss and one Newton step, constants 0x0082e660 and 0x0082e670; none at 0),
// scaled by the LOD scale and bias and divided by the radius
struct LodRegs {
    bool zero;                // the squared distance was 0 (or not a number): eax, ecx, edx its lanes 1 to 3
    float sq[4];              // the squared differences (lane 0 their sum)
    float length, xr, scaled;  // the Newton step's result, x*r and x
};
float R_LodDistanceForRadius(uint32_t model, float radius, LodRegs& r) {
    for (uint32_t i = 0; i < 4; i++) {
        const float d = at<float>(model, 0x30 + i * 4) - g(0x0095E3A0 + i * 4);
        r.sq[i] = d * d;
    }
    float s = r.sq[0] + r.sq[1];
    s = s + r.sq[2];
    r.sq[0] = s;
    const float zero = g(0x0082E680);
    r.zero = s == zero || s != s || zero != zero;
    if (r.zero) {
        r.length = s;
    } else {
        const float inv = 1.0f / std::sqrt(s);
        const float x = s * inv;
        r.scaled = x;
        r.xr = x * inv;
        float y = g(0x0082E660) - r.xr;
        y = y * x;
        y = y * g(0x0082E670);
        r.length = y;
    }
    float result = g(0x0095E4D0) * r.length;
    result = result + g(0x0095E4CC);
    return result / radius;
}

// the cell of the world holding a point (16-aligned, four floats): down the world's cell tree (+0xc of the world at
// 0x0095f6b8; a node: +0 0xffff for a split, +2 its cell, negative for a split, +4 its plane, +8 and +0xc the
// children in front and behind). Returns the cell (-1 for none)
struct CellWalk {
    bool split;    // the root was a split: xmm2 0
    bool tested;   // a plane was tested: ecx the side, xmm0 the distance, xmm1 the plane's distance, xmm3 lane 1
    uint32_t side;
    float dist, plane_dist, product1;
};
int32_t CM_CellForPoint(uint32_t point, CellWalk& w) {
    w = CellWalk{};
    uint32_t node = at<uint32_t>(title_global<uint32_t>(0x0095F6B8), 0xC);
    if (at<uint16_t>(node, 0) == 0xFFFF) {
        w.split = true;
        while (at<int16_t>(node, 2) < 0) {
            const uint32_t plane = at<uint32_t>(node, 4);
            const float m0 = at<float>(point, 0) * at<float>(plane, 0);
            const float m1 = at<float>(point, 4) * at<float>(plane, 4);
            const float m2 = at<float>(point, 8) * at<float>(plane, 8);
            float d = m0 + m1;
            d = d + m2;
            d = d - at<float>(plane, 0xC);
            w.tested = true;
            w.dist = d, w.plane_dist = at<float>(plane, 0xC), w.product1 = m1;
            w.side = d > 0.0f ? 0 : 1;
            node = at<uint32_t>(node, 8 + w.side * 4);
            if (at<uint16_t>(node, 0) != 0xFFFF) break;
        }
    }
    return at<int16_t>(node, 2);
}

// the fog of the frame's view (when on, 0x008db100) handed to the current scene: its start (0x0095f698), end
// (0x008db104), 0x0095f69c and half its density (0x008db108), then its color (0x008db10c..0x008db114). Returns the
// eax the game's code leaves: the fog switch when off, else the last call's
uint32_t R_SetupFog() {
    X86Context& ctx = *t_ctx;
    if (!title_global<uint32_t>(0x008DB100)) return 0;
    const float half = g(0x008DB108) * g(0x0083EB24);
    ctx.eax = title_global<uint32_t>(0x0095F69C);
    ctx.edx = title_global<uint32_t>(0x0095F698);
    ctx.ecx = title_global<uint32_t>(0x008DB104);
    SetXmm(ctx, 0, Bits(half));
    Call(0x0005E4D0, {ctx.edx, ctx.ecx, ctx.eax, Bits(half)});
    {
        StackDepth pushed(0x10);
        ctx.eax = title_global<uint32_t>(0x008DB114);
        ctx.ecx = title_global<uint32_t>(0x008DB110);
        ctx.edx = title_global<uint32_t>(0x008DB10C);
        return Call(0x0005EB60, {ctx.edx, ctx.ecx, ctx.eax});
    }
}

// a font's text height at a scale: the font (by the call at 0x0095e6b4, given the font and the scale times the
// screen scale 0x008db12c) measured on "M"-like text 0x0083c4d4 by nglGetTextSizef (0x66310). The game's code keeps
// the scaled size in the scale's own argument slot (`scale_slot`). Returns the height's bits
uint32_t RE_TextHeight(uint32_t font, uint32_t scale_slot) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const float scaled = g(0x008DB12C) * at<float>(scale_slot, 0);
    uint32_t handle;
    {
        StackDepth locals(8);
        ctx.eax = font;
        SetXmm(ctx, 0, Bits(scaled));
        handle = Call(title_global<uint32_t>(0x0095E6B4), {font, Bits(scaled)});
    }
    at<float>(scale_slot, 0) = float(X87(double(g(0x008DB12C)) * double(at<float>(scale_slot, 0))));
    const uint32_t size = at<uint32_t>(scale_slot, 0);
    {
        StackDepth locals(0x10);
        ctx.eax = handle, ctx.ecx = entry - 8, ctx.edx = entry - 4;
        Call(0x00066310, {handle, entry - 4, entry - 8, size, size, 0x0083C4D4});
    }
    return at<uint32_t>(entry - 8, 0);
}


}  // namespace decomp

// the stubs this build leaves empty: the cube map shots, the debug lines and strings, slot 26, end of registration
DECOMP_FUNC(00235C50) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00235C60) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00235F60) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00235F70) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00235FD0) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(0023BA80) { decomp::ReturnCdecl(ctx); }

// RE_ClearScene: eax, ecx and edx the three counts
DECOMP_FUNC(00234CC0) {
    decomp::RE_ClearScene();
    ctx.eax = decomp::title_global<uint32_t>(0x0095E628);
    ctx.ecx = decomp::title_global<uint32_t>(0x0095E60C);
    ctx.edx = decomp::title_global<uint32_t>(0x0095E738);
    decomp::ReturnCdecl(ctx);
}

// R_ClearFrameLists: eax the back end data, ecx 0, edx its view model list's first node field
DECOMP_FUNC(00234CF0) {
    decomp::R_ClearFrameLists();
    ctx.eax = decomp::title_global<uint32_t>(decomp::kBackEnd);
    ctx.ecx = 0;
    ctx.edx = ctx.eax + 0x18;
    decomp::ReturnCdecl(ctx);
}

// RE_SetFarCullDist (dist; cdecl): xmm0 0, xmm1 the distance
DECOMP_FUNC(00235DC0) {
    const float dist = decomp::ArgF(ctx, 0);
    decomp::RE_SetFarCullDist(dist);
    ctx.xmm[0].u[0] = 0, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].u[0] = decomp::Bits(dist), ctx.xmm[1].u[1] = 0, ctx.xmm[1].u[2] = 0, ctx.xmm[1].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// RE_GetFarCullDist: the result on the x87 stack; eax the view, xmm0 and xmm1 the view's and the client's distances
DECOMP_FUNC(00235E90) {
    const float result = decomp::RE_GetFarCullDist();
    ctx.eax = decomp::title_global<uint32_t>(0x0095E378);
    ctx.xmm[0].u[0] = decomp::at<uint32_t>(ctx.eax, 0x1C), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].u[0] = decomp::title_global<uint32_t>(decomp::kFarCull), ctx.xmm[1].u[1] = 0, ctx.xmm[1].u[2] = 0, ctx.xmm[1].u[3] = 0;
    x87_push(ctx, result);
    decomp::ReturnCdecl(ctx);
}

// RE_LoadWorldMap: eax the load handle
DECOMP_FUNC(00236230) {
    decomp::RE_LoadWorldMap();
    ctx.eax = decomp::title_global<uint32_t>(0x0095F6B8);
    decomp::ReturnCdecl(ctx);
}

// R_AddViewModelRefEntity (ent; cdecl): eax the node (0 and ecx 0 when the renderer is down), ecx the back end
// data, edx the old last node
DECOMP_FUNC(002387E0) {
    uint32_t last = 0;
    const uint32_t node = decomp::R_AddViewModelRefEntity(decomp::Arg(ctx, 0), last);
    if (!node) {
        ctx.eax = 0, ctx.ecx = 0;
    } else {
        ctx.eax = node, ctx.ecx = decomp::title_global<uint32_t>(decomp::kBackEnd), ctx.edx = last;
    }
    decomp::ReturnCdecl(ctx);
}

// R_AddRefEntityToScene (esi the entity, the cell on the stack; cdecl): eax the node, ecx the back end data, edx
// the old last node; eax 0 when the renderer is down
DECOMP_FUNC(00238820) {
    uint32_t last = 0;
    const uint32_t node = decomp::R_AddRefEntityToScene(ctx.esi, decomp::Arg(ctx, 0), last);
    if (!node) {
        ctx.eax = 0;
    } else {
        ctx.eax = node, ctx.ecx = decomp::title_global<uint32_t>(decomp::kBackEnd), ctx.edx = last;
    }
    decomp::ReturnCdecl(ctx);
}

// R_SetupEntityOrientation (eax the entity, ecx the view, edx the out): ecx 0 after a copy, eax as R_RotateForEntity
// leaves it
DECOMP_FUNC(00238880) {
    const uint32_t type = decomp::at<uint32_t>(ctx.eax, 0x80);
    ctx.eax = decomp::R_SetupEntityOrientation(ctx.eax, ctx.ecx, ctx.edx);
    if (!(type == 1 || type == 2 || type == 0)) ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// Q_PrintStrlen (edx the string): eax the count, edx where it stopped, cl 0
DECOMP_FUNC(00235CC0) {
    uint32_t end = 0;
    ctx.eax = decomp::Q_PrintStrlen(ctx.edx, end);
    ctx.edx = end;
    ctx.ecx &= ~0xFFu;
    decomp::ReturnCdecl(ctx);
}

namespace {
// R_CullPointAndRadius's registers: eax the result, edx whether a plane crossed; xmm0, xmm1 and xmm3 the last
// plane's distance, minus the radius and the last product
void SetCullRegs(X86Context& ctx, const decomp::CullResult& r) {
    ctx.eax = r.result;
    ctx.edx = r.clipped;
    if (r.tested) {
        decomp::SetXmm(ctx, 0, decomp::Bits(r.dist));
        decomp::SetXmm(ctx, 1, decomp::Bits(r.neg_radius));
        decomp::SetXmm(ctx, 3, decomp::Bits(r.product));
    }
}
}  // namespace

// R_CullPointAndRadius (ecx the point, xmm2 the radius)
DECOMP_FUNC(00235890) {
    SetCullRegs(ctx, decomp::R_CullPointAndRadius(ctx.ecx, ctx.xmm[2].f[0]));
    decomp::ReturnCdecl(ctx);
}

// R_CullLocalPointAndRadius (eax the point, xmm2 the radius): the world point on the game's stack, ecx its address
DECOMP_FUNC(00235910) {
    const uint32_t local = ctx.esp - 0xC;
    float sum = 0, product = 0;
    const decomp::CullResult r = decomp::R_CullLocalPointAndRadius(ctx.eax, ctx.xmm[2].f[0], local, sum, product);
    decomp::SetXmm(ctx, 0, decomp::Bits(sum));
    decomp::SetXmm(ctx, 1, decomp::Bits(product));
    ctx.ecx = local;
    SetCullRegs(ctx, r);
    decomp::ReturnCdecl(ctx);
}

// R_EntityLodDistance (esi the entity): xmm0 the distance, ah the flags of the scale's compare
DECOMP_FUNC(00238750) {
    uint8_t flags = 0;
    uint32_t eax = 0;
    const float lod = decomp::R_EntityLodDistance(ctx.esi, flags, eax);
    ctx.eax = eax;
    ctx.eax = (ctx.eax & 0xFFFF00FFu) | (uint32_t(flags) << 8);
    decomp::SetXmm(ctx, 0, decomp::Bits(lod));
    decomp::ReturnCdecl(ctx);
}

// R_LodDistanceForRadius (ecx the model, the radius on the stack; cdecl): xmm0 the distance; eax the view origin, or
// eax, ecx and edx the squared differences' lanes 1 to 3 at 0; xmm1 to xmm3 as the game's code leaves them
DECOMP_FUNC(0023EDA0) {
    decomp::LodRegs r{};
    const float lod = decomp::R_LodDistanceForRadius(ctx.ecx, decomp::ArgF(ctx, 0), r);
    using decomp::Bits;
    if (r.zero) {
        ctx.eax = Bits(r.sq[1]), ctx.ecx = Bits(r.sq[2]), ctx.edx = Bits(r.sq[3]);
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].u[i] = decomp::title_global<uint32_t>(0x0082E680 + i * 4);
        decomp::SetXmm(ctx, 2, Bits(r.sq[1]), Bits(r.sq[1]), Bits(r.sq[1]), Bits(r.sq[1]));
    } else {
        ctx.eax = 0x0095E3A0;
        ctx.xmm[1].f[0] = r.length;
        for (uint32_t i = 1; i < 4; i++) ctx.xmm[1].u[i] = decomp::title_global<uint32_t>(0x0082E660 + i * 4);
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].u[i] = decomp::title_global<uint32_t>(0x0082E670 + i * 4);
        decomp::SetXmm(ctx, 3, Bits(r.xr), Bits(r.sq[1]), Bits(r.sq[2]), Bits(r.sq[3]));
    }
    decomp::SetXmm(ctx, 0, Bits(lod));
    decomp::ReturnCdecl(ctx);
}

namespace {
// CM_CellForPoint's registers: eax the cell; ecx the side, xmm0 to xmm3 as the game's code leaves them
void SetCellRegs(X86Context& ctx, int32_t cell, const decomp::CellWalk& w) {
    using decomp::Bits;
    ctx.eax = uint32_t(cell);
    if (w.split) decomp::SetXmm(ctx, 2, 0);
    if (w.tested) {
        ctx.ecx = w.side;
        decomp::SetXmm(ctx, 0, Bits(w.dist));
        decomp::SetXmm(ctx, 1, Bits(w.plane_dist), Bits(w.plane_dist), Bits(w.plane_dist), Bits(w.plane_dist));
        decomp::SetXmm(ctx, 3, Bits(w.product1), Bits(w.product1), Bits(w.product1), Bits(w.product1));
    }
}
}  // namespace

// CM_CellForPoint (edx the point, 16-aligned)
DECOMP_FUNC(0023CC80) {
    decomp::CellWalk w;
    const int32_t cell = decomp::CM_CellForPoint(ctx.edx, w);
    SetCellRegs(ctx, cell, w);
    decomp::ReturnCdecl(ctx);
}

// R_CellForViewOrigin: the view origin (0x0095e240, its x again in lane 3) in a 16-aligned slot of the game's frame,
// edx its address; the world must be loaded (0x0095e608, ri.Error otherwise)
DECOMP_FUNC(0023CD30) {
    using decomp::title_global;
    const uint32_t point = ((ctx.esp - 4) & ~15u) - 0x10;
    const uint32_t x = title_global<uint32_t>(0x0095E240);
    decomp::at<uint32_t>(point, 0) = x;
    decomp::at<uint32_t>(point, 4) = title_global<uint32_t>(0x0095E244);
    decomp::at<uint32_t>(point, 8) = title_global<uint32_t>(0x0095E248);
    decomp::at<uint32_t>(point, 0xC) = x;
    decomp::SetXmm(ctx, 1, title_global<uint32_t>(0x0095E244));
    decomp::SetXmm(ctx, 0, x, decomp::at<uint32_t>(point, 4), decomp::at<uint32_t>(point, 8), x);
    ctx.eax = title_global<uint32_t>(0x0095E608);
    if (!ctx.eax) {
        const uint32_t saved = ctx.esp;
        ctx.esp = point;
        decomp::Call(title_global<uint32_t>(0x0095E634), {1, 0x0083C4DC});
        ctx.esp = saved;
    }
    ctx.edx = point;
    decomp::CellWalk w;
    const int32_t cell = decomp::CM_CellForPoint(point, w);
    SetCellRegs(ctx, cell, w);
    decomp::ReturnCdecl(ctx);
}

// R_SetupFog: eax as the game's code leaves it
DECOMP_FUNC(002369C0) {
    ctx.eax = decomp::R_SetupFog();
    decomp::ReturnCdecl(ctx);
}

// RE_DrawText (font, x, y, text, color, scale, a6, a7, a8; cdecl): RE_DrawTextExt (0x23f570) with -1 and 0 put
// before the last three; eax as it leaves it
DECOMP_FUNC(0023FC30) {
    uint32_t a[9];
    for (uint32_t i = 0; i < 9; i++) a[i] = decomp::Arg(ctx, i);
    ctx.eax = a[2], ctx.ecx = a[1], ctx.edx = a[0];
    ctx.eax = decomp::Call(0x0023F570, {a[0], a[1], a[2], a[3], a[4], a[5], 0xFFFFFFFF, 0, a[6], a[7], a[8]});
    decomp::ReturnCdecl(ctx);
}

// RE_TextHeight (font, scale; cdecl): eax the height's bits
DECOMP_FUNC(00237770) {
    ctx.eax = decomp::RE_TextHeight(decomp::Arg(ctx, 0), ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}

