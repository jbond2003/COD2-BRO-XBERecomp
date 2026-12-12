// cases for agent 3 round 10 (actor, vehicle, mover, cgame, file system, stream, input and front end functions). The functions without loops or calls through pointers get generated inputs
// (dt::Soup); the others get their made-up cases from the branch search (autotest.py, which stops a run that hangs).
DT_FN(002072D0) DT_FN(00212200) DT_FN(00216AE0) DT_FN(0021CCA0) DT_FN(0021D6E0) DT_FN(0021D8B0) DT_FN(0021DC80) DT_FN(0021ED00) DT_FN(0021F1C0)
DT_FN(00220870) DT_FN(002214B0) DT_FN(00221A80) DT_FN(00223BF0) DT_FN(0022FB70) DT_FN(00230930) DT_FN(002345A0) DT_FN(0023C4E0) DT_FN(0023EE60)
DT_FN(00240750) DT_FN(00240930) DT_FN(002476B0) DT_FN(00251C10) DT_FN(00252530) DT_FN(00253500) DT_FN(00257DE0) DT_FN(0025A960) DT_FN(0025B0A0)
DT_FN(0025CA60) DT_FN(0025DAF0) DT_FN(0025E000) DT_FN(0025F310) DT_FN(00260810) DT_FN(00262740) DT_FN(00263C00) DT_FN(00265630) DT_FN(00268350)
DT_FN(002691A0) DT_FN(0026D0D0) DT_FN(00270990) DT_FN(00271300) DT_FN(00271590) DT_FN(002761B0) DT_FN(0027D450) DT_FN(0027E630) DT_FN(002800A0)
DT_FN(00280ED0) DT_FN(002840E0) DT_FN(00288850) DT_FN(0028B340) DT_FN(0028D5E0) DT_FN(0028EF90) DT_FN(00291610) DT_FN(00291B00) DT_FN(00292C20)
DT_FN(002963F0) DT_FN(00297B90) DT_FN(00298810) DT_FN(0029A8B0) DT_FN(0029C030) DT_FN(0029CB60) DT_FN(0029EA80) DT_FN(0029FF50) DT_FN(002A1C50)
DT_FN(002A1FD0) DT_FN(002A40F0) DT_FN(002A46D0) DT_FN(002A4BC0) DT_FN(002A6E00) DT_FN(002A70C0) DT_FN(002AC200) DT_FN(002B2880) DT_FN(002B6430)
DT_FN(002B7200) DT_FN(002B89F0) DT_FN(002BD520) DT_FN(002BDF10) DT_FN(002BE8F0) DT_FN(002C9DE0) DT_FN(002CD750) DT_FN(002D0080) DT_FN(002D03C0)
DT_FN(002D6800) DT_FN(002D8A90) DT_FN(002D9970) DT_FN(002E23B0) DT_FN(002E8BE0) DT_FN(002FE3B0) DT_FN(00306740) DT_FN(0030EC70) DT_FN(003180A0)
DT_FN(0031A020) DT_FN(0031A490) DT_FN(0031C870) DT_FN(0031F050) DT_FN(0031F920) DT_FN(00324740) DT_FN(00324AB0) DT_FN(00330350) DT_FN(00331680)
DT_FN(003319E0) DT_FN(00332030) DT_FN(00333860) DT_FN(003341E0) DT_FN(003367A0) DT_FN(003370D0) DT_FN(0033A130) DT_FN(0033A750)

DT_SUITE(a3_n10) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002072D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00212200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021D6E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0022FB70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002345A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025A960);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025B0A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025CA60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025DAF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00260810);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00263C00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00265630);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0026D0D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002761B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00280ED0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002840E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00288850);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029FF50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A46D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002BD520);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002D6800);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002E23B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0031A020);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0031A490);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0031C870);
    }
}
