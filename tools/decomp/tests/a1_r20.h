// made-up cases for the functions of agent 1, round 20 (src/decomp/*/*_a1_r20.cpp): the small ones on a made-up object
// (Obj20, a copy of round 17's Obj17), and hand-made inputs for the rest: the string split (separator found or not),
// the pool sets, the typed reads in both byte orders, the screenshot sequence's counters (kept), the frame end's
// flags (kept), the file test's open result, the buffer writes and the mesh section copy.

DT_FN(00044100) DT_FN(00044120) DT_FN(00044140) DT_FN(00044430) DT_FN(000445B0) DT_FN(000445C0) DT_FN(00044600)
DT_FN(000446B0) DT_FN(000446E0) DT_FN(00044750) DT_FN(000553D0) DT_FN(00055640) DT_FN(00055660) DT_FN(00055680)
DT_FN(000556A0) DT_FN(000556C0) DT_FN(000556F0) DT_FN(00055720) DT_FN(00055770) DT_FN(00055910) DT_FN(00055960)
DT_FN(000559B0) DT_FN(00055A10) DT_FN(00055BB0) DT_FN(0005E960) DT_FN(00064320) DT_FN(00064450) DT_FN(00064510)
DT_FN(00064540) DT_FN(000649A0) DT_FN(00066970) DT_FN(000671A0)

namespace {
// an object (ecx) over a soup: +0 a vtable whose every slot is one stand-in, the members +8, +0x10, +0x3C (objects
// with that vtable) and +4 (a pointer to one), the rest made up; stack arguments scratch blocks, soup words or floats
inline void Obj20(X86Context& c, const X86Context& live) {
    using namespace dt;
    Soup();
    const uint32_t st = Pick({0x0011D640u, 0x003E7EF0u, 0x003E8BF0u, 0x003E8B30u, 0x003EBE50u});
    const uint32_t vt = Buf(0x200), o = Buf(0x200);
    for (uint32_t i = 0; i < 0x200; i += 4) W32(vt + i, st);
    W32(o, vt);
    for (uint32_t off : {0x8u, 0x10u, 0x3Cu}) {
        const uint32_t sub = Buf(0x100);
        W32(sub, vt), W32(o + off, sub);
    }
    const uint32_t hold = Buf(0x10), sub4 = Buf(0x100);
    W32(sub4, vt), W32(hold, sub4), W32(o + 4, hold);
    W32(o + 0x24, Rand() % 0x20);
    SoupFrame(c, live);
    for (uint32_t i = 1; i <= 6; i++)
        W32(c.esp + 4 * i, Pick({Buf(0x40), Buf(0x40), SoupArg(), Bits(RandF(-100.0f, 100.0f)), Rand() % 4}));
    c.ecx = o;
}
}  // namespace

DT_SUITE(a1_r20) {
    using namespace dt;
    g_rng = 0xA1200020ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {
        Obj20(c, live), DT_CASE(c, base, 00044100);
        Obj20(c, live), DT_CASE(c, base, 00044140);
        Obj20(c, live), DT_CASE(c, base, 000445B0);
        Obj20(c, live), DT_CASE(c, base, 000445C0);
        Obj20(c, live), DT_CASE(c, base, 00044600);
        Obj20(c, live), DT_CASE(c, base, 00044750);
        Obj20(c, live), DT_CASE(c, base, 00064450);
        Obj20(c, live), DT_CASE(c, base, 00055BB0);
        {  // the typed reads, little- and big-endian
            Keep swap(0x00902268, 4);
            Obj20(c, live), W8(0x00902269, Pick({0u, 1u})), DT_CASE(c, base, 00055640);
            Obj20(c, live), W8(0x00902269, Pick({0u, 1u})), DT_CASE(c, base, 00055660);
            Obj20(c, live), W8(0x00902269, Pick({0u, 1u})), DT_CASE(c, base, 00055680);
            Obj20(c, live), W8(0x00902269, Pick({0u, 1u})), DT_CASE(c, base, 000556A0);
            Obj20(c, live), W8(0x00902269, Pick({0u, 1u})), DT_CASE(c, base, 000556C0);
            Obj20(c, live), W8(0x00902269, Pick({0u, 1u})), DT_CASE(c, base, 000556F0);
            Obj20(c, live), W8(0x00902269, Pick({0u, 1u})), DT_CASE(c, base, 00055720);
            Obj20(c, live), W8(0x00902269, Pick({0u, 1u})), DT_CASE(c, base, 00055770);
            Obj20(c, live), W8(0x00902269, Pick({0u, 1u})), DT_CASE(c, base, 00055910);
            Obj20(c, live), W8(0x00902269, Pick({0u, 1u})), DT_CASE(c, base, 00055960);
            Obj20(c, live), W8(0x00902269, Pick({0u, 1u})), DT_CASE(c, base, 000559B0);
            Obj20(c, live), W8(0x00902269, Pick({0u, 1u})), DT_CASE(c, base, 00055A10);
        }
        Obj20(c, live), W32(c.esp + 4, Pick({0u, Buf(0x20)})), DT_CASE(c, base, 00044120);
        Obj20(c, live), W32(c.esp + 4, Pick({0u, Buf(0x20)})), DT_CASE(c, base, 00064540);
        Obj20(c, live), g_seq = {Pick({0u, Buf(0x10)})}, DT_CASE(c, base, 000553D0);
        Obj20(c, live), g_seq = {Pick({0xFFFFFFFFu, 5u})}, DT_CASE(c, base, 00064510);
        {  // the string split: a text with or without the separator, its length within or short of it
            Obj20(c, live);
            const uint32_t head = Buf(0x200), hl = Buf(4), text = Buf(0x100), tl = Buf(4);
            const uint32_t n = Rand() % 0x40;
            for (uint32_t i = 0; i < n; i++) W8(text + i, uint8_t(Pick({'a', 'b', ',', ' '})));
            W8(text + n, 0);
            W32(tl, Pick({n, n / 2, 0u}));
            W32(c.esp + 4, head), W32(c.esp + 8, hl), W32(c.esp + 12, text), W32(c.esp + 16, tl);
            W32(c.esp + 20, Pick({',', ' ', 'x'})), W32(c.esp + 24, Rand() % 0x100);
            DT_CASE(c, base, 00044430);
        }
        for (int which = 0; which < 2; which++) {  // the pool sets
            Obj20(c, live);
            const uint32_t set = Buf(0x20), n = Rand() % 5;
            W32(set, n);
            for (uint32_t i = 0; i < n; i++) W32(set + 4 + 4 * i, Buf(0x10));
            c.ecx = set;
            if (which == 0) DT_CASE(c, base, 000446B0);
            else DT_CASE(c, base, 000446E0);
        }
        Keep flag(0x0090288C, 4);
        W32(0x0090288C, 0);
        Obj20(c, live), DT_CASE(c, base, 00064320);
        {  // the screenshot sequence: a frame inside or at the end of the run
            Keep seq(0x00902588, 0x60);
            Obj20(c, live);
            W32(0x009025D8, 1 + Rand() % 5), W32(0x009025D4, Rand() % 20);
            W32(0x009025D0, Pick({R32(0x009025D4) + 1, R32(0x009025D4) + 3}));
            W8(0x009025E0, uint8_t(Pick({0u, 1u})));
            DT_CASE(c, base, 0005E960);
        }
        {  // the frame end: the mode and the wait argument
            Keep mode(0x008A3518, 4), count(0x009028E0, 4);
            Obj20(c, live);
            W32(0x008A3518, Pick({0x11u, 0u, 3u}));
            W32(c.esp + 4, Pick({0u, 1u}));
            DT_CASE(c, base, 000649A0);
        }
        {  // a vertex buffer write
            Obj20(c, live);
            g_seq = {Buf(0x100)};
            W32(c.esp + 4, Buf(0x40)), W32(c.esp + 8, Rand() % 0x40), W32(c.esp + 12, Rand() % 0x40);
            DT_CASE(c, base, 00066970);
        }
        {  // a mesh section copy
            Obj20(c, live);
            const uint32_t dst = Buf(0x20), src = Buf(0x20), da = Buf(0x10), sa = Buf(0x10);
            W32(dst + 0xC, da), W32(src + 0xC, sa);
            for (uint32_t i = 0; i < 2; i++) {
                const uint32_t d = Buf(0x50), s = Buf(0x50);
                for (uint32_t m : {d, s}) W32(m + 0x48, Rand() % 0x40), W32(m + 0x2C, Rand() % 0x20);
                W32(da + i * 8 + 4, d), W32(sa + i * 8 + 4, s);
            }
            g_seq = {Buf(0x100), Buf(0x100), 0u, 0u, Buf(0x100), Buf(0x100)};
            W32(c.esp + 4, dst), W32(c.esp + 8, Rand() % 2), W32(c.esp + 12, src), W32(c.esp + 16, Rand() % 2);
            DT_CASE(c, base, 000671A0);
        }
    }
}
