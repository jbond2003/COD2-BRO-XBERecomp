// made-up cases for the functions of src/decomp/a1_r30.cpp whose branches the search (autotest.py) does not reach:
// the vector field test, whose later components are only compared when the first ones equal the undefined vector
// (0x922EB8), and the float field tests (0x922EAC) with the value equal to the undefined float or not. The entity
// check (slot 0x922214) is pointed at the stand-in of 0x11D640 and the table and key lookups (0x11DB20, 0x11DB70)
// are stood in, all three with their eax from g_seq.

DT_FN(0012BD50) DT_FN(0012B5D0) DT_FN(0012C060) DT_FN(0012C9D0) DT_FN(0012E030)

DT_SUITE(a1_r30) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    const uint32_t kSeq = 0x0011D640;
    for (int k = 0; k < 300; k++) {
        W32(0x00922214, kSeq);
        // the undefined values: as they were, 0, or another value
        if (Rand() % 3 == 0) W32(0x00922EB8, Rand() % 2 ? 0u : Bits(RandF(-100.0f, 100.0f)));
        if (Rand() % 3 == 0) W32(0x00922EAC, Rand() % 2 ? 0u : Bits(RandF(-100.0f, 100.0f)));
        for (const uint32_t a : {0x0012BD50u, 0x0012B5D0u, 0x0012C060u, 0x0012C9D0u, 0x0012E030u}) {
            Reset();
            const uint32_t u = R32(a == 0x0012BD50u ? 0x00922EB8u : 0x00922EACu), val = Buf(0x10), cell = Buf(4);
            W32(cell, val);
            for (uint32_t i = 0; i < 3; i++)
                W32(val + i * 4, Rand() % 4 ? u : Pick({Bits(RandF(-100.0f, 100.0f)), 0u, 0x80000000u, 0x7FC00000u}));
            // the float tests read the value itself from the cell: the cell holds the float, not a pointer
            if (a != 0x0012BD50u) W32(cell, R32(val));
            // valid entity, a table, the key found (or each missing now and then)
            g_seq = {Rand() % 8 ? 1u : 0u, Rand() % 8 ? Buf(0x10) : 0u, Rand() % 8 ? cell : 0u};
            Frame(c, live, {Buf(4), Rand()});
            switch (a) {
            case 0x0012BD50u: DT_CASE(c, base, 0012BD50); break;
            case 0x0012B5D0u: DT_CASE(c, base, 0012B5D0); break;
            case 0x0012C060u: DT_CASE(c, base, 0012C060); break;
            case 0x0012C9D0u: DT_CASE(c, base, 0012C9D0); break;
            default: DT_CASE(c, base, 0012E030); break;
            }
            g_seq.clear();
        }
    }
}

// the global sweep: each function below run with the .data globals it reads (listed) set to varied values -
// as they were, 0, small numbers, -1, floats and odd floats, pointers into a soup, random words - so a change
// that only shows when such a global is not 0 (a scale, a fraction, a flag) cannot hide; args from SoupFrame, with an entity handle among the first three, and the stood-in callees'
// results (g_seq) a soup pointer or 0

DT_FN(0012A6D0) DT_FN(0012A710) DT_FN(0012A770) DT_FN(0012A7B0) DT_FN(0012A8A0) DT_FN(0012A8E0) DT_FN(0012A940)
DT_FN(0012A980) DT_FN(0012AAC0) DT_FN(0012AB00) DT_FN(0012ADD0) DT_FN(0012AE10) DT_FN(0012AFA0) DT_FN(0012AFE0)
DT_FN(0012B040) DT_FN(0012B090) DT_FN(0012B2B0) DT_FN(0012B300) DT_FN(0012B360) DT_FN(0012B3A0) DT_FN(0012B6F0)
DT_FN(0012B730) DT_FN(0012B830) DT_FN(0012B8D0) DT_FN(0012B910) DT_FN(0012B9B0) DT_FN(0012B9F0) DT_FN(0012BA50)
DT_FN(0012BA90) DT_FN(0012BE50) DT_FN(0012BEB0) DT_FN(0012BF00) DT_FN(0012BF60) DT_FN(0012BFB0) DT_FN(0012C0F0)
DT_FN(0012C130) DT_FN(0012C310) DT_FN(0012C360) DT_FN(0012C3C0) DT_FN(0012C400) DT_FN(0012C460) DT_FN(0012C4A0)
DT_FN(0012C500) DT_FN(0012C540) DT_FN(0012C5A0) DT_FN(0012C5F0) DT_FN(0012C650) DT_FN(0012C6A0) DT_FN(0012CA60)
DT_FN(0012CAB0) DT_FN(0012CB10) DT_FN(0012CB50) DT_FN(0012CCD0) DT_FN(0012CD20) DT_FN(0012CD80) DT_FN(0012CDC0)
DT_FN(0012CE20) DT_FN(0012CE70) DT_FN(0012CED0) DT_FN(0012CF20) DT_FN(0012D0C0) DT_FN(0012D100) DT_FN(0012D210)
DT_FN(0012D260) DT_FN(0012D370) DT_FN(0012D3B0) DT_FN(0012D410) DT_FN(0012D450) DT_FN(0012D600) DT_FN(0012D650)
DT_FN(0012D6B0) DT_FN(0012D700) DT_FN(0012D760) DT_FN(0012D7A0) DT_FN(0012D800) DT_FN(0012D850) DT_FN(0012D960)
DT_FN(0012D9B0) DT_FN(0012DA50) DT_FN(0012DAB0) DT_FN(0012DAF0) DT_FN(0012DBE0) DT_FN(0012DCE0) DT_FN(0012DD90)
DT_FN(0012DDF0) DT_FN(0012DE40) DT_FN(0012DEA0) DT_FN(0012DEE0) DT_FN(0012DF80) DT_FN(0012E0C0)

DT_SUITE(a1_r30_globals) {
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
    // ScrField_Default_7212D405: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A6D0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_7212D405: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A710);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_A027AABF: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A770);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_A027AABF: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A7B0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_93C3CF6C: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A8A0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_93C3CF6C: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A8E0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_D553F35A: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A940);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_D553F35A: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A980);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_484FD687: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012AAC0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_484FD687: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012AB00);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_B42C3B83: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012ADD0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_B42C3B83: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012AE10);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_382B25: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012AFA0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_382B25: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012AFE0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_98D8D171: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B040);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_98D8D171: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B090);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_C0F54BD3: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B2B0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_C0F54BD3: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B300);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_70C2E5BB: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B360);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_70C2E5BB: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B3A0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_3873520A: 922EAC
    {
        const uint32_t gl[] = {0x00922EACu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B5D0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_5F01D656: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B6F0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_5F01D656: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B730);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_8473DD9D: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B830);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_B8826C68: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B8D0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_B8826C68: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B910);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_5903940: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B9B0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_5903940: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012B9F0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_B31E91B0: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012BA50);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_B31E91B0: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012BA90);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_E2E8D8A5: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012BD50);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_380A75C4: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012BE50);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_C0F54BD2: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012BEB0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_C0F54BD2: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012BF00);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_DDFA2C42: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012BF60);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_DDFA2C42: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012BFB0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_B873524F: 922EAC
    {
        const uint32_t gl[] = {0x00922EACu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C060);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_9AEC9C1A: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C0F0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_9AEC9C1A: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C130);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_AA3CDDDE: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C310);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_AA3CDDDE: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C360);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_4C7E3571: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C3C0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_4C7E3571: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C400);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_916AA46C: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C460);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_916AA46C: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C4A0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_7AB1FDF4: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C500);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_7AB1FDF4: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C540);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_339844: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C5A0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_339844: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C5F0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_1EA97196: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C650);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_1EA97196: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C6A0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_766FE577: 922EAC
    {
        const uint32_t gl[] = {0x00922EACu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012C9D0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_2CDBAAD4: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012CA60);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_2CDBAAD4: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012CAB0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_9C0E3C3D: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012CB10);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_9C0E3C3D: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012CB50);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_D57E151D: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012CCD0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_D57E151D: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012CD20);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_872C50BF: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012CD80);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_872C50BF: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012CDC0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_718B2C3: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012CE20);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_718B2C3: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012CE70);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_34314719: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012CED0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_34314719: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012CF20);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_5CD3D8B8: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D0C0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_5CD3D8B8: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D100);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_DBCF23C0: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D210);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_DBCF23C0: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D260);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_7212D513: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D370);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_7212D513: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D3B0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_EA4A313A: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D410);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_EA4A313A: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D450);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_8903EF3C: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D600);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_8903EF3C: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D650);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_788065EB: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D6B0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_788065EB: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D700);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_1CCAAAF3: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D760);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_1CCAAAF3: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D7A0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_88260B0D: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D800);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_88260B0D: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D850);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_AC835695: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D960);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_AC835695: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012D9B0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_147BEB00: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012DA50);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_4D917BA7: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012DAB0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_4D917BA7: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012DAF0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_1E46F957: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012DBE0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_FC14A52: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012DCE0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_2EECEFB8: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012DD90);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_D8E13E71: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012DDF0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_D8E13E71: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012DE40);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_8C05EF86: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012DEA0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_8C05EF86: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012DEE0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_54E90118: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012DF80);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_166FE566: 922EAC
    {
        const uint32_t gl[] = {0x00922EACu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012E030);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_6F63273: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012E0C0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
}
