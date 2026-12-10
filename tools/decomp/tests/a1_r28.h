// made-up cases for the functions of src/decomp/a1_r28.cpp whose branches the search (autotest.py) does not reach:
// the script interface's slots (0x922158 the formatter, 0x922928 the allocator, 0x922168/0x922170 the thread
// starts, 0x92218C, 0x922B20) pointed at the bare ret 0x30F000, or at the stand-in of 0x11D640 (its eax
// from g_seq) where the caller follows a flag; the stack below the frame filled with letters, zeros and
// floats (the formatter's buffer and the vectors the bare ret leaves unwritten); flat curves for the peak
// interpolation; equal and different floats for the float key compare (the stand-in for 0x1EF056 leaves the x87
// top, set to the value or not); allocations that fail.

DT_FN(00104F00) DT_FN(00104F70) DT_FN(0011A960) DT_FN(0011B4D0) DT_FN(0011DA90) DT_FN(0011DE70) DT_FN(0011DF30)
DT_FN(0011DF90) DT_FN(0011DFF0) DT_FN(0011E050) DT_FN(0011EC80) DT_FN(0011ECD0) DT_FN(0011FC80)

DT_SUITE(a1_r28) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    const uint32_t kRet = 0x0030F000, kSeq = 0x0011D640;
    // the stack below the case's frame: letters, a NUL now and then, zeros and floats
    const auto StackFill = [](X86Context& c, uint32_t n) {
        for (uint32_t a = c.esp - n; a < c.esp; a += 4) {
            switch (Rand() % 6) {
            case 0: W32(a, 0); break;
            case 1: case 2: W32(a, Bits(RandF(-50.0f, 50.0f))); break;
            default:
                for (uint32_t i = 0; i < 4; i++) W8(a + i, Rand() % 8 ? uint8_t('0' + Rand() % 60) : 0);
            }
        }
    };
    const auto Floats = [](uint32_t n) {
        const uint32_t a = Buf(n * 4 + 4);
        for (uint32_t i = 0; i < n; i++) W32(a + i * 4, Bits(RandF(-10.0f, 10.0f)));
        return a;
    };
    for (int k = 0; k < 200; k++) {
        Reset();
        // the curve conversion: counts 0 to 8 (the per value loop), a rate of 0 (taken as 1) or not
        Frame(c, live, {Buf(0x40), Rand() % 9, Rand() % 3 ? Bits(RandF(0.1f, 100.0f)) : 0u, Floats(8)});
        DT_CASE(c, base, 00104F00);
        // the peak: a flat curve (the middle the mean of its neighbours) or not
        {
            Reset();
            const int a = int(Rand() % 200) - 100, b = int(Rand() % 200) - 100, m = (a + b) / 2;
            const float mid = Rand() % 2 ? float(m) : RandF(-100.0f, 100.0f);
            Frame(c, live, {Bits(float(a)), Bits((a + b) % 2 == 0 ? mid : float(m)), Bits(float(b)), Buf(4)});
            DT_CASE(c, base, 00104F70);
        }
        // the functor thread starts: the allocation failing (eax 0 through the bare ret) or not; the stop flag
        W32(0x00922928, kRet), W32(0x00922170, kRet), W32(0x00922168, kRet), W32(0x0092218C, kSeq);
        Reset();
        Frame(c, live, {Buf(0x10), Rand(), Rand(), Buf(0x10), Rand(), Rand()});
        c.eax = Rand() % 2 ? 0 : Buf(0x10);
        DT_CASE(c, base, 0011A960);
        Reset();  // the stand-in log from the start, so g_seq counts this case's calls
        g_seq = {Rand() % 2};
        Frame(c, live, {Buf(0x10), Rand(), Rand(), Buf(0x10), Rand(), Rand()});
        c.eax = Rand() % 2 ? 0 : Buf(0x10);
        DT_CASE(c, base, 0011B4D0);
        g_seq.clear();
        // the float key compare: the x87 top equal to the value, different, or a NaN
        {
            Reset();
            const float v = RandF(-100.0f, 100.0f);
            Frame(c, live, {Bits(v), Buf(0x10)});
            c.st[c.top] = Pick({0u, 1u, 2u}) == 0 ? double(v) : Rand() % 2 ? double(v) + 1.0 : std::nan("");
            DT_CASE(c, base, 0011DA90);
        }
        // the formatters: the text the bare ret leaves in the stack buffer, empty or not
        W32(0x00922158, kRet);
        for (const uint32_t a : {0x0011DE70u, 0x0011DF30u, 0x0011DF90u, 0x0011DFF0u, 0x0011E050u, 0x0011EC80u,
                                 0x0011ECD0u}) {
            Reset();
            Frame(c, live, {Rand() % 2 ? Rand() % 1000 : Bits(RandF(-1000.0f, 1000.0f))});
            c.ecx = Buf(8);
            W32(c.ecx, Rand() % 2 ? 0 : Buf(0x20));
            StackFill(c, 0x200);
            switch (a) {
            case 0x0011DE70u: DT_CASE(c, base, 0011DE70); break;
            case 0x0011DF30u: DT_CASE(c, base, 0011DF30); break;
            case 0x0011DF90u: DT_CASE(c, base, 0011DF90); break;
            case 0x0011DFF0u: DT_CASE(c, base, 0011DFF0); break;
            case 0x0011E050u: DT_CASE(c, base, 0011E050); break;
            case 0x0011EC80u: DT_CASE(c, base, 0011EC80); break;
            default: DT_CASE(c, base, 0011ECD0); break;
            }
        }
        // the distance check: either name matching (ScriptString_Equals from g_seq) or neither, and the vectors the
        // bare ret leaves on the stack against the limit
        W32(0x00922B20, kRet);
        Reset();
        g_seq = {Pick({0u, 0u, 1u}), Pick({0u, 0u, 1u})};
        Frame(c, live, {Buf(4), Rand(), Buf(8)});
        for (uint32_t a = c.esp - 0x100; a < c.esp; a += 4) W32(a, Bits(RandF(-100.0f, 100.0f)));
        DT_CASE(c, base, 0011FC80);
        g_seq.clear();
    }
}

// the global sweep: each function below run with the .data globals it reads (listed) set to varied values -
// as they were, 0, small numbers, -1, floats and odd floats, pointers into a soup, random words - so a change
// that only shows when such a global is not 0 (a scale, a fraction, a flag) cannot hide; args from SoupFrame, with an entity handle among the first three

DT_FN(00105700) DT_FN(0011A4A0) DT_FN(0011A500) DT_FN(0011A610) DT_FN(0011B340) DT_FN(0011BA30) DT_FN(0011C100)
DT_FN(0011C130) DT_FN(0011D040) DT_FN(0011D2D0)

DT_SUITE(a1_r28_globals) {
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
    // Spec_BandEnergies: 8C4320 8C4324
    {
        const uint32_t gl[] = {0x008C4320u, 0x008C4324u};
        uint32_t was[2];
        for (int i = 0; i < 2; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 2; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 00105700);
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // ScrIface_GetVec3_61C: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0011A4A0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrIface_GetVec3_620: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0011A500);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrIface_GetVec3_284: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0011A610);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrIface_GetVec3_280: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0011B340);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrIface_GetVec3_524: 922EB8
    {
        const uint32_t gl[] = {0x00922EB8u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0011BA30);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // KeyTable_Default35AAF3: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0011C100);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // KeyTable_DefaultD8D2AA25: 922ED0
    {
        const uint32_t gl[] = {0x00922ED0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0011C130);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrParams_InitDefaults: 922EAC 922EC0
    {
        const uint32_t gl[] = {0x00922EACu, 0x00922EC0u};
        uint32_t was[2];
        for (int i = 0; i < 2; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 2; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0011D040);
        }
        for (int i = 0; i < 2; i++) W32(gl[i], was[i]);
    }
    // ScrRecord_Construct: 922EC0
    {
        const uint32_t gl[] = {0x00922EC0u};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0011D2D0);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
    // ScrNative_DistanceCheck: 922EEC
    {
        const uint32_t gl[] = {0x00922EECu};
        uint32_t was[1];
        for (int i = 0; i < 1; i++) was[i] = R32(gl[i]);
        for (int k = 0; k < 300; k++) {
            Soup();
            for (int i = 0; i < 1; i++) W32(gl[i], G(was[i]));
            SoupFrame(c, live);
            Ent(c);
            DT_CASE(c, base, 0011FC80);
        }
        for (int i = 0; i < 1; i++) W32(gl[i], was[i]);
    }
}
