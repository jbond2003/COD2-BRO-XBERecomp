// made-up cases for the script interface functions of src/decomp/scr_misc_api.cpp whose branches the search
// (autotest.py) does not reach: entities in the handle table at 0x97a968 (index in the low 12 bits, the slot's serial
// above; stale handles, handles out of range and free slots too) with the fields each function reads; callee results
// in turn (g_seq) for allocations that fail or not, cvar lookups, the isalnum checks and the attach call; texts on the
// stack where a stood-in sprintf would have printed them; a made-up string table for the lookup 0x2984f0 (its map find
// 0x231f0 stood in) and a made-up game interface whose +0x86c is a stand-in. Script string reps at -6 (the "+6 is
// zero" branches, never met in the game) are included so that every direction is taken.

DT_FN(002FB620) DT_FN(002FB680) DT_FN(002FB6C0) DT_FN(002FB700) DT_FN(002FB750) DT_FN(002FB890) DT_FN(002FBBA0)
DT_FN(002FBCD0) DT_FN(002FCB60) DT_FN(002FCC20) DT_FN(002FD570) DT_FN(002FEB50) DT_FN(002FEE50) DT_FN(002FEEA0)
DT_FN(002FF760) DT_FN(002FF850) DT_FN(002FFFA0) DT_FN(00300530) DT_FN(00300BA0) DT_FN(00301650) DT_FN(00301790)
DT_FN(00301F60) DT_FN(00303080) DT_FN(00303150)

DT_SUITE(a1_r24) {
    using namespace dt;
    X86Context c;
    Keep table(0x0097A968, 0x540 * 8);
    // an entity put in a random slot: its handle, or a stale or out of range one now and then
    const auto Ent = [](uint32_t ent) {
        const uint32_t i = Rand() % 0x540, serial = Rand() % 0x100000;
        W32(0x0097A968 + i * 8, Rand() % 10 ? ent : 0);  // a free slot now and then
        W32(0x0097A96C + i * 8, serial);
        switch (Rand() % 8) {
        case 0: return (serial + 1) << 12 | i;  // stale
        case 1: return serial << 12 | (0x540 + Rand() % 0xAC0);  // out of range
        default: return serial << 12 | i;
        }
    };
    // a block of small random words (flags, counts, zeros)
    const auto Fill = [](uint32_t a, uint32_t n) {
        for (uint32_t i = 0; i < n; i += 4) W32(a + i, Rand() % 3 ? 0 : Rand() % 4 ? Rand() % 4 : Rand());
        return a;
    };
    // a script string's rep: none, -6, or one whose text (+6) is empty or not
    const auto Rep = [](bool odd) {
        if (odd && Rand() % 8 == 0) return 0xFFFFFFFAu;
        if (Rand() % 5 == 0) return 0u;
        const uint32_t r = Buf(0x40);
        W8(r + 6, Rand() % 4 ? 'a' + Rand() % 26 : 0);
        return r;
    };
    const auto Str = [&](bool odd) {
        const uint32_t s = Buf(4);
        W32(s, Rep(odd));
        return s;
    };
    // a text written at a guest address: up to n characters from a set, then a zero
    const auto Text = [](uint32_t a, uint32_t n, const char* set) {
        const uint32_t len = Rand() % (n + 1), k = uint32_t(std::strlen(set));
        for (uint32_t i = 0; i < len; i++) W8(a + i, uint8_t(set[Rand() % k]));
        W8(a + len, 0);
    };
    const uint32_t ctx_default = R32(R32(0x0095F638) + 0x34);
    const uint32_t script_names[3] = {R32(0x0097A784), R32(0x0097A788), R32(0x0097A78C)};
    for (int k = 0; k < 300; k++) {
        Reset();
        // the weapon lookups by name: a name string, empty or at -6
        {
            Frame(c, live, {Buf(8), Str(true)});
            DT_CASE(c, base, 002FB620);
            Frame(c, live, {Str(true)});
            DT_CASE(c, base, 002FB680);
            Frame(c, live, {Str(true)});
            DT_CASE(c, base, 002FB6C0);
            Frame(c, live, {Str(true)});
            DT_CASE(c, base, 002FB700);
            Frame(c, live, {Str(true)});
            DT_CASE(c, base, 002FB750);
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // Level_EndMission: the end entity (0x24d700 stood in) with +0x350 above 0 or not, the name "gamefinished",
        // another, empty or at -6
        {
            Keep change(0x00985EB0, 0x120), on(0x0095BF9C, 4);
            W32(0x0095BF9C, Rand() % 4 ? 0 : 1);
            const uint32_t e = Fill(Buf(0x400), 0x400);
            W32(e + 0x350, Pick({0, 1, 5, 0xFFFFFFFF}));
            g_seq = {e, Pick({0, 1})};
            const uint32_t s = Buf(4), r = Buf(0x20);
            std::memcpy(&kernel::G<uint8_t>(r + 6), "gamefinished", 13);
            W32(s, Rand() % 2 ? r : Rep(true));
            Frame(c, live, {s});
            DT_CASE(c, base, 002FB890);
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // the queued events: either allocation failing (the small heap 0x44850 stood in), the list's tail made up
        {
            Keep list(0x008DD1F8, 0x10);
            W32(0x008DD204, Buf(8));
            g_seq = {Pick({0, Buf(0x20)}), Pick({0, Buf(0x20)})};
            if (k % 2) {
                Frame(c, live, {Rand(), Rand(), Rand(), Bits(RandF(-10, 10)), Rand()});
                DT_CASE(c, base, 002FBBA0);
            } else {
                Frame(c, live, {Rand(), Rand(), Rand(), Buf(8), Rand()});
                DT_CASE(c, base, 002FBCD0);
            }
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // the ammo gifts: a player entity (client +0x23c) and a weapon name string, empty or at -6
        {
            const uint32_t e = Fill(Buf(0x300), 0x300);
            W32(e + 0x23C, Rand() % 6 ? Fill(Buf(0x200), 0x200) : 0);
            Frame(c, live, {Ent(e), Str(true)});
            DT_CASE(c, base, 002FCB60);
            Frame(c, live, {Ent(e), Str(true)});
            DT_CASE(c, base, 002FCC20);
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // Scr_LoadAnimTreeFromCvars: each cvar found or not (0x299710 stood in), the two strings on its stack (the
        // stood-in 0x11eb50 writes nothing) none, at -6, empty or not; the interface's +0x86c a stand-in (0x31a490)
        {
            Keep iface(0x0095F49C, 4);
            const uint32_t f = Buf(0x900);
            W32(f + 0x86C, 0x0031A490);
            W32(0x0095F49C, f);
            const uint32_t v1 = Buf(8), v2 = Buf(8);
            W32(v1 + 4, Buf(8)), W32(v2 + 4, Buf(8));
            g_seq = {Pick({0, v1}), 0, Pick({0, v2})};
            Frame(c, live, {});
            W32(c.esp - 8, Rep(true));
            W32(c.esp - 4, Rep(true));
            DT_CASE(c, base, 002FD570);
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // the localized integer checks: the printed text on the stack (the stood-in sprintf prints nothing), its
        // characters checked one by one (isalnum 0x1eefc9 stood in: true or false), '_' allowed
        {
            std::vector<uint32_t> seq{0};
            for (int i = 0; i < 24; i++) seq.push_back(Rand() % 2);
            g_seq = seq;
            Frame(c, live, {Rand(), Rand(), Rand()});
            Text(c.esp - 0x400, 12, "a9_ %Z");
            if (k % 2) DT_CASE(c, base, 002FEB50);
            else DT_CASE(c, base, 002FEEA0);
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // the string table lookups (0x2984f0, which runs as itself): a made-up table whose one map (+4) finds index 0
        // (0x231f0 stood in), the entry missing or with its texts +8 and +0xc
        {
            Keep strings(0x0095F5D8, 4);
            const uint32_t t = Buf(0x200), map = Buf(0x20), arr = Buf(8), idx = Buf(4);
            W32(0x0095F5D8, t);
            W32(t + 4, map);
            W32(map + 0x10, 1);
            W32(map + 0x14, arr);
            if (Rand() % 4) {
                const uint32_t e = Buf(0x20);
                W32(e + 8, Rand() % 2 ? Buf(8) : 0);
                W32(e + 0xC, Buf(8));
                W32(arr, e);
            }
            g_seq = {idx};
            Frame(c, live, {Rand(), Rand(), Rand(), Rand()});
            if (k % 2) DT_CASE(c, base, 002FEE50);
            else DT_CASE(c, base, 00300BA0);
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // Scr_GetPlayerNumbers: the list 0x97d370 made up: empty, a few entries (0, type 0xc or another), or more
        // than the 0x200 the function keeps
        {
            Keep list(0x0097D36C, 4 + 4 * 0x210);
            const uint32_t n = Rand() % 6 == 0 ? 0x200 + Rand() % 0x10 : Rand() % 9;
            W32(0x0097D36C, n);
            for (uint32_t i = 0; i < n; i++) {
                uint32_t e = 0;
                if (n >= 0x200 || Rand() % 6) {
                    e = Buf(0x230);
                    W8(e, uint8_t(n >= 0x200 || Rand() % 5 ? 0xC : Rand()));
                    W32(e + 0x224, Rand());
                }
                W32(0x0097D370 + i * 4, e);
            }
            Frame(c, live, {Buf(16)});
            DT_CASE(c, base, 002FF760);
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // Cvar_SetFloatValue: the printed text on the stack with quotes, empty, or longer than 0x400
        {
            Frame(c, live, {Buf(8), Bits(RandF(-100, 100))});
            if (Rand() % 6 == 0) {
                for (uint32_t i = 0; i < 0x410; i++) W8(c.esp - 0x800 + i, uint8_t(Rand() % 2 ? '"' : 'x'));
                W8(c.esp - 0x800 + 0x410, 0);
            } else {
                Text(c.esp - 0x800, 10, "1.\"5'");
            }
            DT_CASE(c, base, 002FF850);
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // Actor_SetGoalPosAndYaw: a sentient (+0x244), yaws below 0, past 360 or between, many turns either way
        {
            const uint32_t e = Fill(Buf(0x300), 0x300);
            W32(e + 0x244, Rand() % 6 ? Buf(0x40) : 0);
            const uint32_t p = Buf(12);
            W32(p, Bits(RandF(-100, 100))), W32(p + 4, Bits(RandF(-100, 100))), W32(p + 8, Bits(RandF(-100, 100)));
            Frame(c, live, {Ent(e), p, Bits(Pick({0, 1, 2}) == 0 ? RandF(-2000, 2000) : RandF(-400, 400))});
            DT_CASE(c, base, 002FFFA0);
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // Ent_AddAnimRef: Z_Malloc (0x42c10 stood in) failing or not, the list's tail made up
        {
            Keep list(0x008FEBA0, 0x10);
            W32(0x008FEBAC, Buf(8));
            g_seq = {Pick({0, Buf(0x20)})};
            Frame(c, live, {Ent(Fill(Buf(0x300), 0x300)), Buf(8)});
            DT_CASE(c, base, 00300530);
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // the anim goal weights: an entity of type 0xb (an actor, +0x240, whose first word holds the anim tree at
        // +0x254, or none), 0xd or another
        {
            const int j = k % 2;
            const uint32_t e = Fill(Buf(0x300), 0x300), actor = Buf(0x300), obj = Buf(0x300);
            W8(e, uint8_t(Pick({0x0B, 0x0B, 0x0D, 0x0C, 0})));
            W32(e + 0x240, actor);
            W32(actor, obj);
            W32(obj + 0x254, Rand() % 2 ? Buf(0x40) : 0);
            g_seq = {Buf(0x40)};
            Frame(c, live, {Ent(e), Rand() % 0x100, Bits(RandF(0, 1)), Bits(Pick({0, 1}) ? RandF(0, 0.01f) : RandF(0, 2)),
                            Bits(RandF(0, 2)), Rand() % 2, Rand()});
            if (j == 0) DT_CASE(c, base, 00301650);
            else DT_CASE(c, base, 00301790);
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // Ent_SwapModels: two entities, each memory context the default one, -1 (also the default) or another
        {
            const auto E = [&]() {
                const uint32_t e = Fill(Buf(0x300), 0x300);
                W32(e + 0x220, Pick({ctx_default, ctx_default, 0xFFFFFFFF, Rand()}));
                W32(e + 0xDC, Rand());
                return e;
            };
            Frame(c, live, {Ent(E()), Ent(E())});
            DT_CASE(c, base, 00301F60);
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // ScriptEnt_MoveAxis (handle in ecx): a script entity (classname +0x260 one of the three) or another, the
        // flag 0x10 of +0x2a4 set or not
        {
            const uint32_t e = Fill(Buf(0x300), 0x300);
            W32(e + 0x260, Rand() % 4 ? script_names[Rand() % 3] : Rand());
            W32(e + 0x2A4, Rand() % 2 ? 0x10 : 0);
            Frame(c, live, {Rand() % 3, Bits(RandF(-100, 100)), Bits(RandF(0, 5)), Bits(RandF(0, 2)), Bits(RandF(0, 2))});
            c.ecx = Ent(e);
            DT_CASE(c, base, 00303080);
        }
        Reset();  // the stand-in call count (g_seq) from 0
        // Ent_AttachTo: two entities, the attach (0x2df740 stood in) failing or not
        {
            g_seq = {Pick({0, 1})};
            Frame(c, live, {Ent(Fill(Buf(0x300), 0x300)), Ent(Fill(Buf(0x300), 0x300))});
            DT_CASE(c, base, 00303150);
        }
    }
    g_seq = {};
}
