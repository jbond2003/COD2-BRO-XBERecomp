// cases for agent 3 round 5 (game functions of 0x1E0000 and above: actor think, shots and grenade reactions, A*
// searches, turrets, vehicles, movers, items, missiles, ragdolls, sight traces, script calls and HUD markers). The ones
// without loops or calls through pointers get generated inputs (dt::Soup); the others get their made-up cases from the
// branch search (autotest.py, which stops a run that hangs).
DT_FN(001E09E0) DT_FN(00207900) DT_FN(0020A2E0) DT_FN(0020CB50) DT_FN(0020E770) DT_FN(0020F860)
DT_FN(0020FE20) DT_FN(002106F0) DT_FN(00210D10) DT_FN(002111A0) DT_FN(00216080) DT_FN(00216F10) DT_FN(002172E0) DT_FN(002176B0) DT_FN(00217A30)
DT_FN(00217E00) DT_FN(00218170) DT_FN(00219390) DT_FN(0021B390) DT_FN(0021BE30) DT_FN(0021C280) DT_FN(0021CEB0) DT_FN(0021E120)
DT_FN(00220500) DT_FN(00226EA0) DT_FN(00228460) DT_FN(00228870) DT_FN(00228BF0) DT_FN(0022A0F0) DT_FN(0022B0D0) DT_FN(0022CEC0) DT_FN(0023FC70)
DT_FN(00249450) DT_FN(002496C0) DT_FN(0024EBF0) DT_FN(00251940) DT_FN(00255220) DT_FN(002583F0) DT_FN(002586F0) DT_FN(0025D230) DT_FN(0025E6E0)
DT_FN(0025F7C0) DT_FN(00261AC0) DT_FN(00262130) DT_FN(00262430) DT_FN(00262E00) DT_FN(002631A0) DT_FN(002635C0) DT_FN(002638B0)
DT_FN(00264B60) DT_FN(002650B0) DT_FN(00267660) DT_FN(00268E60) DT_FN(00269E30) DT_FN(0026E1B0) DT_FN(0026E450) DT_FN(0026E810) DT_FN(0026EAB0)
DT_FN(0026ECF0) DT_FN(0026F890) DT_FN(00270560) DT_FN(00271870) DT_FN(002723C0) DT_FN(00272F20) DT_FN(00288DF0) DT_FN(0029B320) DT_FN(002A2C80)
DT_FN(002B0820) DT_FN(002B9A30) DT_FN(002B9C00) DT_FN(002C05E0) DT_FN(002CABF0) DT_FN(002CEDE0) DT_FN(002D2410) DT_FN(002D7850) DT_FN(002DF3E0)
DT_FN(002E2AC0) DT_FN(002E38A0) DT_FN(002E3F10) DT_FN(002E9840) DT_FN(002E9EF0) DT_FN(002EA190) DT_FN(002EA820) DT_FN(00303600) DT_FN(003063C0)
DT_FN(00307950) DT_FN(0030C9A0) DT_FN(0030E0F0) DT_FN(00323160) DT_FN(003374E0) DT_FN(00339450)


DT_SUITE(a3_r5) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00207900);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0020E770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002106F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00210D10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002111A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0022B0D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0022CEC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00251940);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00255220);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025E6E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00261AC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002638B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00264B60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00267660);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00269E30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0026EAB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0026ECF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0026F890);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00270560);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00271870);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002723C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A2C80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002CABF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002CEDE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002D2410);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002DF3E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002E38A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002E3F10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002E9840);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00303600);
    }
}
