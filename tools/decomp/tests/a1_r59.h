// made-up cases for the functions of agent 1, round 59 (src/decomp/script/buchholz_a1_r59.cpp): each function gets the
// cases of its PROLOGUE or ORAN twin (rounds 38-48), with the twin's globals, keys and slots moved to the buchholz function's own.

DT_FN(0075FF80) DT_FN(0075FF90) DT_FN(0075FFF0) DT_FN(00760000) DT_FN(00760010) DT_FN(00760020) DT_FN(00760030)
DT_FN(00760040) DT_FN(00760050) DT_FN(007600F0) DT_FN(00760100) DT_FN(00760110) DT_FN(007613F0) DT_FN(00761400)
DT_FN(00763400) DT_FN(00763450) DT_FN(00763480) DT_FN(007634D0) DT_FN(00763530) DT_FN(00763580) DT_FN(007635E0)
DT_FN(00763690) DT_FN(007636D0) DT_FN(00763720) DT_FN(007637C0) DT_FN(00763810) DT_FN(00763860) DT_FN(007638A0)
DT_FN(00763900) DT_FN(00763940) DT_FN(00763980) DT_FN(007639C0) DT_FN(00763A20) DT_FN(00763A60) DT_FN(00763AC0)
DT_FN(00763B10) DT_FN(00763B70) DT_FN(00763BA0) DT_FN(00763BD0) DT_FN(00763C20) DT_FN(00763C80) DT_FN(00763D60)
DT_FN(00763DA0) DT_FN(00763E00) DT_FN(00763E50) DT_FN(00763E90) DT_FN(00763ED0) DT_FN(007683B0) DT_FN(0076DB50)
DT_FN(0076DB80) DT_FN(0076DBF0) DT_FN(0076DC20) DT_FN(0076DC50) DT_FN(00777240) DT_FN(0077AB10) DT_FN(0077E870)
DT_FN(0077F650) DT_FN(0077FC90) DT_FN(0077FE60) DT_FN(00780D30) DT_FN(00781680) DT_FN(007824B0) DT_FN(007831E0)
DT_FN(0078A400) DT_FN(0078A690) DT_FN(0078A6E0) DT_FN(0078A7F0) DT_FN(0078A840) DT_FN(0078A8E0) DT_FN(0078AA40)
DT_FN(0078AAB0) DT_FN(0078AB20) DT_FN(0078ABC0) DT_FN(0078ABF0) DT_FN(0078AC70) DT_FN(0078AC90) DT_FN(0078ACB0)
DT_FN(0078ACC0) DT_FN(0078ADB0) DT_FN(0078ADE0) DT_FN(0078AE20) DT_FN(0078AE60) DT_FN(0078AE80) DT_FN(0078AEC0)
DT_FN(0078AEF0) DT_FN(0078B0A0) DT_FN(0078B130) DT_FN(0078B180) DT_FN(0078B1E0) DT_FN(0078B340) DT_FN(0078B3C0)
DT_FN(0078B3E0) DT_FN(0078B6A0) DT_FN(0078B6D0) DT_FN(0078B770) DT_FN(0078B800) DT_FN(0078B840) DT_FN(0078B8E0)
DT_FN(0078B980) DT_FN(0078B9D0) DT_FN(0078BA40) DT_FN(0078BD30) DT_FN(0078BDD0) DT_FN(0078BE70) DT_FN(0078BF10)
DT_FN(0078BFB0) DT_FN(0078C0E0) DT_FN(0078C3A0) DT_FN(0078C420) DT_FN(0078C4A0) DT_FN(0078C4B0) DT_FN(0078C4C0)
DT_FN(0078C630) DT_FN(0078C6A0) DT_FN(0078C720) DT_FN(0078C8B0) DT_FN(0078C930) DT_FN(0078C9B0) DT_FN(0078CB30)
DT_FN(0078D290) DT_FN(0078D300) DT_FN(0078D440) DT_FN(0078D500) DT_FN(0078D540) DT_FN(0078D580) DT_FN(0078D680)
DT_FN(0078D710) DT_FN(0078D830) DT_FN(0078D8A0) DT_FN(0078D910) DT_FN(0078D980) DT_FN(0078DA00) DT_FN(0078DA80)
DT_FN(0078E280) DT_FN(0078E350) DT_FN(0078E740) DT_FN(0078E7F0) DT_FN(0078E8A0) DT_FN(0078E950) DT_FN(0078EA00)
DT_FN(0078EAB0) DT_FN(0078EB60) DT_FN(0078EC10) DT_FN(0078EDA0) DT_FN(0078EE60) DT_FN(0078EF00) DT_FN(0078EF40)
DT_FN(0078EF70) DT_FN(0078EFC0) DT_FN(0078EFF0) DT_FN(0078F030) DT_FN(0078F060) DT_FN(0078F120) DT_FN(0078F1C0)
DT_FN(0078F200) DT_FN(0078F230) DT_FN(0078F280) DT_FN(0078F2B0) DT_FN(0078F2F0) DT_FN(0078F320) DT_FN(0078F3D0)
DT_FN(0078F480) DT_FN(0078F530)

DT_SUITE(a1_r59) {
    using namespace dt;
    g_rng = 0xA1590059ull;  // the same cases whatever suites ran before
    X86Context c;
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    (void)kStand, (void)soup;
    for (int k = 0; k < 30; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075FF80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075FF90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0075FFF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00760000);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00760010);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00760020);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00760030);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00760040);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922160, 4);
            W32(0x922160, kStand);
            DT_CASE(c, base, 00760050);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007600F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00760100);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00760110);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007613F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92250C, 4);
            W32(0x92250C, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00761400);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763400);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763450);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763480);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 007634D0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763530);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            c.esi = soup();
            DT_CASE(c, base, 00763580);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007635E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763690);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007636D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763720);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 007637C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763810);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763860);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 007638A0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763900);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763940);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763980);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 007639C0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763A20);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00763A60);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763AC0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00763B10);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763B70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763BA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763BD0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00763C20);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763C80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763D60);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 00763DA0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763E00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763E50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763E90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00763ED0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007683B0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0076DB50);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 0076DB80);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0076DBF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0076DC20);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 0076DC50);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00777240);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0077AB10);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0077E870);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            Keep g1(0x92207C, 4);
            W32(0x92207C, soup());
            Keep g2(0x922080, 4);
            W32(0x922080, soup());
            Keep g3(0x922084, 4);
            W32(0x922084, soup());
            Keep g4(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g5(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g6(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g7(0x922EFC, 4);
            W32(0x922EFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t g : {0x922080u, 0x922084u}) { const uint32_t o = g_soup + 0x3F00 + (g & 4) * 2, v = o + 0x10; W32(v, kStand); W32(o, v); W32(g, Pick({0u, o})); }
            DT_CASE(c, base, 0077F650);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0077FC90);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0077FE60);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00780D30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00781680);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007824B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 007831E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup();
            W32(c.esp + 4, f), W32(c.esp + 8, f + 4 * (Rand() % 6)), W32(c.esp + 12, soup());
            DT_CASE(c, base, 0078A400);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 0078A690);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 0078A6E0);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 0078A7F0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0078A840);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0078A8E0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0078AA40);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0078AAB0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0078AB20);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup();
            W32(c.esp + 4, f), W32(c.esp + 8, f + 4 * (Rand() % 6)), W32(c.esp + 12, soup() + 0x40);
            DT_CASE(c, base, 0078ABC0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0078ABF0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0078AC70);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0078AC90);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078ACB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078ACC0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup();
            W32(c.esp + 4, f), W32(c.esp + 8, f + 4 * (Rand() % 6)), W32(c.esp + 12, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 0078ADB0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, soup()), g_end_after = 2 + Rand() % 30;
            DT_CASE(c, base, 0078ADE0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078AE20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078AE60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078AE80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078AEC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078AEF0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t src = soup(), cap = Rand() % 6;
            W32(c.ecx, Rand() % 2 ? soup() : 0), W32(src, soup()), W32(src + 4, cap), W32(src + 8, Rand() % 4 ? Rand() % (cap + 1) : 0);
            W32(c.esp + 4, src), g_seq.assign(2, soup());
            DT_CASE(c, base, 0078B0A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 4 ? soup() : 0), W32(c.esp + 8, Rand() % 6), W32(c.esp + 12, soup());
            DT_CASE(c, base, 0078B130);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078B180);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078B1E0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0078B340);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 0078B3C0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078B3E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078B6A0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0078B6D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 0078B770);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup(), k = Rand() % 6, j = Rand() % (k + 1);
            W32(c.ecx + 8, f + 4 * k), W32(c.esp + 4, soup()), W32(c.esp + 8, f), W32(c.esp + 12, f + 4 * j);
            DT_CASE(c, base, 0078B800);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            DT_CASE(c, base, 0078B840);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078B8E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078B980);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078B9D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078BA40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078BD30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078BDD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078BE70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078BF10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078BFB0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t b = Rand() % 4 ? soup() : 0;
            W32(c.ecx + 4, b), W32(c.ecx + 8, b ? b + 4 * (Rand() % 6) : 0), W32(c.esp + 4, Rand() % 8);
            DT_CASE(c, base, 0078C0E0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078C3A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078C420);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078C4A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078C4B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078C4C0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t b = Rand() % 4 ? soup() : 0;
            W32(c.ecx + 4, b), W32(c.ecx + 8, b ? b + 4 * (Rand() % 6) : 0), W32(c.esp + 4, Rand() % 8);
            DT_CASE(c, base, 0078C630);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078C6A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078C720);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078C8B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078C930);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078C9B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078CB30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078D290);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078D300);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078D440);
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 0078D500);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 0078D540);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 0078D580);
        }
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 0078D680);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 0078D710);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078D830);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078D8A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078D910);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078D980);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078DA00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078DA80);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 0078E280);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 0078E350);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220A0, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220A0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0078E740);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220A4, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220A4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0078E7F0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220A8, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220A8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0078E8A0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220AC, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220AC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0078E950);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220B0, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220B0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0078EA00);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220B4, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220B4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0078EAB0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220B8, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220B8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0078EB60);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220BC, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220BC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0078EC10);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220A0, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220A0, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 0078EDA0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220A0, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220A0, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 0078EE60);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078EF00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078EF40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078EF70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078EFC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078EFF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F030);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220B0, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220B0, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 0078F060);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220B0, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220B0, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 0078F120);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F1C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F230);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F280);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F2B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0078F2F0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220C8, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220C8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0078F320);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220CC, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220CC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0078F3D0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220D0, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220D0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0078F480);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x922088, 4);
            Keep g1(0x9220D4, 4);
            W32(0x922088, Rand() % 8);
            W32(0x9220D4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 0078F530);
        }
    }
}
