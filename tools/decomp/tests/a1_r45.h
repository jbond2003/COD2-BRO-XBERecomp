// made-up cases for the functions of agent 1, round 45 (src/decomp/script/prologue_a1_r45.cpp): soup frames (ecx a
// pointer into the soup, stand-in answers with zeros among them), with every script interface slot the function calls
// (0x922xxx) kept and pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and
// the globals it reads or writes (the level object 0x921CBC, the player 0x921CD0, the level start's stores) kept and
// set to soup blocks (the level object sometimes none). The stand-ins answer 0, 1 or a soup block (dt::g_seq), so both
// ways of each test on an answer are taken.

DT_FN(0041BA60) DT_FN(0041CD70) DT_FN(0041F1A0) DT_FN(0041FCB0) DT_FN(004214A0) DT_FN(004230E0) DT_FN(004268C0)
DT_FN(00444270) DT_FN(004557E0) DT_FN(00458790)

DT_SUITE(a1_r45) {
    using namespace dt;
    g_rng = 0xA1450045ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222E4, 4);
            W32(0x9222E4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            DT_CASE(c, base, 0041BA60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x922444, 4);
            W32(0x922444, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x922548, 4);
            W32(0x922548, kStand);
            Keep s4(0x9228D0, 4);
            W32(0x9228D0, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            DT_CASE(c, base, 0041CD70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922820, 4);
            W32(0x922820, kStand);
            Keep s1(0x922824, 4);
            W32(0x922824, kStand);
            Keep s2(0x922828, 4);
            W32(0x922828, kStand);
            Keep g0(0x921CD0, 4);
            W32(0x921CD0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            DT_CASE(c, base, 0041F1A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Rand() % 4 ? soup() : 0);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            DT_CASE(c, base, 0041FCB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x922A28, 4);
            W32(0x922A28, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            DT_CASE(c, base, 004214A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9225C8, 4);
            W32(0x9225C8, kStand);
            Keep s2(0x9225F0, 4);
            W32(0x9225F0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            DT_CASE(c, base, 004230E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Rand() % 4 ? soup() : 0);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            DT_CASE(c, base, 004268C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            DT_CASE(c, base, 00444270);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Rand() % 4 ? soup() : 0);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            DT_CASE(c, base, 004557E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep s2(0x9229EC, 4);
            W32(0x9229EC, kStand);
            Keep s3(0x9229F0, 4);
            W32(0x9229F0, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Rand() % 4 ? soup() : 0);
            Keep g1(0x921CC0, 4);
            W32(0x921CC0, soup());
            Keep g2(0x921CC4, 4);
            W32(0x921CC4, soup());
            Keep g3(0x921CC8, 4);
            W32(0x921CC8, soup());
            Keep g4(0x921CD0, 4);
            W32(0x921CD0, soup());
            Keep g5(0x9229D8, 4);
            W32(0x9229D8, soup());
            Keep g6(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g7(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g8(0x922EEC, 4);
            W32(0x922EEC, soup());
            Keep g9(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g10(0x922EFC, 4);
            W32(0x922EFC, soup());
            Keep g11(0x9236DC, 4);
            W32(0x9236DC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            DT_CASE(c, base, 00458790);
        }
    }
}
