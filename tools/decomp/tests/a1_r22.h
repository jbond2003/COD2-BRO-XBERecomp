// made-up cases for Stream_FindAnim (0x2902A0, src/decomp/cg_com_small3.cpp) with zones to search: the zone list
// made by the real 0x28FB10 (with no zone manager at 0x95F638 it lists the second argument's zone, so the search over
// the zones runs), the zone's anim map null or not, the map lookup (0x25010, stood in) finding an entry or not; and
// the list made by 0x28FF70 (stood in, nothing listed) and the early return while 0x95F636 is set.
// Then src/decomp/fe_hud_r22.cpp: HudCompLed_Update (timers around each of the triangle wave's bounds, zero, NaN),
// UIElement_SetTween (a tween record there or not, the allocation failing or not) and
// UIScreen_ShowControllerDisconnected (the string table lookups finding nothing, an entry without a string, a string);
// and four screen functions on made-up screens whose elements' methods are stand-ins: UIScreen_EnterList,
// UIScreen_EnterBonus, BonusViewer_Close (texture, movie and buffer there or not) and UIScreen_EnterWithSound.

DT_FN(00323730) DT_FN(003210F0) DT_FN(0032D710)
DT_FN(0031BC10) DT_FN(0031AB60) DT_FN(0031A6B0) DT_FN(0031F480)


DT_SUITE(a1_r22) {
    using namespace dt;
    X86Context c;
    Keep k1(0x0095F636, 1), k2(0x0095F638, 4);
    // the zone list maker runs as it is, the map lookup is stood in (eax from g_seq)
    const bool had_fb10 = DStand().count(0x0028FB10) != 0;
    const uint32_t fb10_pop = had_fb10 ? DStand()[0x0028FB10] : 0;
    DStand().erase(0x0028FB10);
    DStand()[0x00025010] = 0;
    for (int k = 0; k < 400; k++) {
        Reset();
        W8(0x0095F636, uint8_t(Rand() % 8 == 0));
        const bool manager = Rand() % 4 == 0;
        W32(0x0095F638, manager ? Buf(0x40) : 0);
        const uint32_t zones = Buf(0x100);
        const uint32_t zone = Rand() % 6;
        for (uint32_t i = 0; i < 0x100; i += 4) W32(zones + i, Rand() % 3 ? Buf(0x100) : 0);
        const uint32_t entry = Buf(8);
        W32(entry, Rand());
        g_seq = {Rand() % 3 ? entry : 0, Rand()};
        const uint32_t name = Buf(0x20);
        W32(name, Rand() % 2 ? Rand() : 0);
        Frame(c, live, {zones, zone, uint32_t(Rand() % 2 ? 1 : 0), Rand()});
        c.ebx = name;
        DT_CASE(c, base, 002902A0);
    }
    DStand().erase(0x00025010);
    if (had_fb10) DStand()[0x0028FB10] = fb10_pop;

    // a made-up object whose vtable's every slot is a stand-in popping `pop` bytes
    const auto Obj = [](uint32_t pop) {
        const uint32_t o = Buf(0x200), vt = Buf(0x200);
        const uint32_t fn = pop == 0 ? 0x0002B0A0u : pop == 4 ? 0x0001DC10u : 0x00015920u;
        for (uint32_t i = 0; i < 0x200; i += 4) W32(vt + i, fn);
        W32(o, vt);
        return o;
    };
    // the decompiled callees of the three stood in for these cases (those not already), with their pops
    static const uint32_t kCallees[][2] = {{0x00321650, 4}, {0x00042C10, 0}, {0x00024440, 0}, {0x0011EB50, 4},
                                           {0x0030F4D0, 0}, {0x0011D5E0, 4}, {0x0011D640, 0}, {0x00310010, 0},
                                           {0x00314C30, 0}, {0x00314B20, 0}, {0x0030C130, 0}, {0x00064660, 0},
                                           {0x00063630, 0}, {0x00055E40, 0}, {0x00056720, 8}};
    std::vector<uint32_t> added;
    for (const auto& e : kCallees)
        if (!DStand().count(e[0])) DStand()[e[0]] = e[1], added.push_back(e[0]);
    static const uint32_t kBounds[] = {0x0083ED38, 0x0083EEB8, 0x0083EB10, 0x0083ECB0};
    for (int k = 0; k < 600; k++) {
        // HudCompLed_Update: shown or not, a panel or not, the timer near one of the bounds (read both as a
        // double and as a float, to land on either side), 0, negative or NaN; dt small
        Reset();
        const uint32_t self = Buf(0x100);
        W8(self + 4, uint8_t(Rand() % 6 != 0));
        W32(self + 8, Rand() % 6 ? Buf(0x40) : 0);
        float t;
        switch (Rand() % 6) {
            case 0: t = 0.0f; break;
            case 1: t = -RandF(0.0f, 1.0f); break;
            case 2: t = std::numeric_limits<float>::quiet_NaN(); break;
            default: {
                // around one of the bounds as a float
                const uint32_t b = kBounds[Rand() % 4];
                const double v = Rand() % 2 ? double(kernel::G<double>(b)) : double(kernel::G<float>(b));
                t = float(v) + RandF(-0.3f, 0.3f);
                if (Rand() % 4 == 0) t = float(v);
            }
        }
        WF(self + 0xEC, t);
        g_force = true;
        g_force_eax = Obj(4);
        Frame(c, live, {Bits(Rand() % 3 ? RandF(0.0f, 0.2f) : 0.0f), Rand()});
        c.ecx = self;
        DT_CASE(c, base, 00323730);
        g_force = false;
    }
    for (int k = 0; k < 300; k++) {
        // UIElement_SetTween: the record there, or made (the allocation 0x42C10 stood in: a buffer or null)
        Reset();
        const uint32_t self = Buf(0x100);
        W8(self + 0x5C, uint8_t(Rand()));
        W32(self + 0x14, Rand() % 2 ? Buf(0x10) : 0);
        g_force = true;
        g_force_eax = Rand() % 3 ? Buf(0x10) : 0;
        Frame(c, live, {Rand(), Rand(), Bits(RandF(-10.0f, 10.0f)), Rand()});
        c.ecx = self;
        DT_CASE(c, base, 003210F0);
        g_force = false;
    }
    {
        // UIScreen_ShowControllerDisconnected: the string table (0x95F5D8) made up: its first map's lookup (0x231F0,
        // stood in, eax from g_seq) finding nothing (the other 98 maps empty), or an entry with or without a string
        Keep k3(0x0095F5D8, 4);
        DStand()[0x000231F0] = 8;
        for (int k = 0; k < 300; k++) {
            Reset();
            const uint32_t self = Obj(4);
            W32(self + 0x38, Rand() % 6 ? Obj(4) : 0);
            W32(self + 0x34, Rand() % 2 ? Buf(0x40) : 0);
            const uint32_t table = Buf(0x200, true), map = Buf(0x40, true), arr = Buf(0x10), slot = Buf(4, true);
            W32(table + 4, map);
            W32(map + 0x10, 1);
            W32(map + 0x14, arr);
            const uint32_t entry = Buf(0x10);
            W32(arr, entry);
            W32(entry + 8, Rand() % 2 ? Buf(0x10) : 0);
            const uint32_t s = R32(entry + 8);
            if (s) W32(s, 0x00414141u);
            W32(0x0095F5D8, table);
            // the stand-in results in turn (the hashes and the map lookups among them): the slot (the entry
            // found) or 0 (nothing)
            g_seq.clear();
            for (int i = 0; i < 8; i++) g_seq.push_back(Rand() % 2 ? slot : 0);
            Frame(c, live, {Rand()});
            c.ecx = self;
            DT_CASE(c, base, 0032D710);
        }
        DStand().erase(0x000231F0);
    }
    // a made-up screen: every word a stand-in object, the flags and handles set per case
    const auto Screen = [&](uint32_t pop) {
        const uint32_t s = Obj(pop);
        for (uint32_t i = 4; i < 0x200; i += 4) W32(s + i, Obj(pop));
        return s;
    };
    {
        Keep k4(0x0095F91A, 1), k5(0x0095F6FC, 4);
        for (int k = 0; k < 100; k++) {
            Reset();
            W32(0x0095F6FC, Buf(0x5000));
            Frame(c, live, {Rand()});
            c.ecx = Screen(8);
            DT_CASE(c, base, 0031BC10);
            Frame(c, live, {Rand()});
            c.ecx = Screen(8);
            DT_CASE(c, base, 0031AB60);
            Frame(c, live, {Rand()});
            c.ecx = Screen(4);
            DT_CASE(c, base, 0031F480);
            // the viewer in esi: its texture +0x4c, movie +0x44 (-1: none) and buffer +0x48 there or not
            const uint32_t v = Screen(4);
            W32(v + 0x4C, Rand() % 2 ? Buf(0x40) : 0);
            W32(v + 0x44, Rand() % 2 ? 0xFFFFFFFFu : Rand() % 8);
            W32(v + 0x48, Rand() % 2 ? Buf(0x40) : 0);
            Frame(c, live, {Rand()});
            c.esi = v;
            DT_CASE(c, base, 0031A6B0);
        }
    }
    for (const uint32_t a : added) DStand().erase(a);
}
