// made-up cases for the functions of agent 1, round 12 (src/decomp/*: blocks "a1 round 12"): the red-black tree
// node insert and erase on small valid trees built by hand (a head node, black, flagged nil, its parent the root and
// its left and right the leftmost and rightmost node; 0 to 5 nodes with correct links and colours, every empty child
// the head), so their balancing loops end. Black is 1 and red 0; the colour byte is at 0x28 (set<string> 0x2C,
// map<string,T> 0x64) and the nil flag right after it. The insert's new node is the allocator stand-in's first
// result. The string find on a short string of a and b, its memchr stand-in's results places in the string, then 0.

DT_FN(0001F950) DT_FN(000206E0) DT_FN(00020C00) DT_FN(00021050) DT_FN(00021670) DT_FN(00021B30) DT_FN(00022010)

namespace {
struct Tree12 {
    uint32_t tree = 0, head = 0;
    std::vector<uint32_t> nodes;
};
// a node: links to the head, the colour given, a short key string at +0xC (length 0 to 3, capacity 15)
inline uint32_t Node12(uint32_t head, uint32_t col, uint8_t colour) {
    using namespace dt;
    const uint32_t n = Buf(0x80, true);
    W32(n, head), W32(n + 4, head), W32(n + 8, head);
    W32(n + 0xC + 0x18, 15), W32(n + 0xC + 0x14, Rand() % 4);
    W8(n + col, colour), W8(n + col + 1, 0);
    return n;
}
// a valid tree of 0 to 5 nodes: the shapes (parent index, side 0 left / 1 right, colour), root black
inline Tree12 Build12(uint32_t col, uint32_t count) {
    using namespace dt;
    struct S { int parent, side; uint8_t colour; };
    static const std::vector<std::vector<S>> shapes = {
        {},
        {{-1, 0, 1}},
        {{-1, 0, 1}, {0, 0, 0}},
        {{-1, 0, 1}, {0, 1, 0}},
        {{-1, 0, 1}, {0, 0, 0}, {0, 1, 0}},
        {{-1, 0, 1}, {0, 0, 1}, {0, 1, 1}, {1, 0, 0}},
        {{-1, 0, 1}, {0, 0, 1}, {0, 1, 1}, {2, 1, 0}},
        {{-1, 0, 1}, {0, 0, 1}, {0, 1, 1}, {1, 1, 0}, {2, 0, 0}},
        {{-1, 0, 1}, {0, 0, 1}, {0, 1, 1}, {1, 0, 0}, {2, 1, 0}},
    };
    static const int first[] = {0, 1, 2, 4, 5, 7};
    static const int many[] = {1, 1, 2, 1, 2, 2};
    Tree12 t;
    t.head = Buf(0x80, true);
    W8(t.head + col, 1), W8(t.head + col + 1, 1);
    const auto& sh = shapes[first[count] + Rand() % many[count]];
    for (const S& s : sh) {
        const uint32_t n = Node12(t.head, col, s.colour);
        if (s.parent >= 0) {
            const uint32_t p = t.nodes[s.parent];
            W32(n + 4, p), W32(p + 4 * 2 * s.side, n);
        }
        t.nodes.push_back(n);
    }
    uint32_t root = t.nodes.empty() ? t.head : t.nodes[0], lm = root, rm = root;
    if (!t.nodes.empty()) {
        while (R32(lm) != t.head) lm = R32(lm);
        while (R32(rm + 8) != t.head) rm = R32(rm + 8);
    }
    W32(t.head, lm), W32(t.head + 4, root), W32(t.head + 8, rm);
    t.tree = Buf(0x10, true);
    W32(t.tree + 4, t.head), W32(t.tree + 8, uint32_t(t.nodes.size()));
    return t;
}
// insert: eax the parent (the head when the tree is empty), [esp+4] the result, [esp+8] whether on the left,
// [esp+0xC] the value (a short string); the new node from the allocator stand-in
inline void Insert12(X86Context& c, const X86Context& live, uint32_t col) {
    using namespace dt;
    Reset();
    const Tree12 t = Build12(col, Rand() % 6);
    uint32_t where = t.head, left = Rand() % 2;
    if (!t.nodes.empty()) {
        std::vector<std::pair<uint32_t, uint32_t>> free;
        for (uint32_t n : t.nodes)
            for (uint32_t s = 0; s < 2; s++)
                if (R32(n + 8 * s) == t.head) free.push_back({n, s});
        const auto& f = free[Rand() % free.size()];
        where = f.first, left = f.second == 0;
    }
    const uint32_t val = Buf(0x40, true);
    W32(val + 0x18, 15), W32(val + 0x14, Rand() % 4);
    Frame(c, live, {Buf(8, true), left, val});
    c.ecx = t.tree, c.eax = where;
    // the new node as the node maker leaves it (a stand-in in place of it leaves it so too): red, under the parent
    const uint32_t n = Node12(t.head, col, 0);
    W32(n + 4, where);
    g_seq = {n};
}
// erase: ecx the tree, [esp+4] the result, [esp+8] and [esp+0xC] the iterator (the tree, the node)
inline void Erase12(X86Context& c, const X86Context& live, uint32_t col) {
    using namespace dt;
    Reset();
    const Tree12 t = Build12(col, 1 + Rand() % 5);
    Frame(c, live, {Buf(8, true), t.tree, t.nodes[Rand() % t.nodes.size()]});
    c.ecx = t.tree;
}
}  // namespace

DT_SUITE(a1_r12) {
    using namespace dt;
    g_rng = 0x9E3779B97F4A7C15ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {
        Insert12(c, live, 0x28), DT_CASE(c, base, 000206E0);
        Insert12(c, live, 0x2C), DT_CASE(c, base, 00021050);
        Insert12(c, live, 0x64), DT_CASE(c, base, 00020C00);
        Erase12(c, live, 0x28), DT_CASE(c, base, 00022010);
        Erase12(c, live, 0x2C), DT_CASE(c, base, 00021B30);
        Erase12(c, live, 0x64), DT_CASE(c, base, 00021670);
        {
            // find: eax the position, the string, the characters and their count on the stack
            Reset();
            const uint32_t str = Buf(0x40, true), chars = Buf(0x10, true), len = Rand() % 12;
            W32(str + 0x18, 15), W32(str + 0x14, len);
            for (uint32_t i = 0; i < 12; i++) W8(str + 4 + i, Rand() % 2 ? 'a' : 'b');
            for (uint32_t i = 0; i < 4; i++) W8(chars + i, Rand() % 2 ? 'a' : 'b');
            Frame(c, live, {str, chars, Rand() % 4});
            c.eax = Rand() % 5;
            for (uint32_t i = 0, n = Rand() % 4; i < n; i++) g_seq.push_back(str + 4 + Rand() % 12);
            g_force = true, g_force_eax = 0;
            DT_CASE(c, base, 0001F950);
            g_force = false;
        }
    }
}
