// cases for agent 3 round 7 (game functions of 0x209000-0x373400 (Live and voice, streaming and file system, loading screens, menus, actors, doors, ragdolls, renderer and client init)). The functions without loops or calls through pointers get generated inputs
// (dt::Soup); the others get their made-up cases from the branch search (autotest.py, which stops a run that hangs).
DT_FN(002094E0) DT_FN(0021DBD0) DT_FN(00220DE0) DT_FN(00220FD0) DT_FN(00221450) DT_FN(002219E0) DT_FN(00221CF0) DT_FN(00221DB0) DT_FN(00221F30)
DT_FN(002220E0) DT_FN(00223380) DT_FN(002248B0) DT_FN(00225250) DT_FN(00225480) DT_FN(00231860) DT_FN(002372E0) DT_FN(0023D8A0) DT_FN(002481D0)
DT_FN(00248460) DT_FN(0024C6F0) DT_FN(0024D8B0) DT_FN(00269450) DT_FN(0028C490) DT_FN(00291380) DT_FN(00292CB0) DT_FN(00292D10) DT_FN(00292D70)
DT_FN(0029AAC0) DT_FN(0029C620) DT_FN(0029E8D0) DT_FN(002A9D70) DT_FN(002AF280) DT_FN(002B5390) DT_FN(002B8D40) DT_FN(002C0C50) DT_FN(002CE830)
DT_FN(002D8960) DT_FN(002E0440) DT_FN(002F1D90) DT_FN(002F2DB0) DT_FN(002FEFA0) DT_FN(0030B960) DT_FN(0030C300) DT_FN(0030F210) DT_FN(00310F70)
DT_FN(003123C0) DT_FN(00313900) DT_FN(00315440) DT_FN(00316320) DT_FN(003330F0) DT_FN(00337050) DT_FN(0033A490) DT_FN(00373380)

DT_SUITE(a3_n7) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002094E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0021DBD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00221450);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00225480);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0024D8B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00269450);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028C490);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002A9D70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002B5390);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0030F210);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 003123C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00373380);
    }
}
