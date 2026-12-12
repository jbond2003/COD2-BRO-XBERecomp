// cases for agent 3 round 14: two BroScr script threads (0x1E1CF0, 0x1E3C80) cut off at a chosen stand-in call, with
// their script interface slots pointed at the stand-in of 0x11D640 and the key field lookups answering from g_seq
// (pointers to the hashes the loops test, made-up words or 0); the script VM's register save (0x2F5690).
DT_FN(001E1CF0) DT_FN(001E3C80) DT_FN(002F5690)

DT_SUITE(a3_n14) {
    using namespace dt;
    X86Context c;

    for (int k = 0; k < 150; k++) {
        // Scr_SaveContext: random registers and flags, the block in the argument
        Reset();
        const uint32_t blk = Buf(0x30);
        Frame(c, live, {blk});
        c.cf = Rand() % 2, c.zf = Rand() % 2, c.sf = Rand() % 2, c.of = Rand() % 2, c.pf = Rand() % 2;
        c.df = Rand() % 4 == 0, c.xflags = Rand() & 0x240000u;
        DT_CASE(c, base, 002F5690);
    }

    {
        Keep slots(0x00922150, 0xE00);
        for (uint32_t s = 0x00922150; s < 0x00922F50; s += 4)
            if (s == 0x00922188 || s == 0x00922DC0 || s == 0x00922584 || s == 0x00922590 || s == 0x00922594 ||
                s == 0x00922684 || s == 0x0092272C || s == 0x00922DF4)
                W32(s, 0x0011D640);
        // a g_seq of stand-in results: the hashes the loops test (as words, and behind pointers), 0, small numbers
        // and pointers to made-up words
        const auto Seq = [&](std::initializer_list<uint32_t> words) {
            std::vector<uint32_t> ptrs;
            for (uint32_t w : words) {
                const uint32_t p = Buf(16);
                W32(p, w);
                ptrs.push_back(p);
            }
            for (int i = 0; i < 40; i++) {
                const uint32_t r = Rand() % 8;
                g_seq.push_back(r < 4   ? ptrs[Rand() % ptrs.size()]
                               : r < 5 ? 0u
                               : r < 6 ? Buf(16)
                               : Rand() % 3 ? Rand() % 16 : Rand());
            }
        };
        for (int k = 0; k < 400; k++) {
            // BroScr_AnimScript_Reacquire: the state hash 0x19669CD9 and the key field values 0xC4A729A7 and
            // 0x385D90 behind pointers, so each loop's tests go both ways
            Reset();
            Seq({0x19669CD9u, 0xC4A729A7u, 0xC4A729A7u, 0x385D90u, 0x385D90u, Rand()});
            for (int i = 0; i < 40; i++)
                if (Rand() % 6 == 0) g_seq[i] = 0x19669CD9u;
            g_end_after = Rand() % 4 ? 1 + Rand() % 38 : 38;
            Frame(c, live, {Rand() % 2 ? Buf(0x40) : Rand()});
            DT_CASE(c, base, 001E3C80);
        }
        for (int k = 0; k < 400; k++) {
            // BroScr_TurretSetAIMode: the mode 0x6C271E5A or another; the key field 0x1B227 found (a pointer) or
            // made (0x2FB3D0's block or 0); the object at 0x922EF8 made up
            Reset();
            Keep k1(0x00922EF8, 4);
            W32(0x00922EF8, Buf(0x200));
            Seq({Rand(), 0u, Rand() % 16});
            g_end_after = Rand() % 4 ? 1 + Rand() % 38 : 38;
            Frame(c, live, {Buf(0x40), Buf(0x40), Rand(), Pick({0x6C271E5Au, 0x6C271E5Au, Rand()})});
            DT_CASE(c, base, 001E1CF0);
        }
    }
}
