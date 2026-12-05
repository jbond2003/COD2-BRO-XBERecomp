// The collision model (Q3's cm_*.c): the clip map's leafs, clusters and areas, the box and point queries through its
// node tree, and the brush and capsule tests of the traces against the temporary box model and the inline models.
// clipMap_t is at 0x0095f6b8: +8 numLeafs, +0xc the leafs and nodes (0x10 bytes each; a node has 0xffff in its first
// word, its plane at +4 and its children at +8/+0xc; a leaf has its cluster at +4 and its area as a word at +8), +0x38
// numAreas, +0x3c the areas {floodnum, floodvalid}, +0x40 / +0x44 the area portal counts, +0x58 numClusters, +0x5c
// floodvalid. Out of range leaf and area numbers read entry 0, as the game's code does.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kClipMap = 0x0095F6B8;  // the clip map (clipMap_t *)
constexpr uint32_t kTestBoxInBrush = 0x002CB1A0;      // CM_TestBoxInBrush(ecx trace work; brush)
constexpr uint32_t kTraceBoxThroughBrush = 0x002CBCA0;      // (eax trace work; brush), a hit in al
constexpr uint32_t kTraceCapsuleThroughBrush = 0x002CB890;  // (ecx trace work; brush)
constexpr uint32_t kFindModel = 0x0001CFC0;  // the model of a key in one list (ecx list, edi key)
constexpr uint32_t kBreak = 0x002938F0;      // __break(level, text)

uint32_t ClipMap() { return title_global<uint32_t>(kClipMap); }

}  // namespace

// the area of a leaf (its word at +8, sign extended); returns the leafs in ecx as the game leaves them
int32_t CM_LeafArea(uint32_t leafnum, uint32_t& leafs) {
    const uint32_t cm = ClipMap();
    if (!(leafnum < at<uint32_t>(cm, 8))) leafnum = 0;
    leafs = at<uint32_t>(cm, 0x0C);
    return at<int16_t>(leafs, leafnum * 16 + 8);
}

// the cluster of a leaf (+4)
int32_t CM_LeafCluster(uint32_t leafnum, uint32_t& leafs) {
    const uint32_t cm = ClipMap();
    if (!(leafnum < at<uint32_t>(cm, 8))) leafnum = 0;
    leafs = at<uint32_t>(cm, 0x0C);
    return at<int32_t>(leafs, leafnum * 16 + 4);
}

// a cluster's row of the PVS (0x0093565c + cluster * the row size 0x00935658), or the base row for a cluster out of
// range or without vis data (0x00935660)
uint32_t CM_ClusterPVS(int32_t cluster) {
    if (cluster < 0 || cluster >= at<int32_t>(ClipMap(), 0x58) || !title_global<uint32_t>(0x00935660))
        return title_global<uint32_t>(0x0093565C);
    return title_global<uint32_t>(0x00935658) * uint32_t(cluster) + title_global<uint32_t>(0x0093565C);
}

// whether two areas are connected (their flood numbers match); 0 for a negative area; the clamped area numbers are
// left in the registers they came in
uint32_t CM_AreasConnected(uint32_t& area1, uint32_t& area2) {
    if (int32_t(area1) < 0 || int32_t(area2) < 0) return 0;
    const uint32_t cm = ClipMap();
    if (!(area1 < at<uint32_t>(cm, 0x38))) area1 = 0;
    if (!(area2 < at<uint32_t>(cm, 0x38))) area2 = 0;
    const uint32_t areas = at<uint32_t>(cm, 0x3C);
    return at<uint32_t>(areas, area1 * 8) == at<uint32_t>(areas, area2 * 8) ? 1 : 0;
}

// Q3's CM_StoreLeafs: a leaf with a cluster becomes the list's last leaf (+0x30); the leaf is added to the list (+0xc)
// while it holds fewer than its maximum (+4), else the list is marked overflowed (+8)
void CM_StoreLeafs(uint32_t list, uint32_t leafnum) {
    const uint32_t cm = ClipMap();
    const uint32_t index = leafnum < at<uint32_t>(cm, 8) ? leafnum : 0;
    if (at<int32_t>(at<uint32_t>(cm, 0x0C), index * 16 + 4) != -1) at<uint32_t>(list, 0x30) = leafnum;
    const int32_t count = at<int32_t>(list, 0);
    if (count >= at<int32_t>(list, 4)) {
        at<uint32_t>(list, 8) = 1;
        return;
    }
    at<uint32_t>(at<uint32_t>(list, 0x0C), uint32_t(count) * 4) = leafnum;
    at<int32_t>(list, 0) = count + 1;
}

// pushes a triple of words on the box tree walk stack (0x0090a020, its depth a word at 0x0090a620); returns the new
// depth
uint16_t CM_BoxStackPush(uint16_t a, uint16_t b, uint16_t c) {
    uint16_t depth = title_global<uint16_t>(0x0090A620);
    title_global<uint16_t>(0x0090A020 + depth * 2u) = a;
    depth++;
    title_global<uint16_t>(0x0090A020 + depth * 2u) = b;
    depth++;
    title_global<uint16_t>(0x0090A020 + depth * 2u) = c;
    depth++;
    title_global<uint16_t>(0x0090A620) = depth;
    return depth;
}

// the transpose of a 3x3 held in 16-byte rows: out row i = {row0[i], row1[i], row2[i]} (copied as bits)
void CM_TransposeAxis(uint32_t out, uint32_t rows) {
    for (uint32_t i = 0; i < 3; i++) {
        at<uint32_t>(out, i * 16 + 0) = at<uint32_t>(rows, i * 4);
        at<uint32_t>(out, i * 16 + 4) = at<uint32_t>(rows, 0x10 + i * 4);
        at<uint32_t>(out, i * 16 + 8) = at<uint32_t>(rows, 0x20 + i * 4);
    }
}

// a vector turned by the rows of a 3x3 (16-byte rows), in place: v = {row0 . v, row1 . v, row2 . v}, each dot product
// summed x, y, z; returns the last component (left in xmm0)
float CM_RotateVector(uint32_t v, uint32_t rows) {
    const float x = at<float>(v, 0), y = at<float>(v, 4), z = at<float>(v, 8);
    float last = 0.0f;
    for (uint32_t i = 0; i < 3; i++) {
        const float px = at<float>(rows, i * 16 + 0) * x;
        const float py = at<float>(rows, i * 16 + 4) * y;
        const float pz = at<float>(rows, i * 16 + 8) * z;
        const float pxy = px + py;
        last = pxy + pz;
        at<float>(v, i * 4) = last;
    }
    return last;
}

// Q3's CM_PointLeafnum_r: from node num down the tree to the leaf holding the point (behind a plane: the second
// child); returns the leaf's index
int32_t CM_PointLeafnum_r(uint32_t num, uint32_t point) {
    const uint32_t cm = ClipMap();
    const uint32_t nodes = at<uint32_t>(cm, 0x0C);
    if (!(num < at<uint32_t>(cm, 8))) num = 0;
    uint32_t node = nodes + num * 16;
    while (at<uint16_t>(node, 0) == 0xFFFF) {
        const uint32_t plane = at<uint32_t>(node, 4);
        const float dz = at<float>(point, 8) * at<float>(plane, 8);
        const float dy = at<float>(point, 4) * at<float>(plane, 4);
        const float dzy = dz + dy;
        const float dx = at<float>(point, 0) * at<float>(plane, 0);
        const float dot = dzy + dx;
        const float d = dot - at<float>(plane, 0x0C);
        node = 0.0f > d ? at<uint32_t>(node, 0x0C) : at<uint32_t>(node, 8);
    }
    return Wrap(node - nodes) >> 4;
}

// CM_TestBoxInBrush on each brush of a model ({count, brushes of 0x40 bytes}) until the trace work (+0x13c) starts
// solid
void CM_TestBoxInModelBrushes(uint32_t model, uint32_t work) {
    if (!model) return;
    for (int32_t i = 0; i < at<int32_t>(model, 0); i++) {
        CallReg(&X86Context::ecx, work, kTestBoxInBrush, {at<uint32_t>(model, 4) + uint32_t(i) * 0x40});
        if (at<uint8_t>(work, 0x13C)) return;
    }
}

// the sight version: the first brush of the model in the trace's content mask (+0xf8) the box trace hits; its result
uint32_t CM_SightTraceModelBrushes(uint32_t model, uint32_t work) {
    if (!model) return 0;
    for (int32_t i = 0; i < at<int32_t>(model, 0); i++) {
        const uint32_t brush = at<uint32_t>(model, 4) + uint32_t(i) * 0x40;
        if (!(at<uint32_t>(work, 0xF8) & at<uint32_t>(brush, 8))) continue;
        const uint32_t hit = CallEax(kTraceBoxThroughBrush, work, {brush}) & 0xFF;
        if (hit) return hit;
    }
    return 0;
}

// each brush of the model in the trace's content mask (+0xf8) through the box trace, or the capsule trace with +0x160
// set, until the fraction (+0x120) is 0
void CM_TraceThroughModelBrushes(uint32_t model, uint32_t work) {
    if (!model) return;
    for (int32_t i = 0; i < at<int32_t>(model, 0); i++) {
        const uint32_t brush = at<uint32_t>(model, 4) + uint32_t(i) * 0x40;
        if (!(at<uint32_t>(work, 0xF8) & at<uint32_t>(brush, 8))) continue;
        if (!at<uint32_t>(work, 0x160))
            CallEax(kTraceBoxThroughBrush, work, {brush});
        else
            CallReg(&X86Context::ecx, work, kTraceCapsuleThroughBrush, {brush});
        if (at<float>(work, 0x120) == g(0x0083EAFC)) return;
    }
}

// the 0x50-byte model whose key (+0x48) is key in model list `index` (lists + 4 + index * 4), else in the list indexed
// by +0x34 of 0x0095f638 (0x0001cfc0), else null
uint32_t CM_FindModel(uint32_t key, uint32_t index, uint32_t lists) {
    const uint32_t list = at<uint32_t>(lists, 4 + index * 4);
    const uint32_t other = at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34);
    if (list) {
        const uint32_t count = at<uint32_t>(list, 0);
        const uint32_t models = at<uint32_t>(list, 4);
        for (uint32_t i = 0; i < count; i++) {
            if (at<uint32_t>(models, i * 0x50 + 0x48) == key) return models + i * 0x50;
        }
    }
    const uint32_t fallback = at<uint32_t>(lists, 4 + other * 4);
    if (!fallback) return 0;
    return CallRegs(kFindModel, {{&X86Context::ecx, fallback}, {&X86Context::edi, key}}, {});
}

// Q3's CM_FloodArea_r: the area gets the flood number (and the map's floodvalid), then every area it has open portals
// to (+0x44, numAreas per row); an area flooded with another number in this pass is __break 1 "reflooded"
void CM_FloodArea_r(uint32_t area_num, uint32_t flood_num) {
    uint32_t cm = ClipMap();
    const uint32_t index = area_num < at<uint32_t>(cm, 0x38) ? area_num : 0;
    const uint32_t area = at<uint32_t>(cm, 0x3C) + index * 8;
    if (at<uint32_t>(area, 4) == at<uint32_t>(cm, 0x5C)) {
        if (at<uint32_t>(area, 0) == flood_num) return;
        cm = Call(kBreak, {1, 0x00833D9C});  // the game goes on with the clip map pointer in eax, which it returns
    }
    at<uint32_t>(area, 0) = flood_num;
    at<uint32_t>(area, 4) = at<uint32_t>(cm, 0x5C);
    const uint32_t row = at<uint32_t>(cm, 0x38) * area_num;
    for (uint32_t i = 0; i < at<uint32_t>(cm, 0x38); i++) {
        uint32_t portal = i + row;
        if (!(portal < at<uint32_t>(cm, 0x40))) portal = 0;
        if (at<int32_t>(at<uint32_t>(cm, 0x44), portal * 4) > 0) {
            CM_FloodArea_r(i, flood_num);
            cm = ClipMap();
        }
    }
}

}  // namespace decomp

// the leaf in eax
DECOMP_FUNC(002AB2E0) {
    ctx.eax = uint32_t(decomp::CM_LeafArea(ctx.eax, ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AB300) {
    ctx.eax = uint32_t(decomp::CM_LeafCluster(ctx.eax, ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

// the cluster in ecx
DECOMP_FUNC(002AAF90) {
    ctx.eax = decomp::CM_ClusterPVS(int32_t(ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

// the areas in edx and ecx
DECOMP_FUNC(002AAEC0) {
    ctx.eax = decomp::CM_AreasConnected(ctx.edx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the list and the leaf on the stack; returns the list
DECOMP_FUNC(002AAFC0) {
    decomp::CM_StoreLeafs(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.eax = decomp::Arg(ctx, 0);
    ctx.ecx = decomp::Arg(ctx, 1);
    decomp::ReturnCdecl(ctx);
}

// the three words on the stack; the depth is left in ax, the last word in dx
DECOMP_FUNC(0001BEF0) {
    const uint16_t c = uint16_t(decomp::Arg(ctx, 2));
    const uint16_t depth = decomp::CM_BoxStackPush(uint16_t(decomp::Arg(ctx, 0)), uint16_t(decomp::Arg(ctx, 1)), c);
    ctx.eax = (ctx.eax & 0xFFFF0000u) | depth;
    ctx.ecx = uint16_t(depth - 1);
    ctx.edx = (ctx.edx & 0xFFFF0000u) | c;
    decomp::ReturnCdecl(ctx);
}

// the output in eax, the rows in ecx
DECOMP_FUNC(002BA8E0) {
    decomp::CM_TransposeAxis(ctx.eax, ctx.ecx);
    ctx.eax += 0x38;
    ctx.ecx += 0x2C;
    ctx.edx = 0;
    decomp::ReturnCdecl(ctx);
}

// the vector in eax (returned), the rows in ecx
DECOMP_FUNC(002C7220) {
    ctx.edx = kernel::R32(ctx.eax + 0x0C);
    const float last = decomp::CM_RotateVector(ctx.eax, ctx.ecx);
    ctx.xmm[0].u[0] = std::bit_cast<uint32_t>(last);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// the node in eax, the point in edx
DECOMP_FUNC(002C1060) {
    ctx.eax = uint32_t(decomp::CM_PointLeafnum_r(ctx.eax, ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// the model in esi, the trace work in ecx
DECOMP_FUNC(002CB560) {
    decomp::CM_TestBoxInModelBrushes(ctx.esi, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the model in esi, the trace work on the stack
DECOMP_FUNC(002D41F0) {
    ctx.eax = decomp::CM_SightTraceModelBrushes(ctx.esi, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the model in edi, the trace work in esi
DECOMP_FUNC(002D4F10) {
    decomp::CM_TraceThroughModelBrushes(ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the key in eax, the list index in ecx, the model lists in ebx
DECOMP_FUNC(002AFB10) {
    ctx.eax = decomp::CM_FindModel(ctx.eax, ctx.ecx, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the area and the flood number on the stack
DECOMP_FUNC(002AAF00) {
    decomp::CM_FloodArea_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
