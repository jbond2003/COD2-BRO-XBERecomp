// made-up cases for the functions of agent 1, round 4 (src/decomp/*: blocks "a1 round 4"): generated cases (dt::Soup)
// for those without loops over counts they read or calls through pointers; the same with the script interface's
// slots a stand-in (0x922928, 0x92216C, 0x922170, 0x922214, 0x922B90, 0x9221A4, 0x922B20, 0x9221E0) and the path
// node field callback (0x8D20E8, also 0) for those that call through them; the soup with the counts made small for
// the loops.

DT_FN(00015F50) DT_FN(000161D0) DT_FN(00016310) DT_FN(000AEFA0) DT_FN(000B07A0) DT_FN(000B08C0) DT_FN(000B34A0) DT_FN(000B3730) DT_FN(000B3DC0) DT_FN(000B6780) DT_FN(000B7020) DT_FN(000B7810) DT_FN(000B7990) DT_FN(000B8D40) DT_FN(000B9620) DT_FN(000BA860) DT_FN(000BAB40) DT_FN(000BB360) DT_FN(000BBB90) DT_FN(000BF1B0) DT_FN(000BFC20) DT_FN(000BFE30) DT_FN(000C0080) DT_FN(000C0750) DT_FN(000C08B0) DT_FN(000C0A00) DT_FN(000C14D0) DT_FN(000C1610) DT_FN(000C1980) DT_FN(00123470) DT_FN(00124BE0) DT_FN(001319D0) DT_FN(00132020) DT_FN(001328C0) DT_FN(00134300) DT_FN(001366B0) DT_FN(0013A560) DT_FN(0014ED70) DT_FN(0015CE00) DT_FN(0015D650) DT_FN(0017AE80) DT_FN(0017AF10) DT_FN(0017B150) DT_FN(0017B1E0) DT_FN(0017B370) DT_FN(0017B4A0) DT_FN(0017B530) DT_FN(0017CC10) DT_FN(0017CCC0)

DT_SUITE(a1_r4) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000AEFA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B07A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B08C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B3DC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B6780);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B7020);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B7810);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B7990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B8D40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B9620);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BA860);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BBB90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BF1B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BFC20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BFE30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C0080);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C0750);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C08B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C0A00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C14D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C1610);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C1980);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00123470);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00124BE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001328C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001366B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0013A560);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0015D650);
    }
}

DT_SUITE(a1_r4_ptr) {
    using namespace dt;
    X86Context c;
    const uint32_t kStand = 0x0011D640;  // a stand-in (pops nothing)
    Keep slots(0x00922150, 0xE00), cb(0x008D20E8, 4);
    for (uint32_t a : {0x00922928u, 0x0092216Cu, 0x00922170u, 0x00922214u, 0x00922B90u, 0x009221A4u, 0x00922B20u, 0x009221E0u}) W32(a, kStand);
    const auto Ptrs = [] { g_seq = {Buf(0x100), Buf(0x100), Buf(0x100), Buf(0x100)}; };
    for (int k = 0; k < 60; k++) {
        W32(0x008D20E8, Rand() % 2 ? kStand : 0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00015F50);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 000161D0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00016310);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 001319D0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00132020);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 00134300);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0014ED70);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0015CE00);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0017AE80);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0017AF10);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0017B150);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0017B1E0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0017B370);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0017B4A0);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0017B530);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0017CC10);
        Soup(), Ptrs(), SoupFrame(c, live), DT_CASE(c, base, 0017CCC0);
    }
}

DT_SUITE(a1_r4_loops) {
    using namespace dt;
    X86Context c;
    const auto P = [] { return g_soup + ((Rand() % 0x3000) & ~3u); };  // a pointer into the soup's start
    const auto NS = [] { return Rand() % 8 ? Rand() % 6 : uint32_t(-int32_t(Rand() % 3)); };  // a count, sometimes below 0
    for (int k = 0; k < 60; k++) {
        // a ragdoll (esi) with three small lists (+0x58, +0x88, +0xE8), the slot table (+0x410, count +0x464) and the
        // body list (+0x28) the index (ebp) names
        Soup(), SoupFrame(c, live), c.ecx = P(), c.ebp = Rand() % 4;
        W32(c.ecx + 0x28, Buf(16)), W32(c.ecx + 0x5C, Rand() % 6), W32(c.ecx + 0x8C, Rand() % 6), W32(c.ecx + 0xEC, Rand() % 6);
        // the slot table's entries name other bodies (+0x44): a match is freed by 0xB3EF0, which shrinks the table,
        // and its stand-in does not, so the walk would not end
        {
            const uint32_t n = Rand() % 6;
            W32(c.ecx + 0x464, n);
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t e = Buf(0x50);
                W32(e + 0x44, c.ebp + 1 + Rand() % 3), W32(c.ecx + 0x410 + 4 * i, e);
            }
        }
        DT_CASE(c, base, 000B34A0);
        // the body list (+0x28, count +0x2C)
        Soup(), SoupFrame(c, live), c.ecx = P(), W32(c.ecx + 0x2C, Rand() % 6);
        DT_CASE(c, base, 000B3730);
        // a list of bodies and its count
        Soup(), SoupFrame(c, live), W32(c.esp + 8, NS());
        DT_CASE(c, base, 000BAB40);
        // a point list and its count
        Soup(), SoupFrame(c, live), W32(c.esp + 8, NS());
        DT_CASE(c, base, 000BB360);
    }
}
