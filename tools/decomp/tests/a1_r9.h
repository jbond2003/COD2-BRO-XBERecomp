// made-up cases for the functions of agent 1, round 9 (src/decomp/*: blocks "a1 round 9"): generated cases (dt::Soup)
// for those without loops or calls through pointers; for the loops the soup tamed so they end (every word that is not
// a pointer into the soup, and every register and stack argument that is not, made 0 to 3); objects with a vtable or
// a hook of stand-ins for the calls through pointers; the erase-range loops (which an iterator stand-in never moves)
// only on their whole-tree and empty-range paths, and the subtree walk on a chain that ends.

DT_FN(00011040) DT_FN(00014B90) DT_FN(000156F0) DT_FN(00016530) DT_FN(0001B9E0) DT_FN(0001F120) DT_FN(0001F1F0) DT_FN(0001F2E0) DT_FN(0001F370) DT_FN(0001F3F0) DT_FN(0001F460) DT_FN(0001F500) DT_FN(0001FF50) DT_FN(00020670) DT_FN(000209C0) DT_FN(000213F0) DT_FN(00021F80) DT_FN(00023480) DT_FN(000235B0) DT_FN(000290D0) DT_FN(0002BCE0) DT_FN(00042460) DT_FN(00043EF0) DT_FN(00043F20) DT_FN(00043F60) DT_FN(00043F90) DT_FN(00044080) DT_FN(00044160) DT_FN(000469B0) DT_FN(00047590) DT_FN(0004DD50) DT_FN(00052C50) DT_FN(000544A0) DT_FN(00057260) DT_FN(00057B90) DT_FN(00057BD0) DT_FN(0005EA10) DT_FN(00062DF0) DT_FN(000634D0) DT_FN(00063A70) DT_FN(00063C40) DT_FN(00064780) DT_FN(000657B0) DT_FN(00066850) DT_FN(000669E0) DT_FN(0006A340) DT_FN(0006A5C0) DT_FN(0006A9A0) DT_FN(0006AAB0) DT_FN(0006AB10) DT_FN(0006ABE0) DT_FN(0006ACB0) DT_FN(0006CB80) DT_FN(0006CD30) DT_FN(0006D240)

namespace {
inline bool InSoup9(uint32_t w) { return w >= dt::g_soup && w < dt::g_soup + dt::kSoup; }
inline void Tame9(X86Context& c) {
    using namespace dt;
    for (uint32_t i = 0; i < kSoup; i += 4) {
        const uint32_t w = kernel::G<uint32_t>(g_soup + i);
        if (w && !InSoup9(w)) W32(g_soup + i, Rand() % 4);
    }
    for (uint32_t* r : {&c.eax, &c.ecx, &c.edx, &c.ebx, &c.esi, &c.edi})
        if (!InSoup9(*r)) *r = Rand() % 4;
    for (uint32_t i = 1; i <= 8; i++)
        if (!InSoup9(kernel::G<uint32_t>(c.esp + 4 * i))) W32(c.esp + 4 * i, Rand() % 4);
}
// a soup word's address (4-aligned, below the soup's last 0x100 bytes)
inline uint32_t SoupAt9() { return dt::g_soup + ((dt::Rand() % 0x3F00) & ~3u); }
// a table of n stand-in addresses (a vtable)
inline uint32_t Vt9(uint32_t fn, uint32_t n = 32) {
    const uint32_t v = dt::Buf(4 * n);
    for (uint32_t i = 0; i < n; i++) dt::W32(v + 4 * i, fn);
    return v;
}
}  // namespace

DT_SUITE(a1_r9) {
    using namespace dt;
    g_rng = 0x9E3779B97F4A7C15ull;  // the same cases whatever suites ran before
    X86Context c;
    const uint32_t kStand = 0x0011D640;   // a stand-in that pops nothing
    const uint32_t kStand8 = 0x00044850;  // a stand-in that pops 8
    for (int k = 0; k < 25; k++) {
        // no loops, no calls through pointers
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00011040);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000156F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0001F1F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0001F2E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0001F370);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0001F3F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0001F460);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0001F500);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0001FF50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00020670);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000213F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00021F80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0002BCE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00042460);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00043EF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00043F20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00043F60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00043F90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00044160);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000469B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00047590);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0004DD50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00052C50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000544A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00057260);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00057B90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00057BD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000634D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000657B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00066850);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000669E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006A9A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006CB80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006CD30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006D240);
        // globals of the heap and the renderer that these change, kept
        {
            Keep heap(0x008FF638, 0x2500);
            Keep heap2(0x00901AD8, 0x30);
            Soup(), SoupFrame(c, live), W32(0x00901B00, Pick({0u, Rand()})), DT_CASE(c, base, 00044080);
        }
        {
            Keep scene(0x00902500, 0x1900);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005EA10);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 00062DF0);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 00064780);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 0006AAB0);
            Soup(), SoupFrame(c, live), DT_CASE(c, base, 00063A70);
        }
        // loops over what they read
        Soup(), SoupFrame(c, live), Tame9(c), DT_CASE(c, base, 000209C0);
        Soup(), SoupFrame(c, live), Tame9(c), W32(c.esp + 8, Rand() % 4), DT_CASE(c, base, 00023480);  // a short count
        Soup(), SoupFrame(c, live), Tame9(c), DT_CASE(c, base, 00063C40);
        // texture surface loops: the level count (from the first stand-in, or the texture at 0x18) kept small
        Soup(), SoupFrame(c, live), Tame9(c), c.ecx = SoupAt9(), g_seq = {Rand() % 4};
        DT_CASE(c, base, 0006A340);
        Soup(), SoupFrame(c, live), Tame9(c), c.ecx = SoupAt9(), W32(c.ecx + 0x18, Rand() % 4);
        DT_CASE(c, base, 0006A5C0);
        Soup(), SoupFrame(c, live), Tame9(c), c.ecx = SoupAt9(), W32(c.ecx + 0x18, Rand() % 4);
        DT_CASE(c, base, 0006ABE0);
        {
            Keep scene(0x00902500, 0x100);
            Soup(), SoupFrame(c, live), Tame9(c), W32(0x0090259C, SoupAt9()), DT_CASE(c, base, 0006AB10);
            Soup(), SoupFrame(c, live), Tame9(c), W32(0x0090259C, SoupAt9()), DT_CASE(c, base, 0006ACB0);
        }
        // uninitialized copy: the source range a whole number of strings long
        Soup(), SoupFrame(c, live), Tame9(c), c.ecx = R32(c.esp + 4) + 0x1C * (Rand() % 4), DT_CASE(c, base, 000235B0);
        // subtree walk: a chain of 0 to 3 nodes along [node], the last one flagged at 0x29
        {
            Soup(), SoupFrame(c, live);
            const uint32_t n = Rand() % 4;
            uint32_t node = Buf(0x40);
            W32(c.esp + 4, node);
            for (uint32_t i = 0; i < n; i++) {
                W8(node + 0x29, 0);
                const uint32_t next = Buf(0x40);
                W32(node, next), node = next;
            }
            W8(node + 0x29, 1);
        }
        // calls through pointers: objects whose vtables hold stand-ins
        {
            Soup(), SoupFrame(c, live);
            const uint32_t obj = SoupAt9();
            W32(obj, Vt9(kStand)), W32(c.esp + 4, obj);
            g_seq = {Pick({1u, 2u, 0u}), Pick({1u, 2u, 0u})};
            DT_CASE(c, base, 00014B90);
        }
        {
            Soup(), SoupFrame(c, live);
            const uint32_t obj = SoupAt9();
            W32(obj, Vt9(kStand)), W32(c.esp + 4, obj);
            g_seq = {Pick({1u, 2u, 0u}), Pick({1u, 2u, 0u})};
            DT_CASE(c, base, 000290D0);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = SoupAt9(), W32(c.ecx, Vt9(kStand8));
            DT_CASE(c, base, 0001B9E0);
        }
        {
            Keep hook(0x008D2164, 4);
            Soup(), SoupFrame(c, live), W32(0x008D2164, Pick({0u, kStand}));
            W32(c.esp + 4, Pick({0u, 0xFFFFu, Rand() & 0xFFFF, Rand()}));
            DT_CASE(c, base, 00016530);
        }
        {
            Keep slot(0x00902920, 0x60);
            Soup(), SoupFrame(c, live), W32(0x00902928, kStand), DT_CASE(c, base, 0001F120);
            Soup(), SoupFrame(c, live), Tame9(c), W32(0x00902928, kStand), W32(0x00902920, SoupAt9());
            W32(0x00902924, Rand() % 4), W32(0x0090295C, Rand() % 0x100), W32(c.esp + 0x1C, Pick({1u, 4u, 12u, 16u}));
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = SoupAt9();
            const uint32_t inner = SoupAt9();
            W32(c.ecx + 4, inner), W32(inner, Vt9(kStand));
            W8(c.ecx + 9, Pick({0u, 1u}));
        }
        {
            Soup(), SoupFrame(c, live);
            const uint32_t rd = SoupAt9(), file = SoupAt9();
            W32(c.esp + 4, Pick({0u, rd}));
            W32(rd + 4, Pick({0u, file})), W32(file, Pick({0u, 1u, 2u})), W32(file + 0x58, kStand);
        }
    }
}
