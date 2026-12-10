// cases for src/decomp/a3_r15.cpp. These functions loop over lists and strings in memory, and made-up memory
// (dt::Soup) gives them loops that never end, so their made-up cases come from the branch search (autotest.py, which
// stops a run that hangs)
DT_FN(00223040) DT_FN(0024F590) DT_FN(00250780) DT_FN(00258CE0) DT_FN(00258EB0) DT_FN(0029A5C0) DT_FN(0029BE80)
DT_FN(0029BF10) DT_FN(0029D1F0) DT_FN(0029D3C0) DT_FN(002AB290) DT_FN(002C0B80) DT_FN(002C63A0)

// hand cases for the branches the search misses
DT_SUITE(a3_r15_hand) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 200; k++) {
        // FS_DirectoryHasFiles: the find data the stood-in FindFirstFile and FindNextFile leave in the frame (the
        // attributes at entry esp - 0x1C0, the name 0x2C on): a directory or a file, ".", "..", "CVS" or another;
        // no handle (-1) or one; FindNextFile 1 then 0 to end the loop
        {
            Soup(), SoupFrame(c, live);
            c.eax = Buf(16, true);
            const uint32_t fd = c.esp - 0x1C0;
            W32(fd, Pick({0, 0x10, 0x10}));
            static const char* const names[] = {".", "..", "CVS", "maps", ""};
            const char* n = names[Rand() % 5];
            for (uint32_t i = 0; i < 8; i++) W8(fd + 0x2C + i, uint8_t(i < std::strlen(n) + 1 ? n[i] : 0));
            g_seq = {Pick({0xFFFFFFFF, 5, 5}), Pick({0, 1}), 0, 0, 0, 0};
            DT_CASE(c, base, 00223040);
        }
        // RespawnItem: no team name, an empty one or "a"; a team master;
        // a chain of 1 to 3 members; the title's rand (stood in) picking each
        {
            Soup(), SoupFrame(c, live);
            const uint32_t ent = Buf(0x400), str = Buf(16, true), m = Buf(0x400), m2 = Buf(0x400), m3 = Buf(0x400);
            W8(str + 6, uint8_t(Pick({0, 'a'})));
            W32(ent + 0x2F8, Pick({0, str, str, str}));
            W32(ent + 0x380, m);  // without one the game's Com_Error does not return (stood in here, it would divide by 0)
            W32(m + 0x37C, Pick({0, m2, m2})), W32(m2 + 0x37C, Pick({0, m3})), W32(m3 + 0x37C, 0);
            W32(c.esp + 4, ent);
            g_seq = {Pick({0, 1, 2, 3, 7}), Pick({0, 1, 2, 3, 7}), Pick({0, 1, 2})};
            DT_CASE(c, base, 00258CE0);
        }
        // Cvar_WriteVariables and Cvar_WriteSetCommands over the snapshot's own cvar list (0x93FCEC), whose flags
        // mix archived, user info and the rest (FS_Printf stood in: each line is in the stand-in log)
        if (k < 20) {
            Soup(), SoupFrame(c, live);
            W32(c.esp + 4, Pick({1, 2}));
            if (k % 2) DT_CASE(c, base, 0029BF10);
            else DT_CASE(c, base, 0029BE80);
        }
    }
}
