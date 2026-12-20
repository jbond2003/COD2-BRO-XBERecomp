// made-up cases for the functions of agent 1, round 69 (src/decomp/script/*_a1_r69.cpp): soup frames (ecx a
// pointer into the soup), with every script interface slot the function calls (0x922xxx) kept and pointed at a
// stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it reads or writes
// kept and set to 0 or a soup block. The stand-ins answer 0, 1 or a soup block (dt::g_seq); every run ends at the
// 36th stand-in call at the latest (dt::g_end_after), so a loop that calls out ends.

DT_FN(006D95A0) DT_FN(006F05E0) DT_FN(006F7BED) DT_FN(00722A30) DT_FN(00732600) DT_FN(006C3960) DT_FN(006CC650)
DT_FN(00467690) DT_FN(0048A280) DT_FN(0048A650) DT_FN(0048B5F0) DT_FN(0048CF30) DT_FN(0048D3E0) DT_FN(0048E610)
DT_FN(00498390) DT_FN(00500340) DT_FN(0050A2E0) DT_FN(005180E0) DT_FN(0051A830) DT_FN(0051AC40) DT_FN(0060A5E0)
DT_FN(00644AD0) DT_FN(006453F6) DT_FN(006524E0) DT_FN(00652B90) DT_FN(00765790) DT_FN(0077B680) DT_FN(0056FFA0)
DT_FN(00582670) DT_FN(00592720) DT_FN(005AA0F0) DT_FN(005AB7C0) DT_FN(00532F00) DT_FN(00550B90) DT_FN(00553C10)
DT_FN(00796D00) DT_FN(0079FDA0) DT_FN(005BC0B0) DT_FN(005F0AF0) DT_FN(004C27E0) DT_FN(004C3270) DT_FN(004DB660)
DT_FN(004E64D0) DT_FN(00669610) DT_FN(00421CE0)

DT_FN(0070DE00) DT_FN(007944E0) DT_FN(007A2520) DT_FN(007A1EE6) DT_FN(006837B0) DT_FN(00778860)
DT_SUITE(a1_r69) {
    using namespace dt;
    g_rng = 0xA1690069ull;  // the same cases whatever suites ran before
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
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006D95A0\n", k);
            DT_CASE(c, base, 006D95A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922220, 4);
            W32(0x922220, kStand);
            Keep s4(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006F05E0\n", k);
            DT_CASE(c, base, 006F05E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922220, 4);
            W32(0x922220, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006F7BED\n", k);
            DT_CASE(c, base, 006F7BED);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00722A30\n", k);
            DT_CASE(c, base, 00722A30);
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
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s5(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s6(0x922540, 4);
            W32(0x922540, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922A44, 4);
            W32(0x922A44, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00732600\n", k);
            DT_CASE(c, base, 00732600);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006C3960\n", k);
            DT_CASE(c, base, 006C3960);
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
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006CC650\n", k);
            DT_CASE(c, base, 006CC650);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9221E0, 4);
            W32(0x9221E0, kStand);
            Keep s2(0x922290, 4);
            W32(0x922290, kStand);
            Keep s3(0x922454, 4);
            W32(0x922454, kStand);
            Keep s4(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s5(0x922620, 4);
            W32(0x922620, kStand);
            Keep s6(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x8C62A0, 4);
            W32(0x8C62A0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00467690\n", k);
            DT_CASE(c, base, 00467690);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s1(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s2(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep g0(0x8C6268, 4);
            W32(0x8C6268, Pick({0u, soup()}));
            Keep g1(0x8C62A0, 4);
            W32(0x8C62A0, Pick({0u, soup()}));
            Keep g2(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048A280\n", k);
            DT_CASE(c, base, 0048A280);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep g0(0x8C6234, 4);
            W32(0x8C6234, Pick({0u, soup()}));
            Keep g1(0x8C6268, 4);
            W32(0x8C6268, Pick({0u, soup()}));
            Keep g2(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g3(0x921D18, 4);
            W32(0x921D18, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048A650\n", k);
            DT_CASE(c, base, 0048A650);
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
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s5(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s6(0x922530, 4);
            W32(0x922530, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x8C6248, 4);
            W32(0x8C6248, Pick({0u, soup()}));
            Keep g1(0x8C6268, 4);
            W32(0x8C6268, Pick({0u, soup()}));
            Keep g2(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048B5F0\n", k);
            DT_CASE(c, base, 0048B5F0);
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
            Keep s2(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x8C6240, 4);
            W32(0x8C6240, Pick({0u, soup()}));
            Keep g1(0x8C6244, 4);
            W32(0x8C6244, Pick({0u, soup()}));
            Keep g2(0x8C6248, 4);
            W32(0x8C6248, Pick({0u, soup()}));
            Keep g3(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048CF30\n", k);
            DT_CASE(c, base, 0048CF30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x8C6240, 4);
            W32(0x8C6240, Pick({0u, soup()}));
            Keep g1(0x8C6244, 4);
            W32(0x8C6244, Pick({0u, soup()}));
            Keep g2(0x8C6248, 4);
            W32(0x8C6248, Pick({0u, soup()}));
            Keep g3(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048D3E0\n", k);
            DT_CASE(c, base, 0048D3E0);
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
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x8C621C, 4);
            W32(0x8C621C, Pick({0u, soup()}));
            Keep g1(0x8C624C, 4);
            W32(0x8C624C, Pick({0u, soup()}));
            Keep g2(0x8C6268, 4);
            W32(0x8C6268, Pick({0u, soup()}));
            Keep g3(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g4(0x921D18, 4);
            W32(0x921D18, Pick({0u, soup()}));
            Keep g5(0x921D34, 4);
            W32(0x921D34, Pick({0u, soup()}));
            Keep g6(0x921D38, 4);
            W32(0x921D38, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048E610\n", k);
            DT_CASE(c, base, 0048E610);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8C6BEC, 4);
            W32(0x8C6BEC, Pick({0u, soup()}));
            Keep g1(0x8C6BF8, 4);
            W32(0x8C6BF8, Pick({0u, soup()}));
            Keep g2(0x8C6C04, 4);
            W32(0x8C6C04, Pick({0u, soup()}));
            Keep g3(0x8C6C10, 4);
            W32(0x8C6C10, Pick({0u, soup()}));
            Keep g4(0x8C6C1C, 4);
            W32(0x8C6C1C, Pick({0u, soup()}));
            Keep g5(0x8C6C28, 4);
            W32(0x8C6C28, Pick({0u, soup()}));
            Keep g6(0x8C6C34, 4);
            W32(0x8C6C34, Pick({0u, soup()}));
            Keep g7(0x8C6C40, 4);
            W32(0x8C6C40, Pick({0u, soup()}));
            Keep g8(0x8C6C4C, 4);
            W32(0x8C6C4C, Pick({0u, soup()}));
            Keep g9(0x8C6C58, 4);
            W32(0x8C6C58, Pick({0u, soup()}));
            Keep g10(0x8C6C64, 4);
            W32(0x8C6C64, Pick({0u, soup()}));
            Keep g11(0x8C6C70, 4);
            W32(0x8C6C70, Pick({0u, soup()}));
            Keep g12(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00498390\n", k);
            DT_CASE(c, base, 00498390);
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
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s4(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s5(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s9(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s10(0x922D08, 4);
            W32(0x922D08, kStand);
            Keep s11(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s12(0x922D20, 4);
            W32(0x922D20, kStand);
            Keep s13(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00500340\n", k);
            DT_CASE(c, base, 00500340);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x92221C, 4);
            W32(0x92221C, kStand);
            Keep s4(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s5(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s6(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s7(0x9229DC, 4);
            W32(0x9229DC, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g1(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050A2E0\n", k);
            DT_CASE(c, base, 0050A2E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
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
            Keep g7(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005180E0\n", k);
            DT_CASE(c, base, 005180E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8C83F0, 4);
            W32(0x8C83F0, Pick({0u, soup()}));
            Keep g1(0x8C83FC, 4);
            W32(0x8C83FC, Pick({0u, soup()}));
            Keep g2(0x8C8408, 4);
            W32(0x8C8408, Pick({0u, soup()}));
            Keep g3(0x8C8414, 4);
            W32(0x8C8414, Pick({0u, soup()}));
            Keep g4(0x8C8420, 4);
            W32(0x8C8420, Pick({0u, soup()}));
            Keep g5(0x8C842C, 4);
            W32(0x8C842C, Pick({0u, soup()}));
            Keep g6(0x8C8438, 4);
            W32(0x8C8438, Pick({0u, soup()}));
            Keep g7(0x8C8444, 4);
            W32(0x8C8444, Pick({0u, soup()}));
            Keep g8(0x8C8450, 4);
            W32(0x8C8450, Pick({0u, soup()}));
            Keep g9(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0051A830\n", k);
            DT_CASE(c, base, 0051A830);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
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
            Keep g6(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0051AC40\n", k);
            DT_CASE(c, base, 0051AC40);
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
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x922494, 4);
            W32(0x922494, kStand);
            Keep s4(0x922548, 4);
            W32(0x922548, kStand);
            Keep s5(0x922574, 4);
            W32(0x922574, kStand);
            Keep s6(0x922794, 4);
            W32(0x922794, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s9(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0060A5E0\n", k);
            DT_CASE(c, base, 0060A5E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00644AD0\n", k);
            DT_CASE(c, base, 00644AD0);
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
            Keep s6(0x922540, 4);
            W32(0x922540, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006453F6\n", k);
            DT_CASE(c, base, 006453F6);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8CA1E4, 4);
            W32(0x8CA1E4, Pick({0u, soup()}));
            Keep g1(0x8CA1F0, 4);
            W32(0x8CA1F0, Pick({0u, soup()}));
            Keep g2(0x8CA1FC, 4);
            W32(0x8CA1FC, Pick({0u, soup()}));
            Keep g3(0x8CA208, 4);
            W32(0x8CA208, Pick({0u, soup()}));
            Keep g4(0x8CA214, 4);
            W32(0x8CA214, Pick({0u, soup()}));
            Keep g5(0x8CA220, 4);
            W32(0x8CA220, Pick({0u, soup()}));
            Keep g6(0x8CA22C, 4);
            W32(0x8CA22C, Pick({0u, soup()}));
            Keep g7(0x8CA238, 4);
            W32(0x8CA238, Pick({0u, soup()}));
            Keep g8(0x8CA244, 4);
            W32(0x8CA244, Pick({0u, soup()}));
            Keep g9(0x8CA250, 4);
            W32(0x8CA250, Pick({0u, soup()}));
            Keep g10(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006524E0\n", k);
            DT_CASE(c, base, 006524E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8CA07C, 4);
            W32(0x8CA07C, Pick({0u, soup()}));
            Keep g1(0x8CA088, 4);
            W32(0x8CA088, Pick({0u, soup()}));
            Keep g2(0x8CA094, 4);
            W32(0x8CA094, Pick({0u, soup()}));
            Keep g3(0x8CA0A0, 4);
            W32(0x8CA0A0, Pick({0u, soup()}));
            Keep g4(0x8CA0AC, 4);
            W32(0x8CA0AC, Pick({0u, soup()}));
            Keep g5(0x8CA0B8, 4);
            W32(0x8CA0B8, Pick({0u, soup()}));
            Keep g6(0x8CA0C4, 4);
            W32(0x8CA0C4, Pick({0u, soup()}));
            Keep g7(0x8CA0D0, 4);
            W32(0x8CA0D0, Pick({0u, soup()}));
            Keep g8(0x8CA0DC, 4);
            W32(0x8CA0DC, Pick({0u, soup()}));
            Keep g9(0x8CA0E8, 4);
            W32(0x8CA0E8, Pick({0u, soup()}));
            Keep g10(0x8CA0F4, 4);
            W32(0x8CA0F4, Pick({0u, soup()}));
            Keep g11(0x8CA100, 4);
            W32(0x8CA100, Pick({0u, soup()}));
            Keep g12(0x8CA10C, 4);
            W32(0x8CA10C, Pick({0u, soup()}));
            Keep g13(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00652B90\n", k);
            DT_CASE(c, base, 00652B90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00765790\n", k);
            DT_CASE(c, base, 00765790);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8CC830, 4);
            W32(0x8CC830, Pick({0u, soup()}));
            Keep g1(0x8CC83C, 4);
            W32(0x8CC83C, Pick({0u, soup()}));
            Keep g2(0x8CC848, 4);
            W32(0x8CC848, Pick({0u, soup()}));
            Keep g3(0x8CC854, 4);
            W32(0x8CC854, Pick({0u, soup()}));
            Keep g4(0x8CC860, 4);
            W32(0x8CC860, Pick({0u, soup()}));
            Keep g5(0x8CC86C, 4);
            W32(0x8CC86C, Pick({0u, soup()}));
            Keep g6(0x8CC878, 4);
            W32(0x8CC878, Pick({0u, soup()}));
            Keep g7(0x8CC884, 4);
            W32(0x8CC884, Pick({0u, soup()}));
            Keep g8(0x8CC890, 4);
            W32(0x8CC890, Pick({0u, soup()}));
            Keep g9(0x8CC89C, 4);
            W32(0x8CC89C, Pick({0u, soup()}));
            Keep g10(0x8CF5E8, 4);
            W32(0x8CF5E8, Pick({0u, soup()}));
            Keep g11(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0077B680\n", k);
            DT_CASE(c, base, 0077B680);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0056FFA0\n", k);
            DT_CASE(c, base, 0056FFA0);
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
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x92236C, 4);
            W32(0x92236C, kStand);
            Keep s4(0x922568, 4);
            W32(0x922568, kStand);
            Keep s5(0x9225B4, 4);
            W32(0x9225B4, kStand);
            Keep s6(0x9225C0, 4);
            W32(0x9225C0, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00582670\n", k);
            DT_CASE(c, base, 00582670);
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
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s7(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00592720\n", k);
            DT_CASE(c, base, 00592720);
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
            Keep s2(0x922560, 4);
            W32(0x922560, kStand);
            Keep s3(0x922568, 4);
            W32(0x922568, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005AA0F0\n", k);
            DT_CASE(c, base, 005AA0F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005AB7C0\n", k);
            DT_CASE(c, base, 005AB7C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9222C0, 4);
            W32(0x9222C0, kStand);
            Keep s1(0x9222C4, 4);
            W32(0x9222C4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00532F00\n", k);
            DT_CASE(c, base, 00532F00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8C8EE0, 4);
            W32(0x8C8EE0, Pick({0u, soup()}));
            Keep g1(0x8C8EEC, 4);
            W32(0x8C8EEC, Pick({0u, soup()}));
            Keep g2(0x8C8EF8, 4);
            W32(0x8C8EF8, Pick({0u, soup()}));
            Keep g3(0x8C8F04, 4);
            W32(0x8C8F04, Pick({0u, soup()}));
            Keep g4(0x8C8F10, 4);
            W32(0x8C8F10, Pick({0u, soup()}));
            Keep g5(0x8C8F1C, 4);
            W32(0x8C8F1C, Pick({0u, soup()}));
            Keep g6(0x8C8F28, 4);
            W32(0x8C8F28, Pick({0u, soup()}));
            Keep g7(0x8C8F34, 4);
            W32(0x8C8F34, Pick({0u, soup()}));
            Keep g8(0x8C8F40, 4);
            W32(0x8C8F40, Pick({0u, soup()}));
            Keep g9(0x8C8F4C, 4);
            W32(0x8C8F4C, Pick({0u, soup()}));
            Keep g10(0x8C8F58, 4);
            W32(0x8C8F58, Pick({0u, soup()}));
            Keep g11(0x8C8F64, 4);
            W32(0x8C8F64, Pick({0u, soup()}));
            Keep g12(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00550B90\n", k);
            DT_CASE(c, base, 00550B90);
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
            Keep s2(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00553C10\n", k);
            DT_CASE(c, base, 00553C10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s1(0x922564, 4);
            W32(0x922564, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x8CC9D0, 4);
            W32(0x8CC9D0, Pick({0u, soup()}));
            Keep g1(0x8CC9DC, 4);
            W32(0x8CC9DC, Pick({0u, soup()}));
            Keep g2(0x8CC9E8, 4);
            W32(0x8CC9E8, Pick({0u, soup()}));
            Keep g3(0x8CC9F4, 4);
            W32(0x8CC9F4, Pick({0u, soup()}));
            Keep g4(0x8CCA00, 4);
            W32(0x8CCA00, Pick({0u, soup()}));
            Keep g5(0x8CCA0C, 4);
            W32(0x8CCA0C, Pick({0u, soup()}));
            Keep g6(0x8CCA18, 4);
            W32(0x8CCA18, Pick({0u, soup()}));
            Keep g7(0x8CCA24, 4);
            W32(0x8CCA24, Pick({0u, soup()}));
            Keep g8(0x8CCA30, 4);
            W32(0x8CCA30, Pick({0u, soup()}));
            Keep g9(0x9220D8, 4);
            W32(0x9220D8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00796D00\n", k);
            DT_CASE(c, base, 00796D00);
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
            Keep s2(0x922688, 4);
            W32(0x922688, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0079FDA0\n", k);
            DT_CASE(c, base, 0079FDA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8C974C, 4);
            W32(0x8C974C, Pick({0u, soup()}));
            Keep g1(0x8C9758, 4);
            W32(0x8C9758, Pick({0u, soup()}));
            Keep g2(0x8C9764, 4);
            W32(0x8C9764, Pick({0u, soup()}));
            Keep g3(0x8C9770, 4);
            W32(0x8C9770, Pick({0u, soup()}));
            Keep g4(0x8C977C, 4);
            W32(0x8C977C, Pick({0u, soup()}));
            Keep g5(0x8C9788, 4);
            W32(0x8C9788, Pick({0u, soup()}));
            Keep g6(0x8C9794, 4);
            W32(0x8C9794, Pick({0u, soup()}));
            Keep g7(0x8C97A0, 4);
            W32(0x8C97A0, Pick({0u, soup()}));
            Keep g8(0x8C97AC, 4);
            W32(0x8C97AC, Pick({0u, soup()}));
            Keep g9(0x8C97B8, 4);
            W32(0x8C97B8, Pick({0u, soup()}));
            Keep g10(0x8C97C4, 4);
            W32(0x8C97C4, Pick({0u, soup()}));
            Keep g11(0x8C97D0, 4);
            W32(0x8C97D0, Pick({0u, soup()}));
            Keep g12(0x8C97DC, 4);
            W32(0x8C97DC, Pick({0u, soup()}));
            Keep g13(0x8C97E8, 4);
            W32(0x8C97E8, Pick({0u, soup()}));
            Keep g14(0x8C97F4, 4);
            W32(0x8C97F4, Pick({0u, soup()}));
            Keep g15(0x8C9800, 4);
            W32(0x8C9800, Pick({0u, soup()}));
            Keep g16(0x8C980C, 4);
            W32(0x8C980C, Pick({0u, soup()}));
            Keep g17(0x8C9818, 4);
            W32(0x8C9818, Pick({0u, soup()}));
            Keep g18(0x8C9824, 4);
            W32(0x8C9824, Pick({0u, soup()}));
            Keep g19(0x8C9830, 4);
            W32(0x8C9830, Pick({0u, soup()}));
            Keep g20(0x8C983C, 4);
            W32(0x8C983C, Pick({0u, soup()}));
            Keep g21(0x8C9848, 4);
            W32(0x8C9848, Pick({0u, soup()}));
            Keep g22(0x8C9854, 4);
            W32(0x8C9854, Pick({0u, soup()}));
            Keep g23(0x8C9860, 4);
            W32(0x8C9860, Pick({0u, soup()}));
            Keep g24(0x8C986C, 4);
            W32(0x8C986C, Pick({0u, soup()}));
            Keep g25(0x8C9878, 4);
            W32(0x8C9878, Pick({0u, soup()}));
            Keep g26(0x8C9884, 4);
            W32(0x8C9884, Pick({0u, soup()}));
            Keep g27(0x8C9890, 4);
            W32(0x8C9890, Pick({0u, soup()}));
            Keep g28(0x8C989C, 4);
            W32(0x8C989C, Pick({0u, soup()}));
            Keep g29(0x8C98A8, 4);
            W32(0x8C98A8, Pick({0u, soup()}));
            Keep g30(0x8C98B4, 4);
            W32(0x8C98B4, Pick({0u, soup()}));
            Keep g31(0x8C98C0, 4);
            W32(0x8C98C0, Pick({0u, soup()}));
            Keep g32(0x8C98CC, 4);
            W32(0x8C98CC, Pick({0u, soup()}));
            Keep g33(0x8C98D8, 4);
            W32(0x8C98D8, Pick({0u, soup()}));
            Keep g34(0x8C98E4, 4);
            W32(0x8C98E4, Pick({0u, soup()}));
            Keep g35(0x8C98F0, 4);
            W32(0x8C98F0, Pick({0u, soup()}));
            Keep g36(0x8C98FC, 4);
            W32(0x8C98FC, Pick({0u, soup()}));
            Keep g37(0x8C9908, 4);
            W32(0x8C9908, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005BC0B0\n", k);
            DT_CASE(c, base, 005BC0B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8C9710, 4);
            W32(0x8C9710, Pick({0u, soup()}));
            Keep g1(0x8C971C, 4);
            W32(0x8C971C, Pick({0u, soup()}));
            Keep g2(0x8C9728, 4);
            W32(0x8C9728, Pick({0u, soup()}));
            Keep g3(0x8C9734, 4);
            W32(0x8C9734, Pick({0u, soup()}));
            Keep g4(0x8C9740, 4);
            W32(0x8C9740, Pick({0u, soup()}));
            Keep g5(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005F0AF0\n", k);
            DT_CASE(c, base, 005F0AF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C27E0\n", k);
            DT_CASE(c, base, 004C27E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922520, 4);
            W32(0x922520, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C3270\n", k);
            DT_CASE(c, base, 004C3270);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep g0(0x8CD23C, 4);
            W32(0x8CD23C, Pick({0u, soup()}));
            Keep g1(0x8CD254, 4);
            W32(0x8CD254, Pick({0u, soup()}));
            Keep g2(0x8CD260, 4);
            W32(0x8CD260, Pick({0u, soup()}));
            Keep g3(0x8CD278, 4);
            W32(0x8CD278, Pick({0u, soup()}));
            Keep g4(0x8CD290, 4);
            W32(0x8CD290, Pick({0u, soup()}));
            Keep g5(0x8CD2F0, 4);
            W32(0x8CD2F0, Pick({0u, soup()}));
            Keep g6(0x8CD308, 4);
            W32(0x8CD308, Pick({0u, soup()}));
            Keep g7(0x8CD314, 4);
            W32(0x8CD314, Pick({0u, soup()}));
            Keep g8(0x8CD32C, 4);
            W32(0x8CD32C, Pick({0u, soup()}));
            Keep g9(0x8CD344, 4);
            W32(0x8CD344, Pick({0u, soup()}));
            Keep g10(0x8CD350, 4);
            W32(0x8CD350, Pick({0u, soup()}));
            Keep g11(0x8CD35C, 4);
            W32(0x8CD35C, Pick({0u, soup()}));
            Keep g12(0x8CD368, 4);
            W32(0x8CD368, Pick({0u, soup()}));
            Keep g13(0x8CD374, 4);
            W32(0x8CD374, Pick({0u, soup()}));
            Keep g14(0x8CD380, 4);
            W32(0x8CD380, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004DB660\n", k);
            DT_CASE(c, base, 004DB660);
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
            Keep s3(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E64D0\n", k);
            DT_CASE(c, base, 004E64D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8CA4BC, 4);
            W32(0x8CA4BC, Pick({0u, soup()}));
            Keep g1(0x8CA4C8, 4);
            W32(0x8CA4C8, Pick({0u, soup()}));
            Keep g2(0x8CA4D4, 4);
            W32(0x8CA4D4, Pick({0u, soup()}));
            Keep g3(0x8CA4E0, 4);
            W32(0x8CA4E0, Pick({0u, soup()}));
            Keep g4(0x8CA4EC, 4);
            W32(0x8CA4EC, Pick({0u, soup()}));
            Keep g5(0x8CA4F8, 4);
            W32(0x8CA4F8, Pick({0u, soup()}));
            Keep g6(0x8CA504, 4);
            W32(0x8CA504, Pick({0u, soup()}));
            Keep g7(0x8CA510, 4);
            W32(0x8CA510, Pick({0u, soup()}));
            Keep g8(0x8CA51C, 4);
            W32(0x8CA51C, Pick({0u, soup()}));
            Keep g9(0x8CA528, 4);
            W32(0x8CA528, Pick({0u, soup()}));
            Keep g10(0x8CA534, 4);
            W32(0x8CA534, Pick({0u, soup()}));
            Keep g11(0x8CA540, 4);
            W32(0x8CA540, Pick({0u, soup()}));
            Keep g12(0x8CA54C, 4);
            W32(0x8CA54C, Pick({0u, soup()}));
            Keep g13(0x8CA558, 4);
            W32(0x8CA558, Pick({0u, soup()}));
            Keep g14(0x8CA564, 4);
            W32(0x8CA564, Pick({0u, soup()}));
            Keep g15(0x8CA570, 4);
            W32(0x8CA570, Pick({0u, soup()}));
            Keep g16(0x8CA57C, 4);
            W32(0x8CA57C, Pick({0u, soup()}));
            Keep g17(0x8CA588, 4);
            W32(0x8CA588, Pick({0u, soup()}));
            Keep g18(0x8CA594, 4);
            W32(0x8CA594, Pick({0u, soup()}));
            Keep g19(0x8CA5A0, 4);
            W32(0x8CA5A0, Pick({0u, soup()}));
            Keep g20(0x8CA5AC, 4);
            W32(0x8CA5AC, Pick({0u, soup()}));
            Keep g21(0x8CA5B8, 4);
            W32(0x8CA5B8, Pick({0u, soup()}));
            Keep g22(0x8CA5C4, 4);
            W32(0x8CA5C4, Pick({0u, soup()}));
            Keep g23(0x8CA5D0, 4);
            W32(0x8CA5D0, Pick({0u, soup()}));
            Keep g24(0x8CA5DC, 4);
            W32(0x8CA5DC, Pick({0u, soup()}));
            Keep g25(0x8CA5E8, 4);
            W32(0x8CA5E8, Pick({0u, soup()}));
            Keep g26(0x8CA5F4, 4);
            W32(0x8CA5F4, Pick({0u, soup()}));
            Keep g27(0x8CA600, 4);
            W32(0x8CA600, Pick({0u, soup()}));
            Keep g28(0x8CA60C, 4);
            W32(0x8CA60C, Pick({0u, soup()}));
            Keep g29(0x8CA618, 4);
            W32(0x8CA618, Pick({0u, soup()}));
            Keep g30(0x8CA624, 4);
            W32(0x8CA624, Pick({0u, soup()}));
            Keep g31(0x8CA630, 4);
            W32(0x8CA630, Pick({0u, soup()}));
            Keep g32(0x8CA63C, 4);
            W32(0x8CA63C, Pick({0u, soup()}));
            Keep g33(0x8CA648, 4);
            W32(0x8CA648, Pick({0u, soup()}));
            Keep g34(0x8CA654, 4);
            W32(0x8CA654, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00669610\n", k);
            DT_CASE(c, base, 00669610);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00421CE0\n", k);
            DT_CASE(c, base, 00421CE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x8CBE34, 4);
            W32(0x8CBE34, Pick({0u, soup()}));
            Keep g1(0x8CBE40, 4);
            W32(0x8CBE40, Pick({0u, soup()}));
            Keep g2(0x8CBE4C, 4);
            W32(0x8CBE4C, Pick({0u, soup()}));
            Keep g3(0x8CBE58, 4);
            W32(0x8CBE58, Pick({0u, soup()}));
            Keep g4(0x8CBE64, 4);
            W32(0x8CBE64, Pick({0u, soup()}));
            Keep g5(0x8CBE70, 4);
            W32(0x8CBE70, Pick({0u, soup()}));
            Keep g6(0x8CBE7C, 4);
            W32(0x8CBE7C, Pick({0u, soup()}));
            Keep g7(0x8CBE88, 4);
            W32(0x8CBE88, Pick({0u, soup()}));
            Keep g8(0x8CBEB8, 4);
            W32(0x8CBEB8, Pick({0u, soup()}));
            Keep g9(0x8CBEC4, 4);
            W32(0x8CBEC4, Pick({0u, soup()}));
            Keep g10(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0070DE00\n", k);
            DT_CASE(c, base, 0070DE00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007944E0\n", k);
            DT_CASE(c, base, 007944E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep g0(0x8CD23C, 4);
            W32(0x8CD23C, Pick({0u, soup()}));
            Keep g1(0x8CD254, 4);
            W32(0x8CD254, Pick({0u, soup()}));
            Keep g2(0x8CD260, 4);
            W32(0x8CD260, Pick({0u, soup()}));
            Keep g3(0x8CD278, 4);
            W32(0x8CD278, Pick({0u, soup()}));
            Keep g4(0x8CD290, 4);
            W32(0x8CD290, Pick({0u, soup()}));
            Keep g5(0x8CD2F0, 4);
            W32(0x8CD2F0, Pick({0u, soup()}));
            Keep g6(0x8CD308, 4);
            W32(0x8CD308, Pick({0u, soup()}));
            Keep g7(0x8CD314, 4);
            W32(0x8CD314, Pick({0u, soup()}));
            Keep g8(0x8CD32C, 4);
            W32(0x8CD32C, Pick({0u, soup()}));
            Keep g9(0x8CD344, 4);
            W32(0x8CD344, Pick({0u, soup()}));
            Keep g10(0x8CD350, 4);
            W32(0x8CD350, Pick({0u, soup()}));
            Keep g11(0x8CD35C, 4);
            W32(0x8CD35C, Pick({0u, soup()}));
            Keep g12(0x8CD368, 4);
            W32(0x8CD368, Pick({0u, soup()}));
            Keep g13(0x8CD374, 4);
            W32(0x8CD374, Pick({0u, soup()}));
            Keep g14(0x8CD380, 4);
            W32(0x8CD380, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007A2520\n", k);
            DT_CASE(c, base, 007A2520);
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
            Keep s6(0x922540, 4);
            W32(0x922540, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007A1EE6\n", k);
            DT_CASE(c, base, 007A1EE6);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep g0(0x8CD23C, 4);
            W32(0x8CD23C, Pick({0u, soup()}));
            Keep g1(0x8CD254, 4);
            W32(0x8CD254, Pick({0u, soup()}));
            Keep g2(0x8CD260, 4);
            W32(0x8CD260, Pick({0u, soup()}));
            Keep g3(0x8CD278, 4);
            W32(0x8CD278, Pick({0u, soup()}));
            Keep g4(0x8CD290, 4);
            W32(0x8CD290, Pick({0u, soup()}));
            Keep g5(0x8CD2F0, 4);
            W32(0x8CD2F0, Pick({0u, soup()}));
            Keep g6(0x8CD308, 4);
            W32(0x8CD308, Pick({0u, soup()}));
            Keep g7(0x8CD314, 4);
            W32(0x8CD314, Pick({0u, soup()}));
            Keep g8(0x8CD32C, 4);
            W32(0x8CD32C, Pick({0u, soup()}));
            Keep g9(0x8CD344, 4);
            W32(0x8CD344, Pick({0u, soup()}));
            Keep g10(0x8CD350, 4);
            W32(0x8CD350, Pick({0u, soup()}));
            Keep g11(0x8CD35C, 4);
            W32(0x8CD35C, Pick({0u, soup()}));
            Keep g12(0x8CD368, 4);
            W32(0x8CD368, Pick({0u, soup()}));
            Keep g13(0x8CD374, 4);
            W32(0x8CD374, Pick({0u, soup()}));
            Keep g14(0x8CD380, 4);
            W32(0x8CD380, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006837B0\n", k);
            DT_CASE(c, base, 006837B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep g0(0x8CD23C, 4);
            W32(0x8CD23C, Pick({0u, soup()}));
            Keep g1(0x8CD254, 4);
            W32(0x8CD254, Pick({0u, soup()}));
            Keep g2(0x8CD260, 4);
            W32(0x8CD260, Pick({0u, soup()}));
            Keep g3(0x8CD278, 4);
            W32(0x8CD278, Pick({0u, soup()}));
            Keep g4(0x8CD290, 4);
            W32(0x8CD290, Pick({0u, soup()}));
            Keep g5(0x8CD2F0, 4);
            W32(0x8CD2F0, Pick({0u, soup()}));
            Keep g6(0x8CD308, 4);
            W32(0x8CD308, Pick({0u, soup()}));
            Keep g7(0x8CD314, 4);
            W32(0x8CD314, Pick({0u, soup()}));
            Keep g8(0x8CD32C, 4);
            W32(0x8CD32C, Pick({0u, soup()}));
            Keep g9(0x8CD344, 4);
            W32(0x8CD344, Pick({0u, soup()}));
            Keep g10(0x8CD350, 4);
            W32(0x8CD350, Pick({0u, soup()}));
            Keep g11(0x8CD35C, 4);
            W32(0x8CD35C, Pick({0u, soup()}));
            Keep g12(0x8CD368, 4);
            W32(0x8CD368, Pick({0u, soup()}));
            Keep g13(0x8CD374, 4);
            W32(0x8CD374, Pick({0u, soup()}));
            Keep g14(0x8CD380, 4);
            W32(0x8CD380, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00778860\n", k);
            DT_CASE(c, base, 00778860);
        }
    }
}
