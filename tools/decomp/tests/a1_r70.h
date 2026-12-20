// made-up cases for the functions of agent 1, round 70 (src/decomp/script/*_a1_r70.cpp): soup frames (ecx a
// pointer into the soup), with every script interface slot the function calls (0x922xxx) kept and pointed at a
// stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it reads or writes
// kept and set to 0 or a soup block. The stand-ins answer 0, 1 or a soup block (dt::g_seq); every run ends at the
// 36th stand-in call at the latest (dt::g_end_after), so a loop that calls out ends.

DT_FN(006D6BF0) DT_FN(006EA520) DT_FN(006EA689) DT_FN(0070A3D0) DT_FN(0070AD70) DT_FN(0070B8C0) DT_FN(0070BF50)
DT_FN(0070D7D0) DT_FN(0070E220) DT_FN(0056F680) DT_FN(005715F0) DT_FN(00582B70) DT_FN(00588E70) DT_FN(00589680)
DT_FN(00684540) DT_FN(0041B020) DT_FN(00442B60) DT_FN(007851F0) DT_FN(0047B610) DT_FN(0048BC55) DT_FN(0048C570)
DT_FN(00498890) DT_FN(00608FB0) DT_FN(0050DC40) DT_FN(0051B7B0) DT_FN(0052A470) DT_FN(006B81F0) DT_FN(006B86E5)
DT_FN(005E3EA5) DT_FN(007A8280)

DT_FN(00499BE0) DT_FN(0049A2D0)
DT_SUITE(a1_r70) {
    using namespace dt;
    g_rng = 0xA1700070ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    (void)kStand;
    const uint32_t fs0 = R32(live.fs_base);  // the live SEH chain head
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922E30, 4);
            W32(0x922E30, kStand);
            Keep s1(0x922E34, 4);
            W32(0x922E34, kStand);
            Keep s2(0x922E38, 4);
            W32(0x922E38, kStand);
            Keep s3(0x922E3C, 4);
            W32(0x922E3C, kStand);
            Keep s4(0x922E40, 4);
            W32(0x922E40, kStand);
            Keep s5(0x922E44, 4);
            W32(0x922E44, kStand);
            Keep s6(0x922E48, 4);
            W32(0x922E48, kStand);
            Keep s7(0x922E4C, 4);
            W32(0x922E4C, kStand);
            Keep s8(0x922E50, 4);
            W32(0x922E50, kStand);
            Keep s9(0x922E54, 4);
            W32(0x922E54, kStand);
            Keep s10(0x922E58, 4);
            W32(0x922E58, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006D6BF0\n", k);
            DT_CASE(c, base, 006D6BF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922268, 4);
            W32(0x922268, kStand);
            Keep s1(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006EA520\n", k);
            DT_CASE(c, base, 006EA520);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922268, 4);
            W32(0x922268, kStand);
            Keep s1(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006EA689\n", k);
            DT_CASE(c, base, 006EA689);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8CB81C, 4);
            W32(0x8CB81C, Pick({0u, soup()}));
            Keep g1(0x8CB828, 4);
            W32(0x8CB828, Pick({0u, soup()}));
            Keep g2(0x8CB834, 4);
            W32(0x8CB834, Pick({0u, soup()}));
            Keep g3(0x8CB840, 4);
            W32(0x8CB840, Pick({0u, soup()}));
            Keep g4(0x8CB84C, 4);
            W32(0x8CB84C, Pick({0u, soup()}));
            Keep g5(0x8CB858, 4);
            W32(0x8CB858, Pick({0u, soup()}));
            Keep g6(0x8CB864, 4);
            W32(0x8CB864, Pick({0u, soup()}));
            Keep g7(0x8CB870, 4);
            W32(0x8CB870, Pick({0u, soup()}));
            Keep g8(0x8CB87C, 4);
            W32(0x8CB87C, Pick({0u, soup()}));
            Keep g9(0x8CB888, 4);
            W32(0x8CB888, Pick({0u, soup()}));
            Keep g10(0x8CB894, 4);
            W32(0x8CB894, Pick({0u, soup()}));
            Keep g11(0x8CB8A0, 4);
            W32(0x8CB8A0, Pick({0u, soup()}));
            Keep g12(0x8CB8AC, 4);
            W32(0x8CB8AC, Pick({0u, soup()}));
            Keep g13(0x8CB8B8, 4);
            W32(0x8CB8B8, Pick({0u, soup()}));
            Keep g14(0x8CB8C4, 4);
            W32(0x8CB8C4, Pick({0u, soup()}));
            Keep g15(0x8CB8D0, 4);
            W32(0x8CB8D0, Pick({0u, soup()}));
            Keep g16(0x8CB8DC, 4);
            W32(0x8CB8DC, Pick({0u, soup()}));
            Keep g17(0x8CB8E8, 4);
            W32(0x8CB8E8, Pick({0u, soup()}));
            Keep g18(0x8CB8F4, 4);
            W32(0x8CB8F4, Pick({0u, soup()}));
            Keep g19(0x8CB900, 4);
            W32(0x8CB900, Pick({0u, soup()}));
            Keep g20(0x8CB90C, 4);
            W32(0x8CB90C, Pick({0u, soup()}));
            Keep g21(0x8CB918, 4);
            W32(0x8CB918, Pick({0u, soup()}));
            Keep g22(0x8CB924, 4);
            W32(0x8CB924, Pick({0u, soup()}));
            Keep g23(0x8CB930, 4);
            W32(0x8CB930, Pick({0u, soup()}));
            Keep g24(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0070A3D0\n", k);
            DT_CASE(c, base, 0070A3D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8CBFE4, 4);
            W32(0x8CBFE4, Pick({0u, soup()}));
            Keep g1(0x8CBFF0, 4);
            W32(0x8CBFF0, Pick({0u, soup()}));
            Keep g2(0x8CBFFC, 4);
            W32(0x8CBFFC, Pick({0u, soup()}));
            Keep g3(0x8CC008, 4);
            W32(0x8CC008, Pick({0u, soup()}));
            Keep g4(0x8CC014, 4);
            W32(0x8CC014, Pick({0u, soup()}));
            Keep g5(0x8CC020, 4);
            W32(0x8CC020, Pick({0u, soup()}));
            Keep g6(0x8CC02C, 4);
            W32(0x8CC02C, Pick({0u, soup()}));
            Keep g7(0x8CC038, 4);
            W32(0x8CC038, Pick({0u, soup()}));
            Keep g8(0x8CC044, 4);
            W32(0x8CC044, Pick({0u, soup()}));
            Keep g9(0x8CC050, 4);
            W32(0x8CC050, Pick({0u, soup()}));
            Keep g10(0x8CC05C, 4);
            W32(0x8CC05C, Pick({0u, soup()}));
            Keep g11(0x8CC068, 4);
            W32(0x8CC068, Pick({0u, soup()}));
            Keep g12(0x8CC074, 4);
            W32(0x8CC074, Pick({0u, soup()}));
            Keep g13(0x8CC080, 4);
            W32(0x8CC080, Pick({0u, soup()}));
            Keep g14(0x8CC08C, 4);
            W32(0x8CC08C, Pick({0u, soup()}));
            Keep g15(0x8CC098, 4);
            W32(0x8CC098, Pick({0u, soup()}));
            Keep g16(0x8CC0A4, 4);
            W32(0x8CC0A4, Pick({0u, soup()}));
            Keep g17(0x8CC0B0, 4);
            W32(0x8CC0B0, Pick({0u, soup()}));
            Keep g18(0x8CC0BC, 4);
            W32(0x8CC0BC, Pick({0u, soup()}));
            Keep g19(0x8CC0C8, 4);
            W32(0x8CC0C8, Pick({0u, soup()}));
            Keep g20(0x8CC0D4, 4);
            W32(0x8CC0D4, Pick({0u, soup()}));
            Keep g21(0x8CC0E0, 4);
            W32(0x8CC0E0, Pick({0u, soup()}));
            Keep g22(0x8CC0EC, 4);
            W32(0x8CC0EC, Pick({0u, soup()}));
            Keep g23(0x8CC0F8, 4);
            W32(0x8CC0F8, Pick({0u, soup()}));
            Keep g24(0x8CC104, 4);
            W32(0x8CC104, Pick({0u, soup()}));
            Keep g25(0x8CC110, 4);
            W32(0x8CC110, Pick({0u, soup()}));
            Keep g26(0x8CC11C, 4);
            W32(0x8CC11C, Pick({0u, soup()}));
            Keep g27(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0070AD70\n", k);
            DT_CASE(c, base, 0070AD70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8CBA38, 4);
            W32(0x8CBA38, Pick({0u, soup()}));
            Keep g1(0x8CBA44, 4);
            W32(0x8CBA44, Pick({0u, soup()}));
            Keep g2(0x8CBA50, 4);
            W32(0x8CBA50, Pick({0u, soup()}));
            Keep g3(0x8CBA5C, 4);
            W32(0x8CBA5C, Pick({0u, soup()}));
            Keep g4(0x8CBA68, 4);
            W32(0x8CBA68, Pick({0u, soup()}));
            Keep g5(0x8CBA74, 4);
            W32(0x8CBA74, Pick({0u, soup()}));
            Keep g6(0x8CBA80, 4);
            W32(0x8CBA80, Pick({0u, soup()}));
            Keep g7(0x8CBA8C, 4);
            W32(0x8CBA8C, Pick({0u, soup()}));
            Keep g8(0x8CBA98, 4);
            W32(0x8CBA98, Pick({0u, soup()}));
            Keep g9(0x8CBAA4, 4);
            W32(0x8CBAA4, Pick({0u, soup()}));
            Keep g10(0x8CBAB0, 4);
            W32(0x8CBAB0, Pick({0u, soup()}));
            Keep g11(0x8CBABC, 4);
            W32(0x8CBABC, Pick({0u, soup()}));
            Keep g12(0x8CBAC8, 4);
            W32(0x8CBAC8, Pick({0u, soup()}));
            Keep g13(0x8CBAD4, 4);
            W32(0x8CBAD4, Pick({0u, soup()}));
            Keep g14(0x8CBAE0, 4);
            W32(0x8CBAE0, Pick({0u, soup()}));
            Keep g15(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0070B8C0\n", k);
            DT_CASE(c, base, 0070B8C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8CBC0C, 4);
            W32(0x8CBC0C, Pick({0u, soup()}));
            Keep g1(0x8CBC18, 4);
            W32(0x8CBC18, Pick({0u, soup()}));
            Keep g2(0x8CBC24, 4);
            W32(0x8CBC24, Pick({0u, soup()}));
            Keep g3(0x8CBC30, 4);
            W32(0x8CBC30, Pick({0u, soup()}));
            Keep g4(0x8CBC3C, 4);
            W32(0x8CBC3C, Pick({0u, soup()}));
            Keep g5(0x8CBC48, 4);
            W32(0x8CBC48, Pick({0u, soup()}));
            Keep g6(0x8CBC54, 4);
            W32(0x8CBC54, Pick({0u, soup()}));
            Keep g7(0x8CBC60, 4);
            W32(0x8CBC60, Pick({0u, soup()}));
            Keep g8(0x8CBC6C, 4);
            W32(0x8CBC6C, Pick({0u, soup()}));
            Keep g9(0x8CBC78, 4);
            W32(0x8CBC78, Pick({0u, soup()}));
            Keep g10(0x8CBC84, 4);
            W32(0x8CBC84, Pick({0u, soup()}));
            Keep g11(0x8CBC90, 4);
            W32(0x8CBC90, Pick({0u, soup()}));
            Keep g12(0x8CBC9C, 4);
            W32(0x8CBC9C, Pick({0u, soup()}));
            Keep g13(0x8CBCA8, 4);
            W32(0x8CBCA8, Pick({0u, soup()}));
            Keep g14(0x8CBCB4, 4);
            W32(0x8CBCB4, Pick({0u, soup()}));
            Keep g15(0x8CBCC0, 4);
            W32(0x8CBCC0, Pick({0u, soup()}));
            Keep g16(0x8CBCCC, 4);
            W32(0x8CBCCC, Pick({0u, soup()}));
            Keep g17(0x8CBCD8, 4);
            W32(0x8CBCD8, Pick({0u, soup()}));
            Keep g18(0x8CBCE4, 4);
            W32(0x8CBCE4, Pick({0u, soup()}));
            Keep g19(0x8CBCF0, 4);
            W32(0x8CBCF0, Pick({0u, soup()}));
            Keep g20(0x8CBCFC, 4);
            W32(0x8CBCFC, Pick({0u, soup()}));
            Keep g21(0x8CBD08, 4);
            W32(0x8CBD08, Pick({0u, soup()}));
            Keep g22(0x8CBD14, 4);
            W32(0x8CBD14, Pick({0u, soup()}));
            Keep g23(0x8CBD20, 4);
            W32(0x8CBD20, Pick({0u, soup()}));
            Keep g24(0x8CBD2C, 4);
            W32(0x8CBD2C, Pick({0u, soup()}));
            Keep g25(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0070BF50\n", k);
            DT_CASE(c, base, 0070BF50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8CBE10, 4);
            W32(0x8CBE10, Pick({0u, soup()}));
            Keep g1(0x8CBE1C, 4);
            W32(0x8CBE1C, Pick({0u, soup()}));
            Keep g2(0x8CBE28, 4);
            W32(0x8CBE28, Pick({0u, soup()}));
            Keep g3(0x8CBE4C, 4);
            W32(0x8CBE4C, Pick({0u, soup()}));
            Keep g4(0x8CBE58, 4);
            W32(0x8CBE58, Pick({0u, soup()}));
            Keep g5(0x8CBE64, 4);
            W32(0x8CBE64, Pick({0u, soup()}));
            Keep g6(0x8CBE70, 4);
            W32(0x8CBE70, Pick({0u, soup()}));
            Keep g7(0x8CBE7C, 4);
            W32(0x8CBE7C, Pick({0u, soup()}));
            Keep g8(0x8CBE88, 4);
            W32(0x8CBE88, Pick({0u, soup()}));
            Keep g9(0x8CBE94, 4);
            W32(0x8CBE94, Pick({0u, soup()}));
            Keep g10(0x8CBEA0, 4);
            W32(0x8CBEA0, Pick({0u, soup()}));
            Keep g11(0x8CBEAC, 4);
            W32(0x8CBEAC, Pick({0u, soup()}));
            Keep g12(0x8CBEC4, 4);
            W32(0x8CBEC4, Pick({0u, soup()}));
            Keep g13(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0070D7D0\n", k);
            DT_CASE(c, base, 0070D7D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8CC134, 4);
            W32(0x8CC134, Pick({0u, soup()}));
            Keep g1(0x8CC140, 4);
            W32(0x8CC140, Pick({0u, soup()}));
            Keep g2(0x8CC14C, 4);
            W32(0x8CC14C, Pick({0u, soup()}));
            Keep g3(0x8CC158, 4);
            W32(0x8CC158, Pick({0u, soup()}));
            Keep g4(0x8CC164, 4);
            W32(0x8CC164, Pick({0u, soup()}));
            Keep g5(0x8CC170, 4);
            W32(0x8CC170, Pick({0u, soup()}));
            Keep g6(0x8CC17C, 4);
            W32(0x8CC17C, Pick({0u, soup()}));
            Keep g7(0x8CC188, 4);
            W32(0x8CC188, Pick({0u, soup()}));
            Keep g8(0x8CC194, 4);
            W32(0x8CC194, Pick({0u, soup()}));
            Keep g9(0x8CC1A0, 4);
            W32(0x8CC1A0, Pick({0u, soup()}));
            Keep g10(0x8CC1AC, 4);
            W32(0x8CC1AC, Pick({0u, soup()}));
            Keep g11(0x8CC1B8, 4);
            W32(0x8CC1B8, Pick({0u, soup()}));
            Keep g12(0x8CC1C4, 4);
            W32(0x8CC1C4, Pick({0u, soup()}));
            Keep g13(0x8CC1D0, 4);
            W32(0x8CC1D0, Pick({0u, soup()}));
            Keep g14(0x8CC1DC, 4);
            W32(0x8CC1DC, Pick({0u, soup()}));
            Keep g15(0x8CC1E8, 4);
            W32(0x8CC1E8, Pick({0u, soup()}));
            Keep g16(0x8CC1F4, 4);
            W32(0x8CC1F4, Pick({0u, soup()}));
            Keep g17(0x8CC200, 4);
            W32(0x8CC200, Pick({0u, soup()}));
            Keep g18(0x8CC20C, 4);
            W32(0x8CC20C, Pick({0u, soup()}));
            Keep g19(0x8CD4DC, 4);
            W32(0x8CD4DC, Pick({0u, soup()}));
            Keep g20(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0070E220\n", k);
            DT_CASE(c, base, 0070E220);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep s3(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s4(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s5(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0056F680\n", k);
            DT_CASE(c, base, 0056F680);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922304, 4);
            W32(0x922304, kStand);
            Keep s1(0x9224F8, 4);
            W32(0x9224F8, kStand);
            Keep s2(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s3(0x922548, 4);
            W32(0x922548, kStand);
            Keep s4(0x922584, 4);
            W32(0x922584, kStand);
            Keep s5(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s7(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s8(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s9(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005715F0\n", k);
            DT_CASE(c, base, 005715F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x922548, 4);
            W32(0x922548, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s6(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s7(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00582B70\n", k);
            DT_CASE(c, base, 00582B70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00588E70\n", k);
            DT_CASE(c, base, 00588E70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00589680\n", k);
            DT_CASE(c, base, 00589680);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8CA660, 4);
            W32(0x8CA660, Pick({0u, soup()}));
            Keep g1(0x8CA66C, 4);
            W32(0x8CA66C, Pick({0u, soup()}));
            Keep g2(0x8CA678, 4);
            W32(0x8CA678, Pick({0u, soup()}));
            Keep g3(0x8CA684, 4);
            W32(0x8CA684, Pick({0u, soup()}));
            Keep g4(0x8CA690, 4);
            W32(0x8CA690, Pick({0u, soup()}));
            Keep g5(0x8CA69C, 4);
            W32(0x8CA69C, Pick({0u, soup()}));
            Keep g6(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00684540\n", k);
            DT_CASE(c, base, 00684540);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8C58C0, 4);
            W32(0x8C58C0, Pick({0u, soup()}));
            Keep g1(0x8C58CC, 4);
            W32(0x8C58CC, Pick({0u, soup()}));
            Keep g2(0x8C58D8, 4);
            W32(0x8C58D8, Pick({0u, soup()}));
            Keep g3(0x8C58E4, 4);
            W32(0x8C58E4, Pick({0u, soup()}));
            Keep g4(0x8C58F0, 4);
            W32(0x8C58F0, Pick({0u, soup()}));
            Keep g5(0x8C58FC, 4);
            W32(0x8C58FC, Pick({0u, soup()}));
            Keep g6(0x8C5908, 4);
            W32(0x8C5908, Pick({0u, soup()}));
            Keep g7(0x8C5914, 4);
            W32(0x8C5914, Pick({0u, soup()}));
            Keep g8(0x8C5920, 4);
            W32(0x8C5920, Pick({0u, soup()}));
            Keep g9(0x8C592C, 4);
            W32(0x8C592C, Pick({0u, soup()}));
            Keep g10(0x8C5938, 4);
            W32(0x8C5938, Pick({0u, soup()}));
            Keep g11(0x8C5944, 4);
            W32(0x8C5944, Pick({0u, soup()}));
            Keep g12(0x8C5950, 4);
            W32(0x8C5950, Pick({0u, soup()}));
            Keep g13(0x8C595C, 4);
            W32(0x8C595C, Pick({0u, soup()}));
            Keep g14(0x8C5968, 4);
            W32(0x8C5968, Pick({0u, soup()}));
            Keep g15(0x8C5974, 4);
            W32(0x8C5974, Pick({0u, soup()}));
            Keep g16(0x8C5980, 4);
            W32(0x8C5980, Pick({0u, soup()}));
            Keep g17(0x8C598C, 4);
            W32(0x8C598C, Pick({0u, soup()}));
            Keep g18(0x8C5998, 4);
            W32(0x8C5998, Pick({0u, soup()}));
            Keep g19(0x8C59A4, 4);
            W32(0x8C59A4, Pick({0u, soup()}));
            Keep g20(0x8C59B0, 4);
            W32(0x8C59B0, Pick({0u, soup()}));
            Keep g21(0x8C59BC, 4);
            W32(0x8C59BC, Pick({0u, soup()}));
            Keep g22(0x8C59C8, 4);
            W32(0x8C59C8, Pick({0u, soup()}));
            Keep g23(0x8C59D4, 4);
            W32(0x8C59D4, Pick({0u, soup()}));
            Keep g24(0x8C59E0, 4);
            W32(0x8C59E0, Pick({0u, soup()}));
            Keep g25(0x8C59EC, 4);
            W32(0x8C59EC, Pick({0u, soup()}));
            Keep g26(0x8C59F8, 4);
            W32(0x8C59F8, Pick({0u, soup()}));
            Keep g27(0x8C5A04, 4);
            W32(0x8C5A04, Pick({0u, soup()}));
            Keep g28(0x8C5A10, 4);
            W32(0x8C5A10, Pick({0u, soup()}));
            Keep g29(0x8C5A1C, 4);
            W32(0x8C5A1C, Pick({0u, soup()}));
            Keep g30(0x8C5A28, 4);
            W32(0x8C5A28, Pick({0u, soup()}));
            Keep g31(0x8C5A34, 4);
            W32(0x8C5A34, Pick({0u, soup()}));
            Keep g32(0x8C5A40, 4);
            W32(0x8C5A40, Pick({0u, soup()}));
            Keep g33(0x8C5A4C, 4);
            W32(0x8C5A4C, Pick({0u, soup()}));
            Keep g34(0x8C5A58, 4);
            W32(0x8C5A58, Pick({0u, soup()}));
            Keep g35(0x8C5A64, 4);
            W32(0x8C5A64, Pick({0u, soup()}));
            Keep g36(0x8C5A70, 4);
            W32(0x8C5A70, Pick({0u, soup()}));
            Keep g37(0x8C5A7C, 4);
            W32(0x8C5A7C, Pick({0u, soup()}));
            Keep g38(0x8C5A88, 4);
            W32(0x8C5A88, Pick({0u, soup()}));
            Keep g39(0x8C5A94, 4);
            W32(0x8C5A94, Pick({0u, soup()}));
            Keep g40(0x8C5AA0, 4);
            W32(0x8C5AA0, Pick({0u, soup()}));
            Keep g41(0x8C5AAC, 4);
            W32(0x8C5AAC, Pick({0u, soup()}));
            Keep g42(0x8C5AB8, 4);
            W32(0x8C5AB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0041B020\n", k);
            DT_CASE(c, base, 0041B020);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s2(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s3(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B94, 4);
            W32(0x922B94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00442B60\n", k);
            DT_CASE(c, base, 00442B60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007851F0\n", k);
            DT_CASE(c, base, 007851F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x922230, 4);
            W32(0x922230, kStand);
            Keep s4(0x922238, 4);
            W32(0x922238, kStand);
            Keep s5(0x922290, 4);
            W32(0x922290, kStand);
            Keep s6(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s7(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s8(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s9(0x922548, 4);
            W32(0x922548, kStand);
            Keep s10(0x922560, 4);
            W32(0x922560, kStand);
            Keep s11(0x922568, 4);
            W32(0x922568, kStand);
            Keep s12(0x922928, 4);
            W32(0x922928, kStand);
            Keep s13(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s14(0x922B38, 4);
            W32(0x922B38, kStand);
            Keep s15(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s16(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047B610\n", k);
            DT_CASE(c, base, 0047B610);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922238, 4);
            W32(0x922238, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x8C6240, 4);
            W32(0x8C6240, Pick({0u, soup()}));
            Keep g1(0x8C6244, 4);
            W32(0x8C6244, Pick({0u, soup()}));
            Keep g2(0x8C6248, 4);
            W32(0x8C6248, Pick({0u, soup()}));
            Keep g3(0x8C6250, 4);
            W32(0x8C6250, Pick({0u, soup()}));
            Keep g4(0x8C6254, 4);
            W32(0x8C6254, Pick({0u, soup()}));
            Keep g5(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g6(0x921D18, 4);
            W32(0x921D18, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048BC55\n", k);
            DT_CASE(c, base, 0048BC55);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922238, 4);
            W32(0x922238, kStand);
            Keep s4(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x8C6240, 4);
            W32(0x8C6240, Pick({0u, soup()}));
            Keep g1(0x8C6244, 4);
            W32(0x8C6244, Pick({0u, soup()}));
            Keep g2(0x8C6248, 4);
            W32(0x8C6248, Pick({0u, soup()}));
            Keep g3(0x8C6250, 4);
            W32(0x8C6250, Pick({0u, soup()}));
            Keep g4(0x8C6254, 4);
            W32(0x8C6254, Pick({0u, soup()}));
            Keep g5(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g6(0x921D18, 4);
            W32(0x921D18, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048C570\n", k);
            DT_CASE(c, base, 0048C570);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8C6B20, 4);
            W32(0x8C6B20, Pick({0u, soup()}));
            Keep g1(0x8C6B2C, 4);
            W32(0x8C6B2C, Pick({0u, soup()}));
            Keep g2(0x8C6B38, 4);
            W32(0x8C6B38, Pick({0u, soup()}));
            Keep g3(0x8C6B44, 4);
            W32(0x8C6B44, Pick({0u, soup()}));
            Keep g4(0x8C6B50, 4);
            W32(0x8C6B50, Pick({0u, soup()}));
            Keep g5(0x8C6B5C, 4);
            W32(0x8C6B5C, Pick({0u, soup()}));
            Keep g6(0x8C6B68, 4);
            W32(0x8C6B68, Pick({0u, soup()}));
            Keep g7(0x8C6B74, 4);
            W32(0x8C6B74, Pick({0u, soup()}));
            Keep g8(0x8C6B80, 4);
            W32(0x8C6B80, Pick({0u, soup()}));
            Keep g9(0x8C6B8C, 4);
            W32(0x8C6B8C, Pick({0u, soup()}));
            Keep g10(0x8C6B98, 4);
            W32(0x8C6B98, Pick({0u, soup()}));
            Keep g11(0x8C6BA4, 4);
            W32(0x8C6BA4, Pick({0u, soup()}));
            Keep g12(0x8C6BB0, 4);
            W32(0x8C6BB0, Pick({0u, soup()}));
            Keep g13(0x8C6BBC, 4);
            W32(0x8C6BBC, Pick({0u, soup()}));
            Keep g14(0x8C6BC8, 4);
            W32(0x8C6BC8, Pick({0u, soup()}));
            Keep g15(0x8C6BD4, 4);
            W32(0x8C6BD4, Pick({0u, soup()}));
            Keep g16(0x8C6BE0, 4);
            W32(0x8C6BE0, Pick({0u, soup()}));
            Keep g17(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00498890\n", k);
            DT_CASE(c, base, 00498890);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8C9E48, 4);
            W32(0x8C9E48, Pick({0u, soup()}));
            Keep g1(0x8C9E54, 4);
            W32(0x8C9E54, Pick({0u, soup()}));
            Keep g2(0x8C9E60, 4);
            W32(0x8C9E60, Pick({0u, soup()}));
            Keep g3(0x8C9E6C, 4);
            W32(0x8C9E6C, Pick({0u, soup()}));
            Keep g4(0x8C9E78, 4);
            W32(0x8C9E78, Pick({0u, soup()}));
            Keep g5(0x8C9E84, 4);
            W32(0x8C9E84, Pick({0u, soup()}));
            Keep g6(0x8C9E90, 4);
            W32(0x8C9E90, Pick({0u, soup()}));
            Keep g7(0x8C9E9C, 4);
            W32(0x8C9E9C, Pick({0u, soup()}));
            Keep g8(0x8C9EA8, 4);
            W32(0x8C9EA8, Pick({0u, soup()}));
            Keep g9(0x8C9EB4, 4);
            W32(0x8C9EB4, Pick({0u, soup()}));
            Keep g10(0x8C9EC0, 4);
            W32(0x8C9EC0, Pick({0u, soup()}));
            Keep g11(0x8C9ECC, 4);
            W32(0x8C9ECC, Pick({0u, soup()}));
            Keep g12(0x8C9ED8, 4);
            W32(0x8C9ED8, Pick({0u, soup()}));
            Keep g13(0x8C9EE4, 4);
            W32(0x8C9EE4, Pick({0u, soup()}));
            Keep g14(0x8C9EF0, 4);
            W32(0x8C9EF0, Pick({0u, soup()}));
            Keep g15(0x8C9EFC, 4);
            W32(0x8C9EFC, Pick({0u, soup()}));
            Keep g16(0x8C9F08, 4);
            W32(0x8C9F08, Pick({0u, soup()}));
            Keep g17(0x8C9F14, 4);
            W32(0x8C9F14, Pick({0u, soup()}));
            Keep g18(0x8C9F20, 4);
            W32(0x8C9F20, Pick({0u, soup()}));
            Keep g19(0x8C9F2C, 4);
            W32(0x8C9F2C, Pick({0u, soup()}));
            Keep g20(0x8C9F38, 4);
            W32(0x8C9F38, Pick({0u, soup()}));
            Keep g21(0x8C9F44, 4);
            W32(0x8C9F44, Pick({0u, soup()}));
            Keep g22(0x8C9F50, 4);
            W32(0x8C9F50, Pick({0u, soup()}));
            Keep g23(0x8C9F5C, 4);
            W32(0x8C9F5C, Pick({0u, soup()}));
            Keep g24(0x8C9F68, 4);
            W32(0x8C9F68, Pick({0u, soup()}));
            Keep g25(0x8C9F74, 4);
            W32(0x8C9F74, Pick({0u, soup()}));
            Keep g26(0x8C9F80, 4);
            W32(0x8C9F80, Pick({0u, soup()}));
            Keep g27(0x8C9F8C, 4);
            W32(0x8C9F8C, Pick({0u, soup()}));
            Keep g28(0x8C9F98, 4);
            W32(0x8C9F98, Pick({0u, soup()}));
            Keep g29(0x8C9FA4, 4);
            W32(0x8C9FA4, Pick({0u, soup()}));
            Keep g30(0x8C9FB0, 4);
            W32(0x8C9FB0, Pick({0u, soup()}));
            Keep g31(0x8C9FBC, 4);
            W32(0x8C9FBC, Pick({0u, soup()}));
            Keep g32(0x8C9FC8, 4);
            W32(0x8C9FC8, Pick({0u, soup()}));
            Keep g33(0x8C9FD4, 4);
            W32(0x8C9FD4, Pick({0u, soup()}));
            Keep g34(0x8C9FE0, 4);
            W32(0x8C9FE0, Pick({0u, soup()}));
            Keep g35(0x8C9FEC, 4);
            W32(0x8C9FEC, Pick({0u, soup()}));
            Keep g36(0x8C9FF8, 4);
            W32(0x8C9FF8, Pick({0u, soup()}));
            Keep g37(0x8CA004, 4);
            W32(0x8CA004, Pick({0u, soup()}));
            Keep g38(0x8CA010, 4);
            W32(0x8CA010, Pick({0u, soup()}));
            Keep g39(0x8CA01C, 4);
            W32(0x8CA01C, Pick({0u, soup()}));
            Keep g40(0x8CA028, 4);
            W32(0x8CA028, Pick({0u, soup()}));
            Keep g41(0x8CA034, 4);
            W32(0x8CA034, Pick({0u, soup()}));
            Keep g42(0x8CA040, 4);
            W32(0x8CA040, Pick({0u, soup()}));
            Keep g43(0x8CA04C, 4);
            W32(0x8CA04C, Pick({0u, soup()}));
            Keep g44(0x8CA058, 4);
            W32(0x8CA058, Pick({0u, soup()}));
            Keep g45(0x8CA064, 4);
            W32(0x8CA064, Pick({0u, soup()}));
            Keep g46(0x8CA070, 4);
            W32(0x8CA070, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00608FB0\n", k);
            DT_CASE(c, base, 00608FB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s3(0x922548, 4);
            W32(0x922548, kStand);
            Keep s4(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s5(0x922620, 4);
            W32(0x922620, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s9(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s10(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050DC40\n", k);
            DT_CASE(c, base, 0050DC40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8C866C, 4);
            W32(0x8C866C, Pick({0u, soup()}));
            Keep g1(0x8C8678, 4);
            W32(0x8C8678, Pick({0u, soup()}));
            Keep g2(0x8C8684, 4);
            W32(0x8C8684, Pick({0u, soup()}));
            Keep g3(0x8C8690, 4);
            W32(0x8C8690, Pick({0u, soup()}));
            Keep g4(0x8C869C, 4);
            W32(0x8C869C, Pick({0u, soup()}));
            Keep g5(0x8C86A8, 4);
            W32(0x8C86A8, Pick({0u, soup()}));
            Keep g6(0x8C86B4, 4);
            W32(0x8C86B4, Pick({0u, soup()}));
            Keep g7(0x8C86C0, 4);
            W32(0x8C86C0, Pick({0u, soup()}));
            Keep g8(0x8C86CC, 4);
            W32(0x8C86CC, Pick({0u, soup()}));
            Keep g9(0x8C86D8, 4);
            W32(0x8C86D8, Pick({0u, soup()}));
            Keep g10(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0051B7B0\n", k);
            DT_CASE(c, base, 0051B7B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052A470\n", k);
            DT_CASE(c, base, 0052A470);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922268, 4);
            W32(0x922268, kStand);
            Keep s4(0x922284, 4);
            W32(0x922284, kStand);
            Keep s5(0x922290, 4);
            W32(0x922290, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006B81F0\n", k);
            DT_CASE(c, base, 006B81F0);
        }
        if (k < 0)
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922268, 4);
            W32(0x922268, kStand);
            Keep s4(0x922284, 4);
            W32(0x922284, kStand);
            Keep s5(0x922290, 4);
            W32(0x922290, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006B86E5\n", k);
            DT_CASE(c, base, 006B86E5);
        }
        if (k < 0)
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922268, 4);
            W32(0x922268, kStand);
            Keep s4(0x922284, 4);
            W32(0x922284, kStand);
            Keep s5(0x922290, 4);
            W32(0x922290, kStand);
            Keep s6(0x922540, 4);
            W32(0x922540, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005E3EA5\n", k);
            DT_CASE(c, base, 005E3EA5);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007A8280\n", k);
            DT_CASE(c, base, 007A8280);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8C6358, 4);
            W32(0x8C6358, Pick({0u, soup()}));
            Keep g1(0x8C6364, 4);
            W32(0x8C6364, Pick({0u, soup()}));
            Keep g2(0x8C6370, 4);
            W32(0x8C6370, Pick({0u, soup()}));
            Keep g3(0x8C637C, 4);
            W32(0x8C637C, Pick({0u, soup()}));
            Keep g4(0x8C6388, 4);
            W32(0x8C6388, Pick({0u, soup()}));
            Keep g5(0x8C6394, 4);
            W32(0x8C6394, Pick({0u, soup()}));
            Keep g6(0x8C63A0, 4);
            W32(0x8C63A0, Pick({0u, soup()}));
            Keep g7(0x8C63AC, 4);
            W32(0x8C63AC, Pick({0u, soup()}));
            Keep g8(0x8C63B8, 4);
            W32(0x8C63B8, Pick({0u, soup()}));
            Keep g9(0x8C63C4, 4);
            W32(0x8C63C4, Pick({0u, soup()}));
            Keep g10(0x8C63D0, 4);
            W32(0x8C63D0, Pick({0u, soup()}));
            Keep g11(0x8C63DC, 4);
            W32(0x8C63DC, Pick({0u, soup()}));
            Keep g12(0x8C63E8, 4);
            W32(0x8C63E8, Pick({0u, soup()}));
            Keep g13(0x8C63F4, 4);
            W32(0x8C63F4, Pick({0u, soup()}));
            Keep g14(0x8C6400, 4);
            W32(0x8C6400, Pick({0u, soup()}));
            Keep g15(0x8C640C, 4);
            W32(0x8C640C, Pick({0u, soup()}));
            Keep g16(0x8C6418, 4);
            W32(0x8C6418, Pick({0u, soup()}));
            Keep g17(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00499BE0\n", k);
            DT_CASE(c, base, 00499BE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8C6424, 4);
            W32(0x8C6424, Pick({0u, soup()}));
            Keep g1(0x8C6430, 4);
            W32(0x8C6430, Pick({0u, soup()}));
            Keep g2(0x8C643C, 4);
            W32(0x8C643C, Pick({0u, soup()}));
            Keep g3(0x8C6448, 4);
            W32(0x8C6448, Pick({0u, soup()}));
            Keep g4(0x8C6454, 4);
            W32(0x8C6454, Pick({0u, soup()}));
            Keep g5(0x8C6460, 4);
            W32(0x8C6460, Pick({0u, soup()}));
            Keep g6(0x8C646C, 4);
            W32(0x8C646C, Pick({0u, soup()}));
            Keep g7(0x8C6478, 4);
            W32(0x8C6478, Pick({0u, soup()}));
            Keep g8(0x8C6484, 4);
            W32(0x8C6484, Pick({0u, soup()}));
            Keep g9(0x8C6490, 4);
            W32(0x8C6490, Pick({0u, soup()}));
            Keep g10(0x8C649C, 4);
            W32(0x8C649C, Pick({0u, soup()}));
            Keep g11(0x8C64A8, 4);
            W32(0x8C64A8, Pick({0u, soup()}));
            Keep g12(0x8C64B4, 4);
            W32(0x8C64B4, Pick({0u, soup()}));
            Keep g13(0x8C64C0, 4);
            W32(0x8C64C0, Pick({0u, soup()}));
            Keep g14(0x8C64CC, 4);
            W32(0x8C64CC, Pick({0u, soup()}));
            Keep g15(0x8C64D8, 4);
            W32(0x8C64D8, Pick({0u, soup()}));
            Keep g16(0x8C64E4, 4);
            W32(0x8C64E4, Pick({0u, soup()}));
            Keep g17(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0049A2D0\n", k);
            DT_CASE(c, base, 0049A2D0);
        }
    }
}
