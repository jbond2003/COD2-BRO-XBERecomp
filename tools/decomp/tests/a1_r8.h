// made-up cases for the functions of agent 1, round 8 (src/decomp/*: blocks "a1 round 8"), all of which loop over what
// they read: the soup tamed so the loops end (every word that is not a pointer into the soup, and every register and
// stack argument that is not, made 0 to 3; the stand-ins' first 64 results a soup pointer, 0 or 0 to 3), with every
// script interface slot these functions call through set to a stand-in.

DT_FN(0001DC10) DT_FN(0001EF30) DT_FN(000AD770) DT_FN(000ADA90) DT_FN(000B16B0) DT_FN(0011B570) DT_FN(0011BE10) DT_FN(00127EF0) DT_FN(001362B0) DT_FN(0013B5F0) DT_FN(0013BE00) DT_FN(0013EF90) DT_FN(00147000) DT_FN(00147470) DT_FN(001476B0) DT_FN(00147C00) DT_FN(001485F0) DT_FN(001499A0) DT_FN(0014A200) DT_FN(0014A430) DT_FN(0014B940) DT_FN(0014BFD0) DT_FN(0014C260) DT_FN(0014C400) DT_FN(0014E7A0) DT_FN(0014EBC0) DT_FN(00151BB0) DT_FN(00157B40) DT_FN(001580A0) DT_FN(0015AFE0) DT_FN(0015B6C0) DT_FN(0015D2C0) DT_FN(001639F0) DT_FN(001654A0) DT_FN(00165F90) DT_FN(0016A920) DT_FN(0016C9D0) DT_FN(0016D280) DT_FN(001728B0) DT_FN(00173040)

namespace {
inline bool InSoup(uint32_t w) { return w >= dt::g_soup && w < dt::g_soup + dt::kSoup; }
inline void Tame(X86Context& c) {
    using namespace dt;
    for (uint32_t i = 0; i < kSoup; i += 4) {
        const uint32_t w = kernel::G<uint32_t>(g_soup + i);
        if (w && !InSoup(w)) W32(g_soup + i, Rand() % 4);
    }
    for (uint32_t* r : {&c.eax, &c.ecx, &c.edx, &c.ebx, &c.esi, &c.edi})
        if (!InSoup(*r)) *r = Rand() % 4;
    for (uint32_t i = 1; i <= 8; i++)
        if (!InSoup(kernel::G<uint32_t>(c.esp + 4 * i))) W32(c.esp + 4 * i, Rand() % 4);
    g_seq.clear();
    for (int i = 0; i < 64; i++) g_seq.push_back(Rand() % 2 ? g_soup + ((Rand() % 0x4000) & ~3u) : Rand() % 3 ? 0 : Rand() % 4);
}
}  // namespace

DT_SUITE(a1_r8) {
    using namespace dt;
    g_rng = 0x9E3779B97F4A7C15ull;  // the same cases whatever suites ran before
    X86Context c;
    const uint32_t kStand = 0x0011D640;  // a stand-in (pops nothing)
    Keep slots(0x00922150, 0xE00);
    for (uint32_t a : {0x0092216Cu, 0x00922188u, 0x009221A4u, 0x009221C4u, 0x009221CCu, 0x009221DCu}) W32(a, kStand);
    for (uint32_t a : {0x00922210u, 0x00922214u, 0x0092222Cu, 0x00922268u, 0x0092226Cu, 0x00922290u}) W32(a, kStand);
    for (uint32_t a : {0x009223D4u, 0x009223D8u, 0x00922428u, 0x009224C8u, 0x00922540u, 0x009225F0u}) W32(a, kStand);
    for (uint32_t a : {0x0092261Cu, 0x00922620u, 0x00922928u, 0x00922AB8u, 0x00922AC0u, 0x00922B20u}) W32(a, kStand);
    for (uint32_t a : {0x00922B88u, 0x00922B8Cu, 0x00922B90u, 0x00922B94u, 0x00922BA0u, 0x00922C44u}) W32(a, kStand);
    for (int k = 0; k < 25; k++) {
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0001DC10);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0001EF30);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 000AD770);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 000ADA90);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 000B16B0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0011B570);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0011BE10);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 00127EF0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 001362B0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0013B5F0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0013BE00);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0013EF90);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 00147000);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 00147470);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 001476B0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 00147C00);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 001485F0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 001499A0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0014A200);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0014A430);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0014B940);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0014BFD0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0014C260);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0014C400);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0014E7A0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0014EBC0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 00151BB0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 00157B40);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 001580A0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0015AFE0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0015B6C0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0015D2C0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 001639F0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 001654A0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 00165F90);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0016A920);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0016C9D0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 0016D280);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 001728B0);
        Soup(), SoupFrame(c, live), Tame(c), DT_CASE(c, base, 00173040);
    }
}
