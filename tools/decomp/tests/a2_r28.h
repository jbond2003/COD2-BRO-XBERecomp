// made-up cases for the functions of agent 2, round 28 (src/decomp/script/*_a2_r28.cpp): soup frames (ecx a pointer
// into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function (+4)
// pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes kept and set to soup blocks. The stand-ins answer 0 or a soup block (dt::g_seq).

DT_FN(0073D4F0) DT_FN(0073D5B0) DT_FN(0073D7D0) DT_FN(0073DCF0) DT_FN(0073DDF0) DT_FN(0073EDA0) DT_FN(0073EF00)
DT_FN(0073F340) DT_FN(0073F390) DT_FN(0073F3E0) DT_FN(0073F430) DT_FN(0073F480) DT_FN(0073F710) DT_FN(0073F770)
DT_FN(0073F7A0) DT_FN(0073F7F0) DT_FN(0073F840) DT_FN(0073FBA0) DT_FN(0073FBF0) DT_FN(00741DE0) DT_FN(007421E0)
DT_FN(00742EC0) DT_FN(00742FE0) DT_FN(00743060) DT_FN(007430C0) DT_FN(007431C0) DT_FN(007432A0) DT_FN(00743AF0)
DT_FN(007455B0) DT_FN(00745628) DT_FN(007456F9) DT_FN(007481D0) DT_FN(00749150) DT_FN(00749740) DT_FN(0074A3E0)
DT_FN(0074A5D0) DT_FN(0074A790) DT_FN(0074AD70) DT_FN(0074BFF0) DT_FN(0074C950) DT_FN(0074CA70) DT_FN(0074CAE0)
DT_FN(0074CC30) DT_FN(0074CCB0) DT_FN(0074CD30) DT_FN(0074CDB0) DT_FN(0074CE30) DT_FN(0074D910) DT_FN(00758940)
DT_FN(0075A5D0) DT_FN(0075CA20) DT_FN(0075E680) DT_FN(0075EBB0) DT_FN(0075FB90) DT_FN(0078F920) DT_FN(0078F940)
DT_FN(00790C60) DT_FN(00790F40) DT_FN(00791030) DT_FN(00791220) DT_FN(00791320) DT_FN(007920D0) DT_FN(007921B0)
DT_FN(007924A0) DT_FN(007925F0) DT_FN(007926A0) DT_FN(00792A10) DT_FN(007940D0) DT_FN(00794CA0) DT_FN(00794E20)
DT_FN(00794FE0) DT_FN(00795580) DT_FN(00795770) DT_FN(007958D0) DT_FN(00796410) DT_FN(00796640) DT_FN(00796AE0)
DT_FN(007973E0) DT_FN(00797420) DT_FN(007979A0) DT_FN(0079B570) DT_FN(0079C510) DT_FN(0079C6A0) DT_FN(0079CA10)
DT_FN(0079CC40) DT_FN(0079CCE0) DT_FN(0079EB20) DT_FN(0079EC20) DT_FN(0079F4C0) DT_FN(0079F6B0) DT_FN(0079F8E0)
DT_FN(007A3D10) DT_FN(007A50F0) DT_FN(007A6D80) DT_FN(007A89A0) DT_FN(007A9C90)

DT_SUITE(a2_r28) {
    using namespace dt;
    g_rng = 0xA2280028ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922160, 4);
            W32(0x922160, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073D4F0);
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
            DT_CASE(c, base, 0073D5B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922494, 4);
            W32(0x922494, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073D7D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x9222B4, 4);
            W32(0x9222B4, kStand);
            Keep s2(0x9222D0, 4);
            W32(0x9222D0, kStand);
            Keep s3(0x922AB8, 4);
            W32(0x922AB8, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073DCF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s1(0x9222C4, 4);
            W32(0x9222C4, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073DDF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073EDA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x922B20, 4);
            W32(0x922B20, kStand);
            Keep s2(0x922B24, 4);
            W32(0x922B24, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073EF00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073F340);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073F390);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073F3E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073F430);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073F480);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073F710);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073F770);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073F7A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073F7F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073F840);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073FBA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0073FBF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C4, 4);
            W32(0x9221C4, kStand);
            Keep s1(0x92250C, 4);
            W32(0x92250C, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00741DE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922494, 4);
            W32(0x922494, kStand);
            Keep s1(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s2(0x922548, 4);
            W32(0x922548, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007421E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92290C, 4);
            W32(0x92290C, kStand);
            Keep s1(0x92291C, 4);
            W32(0x92291C, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00742EC0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CC350, 4);
            W32(0x8CC350, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00742FE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CC350, 4);
            W32(0x8CC350, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00743060);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CC350, 4);
            W32(0x8CC350, soup());
            Keep g1(0x8CC35C, 4);
            W32(0x8CC35C, soup());
            Keep g2(0x8CC368, 4);
            W32(0x8CC368, soup());
            Keep g3(0x8CC374, 4);
            W32(0x8CC374, soup());
            Keep g4(0x8CC380, 4);
            W32(0x8CC380, soup());
            Keep g5(0x8CC38C, 4);
            W32(0x8CC38C, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007430C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222B0, 4);
            W32(0x9222B0, kStand);
            Keep s2(0x9222D0, 4);
            W32(0x9222D0, kStand);
            Keep s3(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007431C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007432A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00743AF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 007455B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00745628);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 007456F9);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s1(0x922210, 4);
            W32(0x922210, kStand);
            Keep s2(0x922214, 4);
            W32(0x922214, kStand);
            Keep s3(0x922688, 4);
            W32(0x922688, kStand);
            Keep s4(0x922DF4, 4);
            W32(0x922DF4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 007481D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s1(0x9223D0, 4);
            W32(0x9223D0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00749150);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00749740);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x922444, 4);
            W32(0x922444, kStand);
            Keep s4(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0074A3E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            Keep s1(0x922518, 4);
            W32(0x922518, kStand);
            Keep s2(0x922520, 4);
            W32(0x922520, kStand);
            Keep s3(0x922B54, 4);
            W32(0x922B54, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 0074A5D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0074A790);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0074AD70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0074BFF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0074C950);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0074CA70);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0074CAE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0074CC30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0074CCB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0074CD30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0074CDB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0074CE30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0074D910);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00758940);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221CC, 4);
            W32(0x9221CC, kStand);
            Keep s2(0x9226F8, 4);
            W32(0x9226F8, kStand);
            Keep s3(0x9227F4, 4);
            W32(0x9227F4, kStand);
            Keep s4(0x9227FC, 4);
            W32(0x9227FC, kStand);
            Keep s5(0x922928, 4);
            W32(0x922928, kStand);
            Keep s6(0x922AB8, 4);
            W32(0x922AB8, kStand);
            Keep s7(0x922AC0, 4);
            W32(0x922AC0, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            Keep g1(0x922044, 4);
            W32(0x922044, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0075A5D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0075CA20);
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
            Keep g0(0x922030, 4);
            W32(0x922030, soup());
            Keep g1(0x922034, 4);
            W32(0x922034, soup());
            Keep g2(0x922038, 4);
            W32(0x922038, soup());
            Keep g3(0x92203C, 4);
            W32(0x92203C, soup());
            Keep g4(0x922044, 4);
            W32(0x922044, soup());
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
            DT_CASE(c, base, 0075E680);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0075EBB0);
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
            DT_CASE(c, base, 0075FB90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0078F920);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0078F940);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s1(0x922234, 4);
            W32(0x922234, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00790C60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s1(0x922234, 4);
            W32(0x922234, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00790F40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep s1(0x922234, 4);
            W32(0x922234, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00791030);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep g0(0x9220EC, 4);
            W32(0x9220EC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00791220);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922414, 4);
            W32(0x922414, kStand);
            Keep g0(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00791320);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s2(0x922D54, 4);
            W32(0x922D54, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007920D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x9223A0, 4);
            W32(0x9223A0, kStand);
            Keep s2(0x922D54, 4);
            W32(0x922D54, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007921B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CC9D0, 4);
            W32(0x8CC9D0, soup());
            Keep g1(0x8CC9DC, 4);
            W32(0x8CC9DC, soup());
            Keep g2(0x8CC9E8, 4);
            W32(0x8CC9E8, soup());
            Keep g3(0x8CC9F4, 4);
            W32(0x8CC9F4, soup());
            Keep g4(0x8CCA00, 4);
            W32(0x8CCA00, soup());
            Keep g5(0x8CCA0C, 4);
            W32(0x8CCA0C, soup());
            Keep g6(0x8CCA18, 4);
            W32(0x8CCA18, soup());
            Keep g7(0x8CCA24, 4);
            W32(0x8CCA24, soup());
            Keep g8(0x8CCA30, 4);
            W32(0x8CCA30, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007924A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CC9C4, 4);
            W32(0x8CC9C4, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 007925F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CC9C4, 4);
            W32(0x8CC9C4, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007926A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s1(0x922214, 4);
            W32(0x922214, kStand);
            Keep s2(0x922234, 4);
            W32(0x922234, kStand);
            Keep s3(0x922574, 4);
            W32(0x922574, kStand);
            Keep s4(0x9227B0, 4);
            W32(0x9227B0, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00792A10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007940D0);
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
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            Keep g1(0x9220EC, 4);
            W32(0x9220EC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00794CA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00794E20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92268C, 4);
            W32(0x92268C, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            Keep g1(0x9220EC, 4);
            W32(0x9220EC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00794FE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x9223D4, 4);
            W32(0x9223D4, kStand);
            Keep s2(0x922558, 4);
            W32(0x922558, kStand);
            Keep s3(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00795580);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00795770);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007958D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221BC, 4);
            W32(0x9221BC, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x922494, 4);
            W32(0x922494, kStand);
            Keep s3(0x9224A4, 4);
            W32(0x9224A4, kStand);
            Keep s4(0x9224A8, 4);
            W32(0x9224A8, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00796410);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922444, 4);
            W32(0x922444, kStand);
            Keep s3(0x922B20, 4);
            W32(0x922B20, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00796640);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922210, 4);
            W32(0x922210, kStand);
            Keep s1(0x9223D0, 4);
            W32(0x9223D0, kStand);
            Keep s2(0x922558, 4);
            W32(0x922558, kStand);
            Keep s3(0x922B90, 4);
            W32(0x922B90, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            Keep g1(0x922EB8, 4);
            W32(0x922EB8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 00796AE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007973E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00797420);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922688, 4);
            W32(0x922688, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007979A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92220C, 4);
            W32(0x92220C, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079B570);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079C510);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x922540, 4);
            W32(0x922540, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079C6A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079CA10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep s3(0x922C5C, 4);
            W32(0x922C5C, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079CC40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x9221A4, 4);
            W32(0x9221A4, kStand);
            Keep s1(0x9221C0, 4);
            W32(0x9221C0, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079CCE0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x922544, 4);
            W32(0x922544, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079EB20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221DC, 4);
            W32(0x9221DC, kStand);
            Keep s2(0x922540, 4);
            W32(0x922540, kStand);
            Keep s3(0x922544, 4);
            W32(0x922544, kStand);
            Keep s4(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079EC20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079F4C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079F6B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            Keep g1(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079F8E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922170, 4);
            W32(0x922170, kStand);
            Keep s2(0x922928, 4);
            W32(0x922928, kStand);
            Keep s3(0x922B94, 4);
            W32(0x922B94, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            Keep g1(0x922EB4, 4);
            W32(0x922EB4, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007A3D10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x8CC934, 4);
            W32(0x8CC934, soup());
            Keep g1(0x8CC940, 4);
            W32(0x8CC940, soup());
            Keep g2(0x8CC94C, 4);
            W32(0x8CC94C, soup());
            Keep g3(0x8CC958, 4);
            W32(0x8CC958, soup());
            Keep g4(0x8CC964, 4);
            W32(0x8CC964, soup());
            Keep g5(0x8CC970, 4);
            W32(0x8CC970, soup());
            Keep g6(0x8CC97C, 4);
            W32(0x8CC97C, soup());
            Keep g7(0x8CC988, 4);
            W32(0x8CC988, soup());
            Keep g8(0x8CC994, 4);
            W32(0x8CC994, soup());
            Keep g9(0x8CC9A0, 4);
            W32(0x8CC9A0, soup());
            Keep g10(0x9220D8, 4);
            W32(0x9220D8, soup());
            Keep g11(0x922EC0, 4);
            W32(0x922EC0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007A50F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            g_end_after = 30;
            DT_CASE(c, base, 007A6D80);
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
            Keep g0(0x9220D8, 4);
            W32(0x9220D8, soup());
            Keep g1(0x9220DC, 4);
            W32(0x9220DC, soup());
            Keep g2(0x9220E0, 4);
            W32(0x9220E0, soup());
            Keep g3(0x9220E4, 4);
            W32(0x9220E4, soup());
            Keep g4(0x9220EC, 4);
            W32(0x9220EC, soup());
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
            DT_CASE(c, base, 007A89A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922EC0, 4);
            W32(0x922EC0, soup());
            Keep g1(0x922ED0, 4);
            W32(0x922ED0, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007A9C90);
        }
    }
}
