// made-up cases for a2 round 9 (src/decomp/script/g_script.cpp, "a2 round 9"): generated cases (dt::Soup) for the
// functions without a loop, with the script import slots the functions call through pointed at the stand-in of
// 0x11D640 (its log keeps what is passed, g_seq gives results), and hand cases for each function with a loop, whose
// g_seq ends with results that end the loop.

DT_FN(001CEE30) DT_FN(001CF120) DT_FN(001CF290) DT_FN(001CF400) DT_FN(001BF8B0) DT_FN(001D78A0) DT_FN(001C6EA0)
DT_FN(001C9370) DT_FN(001DB090) DT_FN(001D9750)

DT_SUITE(a2_r9) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    Keep important(0x009236DC, 4);
    const uint32_t kSeq = 0x0011D640;
    const uint32_t imports[] = {
        0x00922188, 0x009221A4, 0x0092222C, 0x009225C8, 0x009225D8, 0x009225DC, 0x009225E0, 0x009225E4, 0x00922690,
        0x009226A8, 0x009226AC, 0x009226F8, 0x00922714, 0x0092271C, 0x00922740, 0x00922DC0};
    for (uint32_t s : imports) W32(s, kSeq);
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001CEE30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001CF120);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001CF290);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001CF400);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BF8B0);
        // no loop (its back jump goes into a tail that returns)
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C9370);
    }
    // hand cases: the functions with a loop
    // g_seq: count results picked from the pool, then the closing results (so a loop ends); count stays well below
    // 39, where the stand-in log wraps round and the call numbers start again
    const auto Seq = [](uint32_t count, std::initializer_list<uint32_t> pool, uint32_t close, uint32_t nclose) {
        g_seq.clear();
        for (uint32_t i = 0; i < count; i++) g_seq.push_back(pool.begin()[Rand() % pool.size()]);
        for (uint32_t i = 0; i < nclose; i++) g_seq.push_back(close);
    };
    const auto Word = [](uint32_t v) {
        const uint32_t p = Buf(16, true);
        W32(p, v);
        return p;
    };
    for (int k = 0; k < 60; k++) {
        // the cover stand idle: the idle step while [0x92271c] gives nonzero, zero at the end
        {
            Soup();
            Frame(c, live, {SoupArg(), SoupArg()});
            Seq(Rand() % 25, {0u, 1u, 0x100u, Rand(), Word(0)}, 0u, 40);
            DT_CASE(c, base, 001D78A0);
        }
        // aim until it can shoot: the can-shoot test and [0x92271c] zero for a while, nonzero at the end
        {
            Soup();
            Frame(c, live, {SoupArg(), SoupArg()});
            Seq(Rand() % 25, {0u, 0u, 1u, 0x100u, Rand(), Bits(RandF(-10.0f, 10.0f))}, 1u, 40);
            DT_CASE(c, base, 001C6EA0);
        }
        // the pose to prone crawl: the stance and the pose tests in turn
        {
            Soup();
            Frame(c, live, {SoupArg(), SoupArg()});
            Seq(Rand() % 25,
                {0xC1165808u, 0x738B1A5u, 0x70B89A4u, Word(0x385D90u), Word(0x3A09EBu), Word(0x1C6CEu), 0u, 1u},
                Pick({0u, 1u}), 40);
            DT_CASE(c, base, 001C9370);
        }
        // stop crouched and idle: the move and pose tests, the twitch picked while the random number is under 50,
        // a large number at the end; the second case with the three move tests (0x1a1600, 0x1a0f70, 0x1a1510) mostly
        // false, so the stance ([0x922dc0]) and the pose tests (0x190dd0, 0x190070, 0x191d10) are reached
        for (int f = 0; f < 2; f++) {
            Soup();
            Frame(c, live, {SoupArg(), SoupArg()});
            Seq(Rand() % 25, {0u, 1u, 49u, 50u, 0x80000000u, 0xC1165808u, 0x738B1A5u, 0x70B89A4u, Rand()},
                0x7FFFFFFFu, 40);
            if (f == 1) {
                const uint32_t head[] = {Pick({0u, 0u, 0u, 1u}), Pick({0u, 0u, 1u}), Pick({0u, 0u, 1u}),
                                         Pick({0u, 0xC1165808u, 0x738B1A5u, 0x70B89A4u, Rand()}), Pick({0u, 1u}),
                                         Pick({0u, 1u}), Pick({0u, 1u}), Pick({0u, 1u}), Pick({0u, 1u})};
                for (uint32_t i = 0; i < 9; i++) g_seq[i] = head[i];
            }
            DT_CASE(c, base, 001DB090);
        }
        // the cover prone idle: field 0x738b1a5 and the cover check nonzero for a while, zero at the end
        {
            Soup();
            Frame(c, live, {SoupArg(), SoupArg()});
            Seq(Rand() % 25, {0u, 1u, 0x100u, 0x101u, Rand(), Word(0x833B84u), Bits(RandF(-10.0f, 10.0f))}, 0u, 40);
            DT_CASE(c, base, 001D9750);
        }
    }
}
