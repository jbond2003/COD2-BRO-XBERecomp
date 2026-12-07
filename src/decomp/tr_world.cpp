// The renderer's world cells and entities (tr_main): an entity linked into the cells its bounds touch, down the world's
// node tree, the per-frame list of entities each visible cell holds with their bounds, and a point's cell lighting;
// a visible cell's meshes and entities put on the frame's lists, the frame's entities put in the cells they touch, an
// entity's lighting cached or sampled, an entity's and a static model's lighting sampled from the light grid, a
// model's bounds from its meshes' boxes through their bones, a model's bone matrices from their parents, and a cell's
// static model put on the frame's lists; and six small world helpers no code of this build calls (a word read from
// the world file, a plane's sign bits, a box against a plane, a point compare, a cluster bit).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A node of the world's tree: +2 a word, 0xfffe for a node with a plane (else the leaf's cell index, negative for
// none), +4 the plane (a normal and its distance at +0xc, 16-aligned), +8 and +0xc the children. The cells are 0x50
// bytes each: the world (0x0095e608's +0x100) holds their count at +0x18 and the array at +0x1c; a cell's +0x34 the
// list of entities linked to it, +0x38 this frame's entity links.
#include "decomp/decomp.h"

#include <cmath>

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

// R_AddCellEntities: each entity this frame links to the cell (+0x38, linked through +0x1c; +4 the link's bounds)
// still waiting (its +0xec set) that is inside the portal planes (count given) and the view's two planes
// (0x95e2c4, and 0x95e2c8 when there is one) is taken: its flag cleared and its cell index set (+0xf0). A plane is
// 0x14 bytes: the normal, the distance, three bytes choosing each corner's bound
void R_AddCellEntities(uint32_t cell, uint32_t planes, int32_t count) {
    auto inside_xyz = [](uint32_t link, uint32_t p) {
        float d = at<float>(link + at<uint8_t>(p, 0x10), 4) * at<float>(p, 0);
        const float y = at<float>(link + at<uint8_t>(p, 0x11), 4) * at<float>(p, 4);
        d = d + y;
        const float z = at<float>(link + at<uint8_t>(p, 0x12), 4) * at<float>(p, 8);
        d = d + z;
        return !(at<float>(p, 0xC) > d);
    };
    auto inside_zyx = [](uint32_t link, uint32_t p) {
        float d = at<float>(link + at<uint8_t>(p, 0x12), 4) * at<float>(p, 8);
        const float y = at<float>(link + at<uint8_t>(p, 0x11), 4) * at<float>(p, 4);
        d = d + y;
        const float x = at<float>(link + at<uint8_t>(p, 0x10), 4) * at<float>(p, 0);
        d = d + x;
        return !(at<float>(p, 0xC) > d);
    };
    for (uint32_t link = at<uint32_t>(cell, 0x38); link; link = at<uint32_t>(link, 0x1C)) {
        const uint32_t ent = at<uint32_t>(link, 0);
        if (!at<uint8_t>(ent, 0xEC)) continue;
        bool in = true;
        for (int32_t i = 0; i < count && in; i++) in = inside_xyz(link, planes + uint32_t(i) * 0x14);
        if (!in) continue;
        if (!inside_zyx(link, title_global<uint32_t>(0x0095E2C4))) continue;
        const uint32_t far = title_global<uint32_t>(0x0095E2C8);
        if (far && !inside_zyx(link, far)) continue;
        at<uint8_t>(ent, 0xEC) = 0;
        const uint32_t cells = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095E608), 0x100), 0x1C);
        at<uint32_t>(at<uint32_t>(link, 0), 0xF0) = uint32_t(Wrap(cell - cells) / 80);
    }
}

// R_AddCellSurfaces: a cell (esi) seen for the first time this frame (+0x30 against 0x95e39c): each of its meshes
// (+0x40 the count, +0x44 the list) put on the frame's lists (nglListAddMesh 0x68850) with the world's matrix (rows
// 0x82e160.. times the scale 0x82e140, the last row 0x82e290), then its entities when entities are drawn
void R_AddCellSurfaces(uint32_t cell, uint32_t planes, uint32_t count) {
    const uint32_t frame = title_global<uint32_t>(0x0095E39C);
    if (at<uint32_t>(cell, 0x30) == frame) return;
    at<uint32_t>(cell, 0x30) = frame;
    GuestArray<uint32_t, 16> m({});
    const float s = g(0x0082E140);
    for (uint32_t r = 0; r < 3; r++)
        for (uint32_t i = 0; i < 4; i++) at<float>(m.addr(), r * 0x10 + i * 4) = g(0x0082E160 + r * 0x10 + i * 4) * s;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(m.addr(), 0x30 + i * 4) = title_global<uint32_t>(0x0082E290 + i * 4);
    for (uint32_t i = 0; i < at<uint32_t>(cell, 0x40); i++) {
        const uint32_t k = i < at<uint32_t>(cell, 0x40) ? i : 0;
        Call(0x00068850, {at<uint32_t>(at<uint32_t>(cell, 0x44), k * 4), m.addr(), 0, 0});
    }
    if (at<uint32_t>(title_global<uint32_t>(0x0095E36C), 0x20)) R_AddCellEntities(cell, planes, Wrap(count));
}

// R_AddEntitiesToCells: this frame's entity links cleared (each cell's +0x38, the count 0x95e2d4), then each entity of
// the list 0x8db128 (+4 the first, linked through +0; none when the first is the list's own +8, and the last one, whose
// next is 0, never visited) has its waiting flag (+0xec) cleared. A model entity (+0x80 1), when entities are drawn
// (0x95e234's +0x20, kept on the stack), gets its box: the model's (+0xd4; its +0x38 the bounds, mins at +0, maxs at
// +0x10) times its scale (the x87's sqrt of the largest squared length of its three axis rows, +0x94) plus its origin
// (+0xbc). The box and the model's bounds are the game's stack locals (the slot below the return address aligned down
// to 16, less 0xf0; the box at +0x10, the bounds at +0x30, the flag at +0x48), so with no model, or no bounds, the last
// ones there are used. Outside a portal plane (`count` of them) or the view's two (0x95e2c4, and 0x95e2c8 when there is
// one; as in R_AddCellEntities) the flag is set to 2. Otherwise a box wider than 0x83eb84 on two axes is linked
// nowhere. When the point at +0x120 of its +0xd8 is within that one's radius (+0x12c, less 0x83ece8, past 0x83eafc) of
// its point at +0x140, the entity goes to the cell of that one's leaf (+0x130 in the tree 0x95f6b8; none for a negative
// one) with mins and maxs (x, y, z, x), unless the leaf is a node (0xfffe); otherwise, and for a node, into every cell
// its box touches from the world's top node (+0xc). The flag is then cleared
void R_AddEntitiesToCells(uint32_t frame, uint32_t planes, int32_t count) {
    const uint32_t box = frame + 0x10, bounds = frame + 0x30;
    at<uint32_t>(frame, 0x48) = at<uint32_t>(title_global<uint32_t>(0x0095E234), 0x20);
    for (uint32_t i = 0; i < at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095E608), 0x100), 0x18); i++)
        at<uint32_t>(Cell(int32_t(i)), 0x38) = 0;
    title_global<uint32_t>(0x0095E2D4) = 0;
    const uint32_t list = title_global<uint32_t>(0x008DB128);
    uint32_t ent = at<uint32_t>(list, 4);
    uint32_t next = ent ? at<uint32_t>(ent, 0) : 0;
    at<uint32_t>(frame, 0x2C) = next;
    if (ent == list + 8 || !next) return;
    // a plane's distance to the box's corner its bytes choose (+0x10..+0x12), z first or x first; true when outside
    auto outside = [&](uint32_t p, bool zyx) {
        const float x = at<float>(box + at<uint8_t>(p, 0x10), 0) * at<float>(p, 0);
        const float y = at<float>(box + at<uint8_t>(p, 0x11), 0) * at<float>(p, 4);
        const float z = at<float>(box + at<uint8_t>(p, 0x12), 0) * at<float>(p, 8);
        float d;
        if (zyx) {
            d = z + y;
            d = d + x;
        } else {
            d = x + y;
            d = d + z;
        }
        return at<float>(p, 0xC) > d;
    };
    for (;;) {
        at<uint8_t>(ent, 0xEC) = 0;
        if (at<uint32_t>(ent, 0x80) == 1 && at<uint32_t>(frame, 0x48)) {
            float len[3];
            for (uint32_t r = 0; r < 3; r++) {
                float s = at<float>(ent, 0x94 + r * 0xC) * at<float>(ent, 0x94 + r * 0xC);
                const float b = at<float>(ent, 0x98 + r * 0xC) * at<float>(ent, 0x98 + r * 0xC);
                s = s + b;
                const float c = at<float>(ent, 0x9C + r * 0xC) * at<float>(ent, 0x9C + r * 0xC);
                s = s + c;
                len[r] = s;
            }
            float longest = len[0];
            if (len[1] > longest) longest = len[1];
            if (len[2] > longest) longest = len[2];
            const float scale = float(X87(std::sqrt(double(longest))));
            at<float>(frame, 0xC) = scale;
            const uint32_t model = at<uint32_t>(ent, 0xD4);
            if (model) {
                const uint32_t mb = at<uint32_t>(model, 0x38);
                if (mb) {
                    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(bounds, i * 4) = at<uint32_t>(mb, i * 4);
                    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(bounds, 0xC + i * 4) = at<uint32_t>(mb, 0x10 + i * 4);
                }
                for (uint32_t i = 0; i < 6; i++) {
                    float v = at<float>(bounds, i * 4) * scale;
                    v = v + at<float>(ent, 0xBC + (i % 3) * 4);
                    at<float>(box, i * 4) = v;
                }
            }
            float mn[3], mx[3];
            for (uint32_t i = 0; i < 3; i++) mn[i] = at<float>(box, i * 4), mx[i] = at<float>(box, 0xC + i * 4);
            bool out = false;
            for (int32_t i = 0; i < count && !out; i++) out = outside(planes + uint32_t(i) * 0x14, false);
            if (!out) out = outside(title_global<uint32_t>(0x0095E2C4), true);
            if (!out) {
                const uint32_t far = title_global<uint32_t>(0x0095E2C8);
                if (far) out = outside(far, true);
            }
            if (out) {
                at<uint8_t>(ent, 0xEC) = 2;
            } else {
                const float eps = g(0x0083EB84);
                const float dx = mx[0] - mn[0], dy = mx[1] - mn[1];
                bool wide;
                if (dx > eps) {
                    wide = dy > eps || mx[2] - mn[2] > eps;
                } else {
                    wide = dy > eps && mx[2] - mn[2] > eps;
                }
                if (!wide) {
                    const uint32_t light = at<uint32_t>(ent, 0xD8);
                    const float radius = at<float>(light, 0x12C) - g(0x0083ECE8);
                    at<float>(frame, 0x4C) = radius;
                    bool linked = false;
                    if (radius > g(0x0083EAFC)) {
                        float d[4];
                        for (uint32_t i = 0; i < 4; i++) {
                            at<uint32_t>(frame, 0x90 + i * 4) = at<uint32_t>(light, 0x120 + i * 4);
                            const float v = at<float>(light, 0x120 + i * 4) - at<float>(light, 0x140 + i * 4);
                            d[i] = v * v;
                        }
                        float dist = d[0] + d[1];
                        dist = dist + d[2];
                        at<float>(frame, 0xE0) = dist;
                        for (uint32_t i = 1; i < 4; i++) at<float>(frame, 0xE0 + i * 4) = d[i];
                        const float r2 = radius * radius;
                        if (r2 > dist) {
                            const uint32_t tree = title_global<uint32_t>(0x0095F6B8);
                            uint32_t index = at<uint32_t>(light, 0x130);
                            if (index >= at<uint32_t>(tree, 8)) index = 0;
                            const int16_t leaf = at<int16_t>(at<uint32_t>(tree, 0xC) + index * 16, 2);
                            if (uint16_t(leaf) != 0xFFFE) {
                                if (leaf >= 0) {
                                    const uint32_t cell = Cell(leaf);
                                    const uint32_t lo = frame + 0xD0, hi = frame + 0xA0;
                                    const uint32_t lo2 = frame + 0x50, hi2 = frame + 0x80;  // the same, built here first
                                    for (uint32_t i = 0; i < 4; i++) at<float>(hi, i * 4) = at<float>(hi2, i * 4) = mx[i < 3 ? i : 0];
                                    for (uint32_t i = 0; i < 4; i++) at<float>(lo, i * 4) = at<float>(lo2, i * 4) = mn[i < 3 ? i : 0];
                                    R_AddCellEntityLink(cell, lo, hi, ent);
                                }
                                linked = true;
                            }
                        }
                    }
                    if (!linked) {
                        const uint32_t lo = frame + 0xC0, hi = frame + 0xB0;
                        const uint32_t lo2 = frame + 0x70, hi2 = frame + 0x60;  // the same, built here first
                        for (uint32_t i = 0; i < 4; i++) at<float>(hi, i * 4) = at<float>(hi2, i * 4) = mx[i < 3 ? i : 0];
                        for (uint32_t i = 0; i < 4; i++) at<float>(lo, i * 4) = at<float>(lo2, i * 4) = mn[i < 3 ? i : 0];
                        const uint32_t top = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095E608), 0x100), 0xC);
                        R_AddEntityToCells_r(top, ent, lo, hi);
                    }
                }
                at<uint8_t>(ent, 0xEC) = 0;
            }
        }
        ent = next;
        if (!ent) return;
        next = at<uint32_t>(ent, 0);
        at<uint32_t>(frame, 0x2C) = next;
        if (!next) return;
    }
}

// R_SetupEntityLighting: an entity's cached lighting (eax: +0 valid, +4 its time left, +8 the origin it was
// sampled at, +0x14 the lights) for an origin (edi): its time less the frame time (0x8ddaa0); still valid and either
// time left or the same origin, the cached lights applied (R_ApplyCachedLighting 0x23c380). Otherwise the origin's
// light grid cell found (0x23e510) and sampled (R_SampleLightGrid 0x242e90), the origin kept and a new time drawn from
// the game's random seed (0x8d5a70) at the x87's precision; the default lighting when no cell. eax as the call left it
uint32_t R_SetupEntityLighting(uint32_t cache, uint32_t origin) {
    GuestArray<uint32_t, 8> frame({});
    const uint32_t cell_out = frame.addr() + 0xC, copy = frame.addr() + 0x10;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(copy, i * 4) = at<uint32_t>(origin, i * 4);
    const float left = at<float>(cache, 4) - g(0x008DDAA0);
    at<float>(cache, 4) = left;
    if (at<uint32_t>(cache, 0)) {
        bool cached = left > g(0x0083EAFC);
        if (!cached)
            cached = at<float>(cache, 8) == at<float>(origin, 0) && at<float>(cache, 0xC) == at<float>(origin, 4) &&
                     at<float>(cache, 0x10) == at<float>(origin, 8);
        if (cached) return CallReg(&X86Context::esi, cache + 0x14, 0x0023C380, {});
    }
    const uint32_t grid = CallRegs(0x0023E510, {{&X86Context::eax, copy}, {&X86Context::ecx, cell_out}}, {});
    if (!grid || Wrap(at<uint32_t>(cell_out, 0)) < 0) return Call(0x0023CDA0, {});
    CallEax(0x00242E90, at<uint32_t>(cell_out, 0), {grid, copy, cache + 0x14});
    uint32_t seed = title_global<uint32_t>(0x008D5A70) * 0x343FD;
    at<uint32_t>(cache, 0) = 1;
    at<uint32_t>(cache, 8) = at<uint32_t>(origin, 0);
    seed += 0x269EC3;
    at<uint32_t>(cache, 0xC) = at<uint32_t>(origin, 4);
    title_global<uint32_t>(0x008D5A70) = seed;
    const uint32_t r = seed >> 17;
    at<uint32_t>(cache, 0x10) = at<uint32_t>(origin, 8);
    const float fr = float(int32_t(r));
    double v = X87(double(fr) * double(g(0x0083F0D4)));
    v = X87(v / double(g(0x0083EBC8)));
    v = X87(v + double(g(0x0083F0D0)));
    at<float>(cache, 4) = float(v);
    return r;
}

// a light grid sample's 5-bit colour channel over 31 (0x83f040), as the game's fild / fmul / fstp at the x87's precision
float GridChannel(uint32_t v) { return float(X87(double(int32_t(v & 0x1F)) * double(g(0x0083F040)))); }

// R_SampleLightGridStatic: a static model's lighting at a point, from the light grid area (0x20 bytes each: +0 the
// origin, +0xc the cell size x and y, +0x14 the width and height in samples, +0x18 the first sample, +0x1c the cell)
// of the cell `cell` in `grid` (+0 the lights, 0x1c bytes each: +0 the origin or direction, +0xc nonzero for a point
// light, +0x10 the colour; +8 the samples; +0x10 the light references, word pairs {light, weight}; +0x18 the areas,
// +0x1c their count); nothing at all without an area. The point's place in the area clamped to its samples; the four
// samples around it (5-bit r, g, b at bits 0, 5, 10) blended bilinearly into the ambient, (r, g, b, 1) at colors +
// 0x30. Each sample's references (count at bits 15-16, the first at bits 17 and up) merged by light, their weights
// times the corner's weight added at the x87's precision and truncated (_ftol). The three strongest, in turn, go to
// directions and colors (16 bytes each): a directional light's 16 bytes as they are, a point light's direction from
// it to the point, normalized (RSQRTSS and a Newton step; 0x82e6a0 for a zero length), w 0; its colour times its
// weight / 65535 (0x83f03c), w 1. The slots left over are zeroed (0x82e680). eax as the game leaves it
uint32_t R_SampleLightGridStatic(uint32_t cell, uint32_t grid, uint32_t point, uint32_t directions, uint32_t colors) {
    const int32_t area_count = Wrap(at<uint32_t>(grid, 0x1C));
    int32_t found = 0;
    while (found < area_count && at<uint32_t>(at<uint32_t>(grid, 0x18) + uint32_t(found) * 0x20, 0x1C) != cell) found++;
    if (found >= area_count) return uint32_t(area_count);
    const uint32_t area = at<uint32_t>(grid, 0x18) + uint32_t(found) * 0x20;
    if (!area) return uint32_t(area_count);

    // the point's place in the area: sample (x, y) and its fraction (fx, fy)
    const float ox = at<float>(point, 0) - at<float>(area, 0);
    const float oy = at<float>(point, 4) - at<float>(area, 4);
    float fx = ox / at<float>(area, 0xC);
    float fy = oy / at<float>(area, 0x10);
    int32_t x = sse_cvtt(fx), y = sse_cvtt(fy);
    const int32_t wm = int32_t(at<uint16_t>(area, 0x14)) - 1;
    if (x < 0) fx = 0.0f, x = 0;
    if (x >= wm) x = wm - 1, fx = float(x);
    const int32_t hm = int32_t(at<uint16_t>(area, 0x16)) - 1;
    if (y < 0) y = 0, fy = 0.0f;
    if (y >= hm) y = hm - 1, fy = float(y);
    const uint32_t width = at<uint16_t>(area, 0x14);
    const float one = g(0x0083EB20);
    fx = fx - float(x);
    fy = fy - float(y);
    const uint32_t index = width * uint32_t(y) + at<uint32_t>(area, 0x18) + uint32_t(x);
    const uint32_t samples = at<uint32_t>(grid, 8);
    uint32_t corners[4];
    corners[0] = samples + index * 4;
    corners[2] = samples + (width + index) * 4;
    corners[3] = corners[2] + 4;
    corners[1] = corners[0] + 4;
    const float gy = one - fy, gx = one - fx;
    float weights[4];
    weights[0] = gx * gy;
    weights[2] = gx * fy;
    weights[1] = gy * fx;
    weights[3] = fy * fx;

    // the ambient: each corner's (r, g, b) times its weight, summed in corner order
    float rgb[4][3];
    for (int c = 0; c < 4; c++) {
        const uint32_t sample = at<uint32_t>(corners[c], 0);
        rgb[c][0] = GridChannel(sample);
        rgb[c][1] = GridChannel(sample >> 5);
        rgb[c][2] = GridChannel(sample >> 10);
    }
    float ambient[3];
    for (int i = 0; i < 3; i++) {
        float t = rgb[0][i] * weights[0];
        const float b = rgb[1][i] * weights[1];
        t = t + b;
        const float d = rgb[2][i] * weights[2];
        t = t + d;
        const float e = rgb[3][i] * weights[3];
        t = t + e;
        ambient[i] = t;
    }
    for (int i = 0; i < 3; i++) at<float>(colors, 0x30 + i * 4) = ambient[i];
    at<uint32_t>(colors, 0x3C) = title_global<uint32_t>(0x0082ECB0);

    // the corners' light references merged: {light, weight}
    uint16_t light[12] = {}, weight[12] = {};
    int32_t count = 0;
    for (int c = 0; c < 4; c++) {
        const uint32_t sample = at<uint32_t>(corners[c], 0);
        uint32_t n = (sample >> 15) & 3;
        if (!n) continue;
        uint32_t ref = at<uint32_t>(grid, 0x10) + (sample >> 17) * 4;
        for (; n; n--, ref += 4) {
            int32_t i = 0;
            while (i < count && light[i] != at<uint16_t>(ref, 0)) i++;
            if (i < count) {
                const double v = X87(double(int32_t(at<uint16_t>(ref, 2))) * double(weights[c]));
                x87_push(*t_ctx, X87(v + double(int32_t(weight[i]))));
                weight[i] = uint16_t(Call(0x001F0BF4, {}));  // _ftol
                continue;
            }
            light[count] = at<uint16_t>(ref, 0);
            x87_push(*t_ctx, X87(double(int32_t(at<uint16_t>(ref, 2))) * double(weights[c])));
            weight[count] = uint16_t(Call(0x001F0BF4, {}));  // _ftol
            count++;
        }
    }

    // the three strongest, each taken out of the merge in turn
    int32_t n = 0;
    for (; n < (count < 3 ? count : 3); n++) {
        int32_t best = 0, strongest = 0;
        for (int32_t i = 0; i < count; i++) {
            if (int32_t(weight[i]) > strongest) strongest = weight[i], best = i;
        }
        const uint32_t l = at<uint32_t>(grid, 0) + uint32_t(light[best]) * 0x1C;
        weight[best] = 0;
        const uint32_t dir = directions + uint32_t(n) * 16;
        if (at<float>(l, 0xC) == 0.0f) {
            uint32_t v[4];
            for (uint32_t i = 0; i < 4; i++) v[i] = at<uint32_t>(l, i * 4);
            for (uint32_t i = 0; i < 4; i++) at<uint32_t>(dir, i * 4) = v[i];
        } else {
            const float lo[3] = {at<float>(l, 0), at<float>(l, 4), at<float>(l, 8)};
            float d[3];
            for (int i = 0; i < 3; i++) d[i] = at<float>(point, i * 4) - lo[i];
            float sq[3];
            for (int i = 0; i < 3; i++) sq[i] = d[i] * d[i];
            float len = sq[0] + sq[1];
            len = len + sq[2];
            float scale;
            if (len == 0.0f) {
                scale = g(0x0082E6A0);
            } else {
                const float a = std::bit_cast<float>(~title_global<uint32_t>(0x0082E620) & Bits(len));
                const float r = 1.0f / std::sqrt(a);
                float t = r * r;
                t = t * a;
                scale = g(0x0082E660) - t;
                scale = scale * r;
                scale = scale * g(0x0082E670);
            }
            for (int i = 0; i < 3; i++) at<float>(dir, i * 4) = d[i] * scale;
            at<uint32_t>(dir, 0xC) = title_global<uint32_t>(0x0082ECA0);
        }
        const float w = float(strongest) * g(0x0083F03C);
        float col[3];
        for (int i = 0; i < 3; i++) col[i] = at<float>(l, 0x10 + i * 4) * w;
        const uint32_t out = colors + uint32_t(n) * 16;
        for (int i = 0; i < 3; i++) at<float>(out, i * 4) = col[i];
        at<uint32_t>(out, 0xC) = title_global<uint32_t>(0x0082ECB0);
    }
    if (n >= 3) return uint32_t(count);
    for (; n < 3; n++) {
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(directions + uint32_t(n) * 16, i * 4) = title_global<uint32_t>(0x0082E680 + i * 4);
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(colors + uint32_t(n) * 16, i * 4) = title_global<uint32_t>(0x0082E680 + i * 4);
    }
    return colors + 0x30;
}

// R_SampleLightGrid: an entity's lighting at a point, from the light grid area of the cell `cell` in `grid` (laid out
// as for R_SampleLightGridStatic) into `out` (+0 the ambient, +0xc three lights' colours, 16 bytes each, +0x3c their
// directions, 12 bytes each, +0x60 their count), or into a buffer of its own when `out` is 0 (its address left in
// that argument's stack slot, `out_slot`). Without an area: the ambient (0, 0, 1) set (nglSetAmbientColor 0x6f8d0)
// and given. Otherwise the ambient and the merged light references as in the static sampling; the three strongest,
// in turn, each colour times its weight / 65535 (0x83f03c) with that in w, its direction (a directional light's
// (x, y, z, x) as it is, a point light's from it to the point, normalized as there), both handed to
// nglAddDirectionalLight (0x6f960), and the colour times 0x8db118 added to the ambient; the ambient then set.
// eax as the last call leaves it, or `out` without an area
uint32_t R_SampleLightGrid(uint32_t cell, uint32_t grid, uint32_t point, uint32_t out, uint32_t out_slot) {
    const int32_t area_count = Wrap(at<uint32_t>(grid, 0x1C));
    uint32_t area = 0;
    for (int32_t i = 0; i < area_count; i++) {
        const uint32_t a = at<uint32_t>(grid, 0x18) + uint32_t(i) * 0x20;
        if (at<uint32_t>(a, 0x1C) == cell) {
            area = a;
            break;
        }
    }
    if (!area) {
        Call(0x0006F8D0, {0, 0, 0x3F800000});  // nglSetAmbientColor
        if (!out) return 0;
        at<uint32_t>(out, 0) = 0;
        at<uint32_t>(out, 4) = 0;
        at<uint32_t>(out, 0x60) = 0;
        at<uint32_t>(out, 8) = title_global<uint32_t>(0x0083EB20);
        return out;
    }

    // the point's place in the area: sample (x, y) and its fraction (fx, fy)
    const float ox = at<float>(point, 0) - at<float>(area, 0);
    const float oy = at<float>(point, 4) - at<float>(area, 4);
    float fx = ox / at<float>(area, 0xC);
    float fy = oy / at<float>(area, 0x10);
    int32_t x = sse_cvtt(fx), y = sse_cvtt(fy);
    const int32_t wm = int32_t(at<uint16_t>(area, 0x14)) - 1;
    if (x < 0) fx = 0.0f, x = 0;
    if (x >= wm) x = wm - 1, fx = float(x);
    const int32_t hm = int32_t(at<uint16_t>(area, 0x16)) - 1;
    if (y < 0) fy = 0.0f, y = 0;
    if (y >= hm) y = hm - 1, fy = float(y);
    const uint32_t width = at<uint16_t>(area, 0x14);
    const float one = g(0x0083EB20);
    fx = fx - float(x);
    fy = fy - float(y);
    const uint32_t index = width * uint32_t(y) + at<uint32_t>(area, 0x18) + uint32_t(x);
    const uint32_t samples = at<uint32_t>(grid, 8);
    uint32_t corners[4];
    corners[0] = samples + index * 4;
    corners[1] = corners[0] + 4;
    corners[2] = samples + (width + index) * 4;
    corners[3] = corners[2] + 4;
    const float gy = one - fy, gx = one - fx;
    float weights[4];
    weights[0] = gx * gy;
    weights[2] = gx * fy;
    weights[1] = gy * fx;
    weights[3] = fy * fx;

    // the ambient: each corner's (r, g, b) times its weight, summed in corner order
    float rgb[4][3];
    for (int c = 0; c < 4; c++) {
        const uint32_t sample = at<uint32_t>(corners[c], 0);
        rgb[c][0] = GridChannel(sample);
        rgb[c][1] = GridChannel(sample >> 5);
        rgb[c][2] = GridChannel(sample >> 10);
    }
    float ambient[3];
    for (int i = 0; i < 3; i++) {
        float t = rgb[0][i] * weights[0];
        const float b = rgb[1][i] * weights[1];
        t = t + b;
        const float d = rgb[2][i] * weights[2];
        t = t + d;
        const float e = rgb[3][i] * weights[3];
        t = t + e;
        ambient[i] = t;
    }
    GuestArray<uint32_t, 0x20> own({});
    if (!out) {
        // the game's own buffer, 0x68 below its 16-aligned frame
        at<uint32_t>(out_slot, 0) = ((out_slot - 0x10) & ~15u) - 0x68;
        out = own.addr();
    }
    at<float>(out, 0) = ambient[0];
    at<float>(out, 4) = ambient[1];
    at<uint32_t>(out, 0x60) = 0;
    at<float>(out, 8) = ambient[2];

    // the corners' light references merged: {light, weight}
    uint16_t light[12] = {}, weight[12] = {};
    int32_t count = 0;
    for (int c = 0; c < 4; c++) {
        const uint32_t sample = at<uint32_t>(corners[c], 0);
        uint32_t n = (sample >> 15) & 3;
        if (!n) continue;
        uint32_t ref = at<uint32_t>(grid, 0x10) + (sample >> 17) * 4;
        for (; n; n--, ref += 4) {
            int32_t i = 0;
            while (i < count && light[i] != at<uint16_t>(ref, 0)) i++;
            if (i < count) {
                const double v = X87(double(int32_t(at<uint16_t>(ref, 2))) * double(weights[c]));
                x87_push(*t_ctx, X87(v + double(int32_t(weight[i]))));
                weight[i] = uint16_t(Call(0x001F0BF4, {}));  // _ftol
                continue;
            }
            light[count] = at<uint16_t>(ref, 0);
            x87_push(*t_ctx, X87(double(int32_t(at<uint16_t>(ref, 2))) * double(weights[c])));
            weight[count] = uint16_t(Call(0x001F0BF4, {}));  // _ftol
            count++;
        }
    }

    // the three strongest, each taken out of the merge in turn and added to the scene
    for (int32_t k = 0; k < (count < 3 ? count : 3); k++) {
        int32_t best = 0, strongest = 0;
        for (int32_t i = 0; i < count; i++) {
            if (int32_t(weight[i]) > strongest) strongest = weight[i], best = i;
        }
        weight[best] = 0;
        const uint32_t l = at<uint32_t>(grid, 0) + uint32_t(light[best]) * 0x1C;
        const uint32_t n = at<uint32_t>(out, 0x60);
        const uint32_t col = out + n * 16 + 0xC;
        const float w = float(strongest) * g(0x0083F03C);
        for (int i = 0; i < 3; i++) at<float>(col, i * 4) = at<float>(l, 0x10 + i * 4) * w;
        at<float>(col, 0xC) = w;
        const uint32_t dir_out = out + (n * 3 + 0xF) * 4;
        GuestArray<uint32_t, 8> args({});
        const uint32_t dir = args.addr(), color = args.addr() + 0x10;
        const uint32_t v[4] = {at<uint32_t>(l, 0), at<uint32_t>(l, 4), at<uint32_t>(l, 8), at<uint32_t>(l, 0)};
        if (at<float>(l, 0xC) == 0.0f) {
            for (int i = 0; i < 4; i++) at<uint32_t>(dir, i * 4) = v[i];
        } else {
            float d[4];
            for (int i = 0; i < 4; i++) d[i] = at<float>(point, i * 4) - std::bit_cast<float>(v[i]);
            float sq[3];
            for (int i = 0; i < 3; i++) sq[i] = d[i] * d[i];
            float len = sq[0] + sq[1];
            len = len + sq[2];
            float scale;
            if (len == 0.0f) {
                scale = g(0x0082E6A0);
            } else {
                const float a = std::bit_cast<float>(~title_global<uint32_t>(0x0082E620) & Bits(len));
                const float r = 1.0f / std::sqrt(a);
                float t = r * r;
                t = t * a;
                scale = g(0x0082E660) - t;
                scale = scale * r;
                scale = scale * g(0x0082E670);
            }
            for (int i = 0; i < 4; i++) at<float>(dir, i * 4) = d[i] * scale;
        }
        for (int i = 0; i < 4; i++) at<uint32_t>(color, i * 4) = at<uint32_t>(col, i * 4);
        Call(0x0006F960, {0xFFFFFFFF, dir, color});  // nglAddDirectionalLight
        for (int i = 0; i < 3; i++) at<uint32_t>(dir_out, i * 4) = at<uint32_t>(dir, i * 4);
        const float s = g(0x008DB118);
        const float c0 = at<float>(col, 0) * s;
        const float c2 = at<float>(col, 8) * s;
        const float c1 = s * at<float>(col, 4);
        const float sum[3] = {at<float>(out, 0) + c0, at<float>(out, 4) + c1, at<float>(out, 8) + c2};
        for (int i = 0; i < 3; i++) at<float>(out, i * 4) = sum[i];
        at<uint32_t>(out, 0x60) = at<uint32_t>(out, 0x60) + 1;
    }
    return Call(0x0006F8D0, {at<uint32_t>(out, 0), at<uint32_t>(out, 4), at<uint32_t>(out, 8)});  // nglSetAmbientColor
}

// R_ModelBoxBounds: a model's bounds (mins, maxs; 0 when it has no meshes, else 1) from each mesh's box (+0x38 the
// count, +0x3c the list; a mesh's +0 maxs, +0x10 mins, +0x28 its bone): all eight corners through the bone's matrix
// (0x40 bytes each in the bone list) and then the axis (ecx, three rows of three), in the game's SSE order
uint32_t R_ModelBoxBounds(uint32_t axis, uint32_t model, uint32_t mins, uint32_t maxs, uint32_t bones) {
    if (!at<uint32_t>(model, 0x38)) return 0;
    for (uint32_t i = 0; i < 3; i++) at<float>(mins, i * 4) = g(0x0082EED0);
    for (uint32_t i = 0; i < 3; i++) at<float>(maxs, i * 4) = g(0x0083EF2C);
    for (uint32_t k = 0; k < at<uint32_t>(model, 0x38); k++) {
        const uint32_t mesh = at<uint32_t>(at<uint32_t>(model, 0x3C), (k < at<uint32_t>(model, 0x38) ? k : 0) * 4);
        const uint32_t bone = (at<uint32_t>(mesh, 0x28) << 6) + bones;
        for (uint32_t c = 0; c < 8; c++) {
            const float x = at<float>(mesh, (c & 1) ? 0 : 0x10);
            const float y = at<float>(mesh, (c & 2) ? 4 : 0x14);
            const float z = at<float>(mesh, (c & 4) ? 8 : 0x18);
            float v[3];
            for (uint32_t i = 0; i < 3; i++) {
                const float a = at<float>(bone, i * 4) * x;
                float t = at<float>(bone, 0x30 + i * 4) + a;
                const float b = at<float>(bone, 0x10 + i * 4) * y;
                t = t + b;
                const float d = at<float>(bone, 0x20 + i * 4) * z;
                t = t + d;
                v[i] = t;
            }
            float o[3];
            for (uint32_t i = 0; i < 3; i++) {
                float t = at<float>(axis, i * 4) * v[0];
                const float b = at<float>(axis, 0x18 + i * 4) * v[2];
                t = t + b;
                const float d = at<float>(axis, 0xC + i * 4) * v[1];
                t = t + d;
                o[i] = t;
            }
            for (uint32_t i = 0; i < 3; i++) {
                if (at<float>(mins, i * 4) > o[i]) at<float>(mins, i * 4) = o[i];
                if (o[i] > at<float>(maxs, i * 4)) at<float>(maxs, i * 4) = o[i];
            }
        }
    }
    return 1;
}

// R_ModelBoneMatrices: a model's bone matrices (four rows of four floats, 0x40 bytes each), worked out in place from
// its first level of detail (the first non-zero pointer from +0x24; its +8 the bone info: +0 the count of local
// transforms, +4 those transforms, 0x30 bytes each, +0x10 the bone count, +0x14 a 12-byte entry per bone with the
// parent's slot at +8). A bone with no parent (negative) gets the rows at 0x0082e160 scaled by 0x0082e140 and the
// origin at 0x0082e290; any other bone its local 3x4 transform times its parent's matrix, rows written before the
// origin is summed (so a bone that is its own parent reads its new rows), sums in the game's SSE order
uint32_t R_ModelBoneMatrices(uint32_t model, uint32_t matrices) {
    uint32_t lod = 0;
    while (!at<uint32_t>(model, 0x24 + lod * 4)) lod++;
    const uint32_t info = at<uint32_t>(at<uint32_t>(model, 0x24 + lod * 4), 8);
    const int32_t count = Wrap(at<uint32_t>(info, 0x10));
    uint32_t i = 0;
    for (; Wrap(i) < count; i++) {
        const uint32_t out = matrices + (i << 6);
        const uint32_t slot = i < at<uint32_t>(info, 0x10) ? i : 0;
        const int32_t parent = Wrap(at<uint32_t>(at<uint32_t>(info, 0x14) + slot * 12, 8));
        if (parent < 0) {
            for (uint32_t r = 0; r < 3; r++) {
                const float s = g(0x0082E140);
                float row[4];
                for (uint32_t j = 0; j < 4; j++) row[j] = g(0x0082E160 + r * 0x10 + j * 4) * s;
                for (uint32_t j = 0; j < 4; j++) at<float>(out, r * 0x10 + j * 4) = row[j];
            }
            for (uint32_t j = 0; j < 4; j++) at<uint32_t>(out, 0x30 + j * 4) = title_global<uint32_t>(0x0082E290 + j * 4);
            continue;
        }
        const uint32_t bone = i < at<uint32_t>(info, 0) ? i : 0;
        const uint32_t local = bone * 0x30 + at<uint32_t>(info, 4);
        const uint32_t m = (uint32_t(parent) << 6) + matrices;
        float q[9], p[3][4];
        for (uint32_t k = 0; k < 9; k++) q[k] = at<float>(local, k * 4);
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t j = 0; j < 4; j++) p[r][j] = at<float>(m, r * 0x10 + j * 4);
        float rows[3][4];
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t j = 0; j < 4; j++) {
                const float a = p[0][j] * q[r * 3];
                const float b = p[1][j] * q[r * 3 + 1];
                const float c = p[2][j] * q[r * 3 + 2];
                float t = a + b;
                t = t + c;
                rows[r][j] = t;
            }
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t j = 0; j < 4; j++) at<float>(out, r * 0x10 + j * 4) = rows[r][j];
        // the origin: read after the rows are written, the parent's rows and the last three floats again
        const float q9 = at<float>(local, 0x24), q10 = at<float>(local, 0x28), q11 = at<float>(local, 0x2C);
        float org[4];
        for (uint32_t j = 0; j < 4; j++) {
            const float c = at<float>(m, 0x20 + j * 4) * q11;
            const float b = at<float>(m, 0x10 + j * 4) * q10;
            const float a = at<float>(m, j * 4) * q9;
            float t = at<float>(m, 0x30 + j * 4) + a;
            t = t + b;
            t = t + c;
            org[j] = t;
        }
        for (uint32_t j = 0; j < 4; j++) at<float>(out, 0x30 + j * 4) = org[j];
    }
    return i;
}

// R_AddStaticModel: a cell's static model (eax; +0x68 its model data, whose first level of detail is the first non-zero
// pointer from +0x24, its +8 the bone info with the bone count at +0x10, +0x28 the mesh count and +0x2c the meshes) put
// on the frame's lists. A model of more than 32 bones is left out (eax that level of detail, or its slot's address when
// the first slot is empty). Otherwise its bone matrices worked out into the game's 32 (0x98dc20, built once, guarded by
// bit 0 of 0x98e420) and the lights made ready (0x6f7c0). The lighting state (+0x64): 0 the first time, when the cell
// of its origin (+0x90, the point (x, y, z, x)) is looked for, the origin moved by 0x83f0d8 (-24) and then by 0x83ef04
// (24) when not found; a cell found with a light set gives the light grid's sample into +0 (R_SampleLightGrid, state
// 2); none gives the default ambient (1, 0, 0) at +0, the state 1 when a light set was found for no cell, else 0. State
// 2 applies the cached lighting (R_ApplyCachedLighting 0x23c380). A model whose alpha (+0x9c) is not 1 gets its colour
// (0x98dbe0: 2 and four of the alpha). The frame's scratch memory (0x9025a8, 8-aligned) gets a light state: two words
// cleared, room for 0x902904 slots, the bit of slot 0x902914 set and the lights put in that slot. Then each bone's mesh
// (by bone index, the first for one past the mesh count) that is there goes to nglListAddMesh (0x68850) with its bone
// matrix times the model's (rows +0x6c, +0x78, +0x84 and the origin +0x90; sums in the game's SSE order), the colour
// (or 0) and the light state. eax the bone count (0 when no bone info)
uint32_t R_AddStaticModel(uint32_t inst) {
    const uint32_t model = at<uint32_t>(inst, 0x68);
    auto lod_info = [&]() {
        uint32_t lod = 0;
        while (!at<uint32_t>(model, 0x24 + lod * 4)) lod++;
        return at<uint32_t>(at<uint32_t>(model, 0x24 + lod * 4), 8);
    };
    {
        uint32_t lod = 0;
        while (!at<uint32_t>(model, 0x24 + lod * 4)) lod++;
        const uint32_t first = at<uint32_t>(model, 0x24 + lod * 4);
        const uint32_t info = at<uint32_t>(first, 8);
        // eax: the level of detail, or the address of its slot when the first slot is empty (the game's search
        // leaves its pointer there)
        const uint32_t eax = lod ? model + 0x24 + lod * 4 : first;
        if (info && Wrap(at<uint32_t>(info, 0x10)) > 0x20) return eax;
    }
    if (!(title_global<uint8_t>(0x0098E420) & 1)) {
        title_global<uint32_t>(0x0098E420) |= 1;
        Call(0x00011240, {0x0098DC20, 0x40, 0x20, 0x0001B920});
    }
    // locals the callees read: +0 the origin, +0x10 a raised origin, +0x20 the cell, +0x24 the light state's
    // address, +0x28 the sample's spare slot, +0x40 a mesh's matrix
    GuestArray<uint32_t, 32> frame({});
    const uint32_t point = frame.addr(), raised = point + 0x10, cell = point + 0x20, state = point + 0x24;
    const uint32_t spare = point + 0x28, matrix = point + 0x40;
    R_ModelBoneMatrices(model, 0x0098DC20);
    // the model's matrix: three rows with w 0, the origin with w 1
    uint32_t mrow[4][4];
    for (uint32_t r = 0; r < 4; r++) {
        for (uint32_t j = 0; j < 3; j++) mrow[r][j] = at<uint32_t>(inst, 0x6C + r * 0xC + j * 4);
        mrow[r][3] = r == 3 ? title_global<uint32_t>(0x0083EB20) : 0;
    }
    const uint32_t lights = Call(0x0006F7C0, {});
    for (uint32_t j = 0; j < 3; j++) at<uint32_t>(point, j * 4) = at<uint32_t>(inst, 0x90 + j * 4);
    at<uint32_t>(point, 0xC) = at<uint32_t>(inst, 0x90);
    const uint32_t lit = at<uint32_t>(inst, 0x64);
    if (!lit) {
        at<uint32_t>(inst, 0x64) = 1;
        uint32_t grid = R_GetCellLighting(point, cell);
        for (uint32_t k = 0; !grid && k < 2; k++) {
            const float lift[4] = {0.0f, 0.0f, g(k ? 0x0083EF04 : 0x0083F0D8), 0.0f};
            for (uint32_t j = 0; j < 4; j++) at<float>(raised, j * 4) = at<float>(point, j * 4) + lift[j];
            grid = R_GetCellLighting(raised, cell);
        }
        if (!grid) at<uint32_t>(inst, 0x64) = 0;
        if (!grid || Wrap(at<uint32_t>(cell, 0)) < 0) {
            at<uint32_t>(inst, 0) = title_global<uint32_t>(0x0083EB20);
            at<uint32_t>(inst, 4) = 0;
            at<uint32_t>(inst, 8) = 0;
        } else {
            R_SampleLightGrid(at<uint32_t>(cell, 0), grid, point, inst, spare);
            at<uint32_t>(inst, 0x64) = 2;
        }
    } else if (lit == 2) {
        CallReg(&X86Context::esi, inst, 0x0023C380, {});
    }
    uint32_t color = 0;
    if (!(at<float>(inst, 0x9C) == g(0x0083EB20))) {
        if (!(title_global<uint8_t>(0x0098E420) & 2)) {
            title_global<uint32_t>(0x0098E420) |= 2;
            title_global<uint32_t>(0x0098DBE0) = 2;
        }
        const uint32_t a = at<uint32_t>(inst, 0x9C);
        for (uint32_t j = 0; j < 4; j++) title_global<uint32_t>(0x0098DBF0 + j * 4) = a;
        color = 0x0098DBE0;
    }
    // the light state in the frame's scratch memory
    const uint32_t s = (title_global<uint32_t>(0x009025A8) + 7) & ~7u;
    at<uint32_t>(state, 0) = s;
    const uint32_t slots = title_global<uint32_t>(0x00902904);
    at<uint32_t>(s, 0) = 0;
    at<uint32_t>(s, 4) = 0;
    const uint32_t mask = at<uint32_t>(s, 0);
    title_global<uint32_t>(0x009025A8) = s + slots * 4 + 8;
    const uint32_t slot = title_global<uint32_t>(0x00902914);
    at<uint32_t>(s, 0) = mask | (1u << (slot & 31));
    at<uint32_t>(s, 4) = at<uint32_t>(s, 4) | 0;
    at<uint32_t>(s, 8 + slot * 4) = lights;
    float m[4][4];
    for (uint32_t r = 0; r < 4; r++)
        for (uint32_t j = 0; j < 4; j++) m[r][j] = std::bit_cast<float>(mrow[r][j]);
    for (uint32_t i = 0;; i++) {
        const uint32_t info = lod_info();
        const int32_t count = info ? Wrap(at<uint32_t>(info, 0x10)) : 0;
        if (Wrap(i) >= count) return uint32_t(count);
        const uint32_t k = i < at<uint32_t>(info, 0x28) ? i : 0;
        const uint32_t mesh = at<uint32_t>(at<uint32_t>(info, 0x2C), k * 4);
        if (!mesh) continue;
        const uint32_t bone = 0x0098DC20 + i * 0x40;
        float b[4][4];
        for (uint32_t r = 0; r < 4; r++)
            for (uint32_t j = 0; j < 4; j++) b[r][j] = at<float>(bone, r * 0x10 + j * 4);
        float out[4][4];
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t j = 0; j < 4; j++) {
                const float z = m[2][j] * b[r][2];
                const float y = m[1][j] * b[r][1];
                const float x = m[0][j] * b[r][0];
                float t = x + y;
                t = t + z;
                out[r][j] = t;
            }
        for (uint32_t j = 0; j < 4; j++) {
            const float z = m[2][j] * b[3][2];
            const float y = m[1][j] * b[3][1];
            const float x = m[0][j] * b[3][0];
            float t = m[3][j] + x;
            t = t + y;
            t = t + z;
            out[3][j] = t;
        }
        for (uint32_t r = 0; r < 4; r++)
            for (uint32_t j = 0; j < 4; j++) at<float>(matrix, r * 0x10 + j * 4) = out[r][j];
        Call(0x00068850, {mesh, matrix, color, state});
    }
}

// R_LoadFloat / R_LoadInt (unused): the next four bytes of the world file being read (0x95e6f0 its data, 0x95e7e4
// the read offset, moved past them), as a float or a little-endian int
uint32_t R_LoadWord() {
    const uint32_t off = title_global<uint32_t>(0x0095E7E4), p = title_global<uint32_t>(0x0095E6F0) + off;
    const uint32_t v = uint32_t(at<uint8_t>(p, 0)) | uint32_t(at<uint8_t>(p, 1)) << 8 | uint32_t(at<uint8_t>(p, 2)) << 16 |
                       uint32_t(at<uint8_t>(p, 3)) << 24;
    title_global<uint32_t>(0x0095E7E4) = off + 4;
    return v;
}

// R_PointsDiffer (unused): whether a - b (eax, ecx) is past the epsilon 0x83eb84 on enough axes, in the game's
// order: x and y past it, or z past it with x or y past it
uint32_t R_PointsDiffer(uint32_t a, uint32_t b) {
    const float e = g(0x0083EB84);
    const float dx = at<float>(a, 0) - at<float>(b, 0), dy = at<float>(a, 4) - at<float>(b, 4);
    const float dz = at<float>(a, 8) - at<float>(b, 8);
    if (dx > e) return (dy > e || dz > e) ? 1 : 0;
    return (dy > e && dz > e) ? 1 : 0;
}

// R_SetPlaneSignbits (unused): a plane's distance (+0xc) less 0x83eb88 and its three corner choices (+0x10..+0x12:
// for each axis 0, 4, 8 when its normal's word is 0 or negative as an int, else 12 more)
void R_SetPlaneSignbits(uint32_t plane) {
    const float d = at<float>(plane, 0xC) - g(0x0083EB88);
    at<float>(plane, 0xC) = d;
    for (uint32_t i = 0; i < 3; i++) at<uint8_t>(plane, 0x10 + i) = uint8_t((at<int32_t>(plane, i * 4) <= 0 ? 0 : 12) + i * 4);
}

// R_BoxBehindPlane (unused): whether a box's (ecx) corner the plane (eax) chooses is behind it (z + y, then x, in
// the game's order)
uint32_t R_BoxBehindPlane(uint32_t plane, uint32_t box) {
    float d = at<float>(box + at<uint8_t>(plane, 0x12), 0) * at<float>(plane, 8);
    const float y = at<float>(box + at<uint8_t>(plane, 0x11), 0) * at<float>(plane, 4);
    d = d + y;
    const float x = at<float>(box + at<uint8_t>(plane, 0x10), 0) * at<float>(plane, 0);
    d = d + x;
    return at<float>(plane, 0xC) > d ? 1 : 0;
}

// R_MarkCluster (unused): a cluster's bit (eax) set in the view's two marks (+0x20 of the given view: +0 and +0x10)
// unless it is negative or already in its mask at +0x20; 1 when set
uint32_t R_MarkCluster(uint32_t cluster, uint32_t view) {
    if (Wrap(cluster) < 0) return 0;
    const uint8_t bit = uint8_t(1u << (cluster & 7));
    const uint32_t vis = at<uint32_t>(view, 0x20), byte = uint32_t(Wrap(cluster) >> 3);
    if (int32_t(at<int8_t>(vis + byte, 0x20)) & bit) return 0;
    at<uint8_t>(vis + byte, 0x10) |= bit;
    at<uint8_t>(vis + byte, 0) |= bit;
    return 1;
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

// R_AddCellEntities (cell, planes, count; cdecl)
DECOMP_FUNC(00238AE0) {
    decomp::R_AddCellEntities(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Wrap(decomp::Arg(ctx, 2)));
    decomp::ReturnCdecl(ctx);
}

// R_AddCellSurfaces (esi the cell; planes, count; cdecl)
DECOMP_FUNC(0023FEE0) {
    decomp::R_AddCellSurfaces(ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// R_AddEntitiesToCells (planes, count; cdecl): its locals in the game's own frame, below the return address
DECOMP_FUNC(0023FFB0) {
    const uint32_t ret = ctx.esp;
    const uint32_t frame = ((ret - 4) & ~15u) - 0xF0;
    const uint32_t planes = decomp::Arg(ctx, 0), count = decomp::Arg(ctx, 1);
    decomp::at<uint32_t>(ret - 4, 0) = ctx.ebp;  // the registers it saves, where the game saves them
    decomp::at<uint32_t>(frame, 8) = ctx.ebx, decomp::at<uint32_t>(frame, 4) = ctx.esi, decomp::at<uint32_t>(frame, 0) = ctx.edi;
    ctx.esp = frame;
    decomp::R_AddEntitiesToCells(frame, planes, decomp::Wrap(count));
    ctx.esp = ret;
    decomp::ReturnCdecl(ctx);
}

// R_SetupEntityLighting (eax the cache, edi the origin; cdecl): eax as the last call left it
DECOMP_FUNC(00243770) {
    ctx.eax = decomp::R_SetupEntityLighting(ctx.eax, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// R_SampleLightGrid (eax the cell; grid, point, out; stdcall): eax as the game leaves it
DECOMP_FUNC(00242E90) {
    using decomp::Arg;
    ctx.eax = decomp::R_SampleLightGrid(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp + 0xC);
    ctx.esp += 4 + 0xC;
}

// R_SampleLightGridStatic (eax the cell; grid, point, directions, colors; stdcall): eax as the game leaves it
DECOMP_FUNC(00242730) {
    using decomp::Arg;
    ctx.eax = decomp::R_SampleLightGridStatic(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// R_ModelBoxBounds (ecx the axis; model, mins, maxs, bones; cdecl): eax 1, or 0 when no meshes
DECOMP_FUNC(00240F70) {
    using decomp::Arg;
    ctx.eax = decomp::R_ModelBoxBounds(ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// R_ModelBoneMatrices (model, matrices; cdecl): eax the bone count (0 when none)
DECOMP_FUNC(00241FF0) {
    using decomp::Arg;
    ctx.eax = decomp::R_ModelBoneMatrices(Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// R_AddStaticModel (eax the static model): eax the bone count, or as above for one with too many bones
DECOMP_FUNC(002438B0) {
    ctx.eax = decomp::R_AddStaticModel(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// R_LoadFloat: xmm0 the float, eax the new offset, cl and dl the last two bytes
DECOMP_FUNC(00235D40) {
    const uint32_t v = decomp::R_LoadWord();
    ctx.xmm[0].u[0] = v, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.eax = decomp::title_global<uint32_t>(0x0095E7E4);
    ctx.ecx = (decomp::title_global<uint32_t>(0x0095E6F0) & ~0xFFu) | (v >> 24);
    ctx.edx = (ctx.edx & ~0xFFu) | ((v >> 16) & 0xFF);
    decomp::ReturnCdecl(ctx);
}

// R_LoadInt: eax the int, ecx the new offset, edx the first byte
DECOMP_FUNC(00235D80) {
    ctx.eax = decomp::R_LoadWord();
    ctx.ecx = decomp::title_global<uint32_t>(0x0095E7E4);
    ctx.edx = ctx.eax & 0xFF;
    decomp::ReturnCdecl(ctx);
}

// R_PointsDiffer (eax a, ecx b): eax the answer, xmm0 the epsilon
DECOMP_FUNC(00235DE0) {
    ctx.eax = decomp::R_PointsDiffer(ctx.eax, ctx.ecx);
    ctx.xmm[0].f[0] = decomp::g(0x0083EB84), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// R_SetPlaneSignbits (eax the plane): xmm0 the new distance
DECOMP_FUNC(00235EC0) {
    decomp::R_SetPlaneSignbits(ctx.eax);
    ctx.xmm[0].u[0] = decomp::at<uint32_t>(ctx.eax, 0xC), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.ecx = (decomp::at<uint32_t>(ctx.eax, 8) & ~0xFFu) | decomp::at<uint8_t>(ctx.eax, 0x12);
    ctx.edx = (decomp::at<uint32_t>(ctx.eax, 4) & ~0xFFu) | decomp::at<uint8_t>(ctx.eax, 0x11);
    decomp::ReturnCdecl(ctx);
}

// R_BoxBehindPlane (eax the plane, ecx the box): eax the answer
DECOMP_FUNC(00235F10) {
    ctx.eax = decomp::R_BoxBehindPlane(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// R_MarkCluster (eax the cluster; view; cdecl): eax 1 when marked
DECOMP_FUNC(00236410) {
    const uint32_t cluster = ctx.eax;
    ctx.eax = decomp::R_MarkCluster(cluster, decomp::Arg(ctx, 0));
    ctx.edx = 1u << (cluster & 7);
    ctx.ecx = decomp::Wrap(cluster) < 0 ? (cluster & 7) : decomp::at<uint32_t>(decomp::Arg(ctx, 0), 0x20);
    decomp::ReturnCdecl(ctx);
}
