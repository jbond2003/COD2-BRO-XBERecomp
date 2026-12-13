// made-up cases for the functions of agent 1, round 37 (src/decomp/qcommon/qcommon_core_a1_r37.cpp): the block
// compare (lengths equal, different, negative; blocks equal, differing in a word or in the last bytes), the pool pop
// (an empty and a full free list, the peak below and above) and the empty entry.

DT_FN(00044220) DT_FN(00044710) DT_FN(000449A0)

DT_SUITE(a1_r37) {
    using namespace dt;
    g_rng = 0xA1370037ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {
        {  // the block compare
            Reset();
            const uint32_t n = Rand() % 20, a = Buf(0x20), b = Buf(0x20);
            for (uint32_t i = 0; i < 0x20; i += 4) W32(b + i, R32(a + i));
            if (Rand() % 2) W8(b + Rand() % 0x20, uint8_t(Rand()));
            Frame(c, live, {a, n, b, Pick({n, n, n + 1, 0xFFFFFFFFu})});
            DT_CASE(c, base, 00044220);
        }
        {  // the pool pop
            Reset();
            const uint32_t pool = Buf(0x30);
            W32(pool + 0x24, Pick({0u, Buf(8) + 4}));
            W32(pool + 4, 10 + Rand() % 10), W32(pool + 8, Rand() % 10), W32(pool + 0x14, Rand() % 20);
            Frame(c, live, {});
            c.ecx = pool;
            DT_CASE(c, base, 00044710);
        }
        Reset(), Frame(c, live, {}), DT_CASE(c, base, 000449A0);
    }
}
