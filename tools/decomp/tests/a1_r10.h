// made-up cases for the functions of agent 1, round 10 (src/decomp/*: blocks "a1 round 10"): the string and vector
// helpers on a tamed soup (every word that is not a pointer into the soup, and every register and stack argument that
// is not, made 0 to 3, so lengths and counts stay small; the stand-ins' results a soup pointer, 0 or 0 to 3); the
// shape intersect with a shape whose vtable is all stand-ins; the level's locals on a soup block.

DT_FN(00015110) DT_FN(000153F0) DT_FN(00015920) DT_FN(0001BB60) DT_FN(0001F880) DT_FN(00020150) DT_FN(00020490) DT_FN(00020890) DT_FN(00021500) DT_FN(00026CC0) DT_FN(00027770)

namespace {
inline bool InSoup10(uint32_t w) { return w >= dt::g_soup && w < dt::g_soup + dt::kSoup; }
inline void Tame10(X86Context& c) {
    using namespace dt;
    for (uint32_t i = 0; i < kSoup; i += 4) {
        const uint32_t w = kernel::G<uint32_t>(g_soup + i);
        if (w && !InSoup10(w)) W32(g_soup + i, Rand() % 4);
    }
    for (uint32_t* r : {&c.eax, &c.ecx, &c.edx, &c.ebx, &c.esi, &c.edi})
        if (!InSoup10(*r)) *r = Rand() % 4;
    for (uint32_t i = 1; i <= 8; i++)
        if (!InSoup10(kernel::G<uint32_t>(c.esp + 4 * i))) W32(c.esp + 4 * i, Rand() % 4);
    g_seq.clear();
    for (int i = 0; i < 16; i++) g_seq.push_back(Rand() % 2 ? g_soup + ((Rand() % 0x3F00) & ~3u) : Rand() % 3 ? 0 : Rand() % 4);
}
// a soup word's address (4-aligned, below the soup's last 0x100 bytes)
inline uint32_t SoupAt10() { return dt::g_soup + ((dt::Rand() % 0x3F00) & ~3u); }
// a string (MSVC basic_string: +0x14 its length, +0x18 its capacity) made small, so copies stay short
inline void SmallStr10(uint32_t s) {
    dt::W32(s + 0x18, dt::Pick({0u, 3u, 15u, 31u}));
    dt::W32(s + 0x14, dt::Rand() % 4);
}
}  // namespace

DT_SUITE(a1_r10) {
    using namespace dt;
    g_rng = 0x9E3779B97F4A7C15ull;  // the same cases whatever suites ran before
    X86Context c;
    const uint32_t kStand16 = 0x00290200;  // a stand-in that pops 0x10
    for (int k = 0; k < 25; k++) {
        Soup(), SoupFrame(c, live), Tame10(c), SmallStr10(c.ecx = SoupAt10()), W32(c.esp + 4, Rand() % 4), W32(c.esp + 8, Rand() % 4), DT_CASE(c, base, 00015110);
        Soup(), SoupFrame(c, live), Tame10(c), SmallStr10(c.ecx = SoupAt10()), W32(c.esp + 4, Rand() % 32), W32(c.esp + 8, Rand() % 4), DT_CASE(c, base, 000153F0);
        Soup(), SoupFrame(c, live), Tame10(c), SmallStr10(c.ecx = SoupAt10()), W32(c.esp + 8, Rand() % 4), DT_CASE(c, base, 00015920);
        Soup(), SoupFrame(c, live), Tame10(c), SmallStr10(c.esi = SoupAt10()), c.eax = Rand() % 4, DT_CASE(c, base, 0001F880);  // esi the string, eax the count
        Soup(), SoupFrame(c, live), Tame10(c), W32(c.esp + 8, Rand() % 4), DT_CASE(c, base, 00020150);
        Soup(), SoupFrame(c, live), Tame10(c), DT_CASE(c, base, 00020490);
        // the custom convention: edx the string appended to, ecx the characters, eax their count
        Soup(), SoupFrame(c, live), Tame10(c), SmallStr10(c.edx = SoupAt10()), c.ecx = SoupAt10(), c.eax = Rand() % 4, DT_CASE(c, base, 00020890);
        // the custom convention: ebx the string appended to, ecx the source string, eax the count, [esp+4] the position
        Soup(), SoupFrame(c, live), Tame10(c), SmallStr10(c.ebx = SoupAt10()), SmallStr10(c.ecx = SoupAt10()), c.eax = Rand() % 4, W32(c.esp + 4, Rand() % 4), DT_CASE(c, base, 00021500);
        {
            // the shape (ecx) with a vtable of stand-ins that pop the four arguments of its intersect method
            Soup(), SoupFrame(c, live);
            const uint32_t vt = Buf(0x40);
            for (uint32_t i = 0; i < 0x40; i += 4) W32(vt + i, kStand16);
            c.ecx = SoupAt10(), W32(c.ecx, vt);
            DT_CASE(c, base, 0001BB60);
        }
        Soup(), SoupFrame(c, live), c.esi = SoupAt10(), DT_CASE(c, base, 00026CC0);
        Soup(), SoupFrame(c, live), c.esi = SoupAt10(), DT_CASE(c, base, 00027770);
    }
}
