// made-up cases for a2 round 10 (src/decomp/script/g_script.cpp, "a2 round 10"): every function has a loop, so all
// are hand cases: the script import slots the functions call through pointed at the stand-in of 0x11D640 (its log
// keeps what is passed, g_seq gives results), the first results zero or picked from a pool, then results that end
// the loop.

DT_FN(001A1680) DT_FN(001DCE30) DT_FN(001D93B0) DT_FN(001B6AB0) DT_FN(001CD080) DT_FN(001C6840)

DT_SUITE(a2_r10) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    Keep important(0x009236DC, 4);
    const uint32_t kSeq = 0x0011D640;
    const uint32_t imports[] = {
        0x00922168, 0x0092216C, 0x00922188, 0x0092218C, 0x009221A4, 0x009221DC, 0x00922214, 0x0092222C, 0x00922230,
        0x009223C4, 0x00922408, 0x00922528, 0x009225D4, 0x009225DC, 0x009225E0, 0x009225E4, 0x00922614, 0x0092263C,
        0x00922690, 0x0092269C, 0x009226F4, 0x00922714, 0x0092278C, 0x00922928, 0x00922B20, 0x00922BA0, 0x00922C68,
        0x00922D30, 0x00922DC0, 0x00922DC4, 0x00922E00};
    for (uint32_t s : imports) W32(s, kSeq);
    const auto Word = [](uint32_t v) {
        const uint32_t p = Buf(16, true);
        W32(p, v);
        return p;
    };
    // g_seq: zeros first (often), then count results picked from the pool, then the closing results (so a loop
    // ends); the loop must end before call 39, where the stand-in log wraps round and the call numbers start again,
    // so count is small
    const auto Seq = [](uint32_t count, std::initializer_list<uint32_t> pool, uint32_t close, uint32_t nclose) {
        g_seq.clear();
        const uint32_t z = Rand() % 2 ? Rand() % 6 : 0;
        for (uint32_t i = 0; i < z; i++) g_seq.push_back(0);
        for (uint32_t i = 0; i < count; i++) g_seq.push_back(pool.begin()[Rand() % pool.size()]);
        for (uint32_t i = 0; i < nclose; i++) g_seq.push_back(close);
    };
    for (int k = 0; k < 60; k++) {
        // the order is the DT_FN order; the closing result ends each one's loop: 0 for the enemy still seen
        // (0x194180), the cover and aim checks, the step and the bolt pulls; 1 for
        // the combat main's done test (0x1cdb60)
        const uint32_t close[] = {0u, 1u, 0u, 0u, 0u, 0u};
        for (int f = 0; f < 6; f++) {
            Soup();
            Frame(c, live, {Buf(64), SoupArg(), SoupArg(), SoupArg()});
            Seq(Rand() % 12,
                {0u, 1u, 2u, 0x100u, 0x7FFFFFFFu, 0x80000000u, Rand(), Bits(RandF(-10.0f, 10.0f)), Word(0),
                 Word(Rand()), 0xC1165808u, 0x738B1A5u, 0x70B89A4u},
                close[f], 40);
            if (f == 0) DT_CASE(c, base, 001A1680);
            else if (f == 1) DT_CASE(c, base, 001DCE30);
            else if (f == 2) DT_CASE(c, base, 001D93B0);
            else if (f == 3) DT_CASE(c, base, 001B6AB0);
            else if (f == 4) DT_CASE(c, base, 001CD080);
            else DT_CASE(c, base, 001C6840);
        }
    }
}
