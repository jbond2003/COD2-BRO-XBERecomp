// cases for src/decomp/a3_r7.cpp: generated ones (dt::Soup: METHOD.md, "Generated cases"); the branch search
// (autotest.py) adds the rest
DT_FN(00204EC0) DT_FN(002052C0) DT_FN(0020D030) DT_FN(0020FB40) DT_FN(00211CB0) DT_FN(002128A0) DT_FN(00218790)
DT_FN(0021D250) DT_FN(00222820) DT_FN(00222F20)

DT_SUITE(a3_r7) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00204EC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002052C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0020D030);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0020FB40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00211CB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002128A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00218790);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021D250);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00222820);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00222F20);
    }
}

// hand cases for the branches the generated ones and the search miss
DT_SUITE(a3_r7_hand) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 300; k++) {
        // Actor_TurnToMoveHistory: a path or none, states 1, 7 and others, the move sum (left on the stack by the
        // stand-in of Actor_SumMoveHistory) zero or not, the facing near it or not
        {
            Soup(), SoupFrame(c, live);
            c.ecx = Buf(0x800), c.ebx = Buf(0x20);
            W16(c.ecx + 0x740, uint16_t(Pick({0, 1, 3, 0x8000})));
            W32(c.ecx + 0x278, Pick({1, 7, 7, 3}));
            W32(c.ecx + 0x77C, Rand() % 2), WF(c.ecx + 0x770, RandF(0.0f, 120.0f));
            WF(c.ebx + 0xC, RandF(-180.0f, 180.0f));
            for (uint32_t a = c.esp - 0x40; a < c.esp; a += 4) WF(a, Rand() % 3 ? RandF(-1.0f, 1.0f) : 0.0f);
            DT_CASE(c, base, 002052C0);
        }
        // Actor_CheckGoalRadius: the entity past twice the radius, past it, within a quarter of it or between,
        // the trace blocked at its start or not
        {
            Soup(), SoupFrame(c, live);
            c.ecx = Buf(0x1400), c.edx = Buf(0x60);
            const float r = RandF(10.0f, 500.0f);
            const float gx = RandF(-100.0f, 100.0f), gy = RandF(-100.0f, 100.0f), gz = RandF(-100.0f, 100.0f);
            WF(c.ecx + 0x1350, gx), WF(c.ecx + 0x1354, gy), WF(c.ecx + 0x1358, gz), WF(c.ecx + 0x135C, r * r);
            const float d = r * (k % 4 == 0 ? RandF(1.5f, 2.0f) : k % 4 == 1 ? RandF(1.0f, 1.4f) : k % 4 == 2 ? RandF(0.0f, 0.5f) : RandF(0.5f, 1.0f));
            WF(c.edx + 0x44, gx + d), WF(c.edx + 0x48, gy), WF(c.edx + 0x4C, gz);
            g_ret_mask_xmm0 = 1, g_ret_xmm0[0] = Pick({0, Bits(1.0f), Bits(0.5f)});
            DT_CASE(c, base, 0020D030);
            g_ret_mask_xmm0 = 0;
        }
        // Actor_RollChanceByEnemyDistance: the chance (0x20FE20, call 1) under 0.02 or not, the roll (rand, call 2)
        // under it or not
        {
            Soup(), SoupFrame(c, live);
            c.eax = Buf(0x100);
            WF(c.esp + 0xC, RandF(0.0f, 2.0f));
            g_ret_mask_xmm0 = 2, g_ret_xmm0[1] = Bits(Rand() % 4 ? RandF(0.0f, 1.0f) : RandF(0.0f, 0.03f));
            g_ret_mask_eax = 4, g_ret_eax[2] = Rand() % 0x8000;
            DT_CASE(c, base, 00211CB0);
            g_ret_mask_xmm0 = g_ret_mask_eax = 0;
        }
        // Actor_TickMoveTimer: the move state off, on in modes 1, 2 and others, the timer reaching 500 or not, its
        // entity handle live or not
        {
            Keep k1(0x0095F450, 4);
            Soup(), SoupFrame(c, live);
            const uint32_t m = Buf(0x60);
            W32(m + 0x20, Rand() % 6 ? 1 : 0), W32(m + 0x48, Pick({1, 2, 2, 0}));
            W32(m + 0x24, Rand() % 600), W32(m + 0x50, Rand() % 600), W32(m + 0x44, Handle());
            W32(0x0095F450, m);
            DT_CASE(c, base, 00218790);
        }
    }
}
