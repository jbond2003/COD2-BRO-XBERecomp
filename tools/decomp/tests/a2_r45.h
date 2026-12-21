// made-up cases for the functions of agent 2, round 45 (src/decomp/script/*_a2_r45.cpp): soup frames (ecx a pointer
// into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function (+4)
// pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes kept and set to soup blocks. The stand-ins answer 0 or a soup block (dt::g_seq).

DT_FN(00438450) DT_FN(0043DF90) DT_FN(0044B2C0) DT_FN(004940D0) DT_FN(0049DA00) DT_FN(0049F720) DT_FN(004A04B0)
DT_FN(004A3900) DT_FN(004AD970) DT_FN(004CFE20) DT_FN(004D52D0) DT_FN(004D6DB0) DT_FN(004DECB0) DT_FN(004DF10C)
DT_FN(004E4F50) DT_FN(004E53AC) DT_FN(004F7AF0) DT_FN(00546F10) DT_FN(0054DE00) DT_FN(00558EC0) DT_FN(0055B979)
DT_FN(0055D0B0) DT_FN(00560500) DT_FN(005630F0) DT_FN(00586690) DT_FN(0058A060) DT_FN(00590EB0) DT_FN(0059EC20)
DT_FN(005A2970) DT_FN(005A663D) DT_FN(005A6CB9) DT_FN(005AC1C9) DT_FN(005FC080) DT_FN(005FCCE0) DT_FN(005FE850)
DT_FN(005FFF70) DT_FN(00630C10) DT_FN(00638A00) DT_FN(0063E4C0) DT_FN(00649760) DT_FN(006547C0) DT_FN(0065D3E0)
DT_FN(0067A940) DT_FN(00687450) DT_FN(0068766D) DT_FN(0068C450) DT_FN(0069F2F0) DT_FN(006BB9F0) DT_FN(007073E0)
DT_FN(00711569) DT_FN(00713110) DT_FN(007251C0) DT_FN(0072A020) DT_FN(007318A0) DT_FN(00746600) DT_FN(0074D970)
DT_FN(00753F00) DT_FN(00756500) DT_FN(007573D0) DT_FN(007589F0) DT_FN(00787E90) DT_FN(007A7360)

DT_SUITE(a2_r45) {
    using namespace dt;
    g_rng = 0xA2450045ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    const uint32_t fs0 = R32(live.fs_base);  // the live SEH chain head
    (void)fs0, (void)kStand;
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00438450);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0043DF90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922170, 4);
            W32(0x922170, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s3(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s4(0x922210, 4);
            W32(0x922210, kStand);
            Keep s5(0x922214, 4);
            W32(0x922214, kStand);
            Keep s6(0x92221C, 4);
            W32(0x92221C, kStand);
            Keep s7(0x922268, 4);
            W32(0x922268, kStand);
            Keep s8(0x922428, 4);
            W32(0x922428, kStand);
            Keep s9(0x922558, 4);
            W32(0x922558, kStand);
            Keep s10(0x922618, 4);
            W32(0x922618, kStand);
            Keep s11(0x922688, 4);
            W32(0x922688, kStand);
            Keep s12(0x9227AC, 4);
            W32(0x9227AC, kStand);
            Keep s13(0x922884, 4);
            W32(0x922884, kStand);
            Keep s14(0x922888, 4);
            W32(0x922888, kStand);
            Keep s15(0x922890, 4);
            W32(0x922890, kStand);
            Keep s16(0x922894, 4);
            W32(0x922894, kStand);
            Keep s17(0x9228D0, 4);
            W32(0x9228D0, kStand);
            Keep s18(0x922928, 4);
            W32(0x922928, kStand);
            Keep s19(0x92297C, 4);
            W32(0x92297C, kStand);
            Keep s20(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s21(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s22(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            Keep g2(0x922EA4, 4);
            W32(0x922EA4, Pick({0u, soup()}));
            Keep g3(0x922EB4, 4);
            W32(0x922EB4, Pick({0u, soup()}));
            Keep g4(0x922EBC, 4);
            W32(0x922EBC, Pick({0u, soup()}));
            Keep g5(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            Keep g6(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0044B2C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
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
            Keep s5(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s6(0x922210, 4);
            W32(0x922210, kStand);
            Keep s7(0x922214, 4);
            W32(0x922214, kStand);
            Keep s8(0x922320, 4);
            W32(0x922320, kStand);
            Keep s9(0x922334, 4);
            W32(0x922334, kStand);
            Keep s10(0x922338, 4);
            W32(0x922338, kStand);
            Keep s11(0x922494, 4);
            W32(0x922494, kStand);
            Keep s12(0x922540, 4);
            W32(0x922540, kStand);
            Keep s13(0x922928, 4);
            W32(0x922928, kStand);
            Keep s14(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s15(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g2(0x922EB4, 4);
            W32(0x922EB4, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004940D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s3(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s4(0x922620, 4);
            W32(0x922620, kStand);
            Keep s5(0x922B38, 4);
            W32(0x922B38, kStand);
            Keep g0(0x8C6280, 4);
            W32(0x8C6280, Pick({0u, soup()}));
            Keep g1(0x8C6284, 4);
            W32(0x8C6284, Pick({0u, soup()}));
            Keep g2(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g3(0x921D20, 4);
            W32(0x921D20, Pick({0u, soup()}));
            Keep g4(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0049DA00);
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
            Keep s4(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s7(0x922688, 4);
            W32(0x922688, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g2(0x922EB4, 4);
            W32(0x922EB4, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0049F720);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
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
            Keep s5(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s6(0x922210, 4);
            W32(0x922210, kStand);
            Keep s7(0x922214, 4);
            W32(0x922214, kStand);
            Keep s8(0x922494, 4);
            W32(0x922494, kStand);
            Keep s9(0x922520, 4);
            W32(0x922520, kStand);
            Keep s10(0x922540, 4);
            W32(0x922540, kStand);
            Keep s11(0x922688, 4);
            W32(0x922688, kStand);
            Keep s12(0x922928, 4);
            W32(0x922928, kStand);
            Keep s13(0x922D50, 4);
            W32(0x922D50, kStand);
            Keep s14(0x922D54, 4);
            W32(0x922D54, kStand);
            Keep s15(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004A04B0);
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
            Keep s4(0x922210, 4);
            W32(0x922210, kStand);
            Keep s5(0x922520, 4);
            W32(0x922520, kStand);
            Keep s6(0x922530, 4);
            W32(0x922530, kStand);
            Keep s7(0x922688, 4);
            W32(0x922688, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g2(0x922EB4, 4);
            W32(0x922EB4, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004A3900);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922210, 4);
            W32(0x922210, kStand);
            Keep s4(0x922214, 4);
            W32(0x922214, kStand);
            Keep s5(0x922308, 4);
            W32(0x922308, kStand);
            Keep s6(0x92230C, 4);
            W32(0x92230C, kStand);
            Keep s7(0x922494, 4);
            W32(0x922494, kStand);
            Keep s8(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s9(0x922540, 4);
            W32(0x922540, kStand);
            Keep s10(0x922558, 4);
            W32(0x922558, kStand);
            Keep s11(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s12(0x922688, 4);
            W32(0x922688, kStand);
            Keep s13(0x922928, 4);
            W32(0x922928, kStand);
            Keep s14(0x922A14, 4);
            W32(0x922A14, kStand);
            Keep s15(0x922A18, 4);
            W32(0x922A18, kStand);
            Keep s16(0x922A1C, 4);
            W32(0x922A1C, kStand);
            Keep s17(0x922A20, 4);
            W32(0x922A20, kStand);
            Keep s18(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s19(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s20(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s21(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s22(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g2(0x922EB4, 4);
            W32(0x922EB4, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004AD970);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s3(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s4(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s5(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s6(0x922210, 4);
            W32(0x922210, kStand);
            Keep s7(0x922214, 4);
            W32(0x922214, kStand);
            Keep s8(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s9(0x922520, 4);
            W32(0x922520, kStand);
            Keep s10(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s11(0x922880, 4);
            W32(0x922880, kStand);
            Keep s12(0x922928, 4);
            W32(0x922928, kStand);
            Keep s13(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s14(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s15(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s16(0x922D54, 4);
            W32(0x922D54, kStand);
            Keep s17(0x922D6C, 4);
            W32(0x922D6C, kStand);
            Keep s18(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004CFE20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x922884, 4);
            W32(0x922884, kStand);
            Keep s3(0x922888, 4);
            W32(0x922888, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x92297C, 4);
            W32(0x92297C, kStand);
            Keep s6(0x922980, 4);
            W32(0x922980, kStand);
            Keep s7(0x922990, 4);
            W32(0x922990, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x922EBC, 4);
            W32(0x922EBC, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004D52D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s5(0x922494, 4);
            W32(0x922494, kStand);
            Keep s6(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s7(0x922540, 4);
            W32(0x922540, kStand);
            Keep s8(0x922548, 4);
            W32(0x922548, kStand);
            Keep s9(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s10(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s11(0x922880, 4);
            W32(0x922880, kStand);
            Keep s12(0x922928, 4);
            W32(0x922928, kStand);
            Keep s13(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s14(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s15(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x921D88, 4);
            W32(0x921D88, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004D6DB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s2(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s3(0x922620, 4);
            W32(0x922620, kStand);
            Keep s4(0x922B38, 4);
            W32(0x922B38, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004DECB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s1(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s2(0x922620, 4);
            W32(0x922620, kStand);
            Keep s3(0x922B38, 4);
            W32(0x922B38, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004DF10C);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s2(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s3(0x922620, 4);
            W32(0x922620, kStand);
            Keep s4(0x922B38, 4);
            W32(0x922B38, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004E4F50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s1(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s2(0x922620, 4);
            W32(0x922620, kStand);
            Keep s3(0x922B38, 4);
            W32(0x922B38, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004E53AC);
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
            Keep s4(0x9222B0, 4);
            W32(0x9222B0, kStand);
            Keep s5(0x9222B4, 4);
            W32(0x9222B4, kStand);
            Keep s6(0x9222B8, 4);
            W32(0x9222B8, kStand);
            Keep s7(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s8(0x9222D0, 4);
            W32(0x9222D0, kStand);
            Keep s9(0x922564, 4);
            W32(0x922564, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s12(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004F7AF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s3(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s4(0x922238, 4);
            W32(0x922238, kStand);
            Keep s5(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s6(0x922290, 4);
            W32(0x922290, kStand);
            Keep s7(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s8(0x922414, 4);
            W32(0x922414, kStand);
            Keep s9(0x922438, 4);
            W32(0x922438, kStand);
            Keep s10(0x922444, 4);
            W32(0x922444, kStand);
            Keep s11(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s12(0x922558, 4);
            W32(0x922558, kStand);
            Keep s13(0x922890, 4);
            W32(0x922890, kStand);
            Keep s14(0x9228A4, 4);
            W32(0x9228A4, kStand);
            Keep s15(0x9228C8, 4);
            W32(0x9228C8, kStand);
            Keep s16(0x9228D4, 4);
            W32(0x9228D4, kStand);
            Keep s17(0x922928, 4);
            W32(0x922928, kStand);
            Keep s18(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s19(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s20(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s21(0x922C30, 4);
            W32(0x922C30, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            Keep g3(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00546F10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922520, 4);
            W32(0x922520, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s6(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep s7(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0054DE00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s3(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s4(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s5(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s6(0x922210, 4);
            W32(0x922210, kStand);
            Keep s7(0x922214, 4);
            W32(0x922214, kStand);
            Keep s8(0x922220, 4);
            W32(0x922220, kStand);
            Keep s9(0x922338, 4);
            W32(0x922338, kStand);
            Keep s10(0x92249C, 4);
            W32(0x92249C, kStand);
            Keep s11(0x922570, 4);
            W32(0x922570, kStand);
            Keep s12(0x922574, 4);
            W32(0x922574, kStand);
            Keep s13(0x922618, 4);
            W32(0x922618, kStand);
            Keep s14(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00558EC0);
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
            Keep s4(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s5(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s6(0x922210, 4);
            W32(0x922210, kStand);
            Keep s7(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s8(0x922364, 4);
            W32(0x922364, kStand);
            Keep s9(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s10(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s11(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep s12(0x922520, 4);
            W32(0x922520, kStand);
            Keep s13(0x922524, 4);
            W32(0x922524, kStand);
            Keep s14(0x922530, 4);
            W32(0x922530, kStand);
            Keep s15(0x922540, 4);
            W32(0x922540, kStand);
            Keep s16(0x922558, 4);
            W32(0x922558, kStand);
            Keep s17(0x9225C0, 4);
            W32(0x9225C0, kStand);
            Keep s18(0x922688, 4);
            W32(0x922688, kStand);
            Keep s19(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s20(0x922710, 4);
            W32(0x922710, kStand);
            Keep s21(0x922730, 4);
            W32(0x922730, kStand);
            Keep s22(0x922928, 4);
            W32(0x922928, kStand);
            Keep s23(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s24(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep s25(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s26(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s27(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s28(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0055B979);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s3(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s4(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s5(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s6(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s7(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s8(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s9(0x922320, 4);
            W32(0x922320, kStand);
            Keep s10(0x922494, 4);
            W32(0x922494, kStand);
            Keep s11(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s12(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s13(0x922520, 4);
            W32(0x922520, kStand);
            Keep s14(0x922530, 4);
            W32(0x922530, kStand);
            Keep s15(0x922540, 4);
            W32(0x922540, kStand);
            Keep s16(0x922570, 4);
            W32(0x922570, kStand);
            Keep s17(0x922574, 4);
            W32(0x922574, kStand);
            Keep s18(0x922618, 4);
            W32(0x922618, kStand);
            Keep s19(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s20(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s21(0x922710, 4);
            W32(0x922710, kStand);
            Keep s22(0x92272C, 4);
            W32(0x92272C, kStand);
            Keep s23(0x9227B0, 4);
            W32(0x9227B0, kStand);
            Keep s24(0x922928, 4);
            W32(0x922928, kStand);
            Keep s25(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s26(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep s27(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s28(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s29(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s30(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0055D0B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s3(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s4(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s5(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s6(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s7(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s8(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s9(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s10(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s11(0x922494, 4);
            W32(0x922494, kStand);
            Keep s12(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s13(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep s14(0x922570, 4);
            W32(0x922570, kStand);
            Keep s15(0x92259C, 4);
            W32(0x92259C, kStand);
            Keep s16(0x9225A0, 4);
            W32(0x9225A0, kStand);
            Keep s17(0x922688, 4);
            W32(0x922688, kStand);
            Keep s18(0x922710, 4);
            W32(0x922710, kStand);
            Keep s19(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s20(0x922880, 4);
            W32(0x922880, kStand);
            Keep s21(0x9228B0, 4);
            W32(0x9228B0, kStand);
            Keep s22(0x922928, 4);
            W32(0x922928, kStand);
            Keep s23(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s24(0x922D74, 4);
            W32(0x922D74, kStand);
            Keep s25(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00560500);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922324, 4);
            W32(0x922324, kStand);
            Keep s2(0x92249C, 4);
            W32(0x92249C, kStand);
            Keep s3(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005630F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep s3(0x92228C, 4);
            W32(0x92228C, kStand);
            Keep s4(0x922290, 4);
            W32(0x922290, kStand);
            Keep s5(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s6(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s7(0x922548, 4);
            W32(0x922548, kStand);
            Keep s8(0x9228DC, 4);
            W32(0x9228DC, kStand);
            Keep s9(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s10(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00586690);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x92232C, 4);
            W32(0x92232C, kStand);
            Keep s2(0x922330, 4);
            W32(0x922330, kStand);
            Keep s3(0x922368, 4);
            W32(0x922368, kStand);
            Keep s4(0x922374, 4);
            W32(0x922374, kStand);
            Keep s5(0x92237C, 4);
            W32(0x92237C, kStand);
            Keep s6(0x922380, 4);
            W32(0x922380, kStand);
            Keep s7(0x92238C, 4);
            W32(0x92238C, kStand);
            Keep s8(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s9(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep s10(0x922548, 4);
            W32(0x922548, kStand);
            Keep s11(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s12(0x922844, 4);
            W32(0x922844, kStand);
            Keep s13(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0058A060);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep s3(0x92228C, 4);
            W32(0x92228C, kStand);
            Keep s4(0x922290, 4);
            W32(0x922290, kStand);
            Keep s5(0x922380, 4);
            W32(0x922380, kStand);
            Keep s6(0x9228DC, 4);
            W32(0x9228DC, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            Keep g2(0x921E7C, 4);
            W32(0x921E7C, Pick({0u, soup()}));
            Keep g3(0x921E80, 4);
            W32(0x921E80, Pick({0u, soup()}));
            Keep g4(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g5(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00590EB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s4(0x922268, 4);
            W32(0x922268, kStand);
            Keep s5(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s6(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s7(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s8(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s9(0x922540, 4);
            W32(0x922540, kStand);
            Keep s10(0x922548, 4);
            W32(0x922548, kStand);
            Keep s11(0x922558, 4);
            W32(0x922558, kStand);
            Keep s12(0x922560, 4);
            W32(0x922560, kStand);
            Keep s13(0x922564, 4);
            W32(0x922564, kStand);
            Keep s14(0x922568, 4);
            W32(0x922568, kStand);
            Keep s15(0x9225A0, 4);
            W32(0x9225A0, kStand);
            Keep s16(0x922794, 4);
            W32(0x922794, kStand);
            Keep s17(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s18(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s19(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s20(0x922844, 4);
            W32(0x922844, kStand);
            Keep s21(0x922928, 4);
            W32(0x922928, kStand);
            Keep s22(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s23(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s24(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s25(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s26(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            Keep g2(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0059EC20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s5(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep s6(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s7(0x92235C, 4);
            W32(0x92235C, kStand);
            Keep s8(0x922360, 4);
            W32(0x922360, kStand);
            Keep s9(0x922410, 4);
            W32(0x922410, kStand);
            Keep s10(0x922494, 4);
            W32(0x922494, kStand);
            Keep s11(0x9224AC, 4);
            W32(0x9224AC, kStand);
            Keep s12(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s13(0x9224F8, 4);
            W32(0x9224F8, kStand);
            Keep s14(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s15(0x922548, 4);
            W32(0x922548, kStand);
            Keep s16(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s17(0x922568, 4);
            W32(0x922568, kStand);
            Keep s18(0x922584, 4);
            W32(0x922584, kStand);
            Keep s19(0x9225A0, 4);
            W32(0x9225A0, kStand);
            Keep s20(0x9225B4, 4);
            W32(0x9225B4, kStand);
            Keep s21(0x9225C0, 4);
            W32(0x9225C0, kStand);
            Keep s22(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s23(0x922620, 4);
            W32(0x922620, kStand);
            Keep s24(0x92265C, 4);
            W32(0x92265C, kStand);
            Keep s25(0x922660, 4);
            W32(0x922660, kStand);
            Keep s26(0x922664, 4);
            W32(0x922664, kStand);
            Keep s27(0x922668, 4);
            W32(0x922668, kStand);
            Keep s28(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s29(0x922928, 4);
            W32(0x922928, kStand);
            Keep s30(0x922A08, 4);
            W32(0x922A08, kStand);
            Keep s31(0x922A10, 4);
            W32(0x922A10, kStand);
            Keep s32(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s33(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s34(0x922B8C, 4);
            W32(0x922B8C, kStand);
            Keep s35(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s36(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s37(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep s38(0x922C34, 4);
            W32(0x922C34, kStand);
            Keep s39(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s40(0x922D2C, 4);
            W32(0x922D2C, kStand);
            Keep g0(0x8C9188, 4);
            W32(0x8C9188, Pick({0u, soup()}));
            Keep g1(0x8C9194, 4);
            W32(0x8C9194, Pick({0u, soup()}));
            Keep g2(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g3(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            Keep g4(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g5(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005A2970);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s5(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep s6(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s7(0x92235C, 4);
            W32(0x92235C, kStand);
            Keep s8(0x922360, 4);
            W32(0x922360, kStand);
            Keep s9(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s10(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s11(0x922548, 4);
            W32(0x922548, kStand);
            Keep s12(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s13(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s14(0x922620, 4);
            W32(0x922620, kStand);
            Keep s15(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s16(0x922928, 4);
            W32(0x922928, kStand);
            Keep s17(0x922A08, 4);
            W32(0x922A08, kStand);
            Keep s18(0x922A10, 4);
            W32(0x922A10, kStand);
            Keep s19(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s20(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s21(0x922B8C, 4);
            W32(0x922B8C, kStand);
            Keep s22(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s23(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep s24(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s25(0x922D2C, 4);
            W32(0x922D2C, kStand);
            Keep g0(0x8C9188, 4);
            W32(0x8C9188, Pick({0u, soup()}));
            Keep g1(0x8C9194, 4);
            W32(0x8C9194, Pick({0u, soup()}));
            Keep g2(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g3(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005A663D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s4(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep s5(0x92235C, 4);
            W32(0x92235C, kStand);
            Keep s6(0x922360, 4);
            W32(0x922360, kStand);
            Keep s7(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s8(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s9(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s10(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s11(0x922620, 4);
            W32(0x922620, kStand);
            Keep s12(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s13(0x922928, 4);
            W32(0x922928, kStand);
            Keep s14(0x922A08, 4);
            W32(0x922A08, kStand);
            Keep s15(0x922A10, 4);
            W32(0x922A10, kStand);
            Keep s16(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s17(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s18(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s19(0x922D2C, 4);
            W32(0x922D2C, kStand);
            Keep g0(0x8C9188, 4);
            W32(0x8C9188, Pick({0u, soup()}));
            Keep g1(0x8C9194, 4);
            W32(0x8C9194, Pick({0u, soup()}));
            Keep g2(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g3(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005A6CB9);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92214C, 4);
            W32(0x92214C, kStand);
            Keep s1(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s2(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s3(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s4(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s5(0x922230, 4);
            W32(0x922230, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005AC1C9);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005FC080);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005FCCE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s4(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep s5(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s6(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s7(0x9223A4, 4);
            W32(0x9223A4, kStand);
            Keep s8(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s9(0x922520, 4);
            W32(0x922520, kStand);
            Keep s10(0x922548, 4);
            W32(0x922548, kStand);
            Keep s11(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s12(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s13(0x922794, 4);
            W32(0x922794, kStand);
            Keep s14(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s15(0x922820, 4);
            W32(0x922820, kStand);
            Keep s16(0x922824, 4);
            W32(0x922824, kStand);
            Keep s17(0x922828, 4);
            W32(0x922828, kStand);
            Keep s18(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s19(0x922880, 4);
            W32(0x922880, kStand);
            Keep s20(0x922928, 4);
            W32(0x922928, kStand);
            Keep s21(0x922A40, 4);
            W32(0x922A40, kStand);
            Keep s22(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s23(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s24(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s25(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s26(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005FE850);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9222AC, 4);
            W32(0x9222AC, kStand);
            Keep s2(0x9222B4, 4);
            W32(0x9222B4, kStand);
            Keep s3(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s4(0x9222D0, 4);
            W32(0x9222D0, kStand);
            Keep s5(0x9222D4, 4);
            W32(0x9222D4, kStand);
            Keep s6(0x922308, 4);
            W32(0x922308, kStand);
            Keep s7(0x922324, 4);
            W32(0x922324, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005FFF70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x922EA4, 4);
            W32(0x922EA4, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00630C10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922268, 4);
            W32(0x922268, kStand);
            Keep s5(0x922888, 4);
            W32(0x922888, kStand);
            Keep s6(0x922890, 4);
            W32(0x922890, kStand);
            Keep s7(0x922894, 4);
            W32(0x922894, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x92298C, 4);
            W32(0x92298C, kStand);
            Keep s10(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00638A00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s3(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s4(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s5(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s6(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s7(0x922574, 4);
            W32(0x922574, kStand);
            Keep s8(0x922618, 4);
            W32(0x922618, kStand);
            Keep s9(0x9227B0, 4);
            W32(0x9227B0, kStand);
            Keep s10(0x9228B0, 4);
            W32(0x9228B0, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x922EA4, 4);
            W32(0x922EA4, Pick({0u, soup()}));
            Keep g2(0x922EBC, 4);
            W32(0x922EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0063E4C0);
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
            Keep s4(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s5(0x922268, 4);
            W32(0x922268, kStand);
            Keep s6(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s7(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s8(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s9(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s10(0x922540, 4);
            W32(0x922540, kStand);
            Keep s11(0x922618, 4);
            W32(0x922618, kStand);
            Keep s12(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s13(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s14(0x922794, 4);
            W32(0x922794, kStand);
            Keep s15(0x922928, 4);
            W32(0x922928, kStand);
            Keep s16(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s17(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep s18(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s19(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s20(0x922D54, 4);
            W32(0x922D54, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x921F18, 4);
            W32(0x921F18, Pick({0u, soup()}));
            Keep g2(0x922EA4, 4);
            W32(0x922EA4, Pick({0u, soup()}));
            Keep g3(0x922EBC, 4);
            W32(0x922EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00649760);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s3(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s4(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s5(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s6(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s7(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s8(0x922618, 4);
            W32(0x922618, kStand);
            Keep s9(0x922688, 4);
            W32(0x922688, kStand);
            Keep s10(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s11(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s12(0x922928, 4);
            W32(0x922928, kStand);
            Keep s13(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s14(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006547C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s3(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s4(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s5(0x92249C, 4);
            W32(0x92249C, kStand);
            Keep s6(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s7(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s8(0x922540, 4);
            W32(0x922540, kStand);
            Keep s9(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922A08, 4);
            W32(0x922A08, kStand);
            Keep s12(0x922A10, 4);
            W32(0x922A10, kStand);
            Keep s13(0x922A14, 4);
            W32(0x922A14, kStand);
            Keep s14(0x922A18, 4);
            W32(0x922A18, kStand);
            Keep s15(0x922A1C, 4);
            W32(0x922A1C, kStand);
            Keep s16(0x922A20, 4);
            W32(0x922A20, kStand);
            Keep s17(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s18(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s19(0x922E30, 4);
            W32(0x922E30, kStand);
            Keep s20(0x922E34, 4);
            W32(0x922E34, kStand);
            Keep s21(0x922E38, 4);
            W32(0x922E38, kStand);
            Keep s22(0x922E3C, 4);
            W32(0x922E3C, kStand);
            Keep s23(0x922E40, 4);
            W32(0x922E40, kStand);
            Keep s24(0x922E44, 4);
            W32(0x922E44, kStand);
            Keep s25(0x922E48, 4);
            W32(0x922E48, kStand);
            Keep s26(0x922E4C, 4);
            W32(0x922E4C, kStand);
            Keep s27(0x922E50, 4);
            W32(0x922E50, kStand);
            Keep s28(0x922E54, 4);
            W32(0x922E54, kStand);
            Keep s29(0x922E58, 4);
            W32(0x922E58, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x921F18, 4);
            W32(0x921F18, Pick({0u, soup()}));
            Keep g2(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            Keep g3(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0065D3E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s4(0x9221E0, 4);
            W32(0x9221E0, kStand);
            Keep s5(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s6(0x922520, 4);
            W32(0x922520, kStand);
            Keep s7(0x922540, 4);
            W32(0x922540, kStand);
            Keep s8(0x922558, 4);
            W32(0x922558, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s12(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s13(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s14(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s15(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s16(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s17(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            Keep g1(0x922EA4, 4);
            W32(0x922EA4, Pick({0u, soup()}));
            Keep g2(0x922EBC, 4);
            W32(0x922EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0067A940);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x922558, 4);
            W32(0x922558, kStand);
            Keep s5(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s8(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s9(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s10(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s11(0x922C8C, 4);
            W32(0x922C8C, kStand);
            Keep s12(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s13(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g2(0x922EA4, 4);
            W32(0x922EA4, Pick({0u, soup()}));
            Keep g3(0x922EBC, 4);
            W32(0x922EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00687450);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x922558, 4);
            W32(0x922558, kStand);
            Keep s5(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s8(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s9(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s10(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s11(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s12(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g2(0x922EA4, 4);
            W32(0x922EA4, Pick({0u, soup()}));
            Keep g3(0x922EBC, 4);
            W32(0x922EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0068766D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x922210, 4);
            W32(0x922210, kStand);
            Keep s5(0x922320, 4);
            W32(0x922320, kStand);
            Keep s6(0x922618, 4);
            W32(0x922618, kStand);
            Keep s7(0x922688, 4);
            W32(0x922688, kStand);
            Keep s8(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0068C450);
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
            Keep s4(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s5(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s6(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s7(0x922210, 4);
            W32(0x922210, kStand);
            Keep s8(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s9(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s10(0x922320, 4);
            W32(0x922320, kStand);
            Keep s11(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s12(0x922428, 4);
            W32(0x922428, kStand);
            Keep s13(0x922540, 4);
            W32(0x922540, kStand);
            Keep s14(0x922558, 4);
            W32(0x922558, kStand);
            Keep s15(0x922618, 4);
            W32(0x922618, kStand);
            Keep s16(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s17(0x922880, 4);
            W32(0x922880, kStand);
            Keep s18(0x922888, 4);
            W32(0x922888, kStand);
            Keep s19(0x922890, 4);
            W32(0x922890, kStand);
            Keep s20(0x922894, 4);
            W32(0x922894, kStand);
            Keep s21(0x922928, 4);
            W32(0x922928, kStand);
            Keep s22(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s23(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0069F2F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s3(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s4(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s5(0x922210, 4);
            W32(0x922210, kStand);
            Keep s6(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s7(0x922444, 4);
            W32(0x922444, kStand);
            Keep s8(0x922624, 4);
            W32(0x922624, kStand);
            Keep s9(0x9228B8, 4);
            W32(0x9228B8, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922B8C, 4);
            W32(0x922B8C, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x921FA8, 4);
            W32(0x921FA8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006BB9F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s7(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep s8(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007073E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A0, 4);
            W32(0x9221A0, kStand);
            Keep s2(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s5(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s6(0x9225CC, 4);
            W32(0x9225CC, kStand);
            Keep s7(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s8(0x922620, 4);
            W32(0x922620, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep g0(0x8CBC0C, 4);
            W32(0x8CBC0C, Pick({0u, soup()}));
            Keep g1(0x8CBCF0, 4);
            W32(0x8CBCF0, Pick({0u, soup()}));
            Keep g2(0x8CBD14, 4);
            W32(0x8CBD14, Pick({0u, soup()}));
            Keep g3(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g4(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g5(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00711569);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x92219C, 4);
            W32(0x92219C, kStand);
            Keep s3(0x9221A0, 4);
            W32(0x9221A0, kStand);
            Keep s4(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s5(0x9225CC, 4);
            W32(0x9225CC, kStand);
            Keep s6(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s7(0x922620, 4);
            W32(0x922620, kStand);
            Keep s8(0x9228A4, 4);
            W32(0x9228A4, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep g0(0x8CBA38, 4);
            W32(0x8CBA38, Pick({0u, soup()}));
            Keep g1(0x8CBAB0, 4);
            W32(0x8CBAB0, Pick({0u, soup()}));
            Keep g2(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g3(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g4(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00713110);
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
            Keep s4(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s5(0x922320, 4);
            W32(0x922320, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            Keep g2(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g3(0x922EBC, 4);
            W32(0x922EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007251C0);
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
            Keep s4(0x9221E8, 4);
            W32(0x9221E8, kStand);
            Keep s5(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s6(0x922214, 4);
            W32(0x922214, kStand);
            Keep s7(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s8(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s9(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s10(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep s11(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s12(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s13(0x922540, 4);
            W32(0x922540, kStand);
            Keep s14(0x922688, 4);
            W32(0x922688, kStand);
            Keep s15(0x922730, 4);
            W32(0x922730, kStand);
            Keep s16(0x922820, 4);
            W32(0x922820, kStand);
            Keep s17(0x922824, 4);
            W32(0x922824, kStand);
            Keep s18(0x922828, 4);
            W32(0x922828, kStand);
            Keep s19(0x922928, 4);
            W32(0x922928, kStand);
            Keep s20(0x922A30, 4);
            W32(0x922A30, kStand);
            Keep s21(0x922A34, 4);
            W32(0x922A34, kStand);
            Keep s22(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s23(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0072A020);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x922320, 4);
            W32(0x922320, kStand);
            Keep s5(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s6(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep s7(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s8(0x922684, 4);
            W32(0x922684, kStand);
            Keep s9(0x922688, 4);
            W32(0x922688, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s13(0x922C8C, 4);
            W32(0x922C8C, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            Keep g2(0x922EBC, 4);
            W32(0x922EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007318A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922444, 4);
            W32(0x922444, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922558, 4);
            W32(0x922558, kStand);
            Keep s6(0x922794, 4);
            W32(0x922794, kStand);
            Keep s7(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s9(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00746600);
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
            Keep s4(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s5(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s6(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s7(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s8(0x922558, 4);
            W32(0x922558, kStand);
            Keep s9(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s10(0x922688, 4);
            W32(0x922688, kStand);
            Keep s11(0x922710, 4);
            W32(0x922710, kStand);
            Keep s12(0x9227C4, 4);
            W32(0x9227C4, kStand);
            Keep s13(0x9227D0, 4);
            W32(0x9227D0, kStand);
            Keep s14(0x9227E0, 4);
            W32(0x9227E0, kStand);
            Keep s15(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s16(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s17(0x922820, 4);
            W32(0x922820, kStand);
            Keep s18(0x922824, 4);
            W32(0x922824, kStand);
            Keep s19(0x922828, 4);
            W32(0x922828, kStand);
            Keep s20(0x922928, 4);
            W32(0x922928, kStand);
            Keep s21(0x922A30, 4);
            W32(0x922A30, kStand);
            Keep s22(0x922A34, 4);
            W32(0x922A34, kStand);
            Keep s23(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s24(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s25(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            Keep g2(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0074D970);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922618, 4);
            W32(0x922618, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00753F00);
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
            Keep s4(0x922214, 4);
            W32(0x922214, kStand);
            Keep s5(0x922520, 4);
            W32(0x922520, kStand);
            Keep s6(0x922618, 4);
            W32(0x922618, kStand);
            Keep s7(0x922688, 4);
            W32(0x922688, kStand);
            Keep s8(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s11(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00756500);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922210, 4);
            W32(0x922210, kStand);
            Keep s4(0x922214, 4);
            W32(0x922214, kStand);
            Keep s5(0x922520, 4);
            W32(0x922520, kStand);
            Keep s6(0x922618, 4);
            W32(0x922618, kStand);
            Keep s7(0x922688, 4);
            W32(0x922688, kStand);
            Keep s8(0x922730, 4);
            W32(0x922730, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s11(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007573D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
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
            Keep s5(0x922214, 4);
            W32(0x922214, kStand);
            Keep s6(0x922444, 4);
            W32(0x922444, kStand);
            Keep s7(0x922558, 4);
            W32(0x922558, kStand);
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
            Keep s13(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s14(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007589F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s2(0x922200, 4);
            W32(0x922200, kStand);
            Keep s3(0x922880, 4);
            W32(0x922880, kStand);
            Keep s4(0x922890, 4);
            W32(0x922890, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00787E90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922170, 4);
            W32(0x922170, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s4(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s5(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922A08, 4);
            W32(0x922A08, kStand);
            Keep s8(0x922A10, 4);
            W32(0x922A10, kStand);
            Keep s9(0x922A14, 4);
            W32(0x922A14, kStand);
            Keep s10(0x922A18, 4);
            W32(0x922A18, kStand);
            Keep s11(0x922A1C, 4);
            W32(0x922A1C, kStand);
            Keep s12(0x922A20, 4);
            W32(0x922A20, kStand);
            Keep s13(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s14(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s15(0x922D2C, 4);
            W32(0x922D2C, kStand);
            Keep s16(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007A7360);
        }
    }
}
