// made-up cases for the functions of agent 1, round 38 (src/decomp/script/prologue_a1_r38.cpp), the pilot of the
// PROLOGUE mission section: generated cases (soup frames and stand-in answers, zeros among them, so both ways of each
// test on a callee's answer are taken), and the level object's two interface calls run against the snapshot's level.

DT_FN(0041A220) DT_FN(0041A230) DT_FN(0041A3B0) DT_FN(0041A3E0) DT_FN(0041A470) DT_FN(0041AB00) DT_FN(0041AB20)
DT_FN(0041AB40) DT_FN(0041B890) DT_FN(0041B9B0) DT_FN(00422AF0) DT_FN(00422B60) DT_FN(00431E20) DT_FN(004533A0)
DT_FN(00458CC0) DT_FN(00458E10) DT_FN(00458E20)

DT_SUITE(a1_r38) {
    using namespace dt;
    g_rng = 0xA1380038ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0041A220);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0041A230);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0041A3B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0041A3E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0041A470);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0041AB40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0041B890);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0041B9B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422AF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422B60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00431E20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004533A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00458CC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00458E10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00458E20);
    }
    for (int k = 0; k < 4; k++) {  // the interface calls on the snapshot's level object
        Reset(), Frame(c, live, {}), DT_CASE(c, base, 0041AB00);
        Reset(), Frame(c, live, {}), DT_CASE(c, base, 0041AB20);
    }
}
