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
