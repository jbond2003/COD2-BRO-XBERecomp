// Reference only, not compiled: the readable versions of functions of src/decomp/renderer/ngl_debug.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// a debug triangle (three corners of four words) from its corners: a at +0, b at +0x10, c at +0x20, copied word by
// word in that order
void DebugDraw_MakeTriangle(uint32_t out, uint32_t a, uint32_t b, uint32_t c) {
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(a, i);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, 0x10 + i) = at<uint32_t>(b, i);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, 0x20 + i) = at<uint32_t>(c, i);
}

uint32_t ZeroAlloc(uint32_t size) {
    const uint32_t p = Call(kZAlloc, {size});
    Call(kMemset, {p, 0, size});
    return p;
}

// DebugDraw_AddLine: a line from a to b (ebx) in a colour with a width, living `life` frames (fading over them when
// fade is set and life is not 0), up to 0x400 lines, the arrays made on first use. eax the life (or the count/0 when
// not added)
uint32_t DebugDraw_AddLine(uint32_t b, uint32_t a, uint32_t color, uint32_t width, uint32_t life, uint32_t keep,
                           uint32_t fade) {
    if (!title_global<uint32_t>(0x0092BE80)) return 0;
    uint32_t n = title_global<uint32_t>(0x0092BF74);
    title_global<uint32_t>(0x0092BF70) = 0x400;
    if (Wrap(n + 1) > 0x400) return n;
    const uint8_t tag = keep ? title_global<uint8_t>(0x0092BF88) : 2;
    if (!title_global<uint32_t>(0x0092BF78)) {
        title_global<uint32_t>(0x0092BF78) = ZeroAlloc(0xB000);
        title_global<uint32_t>(0x0092BF7C) = ZeroAlloc(title_global<uint32_t>(0x0092BF70));
        title_global<uint32_t>(0x0092BF80) = ZeroAlloc(title_global<uint32_t>(0x0092BF70) << 2);
        title_global<uint32_t>(0x0092BF84) = ZeroAlloc(title_global<uint32_t>(0x0092BF70) << 2);
        n = 0;
        title_global<uint32_t>(0x0092BF74) = 0;
    }
    const uint32_t rec = n * 0x2C + title_global<uint32_t>(0x0092BF78);
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(rec, i * 4) = at<uint32_t>(a, i * 4);
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(rec, 0xC + i * 4) = at<uint32_t>(b, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(rec, 0x18 + i * 4) = at<uint32_t>(color, i * 4);
    at<uint32_t>(rec, 0x28) = width;
    const uint32_t k = title_global<uint32_t>(0x0092BF74);
    if (fade && life) {
        const float f = float(int32_t(life));
        at<float>(title_global<uint32_t>(0x0092BF84), k * 4) = g(0x0083EB20) / f;
    } else {
        at<float>(title_global<uint32_t>(0x0092BF84), k * 4) = 0.0f;
    }
    at<uint8_t>(title_global<uint32_t>(0x0092BF7C), title_global<uint32_t>(0x0092BF74)) = tag;
    at<uint32_t>(title_global<uint32_t>(0x0092BF80), title_global<uint32_t>(0x0092BF74) * 4) = life;
    title_global<uint32_t>(0x0092BF74) += 1;
    return life;
}

// DebugDraw_AddString: a string at a position in a colour (edi) and scale, up to 0x100 strings, the arrays made on
// first use. eax the new count (the count + 1 when full, 0 when off)
uint32_t DebugDraw_AddString(uint32_t color, uint32_t pos, uint32_t scale, uint32_t text, uint32_t keep) {
    if (!title_global<uint32_t>(0x0092BE80)) return 0;
    uint32_t n = title_global<uint32_t>(0x0092BF64);
    title_global<uint32_t>(0x0092BF60) = 0x100;
    if (Wrap(n + 1) > 0x100) return n + 1;
    const uint8_t tag = keep ? title_global<uint8_t>(0x0092BF88) : 2;
    if (!title_global<uint32_t>(0x0092BF68)) {
        title_global<uint32_t>(0x0092BF68) = ZeroAlloc(0x8400);
        title_global<uint32_t>(0x0092BF6C) = ZeroAlloc(title_global<uint32_t>(0x0092BF60));
        n = 0;
        title_global<uint32_t>(0x0092BF64) = 0;
    }
    const uint32_t rec = n * 0x84 + title_global<uint32_t>(0x0092BF68);
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(rec, i * 4) = at<uint32_t>(pos, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(rec, 0xC + i * 4) = at<uint32_t>(color, i * 4);
    at<uint32_t>(rec, 0x1C) = scale;
    Call(0x001EED80, {rec + 0x20, text, 0x5F});  // strncpy
    at<uint8_t>(rec, 0x7F) = 0;
    at<uint32_t>(rec, 0x80) = 0;
    at<uint8_t>(title_global<uint32_t>(0x0092BF6C), title_global<uint32_t>(0x0092BF64)) = tag;
    const uint32_t count = title_global<uint32_t>(0x0092BF64) + 1;
    title_global<uint32_t>(0x0092BF64) = count;
    return count;
}

// DebugDraw_Flush: with flip set the frame parity flipped and this frame's tag the new parity, else the one-frame
// tag 2. Strings with the tag removed (the last moved into the gap) and the rest handed to the renderer
// (0x928568); lines with the tag lose a frame of life and fade their alpha (+0x24), those dead removed the same way,
// and the rest handed to the renderer (0x92856c). eax the line call's result, else 0
uint32_t DebugDraw_Flush(uint32_t flip) {
    if (!title_global<uint32_t>(0x0092BE80)) return 0;
    uint8_t tag = 2;
    if (flip) {
        tag = title_global<uint8_t>(0x0092BF88) == 0;
        title_global<uint8_t>(0x0092BF88) = tag;
    }
    if (title_global<uint32_t>(0x0092BF68)) {
        int32_t n = Wrap(title_global<uint32_t>(0x0092BF64));
        for (int32_t i = 0; i < n;) {
            const uint32_t tags = title_global<uint32_t>(0x0092BF6C);
            if (at<uint8_t>(tags, uint32_t(i)) != tag) {
                i++;
                continue;
            }
            n--;
            title_global<uint32_t>(0x0092BF64) = uint32_t(n);
            at<uint8_t>(tags, uint32_t(i)) = at<uint8_t>(tags, uint32_t(n));
            const uint32_t recs = title_global<uint32_t>(0x0092BF68);
            const uint32_t last = uint32_t(title_global<int32_t>(0x0092BF64)) * 0x84 + recs;
            for (uint32_t w = 0; w < 0x84; w += 4) at<uint32_t>(recs + uint32_t(i) * 0x84, w) = at<uint32_t>(last, w);
            n = Wrap(title_global<uint32_t>(0x0092BF64));
        }
        Call(title_global<uint32_t>(0x00928568), {title_global<uint32_t>(0x0092BF68), uint32_t(n)});
    }
    if (!title_global<uint32_t>(0x0092BF78)) return 0;
    for (int32_t i = 0; i < Wrap(title_global<uint32_t>(0x0092BF74));) {
        if (at<uint8_t>(title_global<uint32_t>(0x0092BF7C), uint32_t(i)) != tag) {
            i++;
            continue;
        }
        at<uint32_t>(title_global<uint32_t>(0x0092BF80), uint32_t(i) * 4) -= 1;
        const uint32_t recs = title_global<uint32_t>(0x0092BF78);
        const float alpha = at<float>(recs + uint32_t(i) * 0x2C, 0x24) - at<float>(title_global<uint32_t>(0x0092BF84), uint32_t(i) * 4);
        at<float>(recs + uint32_t(i) * 0x2C, 0x24) = alpha;
        if (Wrap(at<uint32_t>(title_global<uint32_t>(0x0092BF80), uint32_t(i) * 4)) > 0) {
            i++;
            continue;
        }
        const uint32_t n = title_global<uint32_t>(0x0092BF74) - 1;
        title_global<uint32_t>(0x0092BF74) = n;
        const uint32_t tags = title_global<uint32_t>(0x0092BF7C);
        at<uint8_t>(tags, uint32_t(i)) = at<uint8_t>(tags, n);
        const uint32_t lives = title_global<uint32_t>(0x0092BF80);
        at<uint32_t>(lives, uint32_t(i) * 4) = at<uint32_t>(lives, title_global<uint32_t>(0x0092BF74) * 4);
        const uint32_t fades = title_global<uint32_t>(0x0092BF84);
        at<uint32_t>(fades, uint32_t(i) * 4) = at<uint32_t>(fades, title_global<uint32_t>(0x0092BF74) * 4);
        const uint32_t lines = title_global<uint32_t>(0x0092BF78);
        const uint32_t last = title_global<uint32_t>(0x0092BF74) * 0x2C + lines;
        for (uint32_t w = 0; w < 0x2C; w += 4) at<uint32_t>(lines + uint32_t(i) * 0x2C, w) = at<uint32_t>(last, w);
    }
    return Call(title_global<uint32_t>(0x0092856C), {title_global<uint32_t>(0x0092BF78), title_global<uint32_t>(0x0092BF74)});
}

// DebugDraw_MakeTriangle (out, a; edx b, ecx c; ret 8): eax out, ecx c's last word, edx its third
DECOMP_FUNC(00027D60) {
    const uint32_t out = decomp::Arg(ctx, 0), c = ctx.ecx;
    decomp::DebugDraw_MakeTriangle(out, decomp::Arg(ctx, 1), ctx.edx, c);
    ctx.eax = out, ctx.edx = decomp::at<uint32_t>(c, 8), ctx.ecx = decomp::at<uint32_t>(c, 0xC);
    ctx.esp += 4 + 8;
}

// DebugDraw_QueueLine (eax the queue; the line; ret 4): eax the record
DECOMP_FUNC(00028160) {
    ctx.eax = decomp::DebugDraw_QueueLine(ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// DebugDraw_QueueTriangle (eax the queue; the triangle; ret 4): eax the record
DECOMP_FUNC(000282B0) {
    ctx.eax = decomp::DebugDraw_QueueTriangle(ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// DebugDraw_AddTriangleIfEnabled (a, c; edx b; cdecl): with debug drawing on (0x95f688) the triangle made and put on
// the triangle queue (0x97a8b0); eax the record
DECOMP_FUNC(0024F790) {
    if (decomp::title_global<uint8_t>(0x0095F688)) {
        const uint32_t a = decomp::Arg(ctx, 0), c = decomp::Arg(ctx, 1);  // read before the array moves esp
        decomp::GuestArray<uint32_t, 12> tri({});
        decomp::DebugDraw_MakeTriangle(tri.addr(), a, ctx.edx, c);
        ctx.eax = decomp::DebugDraw_QueueTriangle(0x0097A8B0, tri.addr());
    } else {
        ctx.eax &= 0xFFFFFF00u;  // al the flag read, 0
    }
    decomp::ReturnCdecl(ctx);
}

// DebugDraw_AddLineIfEnabled (ecx a, eax b, xmm0 the float between; cdecl): with debug drawing on the line put on
// the line queue (0x984ce0); eax the record, xmm0 b's last word
DECOMP_FUNC(0024F7D0) {
    if (decomp::title_global<uint8_t>(0x0095F688)) {
        decomp::GuestArray<uint32_t, 9> line({});
        const uint32_t a = ctx.ecx, b = ctx.eax;
        for (uint32_t i = 0; i < 4; i++) decomp::at<uint32_t>(line.addr(), i * 4) = decomp::at<uint32_t>(a, i * 4);
        decomp::at<uint32_t>(line.addr(), 0x10) = ctx.xmm[0].u[0];
        for (uint32_t i = 0; i < 4; i++) decomp::at<uint32_t>(line.addr(), 0x14 + i * 4) = decomp::at<uint32_t>(b, i * 4);
        ctx.xmm[0].u[0] = decomp::at<uint32_t>(b, 0xC), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
        ctx.eax = decomp::DebugDraw_QueueLine(0x00984CE0, line.addr());
    }
    decomp::ReturnCdecl(ctx);
}

// DebugDraw_AddLine (ebx b; a, colour, width, life, keep, fade; cdecl)
DECOMP_FUNC(002B2F20) {
    using decomp::Arg;
    ctx.eax = decomp::DebugDraw_AddLine(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4),
                                        Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

// DebugDraw_AddString (edi the colour; position, scale, text, keep; cdecl)
DECOMP_FUNC(002B30D0) {
    using decomp::Arg;
    ctx.eax = decomp::DebugDraw_AddString(ctx.edi, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// DebugDraw_Flush (flip; cdecl)
DECOMP_FUNC(002AB560) {
    ctx.eax = decomp::DebugDraw_Flush(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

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

// the size in eax, the writer in esi, the centre in edi
DECOMP_FUNC(0006C2B0) {
    decomp::nglDebugMesh_AddBox(ctx, ctx.eax, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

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

// nglBuildBoneMatrixPalette (out, node, section; cdecl; no caller in the game): eax as the game leaves it
DECOMP_FUNC(00068F70) {
    ctx.eax = decomp::nglBuildBoneMatrixPalette(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// SCR_EmptyUnused_2AB4F0 (002AB4F0)
void SCR_EmptyUnused_2AB4F0(X86Context& c) {
    return Ret(c);
}

DECOMP_FUNC(002AB4F0) { decomp::SCR_EmptyUnused_2AB4F0(ctx); }

// Netchan_ProcessThunk (002B2E40): a jump to Netchan_Process
void Netchan_ProcessThunk(X86Context& c) {
    return Jump(c, 0x002B13B0);
}

DECOMP_FUNC(002B2E40) { decomp::Netchan_ProcessThunk(ctx); }
