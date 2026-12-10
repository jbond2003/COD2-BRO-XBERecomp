// cases for src/decomp/a3_r9.cpp: generated ones (dt::Soup: METHOD.md, "Generated cases"); the branch search
// (autotest.py) adds the rest
DT_FN(00296FF0) DT_FN(0029C700) DT_FN(0029FE70) DT_FN(002A3490) DT_FN(002A3730) DT_FN(002A5EE0) DT_FN(002A61F0)
DT_FN(002A62D0) DT_FN(002A6AB0) DT_FN(002A6B70)

DT_SUITE(a3_r9) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00296FF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029C700);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029FE70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A3490);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A3730);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A5EE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A61F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A62D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A6AB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A6B70);
    }
}
