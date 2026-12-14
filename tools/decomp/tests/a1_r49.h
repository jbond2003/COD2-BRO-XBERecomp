// made-up cases for the functions of agent 1, round 49 (src/decomp/script/tunisia_a1_r49.cpp): each function gets the
// cases of its PROLOGUE or ORAN twin (rounds 38-48), with the twin's globals, keys and slots moved to the tunisia function's own.

DT_FN(004B3D60) DT_FN(004B3EB0) DT_FN(004B3EC0) DT_FN(004B3ED0) DT_FN(004B3EE0) DT_FN(004B3FA0) DT_FN(004B3FB0)
DT_FN(004B3FC0) DT_FN(004B69E0) DT_FN(004BAA90) DT_FN(004BAAD0) DT_FN(004BAB20) DT_FN(004BAB80) DT_FN(004BACB0)
DT_FN(004BAD00) DT_FN(004BAD40) DT_FN(004BAD90) DT_FN(004BADF0) DT_FN(004BAE20) DT_FN(004BAE70) DT_FN(004BAED0)
DT_FN(004BAF20) DT_FN(004BAF70) DT_FN(004C7DC0) DT_FN(004C9B90) DT_FN(004C9BC0) DT_FN(004C9C30) DT_FN(004C9C60)
DT_FN(004C9C90) DT_FN(004DB630) DT_FN(004E71A0) DT_FN(004E7520) DT_FN(004E8A10) DT_FN(004E9420) DT_FN(004E9500)
DT_FN(004E9590) DT_FN(004E95F0) DT_FN(004E9710) DT_FN(004E9760) DT_FN(004E9780) DT_FN(004E9790) DT_FN(004E9890)
DT_FN(004E9AA0) DT_FN(004E9C30) DT_FN(004E9CE0) DT_FN(004E9D90) DT_FN(004E9E40) DT_FN(004E9EF0) DT_FN(004E9FA0)
DT_FN(004EA050) DT_FN(004EA100) DT_FN(004EA1B0) DT_FN(004EA270) DT_FN(004EA310) DT_FN(004EA350) DT_FN(004EA380)
DT_FN(004EA3D0) DT_FN(004EA400) DT_FN(004EA440) DT_FN(004EA470) DT_FN(004EA530) DT_FN(004EA5D0) DT_FN(004EA610)
DT_FN(004EA640) DT_FN(004EA690) DT_FN(004EA6C0) DT_FN(004EA700) DT_FN(004EA730) DT_FN(004EA7E0) DT_FN(004EA890)
DT_FN(004EA940)

DT_SUITE(a1_r49) {
    using namespace dt;
    g_rng = 0xA1490049ull;  // the same cases whatever suites ran before
    X86Context c;
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    (void)kStand, (void)soup;
    for (int k = 0; k < 30; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3D60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3EB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3EC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3ED0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922160, 4);
            W32(0x922160, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 4, Rand() % 20);
            DT_CASE(c, base, 004B3EE0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3FA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3FB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3FC0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92250C, 4);
            W32(0x92250C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004B69E0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004BAA90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004BAAD0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 004BAB20);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004BAB80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004BACB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004BAD00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004BAD40);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 004BAD90);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004BADF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004BAE20);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 004BAE70);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004BAED0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004BAF20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004BAF70);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(soup());
            DT_CASE(c, base, 004C7DC0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004C9B90);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 004C9BC0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004C9C30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004C9C60);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 004C9C90);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004DB630);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004E71A0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004E7520);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, soup());
            Keep g1(0x921D70, 4);
            W32(0x921D70, soup());
            Keep g2(0x921D74, 4);
            W32(0x921D74, soup());
            Keep g3(0x921D78, 4);
            W32(0x921D78, soup());
            Keep g4(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g5(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g6(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g7(0x922EFC, 4);
            W32(0x922EFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t g : {0x921D74u, 0x921D78u}) { const uint32_t o = g_soup + 0x3F00 + (g & 4) * 2, v = o + 0x10; W32(v, kStand); W32(o, v); W32(g, Pick({0u, o})); }
            DT_CASE(c, base, 004E8A10);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 004E9420);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004E9500);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004E9590);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004E95F0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004E9710);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 004E9760);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004E9780);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 004E9790);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 004E9890);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004E9AA0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921D8C, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921D8C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004E9C30);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921D90, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921D90, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004E9CE0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921D94, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921D94, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004E9D90);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921D98, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921D98, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004E9E40);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921D9C, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921D9C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004E9EF0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921DA0, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921DA0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004E9FA0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921DA4, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921DA4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004EA050);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921DA8, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921DA8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004EA100);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921D8C, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921D8C, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 004EA1B0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921D8C, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921D8C, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 004EA270);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004EA310);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004EA350);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004EA380);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004EA3D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004EA400);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004EA440);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921D9C, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921D9C, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 004EA470);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921D9C, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921D9C, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 004EA530);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004EA5D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004EA610);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004EA640);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004EA690);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004EA6C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004EA700);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921DAC, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921DAC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004EA730);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921DB0, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921DB0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004EA7E0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921DB4, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921DB4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004EA890);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D7C, 4);
            Keep g1(0x921DB8, 4);
            W32(0x921D7C, Rand() % 8);
            W32(0x921DB8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004EA940);
        }
    }
}
