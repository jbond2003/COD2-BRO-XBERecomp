// cases for src/decomp/a3_r16.cpp. These functions loop over lists, tables and slots in memory, and made-up memory
// (dt::Soup) gives them loops that never end, so their made-up cases come from the branch search (autotest.py, which
// stops a run that hangs)
DT_FN(00260330) DT_FN(0028C910) DT_FN(0029A6C0) DT_FN(0029CD40) DT_FN(002B6B20) DT_FN(002BA440) DT_FN(002F3DE0)

// hand cases for the branches the search misses
DT_SUITE(a3_r16_hand) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 200; k++) {
        // Scr_FindBroFunc: no name, or a name whose hash (Com_HashKeyNoCase stood in) is one of the table's 52
        // (0x927170) or none of them; ebx a place for the result or 0
        {
            Soup(), SoupFrame(c, live);
            const uint32_t node = Buf(0x80), name = Buf(16, true);
            W32(node + 0x3C, Pick({0, name, name, name}));
            c.edi = node;
            c.ebx = Pick({0, Buf(8)});
            g_seq = {Pick({R32(0x927170 + 8 * (Rand() % 52)), R32(0x927170 + 8 * 51), 0x12345678u})};
            DT_CASE(c, base, 002BA440);
        }
        // Stream_PrintSlotMap: the two bit masks (64 slots each) and the flag; the slot count (+0x10 of 0x95F62C)
        // from 0 to 40
        {
            Soup(), SoupFrame(c, live);
            const uint32_t st = Buf(0x40);
            W32(0x95F62C, st), W32(st + 0x10, Pick({0, 1, 5, 33, 40}));
            W32(c.esp + 4, Buf(0x100));
            for (int i = 0; i < 2; i++) W32(c.esp + 8 + 4 * i, Rand()), W32(c.esp + 0x10 + 4 * i, Rand());
            W8(c.esp + 0x18, uint8_t(Pick({0, 1})));
            DT_CASE(c, base, 0028C910);
        }
        // CheckReloadStatus: a server or none, its map the loaded one or not; a pending restart or not; a reload
        // name or none (the save reader 0x2A1FD0 stood in, failing or not)
        {
            Soup(), SoupFrame(c, live);
            const uint32_t sv = Buf(0x40);
            W32(0x927E8C, Pick({0, sv, sv}));
            W32(sv + 0x28, Pick({R32(0x964CD8), R32(0x964CD8), 7}));
            const uint32_t pending = Pick({0, 0, 1}), named = Pick({0, 'm'}), read = Pick({0xFFFFFFFF, 0});
            W32(0x929C00, pending);
            W8(0x93EF68, uint8_t(named)), W8(0x93EF69, 0);
            g_seq = {read};
            if (named && !pending && read == 0) continue;  // the save it names is read further: left to the search
            DT_CASE(c, base, 002F3DE0);
        }
        // FS_FindFileInSearchPaths: one or two search paths (0x95F580) with a pak (+4) or none, pure or not
        // (+0xC, +0x10 against 0x93F7FC, sv_pure 0x940A04), its hash table of 2 (+0x194, +0x198) holding a chain of
        // one or two entries or none; then the second list (0x95F584) the same way (+0x84, +0x88, next +0x90); the
        // hash, name compares and strcmp stood in (0 or 1 in turn)
        {
            Soup(), SoupFrame(c, live);
            const uint32_t cv = Buf(0x40), cv2 = Buf(0x40);
            W32(0x940A04, cv), W32(cv + 0x20, Pick({0, 0, 1}));
            W32(0x93F7FC, cv2), W32(cv2 + 0x20, 9);
            auto chain = [&](uint32_t nextoff, uint32_t nameoff) {
                const uint32_t e1 = Buf(0x20), e2 = Buf(0x20);
                W32(e1 + nameoff, Buf(8, true)), W32(e2 + nameoff, Buf(8, true));
                W32(e1 + nextoff, Pick({0, e2})), W32(e2 + nextoff, 0);
                return Pick({0, e1, e1});
            };
            const uint32_t sp1 = Buf(0x20), sp2 = Buf(0x20), pak = Buf(0x200), tab = Buf(8);
            W32(sp1, Pick({0, sp2})), W32(sp2, 0);
            for (uint32_t sp : {sp1, sp2}) W32(sp + 4, Pick({0, pak, pak})), W32(sp + 0xC, Pick({0, 0, 1})), W32(sp + 0x10, Pick({9, 3}));
            W32(pak + 0x194, 2), W32(pak + 0x198, tab), W32(tab, chain(0x14, 0x10)), W32(tab + 4, chain(0x14, 0x10));
            W32(0x95F580, Pick({0, sp1, sp1}));
            const uint32_t l1 = Buf(0x100), l2 = Buf(0x100), tab2 = Buf(8);
            for (uint32_t l : {l1, l2}) W32(l + 0x84, 2), W32(l + 0x88, tab2);
            W32(tab2, chain(0xC, 0)), W32(tab2 + 4, chain(0xC, 0));
            W32(l1 + 0x90, Pick({0, l2})), W32(l2 + 0x90, 0);
            W32(0x95F584, Pick({0, l1, l1}));
            c.ebx = Buf(8, true);
            W32(c.esp + 4, Buf(8, true)), W32(c.esp + 8, Buf(8, true));
            g_seq.clear();
            for (int i = 0; i < 24; i++) g_seq.push_back(Pick({0, 1, 1}));
            DT_CASE(c, base, 0029A6C0);
        }
        // CheckReloadStatus, the save read: the save's map name (the pointer the reader leaves at entry esp, 8 byte
        // aligned, - 0x104: length +4, text +5), the cheats-only check (0x93FCF0, 0x929C08, 0x2B00F0), the restart
        // (SV_MapRestart(1)) and sv_cheats (a cvar or none, on or off); va returns a string Cbuf_AddText can take
        {
            Soup(), SoupFrame(c, live);
            const uint32_t save = Buf(0x40, true);
            W8(save + 4, uint8_t(Pick({0, 3, 7})));
            W32(((c.esp - 4) & ~7u) - 0x104, save);
            const uint32_t sv = Buf(0x40), cv = Buf(0x40), cv2 = Buf(0x40), sc = Buf(0x40);
            W32(0x927E8C, Pick({0, sv})), W32(sv + 0x28, R32(0x964CD8));
            W32(0x929C00, 0), W8(0x93EF68, 'm'), W8(0x93EF69, 0);
            W32(0x93FCF0, cv), W32(cv + 0x20, Pick({0, 1}));
            W32(0x929C08, cv2), W32(cv2 + 4, Buf(8, true));
            W32(sc + 0x20, Pick({0, 1}));
            g_seq = {0, 0, 0, 0, Pick({0, 1}), Pick({0, 1}), Pick({0, sc, sc}), Buf(16, true)};
            DT_CASE(c, base, 002F3DE0);
        }
    }
}
