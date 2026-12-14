// made-up cases for the functions of agent 1, round 54 (src/decomp/script/pianlupo_a1_r54.cpp): each function gets the
// cases of its PROLOGUE or ORAN twin (rounds 38-48), with the twin's globals, keys and slots moved to the pianlupo function's own.

DT_FN(00603E10) DT_FN(00607530) DT_FN(00607700) DT_FN(00608560) DT_FN(00608F10) DT_FN(00609CC0) DT_FN(00609E60)
DT_FN(00609E70) DT_FN(0060A100) DT_FN(0060A130) DT_FN(0060A140) DT_FN(0060A1A0) DT_FN(006121C0) DT_FN(00612200)
DT_FN(00612280) DT_FN(006122C0) DT_FN(00612310) DT_FN(006123F0) DT_FN(00612440) DT_FN(00612480) DT_FN(006124E0)
DT_FN(006125A0) DT_FN(006125F0) DT_FN(00612640) DT_FN(006126A0) DT_FN(00612730) DT_FN(006127C0) DT_FN(00612800)
DT_FN(006128A0) DT_FN(006128E0) DT_FN(00612920) DT_FN(00619B60) DT_FN(00627B10) DT_FN(00627B40) DT_FN(0062FBB0)
DT_FN(0062FBE0) DT_FN(0062FC10) DT_FN(0062FC80) DT_FN(006443D0) DT_FN(0065A090) DT_FN(0065BB30) DT_FN(0065FA70)
DT_FN(0065FB80) DT_FN(0065FF50) DT_FN(00660090) DT_FN(00660120) DT_FN(006601B0) DT_FN(00660240) DT_FN(00660320)
DT_FN(006603C0) DT_FN(00660450) DT_FN(006604B0) DT_FN(00660650) DT_FN(00660660) DT_FN(00660680) DT_FN(006606A0)
DT_FN(006606F0) DT_FN(00660710) DT_FN(00660760) DT_FN(006607D0) DT_FN(00660840) DT_FN(006608B0) DT_FN(006608D0)
DT_FN(006608E0) DT_FN(00660960) DT_FN(00660A50) DT_FN(00660D50) DT_FN(00660D70) DT_FN(00660DC0) DT_FN(00660FA0)
DT_FN(00661050) DT_FN(00661100) DT_FN(006611B0) DT_FN(00661260) DT_FN(00661310) DT_FN(006613C0) DT_FN(00661470)
DT_FN(00661520) DT_FN(006615E0) DT_FN(00661680) DT_FN(006616C0) DT_FN(006616F0) DT_FN(00661740) DT_FN(00661770)
DT_FN(006617B0) DT_FN(006617E0) DT_FN(006618A0) DT_FN(00661940) DT_FN(00661980) DT_FN(006619B0) DT_FN(00661A00)
DT_FN(00661A30) DT_FN(00661A70) DT_FN(00661AA0) DT_FN(00661B50) DT_FN(00661C00) DT_FN(00661CB0)

DT_SUITE(a1_r54) {
    using namespace dt;
    g_rng = 0xA1540054ull;  // the same cases whatever suites ran before
    X86Context c;
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    (void)kStand, (void)soup;
    for (int k = 0; k < 30; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00603E10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00607530);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00607700);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00608560);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C9E3C, 4);
            W32(0x8C9E3C, soup());
            Keep g1(0x8C9E18, 4);
            W32(0x8C9E18, soup());
            Keep g2(0x8C9E24, 4);
            W32(0x8C9E24, soup());
            Keep g3(0x8C9E30, 4);
            W32(0x8C9E30, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.ecx = Pick({0x3D02BA6Au, 0x39402D4Eu, 0x8EE36DB4u, 0xCE6510D4u, Rand()});
            c.eax = Pick({0u, soup()});
            c.edx = Rand();
            Keep h0(0x8C9E3C, 4), h1(0x8C9E24, 4), h2(0x8C9E30, 4), h3(0x8C9E18, 4);
            DT_CASE(c, base, 00608F10);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00609CC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00609E60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00609E70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0060A100);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0060A130);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0060A140);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0060A1A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006121C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00612200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00612280);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006122C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00612310);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006123F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00612440);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00612480);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006124E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006125A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006125F0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 00612640);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006126A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00612730);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006127C0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00612800);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006128A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006128E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00612920);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00619B60);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00627B10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00627B40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0062FBB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0062FBE0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 0062FC10);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0062FC80);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006443D0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0065A090);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            Keep g1(0x921F08, 4);
            W32(0x921F08, soup());
            Keep g2(0x921F0C, 4);
            W32(0x921F0C, soup());
            Keep g3(0x921F10, 4);
            W32(0x921F10, soup());
            Keep g4(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g5(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g6(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g7(0x922EFC, 4);
            W32(0x922EFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t g : {0x921F0Cu, 0x921F10u}) { const uint32_t o = g_soup + 0x3F00 + (g & 4) * 2, v = o + 0x10; W32(v, kStand); W32(o, v); W32(g, Pick({0u, o})); }
            DT_CASE(c, base, 0065BB30);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0065FA70);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 8, soup());
            W32(c.esp + 0xC, soup());
            W32(c.esp + 0x14, soup());
            DT_CASE(c, base, 0065FB80);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 0065FF50);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00660090);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00660120);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 006601B0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00660240);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00660320);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 006603C0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00660450);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 006604B0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00660650);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00660660);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00660680);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006606A0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 006606F0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00660710);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00660760);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 006607D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00660840);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 006608B0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006608D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006608E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00660960);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00660A50);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00660D50);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00660D70);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00660DC0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F1C, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F1C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00660FA0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F20, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F20, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00661050);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F24, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F24, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00661100);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F28, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F28, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006611B0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F2C, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F2C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00661260);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F30, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F30, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00661310);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F34, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F34, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006613C0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F38, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F38, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00661470);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F1C, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F1C, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00661520);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F1C, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F1C, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 006615E0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00661680);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006616C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006616F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00661740);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00661770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006617B0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F2C, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F2C, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 006617E0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F2C, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F2C, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 006618A0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00661940);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00661980);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006619B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00661A00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00661A30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00661A70);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F3C, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F3C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00661AA0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F40, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F40, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00661B50);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F44, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F44, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00661C00);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F14, 4);
            Keep g1(0x921F48, 4);
            W32(0x921F14, Rand() % 8);
            W32(0x921F48, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00661CB0);
        }
    }
}
