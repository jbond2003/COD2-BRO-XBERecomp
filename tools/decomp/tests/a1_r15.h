// made-up cases for the functions of agent 1, round 15 (src/decomp/*/*_a1_r15.cpp): the handle tables' full reports
// (a report callback that only returns; the bit iterator's stand-in never ends the walk, so the run is ended after a
// few calls), the std::map/set range erases (whole tree, empty range, a few steps of the walk), the subtree erase on
// a chain of left nodes, the font object's Release, the heap's default setup, Z_Malloc and mallopt with the heap
// globals kept, minizip's central directory search on a hand-made buffer, and generated cases for the rest (the
// shader draws, the other unzip functions).

DT_FN(00014DD0) DT_FN(0001B740) DT_FN(0001FA20) DT_FN(00020B80) DT_FN(00020FD0) DT_FN(000212B0) DT_FN(000227E0)
DT_FN(000299C0) DT_FN(0002BB20) DT_FN(00042740) DT_FN(00042CB0) DT_FN(00043160) DT_FN(00046560) DT_FN(000472E0)
DT_FN(00047B10) DT_FN(00048320) DT_FN(0004AD60) DT_FN(0004B560) DT_FN(0004BD00) DT_FN(0004C450) DT_FN(0004CBF0)
DT_FN(0004D610) DT_FN(0004E450) DT_FN(000511C0) DT_FN(00056C20) DT_FN(000572F0) DT_FN(00057470) DT_FN(000578F0)

namespace {
constexpr uint32_t kStandA1R15 = 0x0011D640;   // a stand-in that pops nothing (a cdecl callback)
constexpr uint32_t kStand4A1R15 = 0x003E7EF0;  // a stand-in that pops 4 (a stdcall method)

// a handle table of n bytes with its report callback at cb (none or the stand-in); the walk ended after a few calls
inline void Report15(X86Context& c, const X86Context& live, uint32_t n, uint32_t cb) {
    using namespace dt;
    Reset();
    const uint32_t t = Buf(n + 0x10);
    const bool on = Rand() % 4 != 0;
    W32(t + cb, on ? kStandA1R15 : 0);
    Frame(c, live, {});
    c.esi = t;
    if (on) g_end_after = 2 + Rand() % 8;
}

// a tree erase range: esi the tree, args out, first, last
inline void Range15(X86Context& c, const X86Context& live) {
    using namespace dt;
    Reset();
    const uint32_t tree = Buf(0x10), head = Buf(0x30), begin = Buf(0x30), other = Buf(0x30), out = Buf(8);
    W32(tree + 4, head), W32(head, begin);
    uint32_t first = begin, last = head;
    switch (Rand() % 4) {
        case 0: break;                                    // the whole tree
        case 1: first = last = Pick({begin, other}); break;  // an empty range
        case 2: last = other; break;                      // a walk to another node
        default: first = other; break;
    }
    Frame(c, live, {out, first, last});
    c.esi = tree;
    if (first != last && !(first == begin && last == head)) g_end_after = 2 + Rand() % 8;
}
}  // namespace

DT_SUITE(a1_r15) {
    using namespace dt;
    g_rng = 0xA1150015ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {
        Report15(c, live, 0x830, 0x820), DT_CASE(c, base, 00014DD0);
        Report15(c, live, 0x1048, 0x1040), DT_CASE(c, base, 0001FA20);
        Report15(c, live, 0x2AB0, 0x2AA8), DT_CASE(c, base, 000299C0);
        Range15(c, live), DT_CASE(c, base, 00020B80);
        Range15(c, live), DT_CASE(c, base, 00020FD0);
        Range15(c, live), DT_CASE(c, base, 000212B0);
        {  // a script string array: the pool's or the heap's block
            Reset();
            const uint32_t n = Rand() % 6;
            const uint32_t blk = Buf(4 * n + 4);
            g_seq = {Pick({0u, blk}), blk};
            Frame(c, live, {n, 0});
            DT_CASE(c, base, 0001B740);
        }
        {  // the subtree erase: a chain of left nodes ending in a nil node, their right links the nil node (the
           // function's calls of itself are not stood in)
            Reset();
            const uint32_t n = Rand() % 4;
            const uint32_t nil = Buf(0x30);
            W8(nil + 0x29, 1);
            uint32_t next = nil;
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t node = Buf(0x30);
                W32(node, next), W32(node + 8, nil), W8(node + 0x29, 0), W32(node + 0x24, Pick({15u, 16u, 40u}));
                next = node;
            }
            Frame(c, live, {next});
            c.ecx = Buf(0x10);
            DT_CASE(c, base, 000227E0);
        }
        {  // the font object's Release
            Reset();
            const uint32_t obj = Buf(8), data = Buf(0x70);
            W32(obj + 4, Pick({0u, data})), W32(data, Pick({1u, 1u, 2u, 3u})), W32(data + 0x58, kStand4A1R15);
            W32(data + 0x68, Pick({0u, Rand()}));
            Frame(c, live, {Pick({0u, obj, obj})});
            DT_CASE(c, base, 0002BB20);
        }
        {  // the heap globals kept for the heap's cases
            Keep heap(0x008FF4A0, 0x2700);
            {
                Reset();
                W32(0x00901AD8, Pick({0u, 0u, 1u}));
                for (int i = 0; i < 12; i++) g_seq.push_back(Pick({0x100000u, 0x200000u, 0xFFFFFFFFu, 0u, Rand()}));
                Frame(c, live, {});
                DT_CASE(c, base, 00042740);
            }
            {
                Reset();
                const uint32_t h = Pick({Buf(0x4A0), 0x008FF638u}), fb = Buf(0x4A0);
                W32(h + 0x488, Rand() % 0x10000), W32(h + 0x48C, Rand() % 0x10000), W32(h + 0x490, Pick({0u, fb}));
                W32(0x00901AE8, h), W32(0x00901AD8, Pick({0u, 1u, 1u})), W8(0x00901AEC, 0);
                W32(0x008FFABC, Pick({0u, 1u})), W32(0x008FF5A8, Rand() % 4);
                for (uint32_t i = 0; i < 4; i++) W32(0x008FF4A8 + 4 * i, Buf(0x4A0));
                const uint32_t blk = Buf(0x40) + 4;
                for (int i = 0; i < 8; i++) g_seq.push_back(Pick({0u, 0u, blk}));
                Frame(c, live, {Pick({0u, 1u + Rand() % 0x100})});
                DT_CASE(c, base, 00042CB0);
            }
            {
                Reset();
                g_seq = {Buf(0x460)};
                Frame(c, live, {Pick({0xFFFFFFFBu, 0xFFFFFFFCu, 0xFFFFFFFDu, 0xFFFFFFFEu, 0xFFFFFFFFu, 0u, 1u, 2u}),
                                Pick({0u, 1u, 5u, 10u, 80u, 81u, 0xFFFFFFFFu, Rand()})});
                DT_CASE(c, base, 00043160);
            }
        }
        {  // the instance list put in the scene, the frame arena and the scene globals kept
            Keep scene(0x00902500, 0x1900);
            Keep flags(0x00901E8C, 4);
            Reset();
            const uint32_t n = Rand() % 4, list = Buf(0x20), inst = Buf(0x80 * n + 0x80);
            W32(list + 0xC, Pick({n, n, 0xFFFFFFFFu})), W32(list + 0x10, inst);
            W32(0x009025A8, Buf(0x400)), W32(0x00902904, Rand() % 4), W32(0x00902914, Rand() % 32);
            W8(0x00901E8E, Pick({0u, 0u, 2u}));
            Frame(c, live, {});
            c.ecx = list;
            DT_CASE(c, base, 00046560);
        }
        {  // the central directory search: a file size, then each step's seek and read
            Reset();
            const uint32_t buf = Buf(0x404);
            if (Rand() % 2) {
                const uint32_t at = Rand() % 0x400;
                W8(buf + at, 0x50), W8(buf + at + 1, 0x4B), W8(buf + at + 2, 5), W8(buf + at + 3, 6);
            }
            g_seq = {Pick({0u, 0u, 0u, 1u}), Pick({0u, 3u, 4u, 5u, Rand() % 0x1400, 0x10000u + Rand() % 100}),
                     Pick({buf, buf, 0u})};
            for (int i = 0; i < 6; i++) g_seq.push_back(Pick({0u, 0u, 1u})), g_seq.push_back(Pick({1u, 1u, 0u}));
            Frame(c, live, {Rand()});
            DT_CASE(c, base, 00056C20);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000572F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00057470);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000578F0);
        {
            Keep scene(0x00902500, 0x1900);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 000472E0);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 00047B10);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 00048320);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 0004AD60);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 0004B560);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 0004BD00);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 0004C450);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 0004CBF0);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 0004D610);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 0004E450);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 000511C0);
        }
    }
}
