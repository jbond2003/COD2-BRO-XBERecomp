// made-up cases for the functions of agent 1, round 78 (src/decomp/script/*_a1_r78.cpp): soup frames (ecx a
// pointer into the soup), with every script interface slot the function calls (0x922xxx) kept and pointed at a
// stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it reads or writes
// kept and set to 0 or a soup block. The stand-ins answer 0, 1 or a soup block (dt::g_seq); every run ends at the
// 36th stand-in call at the latest (dt::g_end_after), so a loop that calls out ends.

DT_FN(0041A800) DT_FN(0041D950) DT_FN(0041E8B0) DT_FN(0041EF60) DT_FN(004219E0) DT_FN(004244E0) DT_FN(00425170)
DT_FN(00427840) DT_FN(00427BD0) DT_FN(004297B0) DT_FN(0042E300) DT_FN(0042E820) DT_FN(0042EA9D) DT_FN(00434380)
DT_FN(00434CB0) DT_FN(0043D148) DT_FN(00454854) DT_FN(004B659A) DT_FN(004BC470) DT_FN(004BCD40) DT_FN(004BE880)
DT_FN(004BEA00) DT_FN(004C0190) DT_FN(004CB7C0) DT_FN(004CDCF0) DT_FN(004DCD10) DT_FN(005B8870) DT_FN(005BDFA0)
DT_FN(005BF3E0) DT_FN(005C0560) DT_FN(005C1CF0) DT_FN(005C3CB0) DT_FN(005C69F0) DT_FN(005CC190) DT_FN(005CCFA0)
DT_FN(005CEE90) DT_FN(005D0C80) DT_FN(005D17E0) DT_FN(005D3F70) DT_FN(005D9FA0) DT_FN(005DC640) DT_FN(005E0420)
DT_FN(005ED140) DT_FN(005ED700) DT_FN(005EDAC0) DT_FN(005EE4F0) DT_FN(005F1AC0) DT_FN(006676E0) DT_FN(0066B5D0)
DT_FN(0066E3D0) DT_FN(00685E60) DT_FN(00688A90) DT_FN(0068F7E0) DT_FN(0073DF70) DT_FN(007411D0) DT_FN(00742610)
DT_FN(007457B0) DT_FN(00746460) DT_FN(007473F0) DT_FN(00749D8D) DT_FN(004EB3C0) DT_FN(004EEB40) DT_FN(004FF970)
DT_FN(00500042) DT_FN(005061EA) DT_FN(00526090) DT_FN(0052A2D0) DT_FN(0056836A) DT_FN(005685A0) DT_FN(0056E360)
DT_FN(00577120) DT_FN(005773A0) DT_FN(005776D0) DT_FN(00577880) DT_FN(0057AEB0) DT_FN(00588C90) DT_FN(00593690)
DT_FN(00598109) DT_FN(0059A5E0) DT_FN(005ABBE0) DT_FN(005B0000) DT_FN(006D3100) DT_FN(006D63A0) DT_FN(006DC570)
DT_FN(006DDAE0) DT_FN(006E51C0) DT_FN(006E5E40) DT_FN(006ED030) DT_FN(006F0FC0) DT_FN(006F1EE0) DT_FN(006F8C80)
DT_FN(00735750) DT_FN(00535630) DT_FN(005391E0) DT_FN(00541810) DT_FN(005449D0) DT_FN(00548590) DT_FN(00606E10)
DT_FN(006081D0) DT_FN(006086A0) DT_FN(0060B390) DT_FN(0060BBE0) DT_FN(0060D230) DT_FN(0060EE00) DT_FN(006139A0)
DT_FN(0061E6D0) DT_FN(006207F0) DT_FN(00623890) DT_FN(0062BD29) DT_FN(006580B0) DT_FN(0065A110) DT_FN(00695EE0)
DT_FN(0069A8E0) DT_FN(0069BDF0) DT_FN(0069C409) DT_FN(0069C8D0) DT_FN(0069E0C0) DT_FN(0069FFB0) DT_FN(006A11A9)
DT_FN(006A40ED) DT_FN(006A5A10) DT_FN(006AE720) DT_FN(006C2610) DT_FN(006CDFF0) DT_FN(006CFC50) DT_FN(0046C900)
DT_FN(00473D00) DT_FN(00475BD0) DT_FN(00478130) DT_FN(00478CC0) DT_FN(00479520) DT_FN(004915B0) DT_FN(004929C0)
DT_FN(0049D0F0) DT_FN(0049D290) DT_FN(004AAB60) DT_FN(00764C30) DT_FN(007685C0) DT_FN(0076A450) DT_FN(0076BB40)
DT_FN(0077A16A) DT_FN(0077B060) DT_FN(0077FF50) DT_FN(00780B90) DT_FN(007814C0) DT_FN(007819C0) DT_FN(0078FC50)
DT_FN(00798DB0) DT_FN(007A6C00)

DT_FN(005D4F70) DT_FN(005F1CA0) DT_FN(005C10C0) DT_FN(0066DAC0) DT_FN(006E2EB0) DT_FN(00764AB0) DT_FN(00797A90)
DT_FN(00794140) DT_FN(00620B90)
DT_SUITE(a1_r78) {
    using namespace dt;
    g_rng = 0xA1780078ull;  // the same cases whatever suites ran before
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
            Keep s0(0x922230, 4);
            W32(0x922230, kStand);
            Keep s1(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s2(0x922558, 4);
            W32(0x922558, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0041A800\n", k);
            DT_CASE(c, base, 0041A800);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x922238, 4);
            W32(0x922238, kStand);
            Keep s2(0x922268, 4);
            W32(0x922268, kStand);
            Keep s3(0x922794, 4);
            W32(0x922794, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0041D950\n", k);
            DT_CASE(c, base, 0041D950);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0041E8B0\n", k);
            DT_CASE(c, base, 0041E8B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x922444, 4);
            W32(0x922444, kStand);
            Keep s2(0x922844, 4);
            W32(0x922844, kStand);
            Keep s3(0x922A14, 4);
            W32(0x922A14, kStand);
            Keep s4(0x922A18, 4);
            W32(0x922A18, kStand);
            Keep s5(0x922A1C, 4);
            W32(0x922A1C, kStand);
            Keep s6(0x922A20, 4);
            W32(0x922A20, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0041EF60\n", k);
            DT_CASE(c, base, 0041EF60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x922428, 4);
            W32(0x922428, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004219E0\n", k);
            DT_CASE(c, base, 004219E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x922530, 4);
            W32(0x922530, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004244E0\n", k);
            DT_CASE(c, base, 004244E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x922230, 4);
            W32(0x922230, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x922794, 4);
            W32(0x922794, kStand);
            Keep s4(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00425170\n", k);
            DT_CASE(c, base, 00425170);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x922284, 4);
            W32(0x922284, kStand);
            Keep s3(0x922794, 4);
            W32(0x922794, kStand);
            Keep s4(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00427840\n", k);
            DT_CASE(c, base, 00427840);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00427BD0\n", k);
            DT_CASE(c, base, 00427BD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004297B0\n", k);
            DT_CASE(c, base, 004297B0);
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
            Keep s3(0x922428, 4);
            W32(0x922428, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0042E300\n", k);
            DT_CASE(c, base, 0042E300);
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
            Keep s2(0x922688, 4);
            W32(0x922688, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0042E820\n", k);
            DT_CASE(c, base, 0042E820);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x922230, 4);
            W32(0x922230, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0042EA9D\n", k);
            DT_CASE(c, base, 0042EA9D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00434380\n", k);
            DT_CASE(c, base, 00434380);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00434CB0\n", k);
            DT_CASE(c, base, 00434CB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922230, 4);
            W32(0x922230, kStand);
            Keep s1(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0043D148\n", k);
            DT_CASE(c, base, 0043D148);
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
            Keep s3(0x922618, 4);
            W32(0x922618, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00454854\n", k);
            DT_CASE(c, base, 00454854);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x921D88, 4);
            W32(0x921D88, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B659A\n", k);
            DT_CASE(c, base, 004B659A);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BC470\n", k);
            DT_CASE(c, base, 004BC470);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s4(0x922880, 4);
            W32(0x922880, kStand);
            Keep s5(0x922888, 4);
            W32(0x922888, kStand);
            Keep s6(0x922AF0, 4);
            W32(0x922AF0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BCD40\n", k);
            DT_CASE(c, base, 004BCD40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BE880\n", k);
            DT_CASE(c, base, 004BE880);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s2(0x922558, 4);
            W32(0x922558, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s5(0x922B94, 4);
            W32(0x922B94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BEA00\n", k);
            DT_CASE(c, base, 004BEA00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922520, 4);
            W32(0x922520, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep s3(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s4(0x922D6C, 4);
            W32(0x922D6C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C0190\n", k);
            DT_CASE(c, base, 004C0190);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922890, 4);
            W32(0x922890, kStand);
            Keep s1(0x922894, 4);
            W32(0x922894, kStand);
            Keep s2(0x922B38, 4);
            W32(0x922B38, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004CB7C0\n", k);
            DT_CASE(c, base, 004CB7C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x92297C, 4);
            W32(0x92297C, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004CDCF0\n", k);
            DT_CASE(c, base, 004CDCF0);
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
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s4(0x922B94, 4);
            W32(0x922B94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004DCD10\n", k);
            DT_CASE(c, base, 004DCD10);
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
            Keep s2(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005B8870\n", k);
            DT_CASE(c, base, 005B8870);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s3(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s4(0x92261C, 4);
            W32(0x92261C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005BDFA0\n", k);
            DT_CASE(c, base, 005BDFA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s1(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x922548, 4);
            W32(0x922548, kStand);
            Keep s4(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005BF3E0\n", k);
            DT_CASE(c, base, 005BF3E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922268, 4);
            W32(0x922268, kStand);
            Keep s2(0x922524, 4);
            W32(0x922524, kStand);
            Keep s3(0x922794, 4);
            W32(0x922794, kStand);
            Keep s4(0x9227AC, 4);
            W32(0x9227AC, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005C0560\n", k);
            DT_CASE(c, base, 005C0560);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922230, 4);
            W32(0x922230, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005C1CF0\n", k);
            DT_CASE(c, base, 005C1CF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005C3CB0\n", k);
            DT_CASE(c, base, 005C3CB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005C69F0\n", k);
            DT_CASE(c, base, 005C69F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s1(0x922230, 4);
            W32(0x922230, kStand);
            Keep s2(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005CC190\n", k);
            DT_CASE(c, base, 005CC190);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005CCFA0\n", k);
            DT_CASE(c, base, 005CCFA0);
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
            Keep s2(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005CEE90\n", k);
            DT_CASE(c, base, 005CEE90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005D0C80\n", k);
            DT_CASE(c, base, 005D0C80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s1(0x922558, 4);
            W32(0x922558, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005D17E0\n", k);
            DT_CASE(c, base, 005D17E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s2(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s3(0x922570, 4);
            W32(0x922570, kStand);
            Keep s4(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s5(0x922620, 4);
            W32(0x922620, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005D3F70\n", k);
            DT_CASE(c, base, 005D3F70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s1(0x922494, 4);
            W32(0x922494, kStand);
            Keep s2(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005D9FA0\n", k);
            DT_CASE(c, base, 005D9FA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005DC640\n", k);
            DT_CASE(c, base, 005DC640);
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
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005E0420\n", k);
            DT_CASE(c, base, 005E0420);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s2(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s3(0x922620, 4);
            W32(0x922620, kStand);
            Keep s4(0x922A44, 4);
            W32(0x922A44, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005ED140\n", k);
            DT_CASE(c, base, 005ED140);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s1(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s2(0x922620, 4);
            W32(0x922620, kStand);
            Keep s3(0x922A44, 4);
            W32(0x922A44, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005ED700\n", k);
            DT_CASE(c, base, 005ED700);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s1(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s2(0x922620, 4);
            W32(0x922620, kStand);
            Keep s3(0x922A44, 4);
            W32(0x922A44, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005EDAC0\n", k);
            DT_CASE(c, base, 005EDAC0);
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
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005EE4F0\n", k);
            DT_CASE(c, base, 005EE4F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005F1AC0\n", k);
            DT_CASE(c, base, 005F1AC0);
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
            Keep s2(0x922618, 4);
            W32(0x922618, kStand);
            Keep s3(0x922688, 4);
            W32(0x922688, kStand);
            Keep s4(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006676E0\n", k);
            DT_CASE(c, base, 006676E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x922238, 4);
            W32(0x922238, kStand);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0066B5D0\n", k);
            DT_CASE(c, base, 0066B5D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s1(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s2(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922794, 4);
            W32(0x922794, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0066E3D0\n", k);
            DT_CASE(c, base, 0066E3D0);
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
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s4(0x922B94, 4);
            W32(0x922B94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00685E60\n", k);
            DT_CASE(c, base, 00685E60);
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
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00688A90\n", k);
            DT_CASE(c, base, 00688A90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x921F4C, 4);
            W32(0x921F4C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0068F7E0\n", k);
            DT_CASE(c, base, 0068F7E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s1(0x9222C4, 4);
            W32(0x9222C4, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0073DF70\n", k);
            DT_CASE(c, base, 0073DF70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007411D0\n", k);
            DT_CASE(c, base, 007411D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s3(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922794, 4);
            W32(0x922794, kStand);
            Keep s6(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            Keep g1(0x922044, 4);
            W32(0x922044, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00742610\n", k);
            DT_CASE(c, base, 00742610);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x922794, 4);
            W32(0x922794, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007457B0\n", k);
            DT_CASE(c, base, 007457B0);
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
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x922238, 4);
            W32(0x922238, kStand);
            Keep s4(0x9228C8, 4);
            W32(0x9228C8, kStand);
            Keep s5(0x9228D4, 4);
            W32(0x9228D4, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00746460\n", k);
            DT_CASE(c, base, 00746460);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007473F0\n", k);
            DT_CASE(c, base, 007473F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x922238, 4);
            W32(0x922238, kStand);
            Keep s4(0x922444, 4);
            W32(0x922444, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00749D8D\n", k);
            DT_CASE(c, base, 00749D8D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EB3C0\n", k);
            DT_CASE(c, base, 004EB3C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EEB40\n", k);
            DT_CASE(c, base, 004EEB40);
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
            Keep s2(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s3(0x922530, 4);
            W32(0x922530, kStand);
            Keep s4(0x922D74, 4);
            W32(0x922D74, kStand);
            Keep g0(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FF970\n", k);
            DT_CASE(c, base, 004FF970);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922290, 4);
            W32(0x922290, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922BA0, 4);
            W32(0x922BA0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00500042\n", k);
            DT_CASE(c, base, 00500042);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922520, 4);
            W32(0x922520, kStand);
            Keep s1(0x922688, 4);
            W32(0x922688, kStand);
            Keep s2(0x922B88, 4);
            W32(0x922B88, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005061EA\n", k);
            DT_CASE(c, base, 005061EA);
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
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00526090\n", k);
            DT_CASE(c, base, 00526090);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922618, 4);
            W32(0x922618, kStand);
            Keep s2(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g1(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052A2D0\n", k);
            DT_CASE(c, base, 0052A2D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep s3(0x922444, 4);
            W32(0x922444, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0056836A\n", k);
            DT_CASE(c, base, 0056836A);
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
            Keep s2(0x922444, 4);
            W32(0x922444, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            if (R32(0x921E54u)) W32(R32(0x921E54u) + 0x9F8u, Rand() % 6);  // the mode it loops on: 0 to 5 (any other mode spins without a call, so a made-up one never ends)
            std::fprintf(stderr, "case %d 005685A0\n", k);
            DT_CASE(c, base, 005685A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0056E360\n", k);
            DT_CASE(c, base, 0056E360);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep s2(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s3(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s4(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00577120\n", k);
            DT_CASE(c, base, 00577120);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x922230, 4);
            W32(0x922230, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005773A0\n", k);
            DT_CASE(c, base, 005773A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005776D0\n", k);
            DT_CASE(c, base, 005776D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep s3(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x8C91C4, 4);
            W32(0x8C91C4, Pick({0u, soup()}));
            Keep g1(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00577880\n", k);
            DT_CASE(c, base, 00577880);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0057AEB0\n", k);
            DT_CASE(c, base, 0057AEB0);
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
            Keep s2(0x922268, 4);
            W32(0x922268, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00588C90\n", k);
            DT_CASE(c, base, 00588C90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s1(0x922230, 4);
            W32(0x922230, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00593690\n", k);
            DT_CASE(c, base, 00593690);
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
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00598109\n", k);
            DT_CASE(c, base, 00598109);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s2(0x922588, 4);
            W32(0x922588, kStand);
            Keep s3(0x922808, 4);
            W32(0x922808, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0059A5E0\n", k);
            DT_CASE(c, base, 0059A5E0);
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
            Keep s2(0x922364, 4);
            W32(0x922364, kStand);
            Keep s3(0x922368, 4);
            W32(0x922368, kStand);
            Keep s4(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s5(0x922810, 4);
            W32(0x922810, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005ABBE0\n", k);
            DT_CASE(c, base, 005ABBE0);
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
            Keep s2(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s3(0x9222E8, 4);
            W32(0x9222E8, kStand);
            Keep s4(0x922370, 4);
            W32(0x922370, kStand);
            Keep s5(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s6(0x922808, 4);
            W32(0x922808, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E54, 4);
            W32(0x921E54, Pick({0u, soup()}));
            Keep g1(0x921E68, 4);
            W32(0x921E68, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005B0000\n", k);
            DT_CASE(c, base, 005B0000);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x922444, 4);
            W32(0x922444, kStand);
            Keep s3(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s4(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922548, 4);
            W32(0x922548, kStand);
            Keep s7(0x922794, 4);
            W32(0x922794, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006D3100\n", k);
            DT_CASE(c, base, 006D3100);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x922230, 4);
            W32(0x922230, kStand);
            Keep s2(0x922280, 4);
            W32(0x922280, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x9227A4, 4);
            W32(0x9227A4, kStand);
            Keep s5(0x9227AC, 4);
            W32(0x9227AC, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006D63A0\n", k);
            DT_CASE(c, base, 006D63A0);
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
            Keep s2(0x922238, 4);
            W32(0x922238, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006DC570\n", k);
            DT_CASE(c, base, 006DC570);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006DDAE0\n", k);
            DT_CASE(c, base, 006DDAE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x922688, 4);
            W32(0x922688, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006E51C0\n", k);
            DT_CASE(c, base, 006E51C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922230, 4);
            W32(0x922230, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006E5E40\n", k);
            DT_CASE(c, base, 006E5E40);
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
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006ED030\n", k);
            DT_CASE(c, base, 006ED030);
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
            Keep s2(0x9222B4, 4);
            W32(0x9222B4, kStand);
            Keep s3(0x9222D0, 4);
            W32(0x9222D0, kStand);
            Keep s4(0x922558, 4);
            W32(0x922558, kStand);
            Keep s5(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006F0FC0\n", k);
            DT_CASE(c, base, 006F0FC0);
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
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006F1EE0\n", k);
            DT_CASE(c, base, 006F1EE0);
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
            Keep s3(0x9227B0, 4);
            W32(0x9227B0, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006F8C80\n", k);
            DT_CASE(c, base, 006F8C80);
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
            Keep s2(0x922884, 4);
            W32(0x922884, kStand);
            Keep s3(0x922888, 4);
            W32(0x922888, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00735750\n", k);
            DT_CASE(c, base, 00735750);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            Keep s2(0x9225C0, 4);
            W32(0x9225C0, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00535630\n", k);
            DT_CASE(c, base, 00535630);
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
            Keep s3(0x922338, 4);
            W32(0x922338, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005391E0\n", k);
            DT_CASE(c, base, 005391E0);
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
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep s3(0x922234, 4);
            W32(0x922234, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00541810\n", k);
            DT_CASE(c, base, 00541810);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005449D0\n", k);
            DT_CASE(c, base, 005449D0);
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
            Keep s3(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s4(0x922588, 4);
            W32(0x922588, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922D74, 4);
            W32(0x922D74, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00548590\n", k);
            DT_CASE(c, base, 00548590);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9222B4, 4);
            W32(0x9222B4, kStand);
            Keep s1(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x921F18, 4);
            W32(0x921F18, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00606E10\n", k);
            DT_CASE(c, base, 00606E10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922230, 4);
            W32(0x922230, kStand);
            Keep s1(0x922444, 4);
            W32(0x922444, kStand);
            Keep s2(0x9228A4, 4);
            W32(0x9228A4, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006081D0\n", k);
            DT_CASE(c, base, 006081D0);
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
            Keep s2(0x922494, 4);
            W32(0x922494, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922548, 4);
            W32(0x922548, kStand);
            Keep s5(0x922A30, 4);
            W32(0x922A30, kStand);
            Keep s6(0x922A34, 4);
            W32(0x922A34, kStand);
            Keep s7(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006086A0\n", k);
            DT_CASE(c, base, 006086A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x922234, 4);
            W32(0x922234, kStand);
            Keep s2(0x922238, 4);
            W32(0x922238, kStand);
            Keep s3(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s4(0x922548, 4);
            W32(0x922548, kStand);
            Keep s5(0x922568, 4);
            W32(0x922568, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0060B390\n", k);
            DT_CASE(c, base, 0060B390);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x8C9F50, 4);
            W32(0x8C9F50, Pick({0u, soup()}));
            Keep g1(0x8C9F5C, 4);
            W32(0x8C9F5C, Pick({0u, soup()}));
            Keep g2(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0060BBE0\n", k);
            DT_CASE(c, base, 0060BBE0);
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
            Keep s2(0x922494, 4);
            W32(0x922494, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922548, 4);
            W32(0x922548, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0060D230\n", k);
            DT_CASE(c, base, 0060D230);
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
            Keep s3(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x8C9F8C, 4);
            W32(0x8C9F8C, Pick({0u, soup()}));
            Keep g1(0x8C9F98, 4);
            W32(0x8C9F98, Pick({0u, soup()}));
            Keep g2(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0060EE00\n", k);
            DT_CASE(c, base, 0060EE00);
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
            Keep s4(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B88, 4);
            W32(0x922B88, kStand);
            Keep s7(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s8(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006139A0\n", k);
            DT_CASE(c, base, 006139A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922238, 4);
            W32(0x922238, kStand);
            Keep s1(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s2(0x922558, 4);
            W32(0x922558, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922B90, 4);
            W32(0x922B90, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0061E6D0\n", k);
            DT_CASE(c, base, 0061E6D0);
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
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006207F0\n", k);
            DT_CASE(c, base, 006207F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x922688, 4);
            W32(0x922688, kStand);
            Keep s2(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s3(0x922710, 4);
            W32(0x922710, kStand);
            Keep s4(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s5(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s6(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s7(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            Keep g1(0x921F18, 4);
            W32(0x921F18, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00623890\n", k);
            DT_CASE(c, base, 00623890);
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
            Keep s2(0x922220, 4);
            W32(0x922220, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x922710, 4);
            W32(0x922710, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s7(0x922B8C, 4);
            W32(0x922B8C, kStand);
            Keep s8(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s9(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0062BD29\n", k);
            DT_CASE(c, base, 0062BD29);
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
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s5(0x922674, 4);
            W32(0x922674, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s8(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s9(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006580B0\n", k);
            DT_CASE(c, base, 006580B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0065A110\n", k);
            DT_CASE(c, base, 0065A110);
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
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00695EE0\n", k);
            DT_CASE(c, base, 00695EE0);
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
            Keep s2(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x922574, 4);
            W32(0x922574, kStand);
            Keep s5(0x9227B0, 4);
            W32(0x9227B0, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0069A8E0\n", k);
            DT_CASE(c, base, 0069A8E0);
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
            Keep s3(0x922618, 4);
            W32(0x922618, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0069BDF0\n", k);
            DT_CASE(c, base, 0069BDF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922234, 4);
            W32(0x922234, kStand);
            Keep s2(0x922600, 4);
            W32(0x922600, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s5(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x921FA8, 4);
            W32(0x921FA8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0069C409\n", k);
            DT_CASE(c, base, 0069C409);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0069C8D0\n", k);
            DT_CASE(c, base, 0069C8D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s1(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s2(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922794, 4);
            W32(0x922794, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0069E0C0\n", k);
            DT_CASE(c, base, 0069E0C0);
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
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0069FFB0\n", k);
            DT_CASE(c, base, 0069FFB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s2(0x9225D4, 4);
            W32(0x9225D4, kStand);
            Keep s3(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s6(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x8CF300, 4);
            W32(0x8CF300, Pick({0u, soup()}));
            Keep g1(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006A11A9\n", k);
            DT_CASE(c, base, 006A11A9);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92214C, 4);
            W32(0x92214C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922530, 4);
            W32(0x922530, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006A40ED\n", k);
            DT_CASE(c, base, 006A40ED);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922298, 4);
            W32(0x922298, kStand);
            Keep s2(0x9227C4, 4);
            W32(0x9227C4, kStand);
            Keep s3(0x9227E0, 4);
            W32(0x9227E0, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            Keep g1(0x921FA8, 4);
            W32(0x921FA8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006A5A10\n", k);
            DT_CASE(c, base, 006A5A10);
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
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006AE720\n", k);
            DT_CASE(c, base, 006AE720);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x922230, 4);
            W32(0x922230, kStand);
            Keep s2(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            Keep s4(0x922B88, 4);
            W32(0x922B88, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006C2610\n", k);
            DT_CASE(c, base, 006C2610);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922568, 4);
            W32(0x922568, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006CDFF0\n", k);
            DT_CASE(c, base, 006CDFF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s2(0x922308, 4);
            W32(0x922308, kStand);
            Keep s3(0x922318, 4);
            W32(0x922318, kStand);
            Keep s4(0x92231C, 4);
            W32(0x92231C, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922A08, 4);
            W32(0x922A08, kStand);
            Keep s7(0x922A10, 4);
            W32(0x922A10, kStand);
            Keep s8(0x922A14, 4);
            W32(0x922A14, kStand);
            Keep s9(0x922A18, 4);
            W32(0x922A18, kStand);
            Keep s10(0x922A1C, 4);
            W32(0x922A1C, kStand);
            Keep s11(0x922A20, 4);
            W32(0x922A20, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006CFC50\n", k);
            DT_CASE(c, base, 006CFC50);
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
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046C900\n", k);
            DT_CASE(c, base, 0046C900);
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
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00473D00\n", k);
            DT_CASE(c, base, 00473D00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922364, 4);
            W32(0x922364, kStand);
            Keep s2(0x922438, 4);
            W32(0x922438, kStand);
            Keep s3(0x92248C, 4);
            W32(0x92248C, kStand);
            Keep s4(0x9228F0, 4);
            W32(0x9228F0, kStand);
            Keep s5(0x92291C, 4);
            W32(0x92291C, kStand);
            Keep s6(0x922A48, 4);
            W32(0x922A48, kStand);
            Keep s7(0x922A50, 4);
            W32(0x922A50, kStand);
            Keep s8(0x922A58, 4);
            W32(0x922A58, kStand);
            Keep s9(0x922A60, 4);
            W32(0x922A60, kStand);
            Keep s10(0x922A70, 4);
            W32(0x922A70, kStand);
            Keep g0(0x8C6224, 4);
            W32(0x8C6224, Pick({0u, soup()}));
            Keep g1(0x8C623C, 4);
            W32(0x8C623C, Pick({0u, soup()}));
            Keep g2(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00475BD0\n", k);
            DT_CASE(c, base, 00475BD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00478130\n", k);
            DT_CASE(c, base, 00478130);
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
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00478CC0\n", k);
            DT_CASE(c, base, 00478CC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922558, 4);
            W32(0x922558, kStand);
            Keep s2(0x922B90, 4);
            W32(0x922B90, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00479520\n", k);
            DT_CASE(c, base, 00479520);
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
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004915B0\n", k);
            DT_CASE(c, base, 004915B0);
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
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004929C0\n", k);
            DT_CASE(c, base, 004929C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x922238, 4);
            W32(0x922238, kStand);
            Keep s2(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s3(0x9224C8, 4);
            W32(0x9224C8, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s6(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0049D0F0\n", k);
            DT_CASE(c, base, 0049D0F0);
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
            Keep s2(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0049D290\n", k);
            DT_CASE(c, base, 0049D290);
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
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004AAB60\n", k);
            DT_CASE(c, base, 004AAB60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s1(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s2(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922794, 4);
            W32(0x922794, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00764C30\n", k);
            DT_CASE(c, base, 00764C30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x922268, 4);
            W32(0x922268, kStand);
            Keep s2(0x922890, 4);
            W32(0x922890, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x8CC808, 4);
            W32(0x8CC808, Pick({0u, soup()}));
            Keep g1(0x8CC80C, 4);
            W32(0x8CC80C, Pick({0u, soup()}));
            Keep g2(0x8CC810, 4);
            W32(0x8CC810, Pick({0u, soup()}));
            Keep g3(0x8CC814, 4);
            W32(0x8CC814, Pick({0u, soup()}));
            Keep g4(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007685C0\n", k);
            DT_CASE(c, base, 007685C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x922444, 4);
            W32(0x922444, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep s3(0x922558, 4);
            W32(0x922558, kStand);
            Keep s4(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0076A450\n", k);
            DT_CASE(c, base, 0076A450);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922200, 4);
            W32(0x922200, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922558, 4);
            W32(0x922558, kStand);
            Keep s4(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s5(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0076BB40\n", k);
            DT_CASE(c, base, 0076BB40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922234, 4);
            W32(0x922234, kStand);
            Keep s3(0x922238, 4);
            W32(0x922238, kStand);
            Keep s4(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s7(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0077A16A\n", k);
            DT_CASE(c, base, 0077A16A);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            for (const uint32_t v : g_seq) if (v > 1u) W32(v, v), W32(v + 0xCu, Pick({0u, kStand}));  // an object a stand-in answers: [[eax]+0x0C] is called (call esi), so it is 0 or the stand-in, not a made-up word
            { const uint32_t o = soup(); W32(o + 0xCu, Pick({0u, kStand})); W32(c.esp - 0x18u, o); }  // the iterator the stood-in find (0078B600) would write to its out-argument [esp+0x14]: an object whose +0x0C is called
            std::fprintf(stderr, "case %d 0077B060\n", k);
            DT_CASE(c, base, 0077B060);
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
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0077FF50\n", k);
            DT_CASE(c, base, 0077FF50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00780B90\n", k);
            DT_CASE(c, base, 00780B90);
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
            Keep s2(0x922494, 4);
            W32(0x922494, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            Keep g1(0x92208C, 4);
            W32(0x92208C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007814C0\n", k);
            DT_CASE(c, base, 007814C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007819C0\n", k);
            DT_CASE(c, base, 007819C0);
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
            Keep s5(0x922540, 4);
            W32(0x922540, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0078FC50\n", k);
            DT_CASE(c, base, 0078FC50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00798DB0\n", k);
            DT_CASE(c, base, 00798DB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 007A6C00\n", k);
            DT_CASE(c, base, 007A6C00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x922230, 4);
            W32(0x922230, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005D4F70\n", k);
            DT_CASE(c, base, 005D4F70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005F1CA0\n", k);
            DT_CASE(c, base, 005F1CA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922268, 4);
            W32(0x922268, kStand);
            Keep s2(0x922524, 4);
            W32(0x922524, kStand);
            Keep s3(0x922794, 4);
            W32(0x922794, kStand);
            Keep s4(0x9227AC, 4);
            W32(0x9227AC, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005C10C0\n", k);
            DT_CASE(c, base, 005C10C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0066DAC0\n", k);
            DT_CASE(c, base, 0066DAC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 006E2EB0\n", k);
            DT_CASE(c, base, 006E2EB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00764AB0\n", k);
            DT_CASE(c, base, 00764AB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00797A90\n", k);
            DT_CASE(c, base, 00797A90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s1(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s2(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep s4(0x922794, 4);
            W32(0x922794, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00794140\n", k);
            DT_CASE(c, base, 00794140);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s2(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s3(0x922570, 4);
            W32(0x922570, kStand);
            Keep s4(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s5(0x922620, 4);
            W32(0x922620, kStand);
            Keep s6(0x922688, 4);
            W32(0x922688, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00620B90\n", k);
            DT_CASE(c, base, 00620B90);
        }
    }
}
