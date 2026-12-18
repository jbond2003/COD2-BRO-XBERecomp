// made-up cases for the functions of agent 1, round 64 (src/decomp/script/*_a1_r64.cpp): soup frames (ecx a
// pointer into the soup), with every script interface slot the function calls (0x922xxx) kept and pointed at a
// stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it reads or writes
// kept and set to 0 or a soup block. The stand-ins answer 0, 1 or a soup block (dt::g_seq); every run ends at the
// 36th stand-in call at the latest (dt::g_end_after), so a loop that calls out ends.

DT_FN(004EADE0) DT_FN(004EBBD0) DT_FN(004ECDC0) DT_FN(004ED360) DT_FN(004ED500) DT_FN(004EECA0) DT_FN(004EF890)
DT_FN(004F1340) DT_FN(004F3EB0) DT_FN(004F4A10) DT_FN(004F4BE0) DT_FN(004FB600) DT_FN(004FC430) DT_FN(004FC750)
DT_FN(004FCE46) DT_FN(004FD4A0) DT_FN(004FD4EA) DT_FN(004FD770) DT_FN(004FD7BA) DT_FN(004FDA70) DT_FN(004FDCB0)
DT_FN(004FF1D0) DT_FN(00501520) DT_FN(00501800) DT_FN(00502860) DT_FN(00502A60) DT_FN(00502A9D) DT_FN(00503080)
DT_FN(005039E0) DT_FN(005054F0) DT_FN(00505700) DT_FN(005057BD) DT_FN(00507F00) DT_FN(005088F0) DT_FN(0050BFB0)
DT_FN(0050CB90) DT_FN(0050E460) DT_FN(0050EFC0) DT_FN(0050FFB0) DT_FN(00510270) DT_FN(005107F0) DT_FN(00510F68)
DT_FN(00516400) DT_FN(00518580) DT_FN(00518900) DT_FN(0051B060) DT_FN(0051B570) DT_FN(005206A0) DT_FN(00525DC8)
DT_FN(0052BA50) DT_FN(00530F20) DT_FN(00531590) DT_FN(00531690) DT_FN(005317C0) DT_FN(00531A30) DT_FN(00531A50)
DT_FN(00532010) DT_FN(00532440) DT_FN(00532520) DT_FN(00533740) DT_FN(00535C50) DT_FN(00536C30) DT_FN(00536CA0)
DT_FN(00536F40) DT_FN(00537450) DT_FN(005374F0) DT_FN(00537940) DT_FN(00537BF0) DT_FN(00537D30) DT_FN(0053AF90)
DT_FN(0053B080) DT_FN(0053B360) DT_FN(0053B36D) DT_FN(0053B390) DT_FN(0053B860) DT_FN(005419D0) DT_FN(00541A4D)
DT_FN(005433E0) DT_FN(00545550) DT_FN(005469D0) DT_FN(00549740) DT_FN(00549A60) DT_FN(00549C70) DT_FN(00549E00)
DT_FN(0054F67A) DT_FN(00550910) DT_FN(00550FD0) DT_FN(00551380) DT_FN(005514E0) DT_FN(00551550) DT_FN(00551630)
DT_FN(00551740) DT_FN(00551A90) DT_FN(00551CE0) DT_FN(00554090) DT_FN(005540E0) DT_FN(00555E60) DT_FN(00558E60)
DT_FN(0055AB50) DT_FN(0055AFE0) DT_FN(00560490) DT_FN(00562230) DT_FN(00564810) DT_FN(00564DB0) DT_FN(00564EC0)
DT_FN(00564FA0) DT_FN(00565040) DT_FN(005650A0) DT_FN(00565120) DT_FN(005651D0) DT_FN(00565230) DT_FN(005658D0)
DT_FN(005659E0) DT_FN(00565AA0) DT_FN(00565B50) DT_FN(00565C10) DT_FN(00565D30) DT_FN(00565DD0) DT_FN(00565DEB)
DT_FN(00565E60) DT_FN(00566C80)

DT_SUITE(a1_r64) {
    using namespace dt;
    g_rng = 0xA1640064ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    (void)kStand;
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s3(0x922620, 4);
            W32(0x922620, kStand);
            Keep s4(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s5(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EADE0\n", k);
            DT_CASE(c, base, 004EADE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x922428, 4);
            W32(0x922428, kStand);
            Keep s3(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s4(0x922620, 4);
            W32(0x922620, kStand);
            Keep s5(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s7(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s8(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EBBD0\n", k);
            DT_CASE(c, base, 004EBBD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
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
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004ECDC0\n", k);
            DT_CASE(c, base, 004ECDC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004ED360\n", k);
            DT_CASE(c, base, 004ED360);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004ED500\n", k);
            DT_CASE(c, base, 004ED500);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s2(0x922328, 4);
            W32(0x922328, kStand);
            Keep s3(0x922548, 4);
            W32(0x922548, kStand);
            Keep s4(0x9228B0, 4);
            W32(0x9228B0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EECA0\n", k);
            DT_CASE(c, base, 004EECA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s3(0x922620, 4);
            W32(0x922620, kStand);
            Keep s4(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep s5(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EF890\n", k);
            DT_CASE(c, base, 004EF890);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922244, 4);
            W32(0x922244, kStand);
            Keep s1(0x922290, 4);
            W32(0x922290, kStand);
            Keep s2(0x922794, 4);
            W32(0x922794, kStand);
            Keep s3(0x9227B8, 4);
            W32(0x9227B8, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F1340\n", k);
            DT_CASE(c, base, 004F1340);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F3EB0\n", k);
            DT_CASE(c, base, 004F3EB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep s3(0x9228B0, 4);
            W32(0x9228B0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F4A10\n", k);
            DT_CASE(c, base, 004F4A10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922548, 4);
            W32(0x922548, kStand);
            Keep s2(0x9228B0, 4);
            W32(0x9228B0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004F4BE0\n", k);
            DT_CASE(c, base, 004F4BE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FB600\n", k);
            DT_CASE(c, base, 004FB600);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s2(0x922328, 4);
            W32(0x922328, kStand);
            Keep s3(0x922548, 4);
            W32(0x922548, kStand);
            Keep s4(0x922570, 4);
            W32(0x922570, kStand);
            Keep s5(0x9228B0, 4);
            W32(0x9228B0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FC430\n", k);
            DT_CASE(c, base, 004FC430);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s2(0x922328, 4);
            W32(0x922328, kStand);
            Keep s3(0x92232C, 4);
            W32(0x92232C, kStand);
            Keep s4(0x922548, 4);
            W32(0x922548, kStand);
            Keep s5(0x9228B0, 4);
            W32(0x9228B0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FC750\n", k);
            DT_CASE(c, base, 004FC750);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep s3(0x9228B0, 4);
            W32(0x9228B0, kStand);
            Keep s4(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s5(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FCE46\n", k);
            DT_CASE(c, base, 004FCE46);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922334, 4);
            W32(0x922334, kStand);
            Keep s2(0x922338, 4);
            W32(0x922338, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FD4A0\n", k);
            DT_CASE(c, base, 004FD4A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922334, 4);
            W32(0x922334, kStand);
            Keep s2(0x922338, 4);
            W32(0x922338, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FD4EA\n", k);
            DT_CASE(c, base, 004FD4EA);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922328, 4);
            W32(0x922328, kStand);
            Keep s1(0x92232C, 4);
            W32(0x92232C, kStand);
            Keep s2(0x922558, 4);
            W32(0x922558, kStand);
            Keep s3(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s4(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s5(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FD770\n", k);
            DT_CASE(c, base, 004FD770);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922328, 4);
            W32(0x922328, kStand);
            Keep s1(0x92232C, 4);
            W32(0x92232C, kStand);
            Keep s2(0x922558, 4);
            W32(0x922558, kStand);
            Keep s3(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s4(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s5(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FD7BA\n", k);
            DT_CASE(c, base, 004FD7BA);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s1(0x922328, 4);
            W32(0x922328, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FDA70\n", k);
            DT_CASE(c, base, 004FDA70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922334, 4);
            W32(0x922334, kStand);
            Keep s2(0x922338, 4);
            W32(0x922338, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FDCB0\n", k);
            DT_CASE(c, base, 004FDCB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s2(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s3(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004FF1D0\n", k);
            DT_CASE(c, base, 004FF1D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            Keep s1(0x922334, 4);
            W32(0x922334, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00501520\n", k);
            DT_CASE(c, base, 00501520);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922558, 4);
            W32(0x922558, kStand);
            Keep s2(0x922B90, 4);
            W32(0x922B90, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00501800\n", k);
            DT_CASE(c, base, 00501800);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00502860\n", k);
            DT_CASE(c, base, 00502860);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            Keep s1(0x922334, 4);
            W32(0x922334, kStand);
            Keep s2(0x922338, 4);
            W32(0x922338, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00502A60\n", k);
            DT_CASE(c, base, 00502A60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            Keep s1(0x922334, 4);
            W32(0x922334, kStand);
            Keep s2(0x922338, 4);
            W32(0x922338, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00502A9D\n", k);
            DT_CASE(c, base, 00502A9D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep s3(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s4(0x922E0C, 4);
            W32(0x922E0C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00503080\n", k);
            DT_CASE(c, base, 00503080);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922320, 4);
            W32(0x922320, kStand);
            Keep s2(0x922334, 4);
            W32(0x922334, kStand);
            Keep s3(0x9228B0, 4);
            W32(0x9228B0, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005039E0\n", k);
            DT_CASE(c, base, 005039E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            Keep s1(0x922334, 4);
            W32(0x922334, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005054F0\n", k);
            DT_CASE(c, base, 005054F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s4(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00505700\n", k);
            DT_CASE(c, base, 00505700);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s4(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005057BD\n", k);
            DT_CASE(c, base, 005057BD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00507F00\n", k);
            DT_CASE(c, base, 00507F00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005088F0\n", k);
            DT_CASE(c, base, 005088F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            Keep g1(0x921DD0, 4);
            W32(0x921DD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050BFB0\n", k);
            DT_CASE(c, base, 0050BFB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050CB90\n", k);
            DT_CASE(c, base, 0050CB90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922200, 4);
            W32(0x922200, kStand);
            Keep s3(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s4(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s7(0x922D2C, 4);
            W32(0x922D2C, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050E460\n", k);
            DT_CASE(c, base, 0050E460);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050EFC0\n", k);
            DT_CASE(c, base, 0050EFC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep s3(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0050FFB0\n", k);
            DT_CASE(c, base, 0050FFB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep s4(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00510270\n", k);
            DT_CASE(c, base, 00510270);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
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
            Keep s5(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005107F0\n", k);
            DT_CASE(c, base, 005107F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00510F68\n", k);
            DT_CASE(c, base, 00510F68);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00516400\n", k);
            DT_CASE(c, base, 00516400);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C872C, 4);
            W32(0x8C872C, Pick({0u, soup()}));
            Keep g1(0x8C8738, 4);
            W32(0x8C8738, Pick({0u, soup()}));
            Keep g2(0x8C8744, 4);
            W32(0x8C8744, Pick({0u, soup()}));
            Keep g3(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00518580\n", k);
            DT_CASE(c, base, 00518580);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00518900\n", k);
            DT_CASE(c, base, 00518900);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8750, 4);
            W32(0x8C8750, Pick({0u, soup()}));
            Keep g1(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0051B060\n", k);
            DT_CASE(c, base, 0051B060);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8270, 4);
            W32(0x8C8270, Pick({0u, soup()}));
            Keep g1(0x8C827C, 4);
            W32(0x8C827C, Pick({0u, soup()}));
            Keep g2(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0051B570\n", k);
            DT_CASE(c, base, 0051B570);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922428, 4);
            W32(0x922428, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005206A0\n", k);
            DT_CASE(c, base, 005206A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep s2(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921DBC, 4);
            W32(0x921DBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00525DC8\n", k);
            DT_CASE(c, base, 00525DC8);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0052BA50\n", k);
            DT_CASE(c, base, 0052BA50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00530F20\n", k);
            DT_CASE(c, base, 00530F20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922160, 4);
            W32(0x922160, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00531590\n", k);
            DT_CASE(c, base, 00531590);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00531690\n", k);
            DT_CASE(c, base, 00531690);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005317C0\n", k);
            DT_CASE(c, base, 005317C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00531A30\n", k);
            DT_CASE(c, base, 00531A30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00531A50\n", k);
            DT_CASE(c, base, 00531A50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921E18, 4);
            W32(0x921E18, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00532010\n", k);
            DT_CASE(c, base, 00532010);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s1(0x922B54, 4);
            W32(0x922B54, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00532440\n", k);
            DT_CASE(c, base, 00532440);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s1(0x922548, 4);
            W32(0x922548, kStand);
            Keep s2(0x92254C, 4);
            W32(0x92254C, kStand);
            Keep s3(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s6(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00532520\n", k);
            DT_CASE(c, base, 00532520);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x922314, 4);
            W32(0x922314, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            Keep g1(0x921E1C, 4);
            W32(0x921E1C, Pick({0u, soup()}));
            Keep g2(0x921E20, 4);
            W32(0x921E20, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00533740\n", k);
            DT_CASE(c, base, 00533740);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922618, 4);
            W32(0x922618, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00535C50\n", k);
            DT_CASE(c, base, 00535C50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9228C8, 4);
            W32(0x9228C8, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00536C30\n", k);
            DT_CASE(c, base, 00536C30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8D30, 4);
            W32(0x8C8D30, Pick({0u, soup()}));
            Keep g1(0x8C8D3C, 4);
            W32(0x8C8D3C, Pick({0u, soup()}));
            Keep g2(0x8C8D48, 4);
            W32(0x8C8D48, Pick({0u, soup()}));
            Keep g3(0x8C8D54, 4);
            W32(0x8C8D54, Pick({0u, soup()}));
            Keep g4(0x8C8D60, 4);
            W32(0x8C8D60, Pick({0u, soup()}));
            Keep g5(0x8C8D6C, 4);
            W32(0x8C8D6C, Pick({0u, soup()}));
            Keep g6(0x8C8D78, 4);
            W32(0x8C8D78, Pick({0u, soup()}));
            Keep g7(0x8C8D84, 4);
            W32(0x8C8D84, Pick({0u, soup()}));
            Keep g8(0x8C8D90, 4);
            W32(0x8C8D90, Pick({0u, soup()}));
            Keep g9(0x8C8D9C, 4);
            W32(0x8C8D9C, Pick({0u, soup()}));
            Keep g10(0x8C8DA8, 4);
            W32(0x8C8DA8, Pick({0u, soup()}));
            Keep g11(0x8C8DB4, 4);
            W32(0x8C8DB4, Pick({0u, soup()}));
            Keep g12(0x8C8DC0, 4);
            W32(0x8C8DC0, Pick({0u, soup()}));
            Keep g13(0x8C8DCC, 4);
            W32(0x8C8DCC, Pick({0u, soup()}));
            Keep g14(0x8C8DD8, 4);
            W32(0x8C8DD8, Pick({0u, soup()}));
            Keep g15(0x8C8DE4, 4);
            W32(0x8C8DE4, Pick({0u, soup()}));
            Keep g16(0x8C8DF0, 4);
            W32(0x8C8DF0, Pick({0u, soup()}));
            Keep g17(0x8C8DFC, 4);
            W32(0x8C8DFC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00536CA0\n", k);
            DT_CASE(c, base, 00536CA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8E08, 4);
            W32(0x8C8E08, Pick({0u, soup()}));
            Keep g1(0x8C8E14, 4);
            W32(0x8C8E14, Pick({0u, soup()}));
            Keep g2(0x8C8E20, 4);
            W32(0x8C8E20, Pick({0u, soup()}));
            Keep g3(0x8C8E2C, 4);
            W32(0x8C8E2C, Pick({0u, soup()}));
            Keep g4(0x8C8E38, 4);
            W32(0x8C8E38, Pick({0u, soup()}));
            Keep g5(0x8C8E44, 4);
            W32(0x8C8E44, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00536F40\n", k);
            DT_CASE(c, base, 00536F40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00537450\n", k);
            DT_CASE(c, base, 00537450);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005374F0\n", k);
            DT_CASE(c, base, 005374F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9222BC, 4);
            W32(0x9222BC, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00537940\n", k);
            DT_CASE(c, base, 00537940);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9222AC, 4);
            W32(0x9222AC, kStand);
            Keep s2(0x9222D0, 4);
            W32(0x9222D0, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00537BF0\n", k);
            DT_CASE(c, base, 00537BF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9222CC, 4);
            W32(0x9222CC, kStand);
            Keep s2(0x9222D0, 4);
            W32(0x9222D0, kStand);
            Keep s3(0x9222D4, 4);
            W32(0x9222D4, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00537D30\n", k);
            DT_CASE(c, base, 00537D30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0053AF90\n", k);
            DT_CASE(c, base, 0053AF90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0053B080\n", k);
            DT_CASE(c, base, 0053B080);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0053B360\n", k);
            DT_CASE(c, base, 0053B360);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0053B36D\n", k);
            DT_CASE(c, base, 0053B36D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0053B390\n", k);
            DT_CASE(c, base, 0053B390);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0053B860\n", k);
            DT_CASE(c, base, 0053B860);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005419D0\n", k);
            DT_CASE(c, base, 005419D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00541A4D\n", k);
            DT_CASE(c, base, 00541A4D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005433E0\n", k);
            DT_CASE(c, base, 005433E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922520, 4);
            W32(0x922520, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00545550\n", k);
            DT_CASE(c, base, 00545550);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005469D0\n", k);
            DT_CASE(c, base, 005469D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9228C8, 4);
            W32(0x9228C8, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00549740\n", k);
            DT_CASE(c, base, 00549740);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s1(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s2(0x922620, 4);
            W32(0x922620, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00549A60\n", k);
            DT_CASE(c, base, 00549A60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922234, 4);
            W32(0x922234, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00549C70\n", k);
            DT_CASE(c, base, 00549C70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep s2(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s3(0x922E0C, 4);
            W32(0x922E0C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00549E00\n", k);
            DT_CASE(c, base, 00549E00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0054F67A\n", k);
            DT_CASE(c, base, 0054F67A);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8E68, 4);
            W32(0x8C8E68, Pick({0u, soup()}));
            Keep g1(0x8C8E74, 4);
            W32(0x8C8E74, Pick({0u, soup()}));
            Keep g2(0x8C8E80, 4);
            W32(0x8C8E80, Pick({0u, soup()}));
            Keep g3(0x8C8E8C, 4);
            W32(0x8C8E8C, Pick({0u, soup()}));
            Keep g4(0x8C8E98, 4);
            W32(0x8C8E98, Pick({0u, soup()}));
            Keep g5(0x8C8EA4, 4);
            W32(0x8C8EA4, Pick({0u, soup()}));
            Keep g6(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00550910\n", k);
            DT_CASE(c, base, 00550910);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8EB0, 4);
            W32(0x8C8EB0, Pick({0u, soup()}));
            Keep g1(0x8C8EBC, 4);
            W32(0x8C8EBC, Pick({0u, soup()}));
            Keep g2(0x8C8EC8, 4);
            W32(0x8C8EC8, Pick({0u, soup()}));
            Keep g3(0x8C8ED4, 4);
            W32(0x8C8ED4, Pick({0u, soup()}));
            Keep g4(0x8CE508, 4);
            W32(0x8CE508, Pick({0u, soup()}));
            Keep g5(0x8CE904, 4);
            W32(0x8CE904, Pick({0u, soup()}));
            Keep g6(0x8CE910, 4);
            W32(0x8CE910, Pick({0u, soup()}));
            Keep g7(0x8CE91C, 4);
            W32(0x8CE91C, Pick({0u, soup()}));
            Keep g8(0x8CE928, 4);
            W32(0x8CE928, Pick({0u, soup()}));
            Keep g9(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00550FD0\n", k);
            DT_CASE(c, base, 00550FD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8E50, 4);
            W32(0x8C8E50, Pick({0u, soup()}));
            Keep g1(0x8C8E5C, 4);
            W32(0x8C8E5C, Pick({0u, soup()}));
            Keep g2(0x8C8F7C, 4);
            W32(0x8C8F7C, Pick({0u, soup()}));
            Keep g3(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00551380\n", k);
            DT_CASE(c, base, 00551380);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8F70, 4);
            W32(0x8C8F70, Pick({0u, soup()}));
            Keep g1(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005514E0\n", k);
            DT_CASE(c, base, 005514E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8F88, 4);
            W32(0x8C8F88, Pick({0u, soup()}));
            Keep g1(0x8C8F94, 4);
            W32(0x8C8F94, Pick({0u, soup()}));
            Keep g2(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00551550\n", k);
            DT_CASE(c, base, 00551550);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8D54, 4);
            W32(0x8C8D54, Pick({0u, soup()}));
            Keep g1(0x8C8D78, 4);
            W32(0x8C8D78, Pick({0u, soup()}));
            Keep g2(0x8C8D90, 4);
            W32(0x8C8D90, Pick({0u, soup()}));
            Keep g3(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00551630\n", k);
            DT_CASE(c, base, 00551630);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8D60, 4);
            W32(0x8C8D60, Pick({0u, soup()}));
            Keep g1(0x8C8D6C, 4);
            W32(0x8C8D6C, Pick({0u, soup()}));
            Keep g2(0x8C8D84, 4);
            W32(0x8C8D84, Pick({0u, soup()}));
            Keep g3(0x8C8D9C, 4);
            W32(0x8C8D9C, Pick({0u, soup()}));
            Keep g4(0x8C8DA8, 4);
            W32(0x8C8DA8, Pick({0u, soup()}));
            Keep g5(0x8C8DB4, 4);
            W32(0x8C8DB4, Pick({0u, soup()}));
            Keep g6(0x8C8DC0, 4);
            W32(0x8C8DC0, Pick({0u, soup()}));
            Keep g7(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00551740\n", k);
            DT_CASE(c, base, 00551740);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8DCC, 4);
            W32(0x8C8DCC, Pick({0u, soup()}));
            Keep g1(0x8C8DD8, 4);
            W32(0x8C8DD8, Pick({0u, soup()}));
            Keep g2(0x8C8DE4, 4);
            W32(0x8C8DE4, Pick({0u, soup()}));
            Keep g3(0x8C8DF0, 4);
            W32(0x8C8DF0, Pick({0u, soup()}));
            Keep g4(0x8C8DFC, 4);
            W32(0x8C8DFC, Pick({0u, soup()}));
            Keep g5(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00551A90\n", k);
            DT_CASE(c, base, 00551A90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8D24, 4);
            W32(0x8C8D24, Pick({0u, soup()}));
            Keep g1(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00551CE0\n", k);
            DT_CASE(c, base, 00551CE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C8E08, 4);
            W32(0x8C8E08, Pick({0u, soup()}));
            Keep g1(0x8C8E14, 4);
            W32(0x8C8E14, Pick({0u, soup()}));
            Keep g2(0x8C8E20, 4);
            W32(0x8C8E20, Pick({0u, soup()}));
            Keep g3(0x8C8E2C, 4);
            W32(0x8C8E2C, Pick({0u, soup()}));
            Keep g4(0x8C8E38, 4);
            W32(0x8C8E38, Pick({0u, soup()}));
            Keep g5(0x8C8E44, 4);
            W32(0x8C8E44, Pick({0u, soup()}));
            Keep g6(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00554090\n", k);
            DT_CASE(c, base, 00554090);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s3(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s4(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s5(0x922620, 4);
            W32(0x922620, kStand);
            Keep s6(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005540E0\n", k);
            DT_CASE(c, base, 005540E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00555E60\n", k);
            DT_CASE(c, base, 00555E60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00558E60\n", k);
            DT_CASE(c, base, 00558E60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0055AB50\n", k);
            DT_CASE(c, base, 0055AB50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0055AFE0\n", k);
            DT_CASE(c, base, 0055AFE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00560490\n", k);
            DT_CASE(c, base, 00560490);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00562230\n", k);
            DT_CASE(c, base, 00562230);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep s2(0x9229EC, 4);
            W32(0x9229EC, kStand);
            Keep s3(0x9229F0, 4);
            W32(0x9229F0, kStand);
            Keep g0(0x921E04, 4);
            W32(0x921E04, Pick({0u, soup()}));
            Keep g1(0x921E08, 4);
            W32(0x921E08, Pick({0u, soup()}));
            Keep g2(0x921E0C, 4);
            W32(0x921E0C, Pick({0u, soup()}));
            Keep g3(0x921E10, 4);
            W32(0x921E10, Pick({0u, soup()}));
            Keep g4(0x921E18, 4);
            W32(0x921E18, Pick({0u, soup()}));
            Keep g5(0x9229D8, 4);
            W32(0x9229D8, Pick({0u, soup()}));
            Keep g6(0x922EE0, 4);
            W32(0x922EE0, Pick({0u, soup()}));
            Keep g7(0x922EE4, 4);
            W32(0x922EE4, Pick({0u, soup()}));
            Keep g8(0x922EEC, 4);
            W32(0x922EEC, Pick({0u, soup()}));
            Keep g9(0x922EF8, 4);
            W32(0x922EF8, Pick({0u, soup()}));
            Keep g10(0x922EFC, 4);
            W32(0x922EFC, Pick({0u, soup()}));
            Keep g11(0x9236DC, 4);
            W32(0x9236DC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00564810\n", k);
            DT_CASE(c, base, 00564810);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00564DB0\n", k);
            DT_CASE(c, base, 00564DB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00564EC0\n", k);
            DT_CASE(c, base, 00564EC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00564FA0\n", k);
            DT_CASE(c, base, 00564FA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00565040\n", k);
            DT_CASE(c, base, 00565040);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005650A0\n", k);
            DT_CASE(c, base, 005650A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00565120\n", k);
            DT_CASE(c, base, 00565120);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005651D0\n", k);
            DT_CASE(c, base, 005651D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00565230\n", k);
            DT_CASE(c, base, 00565230);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005658D0\n", k);
            DT_CASE(c, base, 005658D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 005659E0\n", k);
            DT_CASE(c, base, 005659E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00565AA0\n", k);
            DT_CASE(c, base, 00565AA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00565B50\n", k);
            DT_CASE(c, base, 00565B50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00565C10\n", k);
            DT_CASE(c, base, 00565C10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00565D30\n", k);
            DT_CASE(c, base, 00565D30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00565DD0\n", k);
            DT_CASE(c, base, 00565DD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00565DEB\n", k);
            DT_CASE(c, base, 00565DEB);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00565E60\n", k);
            DT_CASE(c, base, 00565E60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00566C80\n", k);
            DT_CASE(c, base, 00566C80);
        }
    }
}
