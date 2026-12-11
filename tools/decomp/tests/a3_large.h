// cases for agent 3's large functions (0x1E0000 and above, 300+ instructions), each building what its function reads.
DT_FN(00214050)

DT_SUITE(a3_large) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 200; k++) {
        // Path_TryDodge: the position (eax), the path (ecx: 34 points of 0x1C bytes, then its counts and lookahead),
        // two points (arguments 0 and 1), the point index, two trace arguments, a third pointer and the rejoin flag;
        // the traces (Path_TraceAhead) answer from g_seq; the trace's out point (the frame's +0x1C) sometimes one of
        // the path's points so the equal-point compares go both ways
        Reset();
        {
            const uint32_t path = Buf(0x400), pos = Buf(16), p0 = Buf(16), p1 = Buf(16), p5 = Buf(16);
            for (uint32_t o = 0; o < 0x3B0; o += 4) WF(path + o, Rand() % 16 ? RandF(-500, 500) : OddFloat());
            for (uint32_t o = 0x3B0; o < 0x3E0; o += 4) WF(path + o, Rand() % 8 ? RandF(-64, 64) : OddFloat());
            // one case in four goes straight to the end compare: both traces clear, the third too, with the out
            // point on the current point
            const bool same = Rand() % 4 == 0;
            const uint32_t idx = same || Rand() % 4 ? Rand() % 30 : 26 + Rand() % 6;
            W16(path + 0x380, uint16_t(Rand() % 34)), W16(path + 0x382, uint16_t(Rand() % 34));
            W16(path + 0x384, uint16_t(Rand() % 4));
            W16(path + 0x386, uint16_t(same ? idx - Rand() % 2 : Rand() % 3 ? idx + Rand() % 3 - 1 : Rand() % 34));
            W16(path + 0x388, uint16_t(Rand() % 4 ? Rand() % 30 : 26 + Rand() % 6));
            W32(path + 0x3BC, Rand());
            for (uint32_t o = 0; o < 16; o += 4)
                WF(pos + o, RandF(-500, 500)), WF(p0 + o, RandF(-500, 500)), WF(p1 + o, RandF(-500, 500)),
                    WF(p5 + o, RandF(-500, 500));
            Frame(c, live, {p0, p1, idx, Rand() % 4, Rand() % 4, p5, Pick({0u, 1u, Rand()})});
            c.eax = pos, c.ecx = path;
            // the frame's out point (esp+0x1C after the four pushes: the entry esp - 0x18)
            const uint32_t out = c.esp - 0x18;
            for (uint32_t o = 0; o < 12; o += 4) WF(out + o, RandF(-500, 500));
            if (same || Rand() % 3 == 0) {
                const uint32_t pt = path + (same || Rand() % 2 ? idx : Rand() % 32) * 0x1C;
                W32(out, R32(pt)), W32(out + 4, Rand() % 4 ? R32(pt + 4) : Rand());
            }
            if (same) g_seq = {1u, 1u, 1u};
            for (int i = 0; i < 12; i++) g_seq.push_back(Rand() % 2);
        }
        DT_CASE(c, base, 00214050);
    }
}
