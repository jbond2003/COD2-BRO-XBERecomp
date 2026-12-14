// made-up cases for the functions of agent 1, round 56 (src/decomp/script/omaheach_a1_r56.cpp): each function gets the
// cases of its PROLOGUE or ORAN twin (rounds 38-48), with the twin's globals, keys and slots moved to the omaheach function's own.

DT_FN(006923C0) DT_FN(006923D0) DT_FN(00692420) DT_FN(00692430) DT_FN(00692560) DT_FN(006925C0) DT_FN(00692EB0)
DT_FN(00692EC0) DT_FN(00692ED0) DT_FN(00692F40) DT_FN(00693A60) DT_FN(00693BD0) DT_FN(00693BE0) DT_FN(00693E30)
DT_FN(00693E60) DT_FN(00693E70) DT_FN(00693ED0) DT_FN(00699A70) DT_FN(00699AB0) DT_FN(00699B00) DT_FN(00699B60)
DT_FN(00699BB0) DT_FN(00699C40) DT_FN(00699C80) DT_FN(00699CD0) DT_FN(00699D30) DT_FN(00699D80) DT_FN(00699DC0)
DT_FN(00699E20) DT_FN(00699E50) DT_FN(00699E90) DT_FN(006B4A50) DT_FN(006B4A80) DT_FN(006B4AB0) DT_FN(006B4AE0)
DT_FN(006B4B10) DT_FN(006B4B80) DT_FN(006B4BB0) DT_FN(006B4C20) DT_FN(006B4C50) DT_FN(006C02A0) DT_FN(006C5E10)
DT_FN(006CBAE0) DT_FN(006CC5A0) DT_FN(006D0A40) DT_FN(006D0A60) DT_FN(006D0C80) DT_FN(006D0EE0) DT_FN(006D0F70)
DT_FN(006D1070) DT_FN(006D1250) DT_FN(006D12E0) DT_FN(006D1370) DT_FN(006D1400) DT_FN(006D1450) DT_FN(006D1470)
DT_FN(006D1490) DT_FN(006D14A0) DT_FN(006D14C0) DT_FN(006D1510) DT_FN(006D1590) DT_FN(006D15B0) DT_FN(006D1600)
DT_FN(006D1620) DT_FN(006D17B0) DT_FN(006D1830) DT_FN(006D19F0) DT_FN(006D1B20) DT_FN(006D1BD0) DT_FN(006D1C80)
DT_FN(006D1D30) DT_FN(006D1DE0) DT_FN(006D1E90) DT_FN(006D1F40) DT_FN(006D1FF0) DT_FN(006D20A0) DT_FN(006D2160)
DT_FN(006D2200) DT_FN(006D2240) DT_FN(006D2270) DT_FN(006D22C0) DT_FN(006D22F0) DT_FN(006D2330) DT_FN(006D2360)
DT_FN(006D2420) DT_FN(006D24C0) DT_FN(006D2500) DT_FN(006D2530) DT_FN(006D2580) DT_FN(006D25B0) DT_FN(006D25F0)
DT_FN(006D2620) DT_FN(006D26D0) DT_FN(006D2780) DT_FN(006D2830)

DT_SUITE(a1_r56) {
    using namespace dt;
    g_rng = 0xA1560056ull;  // the same cases whatever suites ran before
    X86Context c;
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    (void)kStand, (void)soup;
    for (int k = 0; k < 30; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006923C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006923D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00692420);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00692430);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00692560);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006925C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00692EB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00692EC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00692ED0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00692F40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00693A60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00693BD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00693BE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00693E30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00693E60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00693E70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00693ED0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00699A70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00699AB0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00699B00);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00699B60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00699BB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00699C40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00699C80);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 00699CD0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00699D30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00699D80);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00699DC0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00699E20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00699E50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00699E90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006B4A50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006B4A80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006B4AB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006B4AE0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 006B4B10);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006B4B80);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 006B4BB0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006B4C20);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 006B4C50);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006C02A0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep lv(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 12; i++) g_seq.push_back(soup());
            DT_CASE(c, base, 006C5E10);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006CBAE0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            Keep g1(0x921F98, 4);
            W32(0x921F98, soup());
            Keep g2(0x921F9C, 4);
            W32(0x921F9C, soup());
            Keep g3(0x921FA0, 4);
            W32(0x921FA0, soup());
            Keep g4(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g5(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g6(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g7(0x922EFC, 4);
            W32(0x922EFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t g : {0x921F9Cu, 0x921FA0u}) { const uint32_t o = g_soup + 0x3F00 + (g & 4) * 2, v = o + 0x10; W32(v, kStand); W32(o, v); W32(g, Pick({0u, o})); }
            DT_CASE(c, base, 006CC5A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D0A40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 8, soup());
            W32(c.esp + 0xC, soup());
            W32(c.esp + 0x14, soup());
            DT_CASE(c, base, 006D0A60);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D0C80);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D0EE0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 006D0F70);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 006D1070);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 006D1250);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D12E0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 006D1370);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D1400);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 006D1450);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 006D1470);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D1490);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 006D14A0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D14C0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 006D1510);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 006D1590);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D15B0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 006D1600);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D1620);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 006D17B0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 006D1830);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 006D19F0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FAC, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FAC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006D1B20);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FB0, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FB0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006D1BD0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FB4, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FB4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006D1C80);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FB8, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FB8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006D1D30);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FBC, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FBC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006D1DE0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FC0, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FC0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006D1E90);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FC4, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FC4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006D1F40);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FC8, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FC8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006D1FF0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FAC, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FAC, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 006D20A0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FAC, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FAC, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 006D2160);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2240);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2270);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D22C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D22F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2330);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FBC, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FBC, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 006D2360);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FBC, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FBC, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 006D2420);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D24C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2500);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2530);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D2580);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D25B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006D25F0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FCC, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FCC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006D2620);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FD0, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FD0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006D26D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FD4, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FD4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006D2780);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921FA4, 4);
            Keep g1(0x921FD8, 4);
            W32(0x921FA4, Rand() % 8);
            W32(0x921FD8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006D2830);
        }
    }
}
