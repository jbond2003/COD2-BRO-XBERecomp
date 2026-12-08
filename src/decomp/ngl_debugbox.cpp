// nglDebugMesh_AddBox: the 24 corners of a box (six faces of four) appended to a debug mesh, decompiled. The game
// builds its debug meshes (the solid unit box and the wire box's edges) once, in nglInitDebugMeshes.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

namespace {

// a sign vector of the game's: its four lanes built in the frame by movss
struct Signs {
    float v[4];
};

// one corner, its four lanes as the game's mulps and addps leave them
struct Corner {
    X86Xmm product;  // half * signs (mulps, the half size first)
    X86Xmm sum;      // centre + product (addps, the centre first)
};

// a corner: the centre (its four dwords read again for every corner) plus the half size times the signs, its x, y
// and z written to the writer's next vertex (the material's section [+4]: vertices at [+0x54] + [+0x44], 12 bytes
// each), then the writer's vertex count one up. dst and base are the vertex address and the section's vertex base
Corner AddCorner(uint32_t writer, uint32_t center, const X86Xmm& half, const Signs& signs, uint32_t& dst,
                 uint32_t& base) {
    Corner c;
    X86Xmm centre;
    for (int i = 0; i < 4; i++) centre.u[i] = at<uint32_t>(center, i * 4);
    const uint32_t section = at<uint32_t>(at<uint32_t>(writer, 4), 4);
    const uint32_t index = at<uint32_t>(writer, 8);
    base = at<uint32_t>(section, 0x54) + at<uint32_t>(section, 0x44);
    dst = base + index * 12;
    for (int i = 0; i < 4; i++) {
        const float h = half.f[i];
        c.product.f[i] = h * signs.v[i];
    }
    for (int i = 0; i < 4; i++) {
        const float p = centre.f[i];
        c.sum.f[i] = p + c.product.f[i];
    }
    at<uint32_t>(dst, 0) = c.sum.u[0];
    at<uint32_t>(dst, 4) = c.sum.u[1];
    at<uint32_t>(dst, 8) = c.sum.u[2];
    at<uint32_t>(writer, 8) = at<uint32_t>(writer, 8) + 1;
    return c;
}

}  // namespace

// nglDebugMesh_AddBox (size in eax, 16-byte aligned; writer in esi: [+4] its material, [+8] its vertex count; centre
// in edi): twice, with s = 1 and then s = 1 * -1, the faces y = s, x = s and z = s, each a strip of four
// (nglMeshBuilder_AddStrip(4, 12)) and its four corners centre + size/2 * signs (the w lane of each sign vector is
// its x lane, the face's s on the x = s face). Registers as the game leaves them: eax the last vertex, ecx the vertex
// count, edx the section's vertex base, xmm0-5 those of the last two corners
void nglDebugMesh_AddBox(X86Context& ctx, uint32_t size, uint32_t writer, uint32_t center) {
    const float k = g(0x0083EB24);  // 0.5
    X86Xmm half;
    for (int i = 0; i < 4; i++) {
        const float v = at<float>(size, i * 4);
        half.f[i] = v * k;
    }
    float s = g(0x0083EB20);  // 1
    float minus = 0.0f;
    Corner c3{}, c4{};
    uint32_t dst = 0, base = 0;
    for (int side = 0; side < 2; side++) {
        Call(0x0001D280, {4, 0x0C});
        float one = g(0x0083EB20), neg = g(0x0083EB34);  // 1, -1
        AddCorner(writer, center, half, {{neg, s, one, neg}}, dst, base);
        AddCorner(writer, center, half, {{one, s, one, one}}, dst, base);
        AddCorner(writer, center, half, {{neg, s, neg, neg}}, dst, base);
        AddCorner(writer, center, half, {{one, s, neg, one}}, dst, base);

        Call(0x0001D280, {4, 0x0C});
        one = g(0x0083EB20), neg = g(0x0083EB34);
        AddCorner(writer, center, half, {{s, neg, one, s}}, dst, base);
        AddCorner(writer, center, half, {{s, one, one, s}}, dst, base);
        AddCorner(writer, center, half, {{s, neg, neg, s}}, dst, base);
        AddCorner(writer, center, half, {{s, one, neg, s}}, dst, base);

        Call(0x0001D280, {4, 0x0C});
        neg = g(0x0083EB34), one = g(0x0083EB20);
        AddCorner(writer, center, half, {{neg, one, s, neg}}, dst, base);
        AddCorner(writer, center, half, {{one, one, s, one}}, dst, base);
        c3 = AddCorner(writer, center, half, {{neg, neg, s, neg}}, dst, base);
        c4 = AddCorner(writer, center, half, {{one, neg, s, one}}, dst, base);
        minus = neg;
        s = s * minus;
    }
    ctx.eax = dst;
    ctx.ecx = at<uint32_t>(writer, 8);
    ctx.edx = base;
    ctx.xmm[0] = X86Xmm{};
    ctx.xmm[0].f[0] = minus;
    ctx.xmm[1] = X86Xmm{};
    ctx.xmm[1].u[0] = c4.sum.u[2];
    ctx.xmm[2] = X86Xmm{};
    ctx.xmm[2].f[0] = s;
    ctx.xmm[3] = c4.product;
    ctx.xmm[4] = X86Xmm{};
    ctx.xmm[4].u[0] = c3.sum.u[2];
    ctx.xmm[5] = c3.sum;
}

}  // namespace decomp

// the size in eax, the writer in esi, the centre in edi
DECOMP_FUNC(0006C2B0) {
    decomp::nglDebugMesh_AddBox(ctx, ctx.eax, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}
