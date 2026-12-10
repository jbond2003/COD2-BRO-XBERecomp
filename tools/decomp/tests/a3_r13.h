// cases for src/decomp/a3_r13.cpp: generated ones (dt::Soup: METHOD.md, "Generated cases"); the branch search
// (autotest.py) adds the rest
DT_FN(002057B0) DT_FN(0020A140) DT_FN(0020A5D0) DT_FN(0020C6D0) DT_FN(0020C9C0) DT_FN(0020EB50) DT_FN(0020FC20)
DT_FN(00211B00) DT_FN(00211FA0) DT_FN(00212670) DT_FN(00212780) DT_FN(002192C0) DT_FN(00219A70) DT_FN(00219B80)
DT_FN(0021D300) DT_FN(0021D3C0) DT_FN(00221920) DT_FN(0024F9A0) DT_FN(0024FEF0) DT_FN(00258220) DT_FN(0025A810)
DT_FN(0025ABE0) DT_FN(0025AF90) DT_FN(0025BA30) DT_FN(00294E80) DT_FN(00297DF0) DT_FN(002A29A0) DT_FN(002A5DB0)
DT_FN(002DDD70) DT_FN(002F2930)

DT_SUITE(a3_r13) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002057B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0020A140);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0020A5D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0020C6D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0020C9C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0020EB50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0020FC20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00211B00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00211FA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00212670);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00212780);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002192C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00219A70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00219B80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021D300);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021D3C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00221920);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0024F9A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0024FEF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00258220);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025A810);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025ABE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025AF90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025BA30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00294E80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00297DF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A29A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A5DB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002DDD70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002F2930);
    }
}
// hand cases for the branches the generated ones and the search miss
DT_SUITE(a3_r13_hand) {
    using namespace dt;
    X86Context c;
    constexpr uint32_t kSlot = 0x0097A968 + 0x53F * 8;  // the last entity handle slot
    for (int k = 0; k < 200; k++) {
        // G_VehiclePopOut: a player (its client's flags 0x100000 and 0x400000) linked to a vehicle by a live handle
        // or a stale one, the vehicle's +0x1A0 and flag 0x200000, its tag_player and tag_popout indices
        {
            Keep k1(kSlot, 8);
            Soup(), SoupFrame(c, live);
            const uint32_t ent = Buf(0x300), cl = Buf(0x100), veh = Buf(0x300), info = Buf(0x300);
            W32(ent + 0x23C, cl), W32(cl + 0xC0, Pick({0, 0x100000, 0x500000, 0x100000}));
            W32(ent + 0x1A0, Pick({0, 0x753F, 0x753F, 0x763F, 0x1000}));
            W32(kSlot, veh), W32(kSlot + 4, 7);
            W32(veh + 0x1A0, Pick({0, 1, 1})), W32(veh + 0x134, Pick({0, 0, 0x200000})), W32(veh + 0x248, info);
            W32(info + 0x2B0, Pick({0xFFFFFFFF, 3})), W32(info + 0x2B8, Pick({0xFFFFFFFF, 5}));
            W32(c.esp + 4, ent);
            g_seq = {Pick({0, 1}), Pick({0, 1}), Pick({0, 1}), Pick({0, 1}), Pick({0, 1}), Pick({0, 1})};
            DT_CASE(c, base, 0025BA30);
        }
        // G_VehicleGetScriptTagOrigin: a vehicle (ebx) with or without a model, the bone found (g_seq) or not, a
        // name or none, type 2 or not; its def from a table slot written here
        {
            Keep k1(0x00950A28, 4);
            Soup(), SoupFrame(c, live);
            const uint32_t ent = Buf(0x300), info = Buf(0x200), obj = Buf(0x80), def = Buf(0x200), out = Buf(16, true);
            c.ebx = ent;
            W32(ent + 0x248, info), W16(info + 0x178, 0), W32(0x00950A28, def);
            W32(ent + 0x22C, Pick({0, obj, obj})), W32(obj + 0x20, Pick({0, Buf(0x400)})), W8(obj + 0x60, uint8_t(Rand() % 4));
            W32(ent + 0x264, Pick({0, Buf(16)})), W8(ent + 0x297, uint8_t(Pick({0, 2, 2})));
            WF(def + 0x1B0, RandF(0, 100));
            W32(c.esp + 4, Pick({0, 1, 2})), W32(c.esp + 8, out);
            g_seq = {Pick({0xFFFFFFFF, 0, 3}), Pick({0, 1}), Pick({0, 1})};
            DT_CASE(c, base, 0025A810);
        }
        // Live_SetPlayerStateFlag: a session with player words, controller 0..2, the flag 0x10 or another
        {
            Soup(), SoupFrame(c, live);
            const uint32_t s = Buf(0x4500);
            c.esi = s, c.ecx = Rand() % 3, c.ebx = Pick({0x10, 0x4, 0x11, 0x200});
            W32(s + 0x4470, Pick({0, 1})), W32(s + 0x6C + c.ecx * 0xFE8, Pick({0, 0x10, 0x4, 0x215, 0xFFFFFFFF}));
            W32(c.esp + 4, Pick({0, 1, 0x100}));
            DT_CASE(c, base, 00221920);
        }
        // Console_Key: the keys it tests, with and without a modifier, connected (no screen update) or not
        {
            Keep k1(0x00934750, 4), k2(0x0092BDF0, 4), k3(0x0092E830, 0x120);
            Soup(), SoupFrame(c, live);
            c.eax = Pick({0x6C, 0x0D, 0xBF, 0x09, 0xA3, 0xA4, 0xA5, 0xA6, 0xCD, 0xCE, 0x41, 0x20});
            W32(0x00934750, Pick({0, 1, 2})), W32(0x0092BDF0, Pick({1, 2, 5}));
            static const char* const lines[] = {"\\map x", "/quit", "quit", "kill", "say hi", ""};
            const char* l = lines[Rand() % 6];
            for (uint32_t i = 0; i < 8; i++) W8(0x0092E84C + i, uint8_t(i < std::strlen(l) + 1 ? l[i] : 0));
            DT_CASE(c, base, 002F2930);
        }
        // Actor_TurnTowardAnglesClamped: target angles (+0x140, or +0x12C when that is 0) all round the circle
        // against the current ones (+0x100, +0x104), turn limits 0 to 200; fmod runs as itself
        {
            Soup(), SoupFrame(c, live);
            const uint32_t a = Buf(0x200);
            c.esi = a;
            W32(a + 0x140, Rand() % 3 ? 0 : 1);
            for (const uint32_t o : {0x12Cu, 0x130u, 0x134u, 0x140u + 4, 0x148u, 0x100u, 0x104u})
                WF(a + o, RandF(-540, 540));
            W32(c.esp + 4, Pick({0, 5, 30, 90, 200}));
            g_stand = false;
            DT_CASE(c, base, 002057B0);
            g_stand = true;
        }
        // Actor_SightTraceToPoint: points near (or past the sight range), the trace's result left in the stack
        // (stood in): fraction 1, 0.5 or 0, the hit byte and entity
        {
            Soup(), SoupFrame(c, live);
            const uint32_t p = Buf(16), q = Buf(16), ent = Buf(0x300);
            for (int i = 0; i < 3; i++) WF(p + i * 4, RandF(-100, 100)), WF(q + i * 4, RandF(-100, 100) * (Rand() % 4 ? 1 : 100));
            c.ecx = p, c.eax = q;
            W32(c.esp + 4, ent);
            for (uint32_t a = c.esp - 0xC0; a < c.esp; a += 4)
                W32(a, Rand() % 2 ? Pick({0x3F800000, 0x3F000000, 0, 0x101, 0x10000}) : Rand());
            DT_CASE(c, base, 0020A140);
        }
        // FXCmd_Type8WithName: effects off (0x96D958) or on
        {
            Keep k1(0x0096D958, 4);
            Soup(), SoupFrame(c, live);
            W32(0x0096D958, Pick({0, 1}));
            W32(c.esp + 4, Buf(0x40)), W32(c.esp + 8, Buf(0x80));
            DT_CASE(c, base, 002A5DB0);
        }
        // Actor_StartExposedStand: a make-way partner (+0x1390) moving or not, pointing back or not, near or far;
        // the enemy a sentient of the array (0x985378) seen recently or not; the stand-ins' results varied
        {
            Soup(), SoupFrame(c, live);
            const uint32_t act = Buf(0x1400), ent = Buf(0x200), part = Buf(0x200), act2 = Buf(0x1400), sent = Buf(0x80);
            c.edi = act;
            W32(act, ent), W32(act + 4, sent), W32(act + 0x1390, Pick({0, part, part}));
            W32(part + 0x240, Pick({0, act2, act2}));
            WF(act2 + 0x2A0, Rand() % 2 ? 0.0f : 3.0f), WF(act2 + 0x2A4, Rand() % 2 ? 0.0f : 3.0f);
            W32(act2 + 0x1390, Pick({ent, ent, 0}));
            for (int i = 0; i < 3; i++) WF(ent + 0x140 + i * 4, RandF(-50, 50)), WF(part + 0x140 + i * 4, RandF(-50, 50));
            const uint32_t i = Rand() % 4, base_ = R32(0x00985378);
            W32(sent + 4, Pick({1, 2, 2})), W32(sent + 0x3C, base_ + i * 0x30);
            W32(act + i * 0x50 + 0x85C, R32(0x0098540C) - Pick({0, 5000, 20000}));
            g_seq = {Pick({0, 1}), Pick({0, 1}), Pick({0, 1}), Pick({0, 1}), Pick({0, 1}), Pick({0, 1})};
            g_ret_mask_xmm0 = 0xFFFFFFFF;
            for (auto& x : g_ret_xmm0) x = Pick({0, 0x3F800000});
            DT_CASE(c, base, 0021D3C0);
            g_ret_mask_xmm0 = 0;
        }
    }
}
