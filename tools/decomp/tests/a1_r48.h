// made-up cases for the functions of agent 1, round 48 (src/decomp/script/oran_a1_r48.cpp): soup frames (ecx a
// pointer into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function
// (+4) pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes (the level object 0x921D04, the level's owned objects 0x921D0C/0x921D10, the words a key picks) kept and set
// to soup blocks or small values. The stand-ins answer 0 or a soup block (dt::g_seq), only soup blocks where the game
// uses the answer as a pointer; counts are kept small and arrays are soup blocks, so every write lands in the soup.

DT_FN(00466EA0) DT_FN(00466F80) DT_FN(00468580) DT_FN(0046A1D0) DT_FN(0046A930) DT_FN(0046C020) DT_FN(0046CC60)
DT_FN(0046EAB0) DT_FN(0046EB30) DT_FN(0046EBF0) DT_FN(0046ECA0) DT_FN(0046ED60) DT_FN(004705B0) DT_FN(00472C30)
DT_FN(0047CF60) DT_FN(0047CFE0) DT_FN(0047D070) DT_FN(0047D7A0) DT_FN(00481B80) DT_FN(00481F50) DT_FN(00485340)
DT_FN(004892B0) DT_FN(00489370) DT_FN(00489430) DT_FN(004895C0) DT_FN(00489680) DT_FN(00489740) DT_FN(00489EC0)
DT_FN(0048EAD0) DT_FN(0048EB70) DT_FN(0048EC10) DT_FN(0048ECA0) DT_FN(00492490) DT_FN(0049F690) DT_FN(004A6E10)
DT_FN(004AFD50) DT_FN(004AFF30) DT_FN(004AFFB0) DT_FN(004B01F0) DT_FN(004B0270) DT_FN(004B06C0) DT_FN(004B0730)
DT_FN(004B0A50) DT_FN(004B0CD0) DT_FN(004B1370) DT_FN(004B1470) DT_FN(004B1850)

DT_SUITE(a1_r48) {
    using namespace dt;
    g_rng = 0xA1480048ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s1(0x922494, 4);
            W32(0x922494, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 4, soup());
            DT_CASE(c, base, 00466EA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s1(0x922494, 4);
            W32(0x922494, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 4, soup());
            DT_CASE(c, base, 00466F80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C64F0, 4);
            W32(0x8C64F0, soup());
            Keep g1(0x8C64FC, 4);
            W32(0x8C64FC, soup());
            Keep g2(0x8C6508, 4);
            W32(0x8C6508, soup());
            Keep g3(0x8C6514, 4);
            W32(0x8C6514, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.ecx = Pick({0x3D02BA6Au, 0x39402D4Eu, 0x8EE36DB4u, 0xCE6510D4u, Rand()});
            c.eax = Pick({0u, soup()});
            c.edx = Rand();
            Keep h0(0x8C64F0, 4), h1(0x8C6508, 4), h2(0x8C6514, 4), h3(0x8C64FC, 4);
            DT_CASE(c, base, 00468580);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922160, 4);
            W32(0x922160, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 4, Rand() % 20);
            DT_CASE(c, base, 0046A1D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9227C4, 4);
            W32(0x9227C4, kStand);
            Keep s1(0x9227E0, 4);
            W32(0x9227E0, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0046A930);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0046C020);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0046CC60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C6280, 4);
            W32(0x8C6280, soup());
            Keep g1(0x8C6284, 4);
            W32(0x8C6284, soup());
            Keep g2(0x921D20, 4);
            W32(0x921D20, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(soup());
            W32(c.esp + 8, Pick({0x3808A5u, 0x6279A34u, 0xC0C70454u, Rand()}));
            DT_CASE(c, base, 0046EAB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0046EB30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0046EBF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0046ECA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0046ED60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 004705B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            g_seq = {soup(), Pick({0u, soup()}), Pick({0u, soup()}), soup(), soup()};
            DT_CASE(c, base, 00472C30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922880, 4);
            W32(0x922880, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0047CF60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922890, 4);
            W32(0x922890, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0047CFE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922894, 4);
            W32(0x922894, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0047D070);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0047D7A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s1(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x8C62A0, 4);
            W32(0x8C62A0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(soup());
            DT_CASE(c, base, 00481B80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00481F50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00485340);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004892B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00489370);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00489430);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004895C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00489680);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00489740);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00489EC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0048EAD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0048EB70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0048EC10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0048ECA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00492490);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0049F690);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            Keep g1(0x921D08, 4);
            W32(0x921D08, soup());
            Keep g2(0x921D0C, 4);
            W32(0x921D0C, soup());
            Keep g3(0x921D10, 4);
            W32(0x921D10, soup());
            Keep g4(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g5(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g6(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g7(0x922EFC, 4);
            W32(0x922EFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t g : {0x921D0Cu, 0x921D10u}) { const uint32_t o = soup(), v = soup(); W32(v, kStand); W32(o, v); W32(g, Pick({0u, o})); }
            DT_CASE(c, base, 004A6E10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t o = 0x8; o <= 0x24; o += 4) W32(c.esp + o, soup());
            DT_CASE(c, base, 004AFD50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t o = 0x8; o <= 0x18; o += 4) W32(c.esp + o, soup());
            DT_CASE(c, base, 004AFF30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004AFFB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t o = 0x8; o <= 0x28; o += 4) W32(c.esp + o, soup());
            DT_CASE(c, base, 004B01F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004B0270);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t o = 0x1C; o <= 0x2C; o += 4) W32(c.esp + o, soup());
            DT_CASE(c, base, 004B06C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t o = 0x1C; o <= 0x2C; o += 4) W32(c.esp + o, soup());
            DT_CASE(c, base, 004B0730);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004B0A50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t o = 0x1C; o <= 0x2C; o += 4) W32(c.esp + o, soup());
            DT_CASE(c, base, 004B0CD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t n = Rand() % 6; W32(c.ecx, soup()); W32(c.ecx + 8, n); W32(c.ecx + 4, n + Rand() % 3); W32(c.esp + 4, soup()); }
            DT_CASE(c, base, 004B1370);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            { const uint32_t n = Rand() % 6; W32(c.ecx, soup()); W32(c.ecx + 8, n); W32(c.ecx + 4, n + Rand() % 3); W32(c.esp + 4, soup()); }
            DT_CASE(c, base, 004B1470);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004B1850);
        }
    }
}
