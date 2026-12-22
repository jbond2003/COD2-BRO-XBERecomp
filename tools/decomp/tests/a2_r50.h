// made-up cases for the functions of agent 2, round 50 (src/decomp/script/*_a2_r50.cpp): soup frames (ecx a pointer
// into the soup), with every script interface slot the function calls (0x922xxx) and a functor's function (+4)
// pointed at a stand-in (0x44ED20, pops nothing), so no engine code runs on made-up arguments, and the globals it
// reads or writes kept and set to soup blocks. The stand-ins answer 0 or a soup block (dt::g_seq).

DT_FN(00444FC0)

DT_SUITE(a2_r50) {
    using namespace dt;
    g_rng = 0xA2500050ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    constexpr uint32_t kStand = 0x0044ED20;  // a stood-in function (pops nothing)
    const uint32_t fs0 = R32(live.fs_base);  // the live SEH chain head
    (void)fs0, (void)kStand;
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            Keep s0(0x92216C, 4);
            W32(0x92216C, kStand);
            Keep s1(0x9221E4, 4);
            W32(0x9221E4, kStand);
            Keep s2(0x92222C, 4);
            W32(0x92222C, kStand);
            Keep s3(0x922230, 4);
            W32(0x922230, kStand);
            Keep s4(0x9222F0, 4);
            W32(0x9222F0, kStand);
            Keep s5(0x922548, 4);
            W32(0x922548, kStand);
            Keep s6(0x9227C0, 4);
            W32(0x9227C0, kStand);
            Keep s7(0x922928, 4);
            W32(0x922928, kStand);
            Keep g0(0x921CBC, 4);
            W32(0x921CBC, Pick({0u, soup()}));
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, soup(), soup()}));
            g_end_after = 36;  // a wait loop, stood in, ends at the 36th stand-in call
            { const double st = double(int32_t(Rand() % 2000) - 1000) / 8.0; for (int i = 0; i < 8; i++) c.st[i] = st; }  // the x87 stack a stood-in float callee leaves: one value whichever slot is read
            Keep fsk(live.fs_base, 4);  // the SEH chain head, from a run ended early left stale
            W32(live.fs_base, fs0);
            DT_CASE(c, base, 00444FC0);
        }
    }
}
