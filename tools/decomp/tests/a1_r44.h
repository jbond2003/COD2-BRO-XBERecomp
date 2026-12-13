// made-up cases for the functions of agent 1, round 44 (src/decomp/script/prologue_a1_r44.cpp): soup frames (ecx a
// pointer into the soup, stand-in answers with zeros among them). The level functions get the level object pointer
// (0x921CBC, kept) a soup block and their stand-ins' answers (the tables' entries they write through, dt::g_seq) soup
// blocks; the animation dispatchers' type is one of the three they test or another word.

DT_FN(0041B800) DT_FN(0041B8A0) DT_FN(004275F0) DT_FN(00427710) DT_FN(00437BB0) DT_FN(0044ED20) DT_FN(0044F4B0)
DT_FN(0044F5D0) DT_FN(004592D0) DT_FN(00459680) DT_FN(00459F60) DT_FN(004612F0) DT_FN(00466240)

DT_SUITE(a1_r44) {
    using namespace dt;
    g_rng = 0xA1440044ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Pick({0x3B8FE918u, 0xC8A6BE0Eu, 0xEF77C779u, Rand()}));
            DT_CASE(c, base, 0041B800);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Pick({0x3B8FE918u, 0xC8A6BE0Eu, 0xEF77C779u, Rand()}));
            DT_CASE(c, base, 0041B8A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep lv(0x921CBC, 4);
            W32(0x921CBC, soup());
            for (int i = 0; i < 12; i++) g_seq.push_back(soup());
            W32(c.esp + 4, soup());
            DT_CASE(c, base, 004275F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep lv(0x921CBC, 4);
            W32(0x921CBC, soup());
            for (int i = 0; i < 12; i++) g_seq.push_back(soup());
            W32(c.esp + 4, soup());
            DT_CASE(c, base, 00427710);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep lv(0x921CBC, 4);
            W32(0x921CBC, Rand() % 4 ? soup() : 0);
            for (int i = 0; i < 12; i++) g_seq.push_back(soup());
            DT_CASE(c, base, 00437BB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep lv(0x921CBC, 4);
            W32(0x921CBC, soup());
            for (int i = 0; i < 12; i++) g_seq.push_back(soup());
            DT_CASE(c, base, 0044ED20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep lv(0x921CBC, 4);
            W32(0x921CBC, soup());
            for (int i = 0; i < 12; i++) g_seq.push_back(soup());
            DT_CASE(c, base, 0044F4B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep lv(0x921CBC, 4);
            W32(0x921CBC, soup());
            for (int i = 0; i < 12; i++) g_seq.push_back(soup());
            DT_CASE(c, base, 0044F5D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            DT_CASE(c, base, 004592D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            DT_CASE(c, base, 00459680);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            DT_CASE(c, base, 00459F60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            DT_CASE(c, base, 004612F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            DT_CASE(c, base, 00466240);
        }
    }
}
