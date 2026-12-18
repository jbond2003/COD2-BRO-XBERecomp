// made-up cases for the functions of agent 2, round 26 (src/decomp/script/*_a2_r26.cpp): soup frames (ecx a pointer
// into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function (+4)
// pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes kept and set to soup blocks. The stand-ins answer 0 or a soup block (dt::g_seq).

DT_FN(00692440) DT_FN(006924A0) DT_FN(00692500) DT_FN(00692550) DT_FN(00692570) DT_FN(006925D0) DT_FN(00692A50)
DT_FN(00693010) DT_FN(00693230) DT_FN(006936D0) DT_FN(00693A70) DT_FN(00693BF0) DT_FN(00693D50) DT_FN(006941A0)
DT_FN(00694220) DT_FN(00694320) DT_FN(00694BC0) DT_FN(00695B40) DT_FN(00695C80) DT_FN(006964D0) DT_FN(006965B0)
DT_FN(006971B0) DT_FN(00697700) DT_FN(00697900) DT_FN(00697F00) DT_FN(00698850) DT_FN(00698E60) DT_FN(006994A0)
DT_FN(00699820) DT_FN(00699EE0) DT_FN(00699FD0) DT_FN(0069A2B0) DT_FN(0069CD40) DT_FN(0069E260) DT_FN(0069E4A0)
DT_FN(006A1380) DT_FN(006A1550) DT_FN(006A1720) DT_FN(006A18F0) DT_FN(006A2870) DT_FN(006A28ED) DT_FN(006A2BE0)
DT_FN(006A6D4D) DT_FN(006AA0C0) DT_FN(006AAC7D) DT_FN(006AADBD) DT_FN(006AFAE0) DT_FN(006AFB80) DT_FN(006B05F0)
DT_FN(006B0C20) DT_FN(006B1F10) DT_FN(006B4490) DT_FN(006B45F0) DT_FN(006B4810) DT_FN(006B6E40) DT_FN(006B6F50)
DT_FN(006B7D70) DT_FN(006B7F6D) DT_FN(006B8000) DT_FN(006BA6A0) DT_FN(006BA910) DT_FN(006BAFD0) DT_FN(006BDED0)
DT_FN(006C07A0) DT_FN(006C1240) DT_FN(006C126D) DT_FN(006C2090) DT_FN(006C3800) DT_FN(006C5210) DT_FN(006C5EE0)
DT_FN(006C6260) DT_FN(006C6390) DT_FN(006C8B50) DT_FN(006CA110) DT_FN(006CA330) DT_FN(006CC3E0) DT_FN(006CF950)
DT_FN(006D03A0) DT_FN(006D08D0) DT_FN(006D0950) DT_FN(006D0990) DT_FN(006D0A00) DT_FN(006D0B10) DT_FN(006D0BC0)
DT_FN(006D0CF0) DT_FN(006D0D30) DT_FN(006D0DB0) DT_FN(006D0DF0) DT_FN(006D0E80) DT_FN(006D11B0) DT_FN(006D1530)
DT_FN(006D1670) DT_FN(006D1710) DT_FN(006D18C0) DT_FN(006D1950) DT_FN(006D1A90) DT_FN(006D28E0)

DT_SUITE(a2_r26) {
    using namespace dt;
    g_rng = 0xA2260026ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00692440);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006924A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00692500);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00692550);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00692570);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CAB44, 4);
            W32(0x8CAB44, soup());
            Keep g1(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006925D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922568, 4);
            W32(0x922568, kStand);
            Keep s2(0x9227C0, 4);
            W32(0x9227C0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00692A50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CAA3C, 4);
            W32(0x8CAA3C, soup());
            Keep g1(0x8CAA48, 4);
            W32(0x8CAA48, soup());
            Keep g2(0x8CAA54, 4);
            W32(0x8CAA54, soup());
            Keep g3(0x8CAA60, 4);
            W32(0x8CAA60, soup());
            Keep g4(0x8CAA6C, 4);
            W32(0x8CAA6C, soup());
            Keep g5(0x8CAA78, 4);
            W32(0x8CAA78, soup());
            Keep g6(0x8CAA84, 4);
            W32(0x8CAA84, soup());
            Keep g7(0x8CAA90, 4);
            W32(0x8CAA90, soup());
            Keep g8(0x8CAA9C, 4);
            W32(0x8CAA9C, soup());
            Keep g9(0x8CAAA8, 4);
            W32(0x8CAAA8, soup());
            Keep g10(0x8CAAB4, 4);
            W32(0x8CAAB4, soup());
            Keep g11(0x8CAAC0, 4);
            W32(0x8CAAC0, soup());
            Keep g12(0x8CAACC, 4);
            W32(0x8CAACC, soup());
            Keep g13(0x8CAAD8, 4);
            W32(0x8CAAD8, soup());
            Keep g14(0x8CAAE4, 4);
            W32(0x8CAAE4, soup());
            Keep g15(0x8CAAF0, 4);
            W32(0x8CAAF0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00693010);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CAA6C, 4);
            W32(0x8CAA6C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00693230);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CAC58, 4);
            W32(0x8CAC58, soup());
            Keep g1(0x8CAC64, 4);
            W32(0x8CAC64, soup());
            Keep g2(0x8CAC70, 4);
            W32(0x8CAC70, soup());
            Keep g3(0x8CAC7C, 4);
            W32(0x8CAC7C, soup());
            Keep g4(0x8CAC88, 4);
            W32(0x8CAC88, soup());
            Keep g5(0x8CAC94, 4);
            W32(0x8CAC94, soup());
            Keep g6(0x8CACA0, 4);
            W32(0x8CACA0, soup());
            Keep g7(0x8CACAC, 4);
            W32(0x8CACAC, soup());
            Keep g8(0x8CACB8, 4);
            W32(0x8CACB8, soup());
            Keep g9(0x8CACC4, 4);
            W32(0x8CACC4, soup());
            Keep g10(0x8CACD0, 4);
            W32(0x8CACD0, soup());
            Keep g11(0x8CACDC, 4);
            W32(0x8CACDC, soup());
            Keep g12(0x8CACE8, 4);
            W32(0x8CACE8, soup());
            Keep g13(0x8CACF4, 4);
            W32(0x8CACF4, soup());
            Keep g14(0x8CAD00, 4);
            W32(0x8CAD00, soup());
            Keep g15(0x8CAD0C, 4);
            W32(0x8CAD0C, soup());
            Keep g16(0x8CAD18, 4);
            W32(0x8CAD18, soup());
            Keep g17(0x8CAD24, 4);
            W32(0x8CAD24, soup());
            Keep g18(0x8CAD30, 4);
            W32(0x8CAD30, soup());
            Keep g19(0x8CAD3C, 4);
            W32(0x8CAD3C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006936D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CAB44, 4);
            W32(0x8CAB44, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00693A70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CAB44, 4);
            W32(0x8CAB44, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00693BF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922160, 4);
            W32(0x922160, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00693D50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922308, 4);
            W32(0x922308, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006941A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922308, 4);
            W32(0x922308, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00694220);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922564, 4);
            W32(0x922564, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00694320);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00694BC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x922618, 4);
            W32(0x922618, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00695B40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00695C80);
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
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            Keep g1(0x921FA8, 4);
            W32(0x921FA8, soup());
            Keep g2(0x922E88, 4);
            W32(0x922E88, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006964D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006965B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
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
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006971B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222C4, 4);
            W32(0x9222C4, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00697700);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s3(0x922564, 4);
            W32(0x922564, kStand);
            Keep s4(0x922568, 4);
            W32(0x922568, kStand);
            Keep s5(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s6(0x9227BC, 4);
            W32(0x9227BC, kStand);
            Keep s7(0x9227C0, 4);
            W32(0x9227C0, kStand);
            Keep s8(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s9(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x8CAC88, 4);
            W32(0x8CAC88, soup());
            Keep g1(0x8CAC94, 4);
            W32(0x8CAC94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00697900);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922530, 4);
            W32(0x922530, kStand);
            Keep g0(0x921FA8, 4);
            W32(0x921FA8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00697F00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00698850);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00698E60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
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
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006994A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92291C, 4);
            W32(0x92291C, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00699820);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922414, 4);
            W32(0x922414, kStand);
            Keep g0(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00699EE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00699FD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9224C0, 4);
            W32(0x9224C0, kStand);
            Keep s1(0x9225F0, 4);
            W32(0x9225F0, kStand);
            Keep s2(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s3(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep g0(0x8CAC1C, 4);
            W32(0x8CAC1C, soup());
            Keep g1(0x8CAC28, 4);
            W32(0x8CAC28, soup());
            Keep g2(0x8CAC34, 4);
            W32(0x8CAC34, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0069A2B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0069CD40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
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
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0069E260);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x922548, 4);
            W32(0x922548, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep s5(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s6(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s7(0x922BA0, 4);
            W32(0x922BA0, kStand);
            Keep s8(0x922BA4, 4);
            W32(0x922BA4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0069E4A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9225D4, 4);
            W32(0x9225D4, kStand);
            Keep s3(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep g0(0x8CF300, 4);
            W32(0x8CF300, soup());
            Keep g1(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006A1380);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9225D4, 4);
            W32(0x9225D4, kStand);
            Keep s3(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep g0(0x8CF300, 4);
            W32(0x8CF300, soup());
            Keep g1(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006A1550);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x9225D4, 4);
            W32(0x9225D4, kStand);
            Keep s3(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep g0(0x8CF300, 4);
            W32(0x8CF300, soup());
            Keep g1(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006A1720);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922520, 4);
            W32(0x922520, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006A18F0);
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
            DT_CASE(c, base, 006A2870);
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
            DT_CASE(c, base, 006A28ED);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922520, 4);
            W32(0x922520, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep s3(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep s4(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s5(0x922DCC, 4);
            W32(0x922DCC, kStand);
            Keep s6(0x922DF4, 4);
            W32(0x922DF4, kStand);
            Keep s7(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006A2BE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006A6D4D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9222CC, 4);
            W32(0x9222CC, kStand);
            Keep s1(0x9222D4, 4);
            W32(0x9222D4, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006AA0C0);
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
            DT_CASE(c, base, 006AAC7D);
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
            DT_CASE(c, base, 006AADBD);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006AFAE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006AFB80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922188, 4);
            W32(0x922188, kStand);
            Keep s1(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s2(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006B05F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006B0C20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006B1F10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006B4490);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006B45F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221F4, 4);
            W32(0x9221F4, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006B4810);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006B6E40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006B6F50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006B7D70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006B7F6D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922568, 4);
            W32(0x922568, kStand);
            Keep g0(0x922ED0, 4);
            W32(0x922ED0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006B8000);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x922348, 4);
            W32(0x922348, kStand);
            Keep s3(0x9224F4, 4);
            W32(0x9224F4, kStand);
            Keep s4(0x922674, 4);
            W32(0x922674, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s7(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006BA6A0);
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
            DT_CASE(c, base, 006BA910);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006BAFD0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006BDED0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92248C, 4);
            W32(0x92248C, kStand);
            Keep s1(0x9228EC, 4);
            W32(0x9228EC, kStand);
            Keep s2(0x922A48, 4);
            W32(0x922A48, kStand);
            Keep s3(0x922A50, 4);
            W32(0x922A50, kStand);
            Keep s4(0x922A58, 4);
            W32(0x922A58, kStand);
            Keep s5(0x922A60, 4);
            W32(0x922A60, kStand);
            Keep s6(0x922A70, 4);
            W32(0x922A70, kStand);
            Keep s7(0x922A78, 4);
            W32(0x922A78, kStand);
            Keep s8(0x922A80, 4);
            W32(0x922A80, kStand);
            Keep s9(0x922A88, 4);
            W32(0x922A88, kStand);
            Keep s10(0x922A90, 4);
            W32(0x922A90, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006C07A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006C1240);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006C126D);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922B54, 4);
            W32(0x922B54, kStand);
            Keep s3(0x922C8C, 4);
            W32(0x922C8C, kStand);
            Keep s4(0x922D14, 4);
            W32(0x922D14, kStand);
            Keep s5(0x922D94, 4);
            W32(0x922D94, kStand);
            Keep s6(0x922E0C, 4);
            W32(0x922E0C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006C2090);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006C3800);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006C5210);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006C5EE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006C6260);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CABA4, 4);
            W32(0x8CABA4, soup());
            Keep g1(0x8CABB0, 4);
            W32(0x8CABB0, soup());
            Keep g2(0x8CABBC, 4);
            W32(0x8CABBC, soup());
            Keep g3(0x8CABC8, 4);
            W32(0x8CABC8, soup());
            Keep g4(0x8CABD4, 4);
            W32(0x8CABD4, soup());
            Keep g5(0x8CABE0, 4);
            W32(0x8CABE0, soup());
            Keep g6(0x8CABEC, 4);
            W32(0x8CABEC, soup());
            Keep g7(0x8CABF8, 4);
            W32(0x8CABF8, soup());
            Keep g8(0x8CAC04, 4);
            W32(0x8CAC04, soup());
            Keep g9(0x8CAC10, 4);
            W32(0x8CAC10, soup());
            Keep g10(0x921F94, 4);
            W32(0x921F94, soup());
            Keep g11(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006C6390);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CAB5C, 4);
            W32(0x8CAB5C, soup());
            Keep g1(0x8CAB68, 4);
            W32(0x8CAB68, soup());
            Keep g2(0x8CAB8C, 4);
            W32(0x8CAB8C, soup());
            Keep g3(0x8CAB98, 4);
            W32(0x8CAB98, soup());
            Keep g4(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006C8B50);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006CA110);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006CA330);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 006CC3E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep s2(0x922E0C, 4);
            W32(0x922E0C, kStand);
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006CF950);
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
            Keep g0(0x921F94, 4);
            W32(0x921F94, soup());
            Keep g1(0x921F98, 4);
            W32(0x921F98, soup());
            Keep g2(0x921F9C, 4);
            W32(0x921F9C, soup());
            Keep g3(0x921FA0, 4);
            W32(0x921FA0, soup());
            Keep g4(0x921FA8, 4);
            W32(0x921FA8, soup());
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
            DT_CASE(c, base, 006D03A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D08D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D0950);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D0990);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D0A00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D0B10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D0BC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D0CF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D0D30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D0DB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D0DF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D0E80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D11B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D1530);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D1670);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D1710);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D18C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D1950);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 006D1A90);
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
            DT_CASE(c, base, 006D28E0);
        }
    }
}
