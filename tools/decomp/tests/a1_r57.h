// made-up cases for the functions of agent 1, round 57 (src/decomp/script/mons1_a1_r57.cpp): each function gets the
// cases of its PROLOGUE or ORAN twin (rounds 38-48), with the twin's globals, keys and slots moved to the mons1 function's own.

DT_FN(006D2D00) DT_FN(006D2D10) DT_FN(006D2D20) DT_FN(006D2D30) DT_FN(006D2D40) DT_FN(006D2F40) DT_FN(006D2F50)
DT_FN(006D6BD0) DT_FN(006D6BE0) DT_FN(006D80F0) DT_FN(006D9CC0) DT_FN(006D9E80) DT_FN(006D9E90) DT_FN(006DA140)
DT_FN(006DA170) DT_FN(006DA180) DT_FN(006DA1E0) DT_FN(006DB020) DT_FN(006DF9C0) DT_FN(006DFA00) DT_FN(006DFB60)
DT_FN(006DFBA0) DT_FN(006DFC00) DT_FN(006DFC30) DT_FN(006DFC80) DT_FN(006DFDD0) DT_FN(006DFE20) DT_FN(006DFE80)
DT_FN(006DFEB0) DT_FN(006DFF90) DT_FN(006DFFE0) DT_FN(006E0040) DT_FN(006E0070) DT_FN(006E00B0) DT_FN(006E00E0)
DT_FN(006E0120) DT_FN(006E0170) DT_FN(006E0240) DT_FN(006E02D0) DT_FN(006E0320) DT_FN(006E0370) DT_FN(006E03B0)
DT_FN(006E0410) DT_FN(006E04A0) DT_FN(006E04F0) DT_FN(006E0550) DT_FN(006E05D0) DT_FN(006E0600) DT_FN(006E0640)
DT_FN(006E06A0) DT_FN(006E06D0) DT_FN(006E0720) DT_FN(006E0780) DT_FN(006E07B0) DT_FN(006E07F0) DT_FN(006E0840)
DT_FN(006E08C0) DT_FN(006EEFF0) DT_FN(006F31C0) DT_FN(006F31F0) DT_FN(006F3220) DT_FN(006F3290) DT_FN(006F32C0)
DT_FN(00702690) DT_FN(00721CB0) DT_FN(007245A0) DT_FN(0073A160) DT_FN(0073A180) DT_FN(0073A730) DT_FN(0073A840)
DT_FN(0073A940) DT_FN(0073A9E0) DT_FN(0073AB20) DT_FN(0073ABB0) DT_FN(0073ACE0) DT_FN(0073AD80) DT_FN(0073AE10)
DT_FN(0073AF40) DT_FN(0073B060) DT_FN(0073B100) DT_FN(0073B170) DT_FN(0073B200) DT_FN(0073B260) DT_FN(0073B2D0)
DT_FN(0073B2F0) DT_FN(0073B380) DT_FN(0073B3D0) DT_FN(0073B450) DT_FN(0073B470) DT_FN(0073B490) DT_FN(0073B4E0)
DT_FN(0073B530) DT_FN(0073B580) DT_FN(0073B5A0) DT_FN(0073B640) DT_FN(0073B6B0) DT_FN(0073B720) DT_FN(0073B790)
DT_FN(0073B7B0) DT_FN(0073B960) DT_FN(0073B9E0) DT_FN(0073BBD0) DT_FN(0073BC40) DT_FN(0073BC90) DT_FN(0073BCB0)
DT_FN(0073BE20) DT_FN(0073BE60) DT_FN(0073BEF0) DT_FN(0073BF80) DT_FN(0073C010) DT_FN(0073C0A0) DT_FN(0073C130)
DT_FN(0073C1C0) DT_FN(0073C270) DT_FN(0073C320) DT_FN(0073C3D0) DT_FN(0073C480) DT_FN(0073C530) DT_FN(0073C5E0)
DT_FN(0073C690) DT_FN(0073C740) DT_FN(0073C800) DT_FN(0073C8A0) DT_FN(0073C8E0) DT_FN(0073C910) DT_FN(0073C960)
DT_FN(0073C990) DT_FN(0073C9D0) DT_FN(0073CA00) DT_FN(0073CAC0) DT_FN(0073CB60) DT_FN(0073CBA0) DT_FN(0073CBD0)
DT_FN(0073CC20) DT_FN(0073CC50) DT_FN(0073CC90) DT_FN(0073CCC0) DT_FN(0073CD70) DT_FN(0073CE20) DT_FN(0073CED0)

DT_SUITE(a1_r57) {
    using namespace dt;
    g_rng = 0xA1570057ull;  // the same cases whatever suites ran before
    X86Context c;
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    (void)kStand, (void)soup;
    for (int k = 0; k < 30; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2D00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2D10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2D20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2D30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2D40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2F40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2F50);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922570, 4);
            W32(0x922570, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D6BD0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D6BE0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CB954, 4);
            W32(0x8CB954, soup());
            Keep g1(0x8CB93C, 4);
            W32(0x8CB93C, soup());
            Keep g2(0x8CB948, 4);
            W32(0x8CB948, soup());
            Keep g3(0x8CB960, 4);
            W32(0x8CB960, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.ecx = Pick({0x3D02BA6Au, 0x39402D4Eu, 0x8EE36DB4u, 0xCE6510D4u, Rand()});
            c.eax = Pick({0u, soup()});
            c.edx = Rand();
            Keep h0(0x8CB954, 4), h1(0x8CB948, 4), h2(0x8CB960, 4), h3(0x8CB93C, 4);
            DT_CASE(c, base, 006D80F0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D9CC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D9E80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D9E90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006DA140);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006DA170);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006DA180);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006DA1E0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92250C, 4);
            W32(0x92250C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006DB020);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006DF9C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006DFA00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006DFB60);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 006DFBA0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006DFC00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006DFC30);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 006DFC80);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006DFDD0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 006DFE20);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006DFE80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006DFEB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006DFF90);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 006DFFE0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E0040);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E0070);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E00B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E00E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E0120);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E0170);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E0240);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E02D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E0320);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E0370);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 006E03B0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E0410);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E04A0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 006E04F0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E0550);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E05D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E0600);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 006E0640);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E06A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E06D0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 006E0720);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E0780);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E07B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E07F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E0840);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006E08C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006EEFF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006F31C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006F31F0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 006F3220);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006F3290);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 006F32C0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00702690);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00721CB0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x921FE0, 4);
            W32(0x921FE0, soup());
            Keep g2(0x921FE4, 4);
            W32(0x921FE4, soup());
            Keep g3(0x921FE8, 4);
            W32(0x921FE8, soup());
            Keep g4(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g5(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g6(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g7(0x922EFC, 4);
            W32(0x922EFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t g : {0x921FE4u, 0x921FE8u}) { const uint32_t o = g_soup + 0x3F00 + (g & 4) * 2, v = o + 0x10; W32(v, kStand); W32(o, v); W32(g, Pick({0u, o})); }
            DT_CASE(c, base, 007245A0);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 0073A160);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 0073A180);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 0073A730);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 0073A840);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073A940);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073A9E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073AB20);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073ABB0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073ACE0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073AD80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073AE10);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073AF40);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073B060);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073B100);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073B170);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073B200);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0073B260);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0073B2D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0073B2F0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073B380);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0073B3D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0073B450);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0073B470);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073B490);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073B4E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073B530);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0073B580);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0073B5A0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0073B640);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0073B6B0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0073B720);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0073B790);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073B7B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073B960);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073B9E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073BBD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073BC40);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0073BC90);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 0073BCB0);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 0073BE20);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073BE60);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073BEF0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073BF80);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073C010);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073C0A0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0073C130);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x922000, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x922000, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0073C1C0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x922004, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x922004, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0073C270);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x922008, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x922008, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0073C320);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x92200C, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x92200C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0073C3D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x922010, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x922010, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0073C480);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x922014, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x922014, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0073C530);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x922018, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x922018, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0073C5E0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x92201C, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x92201C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0073C690);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x922000, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x922000, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 0073C740);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x922000, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x922000, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 0073C800);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073C8A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073C8E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073C910);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073C960);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073C990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073C9D0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x922010, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x922010, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 0073CA00);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x922010, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x922010, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 0073CAC0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073CB60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073CBA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073CBD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073CC20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073CC50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0073CC90);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x922020, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x922020, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0073CCC0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x922024, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x922024, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0073CD70);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x922028, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x922028, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0073CE20);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FEC, 4);
            Keep g1(0x92202C, 4);
            W32(0x921FEC, Rand() % 8);
            W32(0x92202C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0073CED0);
        }
    }
}
