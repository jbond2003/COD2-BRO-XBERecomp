// made-up cases for the functions of agent 1, round 52 (src/decomp/script/libeator_a1_r52.cpp): each function gets the
// cases of its PROLOGUE or ORAN twin (rounds 38-48), with the twin's globals, keys and slots moved to the libeator function's own.

DT_FN(00567040) DT_FN(00567050) DT_FN(00567080) DT_FN(00567090) DT_FN(00567480) DT_FN(005678B0) DT_FN(00567940)
DT_FN(00567950) DT_FN(005679D0) DT_FN(00567A70) DT_FN(00567AA0) DT_FN(00567AB0) DT_FN(00567B10) DT_FN(0056A720)
DT_FN(0056A760) DT_FN(0056A7B0) DT_FN(0056A810) DT_FN(0056A850) DT_FN(0056A8B0) DT_FN(0056A8E0) DT_FN(0056A930)
DT_FN(0056A980) DT_FN(0056A9C0) DT_FN(0056AA20) DT_FN(0056AA70) DT_FN(0056AAB0) DT_FN(0056AB60) DT_FN(0056AB90)
DT_FN(0056ABD0) DT_FN(0056AD00) DT_FN(0056AD50) DT_FN(0056AE00) DT_FN(0056AE40) DT_FN(0056AEA0) DT_FN(0056AED0)
DT_FN(0056AF10) DT_FN(0056AFB0) DT_FN(0056B000) DT_FN(0056B060) DT_FN(0056B0B0) DT_FN(0056B110) DT_FN(0056B150)
DT_FN(0056B200) DT_FN(0056B250) DT_FN(0056B2B0) DT_FN(0056B300) DT_FN(0056B350) DT_FN(0056B3A0) DT_FN(0056B3E0)
DT_FN(0056B420) DT_FN(0056B470) DT_FN(0056B4D0) DT_FN(0056B520) DT_FN(0056B580) DT_FN(0056B630) DT_FN(0056B680)
DT_FN(0056B6C0) DT_FN(0056B720) DT_FN(0056B770) DT_FN(0056B7B0) DT_FN(0056B800) DT_FN(0056B860) DT_FN(0056B8A0)
DT_FN(0056B990) DT_FN(0056B9E0) DT_FN(0056BA40) DT_FN(0056BA90) DT_FN(0056BAF0) DT_FN(0056BB30) DT_FN(00574E40)
DT_FN(00574E70) DT_FN(00582150) DT_FN(00582180) DT_FN(00583530) DT_FN(0058E0B0) DT_FN(00598DC0) DT_FN(00599CE0)
DT_FN(0059D630) DT_FN(0059FD50) DT_FN(005ABBB0) DT_FN(005B4200) DT_FN(005B4220) DT_FN(005B4260) DT_FN(005B4690)
DT_FN(005B4A10) DT_FN(005B4A60) DT_FN(005B4A80) DT_FN(005B4AA0) DT_FN(005B4AC0) DT_FN(005B4B10) DT_FN(005B4BA0)
DT_FN(005B4BE0) DT_FN(005B4C00) DT_FN(005B4C40) DT_FN(005B4C80) DT_FN(005B4CA0) DT_FN(005B4D70) DT_FN(005B4E20)
DT_FN(005B4F10) DT_FN(005B4F40) DT_FN(005B4F80) DT_FN(005B5020) DT_FN(005B5090) DT_FN(005B5380) DT_FN(005B5420)
DT_FN(005B54A0) DT_FN(005B5510) DT_FN(005B5590) DT_FN(005B55A0) DT_FN(005B55B0) DT_FN(005B5660) DT_FN(005B5A40)
DT_FN(005B5AB0) DT_FN(005B5AF0) DT_FN(005B5B70) DT_FN(005B5C00) DT_FN(005B5C90) DT_FN(005B5D00) DT_FN(005B5D70)
DT_FN(005B5DF0) DT_FN(005B6310) DT_FN(005B63E0) DT_FN(005B64B0) DT_FN(005B6560) DT_FN(005B6610) DT_FN(005B66C0)
DT_FN(005B6770) DT_FN(005B6820) DT_FN(005B68D0) DT_FN(005B6980) DT_FN(005B6A30) DT_FN(005B6AF0) DT_FN(005B6B90)
DT_FN(005B6BD0) DT_FN(005B6C00) DT_FN(005B6C50) DT_FN(005B6C80) DT_FN(005B6CC0) DT_FN(005B6CF0) DT_FN(005B6DB0)
DT_FN(005B6E50) DT_FN(005B6E90) DT_FN(005B6EC0) DT_FN(005B6F10) DT_FN(005B6F40) DT_FN(005B6F80) DT_FN(005B6FB0)
DT_FN(005B7060) DT_FN(005B7110) DT_FN(005B71C0)

DT_SUITE(a1_r52) {
    using namespace dt;
    g_rng = 0xA1520052ull;  // the same cases whatever suites ran before
    X86Context c;
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    (void)kStand, (void)soup;
    for (int k = 0; k < 30; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00567040);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00567050);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00567080);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00567090);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00567480);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005678B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00567940);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00567950);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922160, 4);
            W32(0x922160, kStand);
            DT_CASE(c, base, 005679D0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00567A70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00567AA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00567AB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00567B10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056A720);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056A760);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 0056A7B0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056A810);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 0056A850);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056A8B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056A8E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056A930);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056A980);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 0056A9C0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056AA20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056AA70);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 0056AAB0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056AB60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056AB90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056ABD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056AD00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056AD50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056AE00);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 0056AE40);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056AEA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056AED0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056AF10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056AFB0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 0056B000);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B060);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 0056B0B0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B110);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 0056B150);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B200);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 0056B250);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B2B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B300);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B350);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B3A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B3E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B420);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 0056B470);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B4D0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 0056B520);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B580);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B630);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B680);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 0056B6C0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B720);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B7B0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 0056B800);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B860);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B8A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056B990);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 0056B9E0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056BA40);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 0056BA90);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056BAF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0056BB30);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921E54, 4);
            W32(0x921E54, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00574E40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921E54, 4);
            W32(0x921E54, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00574E70);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00582150);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00582180);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00583530);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0058E0B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00598DC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00599CE0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921E54, 4);
            W32(0x921E54, soup());
            Keep g1(0x921E58, 4);
            W32(0x921E58, soup());
            Keep g2(0x921E5C, 4);
            W32(0x921E5C, soup());
            Keep g3(0x921E60, 4);
            W32(0x921E60, soup());
            Keep g4(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g5(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g6(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g7(0x922EFC, 4);
            W32(0x922EFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t g : {0x921E5Cu, 0x921E60u}) { const uint32_t o = g_soup + 0x3F00 + (g & 4) * 2, v = o + 0x10; W32(v, kStand); W32(o, v); W32(g, Pick({0u, o})); }
            DT_CASE(c, base, 0059D630);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0059FD50);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921E54, 4);
            W32(0x921E54, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 005ABBB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup();
            W32(c.esp + 4, f), W32(c.esp + 8, f + 4 * (Rand() % 6)), W32(c.esp + 12, soup());
            DT_CASE(c, base, 005B4200);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B4220);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            W32(c.esp + 8, soup());
            W32(c.esp + 0xC, soup());
            W32(c.esp + 0x14, soup());
            DT_CASE(c, base, 005B4260);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 005B4690);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup();
            W32(c.esp + 4, f), W32(c.esp + 8, f + 4 * (Rand() % 6)), W32(c.esp + 12, soup() + 0x40);
            DT_CASE(c, base, 005B4A10);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B4A60);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 005B4A80);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 005B4AA0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B4AC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B4B10);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup();
            W32(c.esp + 4, f), W32(c.esp + 8, f + 4 * (Rand() % 6)), W32(c.esp + 12, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 005B4BA0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B4BE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B4C00);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, soup()), g_end_after = 2 + Rand() % 30;
            DT_CASE(c, base, 005B4C40);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B4C80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B4CA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B4D70);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 4 ? soup() : 0), W32(c.esp + 8, Rand() % 6), W32(c.esp + 12, soup());
            DT_CASE(c, base, 005B4E20);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B4F10);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup(), k = Rand() % 6, j = Rand() % (k + 1);
            W32(c.ecx + 8, f + 4 * k), W32(c.esp + 4, soup()), W32(c.esp + 8, f), W32(c.esp + 12, f + 4 * j);
            DT_CASE(c, base, 005B4F40);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B4F80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B5020);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B5090);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B5380);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B5420);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t b = Rand() % 4 ? soup() : 0;
            W32(c.ecx + 4, b), W32(c.ecx + 8, b ? b + 4 * (Rand() % 6) : 0), W32(c.esp + 4, Rand() % 8);
            DT_CASE(c, base, 005B54A0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B5510);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B5590);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B55A0);
        Soup(), SoupFrame(c, live), c.ecx = soup(), W32(c.esp + 4, soup()), W32(c.esp + 8, soup()), W32(c.esp + 12, soup()), g_end_after = 2 + Rand() % 30, DT_CASE(c, base, 005B55B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B5660);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B5A40);
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 005B5AB0);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 005B5AF0);
        }
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 005B5B70);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 005B5C00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B5C90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B5D00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B5D70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B5DF0);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 005B6310);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 005B63E0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921E84, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921E84, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005B64B0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921E88, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921E88, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005B6560);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921E8C, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921E8C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005B6610);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921E90, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921E90, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005B66C0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921E94, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921E94, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005B6770);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921E98, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921E98, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005B6820);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921E9C, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921E9C, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005B68D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921EA0, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921EA0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005B6980);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921E84, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921E84, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 005B6A30);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921E84, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921E84, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 005B6AF0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B6B90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B6BD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B6C00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B6C50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B6C80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B6CC0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921E94, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921E94, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 005B6CF0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921E94, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921E94, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 005B6DB0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B6E50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B6E90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B6EC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B6F10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B6F40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B6F80);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921EA4, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921EA4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005B6FB0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921EA8, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921EA8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005B7060);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921EAC, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921EAC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005B7110);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921E64, 4);
            Keep g1(0x921EB0, 4);
            W32(0x921E64, Rand() % 8);
            W32(0x921EB0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 005B71C0);
        }
    }
}
