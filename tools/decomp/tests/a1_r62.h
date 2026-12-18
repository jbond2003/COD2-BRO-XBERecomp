// made-up cases for the functions of agent 1, round 62 (src/decomp/script/*_a1_r62.cpp): soup frames (ecx a
// pointer into the soup), with every script interface slot the function calls (0x922xxx) kept and pointed at a
// stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it reads or writes
// kept and set to 0 or a soup block. The stand-ins answer 0, 1 or a soup block (dt::g_seq); every run ends at the
// 36th stand-in call at the latest (dt::g_end_after), so a loop that calls out ends.

DT_FN(00467E20) DT_FN(00468060) DT_FN(0046AD40) DT_FN(0046CD00) DT_FN(00474B30) DT_FN(004753A0) DT_FN(004759E0)
DT_FN(0047A8E0) DT_FN(0047C050) DT_FN(0047C1DD) DT_FN(0047D850) DT_FN(00484570) DT_FN(00485F70) DT_FN(004882C0)
DT_FN(00489F40) DT_FN(0048B280) DT_FN(0048B2CD) DT_FN(0048E320) DT_FN(00490360) DT_FN(0049A9C0) DT_FN(004B3950)
DT_FN(004B3D70) DT_FN(004B3E80) DT_FN(004B4420) DT_FN(004B4650) DT_FN(004B4790) DT_FN(004B4AA0) DT_FN(004B4F10)
DT_FN(004B4FB0) DT_FN(004B5030) DT_FN(004B50D0) DT_FN(004B51A0) DT_FN(004B5420) DT_FN(004B54D0) DT_FN(004B58B0)
DT_FN(004B5AD0) DT_FN(004B5FD0) DT_FN(004B69F0) DT_FN(004B70A0) DT_FN(004B7150) DT_FN(004B7170) DT_FN(004B7190)
DT_FN(004B71F0) DT_FN(004B7210) DT_FN(004B7240) DT_FN(004B7310) DT_FN(004B76E0) DT_FN(004B7930) DT_FN(004B8370)
DT_FN(004B8450) DT_FN(004B8960) DT_FN(004B8D90) DT_FN(004B94D0) DT_FN(004BA4E0) DT_FN(004BA8A0) DT_FN(004BA9A0)
DT_FN(004BABD0) DT_FN(004BAC20) DT_FN(004BB140) DT_FN(004BB1B0) DT_FN(004BB220) DT_FN(004BB270) DT_FN(004BB720)
DT_FN(004BBE80) DT_FN(004BC0C0) DT_FN(004BC2A0) DT_FN(004BC370) DT_FN(004BC8F0) DT_FN(004BCBC0) DT_FN(004BE090)
DT_FN(004BE0F0) DT_FN(004BE820) DT_FN(004BEB80) DT_FN(004BEE60) DT_FN(004BF180) DT_FN(004BF1A0) DT_FN(004BF900)
DT_FN(004C0310) DT_FN(004C0AF0) DT_FN(004C1EF0) DT_FN(004C2170) DT_FN(004C25C0) DT_FN(004C29FD) DT_FN(004C2A8D)
DT_FN(004C2B1D) DT_FN(004C2BAD) DT_FN(004C2C3D) DT_FN(004C2CCD) DT_FN(004C3220) DT_FN(004C3970) DT_FN(004C5310)
DT_FN(004C5F90) DT_FN(004C5FD7) DT_FN(004C6110) DT_FN(004C6550) DT_FN(004C65ED) DT_FN(004C6690) DT_FN(004C6750)
DT_FN(004C6850) DT_FN(004C7060) DT_FN(004C71A0) DT_FN(004C7320) DT_FN(004C7360) DT_FN(004C74E0) DT_FN(004C79F8)
DT_FN(004C9490) DT_FN(004C94E0) DT_FN(004C9510) DT_FN(004C954D) DT_FN(004C96F0) DT_FN(004C9850) DT_FN(004C98AD)
DT_FN(004C99D0) DT_FN(004C9D00) DT_FN(004CA3D0) DT_FN(004CB260) DT_FN(004CB4F0) DT_FN(004CB5F0) DT_FN(004CB620)
DT_FN(004CB770) DT_FN(004CFBE0) DT_FN(004D1AE0) DT_FN(004D1D20) DT_FN(004D27C0) DT_FN(004D8280) DT_FN(004D99D0)
DT_FN(004DC0A0) DT_FN(004DC320) DT_FN(004E0710) DT_FN(004E4DD0) DT_FN(004E6170) DT_FN(004E7CF0) DT_FN(004E8DF0)
DT_FN(004E9320) DT_FN(004E93A0) DT_FN(004E94C0) DT_FN(004E9680) DT_FN(004E97B0) DT_FN(004E98B0) DT_FN(004E9920)
DT_FN(004E9A00) DT_FN(004E9AC0) DT_FN(004E9B30) DT_FN(004E9BC0) DT_FN(004EA9F0)

DT_SUITE(a1_r62) {
    using namespace dt;
    g_rng = 0xA1620062ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    (void)kStand;
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C62A4, 4);
            W32(0x8C62A4, Pick({0u, soup()}));
            Keep g1(0x8C62B0, 4);
            W32(0x8C62B0, Pick({0u, soup()}));
            Keep g2(0x8C62BC, 4);
            W32(0x8C62BC, Pick({0u, soup()}));
            Keep g3(0x8C62C8, 4);
            W32(0x8C62C8, Pick({0u, soup()}));
            Keep g4(0x8C62D4, 4);
            W32(0x8C62D4, Pick({0u, soup()}));
            Keep g5(0x8C62E0, 4);
            W32(0x8C62E0, Pick({0u, soup()}));
            Keep g6(0x8C62EC, 4);
            W32(0x8C62EC, Pick({0u, soup()}));
            Keep g7(0x8C62F8, 4);
            W32(0x8C62F8, Pick({0u, soup()}));
            Keep g8(0x8C6304, 4);
            W32(0x8C6304, Pick({0u, soup()}));
            Keep g9(0x8C6310, 4);
            W32(0x8C6310, Pick({0u, soup()}));
            Keep g10(0x8C631C, 4);
            W32(0x8C631C, Pick({0u, soup()}));
            Keep g11(0x8C6328, 4);
            W32(0x8C6328, Pick({0u, soup()}));
            Keep g12(0x8C6334, 4);
            W32(0x8C6334, Pick({0u, soup()}));
            Keep g13(0x8C6340, 4);
            W32(0x8C6340, Pick({0u, soup()}));
            Keep g14(0x8C634C, 4);
            W32(0x8C634C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00467E20\n", k);
            DT_CASE(c, base, 00467E20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C6358, 4);
            W32(0x8C6358, Pick({0u, soup()}));
            Keep g1(0x8C6364, 4);
            W32(0x8C6364, Pick({0u, soup()}));
            Keep g2(0x8C6370, 4);
            W32(0x8C6370, Pick({0u, soup()}));
            Keep g3(0x8C637C, 4);
            W32(0x8C637C, Pick({0u, soup()}));
            Keep g4(0x8C6388, 4);
            W32(0x8C6388, Pick({0u, soup()}));
            Keep g5(0x8C6394, 4);
            W32(0x8C6394, Pick({0u, soup()}));
            Keep g6(0x8C63A0, 4);
            W32(0x8C63A0, Pick({0u, soup()}));
            Keep g7(0x8C63AC, 4);
            W32(0x8C63AC, Pick({0u, soup()}));
            Keep g8(0x8C63B8, 4);
            W32(0x8C63B8, Pick({0u, soup()}));
            Keep g9(0x8C63C4, 4);
            W32(0x8C63C4, Pick({0u, soup()}));
            Keep g10(0x8C63D0, 4);
            W32(0x8C63D0, Pick({0u, soup()}));
            Keep g11(0x8C63DC, 4);
            W32(0x8C63DC, Pick({0u, soup()}));
            Keep g12(0x8C63E8, 4);
            W32(0x8C63E8, Pick({0u, soup()}));
            Keep g13(0x8C63F4, 4);
            W32(0x8C63F4, Pick({0u, soup()}));
            Keep g14(0x8C6400, 4);
            W32(0x8C6400, Pick({0u, soup()}));
            Keep g15(0x8C640C, 4);
            W32(0x8C640C, Pick({0u, soup()}));
            Keep g16(0x8C6418, 4);
            W32(0x8C6418, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00468060\n", k);
            DT_CASE(c, base, 00468060);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046AD40\n", k);
            DT_CASE(c, base, 0046AD40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x922688, 4);
            W32(0x922688, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0046CD00\n", k);
            DT_CASE(c, base, 0046CD00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s2(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s3(0x922518, 4);
            W32(0x922518, kStand);
            Keep s4(0x922520, 4);
            W32(0x922520, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00474B30\n", k);
            DT_CASE(c, base, 00474B30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004753A0\n", k);
            DT_CASE(c, base, 004753A0);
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
            std::fprintf(stderr, "case %d 004759E0\n", k);
            DT_CASE(c, base, 004759E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x92226C, 4);
            W32(0x92226C, kStand);
            Keep s2(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s3(0x922414, 4);
            W32(0x922414, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x8C627C, 4);
            W32(0x8C627C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047A8E0\n", k);
            DT_CASE(c, base, 0047A8E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x922268, 4);
            W32(0x922268, kStand);
            Keep s2(0x92298C, 4);
            W32(0x92298C, kStand);
            Keep s3(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep g0(0x8C629C, 4);
            W32(0x8C629C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047C050\n", k);
            DT_CASE(c, base, 0047C050);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x922268, 4);
            W32(0x922268, kStand);
            Keep s2(0x92298C, 4);
            W32(0x92298C, kStand);
            Keep s3(0x922AF0, 4);
            W32(0x922AF0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047C1DD\n", k);
            DT_CASE(c, base, 0047C1DD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0047D850\n", k);
            DT_CASE(c, base, 0047D850);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00484570\n", k);
            DT_CASE(c, base, 00484570);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00485F70\n", k);
            DT_CASE(c, base, 00485F70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004882C0\n", k);
            DT_CASE(c, base, 004882C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s1(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep g0(0x8C62A0, 4);
            W32(0x8C62A0, Pick({0u, soup()}));
            Keep g1(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            Keep g2(0x921D18, 4);
            W32(0x921D18, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00489F40\n", k);
            DT_CASE(c, base, 00489F40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9223C4, 4);
            W32(0x9223C4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x8C6268, 4);
            W32(0x8C6268, Pick({0u, soup()}));
            Keep g1(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048B280\n", k);
            DT_CASE(c, base, 0048B280);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x8C6268, 4);
            W32(0x8C6268, Pick({0u, soup()}));
            Keep g1(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048B2CD\n", k);
            DT_CASE(c, base, 0048B2CD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep s2(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep s3(0x922AF8, 4);
            W32(0x922AF8, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0048E320\n", k);
            DT_CASE(c, base, 0048E320);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep s2(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep g0(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 00490360\n", k);
            DT_CASE(c, base, 00490360);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C64F0, 4);
            W32(0x8C64F0, Pick({0u, soup()}));
            Keep g1(0x8C64FC, 4);
            W32(0x8C64FC, Pick({0u, soup()}));
            Keep g2(0x8C6508, 4);
            W32(0x8C6508, Pick({0u, soup()}));
            Keep g3(0x8C6514, 4);
            W32(0x8C6514, Pick({0u, soup()}));
            Keep g4(0x921D04, 4);
            W32(0x921D04, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 0049A9C0\n", k);
            DT_CASE(c, base, 0049A9C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B3950\n", k);
            DT_CASE(c, base, 004B3950);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B3D70\n", k);
            DT_CASE(c, base, 004B3D70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922B90, 4);
            W32(0x922B90, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B3E80\n", k);
            DT_CASE(c, base, 004B3E80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922324, 4);
            W32(0x922324, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B4420\n", k);
            DT_CASE(c, base, 004B4420);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B4650\n", k);
            DT_CASE(c, base, 004B4650);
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
            Keep s4(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep g0(0x921D88, 4);
            W32(0x921D88, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B4790\n", k);
            DT_CASE(c, base, 004B4790);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x92297C, 4);
            W32(0x92297C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B4AA0\n", k);
            DT_CASE(c, base, 004B4AA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x92297C, 4);
            W32(0x92297C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B4F10\n", k);
            DT_CASE(c, base, 004B4F10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B4FB0\n", k);
            DT_CASE(c, base, 004B4FB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B5030\n", k);
            DT_CASE(c, base, 004B5030);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B50D0\n", k);
            DT_CASE(c, base, 004B50D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x922548, 4);
            W32(0x922548, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B51A0\n", k);
            DT_CASE(c, base, 004B51A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922B94, 4);
            W32(0x922B94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B5420\n", k);
            DT_CASE(c, base, 004B5420);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B54D0\n", k);
            DT_CASE(c, base, 004B54D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x922B14, 4);
            W32(0x922B14, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B58B0\n", k);
            DT_CASE(c, base, 004B58B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x92297C, 4);
            W32(0x92297C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B5AD0\n", k);
            DT_CASE(c, base, 004B5AD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s3(0x922548, 4);
            W32(0x922548, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B5FD0\n", k);
            DT_CASE(c, base, 004B5FD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x922268, 4);
            W32(0x922268, kStand);
            Keep s2(0x922414, 4);
            W32(0x922414, kStand);
            Keep s3(0x92261C, 4);
            W32(0x92261C, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B69F0\n", k);
            DT_CASE(c, base, 004B69F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922494, 4);
            W32(0x922494, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B70A0\n", k);
            DT_CASE(c, base, 004B70A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B7150\n", k);
            DT_CASE(c, base, 004B7150);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B7170\n", k);
            DT_CASE(c, base, 004B7170);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9224A0, 4);
            W32(0x9224A0, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B7190\n", k);
            DT_CASE(c, base, 004B7190);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B71F0\n", k);
            DT_CASE(c, base, 004B71F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9224A0, 4);
            W32(0x9224A0, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B7210\n", k);
            DT_CASE(c, base, 004B7210);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B7240\n", k);
            DT_CASE(c, base, 004B7240);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x92297C, 4);
            W32(0x92297C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B7310\n", k);
            DT_CASE(c, base, 004B7310);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s1(0x92297C, 4);
            W32(0x92297C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B76E0\n", k);
            DT_CASE(c, base, 004B76E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B7930\n", k);
            DT_CASE(c, base, 004B7930);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B8370\n", k);
            DT_CASE(c, base, 004B8370);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B8450\n", k);
            DT_CASE(c, base, 004B8450);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922338, 4);
            W32(0x922338, kStand);
            Keep s1(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B8960\n", k);
            DT_CASE(c, base, 004B8960);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x922364, 4);
            W32(0x922364, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B8D90\n", k);
            DT_CASE(c, base, 004B8D90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C713C, 4);
            W32(0x8C713C, Pick({0u, soup()}));
            Keep g1(0x8C7148, 4);
            W32(0x8C7148, Pick({0u, soup()}));
            Keep g2(0x8C7154, 4);
            W32(0x8C7154, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004B94D0\n", k);
            DT_CASE(c, base, 004B94D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C7670, 4);
            W32(0x8C7670, Pick({0u, soup()}));
            Keep g1(0x8C767C, 4);
            W32(0x8C767C, Pick({0u, soup()}));
            Keep g2(0x8C7688, 4);
            W32(0x8C7688, Pick({0u, soup()}));
            Keep g3(0x8C7694, 4);
            W32(0x8C7694, Pick({0u, soup()}));
            Keep g4(0x8C76A0, 4);
            W32(0x8C76A0, Pick({0u, soup()}));
            Keep g5(0x8C76AC, 4);
            W32(0x8C76AC, Pick({0u, soup()}));
            Keep g6(0x8C76B8, 4);
            W32(0x8C76B8, Pick({0u, soup()}));
            Keep g7(0x8C76C4, 4);
            W32(0x8C76C4, Pick({0u, soup()}));
            Keep g8(0x8C76D0, 4);
            W32(0x8C76D0, Pick({0u, soup()}));
            Keep g9(0x8C76DC, 4);
            W32(0x8C76DC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BA4E0\n", k);
            DT_CASE(c, base, 004BA4E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BA8A0\n", k);
            DT_CASE(c, base, 004BA8A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BA9A0\n", k);
            DT_CASE(c, base, 004BA9A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BABD0\n", k);
            DT_CASE(c, base, 004BABD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BAC20\n", k);
            DT_CASE(c, base, 004BAC20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BB140\n", k);
            DT_CASE(c, base, 004BB140);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BB1B0\n", k);
            DT_CASE(c, base, 004BB1B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922338, 4);
            W32(0x922338, kStand);
            Keep s2(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BB220\n", k);
            DT_CASE(c, base, 004BB220);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BB270\n", k);
            DT_CASE(c, base, 004BB270);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BB720\n", k);
            DT_CASE(c, base, 004BB720);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s3(0x922548, 4);
            W32(0x922548, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s5(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s6(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BBE80\n", k);
            DT_CASE(c, base, 004BBE80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s2(0x922210, 4);
            W32(0x922210, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x92297C, 4);
            W32(0x92297C, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BC0C0\n", k);
            DT_CASE(c, base, 004BC0C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep s3(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BC2A0\n", k);
            DT_CASE(c, base, 004BC2A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BC370\n", k);
            DT_CASE(c, base, 004BC370);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BC8F0\n", k);
            DT_CASE(c, base, 004BC8F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922520, 4);
            W32(0x922520, kStand);
            Keep s3(0x922C1C, 4);
            W32(0x922C1C, kStand);
            Keep s4(0x922D94, 4);
            W32(0x922D94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BCBC0\n", k);
            DT_CASE(c, base, 004BCBC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BE090\n", k);
            DT_CASE(c, base, 004BE090);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BE0F0\n", k);
            DT_CASE(c, base, 004BE0F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9228D0, 4);
            W32(0x9228D0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BE820\n", k);
            DT_CASE(c, base, 004BE820);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x92297C, 4);
            W32(0x92297C, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BEB80\n", k);
            DT_CASE(c, base, 004BEB80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BEE60\n", k);
            DT_CASE(c, base, 004BEE60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BF180\n", k);
            DT_CASE(c, base, 004BF180);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s1(0x922674, 4);
            W32(0x922674, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BF1A0\n", k);
            DT_CASE(c, base, 004BF1A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9228CC, 4);
            W32(0x9228CC, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004BF900\n", k);
            DT_CASE(c, base, 004BF900);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C0310\n", k);
            DT_CASE(c, base, 004C0310);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C0AF0\n", k);
            DT_CASE(c, base, 004C0AF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922520, 4);
            W32(0x922520, kStand);
            Keep s3(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s4(0x922D6C, 4);
            W32(0x922D6C, kStand);
            Keep s5(0x922D94, 4);
            W32(0x922D94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C1EF0\n", k);
            DT_CASE(c, base, 004C1EF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C2170\n", k);
            DT_CASE(c, base, 004C2170);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922520, 4);
            W32(0x922520, kStand);
            Keep s3(0x922D94, 4);
            W32(0x922D94, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C25C0\n", k);
            DT_CASE(c, base, 004C25C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C29FD\n", k);
            DT_CASE(c, base, 004C29FD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C2A8D\n", k);
            DT_CASE(c, base, 004C2A8D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C2B1D\n", k);
            DT_CASE(c, base, 004C2B1D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C2BAD\n", k);
            DT_CASE(c, base, 004C2BAD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C2C3D\n", k);
            DT_CASE(c, base, 004C2C3D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C2CCD\n", k);
            DT_CASE(c, base, 004C2CCD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C3220\n", k);
            DT_CASE(c, base, 004C3220);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C3970\n", k);
            DT_CASE(c, base, 004C3970);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s4(0x922684, 4);
            W32(0x922684, kStand);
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
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C5310\n", k);
            DT_CASE(c, base, 004C5310);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922268, 4);
            W32(0x922268, kStand);
            Keep s1(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C5F90\n", k);
            DT_CASE(c, base, 004C5F90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922268, 4);
            W32(0x922268, kStand);
            Keep s1(0x922AF0, 4);
            W32(0x922AF0, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C5FD7\n", k);
            DT_CASE(c, base, 004C5FD7);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C6110\n", k);
            DT_CASE(c, base, 004C6110);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C6550\n", k);
            DT_CASE(c, base, 004C6550);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C65ED\n", k);
            DT_CASE(c, base, 004C65ED);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922884, 4);
            W32(0x922884, kStand);
            Keep s1(0x92297C, 4);
            W32(0x92297C, kStand);
            Keep s2(0x922980, 4);
            W32(0x922980, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C6690\n", k);
            DT_CASE(c, base, 004C6690);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C6750\n", k);
            DT_CASE(c, base, 004C6750);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922268, 4);
            W32(0x922268, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C6850\n", k);
            DT_CASE(c, base, 004C6850);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92222C, 4);
            W32(0x92222C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C7060\n", k);
            DT_CASE(c, base, 004C7060);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C71A0\n", k);
            DT_CASE(c, base, 004C71A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C7320\n", k);
            DT_CASE(c, base, 004C7320);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C7360\n", k);
            DT_CASE(c, base, 004C7360);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C74E0\n", k);
            DT_CASE(c, base, 004C74E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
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
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C79F8\n", k);
            DT_CASE(c, base, 004C79F8);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C9490\n", k);
            DT_CASE(c, base, 004C9490);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9228C0, 4);
            W32(0x9228C0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C94E0\n", k);
            DT_CASE(c, base, 004C94E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92298C, 4);
            W32(0x92298C, kStand);
            Keep s1(0x922B14, 4);
            W32(0x922B14, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C9510\n", k);
            DT_CASE(c, base, 004C9510);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92298C, 4);
            W32(0x92298C, kStand);
            Keep s1(0x922B14, 4);
            W32(0x922B14, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C954D\n", k);
            DT_CASE(c, base, 004C954D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C96F0\n", k);
            DT_CASE(c, base, 004C96F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C9850\n", k);
            DT_CASE(c, base, 004C9850);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C98AD\n", k);
            DT_CASE(c, base, 004C98AD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C99D0\n", k);
            DT_CASE(c, base, 004C99D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x9221D0, 4);
            W32(0x9221D0, kStand);
            Keep s3(0x92287C, 4);
            W32(0x92287C, kStand);
            Keep s4(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004C9D00\n", k);
            DT_CASE(c, base, 004C9D00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004CA3D0\n", k);
            DT_CASE(c, base, 004CA3D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922268, 4);
            W32(0x922268, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004CB260\n", k);
            DT_CASE(c, base, 004CB260);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922B90, 4);
            W32(0x922B90, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004CB4F0\n", k);
            DT_CASE(c, base, 004CB4F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004CB5F0\n", k);
            DT_CASE(c, base, 004CB5F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922268, 4);
            W32(0x922268, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004CB620\n", k);
            DT_CASE(c, base, 004CB620);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004CB770\n", k);
            DT_CASE(c, base, 004CB770);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004CFBE0\n", k);
            DT_CASE(c, base, 004CFBE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922214, 4);
            W32(0x922214, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004D1AE0\n", k);
            DT_CASE(c, base, 004D1AE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s3(0x922210, 4);
            W32(0x922210, kStand);
            Keep s4(0x922214, 4);
            W32(0x922214, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004D1D20\n", k);
            DT_CASE(c, base, 004D1D20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004D27C0\n", k);
            DT_CASE(c, base, 004D27C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004D8280\n", k);
            DT_CASE(c, base, 004D8280);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004D99D0\n", k);
            DT_CASE(c, base, 004D99D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922520, 4);
            W32(0x922520, kStand);
            Keep s3(0x922C8C, 4);
            W32(0x922C8C, kStand);
            Keep s4(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s5(0x922D94, 4);
            W32(0x922D94, kStand);
            Keep s6(0x922E0C, 4);
            W32(0x922E0C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004DC0A0\n", k);
            DT_CASE(c, base, 004DC0A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004DC320\n", k);
            DT_CASE(c, base, 004DC320);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C7160, 4);
            W32(0x8C7160, Pick({0u, soup()}));
            Keep g1(0x8C716C, 4);
            W32(0x8C716C, Pick({0u, soup()}));
            Keep g2(0x8C7178, 4);
            W32(0x8C7178, Pick({0u, soup()}));
            Keep g3(0x8C7184, 4);
            W32(0x8C7184, Pick({0u, soup()}));
            Keep g4(0x8C7598, 4);
            W32(0x8C7598, Pick({0u, soup()}));
            Keep g5(0x8C75A4, 4);
            W32(0x8C75A4, Pick({0u, soup()}));
            Keep g6(0x8C75B0, 4);
            W32(0x8C75B0, Pick({0u, soup()}));
            Keep g7(0x8CDE18, 4);
            W32(0x8CDE18, Pick({0u, soup()}));
            Keep g8(0x8CDE24, 4);
            W32(0x8CDE24, Pick({0u, soup()}));
            Keep g9(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E0710\n", k);
            DT_CASE(c, base, 004E0710);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep g0(0x8C713C, 4);
            W32(0x8C713C, Pick({0u, soup()}));
            Keep g1(0x8C7148, 4);
            W32(0x8C7148, Pick({0u, soup()}));
            Keep g2(0x8C7154, 4);
            W32(0x8C7154, Pick({0u, soup()}));
            Keep g3(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E4DD0\n", k);
            DT_CASE(c, base, 004E4DD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s1(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s2(0x922C44, 4);
            W32(0x922C44, kStand);
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E6170\n", k);
            DT_CASE(c, base, 004E6170);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E7CF0\n", k);
            DT_CASE(c, base, 004E7CF0);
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
            Keep g0(0x921D6C, 4);
            W32(0x921D6C, Pick({0u, soup()}));
            Keep g1(0x921D70, 4);
            W32(0x921D70, Pick({0u, soup()}));
            Keep g2(0x921D74, 4);
            W32(0x921D74, Pick({0u, soup()}));
            Keep g3(0x921D78, 4);
            W32(0x921D78, Pick({0u, soup()}));
            Keep g4(0x921D88, 4);
            W32(0x921D88, Pick({0u, soup()}));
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
            std::fprintf(stderr, "case %d 004E8DF0\n", k);
            DT_CASE(c, base, 004E8DF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E9320\n", k);
            DT_CASE(c, base, 004E9320);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E93A0\n", k);
            DT_CASE(c, base, 004E93A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E94C0\n", k);
            DT_CASE(c, base, 004E94C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E9680\n", k);
            DT_CASE(c, base, 004E9680);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E97B0\n", k);
            DT_CASE(c, base, 004E97B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E98B0\n", k);
            DT_CASE(c, base, 004E98B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            W32(c.ecx + 4, kStand);  // the functor's function
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E9920\n", k);
            DT_CASE(c, base, 004E9920);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E9A00\n", k);
            DT_CASE(c, base, 004E9A00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E9AC0\n", k);
            DT_CASE(c, base, 004E9AC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E9B30\n", k);
            DT_CASE(c, base, 004E9B30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004E9BC0\n", k);
            DT_CASE(c, base, 004E9BC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            g_end_after = 36;
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            std::fprintf(stderr, "case %d 004EA9F0\n", k);
            DT_CASE(c, base, 004EA9F0);
        }
    }
}
