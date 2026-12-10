// made-up cases for the functions of src/decomp/a1_r31.cpp whose branches the search (autotest.py) does not reach,
// or whose results follow a global only on one branch: the string array release with arrays of 0 to 8 strings (or
// none), and the class pickers with the class test (slot 0x922DC0, pointed at the stand-in of 0x11D640, its eax
// from g_seq) giving either class or another, and the model globals (0x8CF4B0, 0x8CE5C8) and heights varied.

DT_FN(00135FB0) DT_FN(00130950) DT_FN(001372B0)

DT_SUITE(a1_r31) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    Keep models(0x008CE5C8, 4);
    Keep models2(0x008CF4B0, 4);
    const uint32_t kSeq = 0x0011D640;
    for (int k = 0; k < 300; k++) {
        // the string array: data (or none), a count of 0 to 8, the string argument
        {
            Reset();
            const uint32_t n = Rand() % 9, data = Rand() % 6 ? Buf(n * 4 + 4) : 0u;
            for (uint32_t i = 0; data && i < n; i++) W32(data + i * 4, Rand() % 2 ? Buf(8) : 0u);
            Frame(c, live, {Rand(), data, Rand(), n, Buf(8)});
            DT_CASE(c, base, 00135FB0);
        }
        // the class pickers: either class or another, the models varied
        W32(0x00922DC0, kSeq);
        W32(0x008CF4B0, Pick({0u, 1u, Rand(), Bits(RandF(-100.0f, 100.0f))}));
        W32(0x008CE5C8, Pick({0u, 1u, Rand(), Bits(RandF(-100.0f, 100.0f))}));
        for (const uint32_t a : {0x00130950u, 0x001372B0u}) {
            Reset();
            const uint32_t cls = Pick({0x070B89A4u, 0xC1165808u, Rand()});
            g_seq = {cls, cls};
            Frame(c, live, {Rand(), Bits(RandF(-500.0f, 500.0f)), Bits(RandF(-500.0f, 500.0f)), Bits(RandF(-500.0f, 500.0f)),
                            Rand(), Bits(RandF(-500.0f, 500.0f)), Bits(RandF(-500.0f, 500.0f)), Bits(RandF(-500.0f, 500.0f))});
            if (a == 0x00130950u) DT_CASE(c, base, 00130950);
            else DT_CASE(c, base, 001372B0);
            g_seq.clear();
        }
    }
}

// the global sweep: each function below run with the .data globals it reads (listed) set to varied values -
// as they were, 0, small numbers, -1, floats and odd floats, pointers into a soup, random words - so a change
// that only shows when such a global is not 0 (a scale, a fraction, a flag) cannot hide; args from SoupFrame, with an entity handle among the first three, and the stood-in callees'
// results (g_seq) a soup pointer or 0

DT_FN(0012E380) DT_FN(0012E3D0) DT_FN(0012E430) DT_FN(0012E470) DT_FN(0012E4D0) DT_FN(0012E600) DT_FN(0012E640)
DT_FN(0012E6A0) DT_FN(0012E6F0) DT_FN(0012E840) DT_FN(0012E880) DT_FN(0012E8E0) DT_FN(0012E930) DT_FN(0012EAD0)
DT_FN(0012EB20) DT_FN(0012EB80) DT_FN(0012EC70) DT_FN(0012ECB0) DT_FN(0012EE70) DT_FN(0012EEB0) DT_FN(0012EF10)
DT_FN(0012EF60) DT_FN(0012EFC0) DT_FN(0012F010) DT_FN(0012F070) DT_FN(0012F0C0) DT_FN(0012F120) DT_FN(0012F160)
DT_FN(0012F840) DT_FN(0012FD50) DT_FN(0012FF00) DT_FN(00130DF0) DT_FN(00130EE0) DT_FN(00130FC0) DT_FN(00132410)
DT_FN(00132830) DT_FN(00132A00) DT_FN(00132A50) DT_FN(00132B40) DT_FN(00132BB0) DT_FN(00132C80) DT_FN(00132D50)
DT_FN(00134BE0) DT_FN(00134C40) DT_FN(00137370)

DT_SUITE(a1_r31_globals) {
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
    // ScrField_Default_18B0887B: 922ED0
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
            DT_CASE(c, base, 0012E380);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_18B0887B: 922ED0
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
            DT_CASE(c, base, 0012E3D0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_2F66B4D8: 922EC0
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
            DT_CASE(c, base, 0012E430);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_2F66B4D8: 922EC0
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
            DT_CASE(c, base, 0012E470);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_C904BB71: 922EC0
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
            DT_CASE(c, base, 0012E4D0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_185CAC5B: 922EC0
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
            DT_CASE(c, base, 0012E600);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_185CAC5B: 922EC0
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
            DT_CASE(c, base, 0012E640);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_185DADCA: 922ED0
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
            DT_CASE(c, base, 0012E6A0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_185DADCA: 922ED0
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
            DT_CASE(c, base, 0012E6F0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_B330B301: 922EC0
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
            DT_CASE(c, base, 0012E840);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_B330B301: 922EC0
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
            DT_CASE(c, base, 0012E880);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_217D7784: 922ED0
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
            DT_CASE(c, base, 0012E8E0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_217D7784: 922ED0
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
            DT_CASE(c, base, 0012E930);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_262B2A4B: 922ED0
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
            DT_CASE(c, base, 0012EAD0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_262B2A4B: 922ED0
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
            DT_CASE(c, base, 0012EB20);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_B2F8556F: 922ED0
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
            DT_CASE(c, base, 0012EB80);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_86550BE: 922EC0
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
            DT_CASE(c, base, 0012EC70);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_86550BE: 922EC0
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
            DT_CASE(c, base, 0012ECB0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_CD84C908: 922EC0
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
            DT_CASE(c, base, 0012EE70);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_CD84C908: 922EC0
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
            DT_CASE(c, base, 0012EEB0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_E29137E5: 922ED0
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
            DT_CASE(c, base, 0012EF10);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_E29137E5: 922ED0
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
            DT_CASE(c, base, 0012EF60);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_75C85F71: 922ED0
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
            DT_CASE(c, base, 0012EFC0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_75C85F71: 922ED0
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
            DT_CASE(c, base, 0012F010);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_C54B0523: 922ED0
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
            DT_CASE(c, base, 0012F070);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_C54B0523: 922ED0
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
            DT_CASE(c, base, 0012F0C0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_A8CE4655: 922EC0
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
            DT_CASE(c, base, 0012F120);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_A8CE4655: 922EC0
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
            DT_CASE(c, base, 0012F160);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_A027AABF_12F840: 922EC0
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
            DT_CASE(c, base, 0012F840);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_185DADCA_12FD50: 922ED0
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
            DT_CASE(c, base, 0012FD50);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_5903940_12FF00: 922EC0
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
            DT_CASE(c, base, 0012FF00);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_PickTeamParams: 8CE5C8 8CF4B0
    {
        const uint32_t gl[] = {0x008CE5C8u, 0x008CF4B0u};
        uint32_t was[2];
        for (int i = 0; i < 2; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 2; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00130950);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Mission_ArgsCall_130DF0: 922EAC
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
            DT_CASE(c, base, 00130DF0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_ArgsCall_130EE0: 922EAC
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
            DT_CASE(c, base, 00130EE0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_ArgsCall_130FC0: 922EAC 922EB8
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB8u};
        uint32_t was[2];
        for (int i = 0; i < 2; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 2; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00130FC0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_56AED3DA_132410: 922EC0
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
            DT_CASE(c, base, 00132410);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_5CD3D8B8_132830: 922EC0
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
            DT_CASE(c, base, 00132830);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_5CD3D8B8_132A00: 922EC0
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
            DT_CASE(c, base, 00132A00);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_217D7784_132A50: 922ED0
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
            DT_CASE(c, base, 00132A50);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_Call128430_Undef: 922EA4 922EB8
    {
        const uint32_t gl[] = {0x00922EA4u, 0x00922EB8u};
        uint32_t was[2];
        for (int i = 0; i < 2; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 2; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00132B40);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Mission_Call128430_EntPos: 922EA4 922EB8
    {
        const uint32_t gl[] = {0x00922EA4u, 0x00922EB8u};
        uint32_t was[2];
        for (int i = 0; i < 2; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 2; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00132BB0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Mission_Call128430_EntPosArg: 922EB8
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
            DT_CASE(c, base, 00132C80);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_Call128430: 922EA4
    {
        const uint32_t gl[] = {0x00922EA4u};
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
            DT_CASE(c, base, 00132D50);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_7AB1FDF4_134BE0: 922EC0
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
            DT_CASE(c, base, 00134BE0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_4D917BA7_134C40: 922EC0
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
            DT_CASE(c, base, 00134C40);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_PickTeamParams2: 8CE5C8 8CF4B0
    {
        const uint32_t gl[] = {0x008CE5C8u, 0x008CF4B0u};
        uint32_t was[2];
        for (int i = 0; i < 2; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 2; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 001372B0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Mission_CallPickTeamParams: 922EAC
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
            DT_CASE(c, base, 00137370);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
}
