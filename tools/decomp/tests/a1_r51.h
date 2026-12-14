// made-up cases for the functions of agent 1, round 51 (src/decomp/script/kassrine_a1_r51.cpp): each function gets the
// cases of its PROLOGUE or ORAN twin (rounds 38-48), with the twin's globals, keys and slots moved to the kassrine function's own.

DT_FN(00531240) DT_FN(00531250) DT_FN(00531560) DT_FN(00531570) DT_FN(00531580) DT_FN(00531630) DT_FN(00531640)
DT_FN(00531650) DT_FN(00537580) DT_FN(005375D0) DT_FN(00537600) DT_FN(00537640) DT_FN(00537690) DT_FN(005376E0)
DT_FN(00537730) DT_FN(00537780) DT_FN(005377D0) DT_FN(00537820) DT_FN(00537870) DT_FN(005378C0) DT_FN(00554370)
DT_FN(005545F0) DT_FN(005630C0) DT_FN(00564DF0) DT_FN(00564E10) DT_FN(00564E30) DT_FN(00564F00) DT_FN(00564F70)
DT_FN(00565160) DT_FN(00565210) DT_FN(00565250) DT_FN(005652E0) DT_FN(00565340) DT_FN(005653A0) DT_FN(00565410)
DT_FN(005654A0) DT_FN(00565530) DT_FN(005655D0) DT_FN(00565660) DT_FN(005656F0) DT_FN(00565750) DT_FN(005657A0)
DT_FN(005657B0) DT_FN(005657D0) DT_FN(005657F0) DT_FN(00565840) DT_FN(00565860) DT_FN(00565880) DT_FN(00565970)
DT_FN(00565B10) DT_FN(00565C00) DT_FN(00565CA0) DT_FN(00565DF0) DT_FN(00565E40) DT_FN(00565EC0) DT_FN(00565F70)
DT_FN(00566020) DT_FN(005660D0) DT_FN(00566180) DT_FN(00566230) DT_FN(005662E0) DT_FN(00566390) DT_FN(00566440)
DT_FN(00566500) DT_FN(005665A0) DT_FN(005665E0) DT_FN(00566610) DT_FN(00566660) DT_FN(00566690) DT_FN(005666D0)
DT_FN(00566700) DT_FN(005667C0) DT_FN(00566860) DT_FN(005668A0) DT_FN(005668D0) DT_FN(00566920) DT_FN(00566950)
DT_FN(00566990) DT_FN(005669C0) DT_FN(00566A70) DT_FN(00566B20) DT_FN(00566BD0)

DT_SUITE(a1_r51) {
    using namespace dt;
    g_rng = 0xA1510051ull;  // the same cases whatever suites ran before
    X86Context c;
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    (void)kStand, (void)soup;
    for (int k = 0; k < 30; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00531240);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00531250);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00531560);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00531570);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00531580);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00531630);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00531640);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00531650);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00537580);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005375D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00537600);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00537640);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00537690);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005376E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00537730);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00537780);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005377D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00537820);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00537870);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005378C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00554370);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921E04, 4);
            W32(0x921E04, soup());
            Keep g1(0x921E08, 4);
            W32(0x921E08, soup());
            Keep g2(0x921E0C, 4);
            W32(0x921E0C, soup());
            Keep g3(0x921E10, 4);
            W32(0x921E10, soup());
            Keep g4(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g5(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g6(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g7(0x922EFC, 4);
            W32(0x922EFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t g : {0x921E0Cu, 0x921E10u}) { const uint32_t o = g_soup + 0x3F00 + (g & 4) * 2, v = o + 0x10; W32(v, kStand); W32(o, v); W32(g, Pick({0u, o})); }
            DT_CASE(c, base, 005545F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921E04, 4);
            W32(0x921E04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 005630C0);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 00564DF0);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 00564E10);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 00564E30);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00564F00);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00564F70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 8, soup());
            W32(c.esp + 0xC, soup());
            W32(c.esp + 0x14, soup());
            DT_CASE(c, base, 00565160);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 00565210);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00565250);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 005652E0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00565340);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 005653A0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00565410);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 005654A0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00565530);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 005655D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00565660);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 005656F0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00565750);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005657A0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 005657B0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 005657D0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005657F0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00565840);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00565860);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00565880);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00565970);
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 00565B10);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00565C00);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00565CA0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00565DF0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00565E40);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E24, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E24, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00565EC0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E28, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E28, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00565F70);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E2C, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E2C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00566020);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E30, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E30, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005660D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E34, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E34, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00566180);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E38, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E38, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00566230);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E3C, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E3C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005662E0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E40, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E40, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00566390);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E24, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E24, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00566440);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E24, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E24, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00566500);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005665A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005665E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00566610);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00566660);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00566690);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005666D0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E34, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E34, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00566700);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E34, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E34, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 005667C0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00566860);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005668A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005668D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00566920);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00566950);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00566990);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E44, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E44, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005669C0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E48, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E48, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00566A70);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E4C, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E4C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00566B20);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E14, 4);
            Keep g1(0x921E50, 4);
            W32(0x921E14, Rand() % 8);
            W32(0x921E50, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00566BD0);
        }
    }
}
