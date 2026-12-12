// made-up cases for the functions of agent 1, round 11 (src/decomp/*: blocks "a1 round 11"): the substring compare
// on small strings (ecx the string: +0x14 its length, +0x18 its capacity; eax the count; the position, the other
// characters and their count on the stack), and the zone clip set's add with a member whose vtable is all stand-ins.

DT_FN(00023320) DT_FN(00025DD0)

namespace {
inline uint32_t SoupAt11() { return dt::g_soup + ((dt::Rand() % 0x3F00) & ~3u); }
}  // namespace

DT_SUITE(a1_r11) {
    using namespace dt;
    g_rng = 0x9E3779B97F4A7C15ull;  // the same cases whatever suites ran before
    X86Context c;
    const uint32_t kStand4 = 0x0011D640;  // a stand-in (pops nothing; the jump target keeps the caller's argument)
    for (int k = 0; k < 40; k++) {
        {
            Soup(), SoupFrame(c, live);
            c.ecx = SoupAt11();
            W32(c.ecx + 0x18, Pick({0u, 3u, 15u, 31u})), W32(c.ecx + 0x14, Rand() % 6);
            // a few equal bytes so the compare runs on
            const uint32_t other = SoupAt11();
            for (uint32_t i = 0; i < 8; i++) W8(other + i, Rand() % 2 ? 'a' : 'b');
            for (uint32_t i = 0; i < 8; i++) W8(c.ecx + 4 + i, Rand() % 2 ? 'a' : 'b');
            c.eax = Rand() % 6;
            W32(c.esp + 4, Rand() % 4), W32(c.esp + 8, other), W32(c.esp + 12, Rand() % 6);
            DT_CASE(c, base, 00023320);
        }
        {
            Soup(), SoupFrame(c, live);
            c.ecx = SoupAt11();
            const uint32_t inner = SoupAt11(), vt = Buf(0x40);
            for (uint32_t i = 0; i < 0x40; i += 4) W32(vt + i, kStand4);
            W32(c.ecx + 4, inner), W32(inner, vt);
            W8(c.ecx + 9, Pick({0u, 1u}));
            DT_CASE(c, base, 00025DD0);
        }
    }
}
