// made-up cases for the functions of agent 1, round 55 (src/decomp/script/troina_a1_r55.cpp): each function gets the
// cases of its PROLOGUE or ORAN twin (rounds 38-48), with the twin's globals, keys and slots moved to the troina function's own.

DT_FN(006620C0) DT_FN(006620D0) DT_FN(006620E0) DT_FN(006620F0) DT_FN(00662100) DT_FN(00662110) DT_FN(00662150)
DT_FN(00662160) DT_FN(00662170) DT_FN(00662180) DT_FN(00662220) DT_FN(00662230) DT_FN(00662240) DT_FN(00668A80)
DT_FN(00669D80) DT_FN(00669DB0) DT_FN(00669E00) DT_FN(00669E60) DT_FN(00669EB0) DT_FN(00669F00) DT_FN(00669F50)
DT_FN(00669FB0) DT_FN(00669FE0) DT_FN(0066A030) DT_FN(0066A090) DT_FN(0066A0E0) DT_FN(0066A130) DT_FN(00675A50)
DT_FN(00675A80) DT_FN(00675AF0) DT_FN(00675B20) DT_FN(00682F80) DT_FN(006861B0) DT_FN(00686BE0) DT_FN(00686C90)
DT_FN(00686CC0) DT_FN(00689370) DT_FN(006893A0) DT_FN(0068DE50) DT_FN(00690730) DT_FN(00690B90) DT_FN(00690C90)
DT_FN(00690D20) DT_FN(00690DB0) DT_FN(00690EC0) DT_FN(00690F50) DT_FN(00690F70) DT_FN(00690F80) DT_FN(00690FA0)
DT_FN(00690FF0) DT_FN(00691060) DT_FN(006910E0) DT_FN(00691100) DT_FN(00691150) DT_FN(00691200) DT_FN(006912B0)
DT_FN(00691360) DT_FN(00691410) DT_FN(006914C0) DT_FN(00691570) DT_FN(00691620) DT_FN(006916D0) DT_FN(00691790)
DT_FN(00691830) DT_FN(00691870) DT_FN(006918A0) DT_FN(006918F0) DT_FN(00691920) DT_FN(00691960) DT_FN(00691990)
DT_FN(00691A50) DT_FN(00691AF0) DT_FN(00691B30) DT_FN(00691B60) DT_FN(00691BB0) DT_FN(00691BE0) DT_FN(00691C20)
DT_FN(00691C50) DT_FN(00691D00) DT_FN(00691DB0) DT_FN(00691E60)

DT_SUITE(a1_r55) {
    using namespace dt;
    g_rng = 0xA1550055ull;  // the same cases whatever suites ran before
    X86Context c;
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    (void)kStand, (void)soup;
    for (int k = 0; k < 30; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006620C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006620D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006620E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006620F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00662100);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00662110);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00662150);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00662160);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00662170);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922160, 4);
            W32(0x922160, kStand);
            DT_CASE(c, base, 00662180);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00662220);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00662230);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00662240);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92250C, 4);
            W32(0x92250C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00668A80);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00669D80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00669DB0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 00669E00);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00669E60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00669EB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00669F00);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00669F50);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00669FB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00669FE0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 0066A030);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0066A090);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0066A0E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0066A130);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00675A50);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00675A80);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00675AF0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00675B20);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00682F80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006861B0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, soup());
            Keep g1(0x921F50, 4);
            W32(0x921F50, soup());
            Keep g2(0x921F54, 4);
            W32(0x921F54, soup());
            Keep g3(0x921F58, 4);
            W32(0x921F58, soup());
            Keep g4(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g5(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g6(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g7(0x922EFC, 4);
            W32(0x922EFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t g : {0x921F54u, 0x921F58u}) { const uint32_t o = g_soup + 0x3F00 + (g & 4) * 2, v = o + 0x10; W32(v, kStand); W32(o, v); W32(g, Pick({0u, o})); }
            DT_CASE(c, base, 00686BE0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00686C90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00686CC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00689370);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006893A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0068DE50);
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 00690730);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00690B90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00690C90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00690D20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00690DB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00690EC0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00690F50);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00690F70);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00690F80);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00690FA0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00690FF0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00691060);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 006910E0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00691100);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F64, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F64, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00691150);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F68, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F68, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00691200);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F6C, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F6C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006912B0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F70, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F70, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00691360);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F74, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F74, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00691410);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F78, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F78, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006914C0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F7C, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F7C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00691570);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F80, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F80, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00691620);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F64, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F64, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 006916D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F64, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F64, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00691790);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00691830);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00691870);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006918A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006918F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00691920);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00691960);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F74, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F74, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00691990);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F74, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F74, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00691A50);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00691AF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00691B30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00691B60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00691BB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00691BE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00691C20);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F84, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F84, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00691C50);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F88, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F88, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00691D00);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F8C, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F8C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00691DB0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921F5C, 4);
            Keep g1(0x921F90, 4);
            W32(0x921F5C, Rand() % 8);
            W32(0x921F90, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00691E60);
        }
    }
}
