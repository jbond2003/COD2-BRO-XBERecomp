// made-up cases for the functions of src/decomp/a1_r34.cpp whose branches the search (autotest.py) does not reach:
// the functor start with the allocation failing or not (the allocator slot 0x922928 at the stand-in of 0x11D640,
// its eax from g_seq) and the thread start (0x92216C) at the same stand-in, whose log keeps what is passed.

DT_FN(0017B050)

DT_SUITE(a1_r34) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    const uint32_t kSeq = 0x0011D640;
    for (int k = 0; k < 300; k++) {
        W32(0x00922928, kSeq), W32(0x0092216C, kSeq);
        Reset();
        g_seq = {Rand() % 3 ? Buf(0x2C) : 0u, Rand()};
        Frame(c, live, {Rand(), Rand(), Bits(RandF(-100.0f, 100.0f)), Bits(RandF(-100.0f, 100.0f)),
                        Bits(RandF(-100.0f, 100.0f)), Rand(), Rand(), Rand(), Rand(), Rand(), Rand(), Rand(), Rand()});
        DT_CASE(c, base, 0017B050);
        g_seq.clear();
    }
}

// the global sweep: each function below run with the .data globals it reads (listed) set to varied values -
// as they were, 0, small numbers, -1, floats and odd floats, pointers into a soup, random words - so a change
// that only shows when such a global is not 0 (a scale, a fraction, a flag) cannot hide; args from SoupFrame, with an entity handle among the first three, and the stood-in callees'
// results (g_seq) a soup pointer or 0

DT_FN(0017AC70) DT_FN(0017ED70)

DT_SUITE(a1_r34_globals) {
    using namespace dt;
    X86Context c;
    Keep data(0x00897240, 0x0098FB80 - 0x00897240);
    const auto G = [](uint32_t was) -> uint32_t {
        switch (Rand() % 10) {
        case 0: return was;
        case 1: return 0;
        case 2: return 1 + Rand() % 15;
        case 3: return 0xFFFFFFFFu;
        case 4: return Bits(RandF(-1000.0f, 1000.0f));
        case 5: return Bits(OddFloat());
        case 6: case 7: return SoupArg();
        default: return Rand() % 16 ? Rand() % 256 : Rand();
        }
    };
    // an entity in a random slot of the handle table (0x97a968: entity, serial) whose data is in the soup, its handle
    // put in some of the first three stack arguments
    const auto Ent = [](X86Context& c) {
        const uint32_t i = Rand() % 0x540, serial = Rand() % 0x100000;
        W32(0x0097A968 + i * 8, g_soup + ((Rand() % 0x4000) & ~3u));
        W32(0x0097A96C + i * 8, serial);
        for (uint32_t j = 1; j <= 3; j++)
            if (Rand() % 2) W32(c.esp + 4 * j, serial << 12 | i);
    };
    // ScrArgs5_Init: 922EAC 922EC0
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EC0u};
        uint32_t was[2];
        for (int i = 0; i < 2; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 2; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0017AC70);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // ScrTable_GetVecOrAdd: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0017ED70);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
}
