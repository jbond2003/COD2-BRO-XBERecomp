// cases for agent 3's large functions (0x1E0000 and above, 300+ instructions), each building what its function reads.
DT_FN(00214050) DT_FN(002144F0)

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

    for (int k = 0; k < 300; k++) {
        // Path_BuildFromNodes: the path (ecx), a chain of nodes from the start node to the goal by their parents
        // (+0x74; 1 to 40 of them, past 32 spilling into the scratch at 0x950E00), node numbers naming records of a
        // made-up node table (0x95F4F4: two blocks of eight records of types 0x10, 0x11 or other) for the negotiation
        // walk, whose name compares (ScriptString_EqualsString) answer from g_seq after the trim's call
        Reset();
        Keep k1(0x00950E00, 0x4000), k2(0x0095F4F4, 4);
        {
            const uint32_t path = Buf(0x400), pt = Buf(16), tbl = Buf(0x20);
            for (uint32_t o = 0; o < 0x400; o += 4) WF(path + o, RandF(-500, 500));
            W16(path + 0x380, uint16_t(Pick({0u, 0u, 1u, Rand() % 40})));
            W32(path + 0x3BC, Rand());
            for (uint32_t o = 0; o < 12; o += 4) WF(pt + o, RandF(-500, 500));
            W32(0x0095F4F4, tbl);
            for (uint32_t b = 0; b < 2; b++) {
                const uint32_t blk = Buf(0x20), recs = Buf(0x80 * 8);
                W32(tbl + 8 + b * 4, Rand() % 8 ? blk : 0);
                W32(blk + 0x10, Rand() % 8 ? recs : 0);
                for (uint32_t r = 0; r < 8; r++) W32(recs + r * 0x80 + 0x28, Pick({0x10u, 0x11u, 0x10u, 0x11u, Rand() % 0x20}));
            }
            const int n = Rand() % 3 ? 1 + Rand() % 12 : Rand() % 8 ? 1 + Rand() % 40 : 0x240 + Rand() % 16;
            std::vector<uint32_t> nodes;
            for (int i = 0; i < n; i++) {
                const uint32_t nd = Buf(0x80);
                for (uint32_t o = 0x44; o < 0x50; o += 4) WF(nd + o, RandF(-500, 500));
                W16(nd, uint16_t(Rand() % 8 ? ((1 + Rand() % 2) << 9) | (Rand() % 8) : Pick({0u, 0xFFFFu, Rand()})));
                nodes.push_back(nd);
            }
            for (int i = 0; i + 1 < n; i++) W32(nodes[i] + 0x74, nodes[i + 1]);
            W32(nodes[n - 1] + 0x74, 0);
            // the start point on the start node sometimes, the first point on the path's end point sometimes
            if (Rand() % 3 == 0) W32(pt, R32(nodes[0] + 0x44)), W32(pt + 4, Rand() % 3 ? R32(nodes[0] + 0x48) : Rand());
            if (Rand() % 3 == 0) {
                const uint32_t src = Rand() % 2 ? pt : nodes[0] + 0x44;
                for (uint32_t o = 0; o < 12; o += 4) W32(path + 0x390 + o, Rand() % 6 ? R32(src + o) : Rand());
            }
            Frame(c, live, {Rand(), pt, nodes[n - 1], nodes[0], Pick({0u, 1u}), Pick({0u, 1u, Rand()})});
            c.ecx = path, c.edx = Rand();
            g_seq.push_back(Rand());
            for (int i = 0; i < 48; i++) g_seq.push_back(Rand() % 4 ? 0u : Pick({1u, 0x100u, 0x101u}));
        }
        DT_CASE(c, base, 002144F0);
    }
}
