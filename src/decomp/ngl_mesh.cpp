// The mesh builder's index strips, a mesh's level of detail by its view depth, a mesh matrix with its scale taken
// out and a mesh section's bone matrix palette, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

uint32_t AnimScript_AppendIndices(uint32_t list, uint32_t count, uint32_t base);  // anim_script.cpp
uint32_t nglNode_GetWorldInverse(uint32_t node, uint32_t out);                       // ngl_matrix.cpp

// nglMeshBuilder_AddStrip: a strip of count indices (first argument) from the builder's next vertex (its vertex
// count divided by the stride, second argument), appended by nglMeshBuilder_AddIndexRun (0x1D230, in anim_script.cpp
// as AnimScript_AppendIndices); after the first strip, joined to the last one by repeated indices (two, or three to
// keep the winding). The count's stack slot ends as the indices added; eax and ecx as the game leaves them
void nglMeshBuilder_AddStrip(uint32_t count, uint32_t stride, uint32_t count_slot, uint32_t& eax, uint32_t& ecx) {
    eax = title_global<uint32_t>(0x00902960) / stride;
    const uint32_t buf = title_global<uint32_t>(0x0090296C);
    const uint32_t mesh = title_global<uint32_t>(0x00902930);
    eax += at<uint32_t>(mesh, 0x40);
    uint32_t added = count;
    if (at<uint32_t>(mesh, 0x2C) != 0) {
        const bool even = (~title_global<uint8_t>(0x00902958) & 1) != 0;
        at<uint32_t>(count_slot, 0) = even ? count + 2 : count + 3;
        uint32_t n = title_global<uint32_t>(0x00902964);
        at<uint16_t>(buf, n * 2) = at<uint16_t>(buf, n * 2 - 2);
        n = title_global<uint32_t>(0x00902964) + 1;
        title_global<uint32_t>(0x00902964) = n;
        at<uint16_t>(buf, n * 2) = uint16_t(eax);
        n = title_global<uint32_t>(0x00902964) + 1;
        title_global<uint32_t>(0x00902964) = n;
        if (!even) {
            at<uint16_t>(buf, n * 2) = uint16_t(eax);
            title_global<uint32_t>(0x00902964) += 1;
        }
        AnimScript_AppendIndices(buf, count, eax);
        added = at<uint32_t>(count_slot, 0);
    } else {
        AnimScript_AppendIndices(buf, count, eax);
    }
    title_global<uint32_t>(0x00902958) = count;
    ecx = at<uint32_t>(mesh, 0x2C) + added;
    eax = at<uint32_t>(mesh, 0x40) + count;
    at<uint32_t>(mesh, 0x2C) = ecx;
    at<uint32_t>(mesh, 0x40) = eax;
}

namespace {
// four lanes of a row times a scalar, plus a row, the game's SSE order: row3 + row0*x, + row1*y, + row2*z
void TransformPoint(uint32_t m0, uint32_t m1, uint32_t m2, uint32_t m3, const float v[3], float out[4]) {
    for (uint32_t i = 0; i < 4; i++) {
        const float a = at<float>(m0, i * 4) * v[0];
        float s = at<float>(m3, i * 4) + a;
        const float b = at<float>(m1, i * 4) * v[1];
        s = s + b;
        const float c = at<float>(m2, i * 4) * v[2];
        s = s + c;
        out[i] = s;
    }
}
}  // namespace

// nglSelectMeshLodWithMatrix: the mesh's centre (+0x20) through the matrix and then the scene's view (+0x150); the
// level of detail is one past the last of the mesh's levels (+0x18 their count, +0x1c 8 bytes each, +4 the distance)
// whose distance the view depth is beyond, 0 when none
uint32_t nglSelectMeshLodWithMatrix(uint32_t mesh, uint32_t m) {
    const float c[3] = {at<float>(mesh, 0x20), at<float>(mesh, 0x24), at<float>(mesh, 0x28)};
    float p[4], q[4];
    TransformPoint(m, m + 0x10, m + 0x20, m + 0x30, c, p);
    const uint32_t view = title_global<uint32_t>(0x0090259C) + 0x150;
    TransformPoint(view, view + 0x10, view + 0x20, view + 0x30, p, q);
    const float depth = q[2];
    for (int32_t i = Wrap(at<uint32_t>(mesh, 0x18) - 1); i >= 0; i--)
        if (depth > at<float>(at<uint32_t>(mesh, 0x1C) + uint32_t(i) * 8, 4)) return uint32_t(i) + 1;
    return 0;
}

// nglScaleMeshMatrix: the largest of the scale's (+0x10 of the second matrix) absolute x, y, z (by the game's maxps
// order) to *out, and the static matrix 0x902af0 (its guard bit at 0x902b30) the first matrix with its rows times the
// scale's x, y and z, its last row kept; eax the static matrix
uint32_t nglScaleMeshMatrix(uint32_t m, uint32_t scaled, uint32_t out) {
    uint32_t sb[4];
    float s[4], a[4];
    for (uint32_t i = 0; i < 4; i++) {
        sb[i] = at<uint32_t>(scaled, 0x10 + i * 4);
        s[i] = std::bit_cast<float>(sb[i]);
        a[i] = std::bit_cast<float>(~title_global<uint32_t>(0x007BDCE0 + i * 4) & sb[i]);
    }
    const float zy = a[2] > a[1] ? a[2] : a[1];  // maxps: the second operand when not greater (or NaN)
    const float big = zy > a[0] ? zy : a[0];
    at<float>(out, 0) = big;
    if (!(title_global<uint8_t>(0x00902B30) & 1)) title_global<uint32_t>(0x00902B30) |= 1;
    for (uint32_t r = 0; r < 3; r++)
        for (uint32_t i = 0; i < 4; i++) {
            const float v = at<float>(m, r * 0x10 + i * 4) * s[r];
            title_global<float>(0x00902AF0 + r * 0x10 + i * 4) = v;
        }
    for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(0x00902B20 + i * 4) = at<uint32_t>(m, 0x30 + i * 4);
    return 0x00902AF0;
}

namespace {
struct Row {
    float v[4];
};
Row LoadRow(uint32_t addr) {
    Row r;
    for (uint32_t i = 0; i < 4; i++) r.v[i] = at<float>(addr, i * 4);
    return r;
}
// the weights w.x, w.y, w.z of three rows, the game's SSE order: (b0*x + b1*y) + b2*z
Row Weigh3(const Row& b0, const Row& b1, const Row& b2, const Row& w) {
    Row r;
    for (uint32_t i = 0; i < 4; i++) {
        const float x = b0.v[i] * w.v[0];
        const float y = b1.v[i] * w.v[1];
        float s = x + y;
        const float z = b2.v[i] * w.v[2];
        s = s + z;
        r.v[i] = s;
    }
    return r;
}
// a point through four rows: ((b3 + b0*x) + b1*y) + b2*z
Row Weigh4(const Row& b0, const Row& b1, const Row& b2, const Row& b3, const Row& w) {
    Row r;
    for (uint32_t i = 0; i < 4; i++) {
        const float x = b0.v[i] * w.v[0];
        float s = b3.v[i] + x;
        const float y = b1.v[i] * w.v[1];
        s = s + y;
        const float z = b2.v[i] * w.v[2];
        s = s + z;
        r.v[i] = s;
    }
    return r;
}
// rows 0-2 of a bone: the bind matrix's (a) rows as weights of the instance matrix's (b) rows 0-2
void BoneRows(uint32_t a, uint32_t b, Row rows[3]) {
    const Row b0 = LoadRow(b), b1 = LoadRow(b + 0x10), b2 = LoadRow(b + 0x20);
    for (uint32_t r = 0; r < 3; r++) rows[r] = Weigh3(b0, b1, b2, LoadRow(a + r * 0x10));
}
// row 3 of a bone: the bind matrix's row 3 through the instance matrix, read after rows 0-2 are written
Row BoneOrigin(uint32_t a, uint32_t b) {
    return Weigh4(LoadRow(b), LoadRow(b + 0x10), LoadRow(b + 0x20), LoadRow(b + 0x30), LoadRow(a + 0x30));
}
void StoreRows(uint32_t out, const Row* rows, uint32_t n) {
    for (uint32_t r = 0; r < n; r++)
        for (uint32_t i = 0; i < 4; i++) at<float>(out, r * 0x10 + i * 4) = rows[r].v[i];
}
}  // namespace

// nglBuildBoneMatrixPalette: a mesh section's (third argument; +8 its bone count, +0xc its 16-bit bone indices, both
// read again for each bone) bone palette, one 4x4 matrix per bone into out, by the node's instance (+0x90) flags (its
// first word): 0x10 the instance matrices (+8) copied; 0x8 each bone's bind matrix (the node's model +0x88, its
// +0x14) through its instance matrix; 0x4 that through the node's world inverse too; else identities (the rows at
// 0x7bdd90 times 0x7bdd70's x, the last row 0x7bdec0). Rows 0-2 are written before row 3 is read. eax as the game
// leaves it: the bones done (0x10, 0x8), the count (0x4), the last row's end past out (identities; 0 with no bones)
uint32_t nglBuildBoneMatrixPalette(uint32_t out, uint32_t node, uint32_t section) {
    const uint32_t inst = at<uint32_t>(node, 0x90);
    const uint8_t flags = at<uint8_t>(inst, 0);
    const auto bone = [section](uint32_t i) { return uint32_t(at<uint16_t>(at<uint32_t>(section, 0xC), i * 2)); };
    if (flags & 0x10) {
        const uint32_t mats = at<uint32_t>(inst, 8);
        uint32_t i = 0;
        for (; i < at<uint32_t>(section, 8); i++) {
            const uint32_t src = mats + (bone(i) << 6), dst = out + i * 0x40;
            for (uint32_t k = 0; k < 0x40; k += 4) at<uint32_t>(dst, k) = at<uint32_t>(src, k);
        }
        return i;
    }
    if (flags & 0x08) {
        const uint32_t mats = at<uint32_t>(inst, 8);
        const uint32_t bind = at<uint32_t>(at<uint32_t>(node, 0x88), 0x14);
        uint32_t i = 0;
        for (; i < at<uint32_t>(section, 8); i++) {
            const uint32_t k = bone(i) << 6, a = bind + k, b = mats + k, dst = out + i * 0x40;
            Row rows[3];
            BoneRows(a, b, rows);
            StoreRows(dst, rows, 3);
            const Row t = BoneOrigin(a, b);
            StoreRows(dst + 0x30, &t, 1);
        }
        return i;
    }
    if (flags & 0x04) {
        const uint32_t mats = at<uint32_t>(inst, 8);
        const uint32_t bind = at<uint32_t>(at<uint32_t>(node, 0x88), 0x14);
        Row v[4];
        {
            GuestArray<uint32_t, 16> inverse({});
            nglNode_GetWorldInverse(node, inverse.addr());
            for (uint32_t r = 0; r < 4; r++) v[r] = LoadRow(inverse.addr() + r * 0x10);
        }
        uint32_t count = at<uint32_t>(section, 8);
        for (uint32_t i = 0; i < count; i++) {
            const uint32_t k = bone(i) << 6, a = bind + k, b = mats + k, dst = out + i * 0x40;
            Row m[3], rows[3];
            BoneRows(a, b, m);
            for (uint32_t r = 0; r < 3; r++) rows[r] = Weigh3(v[0], v[1], v[2], m[r]);
            {
                // the game builds the three rows in a block made by its vector constructor (a no-op) and copies it
                GuestArray<uint32_t, 12> block({});
                Call(0x00011240, {block.addr(), 0x10, 3, 0x0001B920});
                StoreRows(block.addr(), rows, 3);
                for (uint32_t o = 0; o < 0x30; o += 4) at<uint32_t>(dst, o) = at<uint32_t>(block.addr(), o);
            }
            const Row t = Weigh4(v[0], v[1], v[2], v[3], BoneOrigin(a, b));
            StoreRows(dst + 0x30, &t, 1);
            count = at<uint32_t>(section, 8);
        }
        return count;
    }
    uint32_t eax = at<uint32_t>(section, 8);
    for (uint32_t i = 0; i < at<uint32_t>(section, 8); i++) {
        const uint32_t dst = out + i * 0x40;
        for (uint32_t r = 0; r < 3; r++) {
            const float one = g(0x007BDD70);
            Row row = LoadRow(0x007BDD90 + r * 0x10);
            for (uint32_t c = 0; c < 4; c++) row.v[c] = row.v[c] * one;
            StoreRows(dst + r * 0x10, &row, 1);
        }
        for (uint32_t o = 0; o < 0x10; o += 4) at<uint32_t>(dst, 0x30 + o) = title_global<uint32_t>(0x007BDEC0 + o);
        eax = dst + 0x60;
    }
    return eax;
}

}  // namespace decomp

// the count and the stride on the stack
DECOMP_FUNC(0001D280) {
    decomp::nglMeshBuilder_AddStrip(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 4, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}


// nglSelectMeshLodWithMatrix (mesh, matrix; cdecl): eax the level
DECOMP_FUNC(000683A0) {
    ctx.eax = decomp::nglSelectMeshLodWithMatrix(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// nglScaleMeshMatrix (matrix, scaled, out; cdecl): eax the static matrix
DECOMP_FUNC(00068680) {
    ctx.eax = decomp::nglScaleMeshMatrix(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// nglBuildBoneMatrixPalette (out, node, section; cdecl; no caller in the game): eax as the game leaves it
DECOMP_FUNC(00068F70) {
    ctx.eax = decomp::nglBuildBoneMatrixPalette(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}
