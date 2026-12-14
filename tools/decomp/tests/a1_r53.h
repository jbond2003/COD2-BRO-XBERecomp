// made-up cases for the functions of agent 1, round 53 (src/decomp/script/gela_a1_r53.cpp): each function gets the
// cases of its PROLOGUE or ORAN twin (rounds 38-48), with the twin's globals, keys and slots moved to the gela function's own.

DT_FN(005B7DA0) DT_FN(005B7DB0) DT_FN(005B8710) DT_FN(005B8EB0) DT_FN(005BAF10) DT_FN(005BC6B0) DT_FN(005BC790)
DT_FN(005BC7A0) DT_FN(005BC920) DT_FN(005BC950) DT_FN(005BC960) DT_FN(005BC9C0) DT_FN(005C2760) DT_FN(005C27B0)
DT_FN(005C27F0) DT_FN(005C28C0) DT_FN(005C2900) DT_FN(005D5490) DT_FN(005D54C0) DT_FN(005DD310) DT_FN(005DD340)
DT_FN(005DD670) DT_FN(005FA8A0) DT_FN(005FBFD0) DT_FN(00602260) DT_FN(00602310) DT_FN(00602330) DT_FN(00602430)
DT_FN(006024A0) DT_FN(00602510) DT_FN(00602620) DT_FN(00602640) DT_FN(00602650) DT_FN(00602670) DT_FN(006029C0)
DT_FN(00602A40) DT_FN(00602B40) DT_FN(00602C70) DT_FN(00602CF0) DT_FN(00602D10) DT_FN(00602D70) DT_FN(00602D90)
DT_FN(00602DE0) DT_FN(00602E90) DT_FN(00602F40) DT_FN(00602FF0) DT_FN(006030A0) DT_FN(00603150) DT_FN(00603200)
DT_FN(006032B0) DT_FN(00603360) DT_FN(00603420) DT_FN(006034C0) DT_FN(00603500) DT_FN(00603530) DT_FN(00603580)
DT_FN(006035B0) DT_FN(006035F0) DT_FN(00603620) DT_FN(006036E0) DT_FN(00603780) DT_FN(006037C0) DT_FN(006037F0)
DT_FN(00603840) DT_FN(00603870) DT_FN(006038B0) DT_FN(006038E0) DT_FN(00603990) DT_FN(00603A40) DT_FN(00603AF0)

DT_SUITE(a1_r53) {
    using namespace dt;
    g_rng = 0xA1530053ull;  // the same cases whatever suites ran before
    X86Context c;
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    (void)kStand, (void)soup;
    for (int k = 0; k < 30; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B7DA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B7DB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B8710);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005B8EB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005BAF10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005BC6B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005BC790);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005BC7A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005BC920);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005BC950);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005BC960);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005BC9C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005C2760);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005C27B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005C27F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005C28C0);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 005C2900);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005D5490);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922214, 4);
            W32(0x922214, kStand);
            DT_CASE(c, base, 005D54C0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005DD310);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x922540, 4);
            W32(0x922540, kStand);
            DT_CASE(c, base, 005DD340);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005DD670);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 005FA8A0);
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x921EBC, 4);
            W32(0x921EBC, soup());
            Keep g1(0x921EC0, 4);
            W32(0x921EC0, soup());
            Keep g2(0x921EC4, 4);
            W32(0x921EC4, soup());
            Keep g3(0x921EC8, 4);
            W32(0x921EC8, soup());
            Keep g4(0x922EE0, 4);
            W32(0x922EE0, soup());
            Keep g5(0x922EE4, 4);
            W32(0x922EE4, soup());
            Keep g6(0x922EF8, 4);
            W32(0x922EF8, soup());
            Keep g7(0x922EFC, 4);
            W32(0x922EFC, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            for (uint32_t g : {0x921EC4u, 0x921EC8u}) { const uint32_t o = g_soup + 0x3F00 + (g & 4) * 2, v = o + 0x10; W32(v, kStand); W32(o, v); W32(g, Pick({0u, o})); }
            DT_CASE(c, base, 005FBFD0);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 00602260);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 00602310);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = g_soup + (Rand() % 0x3F00 & ~3u);
            W32(c.ecx + 4, kStand);
            DT_CASE(c, base, 00602330);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00602430);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 006024A0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00602510);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00602620);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00602640);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00602650);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00602670);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006029C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00602A40);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            DT_CASE(c, base, 00602B40);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00602C70);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00602CF0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00602D10);
        {
            Soup(), SoupFrame(c, live);
            Keep s0(0x92292C, 4);
            W32(0x92292C, kStand);
            DT_CASE(c, base, 00602D70);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00602D90);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921ED4, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921ED4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00602DE0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921ED8, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921ED8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00602E90);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921EDC, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921EDC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00602F40);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921EE0, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921EE0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00602FF0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921EE4, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921EE4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006030A0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921EE8, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921EE8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00603150);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921EEC, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921EEC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00603200);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921EF0, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921EF0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006032B0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921ED4, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921ED4, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00603360);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921ED4, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921ED4, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00603420);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006034C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00603500);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00603530);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00603580);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006035B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006035F0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921EE4, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921EE4, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00603620);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921EE4, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921EE4, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 006036E0);
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00603780);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006037C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006037F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00603840);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00603870);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 006038B0);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921EF4, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921EF4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 006038E0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921EF8, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921EF8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00603990);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921EFC, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921EFC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00603A40);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921ECC, 4);
            Keep g1(0x921F00, 4);
            W32(0x921ECC, Rand() % 8);
            W32(0x921F00, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00603AF0);
        }
    }
}
