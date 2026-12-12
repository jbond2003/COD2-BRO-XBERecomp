// made-up cases for the functions of agent 1, round 13 (src/decomp/*: blocks "a1 round 13"): the texture and mesh
// managers' pass-by-pass walks, built by hand: the manager (ecx) and its iterator have vtables of stand-ins that pop
// what each method takes; the stand-ins give the iterator first, then a short list of items, flags and counts, then
// 0 for every later call (so "is there more" ends the walk); 0 to 2 passes.

DT_FN(000253F0) DT_FN(00025570)

namespace {
inline void Walk13(X86Context& c, const X86Context& live) {
    using namespace dt;
    const uint32_t kPop0 = 0x0011D640, kPop4 = 0x001800F0, kPop12 = 0x0022B500;  // stand-ins popping 0, 4, 0xC
    Reset();
    const uint32_t mgr = Buf(0x20, true), mvt = Buf(0x40), it = Buf(0x20, true), ivt = Buf(0x40);
    for (uint32_t i = 0; i < 0x40; i += 4) W32(mvt + i, kPop0), W32(ivt + i, kPop0);
    W32(mvt + 0x20, kPop12), W32(ivt, kPop4);
    W32(mgr, mvt), W32(it, ivt);
    Frame(c, live, {Pick({0u, 1u}), Rand() % 4, Rand() % 3});
    c.ecx = mgr;
    g_seq = {it};
    for (uint32_t i = 0, n = Rand() % 12; i < n; i++) g_seq.push_back(Pick({0u, 1u, Rand() % 3, Buf(0x80)}));
    g_force = true, g_force_eax = 0;
}
}  // namespace

DT_SUITE(a1_r13) {
    using namespace dt;
    g_rng = 0x9E3779B97F4A7C15ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {
        Walk13(c, live), DT_CASE(c, base, 000253F0), g_force = false;
        Walk13(c, live), DT_CASE(c, base, 00025570), g_force = false;
    }
}
