// made-up cases for the functions of agent 1, round 42 (src/decomp/script/prologue_a1_r42.cpp): generated cases (soup
// frames, ecx a pointer into the soup, stand-in answers with zeros among them). The loops over made-up lists and
// arrays call a stand-in each time round, so their runs are ended after a few calls (dt::g_end_after). The lists they
// write through (a list's head, a range's nodes) are soup blocks, as a write through a small number made up for one
// would not be put back between the two runs and would show as a difference; the list clears also get empty lists and
// real lists of one to three nodes. The vector copies get a source of a few entries; the static maps' pointers
// (0x921CD4-0x921D00) and live count (0x921CCC) are kept and set to none or a soup block, with the destroy flag 0 or 1.

DT_FN(0045C270) DT_FN(0045C5B0) DT_FN(0045D530) DT_FN(0045E540) DT_FN(0045F110) DT_FN(0045F3A0) DT_FN(0045F490)
DT_FN(0045F540) DT_FN(00460370) DT_FN(004610E0) DT_FN(00461120) DT_FN(00461230) DT_FN(004613C0) DT_FN(00461400)
DT_FN(00461450) DT_FN(00461490) DT_FN(00461510) DT_FN(004615A0) DT_FN(00461630) DT_FN(004616C0) DT_FN(00461750)
DT_FN(00461840) DT_FN(004618D0) DT_FN(00461960) DT_FN(004619F0) DT_FN(00461AA0) DT_FN(00462260) DT_FN(004622E0)
DT_FN(00462430) DT_FN(00463C30) DT_FN(00463D00) DT_FN(00463DD0) DT_FN(00463EA0) DT_FN(00463F70) DT_FN(00464040)
DT_FN(00464110) DT_FN(004641E0) DT_FN(004642B0) DT_FN(00464380) DT_FN(00464490) DT_FN(00464540) DT_FN(004645F0)
DT_FN(004646A0) DT_FN(00464750) DT_FN(00464800) DT_FN(004648B0) DT_FN(00464960) DT_FN(00464D00) DT_FN(00464DC0)
DT_FN(00464FC0) DT_FN(00465080) DT_FN(00465390) DT_FN(00465440) DT_FN(004654F0) DT_FN(004655A0) DT_FN(00465680)
DT_FN(004656C0)

DT_SUITE(a1_r42) {
    using namespace dt;
    g_rng = 0xA1420042ull;  // the same cases whatever suites ran before
    X86Context c;
    auto soup = [] { return g_soup + (Rand() % 0x3F00 & ~3u); };
    for (int k = 0; k < 30; k++) {
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t src = soup();
            W32(src + 8, Rand() % 4 ? Rand() % 6 : 0), W32(src, soup()), W32(c.esp + 4, src);
            DT_CASE(c, base, 0045C270);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t src = soup();
            W32(src + 8, Rand() % 4 ? Rand() % 6 : 0), W32(src, soup()), W32(c.esp + 4, src);
            DT_CASE(c, base, 0045C5B0);
        }
        {
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t src = soup();
            W32(src + 8, Rand() % 4 ? Rand() % 6 : 0), W32(src, soup()), W32(c.esp + 4, src);
            DT_CASE(c, base, 0045D530);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 0045E540);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 0045E540);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 0045F110);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 0045F110);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 0045F3A0);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 0045F3A0);
        }
        Soup(), SoupFrame(c, live), c.ecx = soup(), W32(c.esp + 4, soup()), W32(c.esp + 8, soup()), W32(c.esp + 12, soup()), g_end_after = 2 + Rand() % 30, DT_CASE(c, base, 0045F490);
        Soup(), SoupFrame(c, live), c.ecx = soup(), W32(c.esp + 4, soup()), W32(c.esp + 8, soup()), W32(c.esp + 12, soup()), g_end_after = 2 + Rand() % 30, DT_CASE(c, base, 0045F540);
        Soup(), SoupFrame(c, live), c.ecx = soup(), W32(c.ecx + 0xC, Rand() % 4 ? Rand() % 6 : 0), g_end_after = 2 + Rand() % 30, DT_CASE(c, base, 00460370);
        Soup(), SoupFrame(c, live), c.ecx = soup(), W32(c.ecx + 0xC, Rand() % 4 ? Rand() % 6 : 0), g_end_after = 2 + Rand() % 30, DT_CASE(c, base, 004610E0);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00461120);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00461230);
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 004613C0);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 004613C0);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 00461400);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 00461400);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 00461450);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 00461450);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 00461490);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 00461490);
        }
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00461510);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 004615A0);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00461630);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 004616C0);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00461750);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00461840);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 004618D0);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00461960);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 004619F0);
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 00461AA0);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 00461AA0);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 00462260);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 00462260);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 004622E0);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 004622E0);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 00462430);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 00462430);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 00463C30);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 00463C30);
        }
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00463D00);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00463DD0);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00463EA0);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00463F70);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00464040);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00464110);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 004641E0);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 004642B0);
        Soup(), SoupFrame(c, live), c.ecx = soup(), DT_CASE(c, base, 00464380);
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CD4, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CD4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00464490);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CD8, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CD8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00464540);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CDC, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CDC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004645F0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CE0, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CE0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004646A0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CE4, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CE4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00464750);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CE8, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CE8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00464800);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CEC, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CEC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004648B0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CF0, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CF0, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00464960);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CD4, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CD4, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00464D00);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CD4, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CD4, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00464DC0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CE4, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CE4, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00464FC0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CE4, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CE4, Rand() % 2 ? 0 : soup());
            DT_CASE(c, base, 00465080);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CF4, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CF4, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00465390);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CF8, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CF8, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 00465440);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921CFC, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921CFC, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004654F0);
        }
        {
            Soup(), SoupFrame(c, live);
            Keep g0(0x921CCC, 4);
            Keep g1(0x921D00, 4);
            W32(0x921CCC, Rand() % 8);
            W32(0x921D00, Rand() % 2 ? 0 : soup());
            W32(c.esp + 4, Rand() % 2);
            DT_CASE(c, base, 004655A0);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 00465680);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 00465680);
        }
        {  // a made-up list (or an empty one: the head pointing at itself), the walk ended after a few calls
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup();
            W32(c.ecx + 4, h), g_end_after = 2 + Rand() % 30;
            if (Rand() % 4 == 0) W32(h, h);
            DT_CASE(c, base, 004656C0);
        }
        {  // a real list of one to three nodes
            Soup(), SoupFrame(c, live), c.ecx = soup();
            const uint32_t h = soup(), n = 1 + Rand() % 3;
            uint32_t p = h;
            for (uint32_t i = 0; i < n; i++) { const uint32_t q = soup(); W32(p, q), p = q; }
            W32(p, h), W32(c.ecx + 4, h), g_end_after = 38;  // in case two made-up nodes fell on one block
            DT_CASE(c, base, 004656C0);
        }
    }
}
