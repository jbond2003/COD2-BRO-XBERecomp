// made-up cases for the functions of agent 1, round 14 (src/decomp/*: blocks "a1 round 14"): the hash maps' copy
// from another map, on small valid maps built by hand. A map: +4 its list (+8 the list's head node; a node's next at
// +0, its previous at +4, the list circular through the head), +0x14/+0x18 its bucket vector (begin, end), each bucket
// a node of the list (or the head, the end) in list order. The copy's own list (which the list copy stand-in leaves
// as it is) as long as the other's and its bucket vector the same length, as the resize and list copy leave them.

DT_FN(0017E460) DT_FN(0017E570) DT_FN(0017F750) DT_FN(001800F0) DT_FN(00180200)

namespace {
// a circular list of n nodes through a head; the nodes in order, the head last
inline std::vector<uint32_t> List14(uint32_t n) {
    using namespace dt;
    std::vector<uint32_t> v;
    for (uint32_t i = 0; i <= n; i++) v.push_back(Buf(0x20));
    for (uint32_t i = 0; i <= n; i++) {
        const uint32_t cur = v[i], prev = v[(i + n) % (n + 1)];
        W32(prev, cur), W32(cur + 4, prev);
    }
    // the head first in the list: the head's next the first node
    std::vector<uint32_t> out(v.begin() + 1, v.end());
    out.push_back(v[0]);
    return out;
}
inline void Copy14(X86Context& c, const X86Context& live) {
    using namespace dt;
    Reset();
    const uint32_t n = Rand() % 5, m = Rand() % 6;
    const std::vector<uint32_t> ol = List14(n), tl = List14(n);
    const uint32_t other = Buf(0x40), self = Buf(0x40);
    W32(other + 8, ol[n]), W32(self + 8, tl[n]);
    // the other's buckets: list positions (0 to n, n the head) in order
    std::vector<uint32_t> pos;
    for (uint32_t i = 0; i < m; i++) pos.push_back(Rand() % (n + 1));
    for (uint32_t i = 1; i < m; i++)
        for (uint32_t j = i; j > 0 && pos[j - 1] > pos[j]; j--) std::swap(pos[j - 1], pos[j]);
    const uint32_t ob = Buf(4 * m + 4), sb = Buf(4 * m + 4);
    for (uint32_t i = 0; i < m; i++) W32(ob + 4 * i, ol[pos[i]]);
    W32(other + 0x14, m ? ob : 0), W32(other + 0x18, m ? ob + 4 * m : 0);
    W32(self + 0x14, m ? sb : 0), W32(self + 0x18, m ? sb + 4 * m : 0);
    Frame(c, live, {other});
    c.ecx = self;
}
}  // namespace

DT_SUITE(a1_r14) {
    using namespace dt;
    g_rng = 0x9E3779B97F4A7C15ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {
        Copy14(c, live), DT_CASE(c, base, 0017E460);
        Copy14(c, live), DT_CASE(c, base, 0017E570);
        Copy14(c, live), DT_CASE(c, base, 0017F750);
        Copy14(c, live), DT_CASE(c, base, 001800F0);
        Copy14(c, live), DT_CASE(c, base, 00180200);
    }
}
