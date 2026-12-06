// The renderer's world cells and entities (tr_main): an entity linked into the cells its bounds touch, down the world's
// node tree, the per-frame list of entities each visible cell holds with their bounds, and a point's cell lighting.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A node of the world's tree: +2 a word, 0xfffe for a node with a plane (else the leaf's cell index, negative for
// none), +4 the plane (a normal and its distance at +0xc, 16-aligned), +8 and +0xc the children. The cells are 0x50
// bytes each: the world (0x0095e608's +0x100) holds their count at +0x18 and the array at +0x1c; a cell's +0x34 the
// list of entities linked to it, +0x38 this frame's entity links.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// which sides of a node's plane a box (mins, maxs) is on: bit 0 the front (the box's farthest corner along the normal
// at or past the distance), bit 1 the back. The corners chosen lane by lane against the constant 0x0082e680, as the
// game's cmpps (less or equal) does
uint32_t BoxOnPlaneSides(uint32_t plane, uint32_t mins, uint32_t maxs) {
    float n[4], lo[4], hi[4], c[4];
    for (int i = 0; i < 4; i++) {
        n[i] = at<float>(plane, i * 4);
        lo[i] = at<float>(mins, i * 4);
        hi[i] = at<float>(maxs, i * 4);
        c[i] = title_global<float>(0x0082E680 + i * 4);
    }
    float a[3], b[3];
    for (int i = 0; i < 3; i++) {
        const float far = c[i] <= n[i] ? hi[i] : lo[i];
        a[i] = far * n[i];
        const float near = n[i] <= c[i] ? hi[i] : lo[i];
        b[i] = near * n[i];
    }
    float d1 = a[0] + a[1];
    d1 = d1 + a[2];
    float d2 = b[0] + b[1];
    d2 = d2 + b[2];
    const float dist = at<float>(plane, 0xC);
    uint32_t sides = d1 >= dist ? 1 : 0;
    if (dist > d2) sides |= 2;
    return sides;
}

// the cell of an index (0 for one out of range)
uint32_t Cell(int32_t index) {
    const uint32_t world = at<uint32_t>(title_global<uint32_t>(0x0095E608), 0x100);
    const uint32_t i = uint32_t(index) < at<uint32_t>(world, 0x18) ? uint32_t(index) : 0;
    return at<uint32_t>(world, 0x1C) + i * 0x50;
}

}  // namespace

// R_LinkEntityToCell: an entity (`ent`, its key `key`) put on a cell's entity list (+0x34; an 8-byte node from the
// pool 0x0095f6d4 by 0x44850: the key, the next) unless it is already first there
void R_LinkEntityToCell(uint32_t ent, uint32_t index, uint32_t key) {
    const uint32_t world = at<uint32_t>(ent, 0x100);
    if (index >= at<uint32_t>(world, 0x18)) index = 0;
    const uint32_t cell = at<uint32_t>(world, 0x1C) + index * 0x50;
    const uint32_t head = at<uint32_t>(cell, 0x34);
    if (head && at<uint32_t>(head, 0) == key) return;
    const uint32_t node = CallReg(&X86Context::ecx, title_global<uint32_t>(0x0095F6D4), 0x00044850, {8, 0});
    at<uint32_t>(node, 0) = key;
    at<uint32_t>(node, 4) = at<uint32_t>(cell, 0x34);
    at<uint32_t>(cell, 0x34) = node;
}

// R_LinkEntityToCells_r: an entity linked into every cell its box touches, from `node` down (both sides of a plane
// the box straddles: the front by recursion, then the back)
void R_LinkEntityToCells_r(uint32_t ent, uint32_t node, uint32_t key, uint32_t mins, uint32_t maxs) {
    while (at<uint16_t>(node, 2) == 0xFFFE) {
        const uint32_t sides = BoxOnPlaneSides(at<uint32_t>(node, 4), mins, maxs);
        if (sides == 3) {
            R_LinkEntityToCells_r(ent, at<uint32_t>(node, 8), key, mins, maxs);
            node = at<uint32_t>(node, 0xC);
        } else {
            node = at<uint32_t>(node, 4 + sides * 4);
        }
    }
    const int16_t index = at<int16_t>(node, 2);
    if (index >= 0) CallRegs(0x00236DC0, {{&X86Context::eax, ent}, {&X86Context::ecx, uint32_t(int32_t(index))}, {&X86Context::edi, key}}, {});
}

// R_AddCellEntityLink: an entity added to a cell's (edi) links for this frame (+0x38; 32-byte links from 0x0095e2d0,
// at most 0x100, their count 0x0095e2d4: the entity, mins, maxs, the next), or its link's bounds grown to take in
// mins (ecx) and maxs (edx). Past the limit, the assert 0x42460. Returns the link (eax)
uint32_t R_AddCellEntityLink(uint32_t cell, uint32_t mins, uint32_t maxs, uint32_t ent) {
    int32_t count = title_global<int32_t>(0x0095E2D4);
    if (count >= 0x100) return CallRegs(0x00042460, {{&X86Context::ecx, mins}, {&X86Context::edx, maxs}, {&X86Context::edi, cell}}, {ent});
    for (uint32_t l = at<uint32_t>(cell, 0x38); l; l = at<uint32_t>(l, 0x1C)) {
        if (at<uint32_t>(l, 0) != ent) continue;
        for (uint32_t i = 0; i < 3; i++) {
            if (at<float>(l, 4 + i * 4) > at<float>(mins, i * 4)) at<uint32_t>(l, 4 + i * 4) = at<uint32_t>(mins, i * 4);
            if (at<float>(maxs, i * 4) > at<float>(l, 0x10 + i * 4)) at<uint32_t>(l, 0x10 + i * 4) = at<uint32_t>(maxs, i * 4);
        }
        return l;
    }
    const uint32_t link = title_global<uint32_t>(0x0095E2D0) + uint32_t(count) * 32;
    title_global<int32_t>(0x0095E2D4) = count + 1;
    at<uint32_t>(link, 0) = ent;
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(link, 4 + i * 4) = at<uint32_t>(mins, i * 4);
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(link, 0x10 + i * 4) = at<uint32_t>(maxs, i * 4);
    at<uint32_t>(link, 0x1C) = at<uint32_t>(cell, 0x38);
    at<uint32_t>(cell, 0x38) = link;
    return link;
}

// R_AddEntityToCells_r: an entity added to this frame's links of every cell its box touches, from `node` down
void R_AddEntityToCells_r(uint32_t node, uint32_t ent, uint32_t mins, uint32_t maxs) {
    while (at<uint16_t>(node, 2) == 0xFFFE) {
        const uint32_t sides = BoxOnPlaneSides(at<uint32_t>(node, 4), mins, maxs);
        if (sides == 3) {
            R_AddEntityToCells_r(at<uint32_t>(node, 8), ent, mins, maxs);
            node = at<uint32_t>(node, 0xC);
        } else {
            node = at<uint32_t>(node, 4 + sides * 4);
        }
    }
    const int16_t index = at<int16_t>(node, 2);
    if (index >= 0) R_AddCellEntityLink(Cell(index), mins, maxs, ent);
}

// R_GetCellLighting: the light set of the cell a point (eax, 16-aligned) is in: the cell (CM_CellForPoint 0x23cc80,
// edx the point) of the point raised by 0x0083eb94, else raised again by 0x0083ec30; stored at `out` (ecx, or the
// game's own slot without one). The cell's lighting index (its +0x2c's +0x24's +0x28; -1 for none) picks a light set
// from 0x0095f6a0 (+4 on); with none there yet, the ambient colour is set (0x6f8d0: 0, 0, 1.0) and 0 returned
uint32_t R_GetCellLighting(uint32_t point, uint32_t out) {
    GuestArray<float, 8> local({});
    const uint32_t p = local.addr();
    if (!out) out = p + 0x10;
    float v[4];
    for (uint32_t i = 0; i < 4; i++) v[i] = at<float>(point, i * 4);
    const float lift[4] = {0.0f, 0.0f, g(0x0083EB94), 0.0f};
    for (uint32_t i = 0; i < 4; i++) v[i] = v[i] + lift[i];
    for (uint32_t i = 0; i < 4; i++) at<float>(p, i * 4) = v[i];
    uint32_t cell = CallReg(&X86Context::edx, p, 0x0023CC80, {});
    at<uint32_t>(out, 0) = cell;
    if (cell == 0xFFFFFFFFu) {
        const float again[4] = {0.0f, 0.0f, g(0x0083EC30), 0.0f};
        for (uint32_t i = 0; i < 4; i++) v[i] = v[i] + again[i];
        for (uint32_t i = 0; i < 4; i++) at<float>(p, i * 4) = v[i];
        cell = CallReg(&X86Context::edx, p, 0x0023CC80, {});
        at<uint32_t>(out, 0) = cell;
    }
    cell = at<uint32_t>(out, 0);
    if (cell == 0xFFFFFFFFu) return 0;
    const uint32_t world = title_global<uint32_t>(0x0095F640);
    const uint32_t list = at<uint32_t>(world, 4 + at<uint32_t>(world, 0x1CC) * 4);
    if (cell >= at<uint32_t>(list, 0x1C)) cell = 0;
    const uint32_t c = at<uint32_t>(at<uint32_t>(list, 0x20), cell * 4);
    const uint32_t index = at<uint32_t>(at<uint32_t>(at<uint32_t>(c, 0x2C), 0x24), 0x28);
    if (index == 0xFFFFFFFFu) return 0;
    const uint32_t set = at<uint32_t>(title_global<uint32_t>(0x0095F6A0), 4 + index * 4);
    if (!set) Call(0x0006F8D0, {0, 0, 0x3F800000});
    return set;
}

}  // namespace decomp

// R_LinkEntityToCell (eax the entity, ecx the cell index, edi the key)
DECOMP_FUNC(00236DC0) {
    decomp::R_LinkEntityToCell(ctx.eax, ctx.ecx, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// R_LinkEntityToCells_r (entity, node, key, mins, maxs; cdecl)
DECOMP_FUNC(0023D690) {
    using decomp::Arg;
    decomp::R_LinkEntityToCells_r(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// R_AddCellEntityLink (edi the cell, ecx mins, edx maxs, the entity; cdecl): eax the link
DECOMP_FUNC(0023BA90) {
    ctx.eax = decomp::R_AddCellEntityLink(ctx.edi, ctx.ecx, ctx.edx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// R_AddEntityToCells_r (node, entity, mins, maxs; cdecl)
DECOMP_FUNC(0023D8F0) {
    using decomp::Arg;
    decomp::R_AddEntityToCells_r(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// R_GetCellLighting (eax the point, ecx the cell out or 0): eax the light set
DECOMP_FUNC(0023E510) {
    ctx.eax = decomp::R_GetCellLighting(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
