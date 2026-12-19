// made-up cases for the functions of agent 1, round 68 (src/decomp/script/*_a1_r68.cpp): each copy gets the cases
// of the function it copies, with that function's addresses moved to the copy's own.

DT_FN(00784F10) DT_FN(00785850) DT_FN(0077D260) DT_FN(00797DF0) DT_FN(0079C290)

DT_SUITE(a1_r68) {
    using namespace dt;
    g_rng = 0xA1680068ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    const uint32_t fs0 = R32(live.fs_base);  // the live SEH chain head
    (void)kStand, (void)soup, (void)fs0;
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00784F10);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep g0(0x922078, 4);
            W32(0x922078, soup());
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00785850);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0077D260);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 00797DF0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, soup()}));
            DT_CASE(c, base, 0079C290);
        }
    }
}
