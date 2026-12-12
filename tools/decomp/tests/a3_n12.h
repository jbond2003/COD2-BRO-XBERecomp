// cases for agent 3 round 12 (ngl, stream, unzip and zlib helpers (0x54300 to 0x5E570)). The functions without loops or calls through pointers get generated inputs
// (dt::Soup); the others get their made-up cases from the branch search (autotest.py, which stops a run that hangs).
DT_FN(00054300) DT_FN(00054320) DT_FN(000546A0) DT_FN(00054760) DT_FN(000549E0) DT_FN(000553B0) DT_FN(00055430) DT_FN(00055460) DT_FN(00055480)
DT_FN(00055530) DT_FN(00055540) DT_FN(00055550) DT_FN(00055560) DT_FN(00055570) DT_FN(00055580) DT_FN(000555E0) DT_FN(00055630) DT_FN(00056DA0)
DT_FN(00056DC0) DT_FN(000572D0) DT_FN(00057830) DT_FN(000585B0) DT_FN(0005AED0) DT_FN(0005AEE0) DT_FN(0005AF30) DT_FN(0005BB20) DT_FN(0005E1A0)
DT_FN(0005E350) DT_FN(0005E3E0) DT_FN(0005E530) DT_FN(0005E570)

DT_SUITE(a3_n12) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00054300);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00054320);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000546A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00054760);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000549E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000553B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00055430);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00055460);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00055480);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00055530);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00055540);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00055550);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00055560);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00055570);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00055580);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000555E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00055630);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00056DA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00056DC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000572D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00057830);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 000585B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005AED0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005AEE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005AF30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005BB20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005E1A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005E350);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005E3E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005E530);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0005E570);
    }
}
