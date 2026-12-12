// cases for agent 3 round 9 (actor, Live, stream, client, server, localization and front end functions). The functions without loops or calls through pointers get generated inputs
// (dt::Soup); the others get their made-up cases from the branch search (autotest.py, which stops a run that hangs).
DT_FN(002092A0) DT_FN(00214910) DT_FN(00218890) DT_FN(0021AA80) DT_FN(00220270) DT_FN(00220B10) DT_FN(00222AA0) DT_FN(00223140) DT_FN(00223260)
DT_FN(00223480) DT_FN(00223800) DT_FN(00228EE0) DT_FN(0022D410) DT_FN(00238570) DT_FN(0023A1B0) DT_FN(0023FAB0) DT_FN(00241D00) DT_FN(0024CE90)
DT_FN(00266D70) DT_FN(00268770) DT_FN(002697C0) DT_FN(00269A30) DT_FN(00273D70) DT_FN(00286BC0) DT_FN(0028B7C0) DT_FN(0028F1A0) DT_FN(0028F2F0)
DT_FN(002909D0) DT_FN(00290C00) DT_FN(00291960) DT_FN(002920C0) DT_FN(00299AF0) DT_FN(0029E700) DT_FN(002B3580) DT_FN(002B37E0) DT_FN(002B68F0)
DT_FN(002B8DC0) DT_FN(002C4110) DT_FN(002C75F0) DT_FN(002C9FE0) DT_FN(002CA430) DT_FN(002CAE20) DT_FN(002E4800) DT_FN(002F0750) DT_FN(002F2B80)
DT_FN(002F2F50) DT_FN(0031AF60) DT_FN(0031BC50) DT_FN(0031BF70) DT_FN(0031FF30) DT_FN(00334CA0) DT_FN(0033A2A0) DT_FN(0033AA20)

DT_SUITE(a3_n9) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002092A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00214910);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00218890);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021AA80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00220270);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00228EE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00238570);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0024CE90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00268770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002697C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00269A30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00273D70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002B3580);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002B68F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002CAE20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002F2F50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0031BC50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0031BF70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00334CA0);
    }
}
