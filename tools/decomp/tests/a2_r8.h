// made-up cases for a2 round 8 (src/decomp/script/g_script.cpp, "a2 round 8"): generated cases (dt::Soup) for each,
// with the script import slots the functions call through pointed at the stand-in of 0x11D640 (its log keeps what is
// passed, g_seq gives results), and hand cases for each function with a loop (below the generated ones).

DT_FN(001B0310) DT_FN(001B0550) DT_FN(001B1CA0) DT_FN(0018BBA0) DT_FN(001B7980) DT_FN(001ACD90) DT_FN(001DB860)
DT_FN(001DB4A0) DT_FN(001C35B0) DT_FN(001D7680) DT_FN(001C86E0) DT_FN(001D7280) DT_FN(001A1AA0) DT_FN(001A0940)
DT_FN(0019C800) DT_FN(001B1EE0) DT_FN(001C3390) DT_FN(0019D180) DT_FN(001DD180) DT_FN(001DD510) DT_FN(001BEA50)
DT_FN(001C1230) DT_FN(001B0070) DT_FN(001AC700) DT_FN(001AC470) DT_FN(001BA990) DT_FN(001CCA00) DT_FN(001B26C0)
DT_FN(0019D4E0) DT_FN(001B16A0) DT_FN(001ABFC0) DT_FN(001B1990) DT_FN(001CB7B0) DT_FN(001B0BB0) DT_FN(001C5C60)
DT_FN(001D5A50) DT_FN(001BF600) DT_FN(001C0F30) DT_FN(001B0790) DT_FN(001A6730) DT_FN(001D46C0) DT_FN(001ACF80)
DT_FN(001B7360) DT_FN(001B7670) DT_FN(001B2380) DT_FN(0019A5C0) DT_FN(001C1470) DT_FN(0019BF80)
DT_FN(001A1F50) DT_FN(001B0ED0) DT_FN(001C9FC0) DT_FN(0019C2C0) DT_FN(001A4620) DT_FN(001A75D0) DT_FN(001B2E20)
DT_FN(001A4700) DT_FN(001A7950) DT_FN(001A47B0) DT_FN(001B0AB0) DT_FN(001A4540) DT_FN(001B3250) DT_FN(001A7870)
DT_FN(001A96D0) DT_FN(001A98E0) DT_FN(001A99D0) DT_FN(001A7790) DT_FN(0019DA60) DT_FN(001A9AC0) DT_FN(001A97C0)
DT_FN(001C90C0)

DT_SUITE(a2_r8) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    Keep important(0x009236DC, 4);
    const uint32_t kSeq = 0x0011D640;
    const uint32_t imports[] = {
        0x0092216C, 0x00922188, 0x0092219C, 0x009221A0, 0x009221A4, 0x009221C4, 0x009221DC, 0x009221E0, 0x00922210,
        0x00922214, 0x0092221C, 0x00922220, 0x00922224, 0x0092222C, 0x00922230, 0x00922238, 0x00922240, 0x00922244,
        0x00922270, 0x00922274, 0x00922280, 0x00922290, 0x009222F0, 0x00922358, 0x009223C4, 0x009223D0, 0x00922408,
        0x009224D4, 0x00922528, 0x00922530, 0x00922540, 0x00922548, 0x00922564, 0x00922584, 0x00922590, 0x009225C8,
        0x009225CC, 0x009225D4, 0x009225D8, 0x009225DC, 0x009225E4, 0x009225EC, 0x009225F0, 0x009225F4, 0x0092263C,
        0x00922688, 0x0092269C, 0x009226B4, 0x009226D8, 0x009226DC, 0x009226F4, 0x00922720, 0x00922724, 0x0092272C,
        0x00922730, 0x00922738, 0x0092273C, 0x00922740, 0x00922748, 0x00922750, 0x00922754, 0x00922788, 0x009227A4,
        0x009227B8, 0x009227C0, 0x00922928, 0x00922AB8, 0x00922AC8, 0x00922B20, 0x00922B24, 0x00922BA0, 0x00922D08,
        0x00922D0C, 0x00922D20, 0x00922D24, 0x00922D30, 0x00922DC0, 0x00922DC4, 0x00922DF4, 0x00922E00};
    for (uint32_t s : imports) W32(s, kSeq);
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B0310);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B0550);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B1CA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018BBA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B7980);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001ACD90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DB860);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DB4A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C35B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001D7680);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C86E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001D7280);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A1AA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A0940);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019C800);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B1EE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C3390);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019D180);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DD180);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DD510);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BEA50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C1230);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B0070);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001AC700);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001AC470);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BA990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001CCA00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B26C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019D4E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B16A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001ABFC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B1990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001CB7B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B0BB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C5C60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001D5A50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BF600);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C0F30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B0790);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A6730);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001D46C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001ACF80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B7360);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B7670);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B2380);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019A5C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C1470);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019BF80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B0ED0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C9FC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019C2C0);
    }
    // hand cases: the functions with a loop, and BroScr_InitAnimScript (it calls through a field it reads)
    // a script array {data, capacity, size} of n words (pointers to zeros, small numbers or random words)
    const auto Words = [](uint32_t n) {
        const uint32_t d = Buf(n * 12 + 16);
        for (uint32_t i = 0; i < n * 3 + 4; i++) W32(d + i * 4, Pick({Buf(16, true), Rand() % 8, Rand()}));
        return d;
    };
    const auto Arr = [&](uint32_t n) {
        const uint32_t a = Buf(16);
        W32(a, Words(n)), W32(a + 4, n), W32(a + 8, n);
        return a;
    };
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
        // a random entry of the array (by value: data, capacity, size): the import's index in range or past it
        for (int f = 0; f < 3; f++) {
            Reset();
            const uint32_t n = Rand() % 5;
            Frame(c, live, {Rand(), Words(n), n, n, Rand()});
            g_seq = {Pick({0u, n ? Rand() % n : 0u, n, n + 1})};
            if (f == 0) DT_CASE(c, base, 001A4620);
            else if (f == 1) DT_CASE(c, base, 001A4700);
            else DT_CASE(c, base, 001A47B0);
        }
        // a thread or a notify on each entity of the array (the level object at [0x922ef8] or none)
        {
            Reset();
            W32(0x00922EF8, Pick({0u, Buf(0x40)}));
            Frame(c, live, {Arr(Rand() % 5), Rand(), Rand()});
            DT_CASE(c, base, 001A75D0);
            Reset();
            Frame(c, live, {Arr(Rand() % 5), Rand(), Rand()});
            DT_CASE(c, base, 001A7950);
        }
        // the three end notes: the string compare true or not in turn, true at the end
        {
            Reset();
            Frame(c, live, {Rand(), Rand(), Rand()});
            Seq(Rand() % 20, {0u, 1u, 0x100u, Rand()}, 1u, 40);
            DT_CASE(c, base, 001B2E20);
        }
        // the step run sounds: the note strings in turn (another, the two step notes, the three end notes), an
        // end note at the end
        {
            Reset();
            Frame(c, live, {Rand(), Rand(), Rand()});
            const uint32_t end = Word(Pick({0x199A4u, 0x9AA82FEEu, 0xCC5542ADu}));
            Seq(Rand() % 30, {Word(Rand()), Word(0x19785FFBu), Word(0x385CD0u), end, 0u}, end, 40);
            DT_CASE(c, base, 001B0AB0);
        }
        // the level's two entity arrays deleted (at +0x8c and +0x98, sizes at +0x94 and +0xa0)
        {
            Reset();
            const uint32_t lvl = Buf(0x200);
            const uint32_t n = Rand() % 5, m = Rand() % 5;
            W32(lvl + 0x8C, Words(n)), W32(lvl + 0x90, n), W32(lvl + 0x94, Pick({n, 0u, 0xFFFFFFFFu}));
            W32(lvl + 0x98, Words(m)), W32(lvl + 0x9C, m), W32(lvl + 0xA0, Pick({m, 0u, 0xFFFFFFFFu}));
            W32(0x00922EF8, Pick({lvl, lvl, 0u}));
            if (R32(0x00922EF8) == 0) W32(0x00922EF8, lvl);
            Frame(c, live, {Rand()});
            DT_CASE(c, base, 001A4540);
        }
        // the target chain: the entity test true for a while, then false
        {
            Reset();
            Frame(c, live, {Rand(), Rand()});
            Seq(Rand() % 25, {0u, 1u, Buf(16, true), Word(Buf(16, true)), Rand()}, 0u, 60);
            DT_CASE(c, base, 001B3250);
        }
        // the array without the entity: the entity at some places of the array or none
        for (int f = 0; f < 2; f++) {
            Reset();
            const uint32_t n = Rand() % 5, a = Arr(n), e = Rand();
            for (uint32_t i = 0; i < n; i++)
                if (Rand() % 2) W32(R32(a) + i * 4, e);
            Frame(c, live, {Pick({Arr(0), Buf(16, true)}), a, e, Pick({Arr(0), Buf(16, true)})});
            W32(c.esp + 4, Buf(16, true)), W32(c.esp + 8, a), W32(c.esp + 12, e);
            if (f == 0) DT_CASE(c, base, 001A7790);
            else DT_CASE(c, base, 001A7870);
        }
        // the shuffles: each random index in range or past the end
        for (int f = 0; f < 5; f++) {
            Reset();
            const uint32_t n = Rand() % 5, a = Arr(n);
            Frame(c, live, {a, a, Rand()});
            Seq(40, {0u, n ? Rand() % n : 0u, n ? n - 1 : 0u, n}, 0u, 10);
            if (f == 0) DT_CASE(c, base, 001A96D0);
            else if (f == 1) DT_CASE(c, base, 001A98E0);
            else if (f == 2) DT_CASE(c, base, 001A99D0);
            else if (f == 3) DT_CASE(c, base, 001A9AC0);
            else DT_CASE(c, base, 001A97C0);
        }
        // shoot count times: count 1 .. 4 (0 or less: none)
        {
            Reset();
            Frame(c, live, {Rand(), Rand(), Pick({0u, 1u, 2u, 4u, 0xFFFFFFFFu})});
            DT_CASE(c, base, 0019DA60);
        }
        // the crouch run: the stance and the move strings in turn, a stance that ends it at the end
        {
            Reset();
            Frame(c, live, {Rand(), Rand()});
            Seq(Rand() % 30,
                {0xC1165808u, 0x70B89A4u, 0x738B1A5u, Word(0x385D90u), Word(0x3A09EBu), Word(0x1C6CEu), Word(0)},
                0u, 40);
            DT_CASE(c, base, 001C90C0);
        }
        // the anim script set up: each field read a block of its own (the function sets some), all holding the
        // stand-in's address (the field's function) or all zeros
        {
            Reset();
            const bool zero = Rand() % 3 == 0;
            Frame(c, live, {Rand(), Rand()});
            g_seq.clear();
            for (int i = 0; i < 100; i++) {
                const uint32_t b = Buf(0x10, true);
                if (!zero)
                    for (uint32_t o = 0; o < 0x10; o += 4) W32(b + o, kSeq);
                g_seq.push_back(b);
            }
            DT_CASE(c, base, 001A1F50);
        }
    }
}
