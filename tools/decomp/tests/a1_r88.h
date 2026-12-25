// made-up cases for the large functions of agent 1, round 88 (src/decomp/{renderer,effects}/*_a1_r88.cpp), for the
// branches the search of tools/decomp/large does not reach

DT_FN(0006B070) DT_FN(00045850) DT_FN(00049E40) DT_FN(0006DA20)

DT_SUITE(a1_r88) {
    using namespace dt;
    g_rng = 0xA1880088ull;
    X86Context c;
    // nglLoadDDS: headers of every format, cube maps and palettes among them
    for (int k = 0; k < 300; k++) {
        Soup(), SoupFrame(c, live);
        const uint32_t tex = Buf(0x80), dds = Buf(0x900), list = Buf(16), table = Buf(32);
        Keep k0(0x9025F0, 4);
        W32(0x9025F0, list), W32(list, table), W32(table + 0xC, 0x46D50);  // the texture list's add: a stand-in (ret 4)
        W32(c.esp + 4, tex), W32(c.esp + 8, dds);
        const bool many = Rand() % 4 == 0;
        W32(dds, many ? 0x4D534444 : 0x20534444), W32(dds + 4, 0x7C);
        W32(dds + 0x70, Pick({0, 0xFE00, 0xFE00, 0x200, 0x10}));
        W32(tex + 4, Rand() & 0xFFFF);
        if (Rand() % 2) W8(dds + 0x7F, 0x4D);
        W32(dds + 0x80, Rand() % 4), W32(dds + 8, Rand() % 2 ? 0x800000 : 0), W32(dds + 0x18, Rand() % 2 ? 0 : 1);
        W32(dds + 0x1C, Rand() % 3), W32(dds + 0x50, Pick({4, 0x41, 0x40, 0x20000, 2, 0x20001, 0x20, 4}));
        W32(dds + 0x54, Pick({0x31545844, 0x32545844, 0x33545844, 0x34545844, 0x35545844, 0}));
        W32(dds + 0x58, Pick({0x20, 0x10, 8, 0x10, 8})), W32(dds + 0x60, Pick({0x7E0, 0x3E0}));
        W32(dds + 0x68, Pick({0xFF000000, 0x8000, 0xF000, 0}));
        DT_CASE(c, base, 0006B070);
    }
    // the fog pass with colours past 1
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), c.ecx = g_soup + (Rand() % 0x800 & ~3u);
        Keep k0(0x897950, 0x20);
        for (uint32_t a = 0x897950; a < 0x897970; a += 4) WF(a, RandF(-0.5f, 3.0f));
        g_end_after = 38;
        DT_CASE(c, base, 00045850);
    }
    // a material whose tint is its own (flag 4), its colours below 0, between and past 1
    for (int k = 0; k < 200; k++) {
        Soup(), SoupFrame(c, live);
        const uint32_t obj = Buf(0x40), mat = Buf(0x60), geo = Buf(0x100);
        c.ecx = obj;
        W32(obj + 0xC, geo), W32(obj + 0x14, mat), W32(geo + 0x8C, Buf(0x90));
        W32(mat + 0x28, Rand() % 8 | 4);
        for (uint32_t o = 0x2C; o <= 0x50; o += 4) WF(mat + o, RandF(-1, 2));
        Keep k0(0x89AFF0, 4), k1(0x902908, 4), k2(0x902F00, 0x100);
        W32(0x89AFF0, 0), W32(0x902908, Rand() % 32);
        if (Rand() % 2) W32(R32(geo + 0x8C), 0xFFFFFFFF), W32(R32(geo + 0x8C) + 4, 0xFFFFFFFF);
        g_end_after = 38;
        DT_CASE(c, base, 00049E40);
    }
    // the debug shapes' meshes: the allocations fail or not
    for (int k = 0; k < 40; k++) {
        Soup(), SoupFrame(c, live);
        Keep k0(0x902928, 4), k1(0x902C00, 0x100);
        W32(0x902928, 0x67250);  // a stood-in function (pops nothing)
        for (int i = 0; i < 38; i++) g_seq.push_back(Rand() % 2 ? 0 : Buf(0x200));
        DT_CASE(c, base, 0006DA20);
    }
    DT_REPORT(0006B070, "nglLoadDDS");
    DT_REPORT(00045850, "R_DrawFogPass");
    DT_REPORT(00049E40, "cdSimpleAlpha_Draw");
    DT_REPORT(0006DA20, "nglInitDebugMeshes");
}
