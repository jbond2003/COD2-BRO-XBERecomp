// made-up cases for the functions of agent 2, round 24 (src/decomp/script/*_a2_r24.cpp): soup frames (ecx a pointer
// into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function (+4)
// pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes kept and set to soup blocks. The stand-ins answer 0 or a soup block (dt::g_seq).

DT_FN(00605AE0) DT_FN(00606620) DT_FN(00606840) DT_FN(006068A0) DT_FN(00606FF0) DT_FN(006070B0) DT_FN(00607600)
DT_FN(00607690) DT_FN(00607DD0) DT_FN(00607E50) DT_FN(00607ED0) DT_FN(00607F50) DT_FN(00607FD0) DT_FN(00608050)
DT_FN(006080D0) DT_FN(00608150) DT_FN(00608570) DT_FN(006088A0) DT_FN(00608940) DT_FN(00608A40) DT_FN(00608A60)
DT_FN(00608BA0) DT_FN(00608BD0) DT_FN(00608C10) DT_FN(00608CF0) DT_FN(00608D40) DT_FN(006096B0) DT_FN(00609CD0)
DT_FN(00609E80) DT_FN(0060A010) DT_FN(0060B710) DT_FN(0060B760) DT_FN(0060C5B0) DT_FN(0060D210) DT_FN(0060D4F0)
DT_FN(0060D760) DT_FN(0060F3B0) DT_FN(006106D0) DT_FN(00611510) DT_FN(006115C0) DT_FN(00611670) DT_FN(00611B70)
DT_FN(00611C50) DT_FN(00612000) DT_FN(006120D0) DT_FN(00612390) DT_FN(00613110) DT_FN(006145B0) DT_FN(00618F70)
DT_FN(0061BD7D) DT_FN(0061CFA0) DT_FN(0061EBC0) DT_FN(0061F413) DT_FN(0061F600) DT_FN(0061F8C0) DT_FN(0061F93D)
DT_FN(00620090) DT_FN(00620660) DT_FN(006206DD) DT_FN(00620EA0) DT_FN(00621460) DT_FN(00621B80) DT_FN(00622CC0)
DT_FN(00622D3D) DT_FN(00622E20) DT_FN(006253C0) DT_FN(00625550) DT_FN(006261B0) DT_FN(00626310) DT_FN(006263DA)
DT_FN(006266A0) DT_FN(00626B90) DT_FN(00626FE0) DT_FN(00627A50) DT_FN(0062E0E0) DT_FN(00632A70) DT_FN(00632BA0)
DT_FN(00632D60) DT_FN(00633130) DT_FN(00633830) DT_FN(00636DF0) DT_FN(006410B0) DT_FN(00641320) DT_FN(006423B0)
DT_FN(00642B90) DT_FN(00643240) DT_FN(00643BB0) DT_FN(00643D30) DT_FN(00644400) DT_FN(00644640) DT_FN(0064B1F0)
DT_FN(0064ED50) DT_FN(006515A0) DT_FN(00651F00) DT_FN(00652180) DT_FN(00652AE0) DT_FN(006530D0) DT_FN(006532E0)
DT_FN(0065A030) DT_FN(0065C520) DT_FN(0065F540) DT_FN(0065FC30) DT_FN(0065FCB0) DT_FN(0065FD30) DT_FN(0065FDD0)
DT_FN(0065FE50) DT_FN(0065FED0) DT_FN(0065FF70) DT_FN(0065FF90) DT_FN(0065FFC0) DT_FN(00660040) DT_FN(00660065)
DT_FN(00660510) DT_FN(00660590) DT_FN(00660780) DT_FN(006607F0) DT_FN(00660860) DT_FN(00660AB0) DT_FN(00660B50)
DT_FN(00660BC0) DT_FN(00660C50) DT_FN(00660C6D) DT_FN(00660CA0) DT_FN(00660DE0) DT_FN(00660E50) DT_FN(00660F00)
DT_FN(00661D60)

DT_SUITE(a2_r24) {
    using namespace dt;
    g_rng = 0xA2240024ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x922444, 4);
            W32(0x922444, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00605AE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00606620);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00606840);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x922290, 4);
            W32(0x922290, kStand);
            Keep s2(0x9227A4, 4);
            W32(0x9227A4, kStand);
            Keep s3(0x9227B8, 4);
            W32(0x9227B8, kStand);
            Keep g0(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006068A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922220, 4);
            W32(0x922220, kStand);
            Keep s1(0x9224D8, 4);
            W32(0x9224D8, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00606FF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922220, 4);
            W32(0x922220, kStand);
            Keep s1(0x9224D0, 4);
            W32(0x9224D0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006070B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9227E0, 4);
            W32(0x9227E0, kStand);
            Keep s1(0x922860, 4);
            W32(0x922860, kStand);
            Keep g0(0x921F18, 4);
            W32(0x921F18, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00607600);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9227D0, 4);
            W32(0x9227D0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00607690);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00607DD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00607E50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00607ED0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00607F50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00607FD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00608050);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006080D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922320, 4);
            W32(0x922320, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00608150);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00608570);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x922618, 4);
            W32(0x922618, kStand);
            Keep g0(0x921F18, 4);
            W32(0x921F18, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006088A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00608940);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922C8C, 4);
            W32(0x922C8C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00608A40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9227C4, 4);
            W32(0x9227C4, kStand);
            Keep s1(0x9227E0, 4);
            W32(0x9227E0, kStand);
            Keep g0(0x921F18, 4);
            W32(0x921F18, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00608A60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00608BA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922230, 4);
            W32(0x922230, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00608BD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x9224FC, 4);
            W32(0x9224FC, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            Keep g1(0x921F18, 4);
            W32(0x921F18, soup());
            Keep g2(0x922E88, 4);
            W32(0x922E88, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00608C10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00608CF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9224A8, 4);
            W32(0x9224A8, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00608D40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CA07C, 4);
            W32(0x8CA07C, soup());
            Keep g1(0x8CA088, 4);
            W32(0x8CA088, soup());
            Keep g2(0x8CA094, 4);
            W32(0x8CA094, soup());
            Keep g3(0x8CA0A0, 4);
            W32(0x8CA0A0, soup());
            Keep g4(0x8CA0AC, 4);
            W32(0x8CA0AC, soup());
            Keep g5(0x8CA0B8, 4);
            W32(0x8CA0B8, soup());
            Keep g6(0x8CA0C4, 4);
            W32(0x8CA0C4, soup());
            Keep g7(0x8CA0D0, 4);
            W32(0x8CA0D0, soup());
            Keep g8(0x8CA0DC, 4);
            W32(0x8CA0DC, soup());
            Keep g9(0x8CA0E8, 4);
            W32(0x8CA0E8, soup());
            Keep g10(0x8CA0F4, 4);
            W32(0x8CA0F4, soup());
            Keep g11(0x8CA100, 4);
            W32(0x8CA100, soup());
            Keep g12(0x8CA10C, 4);
            W32(0x8CA10C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006096B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CA118, 4);
            W32(0x8CA118, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00609CD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CA118, 4);
            W32(0x8CA118, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00609E80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922160, 4);
            W32(0x922160, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0060A010);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0060B710);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922D0C, 4);
            W32(0x922D0C, kStand);
            Keep s1(0x922D24, 4);
            W32(0x922D24, kStand);
            Keep s2(0x922DF4, 4);
            W32(0x922DF4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0060B760);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922530, 4);
            W32(0x922530, kStand);
            Keep s2(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s3(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0060C5B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221EC, 4);
            W32(0x9221EC, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0060D210);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922794, 4);
            W32(0x922794, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0060D4F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep s3(0x922794, 4);
            W32(0x922794, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s6(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0060D760);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922794, 4);
            W32(0x922794, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0060F3B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922794, 4);
            W32(0x922794, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006106D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00611510);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006115C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922414, 4);
            W32(0x922414, kStand);
            Keep g0(0x922E84, 4);
            W32(0x922E84, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00611670);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s3(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00611B70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s3(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00611C50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92291C, 4);
            W32(0x92291C, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00612000);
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
            DT_CASE(c, base, 006120D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00612390);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00613110);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006145B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00618F70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922688, 4);
            W32(0x922688, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0061BD7D);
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
            Keep s4(0x9227B0, 4);
            W32(0x9227B0, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0061CFA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x9222E4, 4);
            W32(0x9222E4, kStand);
            Keep s4(0x922618, 4);
            W32(0x922618, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0061EBC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s2(0x92255C, 4);
            W32(0x92255C, kStand);
            Keep s3(0x922688, 4);
            W32(0x922688, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0061F413);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0061F600);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s2(0x922730, 4);
            W32(0x922730, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0061F8C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922730, 4);
            W32(0x922730, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0061F93D);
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
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00620090);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s1(0x922558, 4);
            W32(0x922558, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922B90, 4);
            W32(0x922B90, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00620660);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922558, 4);
            W32(0x922558, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s2(0x922B90, 4);
            W32(0x922B90, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006206DD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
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
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00620EA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s4(0x922794, 4);
            W32(0x922794, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00621460);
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
            DT_CASE(c, base, 00621B80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s1(0x922558, 4);
            W32(0x922558, kStand);
            Keep s2(0x922B90, 4);
            W32(0x922B90, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00622CC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922558, 4);
            W32(0x922558, kStand);
            Keep s1(0x922B90, 4);
            W32(0x922B90, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00622D3D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00622E20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006253C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00625550);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006261B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x92268C, 4);
            W32(0x92268C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00626310);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922D10, 4);
            W32(0x922D10, kStand);
            Keep s2(0x922D14, 4);
            W32(0x922D14, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006263DA);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922C8C, 4);
            W32(0x922C8C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006266A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00626B90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922E84, 4);
            W32(0x922E84, soup());
            Keep g1(0x922EA0, 4);
            W32(0x922EA0, soup());
            Keep g2(0x922EA4, 4);
            W32(0x922EA4, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00626FE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922494, 4);
            W32(0x922494, kStand);
            Keep s1(0x9224AC, 4);
            W32(0x9224AC, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00627A50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9228C0, 4);
            W32(0x9228C0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0062E0E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00632A70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00632BA0);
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
            DT_CASE(c, base, 00632D60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00633130);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922EAC, 4);
            W32(0x922EAC, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00633830);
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
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00636DF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006410B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00641320);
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
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006423B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00642B90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00643240);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00643BB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00643D30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00644400);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00644640);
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
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0064B1F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0064ED50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C9E90, 4);
            W32(0x8C9E90, soup());
            Keep g1(0x8C9E9C, 4);
            W32(0x8C9E9C, soup());
            Keep g2(0x8C9EA8, 4);
            W32(0x8C9EA8, soup());
            Keep g3(0x8C9EB4, 4);
            W32(0x8C9EB4, soup());
            Keep g4(0x8C9EC0, 4);
            W32(0x8C9EC0, soup());
            Keep g5(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006515A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C9E48, 4);
            W32(0x8C9E48, soup());
            Keep g1(0x8C9E54, 4);
            W32(0x8C9E54, soup());
            Keep g2(0x8C9E60, 4);
            W32(0x8C9E60, soup());
            Keep g3(0x8C9E6C, 4);
            W32(0x8C9E6C, soup());
            Keep g4(0x8C9E78, 4);
            W32(0x8C9E78, soup());
            Keep g5(0x8C9E84, 4);
            W32(0x8C9E84, soup());
            Keep g6(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00651F00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8C9DB8, 4);
            W32(0x8C9DB8, soup());
            Keep g1(0x8C9DC4, 4);
            W32(0x8C9DC4, soup());
            Keep g2(0x8C9DD0, 4);
            W32(0x8C9DD0, soup());
            Keep g3(0x8C9DDC, 4);
            W32(0x8C9DDC, soup());
            Keep g4(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00652180);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CA190, 4);
            W32(0x8CA190, soup());
            Keep g1(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00652AE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CA1A8, 4);
            W32(0x8CA1A8, soup());
            Keep g1(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006530D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CA124, 4);
            W32(0x8CA124, soup());
            Keep g1(0x8CA130, 4);
            W32(0x8CA130, soup());
            Keep g2(0x8CA13C, 4);
            W32(0x8CA13C, soup());
            Keep g3(0x8CA148, 4);
            W32(0x8CA148, soup());
            Keep g4(0x8CA154, 4);
            W32(0x8CA154, soup());
            Keep g5(0x8CA160, 4);
            W32(0x8CA160, soup());
            Keep g6(0x8CA16C, 4);
            W32(0x8CA16C, soup());
            Keep g7(0x8CA178, 4);
            W32(0x8CA178, soup());
            Keep g8(0x8CA184, 4);
            W32(0x8CA184, soup());
            Keep g9(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006532E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0065A030);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922324, 4);
            W32(0x922324, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0065C520);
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
            Keep g0(0x921F04, 4);
            W32(0x921F04, soup());
            Keep g1(0x921F08, 4);
            W32(0x921F08, soup());
            Keep g2(0x921F0C, 4);
            W32(0x921F0C, soup());
            Keep g3(0x921F10, 4);
            W32(0x921F10, soup());
            Keep g4(0x921F18, 4);
            W32(0x921F18, soup());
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
            DT_CASE(c, base, 0065F540);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0065FC30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0065FCB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0065FD30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0065FDD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0065FE50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0065FED0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0065FF70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0065FF90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0065FFC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00660040);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00660065);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00660510);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92214C, 4);
            W32(0x92214C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00660590);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00660780);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006607F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00660860);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00660AB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00660B50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00660BC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00660C50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00660C6D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00660CA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00660DE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00660E50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00660F00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922EC0, 4);
            W32(0x922EC0, soup());
            Keep g1(0x922ED0, 4);
            W32(0x922ED0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00661D60);
        }
    }
}
