// made-up cases for the functions of agent 2, round 29 (src/decomp/script/*_a2_r29.cpp): soup frames (ecx a pointer
// into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function (+4)
// pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes kept and set to soup blocks. The stand-ins answer 0 or a soup block (dt::g_seq).

DT_FN(007601B0) DT_FN(00760280) DT_FN(00760770) DT_FN(00760A70) DT_FN(00760A90) DT_FN(00760AB0) DT_FN(00760ED0)
DT_FN(00760F00) DT_FN(00760F30) DT_FN(00760F60) DT_FN(00760F90) DT_FN(007610C0) DT_FN(00761270) DT_FN(007612A0)
DT_FN(007612D0) DT_FN(00761340) DT_FN(00761380) DT_FN(00761740) DT_FN(00761B90) DT_FN(00761BF0) DT_FN(00761C70)
DT_FN(00761CF0) DT_FN(00761D60) DT_FN(00762650) DT_FN(007628F0) DT_FN(00762B10) DT_FN(00763240) DT_FN(00763310)
DT_FN(00763390) DT_FN(007640B0) DT_FN(007644C0) DT_FN(00764770) DT_FN(007647D0) DT_FN(00764830) DT_FN(007649F0)
DT_FN(00764A50) DT_FN(00764E40) DT_FN(00764EB0) DT_FN(00764F30) DT_FN(007650D0) DT_FN(00765130) DT_FN(00765190)
DT_FN(007651F0) DT_FN(007652D0) DT_FN(00765510) DT_FN(00765F90) DT_FN(007669E0) DT_FN(00766A24) DT_FN(00766A2D)
DT_FN(00766BA0) DT_FN(00766D20) DT_FN(00767270) DT_FN(00767300) DT_FN(00767328) DT_FN(00767380) DT_FN(00767440)
DT_FN(00767489) DT_FN(00767E00) DT_FN(007688A0) DT_FN(00768B90) DT_FN(00769140) DT_FN(00769350) DT_FN(00769390)
DT_FN(007696E0) DT_FN(00769A80) DT_FN(0076A000) DT_FN(0076A350) DT_FN(0076A620) DT_FN(0076A730) DT_FN(0076A7C0)
DT_FN(0076A930) DT_FN(0076A94A) DT_FN(0076A9A0) DT_FN(0076AA10) DT_FN(0076AA80) DT_FN(0076AB20) DT_FN(0076ABC0)
DT_FN(0076AC60) DT_FN(0076AD00) DT_FN(0076AE60) DT_FN(0076B120) DT_FN(0076B200) DT_FN(0076B2F0) DT_FN(0076B3E0)
DT_FN(0076B4D0) DT_FN(0076B508) DT_FN(0076B630) DT_FN(0076B6E0) DT_FN(0076B780) DT_FN(0076B850) DT_FN(0076B910)
DT_FN(0076BDB0) DT_FN(0076CC90) DT_FN(0076CD40) DT_FN(0076CD50) DT_FN(0076D140)

DT_SUITE(a2_r29) {
    using namespace dt;
    g_rng = 0xA2290029ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222E4, 4);
            W32(0x9222E4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007601B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222BC, 4);
            W32(0x9222BC, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00760280);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00760770);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92255C, 4);
            W32(0x92255C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00760A70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00760A90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922334, 4);
            W32(0x922334, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s2(0x922BA0, 4);
            W32(0x922BA0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00760AB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00760ED0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00760F00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00760F30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00760F60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922D74, 4);
            W32(0x922D74, kStand);
            Keep g0(0x92208C, 4);
            W32(0x92208C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00760F90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922334, 4);
            W32(0x922334, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s2(0x922BA0, 4);
            W32(0x922BA0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007610C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00761270);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007612A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922710, 4);
            W32(0x922710, kStand);
            Keep s1(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep s2(0x922E0C, 4);
            W32(0x922E0C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007612D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922710, 4);
            W32(0x922710, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00761340);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep g0(0x92208C, 4);
            W32(0x92208C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00761380);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x922290, 4);
            W32(0x922290, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x92208C, 4);
            W32(0x92208C, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00761740);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00761B90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00761BF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00761C70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00761CF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922A40, 4);
            W32(0x922A40, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00761D60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922280, 4);
            W32(0x922280, kStand);
            Keep s1(0x922290, 4);
            W32(0x922290, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00762650);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922558, 4);
            W32(0x922558, kStand);
            Keep s1(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x92208C, 4);
            W32(0x92208C, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007628F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92290C, 4);
            W32(0x92290C, kStand);
            Keep s1(0x92291C, 4);
            W32(0x92291C, kStand);
            Keep s2(0x922A78, 4);
            W32(0x922A78, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00762B10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CC8A8, 4);
            W32(0x8CC8A8, soup());
            Keep g1(0x8CC8B4, 4);
            W32(0x8CC8B4, soup());
            Keep g2(0x8CC8C0, 4);
            W32(0x8CC8C0, soup());
            Keep g3(0x8CC8CC, 4);
            W32(0x8CC8CC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00763240);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00763310);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00763390);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep g0(0x92208C, 4);
            W32(0x92208C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007640B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007644C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922890, 4);
            W32(0x922890, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00764770);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922890, 4);
            W32(0x922890, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007647D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00764830);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x922890, 4);
            W32(0x922890, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007649F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9228D0, 4);
            W32(0x9228D0, kStand);
            Keep g0(0x922ED0, 4);
            W32(0x922ED0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00764A50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00764E40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00764EB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s2(0x922B24, 4);
            W32(0x922B24, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00764F30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007650D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00765130);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00765190);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007651F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007652D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            Keep g1(0x92208C, 4);
            W32(0x92208C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00765510);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00765F90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922170, 4);
            W32(0x922170, kStand);
            Keep s1(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s2(0x922618, 4);
            W32(0x922618, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            Keep g1(0x92208C, 4);
            W32(0x92208C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 007669E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922170, 4);
            W32(0x922170, kStand);
            Keep s1(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s2(0x922618, 4);
            W32(0x922618, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            Keep g1(0x92208C, 4);
            W32(0x92208C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00766A24);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922170, 4);
            W32(0x922170, kStand);
            Keep s1(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s2(0x922618, 4);
            W32(0x922618, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            Keep g1(0x92208C, 4);
            W32(0x92208C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00766A2D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s1(0x922688, 4);
            W32(0x922688, kStand);
            Keep s2(0x922DF4, 4);
            W32(0x922DF4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00766BA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s1(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep g0(0x922EA0, 4);
            W32(0x922EA0, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00766D20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s1(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            Keep g1(0x92208C, 4);
            W32(0x92208C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00767270);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922220, 4);
            W32(0x922220, kStand);
            Keep s1(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00767300);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00767328);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s1(0x922688, 4);
            W32(0x922688, kStand);
            Keep s2(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00767380);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922CFC, 4);
            W32(0x922CFC, kStand);
            Keep s1(0x922D54, 4);
            W32(0x922D54, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00767440);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922CFC, 4);
            W32(0x922CFC, kStand);
            Keep s1(0x922D54, 4);
            W32(0x922D54, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00767489);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922688, 4);
            W32(0x922688, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00767E00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x92208C, 4);
            W32(0x92208C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007688A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9223B0, 4);
            W32(0x9223B0, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00768B90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00769140);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00769350);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00769390);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007696E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s3(0x922684, 4);
            W32(0x922684, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s6(0x922C8C, 4);
            W32(0x922C8C, kStand);
            Keep s7(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s8(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep s9(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x922E84, 4);
            W32(0x922E84, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00769A80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x922B94, 4);
            W32(0x922B94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076A000);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9223CC, 4);
            W32(0x9223CC, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep s3(0x922B94, 4);
            W32(0x922B94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076A350);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922E84, 4);
            W32(0x922E84, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076A620);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076A730);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076A7C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922710, 4);
            W32(0x922710, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076A930);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922710, 4);
            W32(0x922710, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076A94A);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922710, 4);
            W32(0x922710, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076A9A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922710, 4);
            W32(0x922710, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076AA10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922710, 4);
            W32(0x922710, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076AA80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922710, 4);
            W32(0x922710, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076AB20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922710, 4);
            W32(0x922710, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076ABC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076AC60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s1(0x922558, 4);
            W32(0x922558, kStand);
            Keep s2(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076AD00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922DF4, 4);
            W32(0x922DF4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076AE60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076B120);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076B200);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922EBC, 4);
            W32(0x922EBC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076B2F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922EBC, 4);
            W32(0x922EBC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076B3E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922268, 4);
            W32(0x922268, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            Keep g1(0x92208C, 4);
            W32(0x92208C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076B4D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922268, 4);
            W32(0x922268, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            Keep g1(0x92208C, 4);
            W32(0x92208C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076B508);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922EAC, 4);
            W32(0x922EAC, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076B630);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076B6E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076B780);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922234, 4);
            W32(0x922234, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076B850);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076B910);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0076BDB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076CC90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076CD40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076CD50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0076D140);
        }
    }
}
