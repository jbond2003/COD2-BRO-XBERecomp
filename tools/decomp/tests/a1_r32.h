// made-up cases for the functions of src/decomp/a1_r32.cpp whose branches the search (autotest.py) does not reach:
// the health by skill, whose skill key is the word the stood-in key read (0x11D8B0) leaves unwritten in its frame
// (just below the entry esp): one of the five skill keys or another, with the skill slot (0x9223CC) and the allocator
// (0x922928) at the bare ret and the thread start (0x92216C) too; the health set (0x922B94) at the stand-in of
// 0x11D640, whose log keeps the health passed.

DT_FN(00151270)

DT_SUITE(a1_r32) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    const uint32_t kRet = 0x0030F000, kSeq = 0x0011D640;
    for (int k = 0; k < 300; k++) {
        W32(0x009223CC, kRet), W32(0x00922928, kRet), W32(0x0092216C, kRet), W32(0x00922B94, kSeq);
        Reset();
        Frame(c, live, {Buf(0x10)});
        {
            const uint32_t key = Pick({0x00330A19u, 0xDC63AACDu, 0x00358A24u, 0x00000CB5u, 0x003229D0u, Rand()});
            for (uint32_t o = 0x10; o <= 0x1C; o += 4) W32(c.esp - o, key);
        }
        c.eax = Rand() % 2 ? 0u : Buf(0x10);
        DT_CASE(c, base, 00151270);
    }
}

// the global sweep: each function below run with the .data globals it reads (listed) set to varied values -
// as they were, 0, small numbers, -1, floats and odd floats, pointers into a soup, random words - so a change
// that only shows when such a global is not 0 (a scale, a fraction, a flag) cannot hide; args from SoupFrame, with an entity handle among the first three, and the stood-in callees'
// results (g_seq) a soup pointer or 0

DT_FN(00141840) DT_FN(00148C90) DT_FN(0014A160) DT_FN(001506D0) DT_FN(00152310) DT_FN(00152970) DT_FN(001569C0)
DT_FN(00159CC0) DT_FN(00159CF0) DT_FN(00159D20) DT_FN(00159D30) DT_FN(00159D50) DT_FN(00159DE0) DT_FN(0015AA50)
DT_FN(0015AD00) DT_FN(0015BCF0) DT_FN(0015D480) DT_FN(0015E450) DT_FN(0015FD60) DT_FN(0015FDE0) DT_FN(0015FE50)
DT_FN(0015FEF0)

DT_SUITE(a1_r32_globals) {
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
    // Mission_CallPickTeamParams2: 922EAC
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
            DT_CASE(c, base, 00141840);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_CallPickTeamParams2_Undef: 922EAC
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
            DT_CASE(c, base, 00148C90);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_GetIndexedVec_AEAE4E0B: 922EC0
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
            DT_CASE(c, base, 0014A160);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Ent_SetHealthRandIfUndefStart14D0A0: 922EC0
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
            DT_CASE(c, base, 001506D0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_SpawnAndCount: 922EC0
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
            DT_CASE(c, base, 00152310);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Ent_SetHealthRandIfUndefStart14D0A0_2: 922EC0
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
            DT_CASE(c, base, 00152970);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_SetKeysCall151370: 922EC0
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
            DT_CASE(c, base, 001569C0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_Call1529C0_Undef: 922EC0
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
            DT_CASE(c, base, 00159CC0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_Call1529C0_UndefArg: 922EC0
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
            DT_CASE(c, base, 00159CF0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_Call157B40_Undef: 922EBC
    {
        const uint32_t gl[] = {0x00922EBCu};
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
            DT_CASE(c, base, 00159D20);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_Call157B40: 922EBC
    {
        const uint32_t gl[] = {0x00922EBCu};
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
            DT_CASE(c, base, 00159D30);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_Call157E60: 922EBC
    {
        const uint32_t gl[] = {0x00922EBCu};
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
            DT_CASE(c, base, 00159D50);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_Call1580A0_Undef: 922EBC
    {
        const uint32_t gl[] = {0x00922EBCu};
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
            DT_CASE(c, base, 00159DE0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_Call158AA0_Level: 922E84
    {
        const uint32_t gl[] = {0x00922E84u};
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
            DT_CASE(c, base, 0015AA50);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_NamedEntCall1580A0_Undef: 922EBC
    {
        const uint32_t gl[] = {0x00922EBCu};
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
            DT_CASE(c, base, 0015AD00);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_CallLevelTable458: 922EE0
    {
        const uint32_t gl[] = {0x00922EE0u};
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
            DT_CASE(c, base, 0015BCF0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_OakAnimSetup: 922EE0
    {
        const uint32_t gl[] = {0x00922EE0u};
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
            DT_CASE(c, base, 0015D480);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_LevelCheck438C482F: 922E84 922EE0
    {
        const uint32_t gl[] = {0x00922E84u, 0x00922EE0u};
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
            DT_CASE(c, base, 0015E450);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Mission_StartThread15BDE0_A: 922EAC 922EB4 922EC0
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u, 0x00922EC0u};
        uint32_t was[3];
        for (int i = 0; i < 3; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 3; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0015FD60);
            g_seq.clear();
        }
        for (int i = 0; i < 3; i++) W32(gl[i], was[i]);
    }
    // Mission_StartThread15BDE0_B: 922EAC 922EB4
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EB4u};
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
            DT_CASE(c, base, 0015FDE0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Mission_StartThread15BDE0_C: 922EB4
    {
        const uint32_t gl[] = {0x00922EB4u};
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
            DT_CASE(c, base, 0015FE50);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Mission_LevelCheck438C482F_2: 922E84 922EE0
    {
        const uint32_t gl[] = {0x00922E84u, 0x00922EE0u};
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
            DT_CASE(c, base, 0015FEF0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
}
