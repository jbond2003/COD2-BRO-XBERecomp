// renderer / ngl_debug: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"

// ---- from ngl_debug.cpp ----
// The renderer's debug drawing: a debug triangle's corners filled in, the debug line and triangle queues (growing
// arrays of 0x30-byte records: +0 the records, +4 the room, +8 the count) and their adds when debug drawing is on,
// decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// a debug triangle (three corners of four words) from its corners: a at +0, b at +0x10, c at +0x20, copied word by
// word in that order
void DebugDraw_MakeTriangle(uint32_t out, uint32_t a, uint32_t b, uint32_t c) {
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(a, i);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, 0x10 + i) = at<uint32_t>(b, i);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, 0x20 + i) = at<uint32_t>(c, i);
}
namespace {
constexpr uint32_t kAlloc = 0x00093950;  // the ngl heap's allocation (size, align, flags)
constexpr uint32_t kFree = 0x000939B0;   // and its free

// a full queue given room for more records (count + 4 past three, else count + 1): the first `words` words of each
// record copied over, the old records freed. Lines also clear +0x10 of the first count + 1 new records
void DebugQueue_Grow(uint32_t queue, uint32_t words, bool clear) {
    const uint32_t count = at<uint32_t>(queue, 8);
    const uint32_t room = Wrap(count) > 3 ? count + 4 : count + 1;
    const uint32_t records = Call(kAlloc, {room * 0x30, 4, 0});
    if (clear) {
        const uint32_t end = records + (count * 3 + 3) * 0x10;
        for (uint32_t p = records; p != end; p += 0x30)
            if (p) at<float>(p, 0x10) = 0.0f;
    }
    for (int32_t i = 0; i < Wrap(at<uint32_t>(queue, 8)); i++) {
        const uint32_t src = at<uint32_t>(queue, 0) + uint32_t(i) * 0x30, dst = records + uint32_t(i) * 0x30;
        for (uint32_t w = 0; w < words; w++) at<uint32_t>(dst, w * 4) = at<uint32_t>(src, w * 4);
    }
    const uint32_t old = at<uint32_t>(queue, 0);
    if (old) {
        Call(kFree, {old});
        at<uint32_t>(queue, 0) = 0;
    }
    at<uint32_t>(queue, 4) = room;
    at<uint32_t>(queue, 0) = records;
}

// a record put last on a queue (grown when full), its first `words` words copied; the record's address
uint32_t DebugQueue_Add(uint32_t queue, uint32_t record, uint32_t words, bool clear) {
    if (Wrap(at<uint32_t>(queue, 8)) >= Wrap(at<uint32_t>(queue, 4))) DebugQueue_Grow(queue, words, clear);
    const uint32_t count = at<uint32_t>(queue, 8);
    const uint32_t dst = at<uint32_t>(queue, 0) + count * 0x30;
    at<uint32_t>(queue, 8) = count + 1;
    for (uint32_t w = 0; w < words; w++) at<uint32_t>(dst, w * 4) = at<uint32_t>(record, w * 4);
    return dst;
}
}  // namespace

// DebugDraw_QueueLine: a debug line (two points of four words and a float between: 9 words) put on the queue
uint32_t DebugDraw_QueueLine(uint32_t queue, uint32_t line) { return DebugQueue_Add(queue, line, 9, true); }

// DebugDraw_QueueTriangle: a debug triangle (three corners of four words) put on the queue
uint32_t DebugDraw_QueueTriangle(uint32_t queue, uint32_t tri) { return DebugQueue_Add(queue, tri, 12, false); }
namespace {
constexpr uint32_t kZAlloc = 0x00042C10;  // the zone's allocation
constexpr uint32_t kMemset = 0x002971A0;  // Com_Memset
uint32_t ZeroAlloc(uint32_t size) {
    const uint32_t p = Call(kZAlloc, {size});
    Call(kMemset, {p, 0, size});
    return p;
}
}  // namespace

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
    t_ctx->xmm[0] = X86Xmm{};
    if (fade && life) {
        const float f = float(int32_t(life));
        t_ctx->xmm[0].f[0] = f;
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
}  // namespace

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

// ---- from ngl_debugbox.cpp ----
// nglDebugMesh_AddBox: the 24 corners of a box (six faces of four) appended to a debug mesh, decompiled. The game
// builds its debug meshes (the solid unit box and the wire box's edges) once, in nglInitDebugMeshes.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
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
}  // namespace

// the size in eax, the writer in esi, the centre in edi
DECOMP_FUNC(0006C2B0) {
    decomp::nglDebugMesh_AddBox(ctx, ctx.eax, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// ---- from ngl_mesh.cpp ----
// The mesh builder's index strips, a mesh's level of detail by its view depth, a mesh matrix with its scale taken
// out and a mesh section's bone matrix palette, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
uint32_t nglNode_GetWorldInverse(uint32_t node, uint32_t out);                       // ngl_matrix.cpp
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
}  // namespace

// nglBuildBoneMatrixPalette (out, node, section; cdecl; no caller in the game): eax as the game leaves it
DECOMP_FUNC(00068F70) {
    ctx.eax = decomp::nglBuildBoneMatrixPalette(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// ---- from a3_r10.cpp ----
// Small common, client, server and winding helpers in 0x2A0000-0x2F3FFF (batch r10),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r10.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// DebugDraw_Shutdown (002B2E80): the debug draw queues' six arrays freed (Z_Free) and their state block (0x92BF60,
// 11 words) cleared
void DebugDraw_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x92BF78u);
    Push(c, c.esi);
    c.esi = 0u;
    if (c.eax != c.esi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002B2E92);
        c.esp = c.esp + 0x4u;
        W32(0x92BF78u, c.esi);
    }
    c.eax = R32(0x92BF7Cu);
    if (c.eax != c.esi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002B2EAA);
        c.esp = c.esp + 0x4u;
        W32(0x92BF7Cu, c.esi);
    }
    c.eax = R32(0x92BF80u);
    if (c.eax != c.esi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002B2EC2);
        c.esp = c.esp + 0x4u;
        W32(0x92BF80u, c.esi);
    }
    c.eax = R32(0x92BF84u);
    if (c.eax != c.esi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002B2EDA);
        c.esp = c.esp + 0x4u;
        W32(0x92BF84u, c.esi);
    }
    c.eax = R32(0x92BF68u);
    if (c.eax != c.esi) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002B2EF2);
        c.esp = c.esp + 0x4u;
        W32(0x92BF68u, c.esi);
    }
    c.eax = R32(0x92BF6Cu);
    ua = c.eax; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002B2F0B);
        c.esp = c.esp + 0x4u;
    }
    Push(c, c.edi);
    c.ecx = 0xBu;
    c.eax = 0u;
    c.edi = 0x92BF60u;
    x86_rep_stos(c, kernel::g_base, 4);
    c.edi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002B2E80) { decomp::DebugDraw_Shutdown(ctx); }

// ---- from a3_r11.cpp ----
// Empty functions (ret only) that nothing in the game refers to, in 0x220000-0x2F3FFF (batch r11),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r11.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
//
// Every function here is a bare ret: an empty function that nothing in the game's code or data refers to (no call,
// no jump, no table entry holds its address), left over from the libraries and source files linked in. Its role
// cannot be told, so each is named by its module (from the decompiled functions around it) and its address.
namespace decomp {
namespace {

using namespace decomp::regs;

// SCR_EmptyUnused_2AB4F0 (002AB4F0)
void SCR_EmptyUnused_2AB4F0(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AB4F0) { decomp::SCR_EmptyUnused_2AB4F0(ctx); }

// ---- from a3_r13.cpp ----
// AI path and sight, spawn, vehicle, math, file and console functions (batch r13),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r13.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// SP_props_skyportal (0024F9A0): the props_skyportal spawn function: the fov (default 90), fog color, fog near and
// fog far spawn keys read and formatted ("%.2f %.2f %.2f %.1f %i ...") into a config string (in: ECX)
void SP_props_skyportal(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0x24u;
    SetLow8(c.ecx, uint32_t(R8(0x98BC94u)));
    Push(c, c.ebx);
    c.eax = 0x1u;
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    Push(c, c.esi);
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ecx = R32(0x98BC94u);
        c.ecx = c.ecx | c.eax;
        c.edx = 0x83AF3Cu;
        W32(0x98BC94u, c.ecx);
        CallAt(c, 0x00292FE0, 0x0024F9D3);
        W32(0x98BC90u, c.eax);
    }
    c.edx = R32(0x98BC90u);
    c.eax = c.esp + 0x14u;
    Push(c, c.eax);
    Push(c, 0x42B40000u);
    CallAt(c, 0x00249DA0, 0x0024F9ED);
    c.xmm[0] = X86Xmm{};
    c.ebx = R32(0x98BC94u);
    c.esp = c.esp + 0x8u;
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83AF30u;
        W32(0x98BC94u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0024FA23);
        W32(0x98BC8Cu, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {
        c.ebx = c.ebx | 0x4u;
        c.edx = 0x83AF28u;
        W32(0x98BC94u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0024FA40);
        W32(0x98BC88u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x8u) == 0) {
        c.ebx = c.ebx | 0x8u;
        c.edx = 0x83AF20u;
        W32(0x98BC94u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0024FA5D);
        W32(0x98BC84u, c.eax);
    }
    c.eax = R32(0x98BC8Cu);
    c.ecx = c.esp + 0x24u;
    c.edi = c.esp + 0x18u;
    CallAt(c, 0x00249CD0, 0x0024FA74);
    c.edx = R32(0x98BC88u);
    Push(c, 0x0u);
    c.edi = c.esp + 0x14u;
    c.esi = c.eax;
    CallAt(c, 0x00249D40, 0x0024FA87);
    c.edx = R32(0x98BC84u);
    Push(c, 0x12Cu);
    c.edi = c.esp + 0x14u;
    c.esi = c.esi + c.eax;
    CallAt(c, 0x00249D40, 0x0024FA9D);
    x87_push(c, double(F(c.esp + 0x34u)));
    c.ecx = R32(c.esp + 0x14u);
    c.edx = R32(c.esp + 0x18u);
    c.esp = c.esp + 0x8u;
    Push(c, c.ecx);
    Push(c, c.edx);
    c.esp = c.esp - 0x18u;
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    c.esi = c.esi + c.eax;
    x87_push(c, double(F(c.esp + 0x48u)));
    c.eax = R32(c.ebp + 0x8u);
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    x87_push(c, double(F(c.esp + 0x44u)));
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    Push(c, c.esi);
    x87_push(c, double(F(c.esp + 0x38u)));
    c.esp = c.esp - 0x20u;
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    x87_push(c, double(F(c.eax + 0x148u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    x87_push(c, double(F(c.eax + 0x144u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    x87_push(c, double(F(c.eax + 0x140u)));
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    Push(c, 0x83AEF4u);
    CallAt(c, 0x002A93D0, 0x0024FAFC);
    Push(c, c.eax);
    Push(c, 0xAu);
    CallAt(c, 0x002BFD80, 0x0024FB04);
    c.esp = c.esp + 0x50u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0024F9A0) { decomp::SP_props_skyportal(ctx); }

// ---- from eng_small6.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Netchan_ProcessThunk (002B2E40): a jump to Netchan_Process
void Netchan_ProcessThunk(X86Context& c) {
    return Jump(c, 0x002B13B0);
}

// Netchan_SendByte3 (002B2E50): the byte 3 appended to the message (eax) and the message sent (Netchan_Transmit) on
// the argument's channel (in: EAX)
void Netchan_SendByte3(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(c.eax + 0xCu);
    W8(c.ecx + c.edx * 1, uint8_t(0x3u));
    c.ecx = R32(c.eax + 0xCu);
    c.ecx = c.ecx + 1u;
    W32(c.eax + 0xCu, c.ecx);
    c.eax = R32(c.eax + 0x4u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    CallAt(c, 0x002B1480, 0x002B2E6F);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002B2E40) { decomp::Netchan_ProcessThunk(ctx); }
DECOMP_FUNC(002B2E50) { decomp::Netchan_SendByte3(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: the at-exit frees of the debug draw buffers.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r1.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// AtExit_FreeAligned_984ce0 (00379BD0): at exit: the debug line buffer 0x984CE0 freed (Mem_AlignedFree) and cleared
void AtExit_FreeAligned_984ce0(X86Context& c) {
    c.eax = R32(0x984CE0u);  // 00379BD0 mov eax, [0x00984CE0]
    if (c.eax != 0) {  // 00379BD7 jz 0x00379BEC
        Push(c, c.eax);  // 00379BD9 push eax
        CallAt(c, 0x000939B0, 0x00379BDF);  // 00379BDA call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00379BDF add esp, 0x04
        W32(0x984CE0u, 0x0u);  // 00379BE2 mov dword ptr [0x00984CE0], 0x00
    }
    return Ret(c);  // 00379BEC ret
}

// AtExit_FreeAligned_97a8b0 (00379BF0): at exit: the debug triangle buffer 0x97A8B0 freed (Mem_AlignedFree) and cleared
void AtExit_FreeAligned_97a8b0(X86Context& c) {
    c.eax = R32(0x97A8B0u);  // 00379BF0 mov eax, [0x0097A8B0]
    if (c.eax != 0) {  // 00379BF7 jz 0x00379C0C
        Push(c, c.eax);  // 00379BF9 push eax
        CallAt(c, 0x000939B0, 0x00379BFF);  // 00379BFA call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00379BFF add esp, 0x04
        W32(0x97A8B0u, 0x0u);  // 00379C02 mov dword ptr [0x0097A8B0], 0x00
    }
    return Ret(c);  // 00379C0C ret
}
}  // namespace decomp

DECOMP_FUNC(00379BD0) { decomp::AtExit_FreeAligned_984ce0(ctx); }
DECOMP_FUNC(00379BF0) { decomp::AtExit_FreeAligned_97a8b0(ctx); }

// ---- a1 round 9 ----
// Agent 1, round 9: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// nglDebugDrawSphereMesh (0006CB80): a debug sphere queued: a node mask made on the scene arena and the sphere mesh added with the given matrix and colour
void nglDebugDrawSphereMesh(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0006CB80 push ebp
    c.ebp = c.esp;  // 0006CB81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0006CB83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 0006CB86 sub esp, 0x3C
    c.eax = R32(0x9025A8u);  // 0006CB89 mov eax, [0x009025A8]
    c.ecx = R32(0x902904u);  // 0006CB8E mov ecx, [0x00902904]
    c.eax = c.eax + 0x7u;  // 0006CB94 add eax, 0x07
    c.eax = c.eax & 0xFFFFFFF8u;  // 0006CB97 and eax, 0xFFFFFFF8
    c.edx = c.eax + c.ecx * 4 + 0x8u;  // 0006CB9A lea edx, [eax+ecx*4+0x08]
    W32(c.esp + 0x8u, c.eax);  // 0006CB9E mov [esp+0x08], eax
    W32(0x9025A8u, c.edx);  // 0006CBA2 mov [0x009025A8], edx
    W32(c.eax, 0x0u);  // 0006CBA8 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 0006CBAE mov dword ptr [eax+0x04], 0x00
    c.eax = R32(0x9025A8u);  // 0006CBB5 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0006CBBA add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0006CBBD and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x10u;  // 0006CBC0 lea ecx, [eax+0x10]
    Push(c, c.edi);  // 0006CBC3 push edi
    W32(0x9025A8u, c.ecx);  // 0006CBC4 mov [0x009025A8], ecx
    if (ua != 0) {  // 0006CBCA jz 0x0006CBDB
        c.edx = R32(c.ebp + 0x10u);  // 0006CBCC mov edx, [ebp+0x10]
        Push(c, c.edx);  // 0006CBCF push edx
        Push(c, c.eax);  // 0006CBD0 push eax
        CallAt(c, 0x0006E780, 0x0006CBD6);  // 0006CBD1 call 0x0006E780
        c.esp = c.esp + 0x8u;  // 0006CBD6 add esp, 0x08
        goto loc_0006CBDD;  // 0006CBD9 jmp 0x0006CBDD
    }
    c.eax = 0u;  // 0006CBDB xor eax, eax
loc_0006CBDD:
    c.ecx = R32(0x902908u);  // 0006CBDD mov ecx, [0x00902908]
    c.edx = c.ecx;  // 0006CBE3 mov edx, ecx
    c.edi = 0x1u;  // 0006CBE5 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0006CBEA shl edi, cl
    c.ecx = R32(c.esp + 0xCu);  // 0006CBEC mov ecx, [esp+0x0C]
    W32(c.ecx, R32(c.ecx) | c.edi);  // 0006CBF0 or [ecx], edi
    c.ecx = R32(c.esp + 0xCu);  // 0006CBF2 mov ecx, [esp+0x0C]
    c.edi = R32(c.ecx + 0x4u);  // 0006CBF6 mov edi, [ecx+0x04]
    W32(c.ecx + 0x4u, c.edi);  // 0006CBF9 mov [ecx+0x04], edi
    c.ecx = R32(c.esp + 0xCu);  // 0006CBFC mov ecx, [esp+0x0C]
    W32(c.ecx + c.edx * 4 + 0x8u, c.eax);  // 0006CC00 mov [ecx+edx*4+0x08], eax
    c.edx = R32(c.ebp + 0xCu);  // 0006CC04 mov edx, [ebp+0x0C]
    c.eax = R32(c.edx);  // 0006CC07 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0006CC09 mov ecx, [edx+0x04]
    W32(c.esp + 0x20u, c.eax);  // 0006CC0C mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 0006CC10 mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0006CC13 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0006CC17 mov ecx, [edx+0x0C]
    c.edx = c.esp + 0xCu;  // 0006CC1A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0006CC1E push edx
    c.edx = R32(0x902C98u);  // 0006CC1F mov edx, [0x00902C98]
    W32(c.esp + 0x2Cu, c.eax);  // 0006CC25 mov [esp+0x2C], eax
    c.eax = c.esp + 0x14u;  // 0006CC29 lea eax, [esp+0x14]
    W32(c.esp + 0x30u, c.ecx);  // 0006CC2D mov [esp+0x30], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 0006CC31 mov ecx, [ebp+0x08]
    Push(c, c.eax);  // 0006CC34 push eax
    Push(c, c.ecx);  // 0006CC35 push ecx
    Push(c, c.edx);  // 0006CC36 push edx
    W32(c.esp + 0x20u, 0x2u);  // 0006CC37 mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x00068850, 0x0006CC44);  // 0006CC3F call 0x00068850
    c.esp = c.esp + 0x10u;  // 0006CC44 add esp, 0x10
    c.edi = Pop(c);  // 0006CC47 pop edi
    c.esp = c.ebp;  // 0006CC48 mov esp, ebp
    c.ebp = Pop(c);  // 0006CC4A pop ebp
    return Ret(c);  // 0006CC4B ret
}

// nglDebugDrawPyramidMesh (0006CD30): a debug pyramid queued: a node mask made on the scene arena and the pyramid mesh added with the given matrix and colour
void nglDebugDrawPyramidMesh(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0006CD30 push ebp
    c.ebp = c.esp;  // 0006CD31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0006CD33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 0006CD36 sub esp, 0x3C
    c.eax = R32(0x9025A8u);  // 0006CD39 mov eax, [0x009025A8]
    c.ecx = R32(0x902904u);  // 0006CD3E mov ecx, [0x00902904]
    c.eax = c.eax + 0x7u;  // 0006CD44 add eax, 0x07
    c.eax = c.eax & 0xFFFFFFF8u;  // 0006CD47 and eax, 0xFFFFFFF8
    c.edx = c.eax + c.ecx * 4 + 0x8u;  // 0006CD4A lea edx, [eax+ecx*4+0x08]
    W32(c.esp + 0x8u, c.eax);  // 0006CD4E mov [esp+0x08], eax
    W32(0x9025A8u, c.edx);  // 0006CD52 mov [0x009025A8], edx
    W32(c.eax, 0x0u);  // 0006CD58 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 0006CD5E mov dword ptr [eax+0x04], 0x00
    c.eax = R32(0x9025A8u);  // 0006CD65 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0006CD6A add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0006CD6D and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x10u;  // 0006CD70 lea ecx, [eax+0x10]
    Push(c, c.edi);  // 0006CD73 push edi
    W32(0x9025A8u, c.ecx);  // 0006CD74 mov [0x009025A8], ecx
    if (ua != 0) {  // 0006CD7A jz 0x0006CD8B
        c.edx = R32(c.ebp + 0x10u);  // 0006CD7C mov edx, [ebp+0x10]
        Push(c, c.edx);  // 0006CD7F push edx
        Push(c, c.eax);  // 0006CD80 push eax
        CallAt(c, 0x0006E780, 0x0006CD86);  // 0006CD81 call 0x0006E780
        c.esp = c.esp + 0x8u;  // 0006CD86 add esp, 0x08
        goto loc_0006CD8D;  // 0006CD89 jmp 0x0006CD8D
    }
    c.eax = 0u;  // 0006CD8B xor eax, eax
loc_0006CD8D:
    c.ecx = R32(0x902908u);  // 0006CD8D mov ecx, [0x00902908]
    c.edx = c.ecx;  // 0006CD93 mov edx, ecx
    c.edi = 0x1u;  // 0006CD95 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0006CD9A shl edi, cl
    c.ecx = R32(c.esp + 0xCu);  // 0006CD9C mov ecx, [esp+0x0C]
    W32(c.ecx, R32(c.ecx) | c.edi);  // 0006CDA0 or [ecx], edi
    c.ecx = R32(c.esp + 0xCu);  // 0006CDA2 mov ecx, [esp+0x0C]
    c.edi = R32(c.ecx + 0x4u);  // 0006CDA6 mov edi, [ecx+0x04]
    W32(c.ecx + 0x4u, c.edi);  // 0006CDA9 mov [ecx+0x04], edi
    c.ecx = R32(c.esp + 0xCu);  // 0006CDAC mov ecx, [esp+0x0C]
    W32(c.ecx + c.edx * 4 + 0x8u, c.eax);  // 0006CDB0 mov [ecx+edx*4+0x08], eax
    c.edx = R32(c.ebp + 0xCu);  // 0006CDB4 mov edx, [ebp+0x0C]
    c.eax = R32(c.edx);  // 0006CDB7 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0006CDB9 mov ecx, [edx+0x04]
    W32(c.esp + 0x20u, c.eax);  // 0006CDBC mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 0006CDC0 mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0006CDC3 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0006CDC7 mov ecx, [edx+0x0C]
    c.edx = c.esp + 0xCu;  // 0006CDCA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0006CDCE push edx
    c.edx = R32(0x902C9Cu);  // 0006CDCF mov edx, [0x00902C9C]
    W32(c.esp + 0x2Cu, c.eax);  // 0006CDD5 mov [esp+0x2C], eax
    c.eax = c.esp + 0x14u;  // 0006CDD9 lea eax, [esp+0x14]
    W32(c.esp + 0x30u, c.ecx);  // 0006CDDD mov [esp+0x30], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 0006CDE1 mov ecx, [ebp+0x08]
    Push(c, c.eax);  // 0006CDE4 push eax
    Push(c, c.ecx);  // 0006CDE5 push ecx
    Push(c, c.edx);  // 0006CDE6 push edx
    W32(c.esp + 0x20u, 0x2u);  // 0006CDE7 mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x00068850, 0x0006CDF4);  // 0006CDEF call 0x00068850
    c.esp = c.esp + 0x10u;  // 0006CDF4 add esp, 0x10
    c.edi = Pop(c);  // 0006CDF7 pop edi
    c.esp = c.ebp;  // 0006CDF8 mov esp, ebp
    c.ebp = Pop(c);  // 0006CDFA pop ebp
    return Ret(c);  // 0006CDFB ret
}

// nglDebugDrawAxes (0006D240): a matrix's three axes drawn as debug lines from its origin, each scaled by the length and given its own colour
void nglDebugDrawAxes(X86Context& c) {
    Push(c, c.ebp);  // 0006D240 push ebp
    c.ebp = c.esp;  // 0006D241 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0006D243 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 0006D246 sub esp, 0x28
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 0006D249 movss xmm0, dword ptr [ebp+0x0C]
    Push(c, c.esi);  // 0006D24E push esi
    Push(c, c.edi);  // 0006D24F push edi
    c.edi = R32(c.ebp + 0x8u);  // 0006D250 mov edi, [ebp+0x08]
    c.eax = c.edi;  // 0006D253 mov eax, edi
    c.ecx = R32(c.eax);  // 0006D255 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0006D257 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0006D25A mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0006D25E mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0006D261 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0006D265 mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0006D268 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 0006D26C mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006D270 movaps xmm1, [esp+0x10]
    c.esi = c.edi + 0x30u;  // 0006D275 lea esi, [edi+0x30]
    c.eax = c.esi;  // 0006D278 mov eax, esi
    c.ecx = R32(c.eax);  // 0006D27A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0006D27C mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0006D27F mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0006D283 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0006D286 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0006D28A mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x10u);  // 0006D28D mov eax, [ebp+0x10]
    W32(c.esp + 0x18u, c.ecx);  // 0006D290 mov [esp+0x18], ecx
    Push(c, 0x1u);  // 0006D294 push 0x01
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0006D296 shufps xmm0, xmm0, 0x00
    Push(c, c.eax);  // 0006D29A push eax
    c.ecx = c.esp + 0x18u;  // 0006D29B lea ecx, [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006D29F movaps [esp+0x28], xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0006D2A4 mulps xmm1, xmm0
    W32(c.esp + 0x24u, c.edx);  // 0006D2A7 mov [esp+0x24], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006D2AB movaps xmm0, [esp+0x18]
    Push(c, c.ecx);  // 0006D2B0 push ecx
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0006D2B1 addps xmm0, xmm1
    Push(c, c.esi);  // 0006D2B4 push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006D2B5 movaps [esp+0x20], xmm0
    CallAt(c, 0x0006CE00, 0x0006D2BF);  // 0006D2BA call 0x0006CE00
    c.edx = c.edi + 0x10u;  // 0006D2BF lea edx, [edi+0x10]
    c.eax = R32(c.edx);  // 0006D2C2 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0006D2C4 mov ecx, [edx+0x04]
    W32(c.esp + 0x20u, c.eax);  // 0006D2C7 mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 0006D2CB mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0006D2CE mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0006D2D2 mov ecx, [edx+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 0006D2D5 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.ecx);  // 0006D2D9 mov [esp+0x2C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006D2DD movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006D2E2 mulps xmm0, [esp+0x30]
    c.edx = c.esi;  // 0006D2E7 mov edx, esi
    c.eax = R32(c.edx);  // 0006D2E9 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0006D2EB mov ecx, [edx+0x04]
    W32(c.esp + 0x20u, c.eax);  // 0006D2EE mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 0006D2F2 mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0006D2F5 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0006D2F9 mov ecx, [edx+0x0C]
    c.edx = R32(c.ebp + 0x14u);  // 0006D2FC mov edx, [ebp+0x14]
    W32(c.esp + 0x28u, c.eax);  // 0006D2FF mov [esp+0x28], eax
    Push(c, 0x1u);  // 0006D303 push 0x01
    Push(c, c.edx);  // 0006D305 push edx
    c.eax = c.esp + 0x28u;  // 0006D306 lea eax, [esp+0x28]
    W32(c.esp + 0x34u, c.ecx);  // 0006D30A mov [esp+0x34], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006D30E movaps xmm1, [esp+0x28]
    Push(c, c.eax);  // 0006D313 push eax
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0006D314 addps xmm1, xmm0
    Push(c, c.esi);  // 0006D317 push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006D318 movaps [esp+0x30], xmm1
    CallAt(c, 0x0006CE00, 0x0006D322);  // 0006D31D call 0x0006CE00
    c.edi = c.edi + 0x20u;  // 0006D322 add edi, 0x20
    c.ecx = R32(c.edi);  // 0006D325 mov ecx, [edi]
    c.edx = R32(c.edi + 0x4u);  // 0006D327 mov edx, [edi+0x04]
    c.eax = R32(c.edi + 0x8u);  // 0006D32A mov eax, [edi+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 0006D32D mov [esp+0x30], ecx
    c.ecx = R32(c.edi + 0xCu);  // 0006D331 mov ecx, [edi+0x0C]
    W32(c.esp + 0x34u, c.edx);  // 0006D334 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 0006D338 mov [esp+0x38], eax
    c.edx = c.esi;  // 0006D33C mov edx, esi
    c.eax = R32(c.edx);  // 0006D33E mov eax, [edx]
    W32(c.esp + 0x3Cu, c.ecx);  // 0006D340 mov [esp+0x3C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006D344 movaps xmm0, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006D349 mulps xmm0, [esp+0x40]
    W32(c.esp + 0x30u, c.eax);  // 0006D34E mov [esp+0x30], eax
    c.ecx = R32(c.edx + 0x4u);  // 0006D352 mov ecx, [edx+0x04]
    c.eax = R32(c.edx + 0x8u);  // 0006D355 mov eax, [edx+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 0006D358 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0006D35C mov ecx, [edx+0x0C]
    c.edx = R32(c.ebp + 0x18u);  // 0006D35F mov edx, [ebp+0x18]
    Push(c, 0x1u);  // 0006D362 push 0x01
    W32(c.esp + 0x3Cu, c.eax);  // 0006D364 mov [esp+0x3C], eax
    Push(c, c.edx);  // 0006D368 push edx
    c.eax = c.esp + 0x48u;  // 0006D369 lea eax, [esp+0x48]
    W32(c.esp + 0x44u, c.ecx);  // 0006D36D mov [esp+0x44], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006D371 movaps xmm1, [esp+0x38]
    Push(c, c.eax);  // 0006D376 push eax
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0006D377 addps xmm1, xmm0
    Push(c, c.esi);  // 0006D37A push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006D37B movaps [esp+0x50], xmm1
    CallAt(c, 0x0006CE00, 0x0006D385);  // 0006D380 call 0x0006CE00
    c.esp = c.esp + 0x30u;  // 0006D385 add esp, 0x30
    c.edi = Pop(c);  // 0006D388 pop edi
    c.esi = Pop(c);  // 0006D389 pop esi
    c.esp = c.ebp;  // 0006D38A mov esp, ebp
    c.ebp = Pop(c);  // 0006D38C pop ebp
    return Ret(c);  // 0006D38D ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(0006CB80) { decomp::nglDebugDrawSphereMesh(ctx); }
DECOMP_FUNC(0006CD30) { decomp::nglDebugDrawPyramidMesh(ctx); }
DECOMP_FUNC(0006D240) { decomp::nglDebugDrawAxes(ctx); }

// ---- a3 round 11 ----
// Agent 3, round 11: ngl renderer functions: frames, scenes, fonts, text, meshes, skip lists, textures and debug draws.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n11.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline uint32_t LahfOf_a3r11(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity_a3r11(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}
}  // namespace

// nglDebugDrawLine (0006CE00): draws a debug line as a box with an arrow head
void nglDebugDrawLine(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0006CE00 push ebp
    c.ebp = c.esp;  // 0006CE01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0006CE03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x84u;  // 0006CE06 sub esp, 0x84
    c.ecx = R32(c.ebp + 0x8u);  // 0006CE0C mov ecx, [ebp+0x08]
    c.eax = R32(c.ebp + 0xCu);  // 0006CE0F mov eax, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006CE12 movaps xmm0, [ecx]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006CE15 movaps xmm1, [eax]
    { uint32_t ea = (uint32_t)(0x7BE580u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0006CE18 movaps xmm4, [0x007BE580]
    { uint32_t ea = (uint32_t)(0x7BE590u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0006CE1F movaps xmm5, [0x007BE590]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0006CE26 subps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0006CE29 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006CE2C mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 0006CE2F movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0006CE32 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0006CE35 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0006CE39 shufps xmm3, xmm0, 0x55
    Push(c, c.ebx);  // 0006CE3D push ebx
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0006CE3E addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0006CE42 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(0x7BE5A0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006CE46 movaps xmm2, [0x007BE5A0]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    Push(c, c.esi);  // 0006CE50 push esi
    Push(c, c.edi);  // 0006CE51 push edi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006CE52 movaps [esp+0x20], xmm0
    if (!((fa < fb || fa > fb))) {  // 0006CE57 jnz 0x0006CE7B
        c.edx = R32(c.esp + 0x20u);  // 0006CE59 mov edx, [esp+0x20]
        c.eax = R32(c.esp + 0x24u);  // 0006CE5D mov eax, [esp+0x24]
        W32(c.esp + 0x10u, c.edx);  // 0006CE61 mov [esp+0x10], edx
        c.edx = R32(c.esp + 0x28u);  // 0006CE65 mov edx, [esp+0x28]
        W32(c.esp + 0x14u, c.eax);  // 0006CE69 mov [esp+0x14], eax
        c.eax = R32(c.esp + 0x2Cu);  // 0006CE6D mov eax, [esp+0x2C]
        W32(c.esp + 0x18u, c.edx);  // 0006CE71 mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.eax);  // 0006CE75 mov [esp+0x1C], eax
        goto loc_0006CEAE;  // 0006CE79 jmp 0x0006CEAE
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006CE7B movaps [esp+0x40], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 0006CE80 rsqrtss xmm2, xmm0
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0006CE84 movss [esp+0x40], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006CE8A movaps xmm2, [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0006CE8F mulss xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 0006CE93 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 0006CE96 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[4];  // 0006CE9A movaps xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0006CE9D subss xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0006CEA1 mulss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 0006CEA5 mulss xmm2, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006CEA9 movaps [esp+0x10], xmm2
loc_0006CEAE:
    LoadSS(c, 0, R32(0x83EB4Cu));  // 0006CEAE movss xmm0, dword ptr [0x0083EB4C]
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) goto loc_0006D1F4;  // 0006CEBB jnbe 0x0006D1F4
    c.xmm[0] = c.xmm[1];  // 0006CEC1 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006CEC4 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 0006CEC7 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0006CECA movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0006CECD shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0006CED1 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0006CED5 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(0x7BE540u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0006CED9 movaps xmm3, [0x007BE540]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0006CEE0 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006CEE4 movaps [esp+0x40], xmm0
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 0006CEE9 movss xmm2, dword ptr [esp+0x40]
    SetHigh8(c.eax, LahfOf_a3r11(c.xmm[2].f[0], F(0x83EAFCu)));  // 0006CEF6 lahf
    if (EvenParity_a3r11(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0006CEFA jnp 0x0006CF3B
        c.xmm[2] = c.xmm[3];  // 0006CEFC movaps xmm2, xmm3
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 0006CEFF andnps xmm2, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006CF02 movaps [esp+0x40], xmm2
        { float a = c.xmm[0].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 0006CF07 rsqrtss xmm0, xmm2
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0006CF0B movss [esp+0x40], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006CF11 movaps xmm0, [esp+0x40]
        c.xmm[6] = c.xmm[0];  // 0006CF16 movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[0].f[0];  // 0006CF19 mulss xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 0006CF1D mulss xmm6, xmm2
        c.xmm[2] = c.xmm[4];  // 0006CF21 movaps xmm2, xmm4
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 0006CF24 subss xmm2, xmm6
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0006CF28 mulss xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 0006CF2C mulss xmm2, xmm5
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006CF30 movaps [esp+0x40], xmm2
        c.eax = c.esp + 0x40u;  // 0006CF35 lea eax, [esp+0x40]
        goto loc_0006CF40;  // 0006CF39 jmp 0x0006CF40
    }
    c.eax = 0x7BE5C0u;  // 0006CF3B mov eax, 0x7BE5C0
loc_0006CF40:
    c.edx = R32(c.eax);  // 0006CF40 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0006CF42 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x4u);  // 0006CF46 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0006CF49 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 0006CF4D mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0006CF50 mov eax, [eax+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 0006CF53 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0006CF57 mov [esp+0x2C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006CF5B movaps xmm0, [esp+0x20]
    c.xmm[2] = c.xmm[0];  // 0006CF60 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0006CF63 shufps xmm2, xmm0, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0006CF67 mulps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 0006CF6A movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006CF6D movaps [esp+0x20], xmm0
    c.esi = R32(c.esp + 0x24u);  // 0006CF72 mov esi, [esp+0x24]
    c.edx = R32(c.esp + 0x20u);  // 0006CF76 mov edx, [esp+0x20]
    c.edi = R32(c.esp + 0x28u);  // 0006CF7A mov edi, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0006CF7E mov eax, [esp+0x2C]
    W32(c.esp + 0x34u, c.esi);  // 0006CF82 mov [esp+0x34], esi
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0006CF86 movss xmm1, dword ptr [esp+0x34]
    fa = c.xmm[1].f[0]; fb = F(0x83EC18u);
    W32(c.esp + 0x30u, c.edx);  // 0006CF93 mov [esp+0x30], edx
    W32(c.esp + 0x38u, c.edi);  // 0006CF97 mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.eax);  // 0006CF9B mov [esp+0x3C], eax
    c.xmm[1] = c.xmm[0];  // 0006CF9F movaps xmm1, xmm0
    if (fa > fb) {  // 0006CFA2 jbe 0x0006CFB1
        { uint32_t ea = (uint32_t)(0x7BE730u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006CFA4 movaps xmm2, [0x007BE730]
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[3]; }  // 0006CFAB shufps xmm1, xmm0, 0xD8
        goto loc_0006CFBC;  // 0006CFAF jmp 0x0006CFBC
    }
    { uint32_t ea = (uint32_t)(0x7BE740u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006CFB1 movaps xmm2, [0x007BE740]
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 0006CFB8 shufps xmm1, xmm0, 0xC6
loc_0006CFBC:
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0006CFBC mulps xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 0006CFBF movaps xmm2, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0006CFC2 mulps xmm2, xmm1
    c.xmm[6] = c.xmm[2];  // 0006CFC5 movaps xmm6, xmm2
    c.xmm[7] = c.xmm[2];  // 0006CFC8 movaps xmm7, xmm2
    { X86Xmm a = c.xmm[6], b = c.xmm[2]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 0006CFCB shufps xmm6, xmm2, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[2]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 0006CFCF shufps xmm7, xmm2, 0x55
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[7].f[0];  // 0006CFD3 addss xmm2, xmm7
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 0006CFD7 addss xmm2, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006CFDB movaps [esp+0x40], xmm2
    LoadSS(c, 6, R32(c.esp + 0x40u));  // 0006CFE0 movss xmm6, dword ptr [esp+0x40]
    SetHigh8(c.eax, LahfOf_a3r11(c.xmm[6].f[0], F(0x83EAFCu)));  // 0006CFED lahf
    if (EvenParity_a3r11(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0006CFF1 jnp 0x0006D02F
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 0006CFF3 andnps xmm3, xmm2
        c.xmm[2] = c.xmm[3];  // 0006CFF6 movaps xmm2, xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006CFF9 movaps [esp+0x40], xmm2
        { float a = c.xmm[3].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 0006CFFE rsqrtss xmm3, xmm2
        W32(c.esp + 0x40u, c.xmm[3].u[0]);  // 0006D002 movss [esp+0x40], xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0006D008 movaps xmm3, [esp+0x40]
        c.xmm[6] = c.xmm[3];  // 0006D00D movaps xmm6, xmm3
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 0006D010 mulss xmm6, xmm3
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 0006D014 mulss xmm6, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[6].f[0];  // 0006D018 subss xmm4, xmm6
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0006D01C mulss xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[5].f[0];  // 0006D020 mulss xmm4, xmm5
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 0006D024 movaps [esp+0x40], xmm4
        c.eax = c.esp + 0x40u;  // 0006D029 lea eax, [esp+0x40]
        goto loc_0006D034;  // 0006D02D jmp 0x0006D034
    }
    c.eax = 0x7BE5C0u;  // 0006D02F mov eax, 0x7BE5C0
loc_0006D034:
    c.ebx = R32(c.eax);  // 0006D034 mov ebx, [eax]
    W32(c.esp + 0x30u, c.ebx);  // 0006D036 mov [esp+0x30], ebx
    c.ebx = R32(c.eax + 0x4u);  // 0006D03A mov ebx, [eax+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 0006D03D mov [esp+0x34], ebx
    c.ebx = R32(c.eax + 0x8u);  // 0006D041 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0006D044 mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 0006D047 mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.ebx);  // 0006D04B mov [esp+0x38], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006D04F movaps xmm2, [esp+0x30]
    c.xmm[3] = c.xmm[2];  // 0006D054 movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0006D057 shufps xmm3, xmm2, 0x00
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0006D05B mulps xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006D05E movaps [esp+0x30], xmm1
    c.eax = R32(c.esp + 0x30u);  // 0006D063 mov eax, [esp+0x30]
    W32(c.esp + 0x50u, c.eax);  // 0006D067 mov [esp+0x50], eax
    c.eax = R32(c.esp + 0x34u);  // 0006D06B mov eax, [esp+0x34]
    W32(c.esp + 0x54u, c.eax);  // 0006D06F mov [esp+0x54], eax
    c.eax = R32(c.esp + 0x38u);  // 0006D073 mov eax, [esp+0x38]
    W32(c.esp + 0x58u, c.eax);  // 0006D077 mov [esp+0x58], eax
    c.eax = R32(c.esp + 0x3Cu);  // 0006D07B mov eax, [esp+0x3C]
    c.xmm[2] = c.xmm[0];  // 0006D07F movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 0006D082 shufps xmm2, xmm0, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0006D086 mulps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 0006D089 movaps xmm3, xmm1
    W32(c.esp + 0x5Cu, c.eax);  // 0006D08C mov [esp+0x5C], eax
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 0006D090 shufps xmm3, xmm1, 0xC9
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006D094 mulps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0006D097 subps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 0006D09A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 0006D09D shufps xmm1, xmm0, 0xC9
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006D0A1 movaps [esp+0x40], xmm1
    c.eax = R32(c.esp + 0x40u);  // 0006D0A6 mov eax, [esp+0x40]
    W32(c.esp + 0x60u, c.eax);  // 0006D0AA mov [esp+0x60], eax
    c.eax = R32(c.esp + 0x44u);  // 0006D0AE mov eax, [esp+0x44]
    W32(c.esp + 0x64u, c.eax);  // 0006D0B2 mov [esp+0x64], eax
    c.eax = R32(c.esp + 0x48u);  // 0006D0B6 mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x83EB24u));  // 0006D0BA movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x68u, c.eax);  // 0006D0C2 mov [esp+0x68], eax
    c.eax = R32(c.esp + 0x4Cu);  // 0006D0C6 mov eax, [esp+0x4C]
    W32(c.esp + 0x6Cu, c.eax);  // 0006D0CA mov [esp+0x6C], eax
    W32(c.esp + 0x70u, c.edx);  // 0006D0CE mov [esp+0x70], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0006D0D2 mov edx, [esp+0x2C]
    W32(c.esp + 0x74u, c.esi);  // 0006D0D6 mov [esp+0x74], esi
    c.esi = R32(c.ebp + 0xCu);  // 0006D0DA mov esi, [ebp+0x0C]
    W32(c.esp + 0x7Cu, c.edx);  // 0006D0DD mov [esp+0x7C], edx
    c.eax = c.esi;  // 0006D0E1 mov eax, esi
    c.edx = R32(c.eax);  // 0006D0E3 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 0006D0E5 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 0006D0E9 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0006D0EC mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 0006D0F0 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0006D0F3 mov eax, [eax+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 0006D0F6 mov [esp+0x48], edx
    c.edx = R32(c.ecx);  // 0006D0FA mov edx, [ecx]
    W32(c.esp + 0x4Cu, c.eax);  // 0006D0FC mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0x4u);  // 0006D100 mov eax, [ecx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006D103 movaps xmm1, [esp+0x40]
    W32(c.esp + 0x30u, c.edx);  // 0006D108 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006D10C mov edx, [ecx+0x08]
    W32(c.esp + 0x34u, c.eax);  // 0006D10F mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0xCu);  // 0006D113 mov eax, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 0006D116 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 0006D11A mov [esp+0x3C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006D11E movaps xmm2, [esp+0x30]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0006D123 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0006D127 addps xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0006D12A movss xmm1, dword ptr [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0006D130 mulps xmm2, xmm0
    LoadSS(c, 0, R32(0x8A2F04u));  // 0006D133 movss xmm0, dword ptr [0x008A2F04]
    W32(c.esp + 0x78u, c.edi);  // 0006D13B mov [esp+0x78], edi
    c.edi = R32(c.ebp + 0x10u);  // 0006D13F mov edi, [ebp+0x10]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0006D142 movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0006D148 movss [esp+0x48], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0006D14E movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0006D154 movss [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006D15A movaps xmm0, [esp+0x40]
    Push(c, 0x1u);  // 0006D15F push 0x01
    { uint32_t ea = (uint32_t)(c.esp + 0x84u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006D161 movaps [esp+0x84], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006D169 movaps [esp+0x34], xmm0
    Push(c, c.edi);  // 0006D16E push edi
    c.ecx = c.esp + 0x38u;  // 0006D16F lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0006D173 push ecx
    c.edx = c.esp + 0x5Cu;  // 0006D174 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0006D178 push edx
    CallAt(c, 0x0006CC50, 0x0006D17E);  // 0006D179 call 0x0006CC50
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x14u)));  // 0006D17E mov al, byte ptr [ebp+0x14]
    c.esp = c.esp + 0x10u;  // 0006D181 add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_0006D1F4;  // 0006D186 jz 0x0006D1F4
    c.ecx = R32(c.esi + 0x4u);  // 0006D188 mov ecx, [esi+0x04]
    c.edx = R32(c.esi + 0x8u);  // 0006D18B mov edx, [esi+0x08]
    c.eax = R32(c.esi);  // 0006D18E mov eax, [esi]
    LoadSS(c, 0, R32(0x8A2F04u));  // 0006D190 movss xmm0, dword ptr [0x008A2F04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA8u);  // 0006D198 mulss xmm0, [0x0083EBA8]
    W32(c.esp + 0x84u, c.ecx);  // 0006D1A0 mov [esp+0x84], ecx
    Push(c, c.edi);  // 0006D1A7 push edi
    c.ecx = c.esp + 0x34u;  // 0006D1A8 lea ecx, [esp+0x34]
    W32(c.esp + 0x8Cu, c.edx);  // 0006D1AC mov [esp+0x8C], edx
    W32(c.esp + 0x84u, c.eax);  // 0006D1B3 mov [esp+0x84], eax
    c.eax = R32(c.esi + 0xCu);  // 0006D1BA mov eax, [esi+0x0C]
    Push(c, c.ecx);  // 0006D1BD push ecx
    c.edx = c.esp + 0x58u;  // 0006D1BE lea edx, [esp+0x58]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0006D1C2 movss [esp+0x54], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0006D1C8 movss [esp+0x50], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0006D1CE movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0006D1D4 movss [esp+0x48], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006D1DA movaps xmm0, [esp+0x48]
    Push(c, c.edx);  // 0006D1DF push edx
    W32(c.esp + 0x98u, c.eax);  // 0006D1E0 mov [esp+0x98], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006D1E7 movaps [esp+0x3C], xmm0
    CallAt(c, 0x0006CD30, 0x0006D1F1);  // 0006D1EC call 0x0006CD30
    c.esp = c.esp + 0xCu;  // 0006D1F1 add esp, 0x0C
loc_0006D1F4:
    c.edi = Pop(c);  // 0006D1F4 pop edi
    c.esi = Pop(c);  // 0006D1F5 pop esi
    c.ebx = Pop(c);  // 0006D1F6 pop ebx
    c.esp = c.ebp;  // 0006D1F7 mov esp, ebp
    c.ebp = Pop(c);  // 0006D1F9 pop ebp
    return Ret(c);  // 0006D1FA ret
}

// nglDebugDrawLineNoArrow (0006D200): draws a debug line without an arrow
void nglDebugDrawLineNoArrow(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0006D200 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0006D204 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0006D208 mov edx, [esp+0x04]
    Push(c, 0x0u);  // 0006D20C push 0x00
    Push(c, c.eax);  // 0006D20E push eax
    Push(c, c.ecx);  // 0006D20F push ecx
    Push(c, c.edx);  // 0006D210 push edx
    CallAt(c, 0x0006CE00, 0x0006D216);  // 0006D211 call 0x0006CE00
    c.esp = c.esp + 0x10u;  // 0006D216 add esp, 0x10
    return Ret(c);  // 0006D219 ret
}

// nglDebugDrawArrow (0006D220): draws a debug line with an arrow
void nglDebugDrawArrow(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0006D220 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0006D224 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0006D228 mov edx, [esp+0x04]
    Push(c, 0x1u);  // 0006D22C push 0x01
    Push(c, c.eax);  // 0006D22E push eax
    Push(c, c.ecx);  // 0006D22F push ecx
    Push(c, c.edx);  // 0006D230 push edx
    CallAt(c, 0x0006CE00, 0x0006D236);  // 0006D231 call 0x0006CE00
    c.esp = c.esp + 0x10u;  // 0006D236 add esp, 0x10
    return Ret(c);  // 0006D239 ret
}
}  // namespace decomp

DECOMP_FUNC(0006CE00) { decomp::nglDebugDrawLine(ctx); }
DECOMP_FUNC(0006D200) { decomp::nglDebugDrawLineNoArrow(ctx); }
DECOMP_FUNC(0006D220) { decomp::nglDebugDrawArrow(ctx); }
