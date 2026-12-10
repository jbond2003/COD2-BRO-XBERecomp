// made-up cases for the functions of src/decomp/a1_r29.cpp whose branches the search (autotest.py) does not reach:
// the vector field tests, whose later components are only compared when the first ones equal the undefined
// vector (0x922EB8). The entity check (slot 0x922214) is pointed at the stand-in of 0x11D640 and the table and
// key lookups (0x11DB20, 0x11DB70) are stood in, all three with their eax from g_seq: the key's value is a vector
// whose components each equal the undefined float or not. And the tank tuning getters and setters with each key,
// and the flak parameters with the type name equal to either name, both or neither.

DT_FN(0012A200) DT_FN(0012A320) DT_FN(0012A440) DT_FN(0012A560) DT_FN(00124720) DT_FN(00124A00) DT_FN(001204A0)

DT_SUITE(a1_r29) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    Keep tank(0x008CD3F8, 0xE8);
    const uint32_t kSeq = 0x0011D640;
    for (int k = 0; k < 300; k++) {
        W32(0x00922214, kSeq);
        // the undefined float: as it was, 0, or another value
        if (Rand() % 3 == 0) W32(0x00922EB8, Rand() % 2 ? 0u : Bits(RandF(-100.0f, 100.0f)));
        for (const uint32_t a : {0x0012A200u, 0x0012A320u, 0x0012A440u, 0x0012A560u}) {
            Reset();
            const uint32_t u = R32(0x00922EB8), vec = Buf(0x10), cell = Buf(4);
            W32(cell, vec);
            for (uint32_t i = 0; i < 3; i++)
                W32(vec + i * 4, Rand() % 4 ? u : Pick({Bits(RandF(-100.0f, 100.0f)), 0u, 0x80000000u, 0x7FC00000u}));
            // valid entity, a table, the key found (or each missing now and then)
            g_seq = {Rand() % 8 ? 1u : 0u, Rand() % 8 ? Buf(0x10) : 0u, Rand() % 8 ? cell : 0u};
            Frame(c, live, {Buf(4), Rand()});
            switch (a) {
            case 0x0012A200u: DT_CASE(c, base, 0012A200); break;
            case 0x0012A320u: DT_CASE(c, base, 0012A320); break;
            case 0x0012A440u: DT_CASE(c, base, 0012A440); break;
            default: DT_CASE(c, base, 0012A560); break;
            }
            g_seq.clear();
        }
        // the tank tuning getters and setters: each key (ecx), a result pointer (get) or none (set the value in
        // edx), the globals set to varied values
        for (const uint32_t g : {0x008CD3F8u, 0x008CD404u, 0x008CD410u, 0x008CD4DCu})
            W32(g, Pick({0u, 1u, 0xFFFFFFFFu, Bits(RandF(-100.0f, 100.0f)), Rand()}));
        Reset();
        Frame(c, live, {});
        c.ecx = Pick({0x9E6EF88Cu, 0x9E6EF88Du, 0x9E6EF88Eu, 0x9E6EF88Fu, Rand()});
        c.eax = Rand() % 2 ? Buf(4) : 0u;
        c.edx = Rand();
        DT_CASE(c, base, 00124720);
        Reset();
        Frame(c, live, {});
        c.ecx = Pick({0xC74DE616u, 0xC74DE616u, 0xC74DE617u, Rand()});
        c.eax = Rand() % 2 ? Buf(4) : 0u;
        c.edx = Rand();
        DT_CASE(c, base, 00124A00);
        // the flak parameters: the name equal to "flaktank", "flakairlow", both or neither (the compares 0x11D7C0
        // stood in, eax from g_seq), the 0x8CD4xx globals varied
        for (uint32_t g = 0x008CD41C; g <= 0x008CD4A0; g += 4)
            W32(g, Pick({0u, 1u, 0xFFFFFFFFu, Bits(RandF(-100.0f, 100.0f)), Rand()}));
        Reset();
        g_seq = {Rand() % 2, Rand() % 2};
        Frame(c, live, {Rand(), Buf(8), Buf(0x20)});
        DT_CASE(c, base, 001204A0);
        g_seq.clear();
    }
}

// the global sweep: each function below run with the .data globals it reads (listed) set to varied values -
// as they were, 0, small numbers, -1, floats and odd floats, pointers into a soup, random words - so a change
// that only shows when such a global is not 0 (a scale, a fraction, a flag) cannot hide; args from SoupFrame, with an entity handle among the first three, and the stood-in callees'
// results (g_seq) a soup pointer or 0

DT_FN(00121320) DT_FN(001216D0) DT_FN(00121B30) DT_FN(00122040) DT_FN(00122D10)
DT_FN(00124CF0) DT_FN(00124F70) DT_FN(00125060) DT_FN(00128640) DT_FN(001286F0) DT_FN(001292F0)
DT_FN(001293A0) DT_FN(00129400) DT_FN(00129440) DT_FN(00129530) DT_FN(00129580) DT_FN(001296A0) DT_FN(00129740)
DT_FN(00129790) DT_FN(001297F0) DT_FN(00129890) DT_FN(001298D0) DT_FN(00129930) DT_FN(00129970) DT_FN(001299D0)
DT_FN(00129A10) DT_FN(00129A70) DT_FN(00129AC0) DT_FN(00129B20) DT_FN(00129B60) DT_FN(00129CA0) DT_FN(00129D80)
DT_FN(00129DD0) DT_FN(00129E30) DT_FN(00129E70) DT_FN(00129FB0) DT_FN(00129FF0) DT_FN(0012A100) DT_FN(0012A140)
DT_FN(0012A1A0) DT_FN(0012A2C0) DT_FN(0012A3E0)

DT_SUITE(a1_r29_globals) {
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
    // Flak_FillTypeParams: 8CD41C 8CD428 8CD434 8CD440 8CD44C 8CD458 8CD464 8CD470 8CD47C 8CD488 8CD494 8CD4A0
    {
        const uint32_t gl[] = {0x008CD41Cu, 0x008CD428u, 0x008CD434u, 0x008CD440u, 0x008CD44Cu, 0x008CD458u, 0x008CD464u, 0x008CD470u, 0x008CD47Cu, 0x008CD488u, 0x008CD494u, 0x008CD4A0u};
        uint32_t was[12];
        for (int i = 0; i < 12; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 12; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 001204A0);
            g_seq.clear();
        }
        for (int i = 0; i < 12; i++) W32(gl[i], was[i]);
    }
    // Turret_FireIfAlive_121320: 8CD4B8
    {
        const uint32_t gl[] = {0x008CD4B8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00121320);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Stuka_Takeoff: 8CD4C4 8CD4D0
    {
        const uint32_t gl[] = {0x008CD4C4u, 0x008CD4D0u};
        uint32_t was[2];
        for (int i = 0; i < 2; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 2; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 001216D0);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Vec_TraceDownOffset: 922E84 922EB8
    {
        const uint32_t gl[] = {0x00922E84u, 0x00922EB8u};
        uint32_t was[2];
        for (int i = 0; i < 2; i++) was[i] = R32(gl[i]);
        W32(0x00922414, 0x0030F000);  // the trace slot at the bare ret: the result is the fill (0x922EB8)
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 2; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00121B30);
            g_seq.clear();
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Mine_DeathLine: 922EE0
    {
        const uint32_t gl[] = {0x00922EE0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00122040);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Turret_FireIfAlive_122D10: 8CD4B8
    {
        const uint32_t gl[] = {0x008CD4B8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00122D10);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // TankGlobals_GetSet: 8CD3F8 8CD404 8CD410
    {
        const uint32_t gl[] = {0x008CD3F8u, 0x008CD404u, 0x008CD410u};
        uint32_t was[3];
        for (int i = 0; i < 3; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 3; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00124720);
            g_seq.clear();
        }
        for (int i = 0; i < 3; i++) W32(gl[i], was[i]);
    }
    // TankGlobals_GetSet2: 8CD4DC
    {
        const uint32_t gl[] = {0x008CD4DCu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00124A00);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Ent_SpawnTimed: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00124CF0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Vec_TraceDownOffset2: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        W32(0x00922414, 0x0030F000);  // the trace slot at the bare ret: the result is the fill (0x922EB8)
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00124F70);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Ent_DeleteAndCount: 922EE0
    {
        const uint32_t gl[] = {0x00922EE0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00125060);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Ent_GetPosAndRun: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00128640);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Ent_SetHealthDefault600: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 001286F0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_7F3C9F90: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 001292F0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_19738AF8: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 001293A0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_59CB9DD1: 922EB4
    {
        const uint32_t gl[] = {0x00922EB4u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129400);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_59CB9DD1: 922EB4
    {
        const uint32_t gl[] = {0x00922EB4u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129440);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_25BF26C6: 922EAC
    {
        const uint32_t gl[] = {0x00922EACu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129530);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_25BF26C6: 922EAC
    {
        const uint32_t gl[] = {0x00922EACu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129580);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_846E35F4: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 001296A0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_C0F54BD4: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129740);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_C0F54BD4: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129790);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_9A652FCD: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 001297F0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_DE065107: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129890);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_DE065107: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 001298D0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_96F9883F: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129930);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_96F9883F: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129970);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_AA7E54B7: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 001299D0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_AA7E54B7: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129A10);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_DEDBF624: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129A70);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_DEDBF624: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129AC0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_B5B3A1F8: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129B20);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_B5B3A1F8: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129B60);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_2297B461: 922EAC
    {
        const uint32_t gl[] = {0x00922EACu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129CA0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_C0F54BD1: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129D80);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_C0F54BD1: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129DD0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_56AED3DA: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129E30);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_56AED3DA: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129E70);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_4AF51227: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129FB0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_4AF51227: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00129FF0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_78063481: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A100);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_78063481: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A140);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_846E4EEA: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A1A0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_846E4EEA: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A200);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_CC045C84: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A2C0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_CC045C84: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A320);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_Default_B9766E80: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A3E0);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_B9766E80: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A440);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrField_IsSet_6FF72745: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Reset();
            Soup();
            // the stood-in callees (the table and key lookups, the name compares) found or not
            g_seq = {Rand() % 4 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u, Rand() % 2 ? SoupArg() : 0u};
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0012A560);
            g_seq.clear();
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
}
