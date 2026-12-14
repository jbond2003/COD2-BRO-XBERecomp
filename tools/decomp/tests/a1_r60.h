// made-up cases for the functions of agent 1, round 60 (src/decomp/script/drageeth_a1_r60.cpp): each function gets the
// cases of its PROLOGUE or ORAN twin (rounds 38-48), with the twin's globals, keys and slots moved to the drageeth function's own.

DT_FN(0078F800) DT_FN(0078F810) DT_FN(0078F820) DT_FN(0078F830) DT_FN(0078F840) DT_FN(0078F8F0) DT_FN(0078F900)
DT_FN(0078F910) DT_FN(00791210) DT_FN(00792730) DT_FN(00792780) DT_FN(007927D0) DT_FN(00792820) DT_FN(00792870)
DT_FN(007928A0) DT_FN(007928F0) DT_FN(00792940) DT_FN(00792990) DT_FN(00794E80) DT_FN(00794F20) DT_FN(00794F80)
DT_FN(007965C0) DT_FN(00797FF0) DT_FN(00798020) DT_FN(00798090) DT_FN(0079C310) DT_FN(0079C9B0) DT_FN(0079DB70)
DT_FN(0079DBD0) DT_FN(0079DFB0) DT_FN(007A1D50) DT_FN(007A6FB0) DT_FN(007A72B0) DT_FN(007A8ED0) DT_FN(007A8F80)
DT_FN(007A9030) DT_FN(007A90E0) DT_FN(007A9190) DT_FN(007A9240) DT_FN(007A92F0) DT_FN(007A93A0) DT_FN(007A9450)
DT_FN(007A9510) DT_FN(007A95B0) DT_FN(007A95F0) DT_FN(007A9620) DT_FN(007A9670) DT_FN(007A96A0) DT_FN(007A96E0)
DT_FN(007A9710) DT_FN(007A97D0) DT_FN(007A9870) DT_FN(007A98B0) DT_FN(007A98E0) DT_FN(007A9930) DT_FN(007A9960)
DT_FN(007A99A0) DT_FN(007A99D0) DT_FN(007A9A80) DT_FN(007A9B30) DT_FN(007A9BE0)

DT_SUITE(a1_r60) {
    using namespace dt;
    g_rng = 0xA1600060ull;  // the same cases whatever suites ran before
    X86Context c;
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    (void)kStand, (void)soup;
    for (int k = 0; k < 30; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F800);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F810);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F820);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F830);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F840);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F8F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F900);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F910);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92250C, 4);
            W32(0x92250C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00791210);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00792730);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00792780);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007927D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00792820);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00792870);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007928A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007928F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00792940);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00792990);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 00794E80);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00794F20);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00794F80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007965C0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00797FF0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00798020);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00798090);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0079C310);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079C9B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079DB70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079DBD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079DFB0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A1D50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A6FB0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            Keep g1(0x9220DC, 4);
            W32(0x9220DC, soup());
            Keep g2(0x9220E0, 4);
            W32(0x9220E0, soup());
            Keep g3(0x9220E4, 4);
            W32(0x9220E4, soup());
            Keep g4(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g5(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g6(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g7(0x922EFC, 4);
            W32(0x922EFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t g : {0x9220E0u, 0x9220E4u}) { const uint32_t o = g_soup + 0x3F00 + (g & 4) * 2, v = o + 0x10; W32(v, kStand); W32(o, v); W32(g, Pick({0u, o})); }
            DT_CASE(c, base, 007A72B0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x9220F0, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x9220F0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 007A8ED0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x9220F4, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x9220F4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 007A8F80);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x9220F8, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x9220F8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 007A9030);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x9220FC, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x9220FC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 007A90E0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x922100, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x922100, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 007A9190);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x922104, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x922104, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 007A9240);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x922108, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x922108, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 007A92F0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x92210C, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x92210C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 007A93A0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x9220F0, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x9220F0, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 007A9450);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x9220F0, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x9220F0, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 007A9510);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A95B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A95F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A9620);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A9670);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A96A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A96E0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x922100, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x922100, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 007A9710);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x922100, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x922100, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 007A97D0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A9870);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A98B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A98E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A9930);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A9960);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007A99A0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x922110, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x922110, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 007A99D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x922114, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x922114, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 007A9A80);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x922118, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x922118, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 007A9B30);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x9220E8, 4);
            Keep g1(0x92211C, 4);
            W32(0x9220E8, Rand() % 8);
            W32(0x92211C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 007A9BE0);
        }
    }
}
