// made-up cases for the functions of agent 1, round 16 (src/decomp/*/*_a1_r16.cpp): the string trees' unique inserts on
// small hand-built trees (keys of a and b, so prefixes and equal keys are common), dlmalloc's memalign, ialloc and
// sys_alloc on hand-made heaps and chunks, minizip's read on a hand-made read state, and generated cases for the
// renderer's point projections, the linear-hashing maps' inserts on small valid maps (a list of nodes through a
// head, sorted by bucket and key, and the bucket vector of each bucket's first node), the ragdoll capsule's world
// collision over a few spheres, and the debug box.

#include <algorithm>
#include <cstring>

DT_FN(0001F560) DT_FN(00020A10) DT_FN(00020E60) DT_FN(00043350) DT_FN(00043B70) DT_FN(00043D30) DT_FN(00057620)
DT_FN(00062310) DT_FN(00062690) DT_FN(00063650) DT_FN(0006CC50) DT_FN(000148B0) DT_FN(00028780) DT_FN(0002A620)

namespace {
// a std::string at s: n characters of a and b, inline (capacity 15) or on the heap
inline void Str16(uint32_t s, uint32_t n) {
    using namespace dt;
    const bool heap = n > 15 || Rand() % 3 == 0;
    const uint32_t p = heap ? Buf(n + 16) : s + 4;
    for (uint32_t i = 0; i < n; i++) W8(p + i, 'a' + Rand() % 2);
    W8(p + n, 0);
    if (heap) W32(s + 4, p);
    W32(s + 0x14, n), W32(s + 0x18, heap ? n + 15 : 15);
}
// a tree node under head (the nil node): its key at +0x0C, its nil flags 0, its children grown to a depth
inline uint32_t Node16(uint32_t head, int depth) {
    using namespace dt;
    if (depth <= 0 || Rand() % 4 == 0) return head;
    const uint32_t n = Buf(0x70);
    Str16(n + 0x0C, Rand() % 6);
    W8(n + 0x29, 0), W8(n + 0x2D, 0), W8(n + 0x65, 0);
    W32(n, Node16(head, depth - 1)), W32(n + 8, Node16(head, depth - 1)), W32(n + 4, head);
    return n;
}
inline void Insert16(X86Context& c, const X86Context& live) {
    using namespace dt;
    Reset();
    const uint32_t tree = Buf(0x10), head = Buf(0x70), key = Buf(0x20), out = Buf(8);
    W8(head + 0x29, 1), W8(head + 0x2D, 1), W8(head + 0x65, 1);
    W32(tree + 4, head);
    const uint32_t root = Node16(head, 4);
    W32(head + 4, root), W32(head, root), W32(head + 8, root);
    Str16(key, Rand() % 6);
    Frame(c, live, {tree, out, key});
}

// a linear-hashing map (esi) of n nodes in b buckets: +8 the list's head (node: +0 next, +4 previous, +8 key), +0x0C
// the count, +0x14/+0x18 the bucket vector (b + 1 entries, each the first node of that bucket or later, the head last),
// +0x20 the mask, +0x24 the bucket count; the key's pointer and a new node for the node maker's stand-in
inline void Map16(X86Context& c, const X86Context& live, bool sgn) {
    using namespace dt;
    Reset();
    const uint32_t b = 1 + Rand() % 4, m = b == 1 ? 0 : b == 2 ? 1 : 3, n = Rand() % 5;
    const auto bucket = [&](uint32_t k) {
        uint32_t h = (k ^ 0xDEADBEEFu) & m;
        if (h >= b) h -= (m >> 1) + 1;
        return h;
    };
    const auto pick = [&]() { return sgn ? uint32_t(int32_t(Rand() % 16) - 8) : Rand() % 16; };
    std::vector<std::pair<uint64_t, uint32_t>> ks;  // (bucket, key order) and key
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t k = pick();
        const uint64_t ord = sgn ? uint64_t(int64_t(int32_t(k)) + 0x80000000ll) : k;
        ks.push_back({(uint64_t(bucket(k)) << 33) | ord, k});
    }
    std::sort(ks.begin(), ks.end());
    const uint32_t map = Buf(0x30), head = Buf(0x10);
    std::vector<uint32_t> nodes;
    for (auto& e : ks) {
        const uint32_t nd = Buf(0x10);
        W32(nd + 8, e.second), nodes.push_back(nd);
    }
    nodes.push_back(head);
    for (size_t i = 0; i < nodes.size(); i++) {
        const uint32_t cur = nodes[i], prev = nodes[(i + nodes.size() - 1) % nodes.size()];
        W32(prev, cur), W32(cur + 4, prev);
    }
    const uint32_t vec = Buf(4 * (b + 1));
    for (uint32_t i = 0; i <= b; i++) {
        uint32_t first = head;
        for (size_t j = 0; j < ks.size(); j++)
            if ((ks[j].first >> 33) >= i) { first = nodes[j]; break; }
        W32(vec + 4 * i, first);
    }
    W32(map + 8, head), W32(map + 0xC, n), W32(map + 0x14, vec), W32(map + 0x18, vec + 4 * (b + 1));
    W32(map + 0x1C, vec + 4 * (b + 1)), W32(map + 0x20, m), W32(map + 0x24, b);
    const uint32_t key = Buf(4), out = Buf(8), nn = Buf(0x10);
    W32(key, Rand() % 3 == 0 && n ? kernel::G<uint32_t>(nodes[Rand() % n] + 8) : pick());
    g_seq = {nn, 0, 0, 0};
    Frame(c, live, {out, key});
    c.esi = map;
}
}  // namespace

DT_SUITE(a1_r16) {
    using namespace dt;
    g_rng = 0xA1160016ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {
        Insert16(c, live), DT_CASE(c, base, 0001F560);
        Insert16(c, live), DT_CASE(c, base, 00020A10);
        Insert16(c, live), DT_CASE(c, base, 00020E60);
        Map16(c, live, true), DT_CASE(c, base, 000148B0);
        Map16(c, live, false), DT_CASE(c, base, 00028780);
        {  // the capsule's spheres (0x40 bytes each) and the world collision's results
            Reset();
            const uint32_t n = Rand() % 4, cap = Buf(0x130), sph = Buf(0x40 * n + 0x40);
            for (uint32_t i = 0; i < n; i++)
                for (uint32_t j = 0; j < 8; j++) {
                    const float f = OddFloat();
                    uint32_t u;
                    std::memcpy(&u, &f, 4);
                    W32(sph + 0x40 * i + 4 * j, u);
                }
            W32(cap + 0x80, sph), W32(cap + 0x84, Pick({n, n, 0u, 0xFFFFFFFFu}));
            for (int i = 0; i < 12; i++) g_seq.push_back(Pick({0u, 1u, 1u, Buf(0x40)}));
            Frame(c, live, {cap});
            DT_CASE(c, base, 0002A620);
        }
        {  // memalign: a chunk from malloc (its size word below it), aligned or not
            Reset();
            const uint32_t sz = Rand() % 0x100, al = Pick({0u, 4u, 8u, 16u, 24u, 32u, 64u, 0x100u});
            const uint32_t blk = Buf(sz + al + 0x200) + 8 + 8 * (Rand() % 8);
            W32(blk - 4, ((sz + al + 0x80) & ~7u) | Pick({0u, 1u, 2u, 3u}));
            g_seq = {Pick({blk, blk, 0u}), Rand()};
            Frame(c, live, {al, Pick({sz, sz, 0xFFFFFFF0u})});
            DT_CASE(c, base, 00043B70);
        }
        {  // ialloc: the current heap, then one chunk carved into n
            Reset();
            const uint32_t n = Rand() % 5, heap = Buf(0x480), sizes = Buf(4 * n + 4), arr = Buf(4 * n + 4);
            W8(heap, Pick({0u, 1u}));
            uint32_t total = 0x20;
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t s = Rand() % 0x40;
                W32(sizes + 4 * i, s), total += (s + 0x18) & ~7u;
            }
            const uint32_t blk = Buf(total + 0x100) + 8;
            W32(blk - 4, total | 1);
            g_seq = {heap, Pick({blk, blk, 0u}), Pick({blk, 0u})};
            if (!(kernel::G<uint8_t>(heap) & 1)) g_seq = {heap, Rand(), Pick({blk, blk, 0u}), Pick({blk, 0u})};
            Frame(c, live, {n, sizes, Pick({0u, 1u, 2u, 3u})});
            c.eax = Pick({0u, arr});
            DT_CASE(c, base, 00043D30);
        }
        {  // sys_alloc: the heap's top chunk and the sbrk's results
            Reset();
            const uint32_t heap = Buf(0x480), top = Buf(0x100), more = Buf(0x4000);
            W8(heap, Pick({0u, 2u}));
            W32(heap + 0x2C, top), W32(top + 4, (Rand() % 0x80) & ~3u);
            W32(heap + 0x45C, Pick({0x10u, 0x1000u})), W32(heap + 0x448, Rand() % 0x100);
            for (uint32_t o : {0x460u, 0x464u, 0x468u, 0x470u}) W32(heap + o, Rand() % 0x10000);
            g_seq = {Pick({more, more + 3, top + 0x10, 0xFFFFFFFFu}), Pick({more + 0x2000, 0xFFFFFFFFu}),
                     Pick({more + 0x3000, 0xFFFFFFFFu}), Buf(8)};
            Frame(c, live, {Rand() % 0x400});
            c.eax = heap;
            DT_CASE(c, base, 00043350);
        }
        {  // unzReadCurrentFile on a read state (+0x7C of the file)
            Reset();
            const uint32_t file = Buf(0x80), s = Buf(0x80), out = Buf(0x100);
            W32(file + 0x7C, Pick({s, s, s, 0u}));
            W32(s, Pick({Buf(0x4000), Buf(0x4000), 0u}));
            W32(s + 4, Buf(0x40)), W32(s + 8, Rand() % 0x40);
            W32(s + 0x58, Rand() % 0x100), W32(s + 0x5C, Rand() % 0x100), W32(s + 0x64, Pick({0u, 8u}));
            W32(s + 0x18, Rand() % 0x100), W32(s + 0x40, Pick({0u, 1u}));
            for (int i = 0; i < 12; i++) g_seq.push_back(Pick({0u, 0u, 1u, 0xFFFFFFFDu}));
            g_end_after = 14;
            Frame(c, live, {Pick({file, file, file, 0u}), out, Pick({0u, Rand() % 0x80})});
            DT_CASE(c, base, 00057620);
        }
        {  // nglLoadAnimatedTextureList: a texture, its text (lines), the manager's find (+8) and load (+0x1C)
            Reset();
            Keep busy(0x00902704, 4), mgr_slot(0x009025F0, 4);
            const uint32_t tex = Buf(0x60), text = Buf(0x80), list = Buf(0x1000), mgr = Buf(8), vt = Buf(0x20);
            for (uint32_t o = 0; o < 0x20; o += 4) W32(vt + o, 0x003E7EF0u);
            W32(mgr, vt), W32(0x009025F0, mgr);
            kernel::G<uint8_t>(0x00902704) = uint8_t(Pick({0u, 0u, 0u, 1u}));
            const uint32_t len = Pick({0u, 0x10u, 0x30u, 0x80u});
            for (uint32_t i = 0; i < 0x80; i++) kernel::G<uint8_t>(text + i) = uint8_t('a' + Rand() % 26);
            for (uint32_t k = Rand() % 4; k; k--) kernel::G<uint8_t>(text + Rand() % 0x80) = 0xA;  // at most 4 lines
            uint32_t lines = 0;  // the function's own walk: a line, then past its newline, while inside len
            for (uint32_t pos = 0; pos < len; pos++, lines++)
                while (pos < len && kernel::G<uint8_t>(text + pos) != 0xA) pos++;
            g_seq = {list};
            for (uint32_t i = 0; i < lines; i++) {
                const uint32_t frame = Buf(0x20);
                const bool word = Rand() % 4 != 0;
                g_seq.push_back(word ? 1u : 0u);
                if (!word) continue;
                g_seq.push_back(Pick({0u, Buf(4)}));
                g_seq.push_back(Buf(0x20));
                const bool count = Rand() % 2;
                g_seq.push_back(count ? 1u : 0u);
                if (count) g_seq.push_back(Pick({0u, 1u, 3u, 0xFFFFFFFFu, 0x200u}));
                const uint32_t found = Pick({0u, frame});
                g_seq.push_back(found);
                if (!found) g_seq.push_back(frame);
            }
            g_seq.push_back(Buf(0x1000));
            Frame(c, live, {tex, text, len});
            DT_CASE(c, base, 00063650);
        }
        {
            Keep scene(0x00902500, 0x1900);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 00062310);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 00062690);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006CC50);
        }
    }
}
