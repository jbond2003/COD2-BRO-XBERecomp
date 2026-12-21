// made-up cases for the functions of agent 2, round 47 (src/decomp/script/*_a2_r47.cpp): soup frames (ecx a pointer
// into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function (+4)
// pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes kept and set to soup blocks. The stand-ins answer 0 or a soup block (dt::g_seq).

DT_FN(004CDF50) DT_FN(00504780) DT_FN(00527E60) DT_FN(00643990) DT_FN(006996F0) DT_FN(0077A050) DT_FN(007A37B0)

DT_SUITE(a2_r47) {
    using namespace dt;
    g_rng = 0xA2470047ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    const uint32_t fs0 = R32(live.fs_base);  // the live SEH chain head
    (void)fs0, (void)kStand;
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s4(0x922494, 4);
            W32(0x922494, kStand);
            Keep s5(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s6(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s7(0x922540, 4);
            W32(0x922540, kStand);
            Keep s8(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x921D88, 4);
            W32(0x921D88, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004CDF50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s4(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s5(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s6(0x922428, 4);
            W32(0x922428, kStand);
            Keep s7(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s8(0x922540, 4);
            W32(0x922540, kStand);
            Keep s9(0x922544, 4);
            W32(0x922544, kStand);
            Keep s10(0x922564, 4);
            W32(0x922564, kStand);
            Keep s11(0x922618, 4);
            W32(0x922618, kStand);
            Keep s12(0x922688, 4);
            W32(0x922688, kStand);
            Keep s13(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s14(0x922928, 4);
            W32(0x922928, kStand);
            Keep s15(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s16(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s17(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x8C8600, 4);
            W32(0x8C8600, Pick({0u, soup()}));
            Keep g1(0x8C860C, 4);
            W32(0x8C860C, Pick({0u, soup()}));
            Keep g2(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g3(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00504780);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s4(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s5(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s6(0x922494, 4);
            W32(0x922494, kStand);
            Keep s7(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s8(0x922564, 4);
            W32(0x922564, kStand);
            Keep s9(0x922688, 4);
            W32(0x922688, kStand);
            Keep s10(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s11(0x9228B4, 4);
            W32(0x9228B4, kStand);
            Keep s12(0x922928, 4);
            W32(0x922928, kStand);
            Keep s13(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s14(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep s15(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s16(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00527E60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92248C, 4);
            W32(0x92248C, kStand);
            Keep s1(0x9228EC, 4);
            W32(0x9228EC, kStand);
            Keep s2(0x922A48, 4);
            W32(0x922A48, kStand);
            Keep s3(0x922A50, 4);
            W32(0x922A50, kStand);
            Keep s4(0x922A58, 4);
            W32(0x922A58, kStand);
            Keep s5(0x922A60, 4);
            W32(0x922A60, kStand);
            Keep s6(0x922A70, 4);
            W32(0x922A70, kStand);
            Keep s7(0x922A78, 4);
            W32(0x922A78, kStand);
            Keep s8(0x922A80, 4);
            W32(0x922A80, kStand);
            Keep s9(0x922A88, 4);
            W32(0x922A88, kStand);
            Keep s10(0x922A90, 4);
            W32(0x922A90, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00643990);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922810, 4);
            W32(0x922810, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006996F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922234, 4);
            W32(0x922234, kStand);
            Keep s4(0x922238, 4);
            W32(0x922238, kStand);
            Keep s5(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s6(0x922540, 4);
            W32(0x922540, kStand);
            Keep s7(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0077A050);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922234, 4);
            W32(0x922234, kStand);
            Keep s4(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007A37B0);
        }
    }
}
