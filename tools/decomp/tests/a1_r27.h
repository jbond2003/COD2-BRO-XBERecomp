// made-up cases for the functions of src/decomp/a1_r27.cpp whose branches the search (autotest.py) does not reach:
// the load command's name buffer (0x93ef68) and the string search results in turn (strstr's eax from g_seq, then 0
// through g_force so its '\' loop ends); checkpoint value tables ([0x95f4e0]+0x560, 12-byte entries, a key followed
// by entries with key 0 for a vector's other parts); entities in the handle table at 0x97a968 with clients, weapon
// slot and hint names that match first or never (the hint table 0x8dae44..0x8db27c filled), script string reps at
// -6; the hook at 0x927090 set to the bare ret 0x30f000 or none; the script waits' thread (0x8dda2c) and the context
// the yield (0x2f5660, which runs as itself) switches to (0x92709c), with a stack of its own, and the small heap
// allocations failing or not.

DT_FN(002F4550) DT_FN(002F5070) DT_FN(002F5830) DT_FN(002F58D0) DT_FN(002F5920) DT_FN(002F7210) DT_FN(002F7EF0)
DT_FN(002F9EF0) DT_FN(002FCCE0) DT_FN(002FDDB0) DT_FN(002FDE40) DT_FN(00300850) DT_FN(00300A40)

DT_SUITE(a1_r27) {
    using namespace dt;
    X86Context c;
    Keep table(0x0097A968, 0x540 * 8), name(0x0093EF68, 0x80), cvars(0x0093F800, 4), cnt(0x00934248, 4),
        arg(0x0092DF94, 4), srv(0x0093FCF0, 4), hook(0x00927090, 4), cp(0x0095F4E0, 4), wt(0x0095F4D8, 4),
        hints(0x008DAE40, 0x440), ctx(0x0092709C, 0x28), thr(0x008DDA2C, 4), list(0x008DD1D8, 0x10);
    const auto F = [](float lo, float hi) { return Bits(RandF(lo, hi)); };
    const auto Fill = [](uint32_t a, uint32_t n) {
        for (uint32_t i = 0; i < n; i += 4) W32(a + i, Rand() % 3 ? 0 : Rand() % 4 ? Rand() % 4 : Rand());
        return a;
    };
    // an entity put in a random slot: its handle, or a stale or out of range one now and then
    const auto Ent = [](uint32_t ent) {
        const uint32_t i = Rand() % 0x540, serial = Rand() % 0x100000;
        W32(0x0097A968 + i * 8, Rand() % 10 ? ent : 0);
        W32(0x0097A96C + i * 8, serial);
        switch (Rand() % 10) {
        case 0: return (serial + 1) << 12 | i;
        case 1: return serial << 12 | (0x540 + Rand() % 0xAC0);
        default: return serial << 12 | i;
        }
    };
    // a script string: its rep none, at -6, or one whose text is empty or not
    const auto Str = []() {
        const uint32_t s = Buf(4), r = Buf(0x20);
        W8(r + 6, Rand() % 4 ? 'a' + Rand() % 26 : 0);
        W32(s, Pick({0, 0xFFFFFFFA, r, r}));
        return s;
    };
    const auto Text = [](uint32_t a, const char* t) {
        for (uint32_t i = 0;; i++) {
            W8(a + i, uint8_t(t[i]));
            if (!t[i]) break;
        }
    };
    // a script thread with an empty wait list whose tail is a node of its own, and the yield's context
    const auto Thread = [&]() {
        const uint32_t t = Fill(Buf(0x40), 0x40);
        W32(t + 0x24, Buf(0x10));
        W32(0x008DDA2C, t);
        for (uint32_t i = 0; i < 0x28; i += 4) W32(0x0092709C + i, Rand() % 4);
        W32(0x0092709C + 0x10, Buf(0x100) + 0x80);
        W32(0x0092709C + 0x24, Rand());
    };
    for (int k = 0; k < 300; k++) {
        Reset();
        // the load command: g_reloading's server state 0, 0x20 or other; the argument count; the name in the buffer
        // (empty, under save/ or save\ or not); strstr's results in turn, then none
        {
            const uint32_t sv = Fill(Buf(0x40), 0x40), s2 = Buf(0x40);
            W32(sv + 0x20, Pick({0, 0x20, 0x20, 3}));
            W32(0x0093F800, sv);
            W32(0x00934248, Rand() % 3);
            W32(0x0092DF94, Buf(0x20));
            W32(s2 + 0x20, 1);
            W32(0x0093FCF0, s2);
            static const char* names[] = {"", "save/abc", "save\\abc", "abc", "sav", "zzzzz", "save/x.svg"};
            Text(0x0093EF68, names[Rand() % 7]);
            const uint32_t svg = Buf(0x10), txt = Buf(0x10), bs = Buf(0x10);
            Text(svg, ".svg"), Text(txt, ".txt"), Text(bs, "\\a");
            std::vector<uint32_t> seq = {0, 0, 0};
            for (int i = 0; i < 6; i++) seq.push_back(Pick({0, svg, txt, bs}));
            g_seq = seq;
            g_force = true, g_force_eax = 0;
            Frame(c, live, {});
            DT_CASE(c, base, 002F4550);
            g_force = false;
        }
        Reset();
        // the hook: none or the bare ret
        {
            W32(0x00927090, Rand() % 2 ? 0x0030F000 : 0);
            Frame(c, live, {});
            DT_CASE(c, base, 002F5070);
        }
        Reset();
        // the checkpoint values: 0..6 entries whose keys are the one asked for, 0 or another
        {
            const uint32_t cpb = Fill(Buf(0x600), 0x600), n = Rand() % 7, tab = Buf(12 * 8), key = 1 + Rand() % 0x1000;
            for (uint32_t i = 0; i < n; i++) {
                W32(tab + i * 12, Pick({0, 0, key, key + 1}));
                W32(tab + i * 12 + 4, Rand());
            }
            W32(cpb + 0x560, tab);
            W32(cpb + 0x568, n);
            W32(0x0095F4E0, cpb);
            switch (k % 3) {
            case 0:
                Frame(c, live, {Buf(12), Pick({key, key, 0})});
                DT_CASE(c, base, 002F5830);
                break;
            case 1:
                Frame(c, live, {Pick({key, key, 0})});
                DT_CASE(c, base, 002F58D0);
                break;
            default:
                Frame(c, live, {Pick({key, key, 0})});
                DT_CASE(c, base, 002F5920);
            }
        }
        Reset();
        // the client weapon calls: an entity with a client, the slot or weapon name at -6, empty or not, the first
        // name compare matching or none
        {
            const uint32_t wtab = Buf(0x100);
            for (int i = 0; i < 0x40; i++) W32(wtab + i * 4, Fill(Buf(0x700), 0x700));
            W32(0x0095F4D8, wtab);
            const uint32_t e = Fill(Buf(0x300), 0x300), cl = Fill(Buf(0x500), 0x500);
            W32(e + 0x23C, Rand() % 6 ? cl : 0);
            g_seq = {Pick({0, 0, 1}), Pick({0, 1}), Pick({0, 1, 5}), Pick({0, 1})};
            switch (k % 3) {
            case 0:
                Frame(c, live, {Ent(e), Str()});
                DT_CASE(c, base, 002F7210);
                break;
            case 1:
                Frame(c, live, {Ent(e), Str()});
                DT_CASE(c, base, 002F7EF0);
                break;
            default:
                Frame(c, live, {Ent(e), Str(), Rand() % 50});
                DT_CASE(c, base, 002FCCE0);
            }
        }
        Reset();
        // the hint: the classname hash that of a trigger_use or not, the hint table full (no match to the end) or
        // with a hole, the compares never or once matching
        {
            for (uint32_t a = 0x008DAE40; a < 0x008DB280; a += 4) W32(a, Rand() | 1);
            if (Rand() % 2) W32(0x008DAE44 + (Rand() % 0x10C) * 4, 0);
            const uint32_t e = Fill(Buf(0x300), 0x300);
            W32(e + 0x260, Rand() % 2 ? R32(0x0097A81C) : Rand());
            g_force = true, g_force_eax = 1;
            if (Rand() % 2) g_seq = {Pick({0, 1}), Pick({0, 1}), 0};
            Frame(c, live, {Ent(e), Str()});
            DT_CASE(c, base, 002F9EF0);
            g_force = false;
        }
        Reset();
        // the waits: the allocation failing or not, then the yield into a made-up context
        {
            Thread();
            g_seq = {Pick({0, Buf(0x20)})};
            if (k % 2) {
                Frame(c, live, {F(0, 5)});
                DT_CASE(c, base, 002FDDB0);
            } else {
                Frame(c, live, {Rand() % 100});
                DT_CASE(c, base, 002FDE40);
            }
        }
        Reset();
        // the wait till: no entity (a plain wait), a stale handle, or an entity with a notify, a time or both; the
        // allocations and constructors failing or not
        {
            Thread();
            const uint32_t e = Fill(Buf(0x300), 0x300);
            g_seq = {Pick({0, Buf(0x40)}), Buf(0x40)};
            // the handle, then the notify, the time words (all zero for the float wait) and the float
            Frame(c, live, {Pick({0, Ent(e), Ent(e)}), Pick({0, Rand()}), Rand(), Pick({0, 0, Rand() % 3}),
                            Pick({0, 0, Rand() % 3}), Pick({0, 0, Rand() % 3}), Rand(), Pick({0, F(-1, 0), F(0, 3)})});
            DT_CASE(c, base, 00300850);
        }
        Reset();
        // the thread record: either allocation failing or not
        {
            g_seq = {Pick({0, Buf(0x40)}), Pick({0, Buf(0x40)}), Buf(0x40)};
            Frame(c, live, {Rand(), Rand(), Rand()});
            DT_CASE(c, base, 00300A40);
        }
    }
}



// the global sweep: each function below run with the .data globals it reads (listed) set to varied values -
// as they were, 0, small numbers, -1, floats and odd floats, pointers into a soup, random words - so a change
// that only shows when such a global is not 0 (a scale, a fraction, a flag) cannot hide; args from SoupFrame, with an entity handle among the first three

DT_FN(002F5050) DT_FN(002F53B0) DT_FN(002F5400) DT_FN(002F57F0) DT_FN(002F59D0) DT_FN(002F5A10) DT_FN(002F5A30)
DT_FN(002F5C70) DT_FN(002F5C90) DT_FN(002F6110) DT_FN(002F6200) DT_FN(002F65D0) DT_FN(002F6E20) DT_FN(002F8540)
DT_FN(002F87F0) DT_FN(002F9320) DT_FN(002F9340) DT_FN(002F9360) DT_FN(002F9380) DT_FN(002F93A0) DT_FN(002F93C0)
DT_FN(002F93D0) DT_FN(002F93E0) DT_FN(002F93F0) DT_FN(002F9460) DT_FN(002F9480) DT_FN(002F94A0) DT_FN(002FAED0)
DT_FN(00302210)

DT_SUITE(a1_r27_globals) {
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
    // SV_LoadGameName_f: 92DF94 934248 93EF68 93F800 93FCF0
    {
        const uint32_t gl[] = {0x0092DF94u, 0x00934248u, 0x0093EF68u, 0x0093F800u, 0x0093FCF0u};
        uint32_t was[5];
        for (int i = 0; i < 5; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 5; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F4550);
        }
        for (int i = 0; i < 5; i++) W32(gl[i], was[i]);
    }
    // GameApi_GetGlobal92716C: 92716C
    {
        const uint32_t gl[] = {0x0092716Cu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F5050);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // GameApi_PushToList95FDF0: 95FDF0 95FDF4 95FDF6
    {
        const uint32_t gl[] = {0x0095FDF0u, 0x0095FDF4u, 0x0095FDF6u};
        uint32_t was[3];
        for (int i = 0; i < 3; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 3; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F53B0);
        }
        for (int i = 0; i < 3; i++) W32(gl[i], was[i]);
    }
    // GameApi_SmallHeapFree: 947700
    {
        const uint32_t gl[] = {0x00947700u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F5400);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // GameApi_GetTableEntry12: 95F524
    {
        const uint32_t gl[] = {0x0095F524u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F57F0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Checkpoint_GetVec: 922EB8 95F4E0
    {
        const uint32_t gl[] = {0x00922EB8u, 0x0095F4E0u};
        uint32_t was[2];
        for (int i = 0; i < 2; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 2; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F5830);
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Checkpoint_GetFloat: 922EB8 95F4E0
    {
        const uint32_t gl[] = {0x00922EB8u, 0x0095F4E0u};
        uint32_t was[2];
        for (int i = 0; i < 2; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 2; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F58D0);
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // Checkpoint_GetInt: 95F4E0
    {
        const uint32_t gl[] = {0x0095F4E0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F5920);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Checkpoint_SetValue: 95F4E0
    {
        const uint32_t gl[] = {0x0095F4E0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F59D0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_SetPair13D4: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F5A10);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_SetShortPair13D0: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F5A30);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // GameApi_EntList190Disable: 95F4F8
    {
        const uint32_t gl[] = {0x0095F4F8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F5C70);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // GameApi_EntList190Enable: 95F4F8
    {
        const uint32_t gl[] = {0x0095F4F8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F5C90);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // GameApi_SetFloat34AndBump: 8D9D38
    {
        const uint32_t gl[] = {0x008D9D38u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F6110);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Sound_SetFadeTarget: 95F4CC
    {
        const uint32_t gl[] = {0x0095F4CCu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F6200);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrList_FreeAll: 95F490
    {
        const uint32_t gl[] = {0x0095F490u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F65D0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Vehicle_GetPartTagName: 97A7C8 97A7CC 97A7D0 97A7D4 97A7D8 97A7DC
    {
        const uint32_t gl[] = {0x0097A7C8u, 0x0097A7CCu, 0x0097A7D0u, 0x0097A7D4u, 0x0097A7D8u, 0x0097A7DCu};
        uint32_t was[6];
        for (int i = 0; i < 6; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 6; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F6E20);
        }
        for (int i = 0; i < 6; i++) W32(gl[i], was[i]);
    }
    // Scr_GetWeaponInSlot: 95F4D8
    {
        const uint32_t gl[] = {0x0095F4D8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F7210);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Scr_GetWeaponAmmoFraction: 95F4D8
    {
        const uint32_t gl[] = {0x0095F4D8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F7EF0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Actor_BlendAnglePair: 98540C
    {
        const uint32_t gl[] = {0x0098540Cu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F8540);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Actor_SetOriginAndAngles: 8DDA9C
    {
        const uint32_t gl[] = {0x008DDA9Cu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F87F0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_ResetObjectiveFade: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F9320);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_SetObjectiveState2: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F9340);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_SetObjectiveState1: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F9360);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_SetObjectiveState0: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F9380);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_ShowMessage: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F93A0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_HideMessage: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F93C0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_ShowMessageOnly: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F93D0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_SetMessageValue: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F93E0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_ClearMeter: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F93F0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_SetMeterTime: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F9460);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_SetMeterVisible: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F9480);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // HudApi_SetMeterCount: 95F8F0
    {
        const uint32_t gl[] = {0x0095F8F0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F94A0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Scr_SetHintString: 97A81C
    {
        const uint32_t gl[] = {0x0097A81Cu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002F9EF0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // GameApi_SetEffectParam: 95F5B4
    {
        const uint32_t gl[] = {0x0095F5B4u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 002FAED0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // Scr_CreateThreadWait: 8DD1D8 8DD1E4 95F488 95F494
    {
        const uint32_t gl[] = {0x008DD1D8u, 0x008DD1E4u, 0x0095F488u, 0x0095F494u};
        uint32_t was[4];
        for (int i = 0; i < 4; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 4; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00300A40);
        }
        for (int i = 0; i < 4; i++) W32(gl[i], was[i]);
    }
    // Scr_GetModelBoneName: 95F638 95F6AC 95FE08
    {
        const uint32_t gl[] = {0x0095F638u, 0x0095F6ACu, 0x0095FE08u};
        uint32_t was[3];
        for (int i = 0; i < 3; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 3; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00302210);
        }
        for (int i = 0; i < 3; i++) W32(gl[i], was[i]);
    }
}
