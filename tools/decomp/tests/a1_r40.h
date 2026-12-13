// made-up cases for the functions of agent 1, round 40 (src/decomp/script/prologue_a1_r40.cpp): generated cases (soup
// frames, ecx a pointer into the soup, stand-in answers with zeros among them, so both ways of each test on a
// callee's answer are taken) for every function; the branch search (autotest) adds the key -1 and list-head paths.

DT_FN(00421620) DT_FN(00422A60) DT_FN(00422AA0) DT_FN(00422B20) DT_FN(00422C40) DT_FN(00422CF0) DT_FN(00422D30)
DT_FN(00422D80) DT_FN(00422DC0) DT_FN(00422E10) DT_FN(00422EF0) DT_FN(00422F40) DT_FN(00422F90) DT_FN(00423030)
DT_FN(00423080) DT_FN(0042FCF0) DT_FN(0043FB40) DT_FN(00448F30) DT_FN(00458D40) DT_FN(00458DA0) DT_FN(00458F60)
DT_FN(004590D0) DT_FN(004591E0) DT_FN(00459440) DT_FN(00459540) DT_FN(004597C0) DT_FN(004598E0) DT_FN(004599C0)
DT_FN(00459A70) DT_FN(00459B70) DT_FN(00459DC0) DT_FN(00459E90) DT_FN(0045A070) DT_FN(0045A140) DT_FN(0045BC20)
DT_FN(0045BCD0) DT_FN(0045BEA0) DT_FN(0045BF10) DT_FN(0045CBA0) DT_FN(0045CC20) DT_FN(0045CC80) DT_FN(0045CD00)
DT_FN(0045CD50) DT_FN(0045CFD0) DT_FN(0045D030) DT_FN(0045D1C0) DT_FN(0045D240) DT_FN(0045D2C0) DT_FN(0045D340)
DT_FN(0045D440) DT_FN(0045E150) DT_FN(0045E1B0) DT_FN(0045E210) DT_FN(0045E270) DT_FN(0045E2D0) DT_FN(0045E380)
DT_FN(0045E3E0) DT_FN(0045E580) DT_FN(0045E600) DT_FN(0045E840) DT_FN(0045E8A0) DT_FN(0045E910) DT_FN(0045E970)
DT_FN(0045EAD0) DT_FN(0045EBE0) DT_FN(0045EC50) DT_FN(0045EF10) DT_FN(0045EFB0) DT_FN(0045F050) DT_FN(0045F0A0)
DT_FN(0045F150) DT_FN(0045F1A0) DT_FN(0045F2C0) DT_FN(0045F8B0) DT_FN(0045F930) DT_FN(0045F9B0) DT_FN(0045FA30)
DT_FN(0045FAB0) DT_FN(0045FB30) DT_FN(0045FBB0) DT_FN(0045FC30) DT_FN(0045FCB0) DT_FN(0045FE40) DT_FN(0045FEB0)
DT_FN(0045FF30) DT_FN(0045FFA0) DT_FN(00460020) DT_FN(00460090) DT_FN(00460110) DT_FN(00460180) DT_FN(00460200)
DT_FN(00460270) DT_FN(004602F0) DT_FN(00460D40) DT_FN(00460DB0) DT_FN(00460E20) DT_FN(00460E90) DT_FN(00460F10)
DT_FN(00460F80) DT_FN(00460FD0) DT_FN(00461030) DT_FN(00461080) DT_FN(004611E0) DT_FN(00461AE0) DT_FN(00461B50)
DT_FN(00461BC0) DT_FN(00461C30) DT_FN(00461CB0) DT_FN(00461D30) DT_FN(00461DB0) DT_FN(00461E20) DT_FN(00461E90)
DT_FN(00461F00) DT_FN(00461F70) DT_FN(00461FE0) DT_FN(00462060) DT_FN(004620E0) DT_FN(00462160) DT_FN(004621E0)
DT_FN(00462320) DT_FN(00462390) DT_FN(00462490) DT_FN(00462500) DT_FN(00463100) DT_FN(00463180) DT_FN(00463200)
DT_FN(00463960) DT_FN(00463C70) DT_FN(00464A20) DT_FN(00464A90) DT_FN(00464B00) DT_FN(00464B70) DT_FN(00464C00)
DT_FN(00464C80) DT_FN(00464ED0) DT_FN(00465190) DT_FN(004652A0) DT_FN(00465310) DT_FN(00465720) DT_FN(00465790)
DT_FN(00465830) DT_FN(004658A0)

DT_SUITE(a1_r40) {
    using namespace dt;
    g_rng = 0xA1400040ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 30; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00421620);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422A60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422AA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422B20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422C40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422CF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422D30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422D80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422DC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422E10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422EF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422F40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00422F90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00423030);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00423080);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0042FCF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0043FB40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00448F30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00458D40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00458DA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00458F60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004590D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004591E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00459440);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00459540);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004597C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004598E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004599C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00459A70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00459B70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00459DC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00459E90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045A070);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045A140);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045BC20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045BCD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045BEA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045BF10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045CBA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045CC20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045CC80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045CD00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045CD50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045CFD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045D030);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045D1C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045D240);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045D2C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045D340);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045D440);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045E150);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045E1B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045E210);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045E270);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045E2D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045E380);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045E3E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045E580);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045E600);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045E840);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045E8A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045E910);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045E970);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045EAD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045EBE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045EC50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045EF10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045EFB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045F050);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045F0A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045F150);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045F1A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045F2C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045F8B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045F930);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045F9B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045FA30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045FAB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045FB30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045FBB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045FC30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045FCB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045FE40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045FEB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045FF30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0045FFA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00460020);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00460090);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00460110);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00460180);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00460200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00460270);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004602F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00460D40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00460DB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00460E20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00460E90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00460F10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00460F80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00460FD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461030);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461080);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004611E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461AE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461B50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461BC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461C30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461CB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461D30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461DB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461E20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461E90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461F00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461F70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00461FE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00462060);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004620E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00462160);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004621E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00462320);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00462390);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00462490);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00462500);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00463100);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00463180);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00463200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00463960);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00463C70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00464A20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00464A90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00464B00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00464B70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00464C00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00464C80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00464ED0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00465190);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004652A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00465310);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00465720);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00465790);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00465830);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 004658A0);
    }
    // the search's case 12 of 0x45FE40 (ecx a raw word, its +0x14 out in unmapped guest space), run against the original
    Reset(), Frame(c, live, {0x10000, 0x50100}), c.ecx = 0xF149F2CAu, DT_CASE(c, base, 0045FE40);
    Reset(), Frame(c, live, {0x10000, 0x50100}), c.ecx = 0xF149F2CAu, DT_CASE(c, base, 0045EBE0);
}
