// made-up cases for the functions of src/decomp/a1_r33.cpp: the global sweep alone (the branches the search does
// not reach are the level pointer (0x922EE0) being 0, which the sweep sets). A stood-in callee's log entry keeps
// its first six stack arguments, and arguments 7-16 folded into its esp word (dtest.h), so a value a wrapper passes
// deeper (the undefined float and vector pushed first for 0x15F380) is compared too: a planted change in 0x164F20's
// ninth argument was caught in 300 of 300 cases (before that fold it was not).

// the global sweep: each function below run with the .data globals it reads (listed) set to varied values -
// as they were, 0, small numbers, -1, floats and odd floats, pointers into a soup, random words - so a change
// that only shows when such a global is not 0 (a scale, a fraction, a flag) cannot hide; args from SoupFrame, with an entity handle among the first three, and the stood-in callees'
// results (g_seq) a soup pointer or 0

DT_FN(00160010) DT_FN(00160030) DT_FN(001600A0) DT_FN(00163980) DT_FN(00164F20) DT_FN(00164FB0) DT_FN(00165030)
DT_FN(001650A0) DT_FN(00165210) DT_FN(00165290) DT_FN(001652F0) DT_FN(00165350) DT_FN(001660B0) DT_FN(001660E0)
DT_FN(00166170) DT_FN(001661D0) DT_FN(00166260) DT_FN(001662D0) DT_FN(00166350) DT_FN(001663E0) DT_FN(00166450)
DT_FN(001664D0) DT_FN(00166550) DT_FN(001682C0) DT_FN(0016F6B0) DT_FN(0016F790) DT_FN(0016F870) DT_FN(00170600)
DT_FN(00171450) DT_FN(00171920) DT_FN(00172440) DT_FN(00172560) DT_FN(00172680) DT_FN(001751B0) DT_FN(00175320)
DT_FN(00175370) DT_FN(001753C0) DT_FN(00175410) DT_FN(00175460) DT_FN(00178E70) DT_FN(00178ED0) DT_FN(00178F30)
DT_FN(00178FD0) DT_FN(00179070)

DT_SUITE(a1_r33_globals) {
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
    // Mission_Call15C390_Level: 922E88
    {
        const uint32_t gl[] = {0x00922E88u};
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
            DT_CASE(c, base, 00160010);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_LevelCheck438C482F_Day: 922EE0
    {
        const uint32_t gl[] = {0x00922EE0u};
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
            DT_CASE(c, base, 00160030);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_LevelCheck438C482F_Day2: 922EE0
    {
        const uint32_t gl[] = {0x00922EE0u};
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
            DT_CASE(c, base, 001600A0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_LevelCheck438C482F_Day3: 922EE0
    {
        const uint32_t gl[] = {0x00922EE0u};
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
            DT_CASE(c, base, 00163980);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call15F380_Args_164F20: 922EAC 922EB8
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB8u};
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
            DT_CASE(c, base, 00164F20);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call15F380_Args_164FB0: 922EAC 922EB8
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB8u};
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
            DT_CASE(c, base, 00164FB0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call15F380_Args_165030: 922EB8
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
            DT_CASE(c, base, 00165030);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call15F380_EntOrigin: 922EB8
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
            DT_CASE(c, base, 001650A0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call15F720_Args_165210: 922E88 922EAC 922EB4 922EB8
    {
        const uint32_t gl[] = {0x00922E88u, 0x00922EACu, 0x00922EB4u, 0x00922EB8u};
        uint32_t was[4];
        for (int i = 0; i < 4; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 4; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00165210);
            g_seq.clear();
        }
        for (int i = 0; i < 4; i++) W32(gl[i], was[i]);
    }
    // Call15F720_Args_165290: 922EAC 922EB4
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u};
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
            DT_CASE(c, base, 00165290);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call15F720_Args_1652F0: 922EAC 922EB4
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u};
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
            DT_CASE(c, base, 001652F0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call15F720_Args_165350: 922EAC 922EB4
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u};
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
            DT_CASE(c, base, 00165350);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Level_StartThread164750: 922EE0
    {
        const uint32_t gl[] = {0x00922EE0u};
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
            DT_CASE(c, base, 001660B0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call164E20_Args_1660E0: 922EAC 922EB8 922EE0
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB8u, 0x00922EE0u};
        uint32_t was[3];
        for (int i = 0; i < 3; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 3; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 001660E0);
            g_seq.clear();
        }
        for (int i = 0; i < 3; i++) W32(gl[i], was[i]);
    }
    // Call164E20_Args_166170: 922EAC
    {
        const uint32_t gl[] = {0x00922EACu};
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
            DT_CASE(c, base, 00166170);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call165120_Args_1661D0: 922EAC 922EB4 922EB8
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u, 0x00922EB8u};
        uint32_t was[3];
        for (int i = 0; i < 3; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 3; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 001661D0);
            g_seq.clear();
        }
        for (int i = 0; i < 3; i++) W32(gl[i], was[i]);
    }
    // Call165120_Args_166260: 922EAC 922EB4
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u};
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
            DT_CASE(c, base, 00166260);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call165120_Args_1662D0: 922EAC 922EB4
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u};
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
            DT_CASE(c, base, 001662D0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call165120_Args_166350: 922EAC 922EB4 922EB8
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u, 0x00922EB8u};
        uint32_t was[3];
        for (int i = 0; i < 3; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 3; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00166350);
            g_seq.clear();
        }
        for (int i = 0; i < 3; i++) W32(gl[i], was[i]);
    }
    // Call165120_Args_1663E0: 922EAC 922EB4
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u};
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
            DT_CASE(c, base, 001663E0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call1653B0_Args_166450: 922EAC 922EB4 922EC0
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u, 0x00922EC0u};
        uint32_t was[3];
        for (int i = 0; i < 3; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 3; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00166450);
            g_seq.clear();
        }
        for (int i = 0; i < 3; i++) W32(gl[i], was[i]);
    }
    // Call1653B0_Args_1664D0: 922EAC 922EB4
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u};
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
            DT_CASE(c, base, 001664D0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call1653B0_Args_166550: 922EAC 922EB4
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u};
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
            DT_CASE(c, base, 00166550);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Level_TreeburstSetup: 922EE0
    {
        const uint32_t gl[] = {0x00922EE0u};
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
            DT_CASE(c, base, 001682C0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call16DAE0_Args_16F6B0: 922EB8 922EC0
    {
        const uint32_t gl[] = {0x00922EB8u, 0x00922EC0u};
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
            DT_CASE(c, base, 0016F6B0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call16DAE0_Args_16F790: 922EB8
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
            DT_CASE(c, base, 0016F790);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call16DAE0_Args_16F870: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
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
            DT_CASE(c, base, 0016F870);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call16FA40_Args_170600: 922EAC
    {
        const uint32_t gl[] = {0x00922EACu};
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
            DT_CASE(c, base, 00170600);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_Call15C390Then16FA40_Undef: 922EAC
    {
        const uint32_t gl[] = {0x00922EACu};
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
            DT_CASE(c, base, 00171450);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call16FC30_Args_171920: 922EAC
    {
        const uint32_t gl[] = {0x00922EACu};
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
            DT_CASE(c, base, 00171920);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call1706B0_Args_172440: 922EA4 922EBC
    {
        const uint32_t gl[] = {0x00922EA4u, 0x00922EBCu};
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
            DT_CASE(c, base, 00172440);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call1706B0_Args_172560: 922EA4
    {
        const uint32_t gl[] = {0x00922EA4u};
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
            DT_CASE(c, base, 00172560);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call1706B0_Args_172680: 922EA4
    {
        const uint32_t gl[] = {0x00922EA4u};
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
            DT_CASE(c, base, 00172680);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call174810_Args_1751B0: 922EAC
    {
        const uint32_t gl[] = {0x00922EACu};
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
            DT_CASE(c, base, 001751B0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call174D40_Args_175320: 922EAC 922EB4 922EC0
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u, 0x00922EC0u};
        uint32_t was[3];
        for (int i = 0; i < 3; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 3; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00175320);
            g_seq.clear();
        }
        for (int i = 0; i < 3; i++) W32(gl[i], was[i]);
    }
    // Call174D40_Args_175370: 922EAC 922EC0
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
            DT_CASE(c, base, 00175370);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call174D40_Args_1753C0: 922EAC 922EC0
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
            DT_CASE(c, base, 001753C0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call174D40_Args_175410: 922EAC 922EC0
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
            DT_CASE(c, base, 00175410);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call174D40_Args_175460: 922EAC
    {
        const uint32_t gl[] = {0x00922EACu};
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
            DT_CASE(c, base, 00175460);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call178080_Args_178E70: 922E84 922E88
    {
        const uint32_t gl[] = {0x00922E84u, 0x00922E88u};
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
            DT_CASE(c, base, 00178E70);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call178080_Args_178ED0: 922E84 922E88
    {
        const uint32_t gl[] = {0x00922E84u, 0x00922E88u};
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
            DT_CASE(c, base, 00178ED0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call178080_Args_178F30: 922E84 922E88
    {
        const uint32_t gl[] = {0x00922E84u, 0x00922E88u};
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
            DT_CASE(c, base, 00178F30);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Call178080_Args_178FD0: 922E84
    {
        const uint32_t gl[] = {0x00922E84u};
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
            DT_CASE(c, base, 00178FD0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Call178080_Args_179070: 922E84
    {
        const uint32_t gl[] = {0x00922E84u};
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
            DT_CASE(c, base, 00179070);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
}
