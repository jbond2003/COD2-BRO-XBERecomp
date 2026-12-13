// made-up cases for the functions of agent 1, round 47 (src/decomp/script/oran_a1_r47.cpp): soup frames (ecx a
// pointer into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function
// (+4) pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes (the level object 0x921D04, the counts at 0x8C6228/0x8C622C, the id counter 0x921D24) kept and set
// to soup blocks or small values. The stand-ins answer 0 or a soup block (dt::g_seq), only soup blocks where the game
// uses the answer as a pointer; counts are kept small and arrays are soup blocks, so every write lands in the soup.

DT_FN(004663D0) DT_FN(00466420) DT_FN(004664D0) DT_FN(00466B60) DT_FN(00467060) DT_FN(00467080) DT_FN(004670B0)
DT_FN(00467E10) DT_FN(0046BA90) DT_FN(0046CF40) DT_FN(00472820) DT_FN(00472940) DT_FN(0047DC10) DT_FN(00481B50)
DT_FN(00481DC0) DT_FN(00481E00) DT_FN(00482000) DT_FN(00482070) DT_FN(00483440) DT_FN(00487D50) DT_FN(004897F0)
DT_FN(00489E80) DT_FN(0048AAC0) DT_FN(0048AAE0) DT_FN(0048ACE0) DT_FN(0048AD00) DT_FN(0048AD20) DT_FN(0048AD60)
DT_FN(0048AD90) DT_FN(0048E590) DT_FN(0048F580) DT_FN(00491330) DT_FN(00493860) DT_FN(0049F670) DT_FN(0049F6F0)
DT_FN(004A3440) DT_FN(004AFB70) DT_FN(004AFBE0) DT_FN(004AFC10) DT_FN(004AFC80) DT_FN(004AFCC0) DT_FN(004AFCF0)
DT_FN(004AFD20) DT_FN(004AFDE0) DT_FN(004B00A0) DT_FN(004B00D0) DT_FN(004B00F0) DT_FN(004B02D0) DT_FN(004B0340)
DT_FN(004B0380) DT_FN(004B03C0) DT_FN(004B0B70) DT_FN(004B12E0) DT_FN(004B1330) DT_FN(004B1610) DT_FN(004B1650)
DT_FN(004B1660) DT_FN(004B1780) DT_FN(004B17D0) DT_FN(004B1CF0) DT_FN(004B2B20)

DT_SUITE(a1_r47) {
    using namespace dt;
    g_rng = 0xA1470047ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921D24, 4);
            W32(0x921D24, soup());
            Keep g1(0x921D28, 4);
            W32(0x921D28, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W8(0x921D28, uint8_t(Rand() % 4));
            W32(0x921D24, Pick({8u, 9u, 14u, 15u, Rand()}));
            W32(c.esp + 4, soup());
            DT_CASE(c, base, 004663D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00466420);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004664D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922B94, 4);
            W32(0x922B94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00466B60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00467060);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(soup());
            DT_CASE(c, base, 00467080);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x8C62A0, 4);
            W32(0x8C62A0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 8, Pick({0u, 1u, 7u, 0x80000000u, Rand()}));
            DT_CASE(c, base, 004670B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00467E10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0046BA90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922828, 4);
            W32(0x922828, kStand);
            Keep s1(0x92282C, 4);
            W32(0x92282C, kStand);
            Keep s2(0x922830, 4);
            W32(0x922830, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0046CF40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(soup());
            W32(c.esp + 8, Pick({0xFFFFFFFFu, 0u, 3u, Rand()}));
            DT_CASE(c, base, 00472820);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_seq = {Pick({0u, soup()}), Pick({0u, soup()}), soup()};
            DT_CASE(c, base, 00472940);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0047DC10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00481B50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00481DC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00481E00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00482000);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00482070);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00483440);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00487D50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004897F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00489E80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0048AAC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0048AAE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0048ACE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0048AD00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0048AD20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C6228, 4);
            W32(0x8C6228, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(0x8C6228, Pick({0u, 1u, 3u, 5u, 0xFFFFFFFFu}));
            DT_CASE(c, base, 0048AD60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C622C, 4);
            W32(0x8C622C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(0x8C622C, Pick({0u, 1u, 3u, 5u, 0xFFFFFFFFu}));
            DT_CASE(c, base, 0048AD90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W8(R32(0x921D04) + 0x9D0, uint8_t(Pick({0u, 1u})));
            W8(R32(0x921D04) + 0x994, uint8_t(Pick({0u, 1u, (R32(0x922ED0) & 0xFFu), 7u})));
            DT_CASE(c, base, 0048E590);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(soup());
            DT_CASE(c, base, 0048F580);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00491330);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00493860);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0049F670);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0049F6F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004A3440);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t n = Rand() % 6, b = soup(); W32(c.ecx, b); W32(c.ecx + 8, n); W32(c.esp + 4, b + 4 * (Rand() % (n + 1))); }
            DT_CASE(c, base, 004AFB70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004AFBE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 8, soup());
            W32(c.esp + 0xC, soup());
            W32(c.esp + 0x14, soup());
            DT_CASE(c, base, 004AFC10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004AFC80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004AFCC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004AFCF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004AFD20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004AFDE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004B00A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004B00D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004B00F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004B02D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(soup());
            W32(c.esp + 4, Rand() % 6);
            DT_CASE(c, base, 004B0340);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(soup());
            W32(c.esp + 4, Rand() % 6);
            DT_CASE(c, base, 004B0380);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(soup());
            W32(c.esp + 4, Rand() % 6);
            DT_CASE(c, base, 004B03C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 0x1C, soup());
            W32(c.esp + 0x20, soup());
            DT_CASE(c, base, 004B0B70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(soup());
            DT_CASE(c, base, 004B12E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 0xC, soup());
            DT_CASE(c, base, 004B1330);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 4, Rand() % 8);
            W32(c.ecx + 8, Rand() % 8);
            DT_CASE(c, base, 004B1610);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004B1650);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 8, soup());
            DT_CASE(c, base, 004B1660);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(soup());
            W32(c.esp + 4, Rand() % 6);
            DT_CASE(c, base, 004B1780);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004B17D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 4, Rand() % 8);
            W32(c.ecx + 8, Rand() % 8);
            DT_CASE(c, base, 004B1CF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 4, soup());
            DT_CASE(c, base, 004B2B20);
        }
    }
}
