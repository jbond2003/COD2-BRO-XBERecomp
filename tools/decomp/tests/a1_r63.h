// made-up cases for the functions of agent 1, round 63 (src/decomp/script/*_a1_r63.cpp): soup frames (ecx a
// pointer into the soup), with every script interface slot the function calls (0x922xxx) kept and pointed at a
// stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it reads or writes
// kept and set to 0 or a soup block. The stand-ins answer 0, 1 or a soup block (dt::g_seq); every run ends at the
// 36th stand-in call at the latest (dt::g_end_after), so a loop that calls out ends.

DT_FN(004EAC20) DT_FN(004EAFE0) DT_FN(004EB0E0) DT_FN(004EB220) DT_FN(004EB310) DT_FN(004EBA00) DT_FN(004EBF70)
DT_FN(004EC060) DT_FN(004EC150) DT_FN(004EC1A0) DT_FN(004ECF40) DT_FN(004ED000) DT_FN(004ED200) DT_FN(004ED680)
DT_FN(004ED830) DT_FN(004EDB40) DT_FN(004EDC40) DT_FN(004EDC60) DT_FN(004EDD30) DT_FN(004EDD90) DT_FN(004EDF00)
DT_FN(004EE340) DT_FN(004EE400) DT_FN(004EEE60) DT_FN(004EF0A0) DT_FN(004EFDA0) DT_FN(004F03E0) DT_FN(004F15B0)
DT_FN(004F20C0) DT_FN(004F2370) DT_FN(004F25B0) DT_FN(004F2C10) DT_FN(004F31B0) DT_FN(004F39E0) DT_FN(004F4090)
DT_FN(004F5170) DT_FN(004F5380) DT_FN(004F5460) DT_FN(004F6620) DT_FN(004F6880) DT_FN(004F6B70) DT_FN(004F6C70)
DT_FN(004FA680) DT_FN(004FA7F0) DT_FN(004FAA40) DT_FN(004FB070) DT_FN(004FB580) DT_FN(004FB598) DT_FN(004FBC80)
DT_FN(004FE380) DT_FN(004FE650) DT_FN(004FEB90) DT_FN(00501420) DT_FN(00502750) DT_FN(005029F0) DT_FN(00502F30)
DT_FN(005030FD) DT_FN(00503210) DT_FN(00503470) DT_FN(005060B0) DT_FN(00507810) DT_FN(005078B0) DT_FN(005087C0)
DT_FN(00508890) DT_FN(00509B50) DT_FN(00509EE0) DT_FN(0050BEF0) DT_FN(0050C11D) DT_FN(0050EE16) DT_FN(0050EEF0)
DT_FN(0050EF60) DT_FN(0050EF90) DT_FN(0050FF40) DT_FN(0051580A) DT_FN(00515930) DT_FN(00516D7D) DT_FN(00516F90)
DT_FN(00517050) DT_FN(00518DD0) DT_FN(00519480) DT_FN(0051B700) DT_FN(0051D6C0) DT_FN(00520E40) DT_FN(00520F00)
DT_FN(00526000) DT_FN(00527230) DT_FN(00527290) DT_FN(00527D60) DT_FN(00527DD0) DT_FN(0052B440) DT_FN(0052B970)
DT_FN(0052BA00) DT_FN(0052BCB0) DT_FN(0052BD10) DT_FN(0052BD90) DT_FN(0052BE00) DT_FN(0052BEA0) DT_FN(0052BF40)
DT_FN(0052BFB0) DT_FN(0052C000) DT_FN(0052C070) DT_FN(0052C0B0) DT_FN(0052C150) DT_FN(0052C220) DT_FN(0052C250)
DT_FN(0052C2E0) DT_FN(0052C320) DT_FN(0052C360) DT_FN(0052C3D0) DT_FN(0052C470) DT_FN(0052C4B0) DT_FN(0052C510)
DT_FN(0052C5F0) DT_FN(0052C680) DT_FN(0052C7F0) DT_FN(0052C920) DT_FN(0052CAD0) DT_FN(0052CCD0) DT_FN(0052CD50)
DT_FN(0052D160) DT_FN(0052D200) DT_FN(0052D210) DT_FN(0052D3E0) DT_FN(0052D4A0) DT_FN(0052D530) DT_FN(0052D710)
DT_FN(0052D780) DT_FN(0052D7C0) DT_FN(0052D9D0) DT_FN(0052DB00) DT_FN(0052DCA0) DT_FN(0052F6A0) DT_FN(0052F900)
DT_FN(0052F950) DT_FN(0052F9F0) DT_FN(0052FA80) DT_FN(0052FB10) DT_FN(0052FBE0) DT_FN(0052FC80) DT_FN(0052FD10)

DT_SUITE(a1_r63) {
    using namespace dt;
    g_rng = 0xA1630063ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    (void)kStand;
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EAC20\n", k);
            DT_CASE(c, base, 004EAC20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s1(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s2(0x922820, 4);
            W32(0x922820, kStand);
            Keep s3(0x922824, 4);
            W32(0x922824, kStand);
            Keep s4(0x922828, 4);
            W32(0x922828, kStand);
            Keep g0(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EAFE0\n", k);
            DT_CASE(c, base, 004EAFE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s1(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s2(0x922620, 4);
            W32(0x922620, kStand);
            Keep s3(0x9226F8, 4);
            W32(0x9226F8, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EB0E0\n", k);
            DT_CASE(c, base, 004EB0E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s2(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s3(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s4(0x922820, 4);
            W32(0x922820, kStand);
            Keep s5(0x922824, 4);
            W32(0x922824, kStand);
            Keep s6(0x922828, 4);
            W32(0x922828, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EB220\n", k);
            DT_CASE(c, base, 004EB220);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9225E4, 4);
            W32(0x9225E4, kStand);
            Keep g0(0x8C8774, 4);
            W32(0x8C8774, Pick({0u, soup()}));
            Keep g1(0x8C8780, 4);
            W32(0x8C8780, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EB310\n", k);
            DT_CASE(c, base, 004EB310);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EBA00\n", k);
            DT_CASE(c, base, 004EBA00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92266C, 4);
            W32(0x92266C, kStand);
            Keep s1(0x922670, 4);
            W32(0x922670, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EBF70\n", k);
            DT_CASE(c, base, 004EBF70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8228, 4);
            W32(0x8C8228, Pick({0u, soup()}));
            Keep g1(0x8C8234, 4);
            W32(0x8C8234, Pick({0u, soup()}));
            Keep g2(0x8C8240, 4);
            W32(0x8C8240, Pick({0u, soup()}));
            Keep g3(0x8C824C, 4);
            W32(0x8C824C, Pick({0u, soup()}));
            Keep g4(0x8C8258, 4);
            W32(0x8C8258, Pick({0u, soup()}));
            Keep g5(0x8C8264, 4);
            W32(0x8C8264, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EC060\n", k);
            DT_CASE(c, base, 004EC060);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8270, 4);
            W32(0x8C8270, Pick({0u, soup()}));
            Keep g1(0x8C827C, 4);
            W32(0x8C827C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EC150\n", k);
            DT_CASE(c, base, 004EC150);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8288, 4);
            W32(0x8C8288, Pick({0u, soup()}));
            Keep g1(0x8C8294, 4);
            W32(0x8C8294, Pick({0u, soup()}));
            Keep g2(0x8C82A0, 4);
            W32(0x8C82A0, Pick({0u, soup()}));
            Keep g3(0x8C82AC, 4);
            W32(0x8C82AC, Pick({0u, soup()}));
            Keep g4(0x8C82B8, 4);
            W32(0x8C82B8, Pick({0u, soup()}));
            Keep g5(0x8C82C4, 4);
            W32(0x8C82C4, Pick({0u, soup()}));
            Keep g6(0x8C82D0, 4);
            W32(0x8C82D0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EC1A0\n", k);
            DT_CASE(c, base, 004EC1A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C86E4, 4);
            W32(0x8C86E4, Pick({0u, soup()}));
            Keep g1(0x8C86F0, 4);
            W32(0x8C86F0, Pick({0u, soup()}));
            Keep g2(0x8C86FC, 4);
            W32(0x8C86FC, Pick({0u, soup()}));
            Keep g3(0x8C8708, 4);
            W32(0x8C8708, Pick({0u, soup()}));
            Keep g4(0x8C8714, 4);
            W32(0x8C8714, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004ECF40\n", k);
            DT_CASE(c, base, 004ECF40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8720, 4);
            W32(0x8C8720, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004ED000\n", k);
            DT_CASE(c, base, 004ED000);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C87BC, 4);
            W32(0x8C87BC, Pick({0u, soup()}));
            Keep g1(0x8C87C8, 4);
            W32(0x8C87C8, Pick({0u, soup()}));
            Keep g2(0x8C87D4, 4);
            W32(0x8C87D4, Pick({0u, soup()}));
            Keep g3(0x8C87E0, 4);
            W32(0x8C87E0, Pick({0u, soup()}));
            Keep g4(0x8C87EC, 4);
            W32(0x8C87EC, Pick({0u, soup()}));
            Keep g5(0x8C87F8, 4);
            W32(0x8C87F8, Pick({0u, soup()}));
            Keep g6(0x8C8804, 4);
            W32(0x8C8804, Pick({0u, soup()}));
            Keep g7(0x8C8810, 4);
            W32(0x8C8810, Pick({0u, soup()}));
            Keep g8(0x8C881C, 4);
            W32(0x8C881C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004ED200\n", k);
            DT_CASE(c, base, 004ED200);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922160, 4);
            W32(0x922160, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004ED680\n", k);
            DT_CASE(c, base, 004ED680);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9228D4, 4);
            W32(0x9228D4, kStand);
            Keep s1(0x922B90, 4);
            W32(0x922B90, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004ED830\n", k);
            DT_CASE(c, base, 004ED830);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s1(0x922B8C, 4);
            W32(0x922B8C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EDB40\n", k);
            DT_CASE(c, base, 004EDB40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EDC40\n", k);
            DT_CASE(c, base, 004EDC40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922A08, 4);
            W32(0x922A08, kStand);
            Keep s1(0x922A10, 4);
            W32(0x922A10, kStand);
            Keep s2(0x922A14, 4);
            W32(0x922A14, kStand);
            Keep s3(0x922A18, 4);
            W32(0x922A18, kStand);
            Keep s4(0x922A1C, 4);
            W32(0x922A1C, kStand);
            Keep s5(0x922A20, 4);
            W32(0x922A20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EDC60\n", k);
            DT_CASE(c, base, 004EDC60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922308, 4);
            W32(0x922308, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EDD30\n", k);
            DT_CASE(c, base, 004EDD30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EDD90\n", k);
            DT_CASE(c, base, 004EDD90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            Keep s1(0x922570, 4);
            W32(0x922570, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EDF00\n", k);
            DT_CASE(c, base, 004EDF00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x922558, 4);
            W32(0x922558, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EE340\n", k);
            DT_CASE(c, base, 004EE340);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x922438, 4);
            W32(0x922438, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EE400\n", k);
            DT_CASE(c, base, 004EE400);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922334, 4);
            W32(0x922334, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s2(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EEE60\n", k);
            DT_CASE(c, base, 004EEE60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922334, 4);
            W32(0x922334, kStand);
            Keep s1(0x922338, 4);
            W32(0x922338, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s4(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EF0A0\n", k);
            DT_CASE(c, base, 004EF0A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EFDA0\n", k);
            DT_CASE(c, base, 004EFDA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F03E0\n", k);
            DT_CASE(c, base, 004F03E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F15B0\n", k);
            DT_CASE(c, base, 004F15B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x922688, 4);
            W32(0x922688, kStand);
            Keep s2(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F20C0\n", k);
            DT_CASE(c, base, 004F20C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9228B0, 4);
            W32(0x9228B0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F2370\n", k);
            DT_CASE(c, base, 004F2370);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F25B0\n", k);
            DT_CASE(c, base, 004F25B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922414, 4);
            W32(0x922414, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F2C10\n", k);
            DT_CASE(c, base, 004F2C10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F31B0\n", k);
            DT_CASE(c, base, 004F31B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922414, 4);
            W32(0x922414, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F39E0\n", k);
            DT_CASE(c, base, 004F39E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s3(0x92282C, 4);
            W32(0x92282C, kStand);
            Keep s4(0x922830, 4);
            W32(0x922830, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g1(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F4090\n", k);
            DT_CASE(c, base, 004F4090);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F5170\n", k);
            DT_CASE(c, base, 004F5170);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F5380\n", k);
            DT_CASE(c, base, 004F5380);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922570, 4);
            W32(0x922570, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F5460\n", k);
            DT_CASE(c, base, 004F5460);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922328, 4);
            W32(0x922328, kStand);
            Keep s2(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s3(0x9224E0, 4);
            W32(0x9224E0, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s6(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x8C821C, 4);
            W32(0x8C821C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F6620\n", k);
            DT_CASE(c, base, 004F6620);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F6880\n", k);
            DT_CASE(c, base, 004F6880);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F6B70\n", k);
            DT_CASE(c, base, 004F6B70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F6C70\n", k);
            DT_CASE(c, base, 004F6C70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9223CC, 4);
            W32(0x9223CC, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep s3(0x922B94, 4);
            W32(0x922B94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FA680\n", k);
            DT_CASE(c, base, 004FA680);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x922B94, 4);
            W32(0x922B94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FA7F0\n", k);
            DT_CASE(c, base, 004FA7F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9223DC, 4);
            W32(0x9223DC, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s2(0x922B88, 4);
            W32(0x922B88, kStand);
            Keep s3(0x922B8C, 4);
            W32(0x922B8C, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FAA40\n", k);
            DT_CASE(c, base, 004FAA40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922B94, 4);
            W32(0x922B94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FB070\n", k);
            DT_CASE(c, base, 004FB070);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922494, 4);
            W32(0x922494, kStand);
            Keep s1(0x9224A0, 4);
            W32(0x9224A0, kStand);
            Keep s2(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FB580\n", k);
            DT_CASE(c, base, 004FB580);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922494, 4);
            W32(0x922494, kStand);
            Keep s1(0x9224A0, 4);
            W32(0x9224A0, kStand);
            Keep s2(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FB598\n", k);
            DT_CASE(c, base, 004FB598);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FBC80\n", k);
            DT_CASE(c, base, 004FBC80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FE380\n", k);
            DT_CASE(c, base, 004FE380);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FE650\n", k);
            DT_CASE(c, base, 004FE650);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9228D4, 4);
            W32(0x9228D4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FEB90\n", k);
            DT_CASE(c, base, 004FEB90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s3(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00501420\n", k);
            DT_CASE(c, base, 00501420);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922590, 4);
            W32(0x922590, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00502750\n", k);
            DT_CASE(c, base, 00502750);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005029F0\n", k);
            DT_CASE(c, base, 005029F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00502F30\n", k);
            DT_CASE(c, base, 00502F30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep s2(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s3(0x922E0C, 4);
            W32(0x922E0C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005030FD\n", k);
            DT_CASE(c, base, 005030FD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s1(0x922D14, 4);
            W32(0x922D14, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00503210\n", k);
            DT_CASE(c, base, 00503210);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { auto mk = [&](uint32_t n) { const uint32_t o = soup(); W32(o, soup()); W32(o + 4, n); W32(o + 8, n); return o; }; W32(c.esp + 4, mk(Rand() % 8)); W32(c.esp + 8, mk(Rand() % 8)); g_seq.clear(); for (int i = 0; i < 32; i++) g_seq.push_back(Rand() % 10); }
            std::fprintf(stderr, "case %d 00503470\n", k);
            DT_CASE(c, base, 00503470);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005060B0\n", k);
            DT_CASE(c, base, 005060B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x922B94, 4);
            W32(0x922B94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00507810\n", k);
            DT_CASE(c, base, 00507810);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005078B0\n", k);
            DT_CASE(c, base, 005078B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005087C0\n", k);
            DT_CASE(c, base, 005087C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00508890\n", k);
            DT_CASE(c, base, 00508890);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00509B50\n", k);
            DT_CASE(c, base, 00509B50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00509EE0\n", k);
            DT_CASE(c, base, 00509EE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep s2(0x9229E0, 4);
            W32(0x9229E0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050BEF0\n", k);
            DT_CASE(c, base, 0050BEF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050C11D\n", k);
            DT_CASE(c, base, 0050C11D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050EE16\n", k);
            DT_CASE(c, base, 0050EE16);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050EEF0\n", k);
            DT_CASE(c, base, 0050EEF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050EF60\n", k);
            DT_CASE(c, base, 0050EF60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050EF90\n", k);
            DT_CASE(c, base, 0050EF90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050FF40\n", k);
            DT_CASE(c, base, 0050FF40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0051580A\n", k);
            DT_CASE(c, base, 0051580A);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00515930\n", k);
            DT_CASE(c, base, 00515930);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922894, 4);
            W32(0x922894, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00516D7D\n", k);
            DT_CASE(c, base, 00516D7D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00516F90\n", k);
            DT_CASE(c, base, 00516F90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00517050\n", k);
            DT_CASE(c, base, 00517050);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C881C, 4);
            W32(0x8C881C, Pick({0u, soup()}));
            Keep g1(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00518DD0\n", k);
            DT_CASE(c, base, 00518DD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8618, 4);
            W32(0x8C8618, Pick({0u, soup()}));
            Keep g1(0x8C8648, 4);
            W32(0x8C8648, Pick({0u, soup()}));
            Keep g2(0x8C8654, 4);
            W32(0x8C8654, Pick({0u, soup()}));
            Keep g3(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00519480\n", k);
            DT_CASE(c, base, 00519480);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0051B700\n", k);
            DT_CASE(c, base, 0051B700);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0051D6C0\n", k);
            DT_CASE(c, base, 0051D6C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00520E40\n", k);
            DT_CASE(c, base, 00520E40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00520F00\n", k);
            DT_CASE(c, base, 00520F00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00526000\n", k);
            DT_CASE(c, base, 00526000);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00527230\n", k);
            DT_CASE(c, base, 00527230);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00527290\n", k);
            DT_CASE(c, base, 00527290);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00527D60\n", k);
            DT_CASE(c, base, 00527D60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00527DD0\n", k);
            DT_CASE(c, base, 00527DD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep s2(0x9229EC, 4);
            W32(0x9229EC, kStand);
            Keep s3(0x9229F0, 4);
            W32(0x9229F0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g1(0x921DC0, 4);
            W32(0x921DC0, Pick({0u, soup()}));
            Keep g2(0x921DC4, 4);
            W32(0x921DC4, Pick({0u, soup()}));
            Keep g3(0x921DC8, 4);
            W32(0x921DC8, Pick({0u, soup()}));
            Keep g4(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            Keep g5(0x9229D8, 4);
            W32(0x9229D8, Pick({0u, soup()}));
            Keep g6(0x922EE0, 4);
            W32(0x922EE0, Pick({0u, soup()}));
            Keep g7(0x922EE4, 4);
            W32(0x922EE4, Pick({0u, soup()}));
            Keep g8(0x922EEC, 4);
            W32(0x922EEC, Pick({0u, soup()}));
            Keep g9(0x922EF8, 4);
            W32(0x922EF8, Pick({0u, soup()}));
            Keep g10(0x922EFC, 4);
            W32(0x922EFC, Pick({0u, soup()}));
            Keep g11(0x9236DC, 4);
            W32(0x9236DC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052B440\n", k);
            DT_CASE(c, base, 0052B440);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052B970\n", k);
            DT_CASE(c, base, 0052B970);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052BA00\n", k);
            DT_CASE(c, base, 0052BA00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052BCB0\n", k);
            DT_CASE(c, base, 0052BCB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052BD10\n", k);
            DT_CASE(c, base, 0052BD10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052BD90\n", k);
            DT_CASE(c, base, 0052BD90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052BE00\n", k);
            DT_CASE(c, base, 0052BE00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052BEA0\n", k);
            DT_CASE(c, base, 0052BEA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052BF40\n", k);
            DT_CASE(c, base, 0052BF40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052BFB0\n", k);
            DT_CASE(c, base, 0052BFB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C000\n", k);
            DT_CASE(c, base, 0052C000);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C070\n", k);
            DT_CASE(c, base, 0052C070);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C0B0\n", k);
            DT_CASE(c, base, 0052C0B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C150\n", k);
            DT_CASE(c, base, 0052C150);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C220\n", k);
            DT_CASE(c, base, 0052C220);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C250\n", k);
            DT_CASE(c, base, 0052C250);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C2E0\n", k);
            DT_CASE(c, base, 0052C2E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C320\n", k);
            DT_CASE(c, base, 0052C320);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C360\n", k);
            DT_CASE(c, base, 0052C360);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C3D0\n", k);
            DT_CASE(c, base, 0052C3D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_seq.clear(); for (int i = 0; i < 40; i++) g_seq.push_back(soup());
            W32(c.esp + 4, Rand() % 16);
            std::fprintf(stderr, "case %d 0052C470\n", k);
            DT_CASE(c, base, 0052C470);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C4B0\n", k);
            DT_CASE(c, base, 0052C4B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C510\n", k);
            DT_CASE(c, base, 0052C510);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C5F0\n", k);
            DT_CASE(c, base, 0052C5F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C680\n", k);
            DT_CASE(c, base, 0052C680);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C7F0\n", k);
            DT_CASE(c, base, 0052C7F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052C920\n", k);
            DT_CASE(c, base, 0052C920);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052CAD0\n", k);
            DT_CASE(c, base, 0052CAD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052CCD0\n", k);
            DT_CASE(c, base, 0052CCD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92214C, 4);
            W32(0x92214C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052CD50\n", k);
            DT_CASE(c, base, 0052CD50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052D160\n", k);
            DT_CASE(c, base, 0052D160);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052D200\n", k);
            DT_CASE(c, base, 0052D200);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052D210\n", k);
            DT_CASE(c, base, 0052D210);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052D3E0\n", k);
            DT_CASE(c, base, 0052D3E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052D4A0\n", k);
            DT_CASE(c, base, 0052D4A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052D530\n", k);
            DT_CASE(c, base, 0052D530);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052D710\n", k);
            DT_CASE(c, base, 0052D710);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052D780\n", k);
            DT_CASE(c, base, 0052D780);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052D7C0\n", k);
            DT_CASE(c, base, 0052D7C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052D9D0\n", k);
            DT_CASE(c, base, 0052D9D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052DB00\n", k);
            DT_CASE(c, base, 0052DB00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052DCA0\n", k);
            DT_CASE(c, base, 0052DCA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052F6A0\n", k);
            DT_CASE(c, base, 0052F6A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052F900\n", k);
            DT_CASE(c, base, 0052F900);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052F950\n", k);
            DT_CASE(c, base, 0052F950);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052F9F0\n", k);
            DT_CASE(c, base, 0052F9F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052FA80\n", k);
            DT_CASE(c, base, 0052FA80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052FB10\n", k);
            DT_CASE(c, base, 0052FB10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052FBE0\n", k);
            DT_CASE(c, base, 0052FBE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052FC80\n", k);
            DT_CASE(c, base, 0052FC80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052FD10\n", k);
            DT_CASE(c, base, 0052FD10);
        }
    }
}
