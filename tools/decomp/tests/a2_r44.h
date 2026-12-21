// made-up cases for the functions of agent 2, round 44 (src/decomp/script/*_a2_r44.cpp): soup frames (ecx a pointer
// into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function (+4)
// pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes kept and set to soup blocks. The stand-ins answer 0 or a soup block (dt::g_seq).

DT_FN(00427D50) DT_FN(0042AF40) DT_FN(00434FB0) DT_FN(0043C390) DT_FN(00449F80) DT_FN(0044E120) DT_FN(00454E4F)
DT_FN(004566A0) DT_FN(00457720) DT_FN(00472D90) DT_FN(0048ED30) DT_FN(0048F680) DT_FN(004A50B0) DT_FN(004A7180)
DT_FN(004A9E20) DT_FN(004CEFF0) DT_FN(004D1330) DT_FN(004D8460) DT_FN(00514FB0) DT_FN(00517060) DT_FN(00522D50)
DT_FN(0053F700) DT_FN(00543EA0) DT_FN(00545720) DT_FN(005478F8) DT_FN(0054ACB0) DT_FN(00555EA0) DT_FN(00575AE0)
DT_FN(0057B1B0) DT_FN(005A99D0) DT_FN(005B2CD0) DT_FN(005C9EB0) DT_FN(005CDC90) DT_FN(005CDD19) DT_FN(005EABE0)
DT_FN(005F1020) DT_FN(005FE110) DT_FN(00604870) DT_FN(00605D20) DT_FN(00617200) DT_FN(0061A7F0) DT_FN(0061D170)
DT_FN(0061DB20) DT_FN(0061ED10) DT_FN(006289B0) DT_FN(0062B210) DT_FN(0062E140) DT_FN(006370E0) DT_FN(00641AF0)
DT_FN(00646350) DT_FN(00648F50) DT_FN(0064A9A0) DT_FN(0064FAE0) DT_FN(006506F0) DT_FN(00653D50) DT_FN(0065A9E0)
DT_FN(0066B870) DT_FN(006728B0) DT_FN(0067B870) DT_FN(0067F560) DT_FN(00680370) DT_FN(00680C10) DT_FN(00686230)
DT_FN(006A1A50) DT_FN(006A2F90) DT_FN(006A5BB0) DT_FN(006A7C40) DT_FN(006BB120) DT_FN(006C27C0) DT_FN(006CC9E0)
DT_FN(006E7AE0) DT_FN(006E98D0) DT_FN(006EB96D) DT_FN(006F6500) DT_FN(006FC100) DT_FN(00718D50) DT_FN(0071C830)
DT_FN(0071F120) DT_FN(007213A0) DT_FN(0072C290) DT_FN(00730456) DT_FN(00730BD0) DT_FN(00752130) DT_FN(007531D0)
DT_FN(00754B70) DT_FN(0075789D) DT_FN(007597F0) DT_FN(0076FFE0) DT_FN(00770900) DT_FN(007727CD) DT_FN(00781C60)

DT_SUITE(a2_r44) {
    using namespace dt;
    g_rng = 0xA2440044ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    const uint32_t fs0 = R32(live.fs_base);  // the live SEH chain head
    (void)fs0, (void)kStand;
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s4(0x9221E0, 4);
            W32(0x9221E0, kStand);
            Keep s5(0x922230, 4);
            W32(0x922230, kStand);
            Keep s6(0x922268, 4);
            W32(0x922268, kStand);
            Keep s7(0x922290, 4);
            W32(0x922290, kStand);
            Keep s8(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s9(0x922428, 4);
            W32(0x922428, kStand);
            Keep s10(0x922620, 4);
            W32(0x922620, kStand);
            Keep s11(0x922898, 4);
            W32(0x922898, kStand);
            Keep s12(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s13(0x9228D0, 4);
            W32(0x9228D0, kStand);
            Keep s14(0x9228D4, 4);
            W32(0x9228D4, kStand);
            Keep s15(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            Keep g2(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g3(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00427D50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x92221C, 4);
            W32(0x92221C, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s5(0x922B4C, 4);
            W32(0x922B4C, kStand);
            Keep s6(0x922C2C, 4);
            W32(0x922C2C, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0042AF40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s5(0x922520, 4);
            W32(0x922520, kStand);
            Keep s6(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s7(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s8(0x922620, 4);
            W32(0x922620, kStand);
            Keep s9(0x922688, 4);
            W32(0x922688, kStand);
            Keep s10(0x922B38, 4);
            W32(0x922B38, kStand);
            Keep s11(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s12(0x922B8C, 4);
            W32(0x922B8C, kStand);
            Keep s13(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s14(0x922D1C, 4);
            W32(0x922D1C, kStand);
            Keep s15(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s16(0x922D54, 4);
            W32(0x922D54, kStand);
            Keep s17(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep s18(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x8C5A1C, 4);
            W32(0x8C5A1C, Pick({0u, soup()}));
            Keep g1(0x8C5A34, 4);
            W32(0x8C5A34, Pick({0u, soup()}));
            Keep g2(0x8C5A40, 4);
            W32(0x8C5A40, Pick({0u, soup()}));
            Keep g3(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g4(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00434FB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0043C390);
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
            Keep s4(0x922618, 4);
            W32(0x922618, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00449F80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s5(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s6(0x922548, 4);
            W32(0x922548, kStand);
            Keep s7(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s8(0x922880, 4);
            W32(0x922880, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            Keep g1(0x922EB4, 4);
            W32(0x922EB4, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0044E120);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00454E4F);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922170, 4);
            W32(0x922170, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922558, 4);
            W32(0x922558, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004566A0);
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
            Keep s4(0x922494, 4);
            W32(0x922494, kStand);
            Keep s5(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep s6(0x9224AC, 4);
            W32(0x9224AC, kStand);
            Keep s7(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s8(0x9227D0, 4);
            W32(0x9227D0, kStand);
            Keep s9(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s13(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            Keep g2(0x922EB4, 4);
            W32(0x922EB4, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00457720);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922210, 4);
            W32(0x922210, kStand);
            Keep s4(0x922214, 4);
            W32(0x922214, kStand);
            Keep s5(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s7(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00472D90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s4(0x922494, 4);
            W32(0x922494, kStand);
            Keep s5(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s6(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep s7(0x922540, 4);
            W32(0x922540, kStand);
            Keep s8(0x922548, 4);
            W32(0x922548, kStand);
            Keep s9(0x922688, 4);
            W32(0x922688, kStand);
            Keep s10(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0048ED30);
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
            Keep s4(0x922888, 4);
            W32(0x922888, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g1(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0048F680);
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
            Keep s5(0x922688, 4);
            W32(0x922688, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s8(0x922CFC, 4);
            W32(0x922CFC, kStand);
            Keep s9(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004A50B0);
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
            Keep s4(0x922494, 4);
            W32(0x922494, kStand);
            Keep s5(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x9227B0, 4);
            W32(0x9227B0, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s10(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004A7180);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s3(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s4(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s5(0x922320, 4);
            W32(0x922320, kStand);
            Keep s6(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s7(0x922688, 4);
            W32(0x922688, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004A9E20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s4(0x922268, 4);
            W32(0x922268, kStand);
            Keep s5(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s6(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s7(0x9228D0, 4);
            W32(0x9228D0, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g2(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            Keep g3(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g4(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004CEFF0);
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
            Keep s6(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s7(0x922210, 4);
            W32(0x922210, kStand);
            Keep s8(0x922214, 4);
            W32(0x922214, kStand);
            Keep s9(0x922540, 4);
            W32(0x922540, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s12(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x921D88, 4);
            W32(0x921D88, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004D1330);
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
            Keep s4(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s5(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s6(0x922494, 4);
            W32(0x922494, kStand);
            Keep s7(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s8(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s9(0x922540, 4);
            W32(0x922540, kStand);
            Keep s10(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s11(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s12(0x922880, 4);
            W32(0x922880, kStand);
            Keep s13(0x922928, 4);
            W32(0x922928, kStand);
            Keep s14(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x921D88, 4);
            W32(0x921D88, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 004D8460);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s4(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s5(0x922880, 4);
            W32(0x922880, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s8(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep s9(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s10(0x922C2C, 4);
            W32(0x922C2C, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            Keep g2(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00514FB0);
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
            Keep s6(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s7(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s8(0x922520, 4);
            W32(0x922520, kStand);
            Keep s9(0x922540, 4);
            W32(0x922540, kStand);
            Keep s10(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s11(0x922574, 4);
            W32(0x922574, kStand);
            Keep s12(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s13(0x922620, 4);
            W32(0x922620, kStand);
            Keep s14(0x922688, 4);
            W32(0x922688, kStand);
            Keep s15(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s16(0x922928, 4);
            W32(0x922928, kStand);
            Keep s17(0x922A30, 4);
            W32(0x922A30, kStand);
            Keep s18(0x922A34, 4);
            W32(0x922A34, kStand);
            Keep s19(0x922A40, 4);
            W32(0x922A40, kStand);
            Keep s20(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s21(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s22(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s23(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep s24(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x8CF420, 4);
            W32(0x8CF420, Pick({0u, soup()}));
            Keep g1(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g2(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            Keep g3(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00517060);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s4(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s5(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s6(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s7(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s8(0x922428, 4);
            W32(0x922428, kStand);
            Keep s9(0x922444, 4);
            W32(0x922444, kStand);
            Keep s10(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s11(0x922540, 4);
            W32(0x922540, kStand);
            Keep s12(0x922548, 4);
            W32(0x922548, kStand);
            Keep s13(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s14(0x922880, 4);
            W32(0x922880, kStand);
            Keep s15(0x922928, 4);
            W32(0x922928, kStand);
            Keep s16(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s17(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep s18(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s19(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep s20(0x922C2C, 4);
            W32(0x922C2C, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g1(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00522D50);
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
            Keep s6(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s7(0x922688, 4);
            W32(0x922688, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s10(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s11(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0053F700);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x9221E0, 4);
            W32(0x9221E0, kStand);
            Keep s4(0x922290, 4);
            W32(0x922290, kStand);
            Keep s5(0x922444, 4);
            W32(0x922444, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g2(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00543EA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922268, 4);
            W32(0x922268, kStand);
            Keep s3(0x922284, 4);
            W32(0x922284, kStand);
            Keep s4(0x922290, 4);
            W32(0x922290, kStand);
            Keep s5(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s6(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s7(0x922500, 4);
            W32(0x922500, kStand);
            Keep s8(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s9(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s10(0x922620, 4);
            W32(0x922620, kStand);
            Keep s11(0x922794, 4);
            W32(0x922794, kStand);
            Keep s12(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s13(0x922844, 4);
            W32(0x922844, kStand);
            Keep s14(0x922928, 4);
            W32(0x922928, kStand);
            Keep s15(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s16(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            Keep g1(0x921E18, 4);
            W32(0x921E18, Pick({0u, soup()}));
            Keep g2(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00545720);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x922238, 4);
            W32(0x922238, kStand);
            Keep s4(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s5(0x922290, 4);
            W32(0x922290, kStand);
            Keep s6(0x922414, 4);
            W32(0x922414, kStand);
            Keep s7(0x922438, 4);
            W32(0x922438, kStand);
            Keep s8(0x922444, 4);
            W32(0x922444, kStand);
            Keep s9(0x922558, 4);
            W32(0x922558, kStand);
            Keep s10(0x922890, 4);
            W32(0x922890, kStand);
            Keep s11(0x9228A4, 4);
            W32(0x9228A4, kStand);
            Keep s12(0x9228C8, 4);
            W32(0x9228C8, kStand);
            Keep s13(0x9228D4, 4);
            W32(0x9228D4, kStand);
            Keep s14(0x922928, 4);
            W32(0x922928, kStand);
            Keep s15(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s16(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s17(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s18(0x922C30, 4);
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
            DT_CASE(c, base, 005478F8);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s4(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s5(0x922710, 4);
            W32(0x922710, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922A30, 4);
            W32(0x922A30, kStand);
            Keep s8(0x922A34, 4);
            W32(0x922A34, kStand);
            Keep s9(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s10(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            Keep g1(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0054ACB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922570, 4);
            W32(0x922570, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00555EA0);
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
            Keep s6(0x9223C8, 4);
            W32(0x9223C8, kStand);
            Keep s7(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s8(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s9(0x922568, 4);
            W32(0x922568, kStand);
            Keep s10(0x9225B4, 4);
            W32(0x9225B4, kStand);
            Keep s11(0x9225C0, 4);
            W32(0x9225C0, kStand);
            Keep s12(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s13(0x922794, 4);
            W32(0x922794, kStand);
            Keep s14(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s15(0x922820, 4);
            W32(0x922820, kStand);
            Keep s16(0x922824, 4);
            W32(0x922824, kStand);
            Keep s17(0x922844, 4);
            W32(0x922844, kStand);
            Keep s18(0x922928, 4);
            W32(0x922928, kStand);
            Keep s19(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s20(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s21(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s22(0x922BA4, 4);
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
            DT_CASE(c, base, 00575AE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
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
            Keep s8(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s9(0x9228DC, 4);
            W32(0x9228DC, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s12(0x922BA4, 4);
            W32(0x922BA4, kStand);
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
            DT_CASE(c, base, 0057B1B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep s4(0x922364, 4);
            W32(0x922364, kStand);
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
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005A99D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922560, 4);
            W32(0x922560, kStand);
            Keep s2(0x922568, 4);
            W32(0x922568, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005B2CD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x9222AC, 4);
            W32(0x9222AC, kStand);
            Keep s5(0x9222B4, 4);
            W32(0x9222B4, kStand);
            Keep s6(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s7(0x9222D4, 4);
            W32(0x9222D4, kStand);
            Keep s8(0x922308, 4);
            W32(0x922308, kStand);
            Keep s9(0x922520, 4);
            W32(0x922520, kStand);
            Keep s10(0x922540, 4);
            W32(0x922540, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep s12(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s13(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005C9EB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s5(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s6(0x92242C, 4);
            W32(0x92242C, kStand);
            Keep s7(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s8(0x922540, 4);
            W32(0x922540, kStand);
            Keep s9(0x922544, 4);
            W32(0x922544, kStand);
            Keep s10(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s11(0x922564, 4);
            W32(0x922564, kStand);
            Keep s12(0x922568, 4);
            W32(0x922568, kStand);
            Keep s13(0x922574, 4);
            W32(0x922574, kStand);
            Keep s14(0x922794, 4);
            W32(0x922794, kStand);
            Keep s15(0x922928, 4);
            W32(0x922928, kStand);
            Keep s16(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x8C98B4, 4);
            W32(0x8C98B4, Pick({0u, soup()}));
            Keep g1(0x8C98C0, 4);
            W32(0x8C98C0, Pick({0u, soup()}));
            Keep g2(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005CDC90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s5(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s6(0x92242C, 4);
            W32(0x92242C, kStand);
            Keep s7(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s8(0x922540, 4);
            W32(0x922540, kStand);
            Keep s9(0x922544, 4);
            W32(0x922544, kStand);
            Keep s10(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s11(0x922564, 4);
            W32(0x922564, kStand);
            Keep s12(0x922568, 4);
            W32(0x922568, kStand);
            Keep s13(0x922574, 4);
            W32(0x922574, kStand);
            Keep s14(0x922794, 4);
            W32(0x922794, kStand);
            Keep s15(0x922928, 4);
            W32(0x922928, kStand);
            Keep s16(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x8C98B4, 4);
            W32(0x8C98B4, Pick({0u, soup()}));
            Keep g1(0x8C98C0, 4);
            W32(0x8C98C0, Pick({0u, soup()}));
            Keep g2(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005CDD19);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s3(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep s4(0x922494, 4);
            W32(0x922494, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005EABE0);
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
            Keep s5(0x9221E8, 4);
            W32(0x9221E8, kStand);
            Keep s6(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s7(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep s8(0x922494, 4);
            W32(0x922494, kStand);
            Keep s9(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s10(0x922540, 4);
            W32(0x922540, kStand);
            Keep s11(0x922548, 4);
            W32(0x922548, kStand);
            Keep s12(0x922928, 4);
            W32(0x922928, kStand);
            Keep s13(0x922A30, 4);
            W32(0x922A30, kStand);
            Keep s14(0x922A34, 4);
            W32(0x922A34, kStand);
            Keep s15(0x922A40, 4);
            W32(0x922A40, kStand);
            Keep s16(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005F1020);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9222CC, 4);
            W32(0x9222CC, kStand);
            Keep s3(0x9222D4, 4);
            W32(0x9222D4, kStand);
            Keep s4(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s5(0x922494, 4);
            W32(0x922494, kStand);
            Keep s6(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep s7(0x922540, 4);
            W32(0x922540, kStand);
            Keep s8(0x922564, 4);
            W32(0x922564, kStand);
            Keep s9(0x922574, 4);
            W32(0x922574, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 005FE110);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s3(0x922568, 4);
            W32(0x922568, kStand);
            Keep s4(0x922588, 4);
            W32(0x922588, kStand);
            Keep s5(0x9225A0, 4);
            W32(0x9225A0, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x92272C, 4);
            W32(0x92272C, kStand);
            Keep s8(0x922730, 4);
            W32(0x922730, kStand);
            Keep s9(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x921F18, 4);
            W32(0x921F18, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00604870);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x922688, 4);
            W32(0x922688, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00605D20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222AC, 4);
            W32(0x9222AC, kStand);
            Keep s2(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00617200);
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
            Keep s4(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s5(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s6(0x922618, 4);
            W32(0x922618, kStand);
            Keep s7(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s8(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0061A7F0);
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
            Keep s4(0x922268, 4);
            W32(0x922268, kStand);
            Keep s5(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s8(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s11(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep s12(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s13(0x922DF0, 4);
            W32(0x922DF0, kStand);
            Keep s14(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x8C9F44, 4);
            W32(0x8C9F44, Pick({0u, soup()}));
            Keep g1(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0061D170);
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
            Keep s4(0x922268, 4);
            W32(0x922268, kStand);
            Keep s5(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s8(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s11(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep s12(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s13(0x922DF0, 4);
            W32(0x922DF0, kStand);
            Keep s14(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x8C9F44, 4);
            W32(0x8C9F44, Pick({0u, soup()}));
            Keep g1(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0061DB20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s4(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s5(0x922688, 4);
            W32(0x922688, kStand);
            Keep s6(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep g0(0x8CA064, 4);
            W32(0x8CA064, Pick({0u, soup()}));
            Keep g1(0x8CA070, 4);
            W32(0x8CA070, Pick({0u, soup()}));
            Keep g2(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0061ED10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x9221E0, 4);
            W32(0x9221E0, kStand);
            Keep s4(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s5(0x9221EC, 4);
            W32(0x9221EC, kStand);
            Keep s6(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s7(0x922284, 4);
            W32(0x922284, kStand);
            Keep s8(0x922290, 4);
            W32(0x922290, kStand);
            Keep s9(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s10(0x922428, 4);
            W32(0x922428, kStand);
            Keep s11(0x922444, 4);
            W32(0x922444, kStand);
            Keep s12(0x922540, 4);
            W32(0x922540, kStand);
            Keep s13(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s14(0x922880, 4);
            W32(0x922880, kStand);
            Keep s15(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006289B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922710, 4);
            W32(0x922710, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep s8(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s9(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s10(0x922DF4, 4);
            W32(0x922DF4, kStand);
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
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0062B210);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922238, 4);
            W32(0x922238, kStand);
            Keep s2(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s3(0x922558, 4);
            W32(0x922558, kStand);
            Keep s4(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0062E140);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s4(0x922230, 4);
            W32(0x922230, kStand);
            Keep s5(0x9222C4, 4);
            W32(0x9222C4, kStand);
            Keep s6(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s7(0x922364, 4);
            W32(0x922364, kStand);
            Keep s8(0x922438, 4);
            W32(0x922438, kStand);
            Keep s9(0x9228C8, 4);
            W32(0x9228C8, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s12(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006370E0);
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
            Keep s4(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s5(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s6(0x922618, 4);
            W32(0x922618, kStand);
            Keep s7(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s8(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00641AF0);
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
            Keep s4(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s5(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s6(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s7(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s10(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x921F18, 4);
            W32(0x921F18, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00646350);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00648F50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s5(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s6(0x922434, 4);
            W32(0x922434, kStand);
            Keep s7(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s8(0x922570, 4);
            W32(0x922570, kStand);
            Keep s9(0x922794, 4);
            W32(0x922794, kStand);
            Keep s10(0x9227B0, 4);
            W32(0x9227B0, kStand);
            Keep s11(0x9227D0, 4);
            W32(0x9227D0, kStand);
            Keep s12(0x922928, 4);
            W32(0x922928, kStand);
            Keep s13(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s14(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x921F18, 4);
            W32(0x921F18, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0064A9A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x92219C, 4);
            W32(0x92219C, kStand);
            Keep s2(0x9221A0, 4);
            W32(0x9221A0, kStand);
            Keep s3(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s4(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s5(0x922620, 4);
            W32(0x922620, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0064FAE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x92219C, 4);
            W32(0x92219C, kStand);
            Keep s2(0x9221A0, 4);
            W32(0x9221A0, kStand);
            Keep s3(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s4(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s5(0x922620, 4);
            W32(0x922620, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006506F0);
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
            Keep s4(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s5(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s6(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s7(0x922618, 4);
            W32(0x922618, kStand);
            Keep s8(0x922688, 4);
            W32(0x922688, kStand);
            Keep s9(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s10(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep s12(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s13(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00653D50);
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
            Keep s5(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s6(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s7(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s8(0x922574, 4);
            W32(0x922574, kStand);
            Keep s9(0x922688, 4);
            W32(0x922688, kStand);
            Keep s10(0x9227B0, 4);
            W32(0x9227B0, kStand);
            Keep s11(0x922928, 4);
            W32(0x922928, kStand);
            Keep s12(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s13(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0065A9E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922688, 4);
            W32(0x922688, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922C8C, 4);
            W32(0x922C8C, kStand);
            Keep s6(0x922CA4, 4);
            W32(0x922CA4, kStand);
            Keep s7(0x922CAC, 4);
            W32(0x922CAC, kStand);
            Keep s8(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s9(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x8CA618, 4);
            W32(0x8CA618, Pick({0u, soup()}));
            Keep g1(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0066B870);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s4(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s5(0x922520, 4);
            W32(0x922520, kStand);
            Keep s6(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s7(0x922880, 4);
            W32(0x922880, kStand);
            Keep s8(0x922888, 4);
            W32(0x922888, kStand);
            Keep s9(0x922890, 4);
            W32(0x922890, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s12(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s13(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s14(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s15(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s16(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x8CA504, 4);
            W32(0x8CA504, Pick({0u, soup()}));
            Keep g1(0x8CA510, 4);
            W32(0x8CA510, Pick({0u, soup()}));
            Keep g2(0x8CA51C, 4);
            W32(0x8CA51C, Pick({0u, soup()}));
            Keep g3(0x8CA528, 4);
            W32(0x8CA528, Pick({0u, soup()}));
            Keep g4(0x8CA534, 4);
            W32(0x8CA534, Pick({0u, soup()}));
            Keep g5(0x8CA540, 4);
            W32(0x8CA540, Pick({0u, soup()}));
            Keep g6(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            Keep g7(0x922EA4, 4);
            W32(0x922EA4, Pick({0u, soup()}));
            Keep g8(0x922EBC, 4);
            W32(0x922EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006728B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s7(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0067B870);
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
            Keep s5(0x922520, 4);
            W32(0x922520, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s10(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s11(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s12(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0067F560);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s6(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s7(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s8(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00680370);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x922820, 4);
            W32(0x922820, kStand);
            Keep s3(0x922824, 4);
            W32(0x922824, kStand);
            Keep s4(0x922828, 4);
            W32(0x922828, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            Keep g1(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00680C10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922688, 4);
            W32(0x922688, kStand);
            Keep s6(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s7(0x922848, 4);
            W32(0x922848, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s10(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00686230);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9222AC, 4);
            W32(0x9222AC, kStand);
            Keep s2(0x9222B4, 4);
            W32(0x9222B4, kStand);
            Keep s3(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s4(0x9222C4, 4);
            W32(0x9222C4, kStand);
            Keep s5(0x9222CC, 4);
            W32(0x9222CC, kStand);
            Keep s6(0x9222D4, 4);
            W32(0x9222D4, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006A1A50);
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
            Keep s4(0x922210, 4);
            W32(0x922210, kStand);
            Keep s5(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s6(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s7(0x922520, 4);
            W32(0x922520, kStand);
            Keep s8(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s9(0x922620, 4);
            W32(0x922620, kStand);
            Keep s10(0x922688, 4);
            W32(0x922688, kStand);
            Keep s11(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s12(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s13(0x922880, 4);
            W32(0x922880, kStand);
            Keep s14(0x922928, 4);
            W32(0x922928, kStand);
            Keep s15(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s16(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s17(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s18(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s19(0x922DCC, 4);
            W32(0x922DCC, kStand);
            Keep s20(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep s21(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006A2F90);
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
            Keep s4(0x9222C4, 4);
            W32(0x9222C4, kStand);
            Keep s5(0x9222CC, 4);
            W32(0x9222CC, kStand);
            Keep s6(0x9222D4, 4);
            W32(0x9222D4, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006A5BB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x922210, 4);
            W32(0x922210, kStand);
            Keep s4(0x922268, 4);
            W32(0x922268, kStand);
            Keep s5(0x922884, 4);
            W32(0x922884, kStand);
            Keep s6(0x922888, 4);
            W32(0x922888, kStand);
            Keep s7(0x922890, 4);
            W32(0x922890, kStand);
            Keep s8(0x922894, 4);
            W32(0x922894, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x92297C, 4);
            W32(0x92297C, kStand);
            Keep s11(0x922990, 4);
            W32(0x922990, kStand);
            Keep s12(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            Keep g2(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006A7C40);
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
            Keep s5(0x922660, 4);
            W32(0x922660, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x9228B4, 4);
            W32(0x9228B4, kStand);
            Keep s8(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s11(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s12(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006BB120);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922188, 4);
            W32(0x922188, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s4(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s5(0x922210, 4);
            W32(0x922210, kStand);
            Keep s6(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s7(0x922238, 4);
            W32(0x922238, kStand);
            Keep s8(0x922444, 4);
            W32(0x922444, kStand);
            Keep s9(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s10(0x922520, 4);
            W32(0x922520, kStand);
            Keep s11(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s12(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s13(0x9228D4, 4);
            W32(0x9228D4, kStand);
            Keep s14(0x922928, 4);
            W32(0x922928, kStand);
            Keep s15(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s16(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s17(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x8CAB44, 4);
            W32(0x8CAB44, Pick({0u, soup()}));
            Keep g1(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006C27C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92214C, 4);
            W32(0x92214C, kStand);
            Keep s1(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s2(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s3(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s4(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s5(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s6(0x922540, 4);
            W32(0x922540, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006CC9E0);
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
            Keep s5(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s6(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s7(0x922548, 4);
            W32(0x922548, kStand);
            Keep s8(0x922564, 4);
            W32(0x922564, kStand);
            Keep s9(0x922568, 4);
            W32(0x922568, kStand);
            Keep s10(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s11(0x922880, 4);
            W32(0x922880, kStand);
            Keep s12(0x922928, 4);
            W32(0x922928, kStand);
            Keep s13(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s14(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep s15(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006E7AE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s4(0x922238, 4);
            W32(0x922238, kStand);
            Keep s5(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s6(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s7(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s8(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            Keep g2(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g3(0x922EB8, 4);
            W32(0x922EB8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006E98D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006EB96D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s2(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s3(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s4(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s5(0x922880, 4);
            W32(0x922880, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006F6500);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 006FC100);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep s2(0x9229E0, 4);
            W32(0x9229E0, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00718D50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x92249C, 4);
            W32(0x92249C, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s6(0x922674, 4);
            W32(0x922674, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s9(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s10(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep s11(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0071C830);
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
            Keep s4(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s5(0x9222FC, 4);
            W32(0x9222FC, kStand);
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
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0071F120);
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
            Keep s4(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s5(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s6(0x922428, 4);
            W32(0x922428, kStand);
            Keep s7(0x922540, 4);
            W32(0x922540, kStand);
            Keep s8(0x922544, 4);
            W32(0x922544, kStand);
            Keep s9(0x922548, 4);
            W32(0x922548, kStand);
            Keep s10(0x9225B4, 4);
            W32(0x9225B4, kStand);
            Keep s11(0x9225C0, 4);
            W32(0x9225C0, kStand);
            Keep s12(0x922928, 4);
            W32(0x922928, kStand);
            Keep s13(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            Keep g2(0x922E88, 4);
            W32(0x922E88, Pick({0u, soup()}));
            Keep g3(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007213A0);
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
            Keep s4(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s5(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s6(0x922570, 4);
            W32(0x922570, kStand);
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
            Keep s12(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s13(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0072C290);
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
            Keep s4(0x9222B4, 4);
            W32(0x9222B4, kStand);
            Keep s5(0x9222B8, 4);
            W32(0x9222B8, kStand);
            Keep s6(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s7(0x9222D0, 4);
            W32(0x9222D0, kStand);
            Keep s8(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s9(0x922320, 4);
            W32(0x922320, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep s11(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x922EBC, 4);
            W32(0x922EBC, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00730456);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s7(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00730BD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922618, 4);
            W32(0x922618, kStand);
            Keep s4(0x922688, 4);
            W32(0x922688, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00752130);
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
            Keep s4(0x922214, 4);
            W32(0x922214, kStand);
            Keep s5(0x922618, 4);
            W32(0x922618, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007531D0);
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
            Keep s5(0x922214, 4);
            W32(0x922214, kStand);
            Keep s6(0x922320, 4);
            W32(0x922320, kStand);
            Keep s7(0x922618, 4);
            W32(0x922618, kStand);
            Keep s8(0x922688, 4);
            W32(0x922688, kStand);
            Keep s9(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s10(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00754B70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922618, 4);
            W32(0x922618, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x922730, 4);
            W32(0x922730, kStand);
            Keep s8(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s9(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0075789D);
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
            Keep s5(0x922214, 4);
            W32(0x922214, kStand);
            Keep s6(0x922520, 4);
            W32(0x922520, kStand);
            Keep s7(0x922688, 4);
            W32(0x922688, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007597F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922170, 4);
            W32(0x922170, kStand);
            Keep s2(0x922188, 4);
            W32(0x922188, kStand);
            Keep s3(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s4(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s5(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep s8(0x922CFC, 4);
            W32(0x922CFC, kStand);
            Keep s9(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x922EA0, 4);
            W32(0x922EA0, Pick({0u, soup()}));
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            Keep g3(0x922ED0, 4);
            W32(0x922ED0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 0076FFE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922170, 4);
            W32(0x922170, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922328, 4);
            W32(0x922328, kStand);
            Keep s4(0x922494, 4);
            W32(0x922494, kStand);
            Keep s5(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s6(0x922548, 4);
            W32(0x922548, kStand);
            Keep s7(0x922794, 4);
            W32(0x922794, kStand);
            Keep s8(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00770900);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s4(0x922268, 4);
            W32(0x922268, kStand);
            Keep s5(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s6(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s7(0x9228D0, 4);
            W32(0x9228D0, kStand);
            Keep s8(0x922928, 4);
            W32(0x922928, kStand);
            Keep s9(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g2(0x922EAC, 4);
            W32(0x922EAC, Pick({0u, soup()}));
            Keep g3(0x922EC0, 4);
            W32(0x922EC0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 007727CD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922170, 4);
            W32(0x922170, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x9222B4, 4);
            W32(0x9222B4, kStand);
            Keep s5(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s6(0x922574, 4);
            W32(0x922574, kStand);
            Keep s7(0x922710, 4);
            W32(0x922710, kStand);
            Keep s8(0x9227B0, 4);
            W32(0x9227B0, kStand);
            Keep s9(0x922928, 4);
            W32(0x922928, kStand);
            Keep s10(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s11(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            Keep g2(0x922E84, 4);
            W32(0x922E84, Pick({0u, soup()}));
            Keep g3(0x922EB4, 4);
            W32(0x922EB4, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00781C60);
        }
    }
}
