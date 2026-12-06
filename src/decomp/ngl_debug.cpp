// The renderer's debug drawing: a debug triangle's corners filled in, the debug line and triangle queues (growing
// arrays of 0x30-byte records: +0 the records, +4 the room, +8 the count) and their adds when debug drawing is on,
// decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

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

// the client's debug drawing (on when 0x92be80 is set): strings (0x84 bytes each: the position, the colour, a scale,
// 0x5f characters at +0x20, +0x80 a word) at 0x92bf68 with their count 0x92bf64 (room 0x92bf60) and tags 0x92bf6c;
// lines (0x2c bytes: two points, the colour, the width) at 0x92bf78 with their count 0x92bf74 (room 0x92bf70), tags
// 0x92bf7c, lives 0x92bf80 and alpha fades 0x92bf84. A tag is 2 for a one-frame item, else the frame parity 0x92bf88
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

}  // namespace decomp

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

namespace decomp {

// nglFlushDebugLineBatch: the debug line batch being filled (0x00902ca0) put on the current scene's list of batches
// (+0x304, counted at +0x30c), the scene brought up to date first when stale (+0x3b8, nglUpdateScene 0x5fc90): its
// +0x14 the line count (0x00902ca4), +0x18 and +0x1c the batch's material and flags (0x008a2f08, 0x008a2f0c), +8
// -1; then no batch. Returns the scene (0 without a batch); `old` the list's head before
uint32_t nglFlushDebugLineBatch(uint32_t& old) {
    uint32_t batch = title_global<uint32_t>(0x00902CA0);
    if (!batch) return 0;
    if (at<uint8_t>(title_global<uint32_t>(0x0090259C), 0x3B8)) {
        Call(0x0005FC90, {0});
        batch = title_global<uint32_t>(0x00902CA0);
    }
    const uint32_t count = title_global<uint32_t>(0x00902CA4), material = title_global<uint32_t>(0x008A2F08);
    at<uint32_t>(batch, 0x14) = count;
    const uint32_t flags = title_global<uint32_t>(0x008A2F0C);
    at<uint32_t>(batch, 0x18) = material;
    at<uint32_t>(batch, 0x1C) = flags;
    at<uint32_t>(batch, 8) = 0xFFFFFFFF;
    old = at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x304);
    at<uint32_t>(batch, 4) = old;
    at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x304) = batch;
    const uint32_t scene = title_global<uint32_t>(0x0090259C);
    at<uint32_t>(scene, 0x30C) += 1;
    title_global<uint32_t>(0x00902CA0) = 0;
    title_global<uint32_t>(0x00902CA4) = 0;
    return scene;
}

}  // namespace decomp

// nglFlushDebugLineBatch: eax the scene (0 without a batch), ecx the scene and edx the old list head
DECOMP_FUNC(0006BF70) {
    uint32_t old = 0;
    const uint32_t scene = decomp::nglFlushDebugLineBatch(old);
    ctx.eax = scene;
    if (scene) ctx.ecx = scene, ctx.edx = old;
    decomp::ReturnCdecl(ctx);
}
