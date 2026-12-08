// made-up cases for the functions with loops of src/decomp/g_loop_small4.cpp and g_mid_small4.cpp whose branch
// search (tools/decomp/autotest.py) found no inputs that run without a fault: generated cases (dt::Soup) for those
// whose loops end on soup data, and hand-written ones for Loc_ReplaceNewlineEscapes (its loop ends only when the
// find callee returns -1) and
// G_CallSpawnByClassname (its spawn function is called through a table)
DT_FN(00251140) DT_FN(002B12A0) DT_FN(002C5260) DT_FN(002C5310)
DT_FN(002133A0) DT_FN(00219E60) DT_FN(0021DFC0) DT_FN(0025FD40) DT_FN(002C5400)
DT_FN(002C5590) DT_FN(002CA660)
DT_FN(002C5920) DT_FN(00269CB0)

DT_SUITE(g_loop_small4) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00251140);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002B12A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002C5260);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002C5310);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002133A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00219E60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021DFC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025FD40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002C5400);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002C5590);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002CA660);
    }
    // Loc_ReplaceNewlineEscapes: a string at EAX; the static string at 0x98BCDC made or not, its buffer inline or
    // not; the find callee (0x1F950) returns places for a few turns of the loop, then -1
    Keep keep(0x98BCDC, 0x20);
    for (int k = 0; k < 120; k++) {
        Reset();
        const uint32_t s = Buf(0x40);
        const uint32_t len = Rand() % 0x30;
        for (uint32_t i = 0; i < len; i++) W8(s + i, uint8_t(1 + Rand() % 0xFF));
        W8(s + len, 0);
        W32(0x98BCF8, Pick({0, 1, 2, 3, Rand()}));
        W32(0x98BCF4, Pick({0xF, 0x10, 0x40, Rand() % 0x30}));
        W32(0x98BCE0, Buf(0x80));
        W32(0x98BCF0, Rand() % 0x30);
        const uint32_t turns = Rand() % 6;
        for (uint32_t i = 0; i < 40; i++) g_seq.push_back(i < 2 + 2 * turns ? Rand() % 0x40 : 0xFFFFFFFFu);
        Frame(c, live, {}), c.eax = s;
        DT_CASE(c, base, 002C5920);
    }
    // G_CallSpawnByClassname: the entity at EDI; the class map's lookup (0x289C0, a stand-in) leaves its result in the
    // frame slot at entry esp - 4, set here to the map's end or to a node whose spawn function index picks a table
    // entry pointed at a stand-in (0x2FB310); class names compared or not (0x1EEAF0 result), the item list searched
    // for the entity's class name pointer (one of the list's own or a made-up one)
    Keep keep2(0x983E1C, 0x10);
    Keep keep3(0x9885E4 + 5 * 8, 4);
    W32(0x9885E4 + 5 * 8, 0x002FB310);
    for (int k = 0; k < 120; k++) {
        Reset();
        const uint32_t e = Buf(0x300);
        W32(0x983E28, MaybeZero(1));
        W32(0x983E24, Buf(0x20));
        W32(e + 0x25C, MaybeZero(Buf(0x20)));
        W32(e + 0x260, Rand() % 2 ? R32(0x96BD44 + 0x34 * (Rand() % 4)) : Rand());
        g_seq = {Rand() % 3, Rand() % 3, Rand() % 3, Rand() % 3};
        Frame(c, live, {}), c.edi = e;
        const uint32_t node = Buf(0x20);
        W32(node + 0xC, 5);
        W32(c.esp - 4, Rand() % 2 ? R32(0x983E24) : node);
        DT_CASE(c, base, 00269CB0);
    }
}
