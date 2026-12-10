// made-up cases for the script interface functions of src/decomp/a1_r25.cpp whose branches the search (autotest.py)
// does not reach: entities in the handle table at 0x97a968 (index in the low 12 bits, the slot's serial above; stale
// handles, handles out of range and free slots too) with the fields each function reads (actors at +0x240, clients
// at +0x23c, sentients at +0x244, anim timers, spawner types and times); callee results in turn (g_seq) for the
// tag lookups, the spawns and the cache's string compare; the tag matrix cache (0x986020..0x986030) and the level
// time (0x98540c) set to hit it or not; the bad places' yaw (vectoyaw's xmm0) and spreads made to need the 0..360
// loops; corner points for the box spawn in buffers of their own (the search's made-up pointers alias them). Script
// string reps at -6 (the "+6 is zero" branches, never met in the game) are included so that every direction is taken.

DT_FN(00303260) DT_FN(00303400) DT_FN(00303880) DT_FN(003038A0) DT_FN(00303AA0) DT_FN(00303D20) DT_FN(00303E70) DT_FN(00304E60)
DT_FN(00305D80) DT_FN(00305E70) DT_FN(00305F90) DT_FN(00306E90) DT_FN(00307ED0) DT_FN(00308720) DT_FN(00308CC0)
DT_FN(00308DF0)

DT_SUITE(a1_r25) {
    using namespace dt;
    X86Context c;
    Keep table(0x0097A968, 0x540 * 8), cache(0x00986020, 0x40), time(0x0098540C, 4);
    Keep animlist(0x00987070, 0x40);
    // an entity put in a random slot: its handle, or a stale or out of range one now and then
    const auto Ent = [](uint32_t ent) {
        const uint32_t i = Rand() % 0x540, serial = Rand() % 0x100000;
        W32(0x0097A968 + i * 8, Rand() % 10 ? ent : 0);  // a free slot now and then
        W32(0x0097A96C + i * 8, serial);
        switch (Rand() % 10) {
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
        if (odd && Rand() % 6 == 0) return 0xFFFFFFFAu;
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
    // three floats
    const auto Vec = [](float lo, float hi) {
        const uint32_t v = Buf(12);
        for (int i = 0; i < 3; i++) WF(v + i * 4, RandF(lo, hi));
        return v;
    };
    const auto F = [](float lo, float hi) { return Bits(RandF(lo, hi)); };
    for (int k = 0; k < 300; k++) {
        Reset();
        W32(0x0098540C, Rand() % 100000);
        // the attaches to a tag: both handles, the client, the tag string, the attach (0x2df740) failing or not
        {
            const uint32_t e1 = Fill(Buf(0x300), 0x300), e2 = Fill(Buf(0x300), 0x300);
            W32(e1 + 0x23C, Buf(0x700));
            W32(e1 + 0x2A4, Rand());
            W8(e1, uint8_t(Rand() % 0x14));
            g_seq = {Pick({0, 1})};
            if (k % 2) {
                Frame(c, live, {Ent(e1), Ent(e2), Str(true), Vec(-100, 100)});
                DT_CASE(c, base, 00303260);
            } else {
                Frame(c, live, {Ent(e1), Ent(e2), Str(true)});
                DT_CASE(c, base, 00303400);
            }
        }
        Reset();
        // the bad place delete: the name none, at -6, empty or not
        {
            Frame(c, live, {Str(true)});
            DT_CASE(c, base, 00303880);
        }
        Reset();
        // the box spawn: corners in buffers of their own, out of order on some axes, the new entity (G_Spawn), a
        // memory context or none
        {
            const uint32_t a = Vec(-50, 50), b = Vec(-50, 50), ent = Buf(0x300), ctx = Rand() % 2 ? Buf(0x40) : 0;
            g_seq = {ent};
            Frame(c, live, {a, b, Rand() % 2, ctx});
            DT_CASE(c, base, 003038A0);
        }
        Reset();
        // the tag matrix cache: the same handle, time and tag (the string compare 0x11d820 true or false) or not;
        // the entity's model, the tag index found or not
        {
            const uint32_t e = Fill(Buf(0x300), 0x300);
            W32(e + 0x22C, Rand() % 5 ? Buf(0x40) : 0);
            const uint32_t h = Ent(e);
            W32(0x00986024, Rand() % 2 ? h : Rand());
            W32(0x00986020, Rand() % 2 ? R32(0x0098540C) : Rand());
            g_seq = {Pick({0, 1}), Pick({0, 1, 0xFFFFFFFF, 3}), Pick({0, 0xFFFFFFFF, 2})};
            Frame(c, live, {h, Str(true)});
            DT_CASE(c, base, 00303AA0);
        }
        Reset();
        // the bad places: a yaw (vectoyaw's result) and spreads that put the arc's ends below 0 or past 360
        {
            g_ret_mask_xmm0 = 1u << 2;
            g_ret_xmm0[2] = Pick({F(-400, 400), F(-800, 800), F(700, 800)});
            if (k % 2) {
                Frame(c, live, {Str(true), F(0, 10), Vec(-100, 100), F(0, 200), F(0, 100), Vec(-1, 1),
                                Pick({F(0, 400), F(-400, 400), Bits(0.0f)}), Pick({F(0, 400), F(-400, 400), Bits(180.0f)}),
                                Str(true)});
                DT_CASE(c, base, 00303D20);
            } else {
                Frame(c, live, {Str(true), F(0, 10), Vec(-100, 100), F(0, 200), F(0, 100), Str(true)});
                DT_CASE(c, base, 00303E70);
            }
            g_ret_mask_xmm0 = 0;
        }
        Reset();
        // the anim tree clear: an actor (type 0xb) whose entity has a tree or not, the trees the same or not, the
        // classname at -6, the clear list's count
        {
            const uint32_t e = Fill(Buf(0x300), 0x300), act = Buf(0x40), ae = Fill(Buf(0x300), 0x300);
            W8(e, uint8_t(Pick({0xB, 0xB, 0xD, 1})));
            W32(e + 0x240, act);
            W32(act, ae);
            const uint32_t tree = Buf(0x40);
            W32(ae + 0x254, Rand() % 2 ? tree : 0);
            W32(e + 0x254, Pick({0, tree, Buf(0x40)}));
            W32(e + 0x25C, Rep(true));
            W32(0x00987070, Rand() % 8);
            Frame(c, live, {Ent(e)});
            DT_CASE(c, base, 00304E60);
        }
        Reset();
        // the sounds: an alias string (empty, at -6), the entity's +0x3c4, the notify flag; the turret's weapon
        // sound kind 0..3
        {
            const uint32_t e = Fill(Buf(0x400), 0x400);
            W32(e + 0x3C4, Rand() % 3 ? 0 : 1);
            const uint32_t ti = Buf(0x100);
            W32(ti + 0x80, Rand() % 8);
            W32(e + 0x23C, Rand() % 5 ? ti : 0);
            switch (k % 3) {
            case 0:
                Frame(c, live, {Ent(e), Str(true), Rand()});
                DT_CASE(c, base, 00305D80);
                break;
            case 1:
                Frame(c, live, {Ent(e), Str(true), Vec(-10, 10), Rand() % 2});
                DT_CASE(c, base, 00305E70);
                break;
            default:
                Frame(c, live, {Ent(e), Rand() % 4});
                DT_CASE(c, base, 00305F90);
            }
        }
        Reset();
        // the actor anim pair: the timers +0x198, +0x19c, +0x1a0 (0, negative, positive) against the level time
        {
            const uint32_t e = Fill(Buf(0x300), 0x300), act = Fill(Buf(0x200), 0x200);
            W32(e + 0x240, Rand() % 6 ? act : 0);
            const uint32_t t = R32(0x0098540C);
            W32(act + 0x198, Rand() % 4 ? 0 : 1);
            W32(act + 0x19C, Pick({0, t, t + Rand() % 2000, t - Rand() % 2000}));
            W32(act + 0x1A0, Pick({0, Rand() % 2000, uint32_t(-int32_t(Rand() % 2000))}));
            Frame(c, live, {Ent(e), Rand(), Rand(), F(0, 1), F(0, 1)});
            DT_CASE(c, base, 00306E90);
        }
        Reset();
        // the visibility of another entity: a sentient (+0x244) or not
        {
            const uint32_t e = Fill(Buf(0x300), 0x300), t = Fill(Buf(0x300), 0x300), act = Fill(Buf(0x900), 0x900);
            W32(e + 0x240, Rand() % 6 ? act : 0);
            W32(t + 0x244, Rand() % 2 ? Buf(0x40) : 0);
            Frame(c, live, {Ent(e), Ent(t), F(0, 5)});
            DT_CASE(c, base, 00307ED0);
        }
        Reset();
        // the magic bullet: the weapon name empty, at -6 or found or not (0x2acb00's al)
        {
            Keep wt(0x0095F4D8, 4);
            const uint32_t tab = Buf(0x100);
            for (int i = 0; i < 0x40; i++) W32(tab + i * 4, Fill(Buf(0x600), 0x600));
            W32(0x0095F4D8, tab);
            g_seq = {Rand(), Pick({0, 1, 5})};
            Frame(c, live, {Str(true), Vec(-100, 100), Pick({Vec(-100, 100), Buf(12, true)})});
            DT_CASE(c, base, 00308720);
        }
        Reset();
        // the spawners: type 0xc or another, a targetname (+0x264) none, at -6 or not, +0x2f0 before or after the
        // level time, a memory context or none, the name argument's rep none or not, the spawn failing or not
        {
            const uint32_t e = Fill(Buf(0x400), 0x400), ne = Fill(Buf(0x300), 0x300);
            W8(e, uint8_t(Rand() % 3 ? 0xC : 2));
            W32(e + 0x264, Rep(true));
            W32(e + 0x25C, Rep(true));
            const uint32_t t = R32(0x0098540C);
            W32(e + 0x2F0, Pick({t, t + 5, t - 5}));
            const uint32_t name = Buf(4);
            W32(name, Rand() % 3 ? Buf(0x20) : 0);
            g_seq = {Rand(), Rand(), Pick({0, ne})};
            Frame(c, live, {Ent(e), name, Rand() % 2 ? Buf(0x40) : 0});
            if (k % 2) DT_CASE(c, base, 00308CC0);
            else DT_CASE(c, base, 00308DF0);
        }
    }
}
