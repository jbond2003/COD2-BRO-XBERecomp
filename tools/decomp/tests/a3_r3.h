// cases for agent 3 round 3 (game functions of 0x1E0000 and above: script threads, actor states, physics joints,
// vehicles, spawn points, effects and front end menus). The ones without loops or calls through pointers get
// generated inputs (dt::Soup); the others get their made-up cases from the branch search (autotest.py, which stops
// a run that hangs).
DT_FN(001E1B80) DT_FN(001E1F60) DT_FN(001E3430) DT_FN(001E4A20) DT_FN(001E4AE0) DT_FN(001E4B70) DT_FN(001E4D00)
DT_FN(001E4E40) DT_FN(001E5100) DT_FN(001E51C0) DT_FN(001E53E0) DT_FN(001E5480) DT_FN(001E5530) DT_FN(001E63D0)
DT_FN(001E6760) DT_FN(001E67D0) DT_FN(001E6880) DT_FN(00205010) DT_FN(00205160) DT_FN(002065B0) DT_FN(00207780) DT_FN(00209700)
DT_FN(00211970) DT_FN(00213EF0) DT_FN(00214A90) DT_FN(0021C500) DT_FN(0021CB30) DT_FN(0021E6A0) DT_FN(0021F580) DT_FN(0021F790)
DT_FN(0021FEF0) DT_FN(002229D0) DT_FN(00222D20) DT_FN(002257F0) DT_FN(00225DB0) DT_FN(00225EC0) DT_FN(00225FA0) DT_FN(00226890)
DT_FN(0022C760) DT_FN(0022C910) DT_FN(0022D650) DT_FN(00231550) DT_FN(00241A30) DT_FN(00241F40) DT_FN(00247C80) DT_FN(00248F70)
DT_FN(0024BD40) DT_FN(0024CD70) DT_FN(0024D250) DT_FN(0024E1D0) DT_FN(0024EF50) DT_FN(002531B0) DT_FN(002532F0)
DT_FN(00253ED0) DT_FN(00254800) DT_FN(00254FA0) DT_FN(0025D050) DT_FN(0025FF10) DT_FN(00266B30) DT_FN(0026A130)
DT_FN(00293450) DT_FN(00298B20) DT_FN(0029AC20) DT_FN(002A2560) DT_FN(002A5980) DT_FN(002AE080) DT_FN(002B4FD0) DT_FN(002B8560)
DT_FN(002BE2E0) DT_FN(002BE860) DT_FN(002C0310) DT_FN(002CEB50) DT_FN(002E9440) DT_FN(002EE550) DT_FN(0030CCB0) DT_FN(0030D3E0)
DT_FN(0030E4C0) DT_FN(00310EA0) DT_FN(00312870) DT_FN(00312B40) DT_FN(003139F0) DT_FN(003175B0) DT_FN(0031C0E0)
DT_FN(0031CEB0) DT_FN(003212F0) DT_FN(00329330) DT_FN(0032DE50) DT_FN(0032E180) DT_FN(0032E250)

DT_SUITE(a3_r3) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E4A20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E63D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E6760);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00205010);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00205160);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00207780);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00213EF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021C500);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021E6A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021F580);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021FEF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002257F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0022D650);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0024BD40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0024E1D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002531B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00253ED0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00254800);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025FF10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00266B30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0026A130);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002CEB50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002E9440);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 003212F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0032E180);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0032E250);
    }
}
// hand cases for three menu functions the search cannot run (every pointer they follow is an object with a vtable):
// one object whose vtable slots are stand-ins (0x13D90 a ret 4 for the one-argument calls, 0x15540 a bare ret for
// +0x24), every item and label slot of the menu (esi or the argument, and its item array +4) pointing at it; the
// stand-ins' results a pointer to a word (the label value read through it) or a byte flag; the selected item
// (+0x22) any of the 40 or none; the bonus unlock globals (cheat 0x8DCE54, progress 0x8DCE44) varied
DT_SUITE(a3_r3_hand) {
    using namespace dt;
    X86Context c;
    Keep g(0x008DCE40, 0x20);
    const uint32_t kS = 0x00015540, kS4 = 0x00013D90;
    uint32_t items = 0, menu = 0, val = 0;
    // a fresh case: the soup, then the object, the item array and the menu all pointing at it
    const auto Setup = [&](X86Context& c) {
        Reset();
        Soup(), SoupFrame(c, live);
        const uint32_t vt = Buf(0x100), obj = Buf(0x10);
        items = Buf(0x200), menu = Buf(0x200), val = Buf(4);
        for (uint32_t i = 0; i < 0x100; i += 4) W32(vt + i, kS4);
        W32(vt + 0x24, kS), W32(vt + 0x20, kS);
        W32(obj, vt);
        for (uint32_t i = 0; i < 0x200; i += 4) W32(items + i, obj), W32(menu + i, obj);
        W32(menu + 4, items);
        W16(menu + 0x22, uint16_t(Pick({0u, 1u, 5u, 39u, 40u, Rand() % 64})));
        W8(0x8DCE54, uint8_t(Pick({0u, 1u})));
        W32(0x8DCE44, Pick({0u, 3u, 13u, Rand() % 20}));
    };
    for (int k = 0; k < 200; k++) {
        Setup(c);
        c.esi = menu;
        g_force = true, g_force_eax = val;
        DT_CASE(c, base, 0030E4C0);
        g_force = false;

        Setup(c);
        c.esi = menu;
        for (int i = 0; i < 48; i++) g_seq.push_back(Rand() % 2 ? 0u : 1u);
        DT_CASE(c, base, 0030D3E0);

        Setup(c);
        {
            const uint32_t m = Buf(0x100);
            W32(m + 4, items);
            W32(c.esp + 4, m);
        }
        for (int i = 0; i < 16; i++) g_seq.push_back(Rand() % 2 ? 0u : 1u);
        DT_CASE(c, base, 00312B40);
    }
}
