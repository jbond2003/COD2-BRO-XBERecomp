// made-up cases for the large functions of agent 1, round 87 (src/decomp/{qcommon,collision}/*_a1_r87.cpp), for the
// branches the search of tools/decomp/large does not reach: zlib's inflate on tables made from random complete codes
// (by the original huft_build), its deflate_slow with short matches, the zone allocator on a made-up heap with full
// bins, the solver's islands on random bodies and rows, a rope's rows on real bodies

DT_FN(0005D190) DT_FN(0005DA20) DT_FN(0005CA50) DT_FN(00059700) DT_FN(00043500) DT_FN(000BD380) DT_FN(000B9A40)
DT_FN(000AD140) DT_FN(000AE970) DT_FN(000BAD60) DT_FN(0005A130)

X86_EXTERN_FUNC(__imp__sub_000B71D0);
namespace a1_r87 {
using namespace dt;
struct Real {  // the callees run as they are (no stand-ins)
    bool s = g_stand;
    Real() { g_stand = false; }
    ~Real() { g_stand = s; }
};
// lengths of a complete prefix code for n of the total symbols, none longer than 15
inline void Code(uint32_t at, uint32_t total, uint32_t n) {
    std::vector<uint32_t> len{0};
    while (len.size() < n) {
        const size_t i = Rand() % len.size();
        if (len[i] < 15) len[i]++, len.push_back(len[i]);
    }
    len.resize(total, 0);
    for (size_t i = total - 1; i; i--) std::swap(len[i], len[Rand() % (i + 1)]);
    for (uint32_t i = 0; i < total; i++) W32(at + i * 4, len[i]);
}
// huft_build(eax &bits, ecx lengths; count, simple, base, extra, &table, space, &used, work): its frame made
inline void Build(X86Context& c, const X86Context& live, bool lit, uint32_t b, uint32_t n, uint32_t t, uint32_t m,
                  uint32_t hp, uint32_t hn) {
    const uint32_t v = Buf(0x480);
    if (lit) Frame(c, live, {n, 0x101, 0x7BBED8, 0x7BBF58, t, hp, hn, v});
    else Frame(c, live, {n, 0, 0x7BBFD8, 0x7BC050, t, hp, hn, v});
    c.eax = m, c.ecx = b;
}
struct Trees {
    uint32_t bl, bd, tl, td;
};
inline Trees Make(const X86Context& live, uint8_t* base) {
    X86Context c;
    Trees r{};
    const uint32_t b = Buf(0x500), hp = Buf(1440 * 8, true), out = Buf(0x20, true);
    const uint32_t nl = Rand() % 6 == 0 ? 288 : 257 + Rand() % 30;
    Code(b, nl, Pick({2, 5, 40, nl - 3, nl}));
    if (Rand() % 8 == 0) Code(b, nl, 2);
    W32(out + 4, Pick({9, 6, 9}));
    Build(c, live, true, b, nl, out, out + 4, hp, out + 16);
    __imp__sub_0005D190(c, base);
    const uint32_t nd = 2 + Rand() % 29;
    Code(b, nd, 2 + Rand() % (nd - 1));
    W32(out + 12, Pick({6, 9, 3}));
    Build(c, live, false, b, nd, out + 8, out + 12, hp, out + 16);
    __imp__sub_0005D190(c, base);
    r.tl = R32(out), r.bl = R32(out + 4), r.td = R32(out + 8), r.bd = R32(out + 12);
    return r;
}
// the block state and the stream: a window of size bytes, the codes' state c, avail bytes of random input
inline void Streams(uint32_t s, uint32_t z, uint32_t c, uint32_t size, uint32_t avail) {
    const uint32_t win = Buf(size);
    for (uint32_t i = 0; i < 0x40; i += 4) W32(s + i, 0);
    W32(s, 6), W32(s + 4, c);
    const uint32_t k = Rand() % 20;
    W32(s + 0x1C, k), W32(s + 0x20, Rand() & ((1u << k) - 1));
    W32(s + 0x28, win), W32(s + 0x2C, win + size);
    W32(s + 0x30, win + Rand() % size), W32(s + 0x34, win + Rand() % size);
    W32(z, Buf(avail + 32)), W32(z + 4, avail), W32(z + 8, Rand() % 5000);
    W32(z + 0xC, Buf(0x9000)), W32(z + 0x10, Pick({0u, 1u, 40u, 700u, 0x8000u})), W32(z + 0x14, 0), W32(z + 0x18, 0);
}
}  // namespace a1_r87

DT_SUITE(a1_r87) {
    using namespace dt;
    using namespace a1_r87;
    g_rng = 0xA1870087ull;
    X86Context c;
    // huft_build: complete codes, then incomplete, oversubscribed and empty ones, a nearly full space
    for (int k = 0; k < 120; k++) {
        Reset();
        Real real;
        const bool lit = Rand() % 2;
        const uint32_t n = lit ? 257 + Rand() % 32 : 1 + Rand() % 30;
        const uint32_t b = Buf(0x500), t = Buf(4), m = Buf(4), hp = Buf(1440 * 8), hn = Buf(4);
        Code(b, n, 1 + Rand() % n);
        for (uint32_t i = Rand() % 3 ? 0 : 1 + Rand() % 4; i; i--) W32(b + (Rand() % n) * 4, Rand() % 16);
        if (Rand() % 20 == 0) for (uint32_t i = 0; i < n; i++) W32(b + i * 4, 0);
        W32(m, Pick({1, 3, 6, 7, 9, 9}));
        W32(hn, Rand() % 4 ? 0 : 1440 - Rand() % 600);
        Build(c, live, lit, b, n, t, m, hp, hn);
        DT_CASE(c, base, 0005D190);
    }
    // inflate_fast: random bits through such tables, the matches reaching back past the window's start
    for (int k = 0; k < 150; k++) {
        Reset();
        Real real;
        const Trees t = Make(live, base);
        const uint32_t s = Buf(0x40), z = Buf(0x40);
        Streams(s, z, 0, 0x8000, 10 + Rand() % 600);
        const uint32_t w = R32(s + 0x28);
        W32(s + 0x34, w + Pick({0u, 1u, 9u, Rand() % 0x7000u}));
        W32(s + 0x30, Rand() % 2 ? w : R32(s + 0x34) + 0x103 + Rand() % 0x500);
        Frame(c, live, {t.bl, t.bd, t.tl, t.td, s, z});
        DT_CASE(c, base, 0005DA20);
    }
    // inflate_codes: call after call on one stream, each going on from where the last one stopped
    for (int k = 0; k < 60; k++) {
        Reset();
        Real real;
        const Trees t = Make(live, base);
        const uint32_t s = Buf(0x40), z = Buf(0x40), st = Buf(0x20, true);
        Streams(s, z, st, Pick({0x200, 0x400, 0x8000}), 400);
        W32(st + 0x10, t.bl | t.bd << 8), W32(st + 0x14, t.tl), W32(st + 0x18, t.td);
        const uint32_t win = R32(s + 0x28), end = R32(s + 0x2C);
        if (Rand() % 2) W32(s + 0x30, R32(s + 0x34));
        for (int step = 0; step < 14; step++) {
            W32(z + 4, Pick({0, 1, 2, 5, 60, 200}));
            W32(z + 0x10, Pick({0, 1, 30, 300, 0x1000}));
            if (R32(s + 0x34) > end || R32(s + 0x34) < win) break;
            Frame(c, live, {s, z, Pick({0, 0, 1, 0xFFFFFFFB})});
            DT_CASE(c, base, 0005CA50);
            if (int32_t(c.eax) < -4 && c.eax != 0xFFFFFFFB) break;
            if (R32(st) >= 7) W32(st, Pick({0, 0, 0, 7, 8, 9, 12}));
        }
    }
    // inflate_blocks: stored blocks, an empty one (and a last empty one) among them, in one piece and cut short
    for (int k = 0; k < 40; k++) {
        Reset();
        Real real;
        const uint32_t s = Buf(0x40), z = Buf(0x40), n = Rand() % 3 ? 0 : 1 + Rand() % 40;
        Streams(s, z, 0, 0x400, n + 64);
        const uint32_t in = R32(z);
        W32(s, 0), W32(s + 0x1C, 0), W32(s + 0x20, 0);
        W8(in, Rand() % 2), W8(in + 1, uint8_t(n)), W8(in + 2, 0), W8(in + 3, uint8_t(~n)), W8(in + 4, 0xFF);
        W32(z + 4, Rand() % 4 ? n + 5 : Rand() % (n + 6)), W32(z + 0x10, 0x400);
        Frame(c, live, {s, z, 0});
        DT_CASE(c, base, 0005A130);
    }
    // deflate_slow: matches of 2 to 5 bytes from longest_match, with each strategy (its callees stood in here only)
    const auto stood = DStand();
    for (uint32_t a : {0x58FF0u, 0x58E80u, 0x58810u, 0x5C820u}) DStand()[a] = 0;
    for (int k = 0; k < 80; k++) {
        Reset();
        const uint32_t s = Buf(0x1700, true), win = Buf(0x4000);
        W32(s, Buf(0x40)), W32(s + 0x24, 0x1000 + Rand() % 2 * 0x1000), W32(s + 0x2C, 0xFFF), W32(s + 0x30, win);
        W32(s + 0x38, Buf(0x2000)), W32(s + 0x3C, Buf(0x2000)), W32(s + 0x4C, 0xFFF), W32(s + 0x50, 5);
        for (uint32_t i = 0; i < 0x2000; i += 2) W16(R32(s + 0x3C) + i, uint16_t(Rand() % 0x1100));
        W32(s + 0x54, Rand() % 2 ? 0x20 : 0xFFFFFFF0), W32(s + 0x58, 2), W32(s + 0x64, 0x1100 + Rand() % 0x800);
        W32(s + 0x68, Rand() % 2 ? Rand() % 0x1100 : R32(s + 0x64) - 9), W32(s + 0x6C, 0x106 + Rand() % 12), W32(s + 0x78, Pick({4, 32, 258}));
        W32(s + 0x80, Rand() % 3);
        W32(s + 0x1690, Buf(0x100)), W32(s + 0x1694, 0x80), W32(s + 0x1698, Pick({0, 0x70, 0x7E})), W32(s + 0x169C, Buf(0x100));
        g_force = true, g_force_eax = 2 + Rand() % 5, g_end_after = 20;
        Frame(c, live, {s, Rand() % 5});
        DT_CASE(c, base, 00059700);
        g_force = false;
    }
    DStand() = stood;
    // Heap_Malloc: a heap whose bins hold free blocks of every size, the unsorted list too (Heap_Consolidate stood in)
    for (int k = 0; k < 600; k++) {
        Reset();
        const uint32_t h = Buf(0x500, true);
        uint32_t at = 0x50000000u + (Rand() % 64) * 0x10000u;  // the runner's flat space
        const auto size = [&](uint32_t most) {
            const uint32_t bits = 4 + Rand() % most;
            return std::max(16u, ((1u << bits) + Rand() % (1u << bits)) & ~7u);
        };
        const auto block = [&](uint32_t n) {
            const uint32_t b = at;
            at += std::max(n, 16u) + 0x20;
            W32(b, Rand()), W32(b + 4, n | 1), W32(b + 8, 0), W32(b + 12, 0), W32(b + n, n), W32(b + n + 4, 0x21);
            return b;
        };
        const auto bin = [&](uint32_t n) {
            if (n < 0x200) return n >> 3;
            for (auto [s, most, add] : {std::array<uint32_t, 3>{6, 0x20, 0x38}, {9, 0x14, 0x5B}, {12, 0xA, 0x6E}, {15, 4, 0x77}, {18, 2, 0x7C}})
                if (n >> s <= most) return (n >> s) + add;
            return 0x7Eu;
        };
        const auto link = [&](uint32_t b, uint32_t before) {  // put b in front of a list node
            const uint32_t p = R32(before + 0xC);
            W32(b + 8, before), W32(b + 0xC, p), W32(before + 0xC, b), W32(p + 8, b);
        };
        const uint32_t kind = Rand() % 8;
        W32(h, Pick({0x48, 0x49, 0x10, 0x11, 0x49}));
        for (uint32_t i = 1; i < 0x80; i++) W32(h + 0x2C + i * 8 + 8, h + 0x2C + i * 8), W32(h + 0x2C + i * 8 + 12, h + 0x2C + i * 8);
        uint32_t want = size(18);
        if (kind) {
            const uint32_t top = block(Pick({16, 0x100, 0x4000, 0x200000}));
            W32(h + 0x2C, top);
            if (Rand() % 2) for (int i = 0; i < 6; i++) { const uint32_t n = 16 + Rand() % 8 * 8, b = block(n); W32(h + (n >> 3) * 4 - 4, b), W32(b + 8, 0); }
            std::vector<uint32_t> sizes;
            for (uint32_t i = Rand() % 14; i; i--) sizes.push_back(Rand() % 4 ? size(17) : ((want + 11) & ~7u) + Rand() % 5 * 8);
            std::sort(sizes.rbegin(), sizes.rend());
            for (uint32_t n : sizes) {
                const uint32_t i = bin(n);
                link(block(n), h + 0x2C + i * 8);
                W32(h + 0x434 + (i >> 5) * 4, R32(h + 0x434 + (i >> 5) * 4) | 1u << (i & 31));
            }
            if (Rand() % 3 == 0) W32(h + 0x434 + Rand() % 4 * 4, Rand());  // bits of empty bins, cleared on the way
            for (uint32_t i = Pick({0, 0, 1, 1, 2, 5, 9}); i; i--) link(block(Rand() % 5 ? size(17) : (std::max(want, 5u) + 11) & ~7u), h + 0x34);
            if (R32(h + 0x40) != h + 0x34 && Rand() % 2) W32(h + 0x30, R32(h + 0x40));
        }
        // not set up yet: the bin asked for holds 0 (Heap_Consolidate asked to set the bins up)
        else if (want < 0x1F0) W32(h + 0x2C + ((want + 11) >> 3) * 8 + 12, 0);
        if (Rand() % 40 == 0) want = 0xFFFFFFE0u + Rand() % 31;
        g_seq = {h}, g_end_after = 5;
        if (want >= 0xFFFFFFE0u) g_seq.push_back(Buf(16));
        Frame(c, live, {want, h});
        DT_CASE(c, base, 00043500);
    }
    // PhysWorld_BuildIslands: up to 12 bodies and rows between them of all eight kinds, some to the world (0)
    for (int k = 0; k < 160; k++) {
        Reset();
        const uint32_t w = Buf(0x2C0, true), out = Buf(16), nb = Rand() % 13;
        const uint32_t body = Buf(0x160 * 16);
        const auto list = [&](uint32_t head, uint32_t count, const std::vector<uint32_t>& v) {
            const uint32_t a = Buf(uint32_t(v.size()) * 4 + 4);
            for (size_t i = 0; i < v.size(); i++) W32(a + uint32_t(i) * 4, v[i]);
            W32(w + head, a), W32(w + count, uint32_t(v.size()));
        };
        std::vector<uint32_t> fixed, moving;
        for (uint32_t i = 0; i < 3; i++) if (Rand() % 2) fixed.push_back(body + (13 + i) * 0x160);
        for (uint32_t i = 0; i < nb; i++) moving.push_back(body + i * 0x160);
        list(0x1D8, 0x1E4, fixed), list(0x1EC, 0x1F8, moving);
        W32(w + 0x1C8, Buf(0x3C * 16, true)), W32(w + 0x1CC, Rand() % 10 ? 16 : nb / 2);  // the pool of islands full now and then
        for (auto [head, count] : {std::pair<uint32_t, uint32_t>{0x200, 0x20C}, {0x22C, 0x238}, {0x240, 0x24C}, {0x254, 0x260}, {0x268, 0x274}, {0x27C, 0x288}, {0x290, 0x29C}, {0x2A4, 0x2B0}}) {
            std::vector<uint32_t> rows;
            for (uint32_t i = nb && Rand() % 3 ? Rand() % 5 : 0; i; i--) {
                const uint32_t r = Buf(0x40, true), a = moving[Rand() % nb], b = moving[Rand() % nb];
                const uint32_t other = fixed.empty() || Rand() % 2 ? 0 : fixed[Rand() % fixed.size()];
                const uint32_t which = Rand() % 6;
                W32(r, which == 0 ? other : a), W32(r + 4, which == 1 ? other : b);
                for (uint32_t o : {0x24, 0x28}) { const uint32_t p = Buf(16); W32(p + 8, Rand() % 9), W32(r + o, p); }
                rows.push_back(r);
            }
            list(head, count, rows);
        }
        Frame(c, live, {out}), c.ecx = w;
        DT_CASE(c, base, 000BD380);
    }
    // PhysRope_AddRows: two bodies with real matrices, the rope shorter than, at and past its length
    for (int k = 0; k < 300; k++) {
        Reset();
        Real real;
        const uint32_t j = Buf(0x80, true), w = Buf(0x300, true), arena = Buf(0x800, true);
        W32(w + 0x2BC, arena), W32(w + 0x2B8, arena + 0x800);
        const bool moving = Rand() % 3;
        const auto body = [&] {
            const uint32_t b = Buf(0x180, true);
            if (moving) for (uint32_t o = 0; o < 0x180; o += 4) WF(b + o, RandF(-2, 2));
            for (uint32_t m = 0; m < 0x180; m += 0x40)
                for (uint32_t i = 0; i < 16; i++) WF(b + m + i * 4, i % 5 == 0 ? 1.0f : i >= 12 && i < 15 ? RandF(-3, 3) : 0.0f);
            return b;
        };
        W32(j, body()), W32(j + 4, body());
        for (uint32_t o : {0x10, 0x20}) for (uint32_t i = 0; i < 3; i++) WF(j + o + i * 4, RandF(-1, 1));
        WF(j + 0x30, Rand() % 2 ? 0.0f : RandF(0, 5)), WF(j + 0x34, RandF(0, 6)), WF(j + 0x3C, RandF(-1, 1));
        WF(j + 0x40, Rand() % 4 ? RandF(0, 3) : 0.0f);
        W32(j + 0x44, Rand() % 4), W32(j + 0x44, R32(j + 0x44) | (Rand() % 8 != 0));
        for (uint32_t o = 0x48; o < 0x60; o += 4) WF(j + o, RandF(-1, 1));
        if (Rand() % 3) {  // its length as the anchors lie now: the friction row's test
            const uint32_t pa = Buf(16), pb = Buf(16);
            Frame(c, live, {pa, R32(j), j + 0x10}), __imp__sub_000B71D0(c, base);
            Frame(c, live, {pb, R32(j + 4), j + 0x20}), __imp__sub_000B71D0(c, base);
            float d2 = 0;
            for (uint32_t i = 0; i < 12; i += 4) {
                const float d = kernel::G<float>(pa + i) - kernel::G<float>(pb + i);
                d2 += d * d;
            }
            WF(j + 0x34, std::sqrt(d2) + RandF(-0.06f, 0.06f));
            if (Rand() % 6 == 0) for (uint32_t i = 0; i < 12; i += 4) W32(j + 0x20 + i, R32(j + 0x10 + i));
        }
        Frame(c, live, {w, Bits(RandF(0.001f, 0.1f))}), c.ecx = j;
        DT_CASE(c, base, 000B9A40);
    }
    // the box's segment and point tests: starts and points in, on the edge of and around a box grown by a radius
    for (int k = 0; k < 300; k++) {
        Reset();
        Real real;
        const uint32_t box = Buf(0x40, true), from = Buf(16, true), to = Buf(16, true), dir = Buf(16, true), out = Buf(0x30);
        const float r = Rand() % 4 ? RandF(0, 0.5f) : 0.0f, reach = Pick({0, 1, 1}) ? 3.0f : 0.9f;
        W32(box, 0x7CC6C0);  // the box shape's methods
        for (uint32_t i = 0; i < 3; i++) {
            const float half = RandF(0.2f, 2), centre = Rand() % 2 ? 0.0f : RandF(-1, 1);
            WF(box + 0x10 + i * 4, half), WF(box + 0x20 + i * 4, centre);
            WF(from + i * 4, centre + half * RandF(-reach, reach)), WF(to + i * 4, centre + half * RandF(-reach, reach));
        }
        for (uint32_t i = 0; i < 3; i++) WF(dir + i * 4, RandF(-1, 1));
        Frame(c, live, {from, to, Bits(r), dir}), c.ecx = box;
        DT_CASE(c, base, 000AD140);
        Frame(c, live, {to, Bits(r), out}), c.ecx = box;
        DT_CASE(c, base, 000AE970);
    }
    // a few bodies thrown at a target near and far, above and below
    for (int k = 0; k < 200; k++) {
        Reset();
        Real real;
        const uint32_t n = 1 + Rand() % 4, list = Buf(32), target = Buf(16, true), out = Buf(16);
        const float far = float(Pick({1, 5, 20, 200, 2000}));
        for (uint32_t i = 0; i < n; i++) {
            const uint32_t b = Buf(0x170);
            for (uint32_t o = 0; o < 0x170; o += 4) WF(b + o, RandF(-1, 1));
            WF(b + 0x130, RandF(0.1f, 5)), WF(b + 0x134, Rand() % 4 ? RandF(0.1f, 10) : RandF(100, 5000));
            W32(list + i * 4, b);
        }
        for (uint32_t i = 0; i < 3; i++) WF(target + i * 4, RandF(-far, far));
        Frame(c, live, {list, n, target, out});
        DT_CASE(c, base, 000BAD60);
    }
    DT_REPORT(000AD140, "PhysBox_ClipSegmentSimd");
    DT_REPORT(000AE970, "PhysShape_SupportSimd");
    DT_REPORT(000BAD60, "PhysBodies_LaunchTowardTarget");
    DT_REPORT(0005D190, "huft_build");
    DT_REPORT(0005A130, "inflate_blocks");
    DT_REPORT(0005DA20, "inflate_fast");
    DT_REPORT(0005CA50, "inflate_codes");
    DT_REPORT(00059700, "deflate_slow");
    DT_REPORT(00043500, "Heap_Malloc");
    DT_REPORT(000BD380, "PhysWorld_BuildIslands");
    DT_REPORT(000B9A40, "PhysRope_AddRows");
}
