// cases for src/decomp/a3_r10.cpp: generated ones (dt::Soup: METHOD.md, "Generated cases"); the branch search
// (autotest.py) adds the rest
DT_FN(002A8890) DT_FN(002AE610) DT_FN(002AFCB0) DT_FN(002B2E80) DT_FN(002BA830) DT_FN(002C4F50) DT_FN(002C7550)
DT_FN(002F10D0)

DT_SUITE(a3_r10) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A8890);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002AE610);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002AFCB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002B2E80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002BA830);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002C4F50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002C7550);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002F10D0);
    }
}

// hand cases for the branches the generated ones and the search miss
DT_SUITE(a3_r10_hand) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 300; k++) {
        // CL_SceneFX_f: no argument or one ("-1", "1", "0", "2"), the scene value 0 or 500; atof runs as itself
        {
            Keep k1(0x00934248, 4), k2(0x0092DF94, 4), k3(0x0095F4F8, 4);
            Soup(), SoupFrame(c, live);
            const uint32_t s = Buf(16, true), scene = Buf(0x200);
            static const char* const args[] = {"-1", "1", "0", "2"};
            std::memcpy(&kernel::G<char>(s), args[Rand() % 4], 3);
            WF(scene + 0x1A0, Rand() % 2 ? 0.0f : 500.0f);
            W32(0x00934248, Pick({0, 1, 2, 3})), W32(0x0092DF94, s), W32(0x0095F4F8, scene);
            g_stand = false;
            DT_CASE(c, base, 002AFCB0);
            g_stand = true;
        }
        // ChopWinding: the back part (left in the frame by the clip, stood in here) there or not, already freed
        // or not
        {
            Soup(), SoupFrame(c, live);
            c.esi = Buf(0x40);
            W32(c.esi, Pick({0xDEADDEAD, 3}));
            for (uint32_t a = c.esp - 0x20; a < c.esp; a += 4) {
                const uint32_t w = Buf(0x40);
                W32(w, Pick({0xDEADDEAD, 4}));
                W32(a, Rand() % 2 ? 0 : w);
            }
            DT_CASE(c, base, 002C7550);
        }
    }
}
