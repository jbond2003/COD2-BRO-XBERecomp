// made-up cases for the functions of agent 1, round 58 (src/decomp/script/eiledorf_a1_r58.cpp): each function gets the
// cases of its PROLOGUE or ORAN twin (rounds 38-48), with the twin's globals, keys and slots moved to the eiledorf function's own.

DT_FN(0073D4C0) DT_FN(0073D4D0) DT_FN(0073D4E0) DT_FN(0073D580) DT_FN(0073D590) DT_FN(0073D5A0) DT_FN(00743A30)
DT_FN(00743A90) DT_FN(00743B70) DT_FN(0075E550) DT_FN(0075E5D0) DT_FN(0075EBD0) DT_FN(0075EC40) DT_FN(0075EC80)
DT_FN(0075ECA0) DT_FN(0075ED30) DT_FN(0075ED40) DT_FN(0075ED60) DT_FN(0075EDB0) DT_FN(0075EDD0) DT_FN(0075EE80)
DT_FN(0075EF30) DT_FN(0075EFE0) DT_FN(0075F090) DT_FN(0075F140) DT_FN(0075F1F0) DT_FN(0075F2A0) DT_FN(0075F350)
DT_FN(0075F410) DT_FN(0075F4B0) DT_FN(0075F4F0) DT_FN(0075F520) DT_FN(0075F570) DT_FN(0075F5A0) DT_FN(0075F5E0)
DT_FN(0075F610) DT_FN(0075F6D0) DT_FN(0075F770) DT_FN(0075F7B0) DT_FN(0075F7E0) DT_FN(0075F830) DT_FN(0075F860)
DT_FN(0075F8A0) DT_FN(0075F8D0) DT_FN(0075F980) DT_FN(0075FA30) DT_FN(0075FAE0)

DT_SUITE(a1_r58) {
    using namespace dt;
    g_rng = 0xA1580058ull;  // the same cases whatever suites ran before
    X86Context c;
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    (void)kStand, (void)soup;
    for (int k = 0; k < 30; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073D4C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073D4D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073D4E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073D580);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073D590);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073D5A0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00743A30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00743A90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00743B70);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075E550);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            Keep g1(0x922034, 4);
            W32(0x922034, soup());
            Keep g2(0x922038, 4);
            W32(0x922038, soup());
            Keep g3(0x92203C, 4);
            W32(0x92203C, soup());
            Keep g4(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g5(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g6(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g7(0x922EFC, 4);
            W32(0x922EFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t g : {0x922038u, 0x92203Cu}) { const uint32_t o = g_soup + 0x3F00 + (g & 4) * 2, v = o + 0x10; W32(v, kStand); W32(o, v); W32(g, Pick({0u, o})); }
            DT_CASE(c, base, 0075E5D0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075EBD0);
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 0075EC40);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 0075EC80);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0075ECA0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075ED30);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0075ED40);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075ED60);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0075EDB0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x922048, 4);
            W32(0x922040, Rand() % 8);
            W32(0x922048, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0075EDD0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x92204C, 4);
            W32(0x922040, Rand() % 8);
            W32(0x92204C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0075EE80);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x922050, 4);
            W32(0x922040, Rand() % 8);
            W32(0x922050, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0075EF30);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x922054, 4);
            W32(0x922040, Rand() % 8);
            W32(0x922054, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0075EFE0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x922058, 4);
            W32(0x922040, Rand() % 8);
            W32(0x922058, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0075F090);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x92205C, 4);
            W32(0x922040, Rand() % 8);
            W32(0x92205C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0075F140);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x922060, 4);
            W32(0x922040, Rand() % 8);
            W32(0x922060, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0075F1F0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x922064, 4);
            W32(0x922040, Rand() % 8);
            W32(0x922064, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0075F2A0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x922048, 4);
            W32(0x922040, Rand() % 8);
            W32(0x922048, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 0075F350);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x922048, 4);
            W32(0x922040, Rand() % 8);
            W32(0x922048, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 0075F410);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075F4B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075F4F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075F520);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075F570);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075F5A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075F5E0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x922058, 4);
            W32(0x922040, Rand() % 8);
            W32(0x922058, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 0075F610);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x922058, 4);
            W32(0x922040, Rand() % 8);
            W32(0x922058, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 0075F6D0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075F770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075F7B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075F7E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075F830);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075F860);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075F8A0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x922068, 4);
            W32(0x922040, Rand() % 8);
            W32(0x922068, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0075F8D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x92206C, 4);
            W32(0x922040, Rand() % 8);
            W32(0x92206C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0075F980);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x922070, 4);
            W32(0x922040, Rand() % 8);
            W32(0x922070, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0075FA30);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922040, 4);
            Keep g1(0x922074, 4);
            W32(0x922040, Rand() % 8);
            W32(0x922074, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0075FAE0);
        }
    }
}
