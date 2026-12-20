// made-up cases for the functions of agent 2, round 31 (src/decomp/script/*_a2_r31.cpp): soup frames (ecx a pointer
// into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function (+4)
// pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes kept and set to soup blocks. The stand-ins answer 0 or a soup block (dt::g_seq).

DT_FN(00422580) DT_FN(0042B910) DT_FN(00446D40) DT_FN(004558F0) DT_FN(00465BD0) DT_FN(00489910) DT_FN(0048ADC0)
DT_FN(0048B6CA) DT_FN(0048CF68) DT_FN(0048DB00) DT_FN(00498F80) DT_FN(004995B0) DT_FN(004A6860) DT_FN(004C1480)
DT_FN(004C6AA0) DT_FN(004D61F0) DT_FN(004E2AA0) DT_FN(004E2EE0) DT_FN(004E3510) DT_FN(004E3B40) DT_FN(004E4170)
DT_FN(004E47A0) DT_FN(00513410) DT_FN(005139F0) DT_FN(00518F50) DT_FN(00537020) DT_FN(0054A0A0) DT_FN(00553C4D)
DT_FN(0056F110) DT_FN(00570460) DT_FN(00570940) DT_FN(005711A0) DT_FN(00572A80) DT_FN(005A00A0) DT_FN(005AA129)
DT_FN(005FA960) DT_FN(0060DDA0) DT_FN(00627B70) DT_FN(00645689) DT_FN(006669A0) DT_FN(0068EB30) DT_FN(006A9AE0)
DT_FN(006AAAA0) DT_FN(006D72A0) DT_FN(006E8AA0) DT_FN(006EC8C0) DT_FN(006F7BB0) DT_FN(006FE9D0) DT_FN(006FEFD0)
DT_FN(00700420) DT_FN(00702B30) DT_FN(00708F00) DT_FN(00773860) DT_FN(007A2179)

DT_SUITE(a2_r31) {
    using namespace dt;
    g_rng = 0xA2310031ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    const uint32_t fs0 = R32(live.fs_base);  // the live SEH chain head
    (void)fs0;
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep g0(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00422580);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x922230, 4);
            W32(0x922230, kStand);
            Keep s2(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s3(0x922284, 4);
            W32(0x922284, kStand);
            Keep s4(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921CD0, 4);
            W32(0x921CD0, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0042B910);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00446D40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004558F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922EAC, 4);
            W32(0x922EAC, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            Keep g2(0x922ED0, 4);
            W32(0x922ED0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00465BD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s1(0x922494, 4);
            W32(0x922494, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            Keep g1(0x922E84, 4);
            W32(0x922E84, soup());
            Keep g2(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00489910);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            Keep g1(0x922EAC, 4);
            W32(0x922EAC, soup());
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, soup());
            Keep g3(0x922ED0, 4);
            W32(0x922ED0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0048ADC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x8C6248, 4);
            W32(0x8C6248, soup());
            Keep g1(0x8C6268, 4);
            W32(0x8C6268, soup());
            Keep g2(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            c.ebx = Rand() % 4;
            W32(c.ecx + 0x8EC, Rand() % 6);
            W32(R32(0x921D04) + 0x8EC, Rand() % 6);  // the count it reads again through the level object
            W32(c.esp + 0x10, Rand() % 3);
            DT_CASE(c, base, 0048B6CA);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x8C6240, 4);
            W32(0x8C6240, soup());
            Keep g1(0x8C6244, 4);
            W32(0x8C6244, soup());
            Keep g2(0x8C6248, 4);
            W32(0x8C6248, soup());
            Keep g3(0x921D04, 4);
            W32(0x921D04, soup());
            Keep g4(0x922EAC, 4);
            W32(0x922EAC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0048CF68);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s3(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s4(0x922328, 4);
            W32(0x922328, kStand);
            Keep s5(0x92232C, 4);
            W32(0x92232C, kStand);
            Keep s6(0x922494, 4);
            W32(0x922494, kStand);
            Keep s7(0x922548, 4);
            W32(0x922548, kStand);
            Keep s8(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s9(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0048DB00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C62A4, 4);
            W32(0x8C62A4, soup());
            Keep g1(0x8C62B0, 4);
            W32(0x8C62B0, soup());
            Keep g2(0x8C62BC, 4);
            W32(0x8C62BC, soup());
            Keep g3(0x8C62C8, 4);
            W32(0x8C62C8, soup());
            Keep g4(0x8C62D4, 4);
            W32(0x8C62D4, soup());
            Keep g5(0x8C62E0, 4);
            W32(0x8C62E0, soup());
            Keep g6(0x8C62EC, 4);
            W32(0x8C62EC, soup());
            Keep g7(0x8C62F8, 4);
            W32(0x8C62F8, soup());
            Keep g8(0x8C6304, 4);
            W32(0x8C6304, soup());
            Keep g9(0x8C6310, 4);
            W32(0x8C6310, soup());
            Keep g10(0x8C631C, 4);
            W32(0x8C631C, soup());
            Keep g11(0x8C6328, 4);
            W32(0x8C6328, soup());
            Keep g12(0x8C6334, 4);
            W32(0x8C6334, soup());
            Keep g13(0x8C6340, 4);
            W32(0x8C6340, soup());
            Keep g14(0x8C634C, 4);
            W32(0x8C634C, soup());
            Keep g15(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00498F80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C6C7C, 4);
            W32(0x8C6C7C, soup());
            Keep g1(0x8C6C88, 4);
            W32(0x8C6C88, soup());
            Keep g2(0x8C6C94, 4);
            W32(0x8C6C94, soup());
            Keep g3(0x8C6CA0, 4);
            W32(0x8C6CA0, soup());
            Keep g4(0x8C6CAC, 4);
            W32(0x8C6CAC, soup());
            Keep g5(0x8C6CB8, 4);
            W32(0x8C6CB8, soup());
            Keep g6(0x8C6CC4, 4);
            W32(0x8C6CC4, soup());
            Keep g7(0x8C6CD0, 4);
            W32(0x8C6CD0, soup());
            Keep g8(0x8C6CDC, 4);
            W32(0x8C6CDC, soup());
            Keep g9(0x8C6CE8, 4);
            W32(0x8C6CE8, soup());
            Keep g10(0x8C6CF4, 4);
            W32(0x8C6CF4, soup());
            Keep g11(0x8C6D00, 4);
            W32(0x8C6D00, soup());
            Keep g12(0x8C6D0C, 4);
            W32(0x8C6D0C, soup());
            Keep g13(0x8C6D18, 4);
            W32(0x8C6D18, soup());
            Keep g14(0x8C6D24, 4);
            W32(0x8C6D24, soup());
            Keep g15(0x921D04, 4);
            W32(0x921D04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004995B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004A6860);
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
            Keep s4(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s5(0x922D6C, 4);
            W32(0x922D6C, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004C1480);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922268, 4);
            W32(0x922268, kStand);
            Keep s2(0x92227C, 4);
            W32(0x92227C, kStand);
            Keep s3(0x922280, 4);
            W32(0x922280, kStand);
            Keep s4(0x922290, 4);
            W32(0x922290, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004C6AA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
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
            Keep s9(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004D61F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C7670, 4);
            W32(0x8C7670, soup());
            Keep g1(0x8C767C, 4);
            W32(0x8C767C, soup());
            Keep g2(0x8C7688, 4);
            W32(0x8C7688, soup());
            Keep g3(0x8C7694, 4);
            W32(0x8C7694, soup());
            Keep g4(0x8C76A0, 4);
            W32(0x8C76A0, soup());
            Keep g5(0x8C76AC, 4);
            W32(0x8C76AC, soup());
            Keep g6(0x8C76B8, 4);
            W32(0x8C76B8, soup());
            Keep g7(0x8C76C4, 4);
            W32(0x8C76C4, soup());
            Keep g8(0x8C76D0, 4);
            W32(0x8C76D0, soup());
            Keep g9(0x8C76DC, 4);
            W32(0x8C76DC, soup());
            Keep g10(0x921D6C, 4);
            W32(0x921D6C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004E2AA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C75BC, 4);
            W32(0x8C75BC, soup());
            Keep g1(0x8C75C8, 4);
            W32(0x8C75C8, soup());
            Keep g2(0x8C75D4, 4);
            W32(0x8C75D4, soup());
            Keep g3(0x8C75E0, 4);
            W32(0x8C75E0, soup());
            Keep g4(0x8C75EC, 4);
            W32(0x8C75EC, soup());
            Keep g5(0x8C75F8, 4);
            W32(0x8C75F8, soup());
            Keep g6(0x8C7604, 4);
            W32(0x8C7604, soup());
            Keep g7(0x8C7610, 4);
            W32(0x8C7610, soup());
            Keep g8(0x8C761C, 4);
            W32(0x8C761C, soup());
            Keep g9(0x8C7628, 4);
            W32(0x8C7628, soup());
            Keep g10(0x8C7634, 4);
            W32(0x8C7634, soup());
            Keep g11(0x8C7640, 4);
            W32(0x8C7640, soup());
            Keep g12(0x8C764C, 4);
            W32(0x8C764C, soup());
            Keep g13(0x8C7658, 4);
            W32(0x8C7658, soup());
            Keep g14(0x8C7664, 4);
            W32(0x8C7664, soup());
            Keep g15(0x921D6C, 4);
            W32(0x921D6C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004E2EE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C6F20, 4);
            W32(0x8C6F20, soup());
            Keep g1(0x8C6F2C, 4);
            W32(0x8C6F2C, soup());
            Keep g2(0x8C6F38, 4);
            W32(0x8C6F38, soup());
            Keep g3(0x8C6F44, 4);
            W32(0x8C6F44, soup());
            Keep g4(0x8C6F50, 4);
            W32(0x8C6F50, soup());
            Keep g5(0x8C6F5C, 4);
            W32(0x8C6F5C, soup());
            Keep g6(0x8C6F68, 4);
            W32(0x8C6F68, soup());
            Keep g7(0x8C6F74, 4);
            W32(0x8C6F74, soup());
            Keep g8(0x8C6F80, 4);
            W32(0x8C6F80, soup());
            Keep g9(0x8C6F8C, 4);
            W32(0x8C6F8C, soup());
            Keep g10(0x8C6F98, 4);
            W32(0x8C6F98, soup());
            Keep g11(0x8C6FA4, 4);
            W32(0x8C6FA4, soup());
            Keep g12(0x8C6FB0, 4);
            W32(0x8C6FB0, soup());
            Keep g13(0x8C6FBC, 4);
            W32(0x8C6FBC, soup());
            Keep g14(0x8C6FC8, 4);
            W32(0x8C6FC8, soup());
            Keep g15(0x921D6C, 4);
            W32(0x921D6C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004E3510);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C76E8, 4);
            W32(0x8C76E8, soup());
            Keep g1(0x8C76F4, 4);
            W32(0x8C76F4, soup());
            Keep g2(0x8C7700, 4);
            W32(0x8C7700, soup());
            Keep g3(0x8C770C, 4);
            W32(0x8C770C, soup());
            Keep g4(0x8C7718, 4);
            W32(0x8C7718, soup());
            Keep g5(0x8C7724, 4);
            W32(0x8C7724, soup());
            Keep g6(0x8C7730, 4);
            W32(0x8C7730, soup());
            Keep g7(0x8C773C, 4);
            W32(0x8C773C, soup());
            Keep g8(0x8C7748, 4);
            W32(0x8C7748, soup());
            Keep g9(0x8C7754, 4);
            W32(0x8C7754, soup());
            Keep g10(0x8C7760, 4);
            W32(0x8C7760, soup());
            Keep g11(0x8C776C, 4);
            W32(0x8C776C, soup());
            Keep g12(0x8C7778, 4);
            W32(0x8C7778, soup());
            Keep g13(0x8C7784, 4);
            W32(0x8C7784, soup());
            Keep g14(0x8C7790, 4);
            W32(0x8C7790, soup());
            Keep g15(0x921D6C, 4);
            W32(0x921D6C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004E3B40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C6FD4, 4);
            W32(0x8C6FD4, soup());
            Keep g1(0x8C6FE0, 4);
            W32(0x8C6FE0, soup());
            Keep g2(0x8C6FEC, 4);
            W32(0x8C6FEC, soup());
            Keep g3(0x8C6FF8, 4);
            W32(0x8C6FF8, soup());
            Keep g4(0x8C7004, 4);
            W32(0x8C7004, soup());
            Keep g5(0x8C7010, 4);
            W32(0x8C7010, soup());
            Keep g6(0x8C701C, 4);
            W32(0x8C701C, soup());
            Keep g7(0x8C7028, 4);
            W32(0x8C7028, soup());
            Keep g8(0x8C7034, 4);
            W32(0x8C7034, soup());
            Keep g9(0x8C7040, 4);
            W32(0x8C7040, soup());
            Keep g10(0x8C704C, 4);
            W32(0x8C704C, soup());
            Keep g11(0x8C7058, 4);
            W32(0x8C7058, soup());
            Keep g12(0x8C7064, 4);
            W32(0x8C7064, soup());
            Keep g13(0x8C7070, 4);
            W32(0x8C7070, soup());
            Keep g14(0x8C707C, 4);
            W32(0x8C707C, soup());
            Keep g15(0x921D6C, 4);
            W32(0x921D6C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004E4170);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C7088, 4);
            W32(0x8C7088, soup());
            Keep g1(0x8C7094, 4);
            W32(0x8C7094, soup());
            Keep g2(0x8C70A0, 4);
            W32(0x8C70A0, soup());
            Keep g3(0x8C70AC, 4);
            W32(0x8C70AC, soup());
            Keep g4(0x8C70B8, 4);
            W32(0x8C70B8, soup());
            Keep g5(0x8C70C4, 4);
            W32(0x8C70C4, soup());
            Keep g6(0x8C70D0, 4);
            W32(0x8C70D0, soup());
            Keep g7(0x8C70DC, 4);
            W32(0x8C70DC, soup());
            Keep g8(0x8C70E8, 4);
            W32(0x8C70E8, soup());
            Keep g9(0x8C70F4, 4);
            W32(0x8C70F4, soup());
            Keep g10(0x8C7100, 4);
            W32(0x8C7100, soup());
            Keep g11(0x8C710C, 4);
            W32(0x8C710C, soup());
            Keep g12(0x8C7118, 4);
            W32(0x8C7118, soup());
            Keep g13(0x8C7124, 4);
            W32(0x8C7124, soup());
            Keep g14(0x8C7130, 4);
            W32(0x8C7130, soup());
            Keep g15(0x921D6C, 4);
            W32(0x921D6C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 004E47A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9224E0, 4);
            W32(0x9224E0, kStand);
            Keep s2(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s3(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s4(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s7(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep s8(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00513410);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s2(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s5(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep s6(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005139F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C86E4, 4);
            W32(0x8C86E4, soup());
            Keep g1(0x8C86F0, 4);
            W32(0x8C86F0, soup());
            Keep g2(0x8C86FC, 4);
            W32(0x8C86FC, soup());
            Keep g3(0x8C8708, 4);
            W32(0x8C8708, soup());
            Keep g4(0x8C8714, 4);
            W32(0x8C8714, soup());
            Keep g5(0x921DBC, 4);
            W32(0x921DBC, soup());
            Keep g6(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00518F50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C8E50, 4);
            W32(0x8C8E50, soup());
            Keep g1(0x8C8E5C, 4);
            W32(0x8C8E5C, soup());
            Keep g2(0x8C8E68, 4);
            W32(0x8C8E68, soup());
            Keep g3(0x8C8E74, 4);
            W32(0x8C8E74, soup());
            Keep g4(0x8C8E80, 4);
            W32(0x8C8E80, soup());
            Keep g5(0x8C8E8C, 4);
            W32(0x8C8E8C, soup());
            Keep g6(0x8C8E98, 4);
            W32(0x8C8E98, soup());
            Keep g7(0x8C8EA4, 4);
            W32(0x8C8EA4, soup());
            Keep g8(0x8C8EB0, 4);
            W32(0x8C8EB0, soup());
            Keep g9(0x8C8EBC, 4);
            W32(0x8C8EBC, soup());
            Keep g10(0x8C8EC8, 4);
            W32(0x8C8EC8, soup());
            Keep g11(0x8C8ED4, 4);
            W32(0x8C8ED4, soup());
            Keep g12(0x8C8EE0, 4);
            W32(0x8C8EE0, soup());
            Keep g13(0x8C8EEC, 4);
            W32(0x8C8EEC, soup());
            Keep g14(0x8C8EF8, 4);
            W32(0x8C8EF8, soup());
            Keep g15(0x8C8F04, 4);
            W32(0x8C8F04, soup());
            Keep g16(0x8C8F10, 4);
            W32(0x8C8F10, soup());
            Keep g17(0x8C8F1C, 4);
            W32(0x8C8F1C, soup());
            Keep g18(0x8C8F28, 4);
            W32(0x8C8F28, soup());
            Keep g19(0x8C8F34, 4);
            W32(0x8C8F34, soup());
            Keep g20(0x8C8F40, 4);
            W32(0x8C8F40, soup());
            Keep g21(0x8C8F4C, 4);
            W32(0x8C8F4C, soup());
            Keep g22(0x8C8F58, 4);
            W32(0x8C8F58, soup());
            Keep g23(0x8C8F64, 4);
            W32(0x8C8F64, soup());
            Keep g24(0x8C8F70, 4);
            W32(0x8C8F70, soup());
            Keep g25(0x8C8F7C, 4);
            W32(0x8C8F7C, soup());
            Keep g26(0x8C8F88, 4);
            W32(0x8C8F88, soup());
            Keep g27(0x8C8F94, 4);
            W32(0x8C8F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00537020);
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
            Keep s4(0x922B88, 4);
            W32(0x922B88, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0054A0A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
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
            W32(0x921E04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            c.edi = Rand() % 6;
            DT_CASE(c, base, 00553C4D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            Keep g2(0x922ED0, 4);
            W32(0x922ED0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0056F110);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s6(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, soup());
            Keep g3(0x922ED0, 4);
            W32(0x922ED0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00570460);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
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
            Keep s5(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00570940);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005711A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922304, 4);
            W32(0x922304, kStand);
            Keep s1(0x9224F8, 4);
            W32(0x9224F8, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep s3(0x922584, 4);
            W32(0x922584, kStand);
            Keep s4(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s5(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00572A80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922268, 4);
            W32(0x922268, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            Keep g2(0x922ED0, 4);
            W32(0x922ED0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005A00A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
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
            W32(0x921E54, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005AA129);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005FA960);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922268, 4);
            W32(0x922268, kStand);
            Keep s1(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            Keep g1(0x921F18, 4);
            W32(0x921F18, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0060DDA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep s3(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            Keep g1(0x922EAC, 4);
            W32(0x922EAC, soup());
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00627B70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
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
            Keep g0(0x922EAC, 4);
            W32(0x922EAC, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00645689);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922530, 4);
            W32(0x922530, kStand);
            Keep s4(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s5(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s6(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006669A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922324, 4);
            W32(0x922324, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0068EB30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222AC, 4);
            W32(0x9222AC, kStand);
            Keep s1(0x9222B4, 4);
            W32(0x9222B4, kStand);
            Keep s2(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s3(0x9222D0, 4);
            W32(0x9222D0, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006A9AE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922558, 4);
            W32(0x922558, kStand);
            Keep s2(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006AAAA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922494, 4);
            W32(0x922494, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006D72A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006E8AA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            Keep s1(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s2(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s3(0x922CA4, 4);
            W32(0x922CA4, kStand);
            Keep s4(0x922CAC, 4);
            W32(0x922CAC, kStand);
            Keep s5(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s6(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s7(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s8(0x922D54, 4);
            W32(0x922D54, kStand);
            Keep s9(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006EC8C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922220, 4);
            W32(0x922220, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006F7BB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s2(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s3(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s4(0x922620, 4);
            W32(0x922620, kStand);
            Keep s5(0x922674, 4);
            W32(0x922674, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922A40, 4);
            W32(0x922A40, kStand);
            Keep s8(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s9(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s10(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep s11(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006FE9D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s2(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s3(0x922674, 4);
            W32(0x922674, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s7(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep s8(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006FEFD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00700420);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep g0(0x8CD23C, 4);
            W32(0x8CD23C, soup());
            Keep g1(0x8CD254, 4);
            W32(0x8CD254, soup());
            Keep g2(0x8CD290, 4);
            W32(0x8CD290, soup());
            Keep g3(0x8CD2F0, 4);
            W32(0x8CD2F0, soup());
            Keep g4(0x8CD308, 4);
            W32(0x8CD308, soup());
            Keep g5(0x8CD344, 4);
            W32(0x8CD344, soup());
            Keep g6(0x8CD350, 4);
            W32(0x8CD350, soup());
            Keep g7(0x8CD35C, 4);
            W32(0x8CD35C, soup());
            Keep g8(0x8CD380, 4);
            W32(0x8CD380, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00702B30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CBA14, 4);
            W32(0x8CBA14, soup());
            Keep g1(0x8CBA20, 4);
            W32(0x8CBA20, soup());
            Keep g2(0x8CBD5C, 4);
            W32(0x8CBD5C, soup());
            Keep g3(0x8CBD68, 4);
            W32(0x8CBD68, soup());
            Keep g4(0x8CBD74, 4);
            W32(0x8CBD74, soup());
            Keep g5(0x8CBD80, 4);
            W32(0x8CBD80, soup());
            Keep g6(0x8CBDD4, 4);
            W32(0x8CBDD4, soup());
            Keep g7(0x8CBDEC, 4);
            W32(0x8CBDEC, soup());
            Keep g8(0x8CBDF8, 4);
            W32(0x8CBDF8, soup());
            Keep g9(0x8CBE04, 4);
            W32(0x8CBE04, soup());
            Keep g10(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00708F00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922170, 4);
            W32(0x922170, kStand);
            Keep s2(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s3(0x922494, 4);
            W32(0x922494, kStand);
            Keep s4(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s5(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s6(0x922564, 4);
            W32(0x922564, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s9(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x8CC8A8, 4);
            W32(0x8CC8A8, soup());
            Keep g1(0x8CC8B4, 4);
            W32(0x8CC8B4, soup());
            Keep g2(0x8CC8C0, 4);
            W32(0x8CC8C0, soup());
            Keep g3(0x8CC8CC, 4);
            W32(0x8CC8CC, soup());
            Keep g4(0x922078, 4);
            W32(0x922078, soup());
            Keep g5(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00773860);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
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
            Keep g0(0x922EAC, 4);
            W32(0x922EAC, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007A2179);
        }
    }
}
