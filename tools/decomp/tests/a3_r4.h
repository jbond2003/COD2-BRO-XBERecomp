// cases for agent 3 round 4 (game functions of 0x1E0000 and above: actor paths and states, turrets, weapon fire,
// ragdoll capsules, the view weapon, menus and sliders). The ones without loops or calls through pointers get generated
// inputs (dt::Soup); the others get their made-up cases from the branch search (autotest.py, which stops a run that
// hangs).
DT_FN(00204100) DT_FN(00204390) DT_FN(00204640) DT_FN(00204A60) DT_FN(00205450) DT_FN(0020A730) DT_FN(0020BE80)
DT_FN(0020F4F0) DT_FN(002115B0) DT_FN(00211DB0) DT_FN(00212450) DT_FN(00219C40) DT_FN(0021AF20) DT_FN(0021B8B0) DT_FN(0021C5C0)
DT_FN(0021E4B0) DT_FN(0021E860) DT_FN(00226550) DT_FN(002279C0) DT_FN(00229D20) DT_FN(00229F00) DT_FN(0022D230)
DT_FN(0023EC30) DT_FN(00241860) DT_FN(00241B40) DT_FN(0024D940) DT_FN(0024FB10) DT_FN(002529C0) DT_FN(00254A10)
DT_FN(00254BD0) DT_FN(0025C3D0) DT_FN(0025CCD0) DT_FN(0025D520) DT_FN(0025D7D0) DT_FN(0025D960) DT_FN(00265A40) DT_FN(002664A0)
DT_FN(00267AC0) DT_FN(00267C30) DT_FN(0026D480) DT_FN(0026FB00) DT_FN(00270DF0) DT_FN(00283120)
DT_FN(00289540) DT_FN(002A3570) DT_FN(002B0E80) DT_FN(002C1E00) DT_FN(002C7F00) DT_FN(002DF740) DT_FN(002E4280) DT_FN(002E84D0)
DT_FN(002E8EF0) DT_FN(00304150) DT_FN(003045F0) DT_FN(00307720) DT_FN(00310820) DT_FN(00311F90) DT_FN(00313F20) DT_FN(00314CE0)
DT_FN(00314F40) DT_FN(00315080) DT_FN(00318840) DT_FN(0031DB10) DT_FN(0031E810) DT_FN(0031E9D0) DT_FN(0031EE10)
DT_FN(0032B420) DT_FN(00332B90) DT_FN(00337B70) DT_FN(00372EF0)

DT_SUITE(a3_r4) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00204100);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00204A60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00205450);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0020A730);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0020F4F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00212450);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00219C40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021AF20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00226550);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002279C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00229D20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0024FB10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002529C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00254A10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00254BD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025C3D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00265A40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002664A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00267AC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00267C30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0026FB00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00270DF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00289540);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A3570);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002E4280);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00304150);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 003045F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00307720);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00372EF0);
    }
}
