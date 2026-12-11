// made-up cases for the functions of agent 1, round 1 (src/decomp/*: blocks "a1 round 1"): generated cases (dt::Soup)
// for those without loops over what they read or calls through pointers; cases of their own for the loops over a
// counted table (a count 0 to 5, sometimes 0 or below) and for the calls through a pointer (the script
// interface's free (0x92292C) and call (0x922B94) slots and a functor's function (+4) pointed at a stand-in).

DT_FN(00011200) DT_FN(00011220) DT_FN(00013720) DT_FN(00013D90) DT_FN(00014590) DT_FN(000153B0) DT_FN(00015C70) DT_FN(00015CB0) DT_FN(00015CF0) DT_FN(00015D30) DT_FN(00015D70) DT_FN(00015DB0) DT_FN(00015DF0) DT_FN(00015E10) DT_FN(00015E30) DT_FN(00015E50) DT_FN(00015E70) DT_FN(00015E90) DT_FN(00015EB0) DT_FN(00016990) DT_FN(00016A00) DT_FN(00016A70) DT_FN(00016AF0) DT_FN(00016B70) DT_FN(00016B90) DT_FN(00016BB0) DT_FN(00016BD0) DT_FN(00016BF0) DT_FN(0001C290) DT_FN(0001C2D0) DT_FN(0001EC40) DT_FN(0001EDD0) DT_FN(0001EDF0) DT_FN(00020120) DT_FN(00020470) DT_FN(00022560) DT_FN(000232B0) DT_FN(00023550) DT_FN(00029B70) DT_FN(0002B2C0) DT_FN(0002B4C0) DT_FN(0002BE40) DT_FN(00047670) DT_FN(00051510) DT_FN(00051540) DT_FN(000B3050) DT_FN(000B3090) DT_FN(000B3110) DT_FN(000B3130) DT_FN(000B31C0) DT_FN(000B38A0) DT_FN(000B3BA0) DT_FN(000B3BD0) DT_FN(000B4030) DT_FN(000B4450) DT_FN(000B44A0) DT_FN(000B47B0) DT_FN(000B47E0) DT_FN(000B48C0) DT_FN(000B49B0) DT_FN(000B4B10) DT_FN(000B4BC0) DT_FN(000B56E0) DT_FN(000B5710) DT_FN(000B58C0) DT_FN(000B5980) DT_FN(000B5AA0) DT_FN(000B5F90) DT_FN(000B72F0) DT_FN(000B7330) DT_FN(000B7550) DT_FN(000B9300) DT_FN(000B93D0) DT_FN(000B9410) DT_FN(000B9430) DT_FN(000B9440) DT_FN(000BAAE0) DT_FN(000BBCC0) DT_FN(000BCB40) DT_FN(000C2DA0) DT_FN(001203E0) DT_FN(001213E0) DT_FN(00124AA0) DT_FN(00124BC0) DT_FN(00145C80) DT_FN(001467E0) DT_FN(001555E0) DT_FN(0017A3A0) DT_FN(0017AB40) DT_FN(0017B680) DT_FN(0017B6F0) DT_FN(0017B7D0) DT_FN(0017B840) DT_FN(0017B8C0) DT_FN(0017B930) DT_FN(0017C8B0) DT_FN(0017C920) DT_FN(0017C9A0)

DT_SUITE(a1_r1) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00011200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00011220);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00013720);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00013D90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00014590);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000153B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00015C70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00015CB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00015CF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00015D30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00015D70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00015DB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00015DF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00015E10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00015E30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00015E50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00015E70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00015E90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00015EB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00016990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00016A00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00016A70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00016AF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00016B70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00016B90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00016BB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00016BD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00016BF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0001C290);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0001C2D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0001EC40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0001EDD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0001EDF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00020120);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00020470);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00022560);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000232B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00023550);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00029B70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0002B2C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0002B4C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0002BE40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00047670);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00051510);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00051540);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B3050);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B3090);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B3110);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B3130);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B31C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B4030);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B4450);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B44A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B47B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B47E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B48C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B49B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B4B10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B4BC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B56E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B5710);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B5AA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B5F90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B72F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B7330);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B7550);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B9300);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B93D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B9410);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B9430);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000B9440);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BAAE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BBCC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000BCB40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000C2DA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001203E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001213E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00124AA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00124BC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001467E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001555E0);
    }
}

DT_SUITE(a1_r1_hand) {
    using namespace dt;
    X86Context c;
    const uint32_t kStand = 0x0011D640;  // a stand-in (pops nothing)
    const auto Count = []() -> uint32_t { return Rand() % 5 == 0 ? Pick({0u, 0xFFFFFFFFu, 0x80000000u}) : Rand() % 6; };
    for (int k = 0; k < 100; k++) {
        // a ragdoll's body table (+0x28, count +0x2C), some bodies unset
        {
            Reset();
            const uint32_t obj = Buf(0x80), n = Rand() % 6, tab = Buf(4 * n + 4);
            for (uint32_t i = 0; i < n; i++) W32(tab + 4 * i, MaybeZero(Buf(0x140)));
            W32(obj + 0x28, tab), W32(obj + 0x2C, Rand() % 6 ? n : 0);
            Frame(c, live, {Bits(RandF(-10.0f, 10.0f))});
            c.ecx = obj;
            DT_CASE(c, base, 000B38A0);
        }
        for (int f = 0; f < 2; f++) {
            Reset();
            const uint32_t obj = Buf(0x80);
            W32(obj + 0x2C, Count());
            Frame(c, live, {Bits(RandF(-10.0f, 10.0f))});
            c.ecx = obj;
            if (f == 0) DT_CASE(c, base, 000B3BA0);
            else DT_CASE(c, base, 000B3BD0);
        }
        // a constraint pool: blocks (+0), pointer table (+4), index table (+8), count (+0xC)
        for (int f = 0; f < 2; f++) {
            Reset();
            const uint32_t obj = Buf(0x20), n = Count(), m = n < 6 ? n : 0;
            W32(obj, Buf(0xF0 * m + 4)), W32(obj + 4, Buf(4 * m + 4)), W32(obj + 8, Buf(4 * m + 4)), W32(obj + 0xC, n);
            Frame(c, live, {});
            c.ecx = obj;
            if (f == 0) DT_CASE(c, base, 000B58C0);
            else DT_CASE(c, base, 000B5980);
        }
        // functors: their function (+4) a stand-in
        {
            Reset();
            const uint32_t obj = Buf(0x40);
            W32(obj + 4, kStand);
            Frame(c, live, {Rand(), Rand()});
            c.ecx = obj;
            DT_CASE(c, base, 0017A3A0);
            Reset();
            const uint32_t obj2 = Buf(0x40);
            W32(obj2 + 4, kStand);
            Frame(c, live, {Rand(), Rand()});
            c.ecx = obj2;
            DT_CASE(c, base, 0017AB40);
        }
        // deleting destructors: the script interface's free (0x92292C) a stand-in, the flag's bit 0 set or not
        {
            Keep slot(0x0092292C, 4);
            W32(0x0092292C, kStand);
            Reset(), Frame(c, live, {Rand() % 2 ? 1u : Rand() & ~1u}), c.ecx = Buf(0x40), DT_CASE(c, base, 0017B680);
            Reset(), Frame(c, live, {Rand() % 2 ? 1u : Rand() & ~1u}), c.ecx = Buf(0x40), DT_CASE(c, base, 0017B6F0);
            Reset(), Frame(c, live, {Rand() % 2 ? 1u : Rand() & ~1u}), c.ecx = Buf(0x40), DT_CASE(c, base, 0017B7D0);
            Reset(), Frame(c, live, {Rand() % 2 ? 1u : Rand() & ~1u}), c.ecx = Buf(0x40), DT_CASE(c, base, 0017B840);
            Reset(), Frame(c, live, {Rand() % 2 ? 1u : Rand() & ~1u}), c.ecx = Buf(0x40), DT_CASE(c, base, 0017B8C0);
            Reset(), Frame(c, live, {Rand() % 2 ? 1u : Rand() & ~1u}), c.ecx = Buf(0x40), DT_CASE(c, base, 0017B930);
            Reset(), Frame(c, live, {Rand() % 2 ? 1u : Rand() & ~1u}), c.ecx = Buf(0x40), DT_CASE(c, base, 0017C8B0);
            Reset(), Frame(c, live, {Rand() % 2 ? 1u : Rand() & ~1u}), c.ecx = Buf(0x40), DT_CASE(c, base, 0017C920);
            Reset(), Frame(c, live, {Rand() % 2 ? 1u : Rand() & ~1u}), c.ecx = Buf(0x40), DT_CASE(c, base, 0017C9A0);
        }
        // the wing turret's init: its argument the undefined value (0x922EC0) or not, the call slot (0x922B94) a stand-in
        {
            Keep slot(0x00922B94, 4);
            W32(0x00922B94, kStand);
            Reset();
            Frame(c, live, {Rand(), Rand() % 2 ? R32(0x00922EC0) : Rand()});
            DT_CASE(c, base, 00145C80);
        }
    }
}
