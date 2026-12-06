// The renderer front end's small functions (the refexport table GetRefAPI fills at 0x0098f220): the scene and frame
// lists cleared, the far cull distance, the world map, entities put on the frame's lists and
// the stubs this build leaves empty, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The frame's back end data (its pointer at 0x008db128) starts with two entity lists, each a count and a list head
// whose first node points back at the head: +0 the count of the scene's entities, +4..+0xc their head (+8 the first
// node, +0xc the last), +0x10 the count of the view model entities, +0x14..+0x1c their head. A reference entity is
// linked through the node 0x80 bytes before it: +0 the next, +4 the previous, +0xec a flag, +0xf0 its cell.
#include "decomp/decomp.h"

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
