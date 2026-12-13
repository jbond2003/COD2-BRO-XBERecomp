// made-up cases for the functions of agent 1, round 43 (src/decomp/script/prologue_a1_r43.cpp): soup frames (ecx a
// pointer into the soup, stand-in answers with zeros among them) with the loops' inputs made to end: ranges of a whole
// number of words, counts under 6, the allocator's block (the first stand-in call, dt::g_seq) a soup block or null,
// list heads soup blocks and the list walk ended after a few stand-in calls (dt::g_end_after).

DT_FN(00458F40) DT_FN(0045A240) DT_FN(0045A2A0) DT_FN(0045A330) DT_FN(0045A380) DT_FN(0045A410) DT_FN(0045A450)
DT_FN(0045A490) DT_FN(0045BCA0) DT_FN(0045C120) DT_FN(0045C1A0) DT_FN(0045C410) DT_FN(0045C550) DT_FN(0045C6B0)
DT_FN(0045C740) DT_FN(0045C7C0) DT_FN(0045C860) DT_FN(0045C8E0) DT_FN(0045C950) DT_FN(0045C990) DT_FN(0045C9C0)
DT_FN(0045CA00) DT_FN(0045D090) DT_FN(0045D130) DT_FN(0045D3B0) DT_FN(0045D6E0) DT_FN(0045DB80) DT_FN(0045E4F0)
DT_FN(0045E660) DT_FN(0045E7B0) DT_FN(0045E9D0) DT_FN(0045EA30) DT_FN(0045F250)

DT_SUITE(a1_r43) {
    using namespace dt;
    g_rng = 0xA1430043ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup();
            W32(c.esp + 4, f), W32(c.esp + 8, f + 4 * (Rand() % 6)), W32(c.esp + 12, soup());
            DT_CASE(c, base, 00458F40);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 6), g_seq.assign(1, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 0045A240);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 6), g_seq.assign(1, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 0045A2A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 6), g_seq.assign(1, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 0045A330);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 6), g_seq.assign(1, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 0045A380);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 6), g_seq.assign(1, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 0045A410);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 6), g_seq.assign(1, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 0045A450);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 6), g_seq.assign(1, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 0045A490);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup();
            W32(c.esp + 4, f), W32(c.esp + 8, f + 4 * (Rand() % 6)), W32(c.esp + 12, soup() + 0x40);
            DT_CASE(c, base, 0045BCA0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 6), g_seq.assign(1, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 0045C120);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 6), g_seq.assign(1, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 0045C1A0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t src = soup(), cap = Rand() % 6;
            W32(c.ecx, Rand() % 2 ? soup() : 0), W32(src, soup()), W32(src + 4, cap), W32(src + 8, Rand() % 4 ? Rand() % (cap + 1) : 0);
            W32(c.esp + 4, src), g_seq.assign(2, soup());
            DT_CASE(c, base, 0045C410);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t cap = Rand() % 6;
            W32(c.ecx, soup()), W32(c.ecx + 4, cap), W32(c.ecx + 8, Rand() % 2 ? cap : Rand() % (cap + 1));
            W32(c.esp + 4, soup()), g_seq.assign(1, soup());
            DT_CASE(c, base, 0045C550);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t src = soup(), cap = Rand() % 6;
            W32(c.ecx, Rand() % 2 ? soup() : 0), W32(src, soup()), W32(src + 4, cap), W32(src + 8, Rand() % 4 ? Rand() % (cap + 1) : 0);
            W32(c.esp + 4, src), g_seq.assign(2, soup());
            DT_CASE(c, base, 0045C6B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t src = soup(), cap = Rand() % 6;
            W32(c.ecx, Rand() % 2 ? soup() : 0), W32(src, soup()), W32(src + 4, cap), W32(src + 8, Rand() % 4 ? Rand() % (cap + 1) : 0);
            W32(c.esp + 4, src), g_seq.assign(2, soup());
            DT_CASE(c, base, 0045C740);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t src = soup(), cap = Rand() % 6;
            W32(c.ecx, Rand() % 2 ? soup() : 0), W32(src, soup()), W32(src + 4, cap), W32(src + 8, Rand() % 4 ? Rand() % (cap + 1) : 0);
            W32(c.esp + 4, src), g_seq.assign(2, soup());
            DT_CASE(c, base, 0045C7C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t src = soup(), cap = Rand() % 6;
            W32(c.ecx, Rand() % 2 ? soup() : 0), W32(src, soup()), W32(src + 4, cap), W32(src + 8, Rand() % 4 ? Rand() % (cap + 1) : 0);
            W32(c.esp + 4, src), g_seq.assign(2, soup());
            DT_CASE(c, base, 0045C860);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t src = soup(), cap = Rand() % 6;
            W32(c.ecx, Rand() % 2 ? soup() : 0), W32(src, soup()), W32(src + 4, cap), W32(src + 8, Rand() % 4 ? Rand() % (cap + 1) : 0);
            W32(c.esp + 4, src), g_seq.assign(2, soup());
            DT_CASE(c, base, 0045C8E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 6), g_seq.assign(1, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 0045C950);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup();
            W32(c.esp + 4, f), W32(c.esp + 8, f + 4 * (Rand() % 6)), W32(c.esp + 12, Rand() % 4 ? soup() : 0);
            DT_CASE(c, base, 0045C990);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx, Rand() % 4 ? soup() : 0), W32(c.ecx + 8, Rand() % 6);
            DT_CASE(c, base, 0045C9C0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 4, soup()), g_end_after = 2 + Rand() % 30;
            DT_CASE(c, base, 0045CA00);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            DT_CASE(c, base, 0045D090);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            DT_CASE(c, base, 0045D130);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            DT_CASE(c, base, 0045D3B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 4, Rand() % 4 ? soup() : 0), W32(c.esp + 8, Rand() % 6), W32(c.esp + 12, soup());
            DT_CASE(c, base, 0045D6E0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx, Rand() % 4 ? soup() : 0), W32(c.ecx + 8, Rand() % 6);
            DT_CASE(c, base, 0045DB80);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.ecx + 0xC, Rand() % 4 ? soup() : 0), W32(c.ecx + 0x14, Rand() % 6);
            DT_CASE(c, base, 0045E4F0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t v = Rand() % 4 ? soup() : 0;
            if (v) W32(v, Rand() % 4 ? soup() : 0), W32(v + 8, Rand() % 6);
            W32(c.esp + 4, v);
            DT_CASE(c, base, 0045E660);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            W32(c.esp + 8, Rand() % 3 ? Rand() : 0xFFFFFFFFu);
            DT_CASE(c, base, 0045E7B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t f = soup(), k = Rand() % 6, j = Rand() % (k + 1);
            W32(c.ecx + 8, f + 4 * k), W32(c.esp + 4, soup()), W32(c.esp + 8, f), W32(c.esp + 12, f + 4 * j);
            DT_CASE(c, base, 0045E9D0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            DT_CASE(c, base, 0045EA30);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t b = Rand() % 4 ? soup() : 0;
            W32(c.ecx + 4, b), W32(c.ecx + 8, b ? b + 4 * (Rand() % 6) : 0), W32(c.esp + 4, Rand() % 8);
            DT_CASE(c, base, 0045F250);
        }
    }
    // the search's failing input of Vec3Vector_Assign_PROLOGUE (ecx the raw word 0xF149F2CA, writes far out in the
    // flat guest space), run against the original here
    for (int k = 0; k < 4; k++) {
        Soup(), SoupFrame(c, live), c.ecx = 0xF149F2CAu;
        const uint32_t src = soup(), cap = 1 + Rand() % 5;
        W32(src, soup()), W32(src + 4, cap), W32(src + 8, Rand() % (cap + 1));
        W32(c.esp + 4, Rand() % 2 ? src : 0x80000000u), g_seq.assign(2, soup());
        DT_CASE(c, base, 0045C410);
    }
}
