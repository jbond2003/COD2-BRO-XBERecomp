// made-up cases for the functions of agent 1, round 46 (src/decomp/script/oran_a1_r46.cpp): each function gets the
// cases of its PROLOGUE twin (rounds 38-45), with the twin's globals, keys and slots moved to the oran function's own.

DT_FN(00466490) DT_FN(00466A10) DT_FN(00469FB0) DT_FN(0046A0C0) DT_FN(0046A0D0) DT_FN(0046A290) DT_FN(0046A2C0)
DT_FN(0046A2D0) DT_FN(0046A330) DT_FN(0046BFB0) DT_FN(0046FF60) DT_FN(0046FF90) DT_FN(0046FFE0) DT_FN(00470010)
DT_FN(00470060) DT_FN(004700C0) DT_FN(00470100) DT_FN(00470140) DT_FN(004701A0) DT_FN(004701F0) DT_FN(00470230)
DT_FN(00470290) DT_FN(004702E0) DT_FN(00470330) DT_FN(00470370) DT_FN(004703D0) DT_FN(00470420) DT_FN(00470470)
DT_FN(004704C0) DT_FN(00470500) DT_FN(00470560) DT_FN(00470610) DT_FN(00470660) DT_FN(004890F0) DT_FN(004A33C0)
DT_FN(004AFBA0) DT_FN(004AFBC0) DT_FN(004AFE20) DT_FN(004AFE90) DT_FN(004AFF00) DT_FN(004B0030) DT_FN(004B0120)
DT_FN(004B0140) DT_FN(004B01B0) DT_FN(004B0320) DT_FN(004B04F0) DT_FN(004B0540) DT_FN(004B05C0) DT_FN(004B0650)
DT_FN(004B07B0) DT_FN(004B0850) DT_FN(004B0950) DT_FN(004B0AE0) DT_FN(004B0C40) DT_FN(004B0D60) DT_FN(004B0DC0)
DT_FN(004B0DF0) DT_FN(004B0E00) DT_FN(004B0E50) DT_FN(004B0E70) DT_FN(004B0EC0) DT_FN(004B0EE0) DT_FN(004B0F30)
DT_FN(004B0F50) DT_FN(004B1230) DT_FN(004B12A0) DT_FN(004B1300) DT_FN(004B16D0) DT_FN(004B1750) DT_FN(004B1810)
DT_FN(004B18E0) DT_FN(004B1970) DT_FN(004B1990) DT_FN(004B1AA0) DT_FN(004B1C80) DT_FN(004B1CB0) DT_FN(004B1DA0)
DT_FN(004B1E10) DT_FN(004B2100) DT_FN(004B23F0) DT_FN(004B2440) DT_FN(004B24B0) DT_FN(004B2520) DT_FN(004B25A0)
DT_FN(004B2AC0) DT_FN(004B2B90) DT_FN(004B2C40) DT_FN(004B2CF0) DT_FN(004B2DA0) DT_FN(004B2E50) DT_FN(004B2F00)
DT_FN(004B2FB0) DT_FN(004B3060) DT_FN(004B3110) DT_FN(004B31D0) DT_FN(004B3270) DT_FN(004B32B0) DT_FN(004B32E0)
DT_FN(004B3330) DT_FN(004B3360) DT_FN(004B33A0) DT_FN(004B33D0) DT_FN(004B3490) DT_FN(004B3530) DT_FN(004B3570)
DT_FN(004B35A0) DT_FN(004B35F0) DT_FN(004B3620) DT_FN(004B3660) DT_FN(004B3690) DT_FN(004B3740) DT_FN(004B37F0)
DT_FN(004B38A0)

DT_SUITE(a1_r46) {
    using namespace dt;
    g_rng = 0xA1460046ull;  // the same cases whatever suites ran before
    X86Context c;
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    (void)kStand, (void)soup;
    for (int k = 0; k < 30; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00466490);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00466A10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00469FB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0046A0C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0046A0D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0046A290);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0046A2C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0046A2D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0046A330);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0046BFB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0046FF60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0046FF90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0046FFE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00470010);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00470060);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004700C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00470100);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00470140);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004701A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004701F0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00470230);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00470290);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004702E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00470330);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00470370);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004703D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00470420);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00470470);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004704C0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00470500);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00470560);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00470610);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00470660);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004890F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004A33C0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup();
            W32(c.esp + 4, f), W32(c.esp + 8, f + 4 * (Rand() % 6)), W32(c.esp + 12, soup());
            DT_CASE(c, base, 004AFBA0);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 004AFBC0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004AFE20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004AFE90);
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 004AFF00);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B0030);
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 004B0120);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B0140);
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 004B01B0);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 004B0320);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004B04F0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004B0540);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004B05C0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004B0650);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004B07B0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004B0850);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004B0950);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004B0AE0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004B0C40);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004B0D60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup();
            W32(c.esp + 4, f), W32(c.esp + 8, f + 4 * (Rand() % 6)), W32(c.esp + 12, soup() + 0x40);
            DT_CASE(c, base, 004B0DC0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B0DF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B0E00);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 004B0E50);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B0E70);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 004B0EC0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B0EE0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 004B0F30);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 004B0F50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup();
            W32(c.esp + 4, f), W32(c.esp + 8, f + 4 * (Rand() % 6)), W32(c.esp + 12, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 004B1230);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, soup()), g_end_after = 2 + Rand() % 30;
            DT_CASE(c, base, 004B12A0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B1300);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B16D0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 4 ? soup() : 0), W32(c.esp + 8, Rand() % 6), W32(c.esp + 12, soup());
            DT_CASE(c, base, 004B1750);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 004B1810);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 004B18E0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 004B1970);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B1990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B1AA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B1C80);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup(), k = Rand() % 6, j = Rand() % (k + 1);
            W32(c.ecx + 8, f + 4 * k), W32(c.esp + 4, soup()), W32(c.esp + 8, f), W32(c.esp + 12, f + 4 * j);
            DT_CASE(c, base, 004B1CB0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B1DA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B1E10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B2100);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B23F0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t b = Rand() % 4 ? soup() : 0;
            W32(c.ecx + 4, b), W32(c.ecx + 8, b ? b + 4 * (Rand() % 6) : 0), W32(c.esp + 4, Rand() % 8);
            DT_CASE(c, base, 004B2440);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t b = Rand() % 4 ? soup() : 0;
            W32(c.ecx + 4, b), W32(c.ecx + 8, b ? b + 4 * (Rand() % 6) : 0), W32(c.esp + 4, Rand() % 8);
            DT_CASE(c, base, 004B24B0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B2520);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B25A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B2AC0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D3C, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D3C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004B2B90);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D40, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D40, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004B2C40);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D44, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D44, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004B2CF0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D48, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D48, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004B2DA0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D4C, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D4C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004B2E50);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D50, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D50, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004B2F00);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D54, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D54, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004B2FB0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D58, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D58, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004B3060);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D3C, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D3C, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 004B3110);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D3C, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D3C, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 004B31D0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3270);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B32B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B32E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3330);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3360);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B33A0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D4C, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D4C, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 004B33D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D4C, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D4C, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 004B3490);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3530);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3570);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B35A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B35F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3620);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004B3660);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D5C, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D5C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004B3690);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D60, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D60, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004B3740);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D64, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D64, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004B37F0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921D14, 4);
            Keep g1(0x921D68, 4);
            W32(0x921D14, Rand() % 8);
            W32(0x921D68, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004B38A0);
        }
    }
}
