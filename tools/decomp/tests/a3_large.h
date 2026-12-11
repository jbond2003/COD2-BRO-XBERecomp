// cases for agent 3's large functions (0x1E0000 and above, 300+ instructions), each building what its function reads.
DT_FN(00214050) DT_FN(002144F0) DT_FN(00260B60) DT_FN(00266650)
DT_FN(0026C010) DT_FN(00250340) DT_FN(002EB610)
DT_FN(00286DA0) DT_FN(002D14B0) DT_FN(0022CA00) DT_FN(00210150)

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
                for (uint32_t r = 0; r < 8; r++)
                    W32(recs + r * 0x80 + 0x28, Pick({0x10u, 0x11u, 0x10u, 0x11u, Rand() % 0x20}));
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

    for (int k = 0; k < 300; k++) {
        // Vehicle_UpdateTurretAim: the vehicle entity (argument), its info (+0x248) naming a turret def in the table
        // at 0x950A28 (+0x178); every stand-in answers one made-up entity (the target and the owner: their origin,
        // their client at +0x23C); the frame below the entry filled with small floats, as the stand-ins of the angle
        // helpers leave their outputs unwritten, so the on-target compares go both ways; the rate helper 0x24C1D0
        // runs as it is (a stand-in would clobber the ecx the function keeps across it)
        Reset();
        const uint32_t slot = Rand() % 8;
        Keep k1(0x00950A28 + slot * 4, 4), k2(0x00947B0C, 4);
        {
            const uint32_t ent = Buf(0x400), info = Buf(0x400), def = Buf(0x100), tgt = Buf(0x300), cl = Buf(0x100);
            for (uint32_t o = 0; o < 0x400; o += 4) WF(info + o, RandF(-200, 200));
            for (uint32_t o = 0; o < 0x100; o += 4) WF(def + o, RandF(-90, 90)), WF(cl + o, RandF(-90, 90));
            for (uint32_t o = 0x140; o < 0x14C; o += 4) WF(tgt + o, RandF(-500, 500));
            W32(0x00950A28 + slot * 4, def);
            W16(info + 0x178, uint16_t(slot));
            W32(info + 0x1C8, Rand() % 6 ? 1 + Rand() % 4 : 0);
            W32(info + 0x1CC, Rand() % 2 ? Rand() : 0);
            W32(info + 0x2C4, Rand() % 6 ? Rand() % 32 : uint32_t(-1));
            W32(info + 0x18C, Rand() % 4);
            WF(info + 0x290, Rand() % 3 ? RandF(-120, 120) : RandF(-1, 1));
            WF(info + 0x294, Rand() % 3 ? RandF(-120, 120) : RandF(-1, 1));
            if (Rand() % 3 == 0) W32(info + 0x2F4, 0);
            W32(ent + 0x248, info);
            W32(ent + 0x350, Rand() % 6 ? 1 + Rand() % 100 : Pick({0u, uint32_t(-5)}));
            W32(ent + 0x1A0, Rand() % 2 ? Rand() : 0);
            W32(ent + 0x224, Rand()), W32(tgt + 0x224, Rand());
            W32(def + 0x3C, Rand() % 2);
            // the arcs at 0 sometimes, so a clamped angle is 0 and the aim state's equal compares go both ways
            for (uint32_t o = 0xB8; o < 0xC8; o += 4)
                if (Rand() % 3 == 0) W32(def + o, 0);
            W32(tgt + 0x23C, cl);
            W32(cl + 0xC0, Rand() % 2 ? 0x200000u : Rand() & ~0x200000u);
            W32(0x00947B0C, Rand());
            g_force = true, g_force_eax = tgt;
            Frame(c, live, {ent});
            for (uint32_t a = c.esp - 0x200; a < c.esp; a += 4)
                WF(a, Rand() % 2 ? RandF(-4, 4) : Rand() % 4 ? RandF(-0.02f, 0.02f) : 0.0f);
        }
        DT_CASE(c, base, 00260B60);
        g_force = false;
    }

    for (int k = 0; k < 300; k++) {
        // Vehicle_UpdateEngineSound: the frame time (eax), the vehicle entity (ebx) and its info (+0x248): the levels
        // often 0, 1 or near them, the loops' handles -1 or live, the aim state 0-3
        Reset();
        const uint32_t slot = Rand() % 8;
        Keep k1(0x00950A28 + slot * 4, 4);
        {
            const uint32_t ent = Buf(0x400), info = Buf(0x400);
            W32(0x00950A28 + slot * 4, Rand());
            W16(info + 0x178, uint16_t(slot));
            W32(ent + 0x248, info);
            W32(ent + 0x1A0, Rand() % 4 ? Rand() : 0);
            WF(ent + 0x2FC, Rand() % 2 ? RandF(0, 0.99f) : RandF(0, 30));
            for (uint32_t o = 0x110; o < 0x11C; o += 4) WF(info + o, Rand() % 2 ? RandF(-0.5f, 0.5f) : RandF(-30, 30));
            for (uint32_t o = 0x23C; o <= 0x240; o += 4)
                WF(info + o, Rand() % 3 ? RandF(-1.5f, 1.5f) : Rand() % 2 ? 0.0f : Rand() % 2 ? 1.0f : OddFloat());
            W8(info + 0x238, uint8_t(Rand() % 2));
            W32(info + 0x200, Rand() % 4 ? 1 : 0);
            for (uint32_t o = 0x20C; o <= 0x218; o += 4) W32(info + o, Rand() % 2 ? 0xFFFFFFFFu : Rand() % 64);
            W32(info + 0x18C, Rand() % 4);
            W32(info + 0x330, Rand() % 2 ? 0 : 1 + Rand() % 4), W32(info + 0x334, Rand());
            Frame(c, live, {});
            c.eax = Pick({0u, 16u, 33u, 50u, 100u, Rand() % 1000}), c.ebx = ent;
        }
        DT_CASE(c, base, 00266650);
    }

    for (int k = 0; k < 300; k++) {
        // G_ExplodeMissile: the missile entity (argument): its owner through a made-up entity slot (a vehicle, type
        // 10, with a driver sometimes), its weapon def from a made-up table (0x95F4D8), stuck to a parent or not, the
        // tag name registered or not (0x98F210 bit 1); the frame below the entry filled with small floats (the
        // traces' results, which their stand-ins leave unwritten)
        Reset();
        const uint32_t slot = 0x500 + Rand() % 0x40;
        Keep k1(0x0097A968 + slot * 8, 8), k2(0x0095F4D8, 4), k3(0x0098F20C, 8);
        {
            const uint32_t m = Buf(0x400), owner = Buf(0x200), tbl = Buf(0x40), def = Buf(0x800), parent = Buf(0x300);
            for (uint32_t o = 0x14; o < 0x150; o += 4) WF(m + o, RandF(-500, 500));
            W32(0x0095F4D8, tbl);
            for (uint32_t o = 0; o < 0x40; o += 4) W32(tbl + o, def);
            W8(m + 3, uint8_t(Rand() % 16));
            const uint32_t serial = Rand() % 4;
            W32(0x0097A968 + slot * 8, Rand() % 8 ? owner : 0), W32(0x0097A96C + slot * 8, serial);
            W32(m + 0x2B0, Rand() % 4 ? slot | (Rand() % 4 ? serial : Rand() % 4) << 12 : Rand());
            W8(owner, uint8_t(Rand() % 2 ? 10 : Rand() % 16));
            W32(owner + 0x1A0, Rand() % 3 ? Rand() : 0);
            W32(m + 0x378, Rand() % 2 ? parent : 0);
            W32(parent + 0x240, Rand() % 4 ? 1 : 0), W32(parent + 0x22C, Rand() % 3 ? Rand() : 0);
            W32(m + 0xD4, Rand());
            W32(0x0098F210, Rand() % 2), W32(0x0098F20C, Rand());
            W32(m + 0x35C, Rand() % 3 ? Rand() % 200 : 0);
            W32(m + 0x360, Rand() % 200), W32(m + 0x364, Rand() % 200), W32(m + 0x36C, Rand());
            Frame(c, live, {m});
            for (uint32_t a = c.esp - 0x200; a < c.esp; a += 4) WF(a, Rand() % 3 ? RandF(-1, 1) : RandF(-500, 500));
            // the stand-ins' results: the driver's entity, the tag registration, the tag index (below 0 or not),
            // the point contents
            for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0u, 1u, uint32_t(-1), Rand() % 8}));
        }
        DT_CASE(c, base, 0026C010);
    }

    for (int k = 0; k < 400; k++) {
        // G_Damage: the point (eax), the target (a vehicle, a client, type 4 with a damage callback or type 7
        // sometimes), inflictor and attacker (or none, or the target itself), the direction (or none), damage,
        // flags, means 0-11, hit location 0-18 and weapon. The callees answer from g_seq in their order: the vehicle's
        // class compare and refusal, the client's dvar (a block whose +0x20 is the god flag) and its two states, then
        // the rest. The damage callback slot used points at a stand-in (G_ApplyDamage's). One case in two is a
        // client knocked back: no vehicle, nothing sparing it, a direction and no flags, often its own explosion.
        Reset();
        const uint32_t cb = 1 + Rand() % 8;
        Keep k1(0x0095BF9C, 4), k2(0x0095F678, 1), k3(0x008DA840 + cb * 4, 4);
        {
            const uint32_t targ = Buf(0x400), veh = Buf(0x40), cl = Buf(0x600), dv = Buf(0x40), inf = Buf(0x40),
                           att = Buf(0x40), dir = Buf(16), pt = Buf(16);
            W32(0x0095BF9C, Rand() % 8 ? 0 : 1), W8(0x0095F678, uint8_t(Rand() % 2));
            W32(0x008DA840 + cb * 4, 0x00250170);
            W32(targ + 0x29C, Rand() % 8 ? 1 : 0);
            const bool knock = Rand() % 2;
            const bool isveh = !knock && Rand() % 4 == 0, iscl = knock || Rand() % 2;
            W32(targ + 0x248, isveh ? veh : 0);
            W32(targ + 0x23C, iscl ? cl : 0);
            W32(targ + 0x240, Rand() % 2);
            W32(targ + 0x10, Rand());
            W8(targ, uint8_t(knock ? 1u : Pick({4u, 7u, 1u, 0u, Rand() % 16})));
            W32(targ + 0x33C, Rand() % 4 ? cb : 0), W8(targ + 0x298, uint8_t(Rand() % 4 ? 0 : 1));
            W32(targ + 0x2A4, knock || Rand() % 3 ? 0 : Rand());
            W32(cl + 0x584, knock || Rand() % 6 ? 0 : 1), W32(cl + 0x2C, Rand());
            W32(cl + 0x30, Rand() % 3 ? 0 : Rand() % 300);
            for (uint32_t o = 0x10; o < 0x1C; o += 4) WF(cl + o, RandF(-300, 300));
            W32(dv + 0x20, knock || Rand() % 6 ? 0 : 1);
            for (uint32_t o = 0; o < 12; o += 4) WF(dir + o, RandF(-1, 1)), WF(pt + o, RandF(-500, 500));
            W8(inf + 3, uint8_t(Rand() % 32));
            const uint32_t a = knock ? Pick({att, targ}) : Pick({att, 0u, targ, att});
            const uint32_t dmg = knock ? 1 + Rand() % 120 : Pick({0u, 1u, 15u, 40u, 100u, Rand() % 1000});
            const uint32_t mod = knock && Rand() % 2 ? 3 + Rand() % 4 : Rand() % 12;
            Frame(c, live, {targ, Pick({inf, 0u, inf}), a, knock || Rand() % 4 ? dir : 0, dmg,
                            knock ? 0u : Pick({0u, 8u, Rand() % 64}), mod, Rand() % 19, Pick({0u, 1u, Rand() % 64})});
            c.eax = Rand() % 4 ? pt : 0;
            if (isveh) g_seq.push_back(Pick({0u, 1u})), g_seq.push_back(Rand() % 3 ? 0 : 1);
            if (iscl)
                g_seq.push_back(dv), g_seq.push_back(Rand() % 3 ? 0 : 1), g_seq.push_back(knock || Rand() % 4 ? 0 : 1);
            for (int i = 0; i < 8; i++) g_seq.push_back(Pick({0u, 1u, 5u, Rand() % 200}));
        }
        DT_CASE(c, base, 00250340);
    }

    for (int k = 0; k < 400; k++) {
        // PM_CheckLadderMove: a made-up pmove (0x92EFF4) and player state, the entity of +0x7C (the stand-in's first
        // result) with its bounds (mins, maxs) and two lists of brushes (ladders or not; a centre and half size, near
        // the player or not), the frame below
        // the entry filled with fractions and surface flags for the traces' results
        Reset();
        Keep k1(0x0092EFF4, 4), k2(0x0095FF80, 8), k3(0x0095FFAC, 8);
        {
            const uint32_t pm = Buf(0x200), ps = Buf(0x500), ent = Buf(0x500), l1 = Buf(0x1010), l2 = Buf(0x810);
            W32(0x0092EFF4, pm), W32(pm, ps);
            W32(pm + 4, Rand() % 2000), W32(pm + 0x5C, Rand());
            for (uint32_t o = 0x100; o < 0x11C; o += 4) WF(pm + o, RandF(-40, 40));
            for (uint32_t o = 0; o < 12; o += 4) WF(ps + o, RandF(-60, 60));
            W32(ps + 0x30, Rand() % 2), W32(ps + 0x2C, Rand() % 2 ? Rand() & ~0x300u : Rand());
            W32(ps + 0x60, Rand() % 2), W32(ps + 0x24, Rand() % 6);
            for (uint32_t o = 0x64; o < 0x70; o += 4) WF(ps + o, RandF(-1, 1));
            W32(ps + 0xA8, Rand() % 4), W32(ps + 0x420, Rand() % 4), W32(ps + 0x424, Rand() % 4);
            W32(ps + 0x70, Rand() % 2 ? 0 : Rand() % 2000);
            W32(ps + 0x7C, Rand());
            W32(0x0095FFAC, Rand() % 2), W32(0x0095FFB0, Rand());
            WF(0x0095FF80, RandF(-1, 1)), WF(0x0095FF84, RandF(-1, 1));
            for (uint32_t o = 0; o < 16; o += 4)
                WF(ent + 0x430 + o, Rand() % 4 ? RandF(-300, -150) : RandF(-200, 10)),
                    WF(ent + 0x440 + o, Rand() % 4 ? RandF(150, 300) : RandF(-200, 0));
            W32(ent + 0x450, Rand() % 8 ? l1 : 0), W32(ent + 0x454, Rand() % 8 ? l2 : 0);
            const auto Brush = [&]() {
                const uint32_t b = Buf(0x30);
                W32(b + 4, Pick({8u, 0u, Rand()}));
                const bool wide = Rand() % 2;
                for (uint32_t o = 0; o < 16; o += 4)
                    WF(b + 0x10 + o, wide ? RandF(-60, 60) : RandF(-300, 300)),
                        WF(b + 0x20 + o, wide ? RandF(60, 200) : RandF(0, 100));
                return b;
            };
            const uint32_t n1 = Rand() % 5, n2 = Rand() % 5, a1 = Buf(8 * 8), a2 = Buf(4 * 8);
            for (uint32_t i = 0; i < n1; i++) W32(a1 + i * 8, Brush());
            for (uint32_t i = 0; i < n2; i++) W32(a2 + i * 4, Brush());
            W32(l1 + 0x1000, a1), W32(l1 + 0x1004, Rand() % 8 ? n1 : uint32_t(-1));
            W32(l2 + 0x800, a2), W32(l2 + 0x804, n2);
            g_seq = {Rand() % 8 ? ent : 0};
            Frame(c, live, {});
            for (uint32_t a = c.esp - 0x200; a < c.esp; a += 4)
                W32(a, Rand() % 2 ? Bits(Rand() % 3 ? RandF(0, 0.99f) : RandF(0.99f, 2)) : Rand() % 2 ? 8u : Rand());
        }
        DT_CASE(c, base, 002EB610);
    }

    for (int k = 0; k < 300; k++) {
        // CG_OffsetAltTankCamView: the tank globals set (or not), the vehicle (both entity lookups answer it) and its
        // def through the table at 0x950A28, the tags found or not (the stand-ins' answers in call order: the two
        // lookups, the pose, then a name registration when its bit of 0x98EE6C is clear and each tag lookup), the
        // frame below the entry filled with floats for the tag matrices and trace results
        Reset();
        const uint32_t slot = Rand() % 8;
        Keep k1(0x009481E4, 4), k2(0x00972A38, 4), k3(0x00972610, 4), k4(0x009729B8, 4), k5(0x0098EE60, 16),
            k6(0x009725D8, 4), k7(0x0098AD49, 1), k8(0x00972BB0, 12), k9(0x00961798, 12), k10(0x00972BF0, 16),
            k11(0x00950A28 + slot * 4, 4);
        {
            const uint32_t ent = Buf(0x300), info = Buf(0x200), def = Buf(0x300);
            W32(0x009481E4, Rand() % 8 ? 1 : 0), W32(0x00972A38, Rand() % 8 ? 2 : 1);
            W32(0x00972610, Rand() % 8 ? 0x100000u : 0), W32(0x009729B8, Rand());
            W32(0x0098EE6C, Rand() % 8);
            WF(0x009725D8, Rand() % 2 ? 0.0f : RandF(-1, 1)), W8(0x0098AD49, uint8_t(Rand() % 2));
            for (uint32_t o = 0; o < 12; o += 4) WF(0x00972BF0 + o, RandF(-90, 90));
            W32(ent + 0x248, info), W16(info + 0x178, uint16_t(slot)), W32(0x00950A28 + slot * 4, def);
            W8(ent + 2, uint8_t(Rand() % 3));
            WF(def + 0x1C0, RandF(-50, 50));
            g_seq = {Rand() % 8 ? ent : 0, ent};
            for (int i = 0; i < 8; i++) g_seq.push_back(Rand() % 3 ? 1 : 0);
            Frame(c, live, {});
            for (uint32_t a = c.esp - 0x200; a < c.esp; a += 4)
                WF(a, Rand() % 4 ? RandF(-2, 2) : Pick({0u, 1u}) ? 1.0f : 0.0f);
        }
        DT_CASE(c, base, 00286DA0);
    }

    for (int k = 0; k < 400; k++) {
        // CM_SegmentMeshTriangleHit: the mesh (esi: sphere +0x10/+0x1C, corners +0x34, corner indices +0x3C, root
        // +0x40, planes +0x44) with 8 triangles of corners in a small cube; the start, end and direction (aligned),
        // the box and the out block. The walk (0x0001bf40, stood in) answers triangle numbers from g_seq, then 0xffff
        Reset();
        Keep k1(0x0090A020, 8), k2(0x0090A620, 2);
        const uint32_t mesh = Buf(0x50), corners = Buf(16 * 16), idx = Buf(8 * 4), planes = Buf(8 * 16);
        const uint32_t start = Buf(16), end = Buf(16), dir = Buf(16), mins = Buf(16), maxs = Buf(16), out = Buf(32);
        const float big = Rand() % 4 ? 8.0f : 1.0f;
        for (uint32_t i = 0; i < 16 * 4; i++) WF(corners + i * 4, Rand() % 8 ? RandF(-big, big) : 0.0f);
        for (uint32_t i = 0; i < 8; i++) W32(idx + i * 4, (Rand() % 16) | (Rand() % 16) << 6 | (Rand() % 16) << 12 |
                                                             (Rand() % 4 ? 0 : Rand() << 18));
        for (uint32_t i = 0; i < 8; i++) {
            float n[3] = {RandF(-1, 1), RandF(-1, 1), RandF(-1, 1)};
            if (Rand() % 4 == 0) n[0] = 0, n[1] = 0, n[2] = Pick({0, 1}) ? 1.0f : -1.0f;
            for (uint32_t a = 0; a < 3; a++) WF(planes + i * 16 + a * 4, n[a]);
            WF(planes + i * 16 + 12, Rand() % 4 ? RandF(-4, 4) : 0.0f);
        }
        for (uint32_t a = 0; a < 4; a++) {
            const float s = Rand() % 4 ? RandF(-6, 6) : 0.0f, e = Rand() % 6 ? RandF(-6, 6) : s;
            WF(start + a * 4, s), WF(end + a * 4, e), WF(dir + a * 4, Rand() % 8 ? e - s : RandF(-1, 1));
            WF(mesh + 0x10 + a * 4, Rand() % 4 ? RandF(-3, 3) : 0.0f);
            const float lo = Rand() % 6 ? RandF(-9, 0) : RandF(-1, 3), hi = Rand() % 6 ? RandF(0, 9) : RandF(-3, 1);
            WF(mins + a * 4, lo), WF(maxs + a * 4, hi);
        }
        WF(mesh + 0x1C, Pick({0, 1, 2}) ? RandF(0, 12) : RandF(0, 2));
        W32(mesh + 0x34, corners), W32(mesh + 0x3C, idx), W16(mesh + 0x40, uint16_t(Rand())), W32(mesh + 0x44, planes);
        const uint32_t n = Rand() % 10;
        for (uint32_t i = 0; i < n; i++) g_seq.push_back(Rand() % 8 | (Rand() % 4 ? 0 : Rand() << 16));
        g_seq.push_back(Rand() % 4 ? 0xFFFFu : 0x1234FFFFu);
        Frame(c, live, {start, end, dir, mins, maxs, out});
        c.esi = mesh;
        if (Rand() % 3 == 0) {
            const uint32_t p = Rand() % 8;
            // a triangle whose corners and plane the segment surely meets: a big triangle at z = 0 facing up or down,
            // wound either way, the box around it
            const bool flip = Rand() % 2;
            for (uint32_t q = 0; q < 3; q++) {
                const float cx[3] = {-20, 20, 0}, cy[3] = {-20, -20, 20};
                const uint32_t r = flip ? 2 - q : q;
                WF(corners + q * 16, cx[r]), WF(corners + q * 16 + 4, cy[r]), WF(corners + q * 16 + 8, 0);
            }
            W32(idx + p * 4, 0 | 1 << 6 | 2 << 12);
            WF(planes + p * 16, 0), WF(planes + p * 16 + 4, 0), WF(planes + p * 16 + 8, Pick({0, 1}) ? 1.0f : -1.0f),
                WF(planes + p * 16 + 12, 0);
            WF(start + 8, RandF(0.5f, 5)), WF(end + 8, RandF(-5, -0.5f));
            const bool back = Rand() % 4 != 0;  // the direction from the end back to the start, as the game's callers pass it
            for (uint32_t a = 0; a < 3; a++)
                WF(dir + a * 4, (back ? -1.0f : 1.0f) * (kernel::G<float>(end + a * 4) - kernel::G<float>(start + a * 4))),
                    WF(mins + a * 4, -30), WF(maxs + a * 4, 30);
            if (Rand() % 2) WF(mesh + 0x1C, 100);
        }
        DT_CASE(c, base, 002D14B0);
    }

    for (int k = 0; k < 300; k++) {
        // Ragdoll_BodyMatrixFromBone: the body (axes +0x70.., offset +0xA0, point +0x20) and the bone and body matrices
        // it points to (+8, +0xC), sometimes the same one; floats with odd values now and then
        Reset();
        const uint32_t body = Buf(0xC0), bone = Buf(0x40), mat = Rand() % 6 ? Buf(0x40) : bone;
        const auto Fl = [] { return Rand() % 12 ? RandF(-50, 50) : Rand() % 2 ? OddFloat() : 0.0f; };
        for (uint32_t o = 0; o < 0xC0; o += 4) WF(body + o, Fl());
        for (uint32_t o = 0; o < 0x40; o += 4) WF(bone + o, Fl());
        W32(body + 8, bone), W32(body + 0xC, mat);
        Frame(c, live, {body});
        DT_CASE(c, base, 0022CA00);
    }

    for (int k = 0; k < 400; k++) {
        // G_ComputeGroundTilt: the origin (esi), the ground entity handle (a live entity in the table at 0x97A968 with
        // a matching use count, or not), the mask, the yaw and the three outs (some null); the entity's collision
        // model and cached bounds; the stand-ins answer in call order (the cell check, the candidate filter, ...);
        // the frame below the entry (the 0x18D8 bytes _chkstk makes) filled with floats for the traces' results
        Reset();
        const uint32_t idx = Rand() % 4 ? Rand() % 0x540 : Pick({0x540u, 0xFFFu, Rand() % 0x1000});
        Keep k1(0x0097A968 + (idx & 0xFFF) * 8, 8), k2(0x0098F1F0, 0x14);
        const uint32_t ent = Buf(0x460), org = Buf(16), outs = Buf(16), use = Rand() % 4;
        if (idx < 0x540) W32(0x0097A968 + idx * 8, Rand() % 6 ? ent : 0), W32(0x0097A96C + idx * 8, Rand() % 6 ? use : use + 1);
        for (uint32_t a = 0; a < 3; a++) WF(org + a * 4, RandF(-500, 500));
        W32(ent + 0x450, Rand() % 6 ? Rand() | 1 : 0), W32(ent + 0x454, Rand() % 6 ? Rand() | 1 : 0);
        for (uint32_t a = 0; a < 4; a++) {
            const float o = a < 3 ? kernel::G<float>(org + a * 4) : 0.0f, r = Rand() % 2 ? 200.0f : RandF(0, 40);
            WF(ent + 0x430 + a * 4, o - r + RandF(-20, 20)), WF(ent + 0x440 + a * 4, o + r + RandF(-20, 20));
        }
        W32(0x0098F200, Rand() % 2), WF(0x0098F1F0, RandF(-30, 30));
        for (uint32_t a = 0; a < 3; a++) W32(outs + a * 4, Rand());
        g_seq = {uint32_t(Rand() % 4 ? 0 : 1)};
        for (int i = 0; i < 8; i++) g_seq.push_back(Pick({0u, 1u, Rand()}));
        Frame(c, live, {idx | use << 12, Rand(), Bits(RandF(-180, 180)), Rand() % 6 ? outs : 0,
                        Rand() % 6 ? outs + 4 : 0, Rand() % 6 ? outs + 8 : 0});
        c.esi = org;
        for (uint32_t a = c.esp - 0x1A00; a < c.esp; a += 4)
            WF(a, Rand() % 3 ? RandF(-1, 2) : Rand() % 2 ? 1.0f : RandF(-600, 600));
        DT_CASE(c, base, 00210150);
    }
}
