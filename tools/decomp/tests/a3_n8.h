// cases for agent 3 round 8 (game, client, Live, stream, front end and file functions). The functions without loops or calls through pointers get generated inputs
// (dt::Soup); the others get their made-up cases from the branch search (autotest.py, which stops a run that hangs).
DT_FN(00203E60) DT_FN(00205CB0) DT_FN(00220E60) DT_FN(002217D0) DT_FN(002228E0) DT_FN(00222C20) DT_FN(00222DF0) DT_FN(002233B0) DT_FN(002235E0)
DT_FN(00223730) DT_FN(00224A50) DT_FN(0024B530) DT_FN(0024F860) DT_FN(002500A0) DT_FN(00253A10) DT_FN(0028CBD0) DT_FN(00296200) DT_FN(00297AF0)
DT_FN(0029D500) DT_FN(0029E2D0) DT_FN(002A1B30) DT_FN(002A3370) DT_FN(002AB7C0) DT_FN(002AD9D0) DT_FN(002B9470) DT_FN(002BDA60) DT_FN(002C5A00)
DT_FN(002CA360) DT_FN(002CDF00) DT_FN(002CE8F0) DT_FN(002D8850) DT_FN(002F08E0) DT_FN(0030EA00) DT_FN(00312BD0) DT_FN(00313240) DT_FN(003134E0)
DT_FN(00313790) DT_FN(00315F00) DT_FN(00338610) DT_FN(00338F50) DT_FN(0033A530)

DT_SUITE(a3_n8) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00203E60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00205CB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00224A50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002500A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028CBD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029D500);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A1B30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002AD9D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0030EA00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0033A530);
    }
}
