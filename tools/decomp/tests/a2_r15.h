// made-up cases for a2 round 15:
// - a2_r15: generated cases (dt::Soup) for the script functions, the script interface slots they call through
//   pointed at the stand-in of 0x11D640 (its log keeps what is passed), each case cut off at a random stand-in call
//   (dt::g_end_after), so a loop that ends only when its script thread is killed ends there; BroScr_ArrayExclude
//   (0x1A7650) on hand-built script arrays and a sink object whose second virtual function is that stand-in.
// - a2_r15_hash: the eight HashMap_Insert copies on hand-built hash maps (sorted node lists, buckets, mask and
//   buckets in use as the map keeps them), with and without a bucket split, the key present or not; the node a
//   stand-in buys is made up beforehand (dt::g_force_eax).

#include <algorithm>
#include <set>
#include <vector>

DT_FN(0018D9B0) DT_FN(0018BE70) DT_FN(0013CEB0) DT_FN(0013F100) DT_FN(00135030) DT_FN(00130C80) DT_FN(001A7650)
DT_FN(0019F0D0) DT_FN(0019E360) DT_FN(00122F50) DT_FN(001BF200) DT_FN(0018DBC0) DT_FN(001AA3B0) DT_FN(00138760)
DT_FN(00158AA0) DT_FN(0013C150) DT_FN(001A5100) DT_FN(001A8590) DT_FN(00184640) DT_FN(001373B0) DT_FN(00171530)
DT_FN(001A63A0) DT_FN(00138230) DT_FN(001B9340) DT_FN(0019FA40) DT_FN(00135020) DT_FN(00182640)
DT_FN(0017E680) DT_FN(0017E8D0) DT_FN(0017FA30) DT_FN(0017FC80) DT_FN(00180380) DT_FN(001805D0) DT_FN(00180B30)
DT_FN(00180D80)

DT_SUITE(a2_r15) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    const uint32_t imports[] = {
        0x00922168, 0x0092216C, 0x00922188, 0x0092218C, 0x009221A4, 0x009221C4, 0x009221CC, 0x00922210, 0x00922214,
        0x00922220, 0x0092222C, 0x00922230, 0x00922238, 0x0092223C, 0x00922268, 0x0092226C, 0x009222E4, 0x009222E8,
        0x009223C4, 0x009223D0, 0x00922518, 0x00922520, 0x00922524, 0x00922530, 0x00922540, 0x00922550, 0x00922584,
        0x00922594, 0x009225D4, 0x009225DC, 0x00922614, 0x009226C8, 0x0092278C, 0x009228B4, 0x009228B8, 0x00922928,
        0x00922AB8, 0x00922AD0, 0x00922B20, 0x00922B78, 0x00922B88, 0x00922B90, 0x00922CD0, 0x00922CE0, 0x00922CE8,
        0x00922DC0, 0x00922DE0};
    for (uint32_t s : imports) W32(s, 0x0011D640);
    const auto Setup = [&](X86Context& c) {
        Soup();
        SoupFrame(c, live);
        g_force = false;
        g_end_after = Rand() % 4 ? 1 + Rand() % 38 : 38;
    };
    // a script array: data, capacity, count, of n words from a small set (so the two arrays share some)
    const auto Array = [&](uint32_t n) {
        const uint32_t a = Buf(12), d = Buf(4 * n + 4);
        for (uint32_t i = 0; i < n; i++) W32(d + 4 * i, 0x100 + Rand() % 12);
        W32(a, d), W32(a + 4, n), W32(a + 8, n);
        return a;
    };
    for (int k = 0; k < 60; k++) {
        Setup(c), DT_CASE(c, base, 0018D9B0);
        Setup(c), DT_CASE(c, base, 0018BE70);
        Setup(c), DT_CASE(c, base, 0013CEB0);
        Setup(c), DT_CASE(c, base, 0013F100);
        Setup(c), DT_CASE(c, base, 00135030);
        Setup(c), DT_CASE(c, base, 00130C80);
        Setup(c), DT_CASE(c, base, 0019F0D0);
        Setup(c), DT_CASE(c, base, 0019E360);
        Setup(c), DT_CASE(c, base, 00122F50);
        Setup(c), DT_CASE(c, base, 001BF200);
        Setup(c), DT_CASE(c, base, 0018DBC0);
        Setup(c), DT_CASE(c, base, 001AA3B0);
        Setup(c), DT_CASE(c, base, 00138760);
        Setup(c), DT_CASE(c, base, 00158AA0);
        Setup(c), DT_CASE(c, base, 0013C150);
        // its count (the fourth argument) above 0: with none it spins at 0x1A5150 without a call
        Setup(c), W32(c.esp + 0x10, 1 + Rand() % 8), DT_CASE(c, base, 001A5100);
        Setup(c), DT_CASE(c, base, 001A8590);
        Setup(c), DT_CASE(c, base, 00184640);
        Setup(c), DT_CASE(c, base, 001373B0);
        Setup(c), DT_CASE(c, base, 00171530);
        Setup(c), DT_CASE(c, base, 001A63A0);
        Setup(c), DT_CASE(c, base, 00138230);
        Setup(c), DT_CASE(c, base, 001B9340);
        Setup(c), DT_CASE(c, base, 0019FA40);
        Setup(c), DT_CASE(c, base, 00135020);
        Setup(c), DT_CASE(c, base, 00182640);
        // BroScr_ArrayExclude (out, a, b, sink): a of 0-9 words, b of 0-5 (empty: a passed whole)
        Reset();
        g_force = false;
        {
            const uint32_t a = Array(Rand() % 10), b = Array(Rand() % 3 ? Rand() % 6 : 0);
            const uint32_t vt = Buf(16), sink = Buf(16);
            W32(vt + 4, 0x0011D640), W32(sink, vt);
            Frame(c, live, {Buf(16), a, b, sink});
            DT_CASE(c, base, 001A7650);
        }
    }
}

namespace a2_r15 {
// a hash map as the game keeps it, at map (0x28 bytes): n nodes of distinct keys (key0 among them when has0) in
// buckets 0..maxidx-1 by (key ^ 0xdeadbeef) & mask (less (mask >> 1) + 1 past maxidx), sorted by key within a
// bucket, on a circular list from the end node; the bucket vector of mask + 2 positions (with room after it for the
// split's writes) holds each bucket's first node, the end node past the last
inline void MakeHashMap(uint32_t map, uint32_t mask, uint32_t maxidx, uint32_t n, uint32_t key0, bool has0) {
    using namespace dt;
    const auto Bucket = [&](uint32_t k) {
        uint32_t b = (k ^ 0xDEADBEEFu) & mask;
        if (b >= maxidx) b -= (mask >> 1) + 1;
        return b;
    };
    std::vector<std::pair<uint32_t, uint32_t>> keys;  // (bucket, key)
    std::set<uint32_t> seen;
    if (has0) keys.push_back({Bucket(key0), key0}), seen.insert(key0);
    while (keys.size() < n) {
        const uint32_t k = Rand() % 3 ? Rand() % 256 : Rand();
        if (seen.insert(k).second) keys.push_back({Bucket(k), k});
    }
    std::sort(keys.begin(), keys.end());
    const uint32_t head = Buf(16);
    std::vector<uint32_t> nodes;
    for (auto& kv : keys) {
        const uint32_t nd = Buf(16);
        W32(nd + 8, kv.second);
        nodes.push_back(nd);
    }
    uint32_t prev = head;
    for (uint32_t nd : nodes) W32(prev, nd), W32(nd + 4, prev), prev = nd;
    W32(prev, head), W32(head + 4, prev);
    const uint32_t vsize = mask + 2, room = 2 * vsize + 8;
    const uint32_t vec = Buf(4 * room);
    for (uint32_t i = 0; i < room; i++) {
        uint32_t first = head;
        if (i <= maxidx)
            for (size_t j = 0; j < keys.size(); j++)
                if (keys[j].first >= i) {
                    first = nodes[j];
                    break;
                }
        W32(vec + 4 * i, first);
    }
    W32(map + 0x4, Rand()), W32(map + 0x8, head), W32(map + 0xC, n);
    W32(map + 0x10, Rand()), W32(map + 0x14, vec), W32(map + 0x18, vec + 4 * vsize), W32(map + 0x1C, vec + 4 * vsize);
    W32(map + 0x20, mask), W32(map + 0x24, maxidx);
}
}  // namespace a2_r15

DT_SUITE(a2_r15_hash) {
    using namespace dt;
    X86Context c;
    const auto Setup = [&](X86Context& c) {
        Reset();
        const uint32_t k = 1 + Rand() % 4, mask = (1u << k) - 1;
        const uint32_t lo = (mask >> 1) + 1, maxidx = lo + Rand() % (mask + 1 - lo + 1);
        // around four entries a bucket (the split), or fewer
        const uint32_t n = Rand() % 2 ? 4 * maxidx - 2 + Rand() % 5 : Rand() % (4 * maxidx);
        const uint32_t key = Rand() % 3 ? Rand() % 256 : Rand();
        const bool has = n > 0 && Rand() % 3 == 0;
        const uint32_t map = Buf(0x28);
        a2_r15::MakeHashMap(map, mask, maxidx, n, key, has);
        // the node the stand-in of the node buyer returns: next and prev at the end node
        const uint32_t nd = Buf(16);
        W32(nd, R32(map + 8)), W32(nd + 4, R32(R32(map + 8) + 4)), W32(nd + 8, key);
        g_force = true, g_force_eax = nd;
        const uint32_t val = Buf(16);
        W32(val, key);
        Frame(c, live, {Buf(8), val});
        c.ecx = map;
    };
    for (int k = 0; k < 120; k++) {
        Setup(c), DT_CASE(c, base, 0017E680);
        Setup(c), DT_CASE(c, base, 0017E8D0);
        Setup(c), DT_CASE(c, base, 0017FA30);
        Setup(c), DT_CASE(c, base, 0017FC80);
        Setup(c), DT_CASE(c, base, 00180380);
        Setup(c), DT_CASE(c, base, 001805D0);
        Setup(c), DT_CASE(c, base, 00180B30);
        Setup(c), DT_CASE(c, base, 00180D80);
    }
    g_force = false;
}

DT_FN(00094100) DT_FN(00094010) DT_FN(0017E210) DT_FN(0017F910)

DT_SUITE(a2_r15_misc) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        // AlignedAllocator_DeletingDtor: flags bit 0 or not
        Soup(), SoupFrame(c, live), g_force = false, DT_CASE(c, base, 00094100);
        // HashStrMap_Clear: its loop runs until the stand-in of the remove ends the run, or not at all
        Soup(), SoupFrame(c, live), g_force = false, g_end_after = 1 + Rand() % 12, DT_CASE(c, base, 00094010);
        // std_list_InsertRange(_5): a chain of 0-6 nodes [first, last), the bought node made up (next and prev
        // pointing at nodes of its own)
        for (int v = 0; v < 2; v++) {
            Reset();
            const uint32_t n = Rand() % 7;
            const uint32_t last = Buf(16);
            uint32_t first = last;
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t nd = Buf(16);
                W32(nd, first), W32(nd + 8, Rand());
                first = nd;
            }
            const uint32_t where = Buf(16), prev = Buf(16), nd = Buf(16);
            W32(where + 4, prev), W32(nd + 4, prev);
            g_force = true, g_force_eax = nd;
            Frame(c, live, {where, first, last, Rand()});
            c.ecx = Buf(16);
            if (v == 0) DT_CASE(c, base, 0017E210);
            else DT_CASE(c, base, 0017F910);
        }
        g_force = false;
    }
}

DT_FN(0007AD80) DT_FN(0007BED0) DT_FN(0007BFF0) DT_FN(0007AF20)

namespace a2_r15 {
// a skip list at list (+0x08 the head, +0x0C the top level top): n nodes of random levels 0..top, sorted by their
// keys (eight words at koff in each key object, words of 0-2 so that keys share beginnings); the key objects
// returned in order
inline std::vector<uint32_t> MakeSkipList(uint32_t list, uint32_t n, uint32_t top, uint32_t koff) {
    using namespace dt;
    std::vector<std::vector<uint32_t>> keys;
    std::set<std::vector<uint32_t>> seen;
    while (keys.size() < n) {
        std::vector<uint32_t> k(8);
        for (auto& w : k) w = Rand() % 3;
        if (seen.insert(k).second) keys.push_back(k);
    }
    std::sort(keys.begin(), keys.end());
    const uint32_t head = Buf(4 + 4 * 16, true);
    std::vector<uint32_t> last(16, head), objs;
    for (const auto& k : keys) {
        const uint32_t obj = Buf(koff + 0x20);
        for (int i = 0; i < 8; i++) W32(obj + koff + 4 * i, k[i]);
        uint32_t lv = 0;
        while (lv < top && Rand() % 2) lv++;
        const uint32_t nd = Buf(4 + 4 * 16, true);
        W32(nd, obj);
        for (uint32_t i = 0; i <= lv; i++) W32(last[i] + 4 + 4 * i, nd), last[i] = nd;
        objs.push_back(obj);
    }
    W32(list + 8, head), W32(list + 0xC, top);
    return objs;
}
}  // namespace a2_r15

DT_SUITE(a2_r15_skip) {
    using namespace dt;
    X86Context c;
    // the key searched for: a node's own key object, a copy of one (equal key, another object), or a new key
    const auto Key = [&](const std::vector<uint32_t>& objs, uint32_t koff) {
        const uint32_t r = Rand() % 3;
        if (r == 0 && !objs.empty()) return objs[Rand() % objs.size()];
        const uint32_t k = Buf(koff + 0x20);
        if (r == 1 && !objs.empty()) {
            const uint32_t o = objs[Rand() % objs.size()];
            for (int i = 0; i < 8; i++) W32(k + koff + 4 * i, R32(o + koff + 4 * i));
        } else {
            for (int i = 0; i < 8; i++) W32(k + koff + 4 * i, Rand() % 3);
        }
        return k;
    };
    for (int k = 0; k < 150; k++) {
        const uint32_t koffs[3] = {0, 0x10, 0x08};
        for (int v = 0; v < 4; v++) {
            Reset();
            g_force = false;
            const uint32_t koff = v == 3 ? 0 : koffs[v];
            const uint32_t list = Buf(0x20), top = Rand() % 5;
            const auto objs = a2_r15::MakeSkipList(v == 3 ? list + 4 : list, Rand() % 12, top, koff);
            const uint32_t key = Key(objs, koff);
            Frame(c, live, {key});
            c.ecx = list;
            if (v < 3 && Rand() % 8 == 0) W32(list + 8, 0);  // no head: nothing to remove
            if (v == 0) DT_CASE(c, base, 0007AD80);
            if (v == 1) DT_CASE(c, base, 0007BED0);
            if (v == 2) DT_CASE(c, base, 0007BFF0);
            if (v == 3) {
                // Add: the random level (0x64040) and the new node (Mem_AlignedAlloc), in the order called
                const uint32_t nd = Buf(4 + 4 * 16, true);
                g_seq = {Rand() % (top + 3), nd};
                DT_CASE(c, base, 0007AF20);
            }
        }
    }
}

DT_FN(00093C70) DT_FN(00093DC0)

namespace a2_r15 {
// a string map at map (+0 the end node, its key all 0xFFFFFFFF; +4 the head; +0x10 the top level): n nodes of
// random levels 0..top sorted by their keys (eight words of 0-2), counts 1-3, values random; the nodes returned
inline std::vector<uint32_t> MakeStrMap(uint32_t map, uint32_t n, uint32_t top) {
    using namespace dt;
    std::vector<std::vector<uint32_t>> keys;
    std::set<std::vector<uint32_t>> seen;
    while (keys.size() < n) {
        std::vector<uint32_t> k(8);
        for (auto& w : k) w = Rand() % 3;
        if (seen.insert(k).second) keys.push_back(k);
    }
    std::sort(keys.begin(), keys.end());
    const uint32_t nil = Buf(0x28 + 4 * 16, true), head = Buf(0x28 + 4 * 16, true);
    for (int i = 0; i < 8; i++) W32(nil + 4 * i, 0xFFFFFFFFu);
    std::vector<uint32_t> last(16, head), nodes;
    for (const auto& k : keys) {
        const uint32_t nd = Buf(0x28 + 4 * 16, true);
        for (int i = 0; i < 8; i++) W32(nd + 4 * i, k[i]);
        W32(nd + 0x20, Rand()), W32(nd + 0x24, 1 + Rand() % 3);
        uint32_t lv = 0;
        while (lv < top && Rand() % 2) lv++;
        for (uint32_t i = 0; i <= lv; i++) W32(last[i] + 0x28 + 4 * i, nd), last[i] = nd;
        nodes.push_back(nd);
    }
    for (uint32_t i = 0; i < 16; i++) W32(last[i] + 0x28 + 4 * i, nil);
    W32(map, nil), W32(map + 4, head), W32(map + 0x10, top);
    return nodes;
}
}  // namespace a2_r15

DT_SUITE(a2_r15_strmap) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 200; k++) {
        for (int v = 0; v < 2; v++) {
            Reset();
            g_force = false;
            const uint32_t map = Buf(0x20), top = Rand() % 5;
            const auto nodes = a2_r15::MakeStrMap(map, Rand() % 12, top);
            const uint32_t key = Buf(0x20);
            if (!nodes.empty() && Rand() % 2) {
                const uint32_t o = nodes[Rand() % nodes.size()];
                for (int i = 0; i < 8; i++) W32(key + 4 * i, R32(o + 4 * i));
            } else {
                for (int i = 0; i < 8; i++) W32(key + 4 * i, Rand() % 3);
            }
            if (v == 0) {
                // FindOrAdd: the random level (0x93C30) and the new node (Mem_AlignedAlloc), in the order called
                g_seq = {Rand() % (top + 3), Buf(0x28 + 4 * 16, true)};
                Frame(c, live, {key, Rand()});
                c.ecx = map;
                DT_CASE(c, base, 00093C70);
            } else {
                Frame(c, live, {key});
                c.ecx = map;
                DT_CASE(c, base, 00093DC0);
            }
        }
    }
}

DT_FN(00083720)

DT_SUITE(a2_r15_nal) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 300; k++) {
        Reset();
        g_force = false;
        // the state: [0] an object whose +0x54 is the bit mask, [1] the anim (+0x24 the first channel's number,
        // +0x28 the channel count), [2] and [3] the two cursors
        const uint32_t st = Buf(16), owner = Buf(0x60), mask = Buf(0x40), anim = Buf(0x30);
        const uint32_t cur1 = Buf(4), cur2 = Buf(4), bits = Buf(4);
        W32(owner + 0x54, mask);
        W32(anim + 0x24, Rand() % 40), W32(anim + 0x28, Rand() % 5 ? Rand() % 7 : 0);
        W32(cur1, Rand() % 0x100), W32(cur2, Rand() % 0x100), W32(bits, Rand() % 0x100);
        W32(st, owner), W32(st + 4, anim), W32(st + 8, cur1), W32(st + 12, cur2);
        // the slots of every channel number the anim can reach: -1 or an offset into out and src
        const uint32_t slots = Buf(4 * 64);
        for (int i = 0; i < 64; i++) W32(slots + 4 * i, Rand() % 3 ? 0x50 * (Rand() % 6) : 0xFFFFFFFFu);
        const uint32_t out = Buf(0x400), src = Buf(0x400);
        Frame(c, live, {st, out, bits, src, slots});
        DT_CASE(c, base, 00083720);
    }
}

DT_FN(000B60B0)

DT_SUITE(a2_r15_tree) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 400; k++) {
        Reset();
        g_force = false;
        // a search tree of n nodes (+0 left, +4 right, +8 balance -1..1, +0xC and +0x10 the pair, small words so
        // that pairs share their first word), built by plain inserts
        const uint32_t n = Rand() % 10;
        uint32_t root = 0;
        for (uint32_t i = 0; i < n; i++) {
            const uint32_t a = Rand() % 4, b = Rand() % 4;
            uint32_t at = 0, p = root;
            bool dup = false;
            while (p) {
                const uint32_t pa = R32(p + 0xC), pb = R32(p + 0x10);
                if (pa == a && pb == b) { dup = true; break; }
                at = (a < pa || (a == pa && b < pb)) ? p : p + 4;
                p = R32(at);
            }
            if (dup) continue;
            const uint32_t nd = Buf(0x14, true);
            W32(nd + 8, Rand() % 3 - 1), W32(nd + 0xC, a), W32(nd + 0x10, b);
            if (at) W32(at, nd);
            else root = nd;
        }
        const uint32_t self = Buf(0x20), pair = Buf(8), link = Buf(4);
        W32(pair, Rand() % 4), W32(pair + 4, Rand() % 4);
        W32(self + 0x10, pair), W32(link, root);
        Frame(c, live, {link});
        c.ecx = self;
        DT_CASE(c, base, 000B60B0);
    }
}

DT_FN(00075AC0)

DT_SUITE(a2_r15_blend) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 200; k++) {
        // nglSetBlendMode: modes 0-8 and past the table, the same mode and arg as the state's or not
        Soup(), SoupFrame(c, live), g_force = false;
        const uint32_t mode = Rand() % 11, arg = Rand() % 3;
        W32(c.esp + 4, mode), W32(c.esp + 8, arg);
        c.ecx = g_soup + 0x100 * (Rand() % 16);
        if (Rand() % 3 == 0) W32(c.ecx + 0xE8, mode), W32(c.ecx + 0xEC, arg);
        DT_CASE(c, base, 00075AC0);
    }
}
