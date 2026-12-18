// made-up cases for the functions of agent 2, round 27 (src/decomp/script/*_a2_r27.cpp): soup frames (ecx a pointer
// into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function (+4)
// pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes kept and set to soup blocks. The stand-ins answer 0 or a soup block (dt::g_seq).

DT_FN(006D2D50) DT_FN(006D2D60) DT_FN(006D2DC0) DT_FN(006D3600) DT_FN(006D3680) DT_FN(006D3700) DT_FN(006D37E0)
DT_FN(006D4270) DT_FN(006D5600) DT_FN(006D6840) DT_FN(006D7A10) DT_FN(006D7D60) DT_FN(006D9CD0) DT_FN(006D9EA0)
DT_FN(006DA050) DT_FN(006DA500) DT_FN(006DACE0) DT_FN(006DAD00) DT_FN(006DAE00) DT_FN(006DB360) DT_FN(006DD740)
DT_FN(006DE1C0) DT_FN(006DEC20) DT_FN(006DF060) DT_FN(006DF3A0) DT_FN(006DF620) DT_FN(006E1360) DT_FN(006E16A0)
DT_FN(006E2850) DT_FN(006E2BF0) DT_FN(006E3C40) DT_FN(006E4030) DT_FN(006E4290) DT_FN(006E4400) DT_FN(006E5170)
DT_FN(006E58B0) DT_FN(006E5A20) DT_FN(006E5A70) DT_FN(006E6320) DT_FN(006E6710) DT_FN(006E7140) DT_FN(006E7280)
DT_FN(006E73B0) DT_FN(006E7580) DT_FN(006E77C0) DT_FN(006E78A0) DT_FN(006E7960) DT_FN(006E7A20) DT_FN(006E8330)
DT_FN(006E8EA0) DT_FN(006E9140) DT_FN(006EB0D0) DT_FN(006EB2C0) DT_FN(006EB4F0) DT_FN(006EB56D) DT_FN(006ECE00)
DT_FN(006ED4F0) DT_FN(006ED830) DT_FN(006EE120) DT_FN(006EE15D) DT_FN(006F0000) DT_FN(006F3330) DT_FN(006F5910)
DT_FN(006F60D0) DT_FN(006F76D0) DT_FN(006F7FD9) DT_FN(006F9200) DT_FN(006FA660) DT_FN(006FA900) DT_FN(006FAAB0)
DT_FN(006FAAF0) DT_FN(006FD43D) DT_FN(006FFFD0) DT_FN(007001D0) DT_FN(00700300) DT_FN(007029E0) DT_FN(00705FF0)
DT_FN(00706100) DT_FN(007082C0) DT_FN(00709530) DT_FN(00709880) DT_FN(007098D0) DT_FN(0070EA40) DT_FN(0070EDB0)
DT_FN(00719C70) DT_FN(0071A2E0) DT_FN(0071D7D0) DT_FN(00720550) DT_FN(00720720) DT_FN(00725F60) DT_FN(007267E0)
DT_FN(00726F40) DT_FN(00729A20) DT_FN(00735460) DT_FN(00738250) DT_FN(00739420) DT_FN(00739950) DT_FN(007399E0)
DT_FN(00739AE0) DT_FN(00739B30) DT_FN(00739BF0) DT_FN(00739CA0) DT_FN(00739D20) DT_FN(00739D60) DT_FN(00739E00)
DT_FN(00739E90) DT_FN(00739F20) DT_FN(00739F80) DT_FN(0073A020) DT_FN(0073A1A0) DT_FN(0073A220) DT_FN(0073A260)
DT_FN(0073A2D0) DT_FN(0073A320) DT_FN(0073A460) DT_FN(0073A4E0) DT_FN(0073A590) DT_FN(0073A610) DT_FN(0073A6A0)
DT_FN(0073A7D0) DT_FN(0073A810) DT_FN(0073A860) DT_FN(0073AA70) DT_FN(0073AC50) DT_FN(0073AEA0) DT_FN(0073B280)
DT_FN(0073B310) DT_FN(0073B3F0) DT_FN(0073B5C0) DT_FN(0073B6D0) DT_FN(0073B740) DT_FN(0073BA60) DT_FN(0073BAD0)
DT_FN(0073BB50) DT_FN(0073BD00) DT_FN(0073BD50) DT_FN(0073BD90) DT_FN(0073BDE0) DT_FN(0073CF80) DT_FN(0073D490)

DT_SUITE(a2_r27) {
    using namespace dt;
    g_rng = 0xA2270027ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D2D50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D2D60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D2DC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D3600);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D3680);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D3700);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D37E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922564, 4);
            W32(0x922564, kStand);
            Keep s3(0x922794, 4);
            W32(0x922794, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D4270);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922794, 4);
            W32(0x922794, kStand);
            Keep s2(0x922BA4, 4);
            W32(0x922BA4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D5600);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9227C4, 4);
            W32(0x9227C4, kStand);
            Keep s1(0x9227D0, 4);
            W32(0x9227D0, kStand);
            Keep s2(0x9227E0, 4);
            W32(0x9227E0, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D6840);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CB714, 4);
            W32(0x8CB714, soup());
            Keep g1(0x8CB720, 4);
            W32(0x8CB720, soup());
            Keep g2(0x8CB72C, 4);
            W32(0x8CB72C, soup());
            Keep g3(0x8CB738, 4);
            W32(0x8CB738, soup());
            Keep g4(0x8CB744, 4);
            W32(0x8CB744, soup());
            Keep g5(0x8CB750, 4);
            W32(0x8CB750, soup());
            Keep g6(0x8CB75C, 4);
            W32(0x8CB75C, soup());
            Keep g7(0x8CB768, 4);
            W32(0x8CB768, soup());
            Keep g8(0x8CB774, 4);
            W32(0x8CB774, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D7A10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CB81C, 4);
            W32(0x8CB81C, soup());
            Keep g1(0x8CB828, 4);
            W32(0x8CB828, soup());
            Keep g2(0x8CB834, 4);
            W32(0x8CB834, soup());
            Keep g3(0x8CB840, 4);
            W32(0x8CB840, soup());
            Keep g4(0x8CB84C, 4);
            W32(0x8CB84C, soup());
            Keep g5(0x8CB858, 4);
            W32(0x8CB858, soup());
            Keep g6(0x8CB864, 4);
            W32(0x8CB864, soup());
            Keep g7(0x8CB870, 4);
            W32(0x8CB870, soup());
            Keep g8(0x8CB87C, 4);
            W32(0x8CB87C, soup());
            Keep g9(0x8CB888, 4);
            W32(0x8CB888, soup());
            Keep g10(0x8CB894, 4);
            W32(0x8CB894, soup());
            Keep g11(0x8CB8A0, 4);
            W32(0x8CB8A0, soup());
            Keep g12(0x8CB8AC, 4);
            W32(0x8CB8AC, soup());
            Keep g13(0x8CB8B8, 4);
            W32(0x8CB8B8, soup());
            Keep g14(0x8CB8C4, 4);
            W32(0x8CB8C4, soup());
            Keep g15(0x8CB8D0, 4);
            W32(0x8CB8D0, soup());
            Keep g16(0x8CB8DC, 4);
            W32(0x8CB8DC, soup());
            Keep g17(0x8CB8E8, 4);
            W32(0x8CB8E8, soup());
            Keep g18(0x8CB8F4, 4);
            W32(0x8CB8F4, soup());
            Keep g19(0x8CB900, 4);
            W32(0x8CB900, soup());
            Keep g20(0x8CB90C, 4);
            W32(0x8CB90C, soup());
            Keep g21(0x8CB918, 4);
            W32(0x8CB918, soup());
            Keep g22(0x8CB924, 4);
            W32(0x8CB924, soup());
            Keep g23(0x8CB930, 4);
            W32(0x8CB930, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D7D60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D9CD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D9EA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922160, 4);
            W32(0x922160, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006DA050);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            Keep s1(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006DA500);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922794, 4);
            W32(0x922794, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006DACE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922284, 4);
            W32(0x922284, kStand);
            Keep s1(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s2(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006DAD00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922418, 4);
            W32(0x922418, kStand);
            Keep g0(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006DAE00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x922234, 4);
            W32(0x922234, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006DB360);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922574, 4);
            W32(0x922574, kStand);
            Keep s2(0x9227AC, 4);
            W32(0x9227AC, kStand);
            Keep s3(0x9227B0, 4);
            W32(0x9227B0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006DD740);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922284, 4);
            W32(0x922284, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s2(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006DE1C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s2(0x922BA0, 4);
            W32(0x922BA0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006DEC20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006DF060);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep g0(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006DF3A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922E14, 4);
            W32(0x922E14, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006DF620);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E1360);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922414, 4);
            W32(0x922414, kStand);
            Keep g0(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E16A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s1(0x922B24, 4);
            W32(0x922B24, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E2850);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s3(0x922684, 4);
            W32(0x922684, kStand);
            Keep s4(0x922688, 4);
            W32(0x922688, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s7(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep s8(0x922C8C, 4);
            W32(0x922C8C, kStand);
            Keep s9(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s10(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep s11(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x922E84, 4);
            W32(0x922E84, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E2BF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E3C40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922268, 4);
            W32(0x922268, kStand);
            Keep s2(0x922558, 4);
            W32(0x922558, kStand);
            Keep s3(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922EAC, 4);
            W32(0x922EAC, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E4030);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922238, 4);
            W32(0x922238, kStand);
            Keep s1(0x922268, 4);
            W32(0x922268, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922EAC, 4);
            W32(0x922EAC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E4290);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922268, 4);
            W32(0x922268, kStand);
            Keep s2(0x922414, 4);
            W32(0x922414, kStand);
            Keep s3(0x922600, 4);
            W32(0x922600, kStand);
            Keep s4(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921FFC, 4);
            W32(0x921FFC, soup());
            Keep g1(0x922E84, 4);
            W32(0x922E84, soup());
            Keep g2(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E4400);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E5170);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922238, 4);
            W32(0x922238, kStand);
            Keep s1(0x922284, 4);
            W32(0x922284, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E58B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E5A20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922220, 4);
            W32(0x922220, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E5A70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s1(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006E6320);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006E6710);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E7140);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep g0(0x921FFC, 4);
            W32(0x921FFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006E7280);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006E73B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006E7580);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E77C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E78A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E7960);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006E7A20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep g0(0x921FFC, 4);
            W32(0x921FFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006E8330);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006E8EA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006E9140);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922268, 4);
            W32(0x922268, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006EB0D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922220, 4);
            W32(0x922220, kStand);
            Keep s2(0x922618, 4);
            W32(0x922618, kStand);
            Keep s3(0x92268C, 4);
            W32(0x92268C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006EB2C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s2(0x922D14, 4);
            W32(0x922D14, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006EB4F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922D14, 4);
            W32(0x922D14, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006EB56D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006ECE00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s1(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s2(0x922558, 4);
            W32(0x922558, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922B90, 4);
            W32(0x922B90, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006ED4F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006ED830);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x9223A0, 4);
            W32(0x9223A0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006EE120);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x9223A0, 4);
            W32(0x9223A0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006EE15D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006F0000);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006F3330);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep s3(0x922D20, 4);
            W32(0x922D20, kStand);
            Keep s4(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006F5910);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s2(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s3(0x922620, 4);
            W32(0x922620, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922A40, 4);
            W32(0x922A40, kStand);
            Keep s6(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s7(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006F60D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006F76D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922220, 4);
            W32(0x922220, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006F7FD9);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006F9200);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006FA660);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006FA900);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006FAAB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006FAAF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006FD43D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006FFFD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007001D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00700300);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CB780, 4);
            W32(0x8CB780, soup());
            Keep g1(0x8CB78C, 4);
            W32(0x8CB78C, soup());
            Keep g2(0x8CB798, 4);
            W32(0x8CB798, soup());
            Keep g3(0x8CB7BC, 4);
            W32(0x8CB7BC, soup());
            Keep g4(0x8CB7D4, 4);
            W32(0x8CB7D4, soup());
            Keep g5(0x8CB7E0, 4);
            W32(0x8CB7E0, soup());
            Keep g6(0x8CB7EC, 4);
            W32(0x8CB7EC, soup());
            Keep g7(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007029E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222E4, 4);
            W32(0x9222E4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00705FF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922C8C, 4);
            W32(0x922C8C, kStand);
            Keep s7(0x922D94, 4);
            W32(0x922D94, kStand);
            Keep s8(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x922EB4, 4);
            W32(0x922EB4, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00706100);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x922ED0, 4);
            W32(0x922ED0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007082C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CB9D8, 4);
            W32(0x8CB9D8, soup());
            Keep g1(0x8CB9E4, 4);
            W32(0x8CB9E4, soup());
            Keep g2(0x8CB9F0, 4);
            W32(0x8CB9F0, soup());
            Keep g3(0x8CB9FC, 4);
            W32(0x8CB9FC, soup());
            Keep g4(0x8CBDB0, 4);
            W32(0x8CBDB0, soup());
            Keep g5(0x8CBDBC, 4);
            W32(0x8CBDBC, soup());
            Keep g6(0x8CBDC8, 4);
            W32(0x8CBDC8, soup());
            Keep g7(0x8CBDD4, 4);
            W32(0x8CBDD4, soup());
            Keep g8(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00709530);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00709880);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CBD8C, 4);
            W32(0x8CBD8C, soup());
            Keep g1(0x8CBDE0, 4);
            W32(0x8CBDE0, soup());
            Keep g2(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007098D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CB96C, 4);
            W32(0x8CB96C, soup());
            Keep g1(0x8CB984, 4);
            W32(0x8CB984, soup());
            Keep g2(0x8CB990, 4);
            W32(0x8CB990, soup());
            Keep g3(0x8CB99C, 4);
            W32(0x8CB99C, soup());
            Keep g4(0x8CB9A8, 4);
            W32(0x8CB9A8, soup());
            Keep g5(0x8CB9B4, 4);
            W32(0x8CB9B4, soup());
            Keep g6(0x8CB9C0, 4);
            W32(0x8CB9C0, soup());
            Keep g7(0x8CB9CC, 4);
            W32(0x8CB9CC, soup());
            Keep g8(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0070EA40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CB7F8, 4);
            W32(0x8CB7F8, soup());
            Keep g1(0x8CB804, 4);
            W32(0x8CB804, soup());
            Keep g2(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0070EDB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92219C, 4);
            W32(0x92219C, kStand);
            Keep s1(0x9221A0, 4);
            W32(0x9221A0, kStand);
            Keep s2(0x9225C8, 4);
            W32(0x9225C8, kStand);
            Keep s3(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep g0(0x8CB978, 4);
            W32(0x8CB978, soup());
            Keep g1(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00719C70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92219C, 4);
            W32(0x92219C, kStand);
            Keep s1(0x9221A0, 4);
            W32(0x9221A0, kStand);
            Keep s2(0x9225E4, 4);
            W32(0x9225E4, kStand);
            Keep g0(0x8CB810, 4);
            W32(0x8CB810, soup());
            Keep g1(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0071A2E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0071D7D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00720550);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00720720);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922208, 4);
            W32(0x922208, kStand);
            Keep s2(0x92252C, 4);
            W32(0x92252C, kStand);
            Keep s3(0x92281C, 4);
            W32(0x92281C, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00725F60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922320, 4);
            W32(0x922320, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 007267E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00726F40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x921FFC, 4);
            W32(0x921FFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00729A20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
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
            Keep g0(0x922EC0, 4);
            W32(0x922EC0, soup());
            Keep g1(0x922ED0, 4);
            W32(0x922ED0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00735460);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922324, 4);
            W32(0x922324, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00738250);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep s2(0x9229EC, 4);
            W32(0x9229EC, kStand);
            Keep s3(0x9229F0, 4);
            W32(0x9229F0, kStand);
            Keep g0(0x921FDC, 4);
            W32(0x921FDC, soup());
            Keep g1(0x921FE0, 4);
            W32(0x921FE0, soup());
            Keep g2(0x921FE4, 4);
            W32(0x921FE4, soup());
            Keep g3(0x921FE8, 4);
            W32(0x921FE8, soup());
            Keep g4(0x921FFC, 4);
            W32(0x921FFC, soup());
            Keep g5(0x9229D8, 4);
            W32(0x9229D8, soup());
            Keep g6(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g7(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g8(0x922EEC, 4);
            W32(0x922EEC, soup());
            Keep g9(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g10(0x922EFC, 4);
            W32(0x922EFC, soup());
            Keep g11(0x9236DC, 4);
            W32(0x9236DC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00739420);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00739950);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007399E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00739AE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00739B30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00739BF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00739CA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00739D20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00739D60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00739E00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00739E90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00739F20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00739F80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A020);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A1A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A220);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A260);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A2D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A320);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A460);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A4E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A590);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A610);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A6A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A7D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A810);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073A860);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073AA70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073AC50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073AEA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073B280);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073B310);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073B3F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073B5C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073B6D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073B740);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073BA60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073BAD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073BB50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073BD00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073BD50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073BD90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073BDE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922EAC, 4);
            W32(0x922EAC, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            Keep g2(0x922EC0, 4);
            W32(0x922EC0, soup());
            Keep g3(0x922ED0, 4);
            W32(0x922ED0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073CF80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921FF0, 4);
            W32(0x921FF0, soup());
            Keep g1(0x921FF4, 4);
            W32(0x921FF4, soup());
            Keep g2(0x921FF8, 4);
            W32(0x921FF8, soup());
            Keep g3(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073D490);
        }
    }
}
