// made-up cases for the functions of agent 1, round 81 (src/decomp/script/*_a1_r81.cpp): soup frames (ecx a
// pointer into the soup), with every script interface slot the function calls (0x922xxx) kept and pointed at a
// stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it reads or writes
// kept and set to 0 or a soup block. The stand-ins answer 0, 1 or a soup block (dt::g_seq); every run ends at the
// 36th stand-in call at the latest (dt::g_end_after), so a loop that calls out ends.

DT_FN(006DB740) DT_FN(006E3860) DT_FN(006EFAE0) DT_FN(006F11D0) DT_FN(006F1620) DT_FN(006F2140) DT_FN(006F4040)
DT_FN(006F8E50) DT_FN(006F9320) DT_FN(006F9F60) DT_FN(006FB710) DT_FN(0071ABC0) DT_FN(0071FA10) DT_FN(0071FEA0)
DT_FN(00721D30) DT_FN(00724D00) DT_FN(00727358) DT_FN(00727650) DT_FN(00728460) DT_FN(0072EB10) DT_FN(0041F4A0)
DT_FN(00420270) DT_FN(004286D0) DT_FN(0042A4D0) DT_FN(00433C30) DT_FN(00436120) DT_FN(0043DA10) DT_FN(004468D0)
DT_FN(00447F30) DT_FN(0044DA60) DT_FN(004549D3) DT_FN(0046DED0) DT_FN(0046E320) DT_FN(00477A40) DT_FN(00480F10)
DT_FN(00481520) DT_FN(0049B98A) DT_FN(004A9390) DT_FN(004A97A0) DT_FN(004F35C0) DT_FN(004F95E0) DT_FN(004F99F0)
DT_FN(004FD090) DT_FN(004FEC00) DT_FN(00501DD0) DT_FN(005051A0) DT_FN(0050D490) DT_FN(0050EB10) DT_FN(00511160)
DT_FN(00511520) DT_FN(00513E30) DT_FN(00515AE0) DT_FN(0051C390) DT_FN(0051C780) DT_FN(0051E570) DT_FN(005223E0)
DT_FN(005279C0) DT_FN(00528E40) DT_FN(0052AFE0) DT_FN(005C18D0) DT_FN(005C5690) DT_FN(005C5A60) DT_FN(005CAC88)
DT_FN(005CE690) DT_FN(005D1BE0) DT_FN(005D2340) DT_FN(005D38D0) DT_FN(005D50E0) DT_FN(005D6780) DT_FN(005DADF0)
DT_FN(005DDD80) DT_FN(005DEDF0) DT_FN(005DFA20) DT_FN(005E1620) DT_FN(005E6570) DT_FN(005EA7D0) DT_FN(005F16DD)
DT_FN(006660C0) DT_FN(006714A0) DT_FN(00671E58) DT_FN(00689A90) DT_FN(0068F9C0) DT_FN(0069AA90) DT_FN(0069B0D0)
DT_FN(006A4B00) DT_FN(006A56CD) DT_FN(006A8FA0) DT_FN(006AE3C0) DT_FN(006B2020) DT_FN(006B23F0) DT_FN(006C3400)
DT_FN(006C40B0) DT_FN(006C4500) DT_FN(006C4910) DT_FN(006CF510) DT_FN(004B3FD0) DT_FN(004BFAD0) DT_FN(004BFE40)
DT_FN(004C2E30) DT_FN(004C4D70) DT_FN(004C6200) DT_FN(004D0F09) DT_FN(004DC94D) DT_FN(00762230) DT_FN(00764110)
DT_FN(0076EA00) DT_FN(0076F940) DT_FN(007798D0) DT_FN(0077D2D0) DT_FN(00780F90) DT_FN(007869B0) DT_FN(00786D10)
DT_FN(007876C0) DT_FN(00787AF0) DT_FN(00537EC0) DT_FN(00538620) DT_FN(00538A00) DT_FN(0053BEE0) DT_FN(00541D40)
DT_FN(00542F2D) DT_FN(00547EF0) DT_FN(0054B660) DT_FN(0054FAF0) DT_FN(00552020) DT_FN(005520B6) DT_FN(00553030)
DT_FN(00553870) DT_FN(0056CEA0) DT_FN(0056D290) DT_FN(00572030) DT_FN(00575770) DT_FN(00579DD0) DT_FN(0058D8F7)
DT_FN(005AAA80) DT_FN(005AB1A0) DT_FN(0060FB40) DT_FN(00610D20) DT_FN(00615C90) DT_FN(0061FB50) DT_FN(006256E0)
DT_FN(0062C870) DT_FN(00640CA0) DT_FN(006539A0) DT_FN(0065C1A0) DT_FN(00796730) DT_FN(0079B640) DT_FN(00752A90)
DT_FN(00753A50) DT_FN(00756030)

DT_FN(004B6D20) DT_FN(00788A40)
DT_SUITE(a1_r81) {
    using namespace dt;
    g_rng = 0xA1810081ull;  // the same cases whatever suites ran before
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
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x92249C, 4);
            W32(0x92249C, kStand);
            Keep s4(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s5(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s6(0x922540, 4);
            W32(0x922540, kStand);
            Keep s7(0x922684, 4);
            W32(0x922684, kStand);
            Keep s8(0x922794, 4);
            W32(0x922794, kStand);
            Keep s9(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s10(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s13(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006DB740\n", k);
            DT_CASE(c, base, 006DB740);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x9222F4, 4);
            W32(0x9222F4, kStand);
            Keep s2(0x922860, 4);
            W32(0x922860, kStand);
            Keep s3(0x922868, 4);
            W32(0x922868, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006E3860\n", k);
            DT_CASE(c, base, 006E3860);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x92249C, 4);
            W32(0x92249C, kStand);
            Keep s2(0x922520, 4);
            W32(0x922520, kStand);
            Keep s3(0x922688, 4);
            W32(0x922688, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s6(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s7(0x922C8C, 4);
            W32(0x922C8C, kStand);
            Keep s8(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s9(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s10(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s11(0x922D2C, 4);
            W32(0x922D2C, kStand);
            Keep s12(0x922DF4, 4);
            W32(0x922DF4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006EFAE0\n", k);
            DT_CASE(c, base, 006EFAE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x92219C, 4);
            W32(0x92219C, kStand);
            Keep s2(0x9221A0, 4);
            W32(0x9221A0, kStand);
            Keep s3(0x9222CC, 4);
            W32(0x9222CC, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s6(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006F11D0\n", k);
            DT_CASE(c, base, 006F11D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922220, 4);
            W32(0x922220, kStand);
            Keep s3(0x92249C, 4);
            W32(0x92249C, kStand);
            Keep s4(0x922518, 4);
            W32(0x922518, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006F1620\n", k);
            DT_CASE(c, base, 006F1620);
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
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922794, 4);
            W32(0x922794, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922B4C, 4);
            W32(0x922B4C, kStand);
            Keep s9(0x922B54, 4);
            W32(0x922B54, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006F2140\n", k);
            DT_CASE(c, base, 006F2140);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006F4040\n", k);
            DT_CASE(c, base, 006F4040);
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
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x92249C, 4);
            W32(0x92249C, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922574, 4);
            W32(0x922574, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922A30, 4);
            W32(0x922A30, kStand);
            Keep s8(0x922A34, 4);
            W32(0x922A34, kStand);
            Keep s9(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s10(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s11(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s12(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s13(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s14(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006F8E50\n", k);
            DT_CASE(c, base, 006F8E50);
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
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s4(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s5(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s6(0x922574, 4);
            W32(0x922574, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006F9320\n", k);
            DT_CASE(c, base, 006F9320);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s2(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s3(0x922574, 4);
            W32(0x922574, kStand);
            Keep s4(0x9227AC, 4);
            W32(0x9227AC, kStand);
            Keep s5(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006F9F60\n", k);
            DT_CASE(c, base, 006F9F60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006FB710\n", k);
            DT_CASE(c, base, 006FB710);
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
            Keep s2(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s5(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s6(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s7(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s8(0x922880, 4);
            W32(0x922880, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s11(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep s12(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s13(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0071ABC0\n", k);
            DT_CASE(c, base, 0071ABC0);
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
            Keep s2(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s3(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s4(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s5(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s6(0x922880, 4);
            W32(0x922880, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0071FA10\n", k);
            DT_CASE(c, base, 0071FA10);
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
            Keep s3(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s4(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s5(0x922880, 4);
            W32(0x922880, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0071FEA0\n", k);
            DT_CASE(c, base, 0071FEA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s2(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s3(0x922620, 4);
            W32(0x922620, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x8CBA5C, 4);
            W32(0x8CBA5C, Pick({0u, soup()}));
            Keep g1(0x8CBAEC, 4);
            W32(0x8CBAEC, Pick({0u, soup()}));
            Keep g2(0x8CBC30, 4);
            W32(0x8CBC30, Pick({0u, soup()}));
            Keep g3(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00721D30\n", k);
            DT_CASE(c, base, 00721D30);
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
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s7(0x922880, 4);
            W32(0x922880, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00724D00\n", k);
            DT_CASE(c, base, 00724D00);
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
            Keep s2(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s3(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00727358\n", k);
            DT_CASE(c, base, 00727358);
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
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00727650\n", k);
            DT_CASE(c, base, 00727650);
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
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x92249C, 4);
            W32(0x92249C, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s9(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s10(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00728460\n", k);
            DT_CASE(c, base, 00728460);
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
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0072EB10\n", k);
            DT_CASE(c, base, 0072EB10);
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
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep s3(0x922284, 4);
            W32(0x922284, kStand);
            Keep s4(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0041F4A0\n", k);
            DT_CASE(c, base, 0041F4A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922558, 4);
            W32(0x922558, kStand);
            Keep s3(0x922684, 4);
            W32(0x922684, kStand);
            Keep s4(0x922688, 4);
            W32(0x922688, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s7(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s8(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s9(0x922DF0, 4);
            W32(0x922DF0, kStand);
            Keep s10(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep s11(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00420270\n", k);
            DT_CASE(c, base, 00420270);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s1(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s2(0x9224C4, 4);
            W32(0x9224C4, kStand);
            Keep s3(0x9225E4, 4);
            W32(0x9225E4, kStand);
            Keep s4(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s7(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x8C5848, 4);
            W32(0x8C5848, Pick({0u, soup()}));
            Keep g1(0x8C5860, 4);
            W32(0x8C5860, Pick({0u, soup()}));
            Keep g2(0x8C586C, 4);
            W32(0x8C586C, Pick({0u, soup()}));
            Keep g3(0x8C5878, 4);
            W32(0x8C5878, Pick({0u, soup()}));
            Keep g4(0x8C5884, 4);
            W32(0x8C5884, Pick({0u, soup()}));
            Keep g5(0x8C5890, 4);
            W32(0x8C5890, Pick({0u, soup()}));
            Keep g6(0x8C589C, 4);
            W32(0x8C589C, Pick({0u, soup()}));
            Keep g7(0x8C58B4, 4);
            W32(0x8C58B4, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004286D0\n", k);
            DT_CASE(c, base, 004286D0);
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
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep s3(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s7(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s8(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0042A4D0\n", k);
            DT_CASE(c, base, 0042A4D0);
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
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s4(0x922338, 4);
            W32(0x922338, kStand);
            Keep s5(0x9223FC, 4);
            W32(0x9223FC, kStand);
            Keep s6(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s7(0x922574, 4);
            W32(0x922574, kStand);
            Keep s8(0x922684, 4);
            W32(0x922684, kStand);
            Keep s9(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s10(0x922710, 4);
            W32(0x922710, kStand);
            Keep s11(0x922790, 4);
            W32(0x922790, kStand);
            Keep s12(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s13(0x922928, 4);
            W32(0x922928, kStand);
            Keep s14(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s15(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep g0(0x8C59E0, 4);
            W32(0x8C59E0, Pick({0u, soup()}));
            Keep g1(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g2(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00433C30\n", k);
            DT_CASE(c, base, 00433C30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922288, 4);
            W32(0x922288, kStand);
            Keep s3(0x92228C, 4);
            W32(0x92228C, kStand);
            Keep s4(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s5(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s6(0x922494, 4);
            W32(0x922494, kStand);
            Keep s7(0x922540, 4);
            W32(0x922540, kStand);
            Keep s8(0x922544, 4);
            W32(0x922544, kStand);
            Keep s9(0x922548, 4);
            W32(0x922548, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s12(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s13(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00436120\n", k);
            DT_CASE(c, base, 00436120);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep s4(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0043DA10\n", k);
            DT_CASE(c, base, 0043DA10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s4(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s5(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s6(0x922428, 4);
            W32(0x922428, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s9(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004468D0\n", k);
            DT_CASE(c, base, 004468D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x922238, 4);
            W32(0x922238, kStand);
            Keep s4(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s5(0x922444, 4);
            W32(0x922444, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00447F30\n", k);
            DT_CASE(c, base, 00447F30);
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
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s4(0x922880, 4);
            W32(0x922880, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0044DA60\n", k);
            DT_CASE(c, base, 0044DA60);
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
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep s3(0x922D6C, 4);
            W32(0x922D6C, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004549D3\n", k);
            DT_CASE(c, base, 004549D3);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s4(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s5(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s6(0x922574, 4);
            W32(0x922574, kStand);
            Keep s7(0x922A30, 4);
            W32(0x922A30, kStand);
            Keep s8(0x922A34, 4);
            W32(0x922A34, kStand);
            Keep s9(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s10(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s11(0x922DF0, 4);
            W32(0x922DF0, kStand);
            Keep s12(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep s13(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046DED0\n", k);
            DT_CASE(c, base, 0046DED0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922494, 4);
            W32(0x922494, kStand);
            Keep s2(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s3(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep s4(0x922570, 4);
            W32(0x922570, kStand);
            Keep s5(0x922794, 4);
            W32(0x922794, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046E320\n", k);
            DT_CASE(c, base, 0046E320);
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
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x922688, 4);
            W32(0x922688, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00477A40\n", k);
            DT_CASE(c, base, 00477A40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s3(0x922428, 4);
            W32(0x922428, kStand);
            Keep s4(0x922624, 4);
            W32(0x922624, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00480F10\n", k);
            DT_CASE(c, base, 00480F10);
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
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922320, 4);
            W32(0x922320, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00481520\n", k);
            DT_CASE(c, base, 00481520);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s3(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s4(0x922688, 4);
            W32(0x922688, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0049B98A\n", k);
            DT_CASE(c, base, 0049B98A);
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
            Keep s2(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s3(0x922880, 4);
            W32(0x922880, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922AF0, 4);
            W32(0x922AF0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004A9390\n", k);
            DT_CASE(c, base, 004A9390);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922284, 4);
            W32(0x922284, kStand);
            Keep s2(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s3(0x922828, 4);
            W32(0x922828, kStand);
            Keep s4(0x92282C, 4);
            W32(0x92282C, kStand);
            Keep s5(0x922830, 4);
            W32(0x922830, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922A40, 4);
            W32(0x922A40, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004A97A0\n", k);
            DT_CASE(c, base, 004A97A0);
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
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922268, 4);
            W32(0x922268, kStand);
            Keep s4(0x922290, 4);
            W32(0x922290, kStand);
            Keep s5(0x922414, 4);
            W32(0x922414, kStand);
            Keep s6(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s7(0x922794, 4);
            W32(0x922794, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s10(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F35C0\n", k);
            DT_CASE(c, base, 004F35C0);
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
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep s3(0x922260, 4);
            W32(0x922260, kStand);
            Keep s4(0x922268, 4);
            W32(0x922268, kStand);
            Keep s5(0x922890, 4);
            W32(0x922890, kStand);
            Keep s6(0x922894, 4);
            W32(0x922894, kStand);
            Keep s7(0x9228A4, 4);
            W32(0x9228A4, kStand);
            Keep s8(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s9(0x9228D4, 4);
            W32(0x9228D4, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F95E0\n", k);
            DT_CASE(c, base, 004F95E0);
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
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep s3(0x922260, 4);
            W32(0x922260, kStand);
            Keep s4(0x922268, 4);
            W32(0x922268, kStand);
            Keep s5(0x922428, 4);
            W32(0x922428, kStand);
            Keep s6(0x922890, 4);
            W32(0x922890, kStand);
            Keep s7(0x922894, 4);
            W32(0x922894, kStand);
            Keep s8(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s9(0x9228D0, 4);
            W32(0x9228D0, kStand);
            Keep s10(0x9228D4, 4);
            W32(0x9228D4, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep s12(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F99F0\n", k);
            DT_CASE(c, base, 004F99F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s2(0x922328, 4);
            W32(0x922328, kStand);
            Keep s3(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s4(0x9224E0, 4);
            W32(0x9224E0, kStand);
            Keep s5(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s6(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s7(0x922620, 4);
            W32(0x922620, kStand);
            Keep s8(0x9228B0, 4);
            W32(0x9228B0, kStand);
            Keep s9(0x9228B4, 4);
            W32(0x9228B4, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s12(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x8C8204, 4);
            W32(0x8C8204, Pick({0u, soup()}));
            Keep g1(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FD090\n", k);
            DT_CASE(c, base, 004FD090);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s2(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s3(0x922880, 4);
            W32(0x922880, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s6(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep s7(0x922C2C, 4);
            W32(0x922C2C, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FEC00\n", k);
            DT_CASE(c, base, 004FEC00);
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
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s8(0x922B88, 4);
            W32(0x922B88, kStand);
            Keep s9(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s10(0x922CA4, 4);
            W32(0x922CA4, kStand);
            Keep s11(0x922CAC, 4);
            W32(0x922CAC, kStand);
            Keep s12(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s13(0x922D2C, 4);
            W32(0x922D2C, kStand);
            Keep s14(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep s15(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00501DD0\n", k);
            DT_CASE(c, base, 00501DD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922210, 4);
            W32(0x922210, kStand);
            Keep s4(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s5(0x922688, 4);
            W32(0x922688, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005051A0\n", k);
            DT_CASE(c, base, 005051A0);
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
            Keep s2(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s3(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s4(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s5(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s6(0x922880, 4);
            W32(0x922880, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s9(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050D490\n", k);
            DT_CASE(c, base, 0050D490);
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
            Keep s4(0x922880, 4);
            W32(0x922880, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s7(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep s8(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050EB10\n", k);
            DT_CASE(c, base, 0050EB10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00511160\n", k);
            DT_CASE(c, base, 00511160);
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
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x92249C, 4);
            W32(0x92249C, kStand);
            Keep s4(0x922688, 4);
            W32(0x922688, kStand);
            Keep s5(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s6(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s9(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g1(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00511520\n", k);
            DT_CASE(c, base, 00511520);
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
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00513E30\n", k);
            DT_CASE(c, base, 00513E30);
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
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922210, 4);
            W32(0x922210, kStand);
            Keep s4(0x922688, 4);
            W32(0x922688, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s7(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s8(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00515AE0\n", k);
            DT_CASE(c, base, 00515AE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922548, 4);
            W32(0x922548, kStand);
            Keep s5(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s9(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s10(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0051C390\n", k);
            DT_CASE(c, base, 0051C390);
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
            Keep s2(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g1(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0051C780\n", k);
            DT_CASE(c, base, 0051C780);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922558, 4);
            W32(0x922558, kStand);
            Keep s1(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s2(0x922570, 4);
            W32(0x922570, kStand);
            Keep s3(0x922890, 4);
            W32(0x922890, kStand);
            Keep s4(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s7(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0051E570\n", k);
            DT_CASE(c, base, 0051E570);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922168, 4);
            W32(0x922168, kStand);
            Keep s1(0x92218C, 4);
            W32(0x92218C, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s4(0x922530, 4);
            W32(0x922530, kStand);
            Keep s5(0x922884, 4);
            W32(0x922884, kStand);
            Keep s6(0x922888, 4);
            W32(0x922888, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005223E0\n", k);
            DT_CASE(c, base, 005223E0);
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
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep s3(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s4(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s5(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s6(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005279C0\n", k);
            DT_CASE(c, base, 005279C0);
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
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00528E40\n", k);
            DT_CASE(c, base, 00528E40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922200, 4);
            W32(0x922200, kStand);
            Keep s2(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s3(0x922360, 4);
            W32(0x922360, kStand);
            Keep s4(0x92244C, 4);
            W32(0x92244C, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052AFE0\n", k);
            DT_CASE(c, base, 0052AFE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922308, 4);
            W32(0x922308, kStand);
            Keep s3(0x922444, 4);
            W32(0x922444, kStand);
            Keep s4(0x922564, 4);
            W32(0x922564, kStand);
            Keep s5(0x922568, 4);
            W32(0x922568, kStand);
            Keep s6(0x922570, 4);
            W32(0x922570, kStand);
            Keep s7(0x922574, 4);
            W32(0x922574, kStand);
            Keep s8(0x922794, 4);
            W32(0x922794, kStand);
            Keep s9(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921ED0, 4);
            W32(0x921ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005C18D0\n", k);
            DT_CASE(c, base, 005C18D0);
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
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x922618, 4);
            W32(0x922618, kStand);
            Keep s5(0x922688, 4);
            W32(0x922688, kStand);
            Keep s6(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922D2C, 4);
            W32(0x922D2C, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005C5690\n", k);
            DT_CASE(c, base, 005C5690);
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
            Keep s2(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005C5A60\n", k);
            DT_CASE(c, base, 005C5A60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s2(0x922220, 4);
            W32(0x922220, kStand);
            Keep s3(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s4(0x922688, 4);
            W32(0x922688, kStand);
            Keep s5(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005CAC88\n", k);
            DT_CASE(c, base, 005CAC88);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x9225A4, 4);
            W32(0x9225A4, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005CE690\n", k);
            DT_CASE(c, base, 005CE690);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922300, 4);
            W32(0x922300, kStand);
            Keep s2(0x922494, 4);
            W32(0x922494, kStand);
            Keep s3(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922548, 4);
            W32(0x922548, kStand);
            Keep s6(0x922584, 4);
            W32(0x922584, kStand);
            Keep s7(0x922590, 4);
            W32(0x922590, kStand);
            Keep s8(0x9225A0, 4);
            W32(0x9225A0, kStand);
            Keep s9(0x9225A4, 4);
            W32(0x9225A4, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s12(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005D1BE0\n", k);
            DT_CASE(c, base, 005D1BE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x92221C, 4);
            W32(0x92221C, kStand);
            Keep s3(0x922220, 4);
            W32(0x922220, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s8(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005D2340\n", k);
            DT_CASE(c, base, 005D2340);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x922230, 4);
            W32(0x922230, kStand);
            Keep s4(0x922444, 4);
            W32(0x922444, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922568, 4);
            W32(0x922568, kStand);
            Keep s7(0x922794, 4);
            W32(0x922794, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            Keep g1(0x921ED0, 4);
            W32(0x921ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005D38D0\n", k);
            DT_CASE(c, base, 005D38D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922220, 4);
            W32(0x922220, kStand);
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x922230, 4);
            W32(0x922230, kStand);
            Keep s4(0x922558, 4);
            W32(0x922558, kStand);
            Keep s5(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s7(0x922B90, 4);
            W32(0x922B90, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005D50E0\n", k);
            DT_CASE(c, base, 005D50E0);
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
            Keep s2(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922564, 4);
            W32(0x922564, kStand);
            Keep s6(0x922568, 4);
            W32(0x922568, kStand);
            Keep s7(0x922574, 4);
            W32(0x922574, kStand);
            Keep s8(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            Keep g1(0x921ED0, 4);
            W32(0x921ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005D6780\n", k);
            DT_CASE(c, base, 005D6780);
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
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s5(0x922688, 4);
            W32(0x922688, kStand);
            Keep s6(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005DADF0\n", k);
            DT_CASE(c, base, 005DADF0);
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
            Keep s2(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s7(0x922D2C, 4);
            W32(0x922D2C, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005DDD80\n", k);
            DT_CASE(c, base, 005DDD80);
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
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s4(0x922794, 4);
            W32(0x922794, kStand);
            Keep s5(0x922820, 4);
            W32(0x922820, kStand);
            Keep s6(0x922848, 4);
            W32(0x922848, kStand);
            Keep s7(0x92284C, 4);
            W32(0x92284C, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s10(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s11(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005DEDF0\n", k);
            DT_CASE(c, base, 005DEDF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x92221C, 4);
            W32(0x92221C, kStand);
            Keep s4(0x9222CC, 4);
            W32(0x9222CC, kStand);
            Keep s5(0x9222D4, 4);
            W32(0x9222D4, kStand);
            Keep s6(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005DFA20\n", k);
            DT_CASE(c, base, 005DFA20);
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
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s4(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s5(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s6(0x922444, 4);
            W32(0x922444, kStand);
            Keep s7(0x922568, 4);
            W32(0x922568, kStand);
            Keep s8(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s9(0x922880, 4);
            W32(0x922880, kStand);
            Keep s10(0x922890, 4);
            W32(0x922890, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep s12(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s13(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005E1620\n", k);
            DT_CASE(c, base, 005E1620);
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
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005E6570\n", k);
            DT_CASE(c, base, 005E6570);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s1(0x9222CC, 4);
            W32(0x9222CC, kStand);
            Keep s2(0x9222D4, 4);
            W32(0x9222D4, kStand);
            Keep s3(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep s4(0x922310, 4);
            W32(0x922310, kStand);
            Keep s5(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s6(0x922494, 4);
            W32(0x922494, kStand);
            Keep s7(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s8(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005EA7D0\n", k);
            DT_CASE(c, base, 005EA7D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922168, 4);
            W32(0x922168, kStand);
            Keep s1(0x92218C, 4);
            W32(0x92218C, kStand);
            Keep s2(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s3(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep s4(0x922494, 4);
            W32(0x922494, kStand);
            Keep s5(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s6(0x922548, 4);
            W32(0x922548, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922A40, 4);
            W32(0x922A40, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005F16DD\n", k);
            DT_CASE(c, base, 005F16DD);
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
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922210, 4);
            W32(0x922210, kStand);
            Keep s4(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s5(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s6(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006660C0\n", k);
            DT_CASE(c, base, 006660C0);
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
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s5(0x9224C8, 4);
            W32(0x9224C8, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x922820, 4);
            W32(0x922820, kStand);
            Keep s8(0x922824, 4);
            W32(0x922824, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x8CA5E8, 4);
            W32(0x8CA5E8, Pick({0u, soup()}));
            Keep g1(0x8CA5F4, 4);
            W32(0x8CA5F4, Pick({0u, soup()}));
            Keep g2(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006714A0\n", k);
            DT_CASE(c, base, 006714A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922428, 4);
            W32(0x922428, kStand);
            Keep s4(0x922530, 4);
            W32(0x922530, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922568, 4);
            W32(0x922568, kStand);
            Keep s7(0x922890, 4);
            W32(0x922890, kStand);
            Keep s8(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s9(0x9228D4, 4);
            W32(0x9228D4, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00671E58\n", k);
            DT_CASE(c, base, 00671E58);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922168, 4);
            W32(0x922168, kStand);
            Keep s1(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s2(0x92218C, 4);
            W32(0x92218C, kStand);
            Keep s3(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s4(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s5(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s6(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s7(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s8(0x922540, 4);
            W32(0x922540, kStand);
            Keep s9(0x922848, 4);
            W32(0x922848, kStand);
            Keep s10(0x92284C, 4);
            W32(0x92284C, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep s12(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00689A90\n", k);
            DT_CASE(c, base, 00689A90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922324, 4);
            W32(0x922324, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0068F9C0\n", k);
            DT_CASE(c, base, 0068F9C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x921FA8, 4);
            W32(0x921FA8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0069AA90\n", k);
            DT_CASE(c, base, 0069AA90);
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
            Keep s2(0x922494, 4);
            W32(0x922494, kStand);
            Keep s3(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922564, 4);
            W32(0x922564, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s8(0x922C8C, 4);
            W32(0x922C8C, kStand);
            Keep s9(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s10(0x922D2C, 4);
            W32(0x922D2C, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0069B0D0\n", k);
            DT_CASE(c, base, 0069B0D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221E8, 4);
            W32(0x9221E8, kStand);
            Keep s2(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922624, 4);
            W32(0x922624, kStand);
            Keep s6(0x92290C, 4);
            W32(0x92290C, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922A30, 4);
            W32(0x922A30, kStand);
            Keep s9(0x922A34, 4);
            W32(0x922A34, kStand);
            Keep s10(0x922A78, 4);
            W32(0x922A78, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x921FA8, 4);
            W32(0x921FA8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006A4B00\n", k);
            DT_CASE(c, base, 006A4B00);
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
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006A56CD\n", k);
            DT_CASE(c, base, 006A56CD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x92221C, 4);
            W32(0x92221C, kStand);
            Keep s4(0x922220, 4);
            W32(0x922220, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006A8FA0\n", k);
            DT_CASE(c, base, 006A8FA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922520, 4);
            W32(0x922520, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006AE3C0\n", k);
            DT_CASE(c, base, 006AE3C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922168, 4);
            W32(0x922168, kStand);
            Keep s1(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s2(0x92218C, 4);
            W32(0x92218C, kStand);
            Keep s3(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s4(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s5(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s6(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s7(0x9222C4, 4);
            W32(0x9222C4, kStand);
            Keep s8(0x922540, 4);
            W32(0x922540, kStand);
            Keep s9(0x922544, 4);
            W32(0x922544, kStand);
            Keep s10(0x9225C0, 4);
            W32(0x9225C0, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006B2020\n", k);
            DT_CASE(c, base, 006B2020);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x922574, 4);
            W32(0x922574, kStand);
            Keep s5(0x922618, 4);
            W32(0x922618, kStand);
            Keep s6(0x922794, 4);
            W32(0x922794, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006B23F0\n", k);
            DT_CASE(c, base, 006B23F0);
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
            Keep s2(0x922238, 4);
            W32(0x922238, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006C3400\n", k);
            DT_CASE(c, base, 006C3400);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922568, 4);
            W32(0x922568, kStand);
            Keep s6(0x922618, 4);
            W32(0x922618, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006C40B0\n", k);
            DT_CASE(c, base, 006C40B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006C4500\n", k);
            DT_CASE(c, base, 006C4500);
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
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006C4910\n", k);
            DT_CASE(c, base, 006C4910);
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
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s4(0x9223A4, 4);
            W32(0x9223A4, kStand);
            Keep s5(0x922500, 4);
            W32(0x922500, kStand);
            Keep s6(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s7(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s8(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s9(0x922880, 4);
            W32(0x922880, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006CF510\n", k);
            DT_CASE(c, base, 006CF510);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep s3(0x922268, 4);
            W32(0x922268, kStand);
            Keep s4(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s5(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s6(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s7(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s9(0x922B38, 4);
            W32(0x922B38, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B3FD0\n", k);
            DT_CASE(c, base, 004B3FD0);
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
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x922210, 4);
            W32(0x922210, kStand);
            Keep s4(0x922214, 4);
            W32(0x922214, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x92297C, 4);
            W32(0x92297C, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BFAD0\n", k);
            DT_CASE(c, base, 004BFAD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922618, 4);
            W32(0x922618, kStand);
            Keep s4(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BFE40\n", k);
            DT_CASE(c, base, 004BFE40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x921D88, 4);
            W32(0x921D88, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C2E30\n", k);
            DT_CASE(c, base, 004C2E30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C4D70\n", k);
            DT_CASE(c, base, 004C4D70);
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
            Keep s2(0x922888, 4);
            W32(0x922888, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C6200\n", k);
            DT_CASE(c, base, 004C6200);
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
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922880, 4);
            W32(0x922880, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004D0F09\n", k);
            DT_CASE(c, base, 004D0F09);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922268, 4);
            W32(0x922268, kStand);
            Keep s3(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004DC94D\n", k);
            DT_CASE(c, base, 004DC94D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x922290, 4);
            W32(0x922290, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x922428, 4);
            W32(0x922428, kStand);
            Keep s4(0x922444, 4);
            W32(0x922444, kStand);
            Keep s5(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s6(0x922620, 4);
            W32(0x922620, kStand);
            Keep s7(0x922898, 4);
            W32(0x922898, kStand);
            Keep s8(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s9(0x9228D0, 4);
            W32(0x9228D0, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s12(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s13(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00762230\n", k);
            DT_CASE(c, base, 00762230);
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
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00764110\n", k);
            DT_CASE(c, base, 00764110);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922280, 4);
            W32(0x922280, kStand);
            Keep s2(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s3(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s6(0x922E0C, 4);
            W32(0x922E0C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0076EA00\n", k);
            DT_CASE(c, base, 0076EA00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922220, 4);
            W32(0x922220, kStand);
            Keep s2(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s3(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s4(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s5(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0076F940\n", k);
            DT_CASE(c, base, 0076F940);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s3(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s4(0x922214, 4);
            W32(0x922214, kStand);
            Keep s5(0x922238, 4);
            W32(0x922238, kStand);
            Keep s6(0x922268, 4);
            W32(0x922268, kStand);
            Keep s7(0x922414, 4);
            W32(0x922414, kStand);
            Keep s8(0x922444, 4);
            W32(0x922444, kStand);
            Keep s9(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s10(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s11(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s12(0x9228D4, 4);
            W32(0x9228D4, kStand);
            Keep s13(0x922928, 4);
            W32(0x922928, kStand);
            Keep s14(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s15(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x8CC8D8, 4);
            W32(0x8CC8D8, Pick({0u, soup()}));
            Keep g1(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g2(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007798D0\n", k);
            DT_CASE(c, base, 007798D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221AC, 4);
            W32(0x9221AC, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            for (const uint32_t v : g_seq) if (v > 1u) W32(v, v), W32(v + 0xCu, Pick({0u, kStand}));  // an object a stand-in answers: [[eax]+0x0C] is called (call ecx), so it is 0 or the stand-in, not a made-up word
            { const uint32_t o = soup(); W32(o + 0xCu, Pick({0u, kStand})); W32(c.esp - 0x1Cu, o); }  // the iterator the stood-in find (0078B600) would write to its out-argument [esp+0x0C]: an object whose +0x0C is called
            std::fprintf(stderr, "case %d 0077D2D0\n", k);
            DT_CASE(c, base, 0077D2D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s3(0x922558, 4);
            W32(0x922558, kStand);
            Keep s4(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s5(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s6(0x922D74, 4);
            W32(0x922D74, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00780F90\n", k);
            DT_CASE(c, base, 00780F90);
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
            Keep s2(0x922320, 4);
            W32(0x922320, kStand);
            Keep s3(0x922494, 4);
            W32(0x922494, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007869B0\n", k);
            DT_CASE(c, base, 007869B0);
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
            Keep s2(0x922494, 4);
            W32(0x922494, kStand);
            Keep s3(0x922880, 4);
            W32(0x922880, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00786D10\n", k);
            DT_CASE(c, base, 00786D10);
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
            Keep s3(0x922494, 4);
            W32(0x922494, kStand);
            Keep s4(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922880, 4);
            W32(0x922880, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007876C0\n", k);
            DT_CASE(c, base, 007876C0);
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
            Keep s2(0x922200, 4);
            W32(0x922200, kStand);
            Keep s3(0x922880, 4);
            W32(0x922880, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00787AF0\n", k);
            DT_CASE(c, base, 00787AF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00537EC0\n", k);
            DT_CASE(c, base, 00537EC0);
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
            Keep s2(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s3(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s4(0x922238, 4);
            W32(0x922238, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00538620\n", k);
            DT_CASE(c, base, 00538620);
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
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s4(0x922230, 4);
            W32(0x922230, kStand);
            Keep s5(0x922280, 4);
            W32(0x922280, kStand);
            Keep s6(0x922290, 4);
            W32(0x922290, kStand);
            Keep s7(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s8(0x922414, 4);
            W32(0x922414, kStand);
            Keep s9(0x922794, 4);
            W32(0x922794, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00538A00\n", k);
            DT_CASE(c, base, 00538A00);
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
            Keep s2(0x922300, 4);
            W32(0x922300, kStand);
            Keep s3(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922548, 4);
            W32(0x922548, kStand);
            Keep s6(0x922584, 4);
            W32(0x922584, kStand);
            Keep s7(0x922590, 4);
            W32(0x922590, kStand);
            Keep s8(0x922598, 4);
            W32(0x922598, kStand);
            Keep s9(0x9225A0, 4);
            W32(0x9225A0, kStand);
            Keep s10(0x9225A4, 4);
            W32(0x9225A4, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep s12(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s13(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s14(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep s15(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0053BEE0\n", k);
            DT_CASE(c, base, 0053BEE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922CA4, 4);
            W32(0x922CA4, kStand);
            Keep s7(0x922CAC, 4);
            W32(0x922CAC, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00541D40\n", k);
            DT_CASE(c, base, 00541D40);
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
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s6(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s7(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00542F2D\n", k);
            DT_CASE(c, base, 00542F2D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922300, 4);
            W32(0x922300, kStand);
            Keep s2(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922548, 4);
            W32(0x922548, kStand);
            Keep s5(0x922584, 4);
            W32(0x922584, kStand);
            Keep s6(0x922590, 4);
            W32(0x922590, kStand);
            Keep s7(0x922598, 4);
            W32(0x922598, kStand);
            Keep s8(0x9225A0, 4);
            W32(0x9225A0, kStand);
            Keep s9(0x9225A4, 4);
            W32(0x9225A4, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s12(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00547EF0\n", k);
            DT_CASE(c, base, 00547EF0);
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
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s4(0x922494, 4);
            W32(0x922494, kStand);
            Keep s5(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s6(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0054B660\n", k);
            DT_CASE(c, base, 0054B660);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s3(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0054FAF0\n", k);
            DT_CASE(c, base, 0054FAF0);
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
            Keep s2(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s6(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s7(0x922D34, 4);
            W32(0x922D34, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00552020\n", k);
            DT_CASE(c, base, 00552020);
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
            Keep s2(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s6(0x922D34, 4);
            W32(0x922D34, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005520B6\n", k);
            DT_CASE(c, base, 005520B6);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00553030\n", k);
            DT_CASE(c, base, 00553030);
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
            Keep s2(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s3(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s4(0x922620, 4);
            W32(0x922620, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00553870\n", k);
            DT_CASE(c, base, 00553870);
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
            Keep s2(0x9223C8, 4);
            W32(0x9223C8, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0056CEA0\n", k);
            DT_CASE(c, base, 0056CEA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x922230, 4);
            W32(0x922230, kStand);
            Keep s2(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s3(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0056D290\n", k);
            DT_CASE(c, base, 0056D290);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221B4, 4);
            W32(0x9221B4, kStand);
            Keep s2(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00572030\n", k);
            DT_CASE(c, base, 00572030);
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
            Keep s2(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s3(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s4(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s5(0x922564, 4);
            W32(0x922564, kStand);
            Keep s6(0x922568, 4);
            W32(0x922568, kStand);
            Keep s7(0x922588, 4);
            W32(0x922588, kStand);
            Keep s8(0x9225B4, 4);
            W32(0x9225B4, kStand);
            Keep s9(0x9225C0, 4);
            W32(0x9225C0, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s13(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x8C9128, 4);
            W32(0x8C9128, Pick({0u, soup()}));
            Keep g1(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g2(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00575770\n", k);
            DT_CASE(c, base, 00575770);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s4(0x922230, 4);
            W32(0x922230, kStand);
            Keep s5(0x922238, 4);
            W32(0x922238, kStand);
            Keep s6(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00579DD0\n", k);
            DT_CASE(c, base, 00579DD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922368, 4);
            W32(0x922368, kStand);
            Keep s1(0x922374, 4);
            W32(0x922374, kStand);
            Keep s2(0x922380, 4);
            W32(0x922380, kStand);
            Keep s3(0x92238C, 4);
            W32(0x92238C, kStand);
            Keep s4(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s5(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep s6(0x922548, 4);
            W32(0x922548, kStand);
            Keep s7(0x922844, 4);
            W32(0x922844, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0058D8F7\n", k);
            DT_CASE(c, base, 0058D8F7);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922890, 4);
            W32(0x922890, kStand);
            Keep s2(0x9228A4, 4);
            W32(0x9228A4, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005AAA80\n", k);
            DT_CASE(c, base, 005AAA80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221B4, 4);
            W32(0x9221B4, kStand);
            Keep s3(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s4(0x922230, 4);
            W32(0x922230, kStand);
            Keep s5(0x922588, 4);
            W32(0x922588, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005AB1A0\n", k);
            DT_CASE(c, base, 005AB1A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s3(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s4(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0060FB40\n", k);
            DT_CASE(c, base, 0060FB40);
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
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s4(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s5(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s6(0x922520, 4);
            W32(0x922520, kStand);
            Keep s7(0x922540, 4);
            W32(0x922540, kStand);
            Keep s8(0x922548, 4);
            W32(0x922548, kStand);
            Keep s9(0x922558, 4);
            W32(0x922558, kStand);
            Keep s10(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s11(0x922688, 4);
            W32(0x922688, kStand);
            Keep s12(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s13(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s14(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s15(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s16(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00610D20\n", k);
            DT_CASE(c, base, 00610D20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922444, 4);
            W32(0x922444, kStand);
            Keep s3(0x922564, 4);
            W32(0x922564, kStand);
            Keep s4(0x922568, 4);
            W32(0x922568, kStand);
            Keep s5(0x922574, 4);
            W32(0x922574, kStand);
            Keep s6(0x922794, 4);
            W32(0x922794, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00615C90\n", k);
            DT_CASE(c, base, 00615C90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s3(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s4(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s5(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s6(0x922520, 4);
            W32(0x922520, kStand);
            Keep s7(0x922540, 4);
            W32(0x922540, kStand);
            Keep s8(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s9(0x922688, 4);
            W32(0x922688, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s13(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s14(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0061FB50\n", k);
            DT_CASE(c, base, 0061FB50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922300, 4);
            W32(0x922300, kStand);
            Keep s2(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922548, 4);
            W32(0x922548, kStand);
            Keep s5(0x922584, 4);
            W32(0x922584, kStand);
            Keep s6(0x922590, 4);
            W32(0x922590, kStand);
            Keep s7(0x922598, 4);
            W32(0x922598, kStand);
            Keep s8(0x9225A0, 4);
            W32(0x9225A0, kStand);
            Keep s9(0x9225A4, 4);
            W32(0x9225A4, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s12(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006256E0\n", k);
            DT_CASE(c, base, 006256E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922268, 4);
            W32(0x922268, kStand);
            Keep s4(0x922284, 4);
            W32(0x922284, kStand);
            Keep s5(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s6(0x922494, 4);
            W32(0x922494, kStand);
            Keep s7(0x922548, 4);
            W32(0x922548, kStand);
            Keep s8(0x922794, 4);
            W32(0x922794, kStand);
            Keep s9(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s13(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0062C870\n", k);
            DT_CASE(c, base, 0062C870);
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
            Keep s2(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s3(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s4(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s5(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s6(0x922540, 4);
            W32(0x922540, kStand);
            Keep s7(0x922564, 4);
            W32(0x922564, kStand);
            Keep s8(0x92281C, 4);
            W32(0x92281C, kStand);
            Keep s9(0x922880, 4);
            W32(0x922880, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922A08, 4);
            W32(0x922A08, kStand);
            Keep s12(0x922A10, 4);
            W32(0x922A10, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00640CA0\n", k);
            DT_CASE(c, base, 00640CA0);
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
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922548, 4);
            W32(0x922548, kStand);
            Keep s6(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s7(0x922674, 4);
            W32(0x922674, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s10(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s11(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep s12(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006539A0\n", k);
            DT_CASE(c, base, 006539A0);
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
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922568, 4);
            W32(0x922568, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0065C1A0\n", k);
            DT_CASE(c, base, 0065C1A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x9223D4, 4);
            W32(0x9223D4, kStand);
            Keep s4(0x922428, 4);
            W32(0x922428, kStand);
            Keep s5(0x922444, 4);
            W32(0x922444, kStand);
            Keep s6(0x922548, 4);
            W32(0x922548, kStand);
            Keep s7(0x922558, 4);
            W32(0x922558, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s9(0x922B90, 4);
            W32(0x922B90, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00796730\n", k);
            DT_CASE(c, base, 00796730);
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
            Keep s2(0x922494, 4);
            W32(0x922494, kStand);
            Keep s3(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922574, 4);
            W32(0x922574, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0079B640\n", k);
            DT_CASE(c, base, 0079B640);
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
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s4(0x9222B0, 4);
            W32(0x9222B0, kStand);
            Keep s5(0x922618, 4);
            W32(0x922618, kStand);
            Keep s6(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s7(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s8(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s9(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00752A90\n", k);
            DT_CASE(c, base, 00752A90);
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
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s4(0x9222B0, 4);
            W32(0x9222B0, kStand);
            Keep s5(0x922618, 4);
            W32(0x922618, kStand);
            Keep s6(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s7(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s8(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s9(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00753A50\n", k);
            DT_CASE(c, base, 00753A50);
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
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9222B0, 4);
            W32(0x9222B0, kStand);
            Keep s4(0x922618, 4);
            W32(0x922618, kStand);
            Keep s5(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s6(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s7(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00756030\n", k);
            DT_CASE(c, base, 00756030);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep s3(0x922268, 4);
            W32(0x922268, kStand);
            Keep s4(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s5(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s6(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s7(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s9(0x922B38, 4);
            W32(0x922B38, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B6D20\n", k);
            DT_CASE(c, base, 004B6D20);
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
            Keep s2(0x922200, 4);
            W32(0x922200, kStand);
            Keep s3(0x922880, 4);
            W32(0x922880, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00788A40\n", k);
            DT_CASE(c, base, 00788A40);
        }
    }
}
