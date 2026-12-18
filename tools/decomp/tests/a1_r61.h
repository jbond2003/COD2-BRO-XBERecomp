// made-up cases for the functions of agent 1, round 61 (src/decomp/script/*_a1_r61.cpp): soup frames (ecx a
// pointer into the soup), with every script interface slot the function calls (0x922xxx) kept and pointed at a
// stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it reads or writes
// kept and set to 0 or a soup block. The stand-ins answer 0, 1 or a soup block (dt::g_seq); every run ends at the
// 36th stand-in call at the latest (dt::g_end_after), so a loop that calls out ends.

DT_FN(0041ADB0) DT_FN(0041B650) DT_FN(0041BA00) DT_FN(0041EAC0) DT_FN(004217B0) DT_FN(00422250) DT_FN(00422490)
DT_FN(00425510) DT_FN(004273D0) DT_FN(00429C20) DT_FN(0042C19D) DT_FN(0042C220) DT_FN(0042C2D0) DT_FN(0042C6D0)
DT_FN(0042D1A0) DT_FN(0042EC30) DT_FN(00430170) DT_FN(004309B0) DT_FN(00431230) DT_FN(00431600) DT_FN(00431720)
DT_FN(00432010) DT_FN(00432960) DT_FN(00432DA0) DT_FN(0043D3A0) DT_FN(0043D730) DT_FN(0043FBD0) DT_FN(00446530)
DT_FN(00448880) DT_FN(0044CFB0) DT_FN(0044D100) DT_FN(0044D145) DT_FN(0044EDF0) DT_FN(0044F1E0) DT_FN(0044F690)
DT_FN(0044FA80) DT_FN(0044FC20) DT_FN(00457FD0) DT_FN(004588D0) DT_FN(0045A34D) DT_FN(0045BD50) DT_FN(0045C2E0)
DT_FN(0045C38D) DT_FN(0045C4A0) DT_FN(0045C620) DT_FN(0045CAD0) DT_FN(0045CDE0) DT_FN(0045D428) DT_FN(0045D480)
DT_FN(0045D5F0) DT_FN(0045D710) DT_FN(0045E450) DT_FN(0045E48D) DT_FN(0045E6D0) DT_FN(0045E70D) DT_FN(0045EAAE)
DT_FN(0045ECC0) DT_FN(0045EE31) DT_FN(0045EE3D) DT_FN(0045F329) DT_FN(0045F3E0) DT_FN(0045F400) DT_FN(0045F403)
DT_FN(0045F445) DT_FN(0045F650) DT_FN(0045F71C) DT_FN(00460360) DT_FN(00460400) DT_FN(00460650) DT_FN(00465920)
DT_FN(00466570) DT_FN(00466A20) DT_FN(00466C40) DT_FN(004670D0) DT_FN(00469BB0) DT_FN(00469FC0) DT_FN(0046A0E0)
DT_FN(0046A6A0) DT_FN(0046B350) DT_FN(0046B470) DT_FN(0046B530) DT_FN(0046B610) DT_FN(0046B740) DT_FN(0046B820)
DT_FN(0046B8E0) DT_FN(0046BE50) DT_FN(00471170) DT_FN(00471CF0) DT_FN(00472CA0) DT_FN(00473870) DT_FN(00474980)
DT_FN(00474E50) DT_FN(00475010) DT_FN(004750E0) DT_FN(00475640) DT_FN(004756ED) DT_FN(00475810) DT_FN(004758BD)
DT_FN(00475A88) DT_FN(00475DB0) DT_FN(00475DCA) DT_FN(00478440) DT_FN(004784DD) DT_FN(00478A50) DT_FN(00479410)
DT_FN(004794AD) DT_FN(004796D0) DT_FN(0047972D) DT_FN(0047A150) DT_FN(0047A550) DT_FN(0047ACE0) DT_FN(0047CCC0)
DT_FN(0047CCFD) DT_FN(0047CDE0) DT_FN(0047DC90) DT_FN(0047DDC0) DT_FN(004806C0) DT_FN(0048075A) DT_FN(004809A0)
DT_FN(00481B5D) DT_FN(00484F90) DT_FN(00485080) DT_FN(0048508D) DT_FN(00485140) DT_FN(00489100) DT_FN(004891D0)
DT_FN(0048AB10) DT_FN(0048AC00) DT_FN(0048E100) DT_FN(0048E230) DT_FN(00495F10) DT_FN(00496290) DT_FN(004A3050)
DT_FN(004A92CD) DT_FN(004AF640) DT_FN(004B0410) DT_FN(004B0F70) DT_FN(004B1040) DT_FN(004B13E0) DT_FN(004B1AD0)

DT_SUITE(a1_r61) {
    using namespace dt;
    g_rng = 0xA1610061ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    (void)kStand;
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C5800, 4);
            W32(0x8C5800, Pick({0u, soup()}));
            Keep g1(0x8C580C, 4);
            W32(0x8C580C, Pick({0u, soup()}));
            Keep g2(0x8C5818, 4);
            W32(0x8C5818, Pick({0u, soup()}));
            Keep g3(0x8C5824, 4);
            W32(0x8C5824, Pick({0u, soup()}));
            Keep g4(0x8C5830, 4);
            W32(0x8C5830, Pick({0u, soup()}));
            Keep g5(0x8C583C, 4);
            W32(0x8C583C, Pick({0u, soup()}));
            Keep g6(0x8C5848, 4);
            W32(0x8C5848, Pick({0u, soup()}));
            Keep g7(0x8C5854, 4);
            W32(0x8C5854, Pick({0u, soup()}));
            Keep g8(0x8C5860, 4);
            W32(0x8C5860, Pick({0u, soup()}));
            Keep g9(0x8C586C, 4);
            W32(0x8C586C, Pick({0u, soup()}));
            Keep g10(0x8C5878, 4);
            W32(0x8C5878, Pick({0u, soup()}));
            Keep g11(0x8C5884, 4);
            W32(0x8C5884, Pick({0u, soup()}));
            Keep g12(0x8C5890, 4);
            W32(0x8C5890, Pick({0u, soup()}));
            Keep g13(0x8C589C, 4);
            W32(0x8C589C, Pick({0u, soup()}));
            Keep g14(0x8C58A8, 4);
            W32(0x8C58A8, Pick({0u, soup()}));
            Keep g15(0x8C58B4, 4);
            W32(0x8C58B4, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0041ADB0\n", k);
            DT_CASE(c, base, 0041ADB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C5AC4, 4);
            W32(0x8C5AC4, Pick({0u, soup()}));
            Keep g1(0x8C5AD0, 4);
            W32(0x8C5AD0, Pick({0u, soup()}));
            Keep g2(0x8C5ADC, 4);
            W32(0x8C5ADC, Pick({0u, soup()}));
            Keep g3(0x8C5AE8, 4);
            W32(0x8C5AE8, Pick({0u, soup()}));
            Keep g4(0x8C5AF4, 4);
            W32(0x8C5AF4, Pick({0u, soup()}));
            Keep g5(0x8C5B00, 4);
            W32(0x8C5B00, Pick({0u, soup()}));
            Keep g6(0x8C5B0C, 4);
            W32(0x8C5B0C, Pick({0u, soup()}));
            Keep g7(0x8C5B18, 4);
            W32(0x8C5B18, Pick({0u, soup()}));
            Keep g8(0x8C5B24, 4);
            W32(0x8C5B24, Pick({0u, soup()}));
            Keep g9(0x8C5B30, 4);
            W32(0x8C5B30, Pick({0u, soup()}));
            Keep g10(0x8C5B3C, 4);
            W32(0x8C5B3C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0041B650\n", k);
            DT_CASE(c, base, 0041B650);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0041BA00\n", k);
            DT_CASE(c, base, 0041BA00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922230, 4);
            W32(0x922230, kStand);
            Keep s1(0x922BA0, 4);
            W32(0x922BA0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0041EAC0\n", k);
            DT_CASE(c, base, 0041EAC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922E30, 4);
            W32(0x922E30, kStand);
            Keep s1(0x922E34, 4);
            W32(0x922E34, kStand);
            Keep s2(0x922E38, 4);
            W32(0x922E38, kStand);
            Keep s3(0x922E3C, 4);
            W32(0x922E3C, kStand);
            Keep s4(0x922E40, 4);
            W32(0x922E40, kStand);
            Keep s5(0x922E44, 4);
            W32(0x922E44, kStand);
            Keep s6(0x922E48, 4);
            W32(0x922E48, kStand);
            Keep s7(0x922E4C, 4);
            W32(0x922E4C, kStand);
            Keep s8(0x922E50, 4);
            W32(0x922E50, kStand);
            Keep s9(0x922E54, 4);
            W32(0x922E54, kStand);
            Keep s10(0x922E58, 4);
            W32(0x922E58, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004217B0\n", k);
            DT_CASE(c, base, 004217B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00422250\n", k);
            DT_CASE(c, base, 00422250);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00422490\n", k);
            DT_CASE(c, base, 00422490);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922268, 4);
            W32(0x922268, kStand);
            Keep s1(0x9222DC, 4);
            W32(0x9222DC, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00425510\n", k);
            DT_CASE(c, base, 00425510);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s2(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922DC0, 4);
            W32(0x922DC0, kStand);
            Keep g0(0x8C58C0, 4);
            W32(0x8C58C0, Pick({0u, soup()}));
            Keep g1(0x8C5A58, 4);
            W32(0x8C5A58, Pick({0u, soup()}));
            Keep g2(0x8C5AAC, 4);
            W32(0x8C5AAC, Pick({0u, soup()}));
            Keep g3(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004273D0\n", k);
            DT_CASE(c, base, 004273D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922220, 4);
            W32(0x922220, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00429C20\n", k);
            DT_CASE(c, base, 00429C20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0042C19D\n", k);
            DT_CASE(c, base, 0042C19D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0042C220\n", k);
            DT_CASE(c, base, 0042C220);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0042C2D0\n", k);
            DT_CASE(c, base, 0042C2D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0042C6D0\n", k);
            DT_CASE(c, base, 0042C6D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0042D1A0\n", k);
            DT_CASE(c, base, 0042D1A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { auto mk = [&](uint32_t n) { const uint32_t o = soup(); W32(o, soup()); W32(o + 4, n); W32(o + 8, n); return o; }; W32(c.esp + 4, mk(Rand() % 8)); W32(c.esp + 8, mk(Rand() % 8)); g_seq.clear(); for (int i = 0; i < 32; i++) g_seq.push_back(Rand() % 10); }
            std::fprintf(stderr, "case %d 0042EC30\n", k);
            DT_CASE(c, base, 0042EC30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92221C, 4);
            W32(0x92221C, kStand);
            Keep s1(0x922220, 4);
            W32(0x922220, kStand);
            Keep s2(0x922518, 4);
            W32(0x922518, kStand);
            Keep s3(0x922520, 4);
            W32(0x922520, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00430170\n", k);
            DT_CASE(c, base, 00430170);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922230, 4);
            W32(0x922230, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004309B0\n", k);
            DT_CASE(c, base, 004309B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922284, 4);
            W32(0x922284, kStand);
            Keep s1(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00431230\n", k);
            DT_CASE(c, base, 00431230);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x922618, 4);
            W32(0x922618, kStand);
            Keep s2(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00431600\n", k);
            DT_CASE(c, base, 00431600);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { auto mk = [&](uint32_t n) { const uint32_t o = soup(); W32(o, soup()); W32(o + 4, n); W32(o + 8, n); return o; }; W32(c.esp + 4, mk(Rand() % 8)); W32(c.esp + 8, mk(Rand() % 8)); g_seq.clear(); for (int i = 0; i < 32; i++) g_seq.push_back(Rand() % 10); }
            std::fprintf(stderr, "case %d 00431720\n", k);
            DT_CASE(c, base, 00431720);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s1(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s2(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            Keep g1(0x921CD0, 4);
            W32(0x921CD0, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00432010\n", k);
            DT_CASE(c, base, 00432010);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9224A0, 4);
            W32(0x9224A0, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00432960\n", k);
            DT_CASE(c, base, 00432960);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00432DA0\n", k);
            DT_CASE(c, base, 00432DA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0043D3A0\n", k);
            DT_CASE(c, base, 0043D3A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922548, 4);
            W32(0x922548, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0043D730\n", k);
            DT_CASE(c, base, 0043D730);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0043FBD0\n", k);
            DT_CASE(c, base, 0043FBD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00446530\n", k);
            DT_CASE(c, base, 00446530);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00448880\n", k);
            DT_CASE(c, base, 00448880);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s4(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0044CFB0\n", k);
            DT_CASE(c, base, 0044CFB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922548, 4);
            W32(0x922548, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0044D100\n", k);
            DT_CASE(c, base, 0044D100);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x922348, 4);
            W32(0x922348, kStand);
            Keep s3(0x9224D0, 4);
            W32(0x9224D0, kStand);
            Keep s4(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s5(0x922548, 4);
            W32(0x922548, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s7(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0044D145\n", k);
            DT_CASE(c, base, 0044D145);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0044EDF0\n", k);
            DT_CASE(c, base, 0044EDF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0044F1E0\n", k);
            DT_CASE(c, base, 0044F1E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C5848, 4);
            W32(0x8C5848, Pick({0u, soup()}));
            Keep g1(0x8C5854, 4);
            W32(0x8C5854, Pick({0u, soup()}));
            Keep g2(0x8C5860, 4);
            W32(0x8C5860, Pick({0u, soup()}));
            Keep g3(0x8C586C, 4);
            W32(0x8C586C, Pick({0u, soup()}));
            Keep g4(0x8C5878, 4);
            W32(0x8C5878, Pick({0u, soup()}));
            Keep g5(0x8C5884, 4);
            W32(0x8C5884, Pick({0u, soup()}));
            Keep g6(0x8C5890, 4);
            W32(0x8C5890, Pick({0u, soup()}));
            Keep g7(0x8C589C, 4);
            W32(0x8C589C, Pick({0u, soup()}));
            Keep g8(0x8C58A8, 4);
            W32(0x8C58A8, Pick({0u, soup()}));
            Keep g9(0x8C58B4, 4);
            W32(0x8C58B4, Pick({0u, soup()}));
            Keep g10(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0044F690\n", k);
            DT_CASE(c, base, 0044F690);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C5860, 4);
            W32(0x8C5860, Pick({0u, soup()}));
            Keep g1(0x8C586C, 4);
            W32(0x8C586C, Pick({0u, soup()}));
            Keep g2(0x8C5878, 4);
            W32(0x8C5878, Pick({0u, soup()}));
            Keep g3(0x8C5884, 4);
            W32(0x8C5884, Pick({0u, soup()}));
            Keep g4(0x8C5890, 4);
            W32(0x8C5890, Pick({0u, soup()}));
            Keep g5(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0044FA80\n", k);
            DT_CASE(c, base, 0044FA80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C5A1C, 4);
            W32(0x8C5A1C, Pick({0u, soup()}));
            Keep g1(0x8C5A28, 4);
            W32(0x8C5A28, Pick({0u, soup()}));
            Keep g2(0x8C5A34, 4);
            W32(0x8C5A34, Pick({0u, soup()}));
            Keep g3(0x8C5A40, 4);
            W32(0x8C5A40, Pick({0u, soup()}));
            Keep g4(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0044FC20\n", k);
            DT_CASE(c, base, 0044FC20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922324, 4);
            W32(0x922324, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00457FD0\n", k);
            DT_CASE(c, base, 00457FD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x922164, 4);
            W32(0x922164, Pick({0u, soup()}));
            Keep g1(0x922E70, 4);
            W32(0x922E70, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { const uint32_t t = g_soup + 0x3F00; for (uint32_t o = 0; o < 0xA0; o += 4) W32(t + o, kStand); W32(c.esp + 8, t); }
            std::fprintf(stderr, "case %d 004588D0\n", k);
            DT_CASE(c, base, 004588D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            c.ecx = soup(); c.esi = c.ecx + 8 * (Rand() % 20 + 1);
            std::fprintf(stderr, "case %d 0045A34D\n", k);
            DT_CASE(c, base, 0045A34D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { const uint32_t o = soup(), v = g_soup + 0x3F00; for (uint32_t i = 0; i < 0x20; i += 4) W32(v + i, kStand); W32(o, v); W32(c.esp + 4, o); g_seq = {Pick({0u, 1u, 2u}), Pick({0u, 1u, 2u})}; }
            std::fprintf(stderr, "case %d 0045BD50\n", k);
            DT_CASE(c, base, 0045BD50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { const uint32_t o = soup(), cap = Rand() % 12; W32(o, soup()); W32(o + 4, cap); W32(o + 8, Rand() % (cap + 1)); c.ecx = o; W32(c.esp + 4, Rand() % 16); W32(c.esp + 8, Rand() % 16); g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup()); }
            std::fprintf(stderr, "case %d 0045C2E0\n", k);
            DT_CASE(c, base, 0045C2E0);
        }
        if (k < 0)
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045C38D\n", k);
            DT_CASE(c, base, 0045C38D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { const uint32_t o = soup(), cap = Rand() % 12; W32(o, soup()); W32(o + 4, cap); W32(o + 8, Rand() % (cap + 1)); c.ecx = o; W32(c.esp + 4, Rand() % 16); W32(c.esp + 8, Rand() % 16); g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup()); }
            std::fprintf(stderr, "case %d 0045C4A0\n", k);
            DT_CASE(c, base, 0045C4A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { const uint32_t o = soup(), cap = Rand() % 12; W32(o, soup()); W32(o + 4, cap); W32(o + 8, Rand() % (cap + 1)); c.ecx = o; W32(c.esp + 4, Rand() % 16); W32(c.esp + 8, Rand() % 16); g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup()); }
            std::fprintf(stderr, "case %d 0045C620\n", k);
            DT_CASE(c, base, 0045C620);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { const uint32_t o = soup(), cap = Rand() % 12; W32(o, soup()); W32(o + 4, cap); W32(o + 8, Rand() % (cap + 1)); c.ecx = o; W32(c.esp + 4, Rand() % 16); W32(c.esp + 8, Rand() % 16); g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup()); }
            std::fprintf(stderr, "case %d 0045CAD0\n", k);
            DT_CASE(c, base, 0045CAD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { const uint32_t o = soup(), cap = Rand() % 12; W32(o, soup()); W32(o + 4, cap); W32(o + 8, Rand() % (cap + 1)); c.ecx = o; W32(c.esp + 4, Rand() % 16); W32(c.esp + 8, Rand() % 16); g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup()); }
            std::fprintf(stderr, "case %d 0045CDE0\n", k);
            DT_CASE(c, base, 0045CDE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045D428\n", k);
            DT_CASE(c, base, 0045D428);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { const uint32_t o = soup(), cap = Rand() % 12; W32(o, soup()); W32(o + 4, cap); W32(o + 8, Rand() % (cap + 1)); c.ecx = o; W32(c.esp + 4, Rand() % 16); W32(c.esp + 8, Rand() % 16); g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup()); }
            std::fprintf(stderr, "case %d 0045D480\n", k);
            DT_CASE(c, base, 0045D480);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { const uint32_t o = soup(), cap = Rand() % 12; W32(o, soup()); W32(o + 4, cap); W32(o + 8, Rand() % (cap + 1)); c.ecx = o; W32(c.esp + 4, Rand() % 16); W32(c.esp + 8, Rand() % 16); g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup()); }
            std::fprintf(stderr, "case %d 0045D5F0\n", k);
            DT_CASE(c, base, 0045D5F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045D710\n", k);
            DT_CASE(c, base, 0045D710);
        }
        if (k < 0)
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045E450\n", k);
            DT_CASE(c, base, 0045E450);
        }
        if (k < 0)
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045E48D\n", k);
            DT_CASE(c, base, 0045E48D);
        }
        if (k < 0)
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045E6D0\n", k);
            DT_CASE(c, base, 0045E6D0);
        }
        if (k < 0)
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045E70D\n", k);
            DT_CASE(c, base, 0045E70D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045EAAE\n", k);
            DT_CASE(c, base, 0045EAAE);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045ECC0\n", k);
            DT_CASE(c, base, 0045ECC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045EE31\n", k);
            DT_CASE(c, base, 0045EE31);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045EE3D\n", k);
            DT_CASE(c, base, 0045EE3D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045F329\n", k);
            DT_CASE(c, base, 0045F329);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045F3E0\n", k);
            DT_CASE(c, base, 0045F3E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045F400\n", k);
            DT_CASE(c, base, 0045F400);
        }
        if (k < 0)
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045F403\n", k);
            DT_CASE(c, base, 0045F403);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045F445\n", k);
            DT_CASE(c, base, 0045F445);
        }
        if (k < 0)
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045F650\n", k);
            DT_CASE(c, base, 0045F650);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0045F71C\n", k);
            DT_CASE(c, base, 0045F71C);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00460360\n", k);
            DT_CASE(c, base, 00460360);
        }
        if (k < 0)
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00460400\n", k);
            DT_CASE(c, base, 00460400);
        }
        if (k < 0)
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00460650\n", k);
            DT_CASE(c, base, 00460650);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00465920\n", k);
            DT_CASE(c, base, 00465920);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x922558, 4);
            W32(0x922558, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00466570\n", k);
            DT_CASE(c, base, 00466570);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00466A20\n", k);
            DT_CASE(c, base, 00466A20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92227C, 4);
            W32(0x92227C, kStand);
            Keep s1(0x922280, 4);
            W32(0x922280, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00466C40\n", k);
            DT_CASE(c, base, 00466C40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x922290, 4);
            W32(0x922290, kStand);
            Keep s2(0x9227A4, 4);
            W32(0x9227A4, kStand);
            Keep s3(0x9227B8, 4);
            W32(0x9227B8, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004670D0\n", k);
            DT_CASE(c, base, 004670D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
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
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00469BB0\n", k);
            DT_CASE(c, base, 00469BB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00469FC0\n", k);
            DT_CASE(c, base, 00469FC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046A0E0\n", k);
            DT_CASE(c, base, 0046A0E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9222EC, 4);
            W32(0x9222EC, kStand);
            Keep s2(0x922494, 4);
            W32(0x922494, kStand);
            Keep s3(0x922A14, 4);
            W32(0x922A14, kStand);
            Keep s4(0x922A18, 4);
            W32(0x922A18, kStand);
            Keep s5(0x922A1C, 4);
            W32(0x922A1C, kStand);
            Keep s6(0x922A20, 4);
            W32(0x922A20, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046A6A0\n", k);
            DT_CASE(c, base, 0046A6A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046B350\n", k);
            DT_CASE(c, base, 0046B350);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046B470\n", k);
            DT_CASE(c, base, 0046B470);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922568, 4);
            W32(0x922568, kStand);
            Keep s1(0x922574, 4);
            W32(0x922574, kStand);
            Keep s2(0x922794, 4);
            W32(0x922794, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046B530\n", k);
            DT_CASE(c, base, 0046B530);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922564, 4);
            W32(0x922564, kStand);
            Keep s1(0x922570, 4);
            W32(0x922570, kStand);
            Keep s2(0x922794, 4);
            W32(0x922794, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046B610\n", k);
            DT_CASE(c, base, 0046B610);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046B740\n", k);
            DT_CASE(c, base, 0046B740);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C6238, 4);
            W32(0x8C6238, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046B820\n", k);
            DT_CASE(c, base, 0046B820);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046B8E0\n", k);
            DT_CASE(c, base, 0046B8E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s1(0x922548, 4);
            W32(0x922548, kStand);
            Keep s2(0x922560, 4);
            W32(0x922560, kStand);
            Keep s3(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s4(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046BE50\n", k);
            DT_CASE(c, base, 0046BE50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep g0(0x8C6268, 4);
            W32(0x8C6268, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00471170\n", k);
            DT_CASE(c, base, 00471170);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922444, 4);
            W32(0x922444, kStand);
            Keep s3(0x9227A8, 4);
            W32(0x9227A8, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921D1C, 4);
            W32(0x921D1C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00471CF0\n", k);
            DT_CASE(c, base, 00471CF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00472CA0\n", k);
            DT_CASE(c, base, 00472CA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00473870\n", k);
            DT_CASE(c, base, 00473870);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922518, 4);
            W32(0x922518, kStand);
            Keep s1(0x922520, 4);
            W32(0x922520, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00474980\n", k);
            DT_CASE(c, base, 00474980);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922220, 4);
            W32(0x922220, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00474E50\n", k);
            DT_CASE(c, base, 00474E50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00475010\n", k);
            DT_CASE(c, base, 00475010);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004750E0\n", k);
            DT_CASE(c, base, 004750E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00475640\n", k);
            DT_CASE(c, base, 00475640);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004756ED\n", k);
            DT_CASE(c, base, 004756ED);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00475810\n", k);
            DT_CASE(c, base, 00475810);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004758BD\n", k);
            DT_CASE(c, base, 004758BD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x8C6224, 4);
            W32(0x8C6224, Pick({0u, soup()}));
            Keep g1(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00475A88\n", k);
            DT_CASE(c, base, 00475A88);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x8C622C, 4);
            W32(0x8C622C, Pick({0u, soup()}));
            Keep g1(0x8C62A0, 4);
            W32(0x8C62A0, Pick({0u, soup()}));
            Keep g2(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00475DB0\n", k);
            DT_CASE(c, base, 00475DB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x8C622C, 4);
            W32(0x8C622C, Pick({0u, soup()}));
            Keep g1(0x8C62A0, 4);
            W32(0x8C62A0, Pick({0u, soup()}));
            Keep g2(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00475DCA\n", k);
            DT_CASE(c, base, 00475DCA);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00478440\n", k);
            DT_CASE(c, base, 00478440);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004784DD\n", k);
            DT_CASE(c, base, 004784DD);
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
            std::fprintf(stderr, "case %d 00478A50\n", k);
            DT_CASE(c, base, 00478A50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00479410\n", k);
            DT_CASE(c, base, 00479410);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004794AD\n", k);
            DT_CASE(c, base, 004794AD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004796D0\n", k);
            DT_CASE(c, base, 004796D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047972D\n", k);
            DT_CASE(c, base, 0047972D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047A150\n", k);
            DT_CASE(c, base, 0047A150);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047A550\n", k);
            DT_CASE(c, base, 0047A550);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047ACE0\n", k);
            DT_CASE(c, base, 0047ACE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047CCC0\n", k);
            DT_CASE(c, base, 0047CCC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047CCFD\n", k);
            DT_CASE(c, base, 0047CCFD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047CDE0\n", k);
            DT_CASE(c, base, 0047CDE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047DC90\n", k);
            DT_CASE(c, base, 0047DC90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x8C6230, 4);
            W32(0x8C6230, Pick({0u, soup()}));
            Keep g1(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047DDC0\n", k);
            DT_CASE(c, base, 0047DDC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922230, 4);
            W32(0x922230, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004806C0\n", k);
            DT_CASE(c, base, 004806C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922230, 4);
            W32(0x922230, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048075A\n", k);
            DT_CASE(c, base, 0048075A);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s2(0x922494, 4);
            W32(0x922494, kStand);
            Keep s3(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s4(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s5(0x922AF8, 4);
            W32(0x922AF8, kStand);
            Keep s6(0x922B94, 4);
            W32(0x922B94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004809A0\n", k);
            DT_CASE(c, base, 004809A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00481B5D\n", k);
            DT_CASE(c, base, 00481B5D);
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
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00484F90\n", k);
            DT_CASE(c, base, 00484F90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00485080\n", k);
            DT_CASE(c, base, 00485080);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048508D\n", k);
            DT_CASE(c, base, 0048508D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9222FC, 4);
            W32(0x9222FC, kStand);
            Keep s1(0x922494, 4);
            W32(0x922494, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00485140\n", k);
            DT_CASE(c, base, 00485140);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D20, 4);
            W32(0x921D20, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00489100\n", k);
            DT_CASE(c, base, 00489100);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004891D0\n", k);
            DT_CASE(c, base, 004891D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048AB10\n", k);
            DT_CASE(c, base, 0048AB10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048AC00\n", k);
            DT_CASE(c, base, 0048AC00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048E100\n", k);
            DT_CASE(c, base, 0048E100);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048E230\n", k);
            DT_CASE(c, base, 0048E230);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C69A0, 4);
            W32(0x8C69A0, Pick({0u, soup()}));
            Keep g1(0x8C69B8, 4);
            W32(0x8C69B8, Pick({0u, soup()}));
            Keep g2(0x8C69C4, 4);
            W32(0x8C69C4, Pick({0u, soup()}));
            Keep g3(0x8C69D0, 4);
            W32(0x8C69D0, Pick({0u, soup()}));
            Keep g4(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00495F10\n", k);
            DT_CASE(c, base, 00495F10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C69AC, 4);
            W32(0x8C69AC, Pick({0u, soup()}));
            Keep g1(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00496290\n", k);
            DT_CASE(c, base, 00496290);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004A3050\n", k);
            DT_CASE(c, base, 004A3050);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            Keep s2(0x922A14, 4);
            W32(0x922A14, kStand);
            Keep s3(0x922A18, 4);
            W32(0x922A18, kStand);
            Keep s4(0x922A1C, 4);
            W32(0x922A1C, kStand);
            Keep s5(0x922A20, 4);
            W32(0x922A20, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004A92CD\n", k);
            DT_CASE(c, base, 004A92CD);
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
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g1(0x921D08, 4);
            W32(0x921D08, Pick({0u, soup()}));
            Keep g2(0x921D0C, 4);
            W32(0x921D0C, Pick({0u, soup()}));
            Keep g3(0x921D10, 4);
            W32(0x921D10, Pick({0u, soup()}));
            Keep g4(0x921D1C, 4);
            W32(0x921D1C, Pick({0u, soup()}));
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
            std::fprintf(stderr, "case %d 004AF640\n", k);
            DT_CASE(c, base, 004AF640);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B0410\n", k);
            DT_CASE(c, base, 004B0410);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { const uint32_t o = soup(), cap = Rand() % 12; W32(o, soup()); W32(o + 4, cap); W32(o + 8, Rand() % (cap + 1)); c.ecx = o; W32(c.esp + 4, Rand() % 16); W32(c.esp + 8, Rand() % 16); g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup()); }
            std::fprintf(stderr, "case %d 004B0F70\n", k);
            DT_CASE(c, base, 004B0F70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { const uint32_t o = soup(), cap = Rand() % 12; W32(o, soup()); W32(o + 4, cap); W32(o + 8, Rand() % (cap + 1)); c.ecx = o; W32(c.esp + 4, Rand() % 16); W32(c.esp + 8, Rand() % 16); g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup()); }
            std::fprintf(stderr, "case %d 004B1040\n", k);
            DT_CASE(c, base, 004B1040);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { const uint32_t o = soup(), cap = Rand() % 12; W32(o, soup()); W32(o + 4, cap); W32(o + 8, Rand() % (cap + 1)); c.ecx = o; W32(c.esp + 4, Rand() % 16); W32(c.esp + 8, Rand() % 16); g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup()); }
            std::fprintf(stderr, "case %d 004B13E0\n", k);
            DT_CASE(c, base, 004B13E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            { const uint32_t o = soup(), cap = Rand() % 12; W32(o, soup()); W32(o + 4, cap); W32(o + 8, Rand() % (cap + 1)); c.ecx = o; W32(c.esp + 4, Rand() % 16); W32(c.esp + 8, Rand() % 16); g_seq.clear(); for (int i = 0; i < 16; i++) g_seq.push_back(soup()); }
            std::fprintf(stderr, "case %d 004B1AD0\n", k);
            DT_CASE(c, base, 004B1AD0);
        }
    }
}
