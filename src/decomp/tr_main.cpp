// The renderer front end's small functions (the refexport table GetRefAPI fills at 0x0098f220): the scene and frame
// lists cleared, the far cull distance, the world map, entities put on the frame's lists, the stubs this build leaves
// empty, culling against the view and portals, levels of detail, the world's cells, fog, 2D pictures and text, and
// the cached and default lighting, decompiled.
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

// a 2D picture added to the current scene (when there is one, 0x0090259c) as a quad of the frame: (x, y) to
// (x + w, y + h), texture coordinates (s0, t0) to (s1, t1), the color RE_SetColor kept (0x0095e6d0) and the shader as
// its texture; the quad is built in the game's frame (0x64 bytes) by the NGL quad calls and copied by
// nglListAddQuad. Returns the eax the game's code leaves: 0 with no scene, else nglListAddQuad's
uint32_t RE_StretchPic(const uint32_t a[9]) {
    X86Context& ctx = *t_ctx;
    if (!title_global<uint32_t>(0x0090259C)) return 0;
    const uint32_t quad = ctx.esp - 0x64;
    StackDepth frame(0x64);
    ctx.eax = quad;
    Call(0x0005DDB0, {quad});  // nglInitQuad
    const float x1 = std::bit_cast<float>(a[0]) + std::bit_cast<float>(a[2]);
    const float y1 = std::bit_cast<float>(a[1]) + std::bit_cast<float>(a[3]);
    ctx.eax = quad, ctx.ecx = a[1], ctx.edx = a[0];
    SetXmm(ctx, 0, Bits(x1));
    Call(0x0005DED0, {quad, a[0], a[1], Bits(x1), Bits(y1)});  // nglSetQuadRect
    StackDepth rect_args(0x14);
    ctx.eax = a[5], ctx.ecx = a[4], ctx.edx = quad;
    Call(0x0005DE60, {quad, a[4], a[5], a[6], a[7]});  // the texture coordinates
    StackDepth uv_args(0x14);
    ctx.eax = title_global<uint32_t>(0x0095E6D0), ctx.ecx = quad, ctx.edx = quad;
    Call(0x0005DEB0, {quad, ctx.eax});  // nglSetQuadColor
    StackDepth color_args(8);
    at<uint32_t>(quad, 0x60) = a[8];
    ctx.eax = quad, ctx.ecx = quad, ctx.edx = a[8];
    return Call(0x0005E270, {quad});  // nglListAddQuad
}

// a picture at (x, y, w, h) with its shader: the rectangle put in screen space by the call at 0x0095e6b0 (on the
// arguments in place), then drawn whole by RE_StretchPic (0x2360f0). Returns its eax
uint32_t R_DrawPic(uint32_t args) {
    X86Context& ctx = *t_ctx;
    ctx.eax = args, ctx.ecx = args + 8, ctx.edx = args + 4;
    Call(title_global<uint32_t>(0x0095E6B0), {args, args + 4, args + 8, args + 0xC});
    StackDepth pushed(0x10);
    const uint32_t x = at<uint32_t>(args, 0), y = at<uint32_t>(args, 4), w = at<uint32_t>(args, 8);
    const uint32_t h = at<uint32_t>(args, 0xC), shader = at<uint32_t>(args, 0x10);
    ctx.eax = w, ctx.ecx = y, ctx.edx = x;
    return Call(0x002360F0, {x, y, w, h, 0, 0, 0x3F800000, 0x3F800000, shader});
}

// the color for the pictures that follow (0x0095e6d0, A8R8G8B8 from four floats times 255 at 0x0083eb8c, through
// the C library's _ftol), white (-1) for none. Returns the last _ftol's eax (the caller's with none)
uint32_t RE_SetColor(uint32_t rgba, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    if (!rgba) {
        title_global<uint32_t>(0x0095E6D0) = 0xFFFFFFFF;
        return eax;
    }
    uint32_t color = 0;
    const uint32_t order[4] = {0xC, 0, 4, 8};
    for (uint32_t i = 0; i < 4; i++) {
        if (i) color <<= 8;
        x87_push(ctx, X87(double(at<float>(rgba, order[i])) * double(g(0x0083EB8C))));
        eax = CallRegs(0x001F0BF4, {{&X86Context::esi, rgba}, {&X86Context::edi, color}}, {});  // _ftol
        color |= eax;
    }
    title_global<uint32_t>(0x0095E6D0) = color;
    return eax;
}

// a cell's static models (its list at +0x34: +0 the model, +4 the next) each added once a frame: a model whose
// frame stamp (+0xe4) is not this frame (0x0095e39c) gets it and goes to R_AddStaticModel (0x2438b0, eax the model),
// counted at 0x0095c190. Returns the eax the game's code leaves (lahf's ah from the last compare)
uint32_t R_AddCellModels(uint32_t cell, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    for (uint32_t link = at<uint32_t>(cell, 0x34); link; link = at<uint32_t>(link, 4)) {
        const uint32_t model = at<uint32_t>(link, 0);
        const float frame = float(title_global<int32_t>(0x0095E39C));
        const float stamp = at<float>(model, 0xE4);
        ctx.xmm[0].f[0] = frame;
        SetXmm(ctx, 1, Bits(stamp));
        const uint8_t flags = stamp != stamp ? 0x47 : stamp < frame ? 0x03 : stamp == frame ? 0x42 : 0x02;
        eax = (eax & 0xFFFF00FFu) | (uint32_t(flags) << 8);
        if (stamp == frame) continue;
        at<float>(model, 0xE4) = frame;
        eax = CallEax(0x002438B0, model, {});
        title_global<uint32_t>(0x0095C190) += 1;
    }
    return eax;
}

// an instance's color (four floats, or none) put in the frame's scratch memory (0x009025a8, 16-aligned) and its slot
// (0x00902908) marked in the instance's state (+0: a mask at +0, the slots' pointers from +8). Returns the copy (0
// when the scratch pointer was 0); `state` the state as read again for the slot's store
uint32_t R_SetInstanceColor(uint32_t color, uint32_t inst, uint32_t& state) {
    const uint32_t copy = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = copy + 0x10;
    if (copy) {
        // through xmm0, which keeps it
        for (uint32_t i = 0; i < 4; i++) t_ctx->xmm[0].u[i] = at<uint32_t>(color, i * 4);
        for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(copy, i) = t_ctx->xmm[0].u[i / 4];
    }
    const uint32_t mask = at<uint32_t>(inst, 0);
    const uint32_t slot = title_global<uint32_t>(0x00902908);
    const uint32_t bits = at<uint32_t>(mask, 0) | (1u << (slot & 31));
    const uint32_t second = at<uint32_t>(mask, 4);
    at<uint32_t>(mask, 0) = bits;
    at<uint32_t>(mask, 4) = second;
    state = at<uint32_t>(inst, 0);
    at<uint32_t>(state, 8 + slot * 4) = copy;
    return copy;
}

// the lighting a model cached (+0 its ambient color, +0x60 its count of directional lights: their colors from +0xc,
// 16 bytes each, their directions from +0x3c, 12 bytes each) handed to NGL: the ambient color (nglSetAmbientColor
// 0x6f8d0), then each light (nglAddDirectionalLight 0x6f960, light set -1) from 16-byte copies in the game's frame.
// Returns the light count (eax)
uint32_t R_ApplyCachedLighting(uint32_t lighting) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = ((ctx.esp - 4) & ~15u);
    const uint32_t dir = frame - 0x10, color = frame - 0x20;
    {
        const uint32_t saved = ctx.esp;
        ctx.esp = frame - 0x30;
        ctx.eax = at<uint32_t>(lighting, 8), ctx.ecx = at<uint32_t>(lighting, 4), ctx.edx = at<uint32_t>(lighting, 0);
        Call(0x0006F8D0, {ctx.edx, ctx.ecx, ctx.eax});
        ctx.esp = saved;
    }
    const int32_t count = at<int32_t>(lighting, 0x60);
    at<uint32_t>(frame - 0x24, 0) = 0;
    if (count <= 0) return uint32_t(count);
    int32_t i = 0;
    do {
        for (uint32_t k = 0; k < 0x10; k += 4) {
            at<uint32_t>(dir, k) = at<uint32_t>(lighting, 0x3C + i * 0xC + k);
            at<uint32_t>(color, k) = at<uint32_t>(lighting, 0xC + i * 0x10 + k);
        }
        for (uint32_t k = 0; k < 4; k++) ctx.xmm[0].u[k] = at<uint32_t>(color, k * 4);
        const uint32_t saved = ctx.esp;
        ctx.esp = frame - 0x30;
        ctx.eax = color, ctx.ecx = dir;
        Call(0x0006F960, {0xFFFFFFFF, dir, color});
        ctx.esp = saved;
        i++;
        at<int32_t>(frame - 0x24, 0) = i;
    } while (i < at<int32_t>(lighting, 0x60));
    return uint32_t(i);
}

// the renderer's default configuration (glConfig at 0x0095e740): its strings, 640 x 480, 60 Hz, the rest cleared
void GLimp_Init() {
    title_global<uint32_t>(0x0095E760) = 0x18;
    title_global<uint32_t>(0x0095E764) = 0x18;
    title_global<uint32_t>(0x0095E774) = title_global<uint32_t>(0x0083EB20);
    title_global<uint32_t>(0x0095E740) = 0x0083C0E8;
    title_global<uint32_t>(0x0095E744) = 0x0083C0D8;
    title_global<uint32_t>(0x0095E748) = 0x0083C0CC;
    title_global<uint32_t>(0x0095E74C) = 0x0083C0A8;
    title_global<uint32_t>(0x0095E750) = 0x0083C0A0;
    title_global<uint32_t>(0x0095E754) = 0x200;
    title_global<uint32_t>(0x0095E758) = 2;
    title_global<uint32_t>(0x0095E75C) = 8;
    title_global<uint32_t>(0x0095E768) = 8;
    title_global<uint32_t>(0x0095E76C) = 0;
    title_global<uint32_t>(0x0095E770) = 0;
    for (uint32_t a = 0x0095E778; a <= 0x0095E7C0; a += 4) title_global<uint32_t>(a) = 0;
    title_global<uint32_t>(0x0095E7C4) = 0x280;
    title_global<uint32_t>(0x0095E7C8) = 0x1E0;
    title_global<uint32_t>(0x0095E7CC) = title_global<uint32_t>(0x0083EB80);
    title_global<uint32_t>(0x0095E7D0) = 0x3C;
    title_global<uint32_t>(0x0095E7D4) = 0;
    title_global<uint32_t>(0x0095E7D8) = 0;
    title_global<uint32_t>(0x0095E7DC) = 0;
}

// the fog pass queued: a scene pushed (nglPushScene 0x62fc0) with no clearing (0x5e430, 0x5e4b0, 0x5e490 each 0), the
// fog's draw R_DrawFogPass (0x45850) put on it as a custom node with the sort key (1, 0.0) kept in the game's frame,
// and the scene popped (0x5e730). Returns its eax
uint32_t R_AddFogPass() {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t key = entry - 8;
    at<uint32_t>(key, 0) = 1;
    at<float>(key, 4) = 0.0f;
    SetXmm(ctx, 0, 0);
    ctx.esp = key;
    Call(0x00062FC0, {0});
    ctx.esp -= 4;
    Call(0x0005E430, {0});
    ctx.esp -= 4;
    Call(0x0005E4B0, {0});
    ctx.esp -= 4;
    Call(0x0005E490, {0});
    ctx.esp -= 4;
    ctx.eax = key;
    Call(0x00062A10, {0x00045850, 0, key});
    ctx.esp -= 0xC;
    const uint32_t eax = Call(0x0005E730, {});
    ctx.esp = entry;
    return eax;
}

// a portal's winding (+0x18 its points, 16 bytes each, +0x1c their count) against `count` planes (0x14 bytes each:
// the normal and its distance at +0xc): culled (1) when every point lies on or behind one plane, else 0
struct PortalCull {
    uint32_t result;
    uint32_t points_left, plane;  // ecx and edx as the game's code leaves them; eax's point when culled
    bool tested;                  // a point was tested: xmm0 its dot product, xmm1 its last product
    float dot, product;
};
PortalCull R_CullPortal(uint32_t portal, uint32_t count, uint32_t planes) {
    PortalCull r{};
    r.plane = planes;
    if (!count) return r;
    const uint32_t points = at<uint32_t>(portal, 0x18);
    const uint32_t n = at<uint32_t>(portal, 0x1C);
    for (uint32_t left = count; left; left--, r.plane += 0x14) {
        uint32_t p = points, k = n;
        for (; k; k--, p += 0x10) {
            float d = at<float>(p, 8) * at<float>(r.plane, 8);
            float t = at<float>(p, 4) * at<float>(r.plane, 4);
            d = d + t;
            t = at<float>(p, 0) * at<float>(r.plane, 0);
            d = d + t;
            r.tested = true, r.dot = d, r.product = t;
            if (d > at<float>(r.plane, 0xC)) break;
        }
        r.points_left = k;
        if (!k) {
            r.result = 1;
            return r;
        }
    }
    return r;
}

// a filled rectangle drawn with a shader: a quad built in the game's frame (nglInitQuad, its texture the shader,
// corners (x0, y0) and (x1, y1), the color A8R8G8B8 from the four floats at `color` times 255 through _ftol) added to
// the current scene (nglListAddQuad). Returns its eax
uint32_t R_DrawFilledRect(uint32_t color, const uint32_t a[5]) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t quad = entry - 0x64;
    ctx.esp = entry - 0x68;
    ctx.eax = quad;
    Call(0x0005DDB0, {quad});  // nglInitQuad
    ctx.esp = entry - 0x6C;
    ctx.ecx = a[4], ctx.edx = quad;
    Call(0x0005DF20, {quad, a[4]});  // nglSetQuadTexture
    ctx.esp = entry - 0x74;
    ctx.eax = a[0], ctx.ecx = quad, ctx.edx = a[1];
    Call(0x0005DED0, {quad, a[0], a[1], a[2], a[3]});  // nglSetQuadRect
    ctx.esp = entry - 0x88;
    uint32_t packed = 0, eax = 0;
    const uint32_t order[4] = {0xC, 0, 4, 8};
    for (uint32_t i = 0; i < 4; i++) {
        if (i) packed <<= 8;
        x87_push(ctx, X87(double(at<float>(color, order[i])) * double(g(0x0083EB8C))));
        eax = CallRegs(0x001F0BF4, {{&X86Context::edi, packed}}, {});  // _ftol
        packed |= eax;
    }
    const uint32_t saved_edi = ctx.edi;
    ctx.edi = packed;
    ctx.eax = eax, ctx.edx = quad;
    Call(0x0005DEB0, {quad, packed});  // nglSetQuadColor
    ctx.esp = entry - 0x90;
    ctx.eax = quad;
    const uint32_t r = Call(0x0005E270, {quad});  // nglListAddQuad
    ctx.edi = saved_edi;
    ctx.esp = entry;
    return r;
}

// the default lighting: a directional light down the direction kept at 0x0098bc70 (0, c, c, 0 with c at 0x0083ef70,
// set once) in the default color (0x0098bc60: 0x0083ef64..0x0083ef6c and 0, set once; flags at 0x0098bc80) times the
// constant at 0x0083ef60, and the ambient color the default color times the scale at 0x008db118. Returns the eax
// nglSetAmbientColor leaves
uint32_t R_SetDefaultLighting() {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = (ctx.esp - 4) & ~15u;
    uint32_t flags = title_global<uint32_t>(0x0098BC80);
    if (!(flags & 1)) {
        flags |= 1;
        const uint32_t c = title_global<uint32_t>(0x0083EF70);
        title_global<uint32_t>(0x0098BC80) = flags;
        const uint32_t dir[4] = {0, c, c, 0};
        for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(0x0098BC70 + i * 4) = dir[i];
    }
    if (!(flags & 2)) {
        flags |= 2;
        title_global<uint32_t>(0x0098BC80) = flags;
        const uint32_t col[4] = {title_global<uint32_t>(0x0083EF64), title_global<uint32_t>(0x0083EF68),
                                 title_global<uint32_t>(0x0083EF6C), 0};
        for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(0x0098BC60 + i * 4) = col[i];
    }
    const uint32_t local = frame - 0x30;
    const float scale = g(0x0083EF60);
    X86Xmm color;
    for (uint32_t i = 0; i < 4; i++) color.f[i] = g(0x0098BC60 + i * 4) * scale;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(local, i * 4) = color.u[i];
    ctx.esp = local;
    ctx.eax = local;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].f[i] = scale;
    ctx.xmm[1] = color;
    Call(0x0006F960, {0xFFFFFFFF, 0x0098BC70, local});  // nglAddDirectionalLight
    const float ambient_scale = g(0x008DB118);
    X86Xmm ambient;
    for (uint32_t i = 0; i < 4; i++) ambient.f[i] = g(0x0098BC60 + i * 4) * ambient_scale;
    for (uint32_t slot : {local, frame - 0x20, frame - 0x10})
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(slot, i * 4) = ambient.u[i];
    ctx.esp = frame - 0x3C;
    ctx.eax = ambient.u[0], ctx.ecx = ambient.u[2], ctx.edx = ambient.u[1];
    ctx.xmm[0] = ambient;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].f[i] = ambient_scale;
    const uint32_t eax = Call(0x0006F8D0, {ambient.u[0], ambient.u[1], ambient.u[2]});  // nglSetAmbientColor
    return eax;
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

// RE_StretchPic (x, y, w, h, s0, t0, s1, t1, shader; cdecl)
DECOMP_FUNC(002360F0) {
    uint32_t a[9];
    for (uint32_t i = 0; i < 9; i++) a[i] = decomp::Arg(ctx, i);
    ctx.eax = decomp::RE_StretchPic(a);
    decomp::ReturnCdecl(ctx);
}

// R_DrawPic (x, y, w, h, shader; cdecl): eax as RE_StretchPic leaves it
DECOMP_FUNC(00237590) {
    ctx.eax = decomp::R_DrawPic(ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// RE_SetColor (rgba; cdecl)
DECOMP_FUNC(002361A0) {
    ctx.eax = decomp::RE_SetColor(decomp::Arg(ctx, 0), ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// R_AddCellModels (eax the cell)
DECOMP_FUNC(00243FD0) {
    ctx.eax = decomp::R_AddCellModels(ctx.eax, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// R_SetInstanceColor (ecx the color, esi the instance): eax the copy, ecx the slot, edx the state
DECOMP_FUNC(0023B2E0) {
    uint32_t state = 0;
    ctx.eax = decomp::R_SetInstanceColor(ctx.ecx, ctx.esi, state);
    ctx.ecx = decomp::title_global<uint32_t>(0x00902908);
    ctx.edx = state;
    decomp::ReturnCdecl(ctx);
}

// R_ApplyCachedLighting (esi the cached lighting): eax the light count
DECOMP_FUNC(0023C380) {
    ctx.eax = decomp::R_ApplyCachedLighting(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// GLimp_Init: eax 0, ecx 8, xmm0 the constant at 0x0083eb80
DECOMP_FUNC(00235AD0) {
    decomp::GLimp_Init();
    ctx.eax = 0, ctx.ecx = 8;
    decomp::SetXmm(ctx, 0, decomp::title_global<uint32_t>(0x0083EB80));
    decomp::ReturnCdecl(ctx);
}

// R_AddFogPass: eax as nglPopScene leaves it
DECOMP_FUNC(00045EF0) {
    ctx.eax = decomp::R_AddFogPass();
    decomp::ReturnCdecl(ctx);
}

// R_CullPortal (eax the portal, ecx the plane count, edx the planes): eax 1 when culled, else 0; ecx and edx as the
// loops leave them; xmm0 and xmm1 the last point's dot product and last product
DECOMP_FUNC(00235E30) {
    const decomp::PortalCull r = decomp::R_CullPortal(ctx.eax, ctx.ecx, ctx.edx);
    if (ctx.ecx) {
        if (r.result) ctx.ecx = 0;
        else ctx.ecx = r.points_left;
        ctx.edx = r.plane;
    }
    if (r.tested) {
        decomp::SetXmm(ctx, 0, decomp::Bits(r.dot));
        decomp::SetXmm(ctx, 1, decomp::Bits(r.product));
    }
    ctx.eax = r.result;
    decomp::ReturnCdecl(ctx);
}

// R_DrawFilledRect (esi the color; x0, y0, x1, y1, shader; cdecl): eax as nglListAddQuad leaves it
DECOMP_FUNC(0023B230) {
    uint32_t a[5];
    for (uint32_t i = 0; i < 5; i++) a[i] = decomp::Arg(ctx, i);
    ctx.eax = decomp::R_DrawFilledRect(ctx.esi, a);
    decomp::ReturnCdecl(ctx);
}

// R_SetDefaultLighting: eax as nglSetAmbientColor leaves it
DECOMP_FUNC(0023CDA0) {
    const uint32_t entry = ctx.esp;
    ctx.eax = decomp::R_SetDefaultLighting();
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

// Two 4x4 matrices multiplied.
namespace decomp {

// out = a * b (row-major 4x4 floats, row by row, each element summed in the game's order; out may be a or b, read
// as the game's code reads them). Returns the last element and the last product
void myGLMultMatrix(uint32_t a, uint32_t b, uint32_t out, float& last, float& last_product) {
    auto B = [&](uint32_t i) { return at<float>(b, i * 4); };
    for (uint32_t row = 0; row < 4; row++) {
        const uint32_t A = a + row * 16, O = out + row * 16;
        auto R = [&](uint32_t i) { return at<float>(A, i * 4); };
        float t, p;
        t = R(2) * B(8);
        p = B(12) * R(3);
        t = t + p;
        p = B(4) * R(1);
        t = t + p;
        p = R(0) * B(0);
        t = t + p;
        at<float>(O, 0) = t;
        t = R(3) * B(13);
        p = R(1) * B(5);
        t = t + p;
        p = B(9) * R(2);
        t = t + p;
        p = R(0) * B(1);
        t = t + p;
        at<float>(O, 4) = t;
        t = R(3) * B(14);
        p = R(1) * B(6);
        t = t + p;
        p = R(0) * B(2);
        t = t + p;
        p = B(10) * R(2);
        t = t + p;
        at<float>(O, 8) = t;
        p = R(3) * B(15);
        t = B(11) * R(2);
        t = t + p;
        p = R(1) * B(7);
        t = t + p;
        p = B(3) * R(0);
        t = t + p;
        at<float>(O, 0xC) = t;
        last = t, last_product = p;
    }
}

}  // namespace decomp

// myGLMultMatrix (eax a, ecx b, edx out): eax and edx past their last rows (+0x48), xmm0 the last element, xmm1 the
// last product
DECOMP_FUNC(002352C0) {
    float last = 0.0f, product = 0.0f;
    decomp::myGLMultMatrix(ctx.eax, ctx.ecx, ctx.edx, last, product);
    ctx.eax += 0x48, ctx.edx += 0x48;
    ctx.xmm[0].f[0] = last, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].f[0] = product, ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

namespace decomp {

// RE_DrawQuadPic: a 2D quad with four free corners added to the current scene (when there is one): the quad built in
// a frame (nglInitQuad 0x5ddb0, the colour 0x0095e6d0 by nglSetQuadColor 0x5deb0), corners 0, 1, 3, 2 from the eight
// position floats and the eight texture coordinates in that order, the shader as its texture, then nglListAddQuad
void RE_DrawQuadPic(uint32_t pos, uint32_t uv, uint32_t shader) {
    if (!title_global<uint32_t>(0x0090259C)) return;
    GuestArray<uint32_t, 25> frame({});
    const uint32_t quad = frame.addr();
    Call(0x0005DDB0, {quad});
    Call(0x0005DEB0, {quad, title_global<uint32_t>(0x0095E6D0)});
    const uint32_t corner[4] = {0, 0x14, 0x3C, 0x28};  // the quad's vertices for the corners in the arguments' order
    for (uint32_t i = 0; i < 4; i++) {
        at<uint32_t>(quad, corner[i]) = at<uint32_t>(pos, i * 8);
        at<uint32_t>(quad, corner[i] + 4) = at<uint32_t>(pos, i * 8 + 4);
        at<uint32_t>(quad, corner[i] + 8) = at<uint32_t>(uv, i * 8);
        at<uint32_t>(quad, corner[i] + 0xC) = at<uint32_t>(uv, i * 8 + 4);
    }
    at<uint32_t>(quad, 0x60) = shader;
    Call(0x0005E270, {quad});
}

}  // namespace decomp

// RE_DrawQuadPic (positions, texture coordinates, shader; cdecl)
DECOMP_FUNC(00235FF0) {
    using decomp::Arg;
    decomp::RE_DrawQuadPic(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

namespace decomp {

// RE_StretchPicRotate: a 2D picture rotated about its centre added to the current scene (when there is one): the
// angle in degrees to radians (0x0083ed00, 0x0083ecfc) through the game's sine and cosine (0x110f0: eax and ecx the
// two results, the angle on the stack), the quad built in the game's frame (nglInitQuad 0x5ddb0, its texture
// coordinates by nglSetQuadUV 0x5de60, the colour 0x0095e6d0 by nglSetQuadColor 0x5deb0), its four corners the
// half sizes rotated about the centre, the shader as its texture, then nglListAddQuad. `e` is the game's stack
// pointer at entry: the frame is the game's own (e - 0x7c) and each call is made at the game's depth, its arguments
// left on the stack as the game leaves them, so the quad's address (eax at nglListAddQuad, which the game returns)
// is the game's. Returns eax and leaves xmm0 as the game does (0 without a scene)
uint32_t RE_StretchPicRotate(uint32_t args, uint32_t e) {
    if (!title_global<uint32_t>(0x0090259C)) return 0;
    const auto arg = [args](uint32_t i) { return at<uint32_t>(args, i * 4); };
    const auto argf = [args](uint32_t i) { return at<float>(args, i * 4); };
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    // the game's frame: +0 the centre's y, +4 its x, +8 half the width, +0xc and +0x10 the cosine and sine, +0x14
    // half the height, +0x18 the quad
    const uint32_t f = e - 0x7C, quad = f + 0x18;
    float radians = argf(8) * g(0x0083ED00);
    radians = radians * g(0x0083ECFC);
    c.esp = f;
    CallRegs(0x000110F0, {{&X86Context::eax, f + 0x10}, {&X86Context::ecx, f + 0xC}}, {Bits(radians)});
    const float half = g(0x0083EB24);
    const float hw = argf(2) * half;
    const float hh = argf(3) * half;
    const float cx = hw + argf(0);
    const float cy = hh + argf(1);
    at<float>(f, 8) = hw, at<float>(f, 0x14) = hh, at<float>(f, 4) = cx, at<float>(f, 0) = cy;
    c.esp = f - 4;
    Call(0x0005DDB0, {quad});
    c.esp = f - 8;
    Call(0x0005DE60, {quad, arg(4), arg(5), arg(6), arg(7)});
    c.esp = f - 0x1C;
    Call(0x0005DEB0, {quad, title_global<uint32_t>(0x0095E6D0)});
    const float co = at<float>(f, 0xC), si = at<float>(f, 0x10);
    const float hw_c = at<float>(f, 8) * co;
    const float hw_s = at<float>(f, 8) * si;
    const float hh_c = at<float>(f, 0x14) * co;
    const float hh_s = at<float>(f, 0x14) * si;
    const float a = 0.0f - hh_s;
    const float x0 = at<float>(f, 4) - hw_c;
    const float y0 = at<float>(f, 0) - hw_s;
    at<float>(quad, 0) = x0 - a;
    at<float>(quad, 4) = y0 - hh_c;
    float v = hw_c + at<float>(f, 4);
    at<float>(quad, 0x14) = v - a;
    v = hw_s + at<float>(f, 0);
    at<float>(quad, 0x18) = v - hh_c;
    v = a + hw_c;
    const float x3 = v + at<float>(f, 4);
    v = hh_c + hw_s;
    at<uint32_t>(quad, 0x60) = arg(9);
    at<float>(quad, 0x3C) = x3;
    const float y3 = v + at<float>(f, 0);
    at<float>(quad, 0x28) = x0 + a;
    at<float>(quad, 0x2C) = y0 + hh_c;
    at<float>(quad, 0x40) = y3;
    // eax holds the quad and xmm0 `a` at the call; nglListAddQuad may change both
    c.esp = f - 0x24;
    c.eax = quad;
    c.xmm[0].u[0] = Bits(a), c.xmm[0].u[1] = 0, c.xmm[0].u[2] = 0, c.xmm[0].u[3] = 0;
    const uint32_t r = Call(0x0005E270, {quad});
    c.esp = saved;
    return r;
}

// DObj_GetBounds: a model's bounds (its +0x38: mins at +0, maxs at +0x10) copied out; a model without them leaves
// the three words of the game's frame (`frame`, never written) in both. Returns the bounds and the last word
uint32_t DObj_GetBounds(uint32_t model, uint32_t mins, uint32_t maxs, uint32_t frame, uint32_t& last) {
    const uint32_t bounds = at<uint32_t>(model, 0x38);
    uint32_t lo[3], hi[3];
    for (uint32_t i = 0; i < 3; i++) {
        lo[i] = bounds ? at<uint32_t>(bounds, i * 4) : at<uint32_t>(frame, i * 4);
        hi[i] = bounds ? at<uint32_t>(bounds, 0x10 + i * 4) : at<uint32_t>(frame, i * 4);
    }
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(mins, i * 4) = lo[i];
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(maxs, i * 4) = hi[i];
    last = hi[2];
    return bounds;
}

// R_SetFogColor: the fog's colour (0x008db10c..0x008db114) from three bytes as integers, each times 1/255
// (0x0083eb30)
void R_SetFogColor(int32_t r, int32_t g8, int32_t b) {
    const float scale = g(0x0083EB30);
    title_global<float>(0x008DB10C) = float(r) * scale;
    title_global<float>(0x008DB110) = float(g8) * scale;
    title_global<float>(0x008DB114) = float(b) * scale;
}

}  // namespace decomp

// RE_StretchPicRotate (x, y, w, h, s0, t0, s1, t1, angle, shader; cdecl): eax and xmm0 as the game leaves them
DECOMP_FUNC(00240590) {
    ctx.eax = decomp::RE_StretchPicRotate(ctx.esp + 4, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// DObj_GetBounds (model; edx mins, ecx maxs): eax the bounds, xmm0 the last word copied
DECOMP_FUNC(0023BE90) {
    uint32_t last = 0;
    ctx.eax = decomp::DObj_GetBounds(decomp::Arg(ctx, 0), ctx.edx, ctx.ecx, ctx.esp - 0xC, last);
    ctx.xmm[0].u[0] = last, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// R_SetFogColor (r, g, b; cdecl): xmm0 the scale, xmm1 the last colour
DECOMP_FUNC(00238350) {
    using decomp::Arg;
    decomp::R_SetFogColor(int32_t(Arg(ctx, 0)), int32_t(Arg(ctx, 1)), int32_t(Arg(ctx, 2)));
    ctx.xmm[0].u[0] = decomp::title_global<uint32_t>(0x0083EB30);
    ctx.xmm[1].u[0] = decomp::title_global<uint32_t>(0x008DB114);
    decomp::ReturnCdecl(ctx);
}

namespace decomp {
namespace {

// the effects list being sorted (0x00988804) and an effect's sort key: its system's (+4) +0x50, -1 without one
uint32_t FxAt(int32_t i) { return at<uint32_t>(title_global<uint32_t>(0x00988804), uint32_t(i) * 4); }
void FxSet(int32_t i, uint32_t v) { at<uint32_t>(title_global<uint32_t>(0x00988804), uint32_t(i) * 4) = v; }
uint32_t FxKey(uint32_t effect) {
    const uint32_t system = at<uint32_t>(effect, 4);
    return system ? at<uint32_t>(system, 0x50) : 0xFFFFFFFFu;
}

}  // namespace

// FX_SortEffects_r: the effects lo..hi (0x00988804) sorted by their keys, quicksort leaving runs of five or fewer:
// the median of the first, middle and last moved before the last as the pivot, the two scans from either end swapping
// until they cross, the pivot put back, the left part sorted by recursion and the right part by the loop. Returns
// what the game leaves in eax: the span of the last part left (hi - lo of the call that ends it)
uint32_t FX_SortEffects_r(int32_t lo, int32_t hi) {
    uint32_t result = uint32_t(hi - lo);
    while (hi - lo > 4) {
        const int32_t mid = (lo + hi) / 2;
        if (FxKey(FxAt(lo)) > FxKey(FxAt(mid))) {
            const uint32_t t = FxAt(lo);
            FxSet(lo, FxAt(mid));
            FxSet(mid, t);
        }
        if (FxKey(FxAt(lo)) > FxKey(FxAt(hi))) {
            const uint32_t t = FxAt(lo);
            FxSet(lo, FxAt(hi));
            FxSet(hi, t);
        }
        if (FxKey(FxAt(mid)) > FxKey(FxAt(hi))) {
            const uint32_t t = FxAt(mid);
            FxSet(mid, FxAt(hi));
            FxSet(hi, t);
        }
        const uint32_t m = FxAt(mid);
        FxSet(mid, FxAt(hi - 1));
        FxSet(hi - 1, m);
        const uint32_t pivot = FxKey(FxAt(hi - 1));
        int32_t i = lo, j = hi - 1;
        for (;;) {
            do i++; while (FxKey(FxAt(i)) < pivot);
            do j--; while (FxKey(FxAt(j)) > pivot);
            const uint32_t t = FxAt(i);
            if (j < i) {
                FxSet(i, FxAt(hi - 1));
                FxSet(hi - 1, t);
                break;
            }
            FxSet(i, FxAt(j));
            FxSet(j, t);
        }
        result = FX_SortEffects_r(lo, j);
        lo = i + 1;
    }
    return result;
}

}  // namespace decomp

// FX_SortEffects_r (lo, hi; cdecl): eax as the game leaves it
DECOMP_FUNC(00238390) {
    using decomp::Arg;
    ctx.eax = decomp::FX_SortEffects_r(int32_t(Arg(ctx, 0)), int32_t(Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

namespace decomp {

// FX_PlayBoltedEffect: an effect played at an origin (eax), or at an entity's bone: the bolt (the origin then three
// axes, zero) filled in by FX_GetBoltMatrix (0x2463c0: edi the bolt; entity, bone) when there is an entity, nothing
// played when that fails; then the effect spawned (FX_SpawnEffect 0x23c040) with a matrix of the three axes and the
// origin, each row's w its x, the entity, owner and bone, and whether there is a bone (the low byte of the word the
// game pushes, its upper bytes eax's). Returns the effect, or 0
uint32_t FX_PlayBoltedEffect(uint32_t origin, uint32_t effect, uint32_t entity, uint32_t owner, uint32_t bone) {
    GuestArray<uint32_t, 12> bolt({});
    const uint32_t b = bolt.addr();
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(b, i * 4) = at<uint32_t>(origin, i * 4);
    for (uint32_t i = 3; i < 12; i++) at<float>(b, i * 4) = 0.0f;
    uint32_t eax = origin;
    if (entity) {
        eax = CallReg(&X86Context::edi, b, 0x002463C0, {entity, bone});
        if ((eax & 0xFF) == 0) return 0;
    }
    GuestArray<uint32_t, 16> matrix({});
    const uint32_t m = matrix.addr();
    const uint32_t rows[4] = {3, 6, 9, 0};  // the axes, then the origin
    for (uint32_t r = 0; r < 4; r++) {
        for (uint32_t i = 0; i < 3; i++) at<uint32_t>(m, r * 16 + i * 4) = at<uint32_t>(b, (rows[r] + i) * 4);
        at<uint32_t>(m, r * 16 + 12) = at<uint32_t>(b, rows[r] * 4);
    }
    const uint32_t has_bone = (eax & ~0xFFu) | (bone != 0 ? 1u : 0u);
    return Call(0x0023C040, {effect, m, entity, owner, bone, has_bone});
}

}  // namespace decomp

// FX_PlayBoltedEffect (eax the origin; effect, entity, owner, bone; cdecl): eax the effect or 0
DECOMP_FUNC(00247190) {
    using decomp::Arg;
    ctx.eax = decomp::FX_PlayBoltedEffect(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

namespace decomp {

// FX_GetEntityTagOrigin: where an effect on an entity (a handle: the index in its low 12 bits into the entity table
// 0x0097a968, eight bytes an entry, the serial above them checked against the entry's) starts: its "tag_flash"-like
// tag (the script string 0x008389c0 looked up once by 0x292fe0, kept at 0x0098e954, bit 0 of 0x0098e958 the guard)
// on the entity's model, through the player's view model (0x27f920 with the client's DObj, client info 0x00975fa8
// by byte +3 of the entity, 0xc4 bytes each) for the player's entity (0x0095f534 +4), else the entity's DObj
// (+0x22c, 0x284d00); without the tag the entity's origin (+0x140). +0xc of `out` set to 1 either way. Every call
// gets the registers the game has at it and is made at the game's depth, the tag's matrix in the game's frame (`e`
// the game's stack pointer at entry). Returns what the game leaves in eax; xmm0 the origin's z when the tag is found
uint32_t FX_GetEntityTagOrigin(uint32_t out, uint32_t handle, uint32_t e) {
    const uint32_t index = handle & 0xFFF;
    uint32_t ent = 0;
    if (index < 0x540 && (handle >> 12) == title_global<uint32_t>(0x0097A96C + index * 8)) ent = title_global<uint32_t>(0x0097A968 + index * 8);
    uint32_t info = 0x00975FA8 + uint32_t(at<uint8_t>(ent, 3)) * 0xC4;
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    const uint32_t m = e - 0x40;  // the tag's matrix, its origin at +0x30
    c.esp = e - 0x50;
    uint32_t name;
    if (!(title_global<uint8_t>(0x0098E958) & 1)) {
        title_global<uint32_t>(0x0098E958) |= 1;
        name = CallRegs(0x00292FE0, {{&X86Context::eax, title_global<uint32_t>(0x0098E958)}, {&X86Context::ecx, index < 0x540 ? handle >> 12 : handle},
                                     {&X86Context::edx, 0x008389C0}, {&X86Context::ebx, 1}, {&X86Context::esi, ent},
                                     {&X86Context::edi, info}, {&X86Context::ebp, out}}, {});
        title_global<uint32_t>(0x0098E954) = name;
    } else {
        name = title_global<uint32_t>(0x0098E954);
    }
    uint32_t found = 0;
    const uint32_t player = title_global<uint32_t>(0x0095F534);
    if (at<uint32_t>(player, 4) == ent) {
        info = at<uint32_t>(info, 0);
        if (info) {
            found = CallRegs(0x0027F920, {{&X86Context::eax, name}, {&X86Context::ecx, player}, {&X86Context::edx, m},
                                          {&X86Context::ebx, 1}, {&X86Context::esi, ent}, {&X86Context::edi, info},
                                          {&X86Context::ebp, out}}, {m});
        }
    } else {
        const uint32_t dobj = at<uint32_t>(ent, 0x22C);
        if (dobj) {
            found = CallRegs(0x00284D00, {{&X86Context::eax, name}, {&X86Context::ecx, dobj}, {&X86Context::edx, m},
                                          {&X86Context::ebx, 1}, {&X86Context::esi, ent}, {&X86Context::edi, info},
                                          {&X86Context::ebp, out}}, {ent, m});
        }
    }
    c.esp = saved;
    if (found) {
        c.xmm[0].u[0] = at<uint32_t>(m, 0x38), c.xmm[0].u[1] = 0, c.xmm[0].u[2] = 0, c.xmm[0].u[3] = 0;
        at<uint32_t>(out, 0) = at<uint32_t>(m, 0x30);
        at<uint32_t>(out, 4) = at<uint32_t>(m, 0x34);
        at<uint8_t>(out, 0xC) = 1;
        at<uint32_t>(out, 8) = at<uint32_t>(m, 0x38);
        return found;
    }
    const uint32_t x = at<uint32_t>(ent, 0x140);
    at<uint32_t>(out, 0) = x;
    at<uint32_t>(out, 4) = at<uint32_t>(ent, 0x144);
    at<uint8_t>(out, 0xC) = 1;
    at<uint32_t>(out, 8) = at<uint32_t>(ent, 0x148);
    return x;
}

}  // namespace decomp

// FX_GetEntityTagOrigin (out, handle; stdcall): eax and xmm0 as the game leaves them
DECOMP_FUNC(002462B0) {
    using decomp::Arg;
    ctx.eax = decomp::FX_GetEntityTagOrigin(Arg(ctx, 0), Arg(ctx, 1), ctx.esp);
    ctx.esp += 4 + 8;
}

namespace decomp {

// R_FindEffectByName: an effect looked up by name in the stream system's effects (Stream_FindEffect 0x290150 on
// 0x0095f630 and the zone manager's (0x0095f638) +0x34, register ebx the name's key), the key built from the name by
// 0x11060 in the game's frame (`e` the stack pointer at entry: the key at e - 0x20, a flag byte at e - 0x24 cleared
// and passed as the word it is part of). Returns the effect
uint32_t R_FindEffectByName(uint32_t name, uint32_t e) {
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    const uint32_t key = e - 0x20, flag = e - 0x24;
    c.esp = e - 0x28;
    CallRegs(0x00011060, {{&X86Context::eax, name}, {&X86Context::ecx, key}}, {name});
    at<uint8_t>(flag, 0) = 0;
    const uint32_t word = at<uint32_t>(flag, 0);
    const uint32_t effects = title_global<uint32_t>(0x0095F630);
    const uint32_t zones = at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34);
    const uint32_t r = CallRegs(0x00290150, {{&X86Context::eax, effects}, {&X86Context::ecx, title_global<uint32_t>(0x0095F638)},
                                             {&X86Context::edx, word}, {&X86Context::ebx, key}},
                                {effects, zones, 0, word});
    c.esp = saved;
    return r;
}

}  // namespace decomp

// R_FindEffectByName: the name in eax; eax the effect
DECOMP_FUNC(0023E680) {
    ctx.eax = decomp::R_FindEffectByName(ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}
