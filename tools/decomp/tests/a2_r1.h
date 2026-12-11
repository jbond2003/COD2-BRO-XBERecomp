// made-up cases for the functions of a2 round 1 (src/decomp/script/g_script.cpp, "a2 round 1"): generated cases
// (dt::Soup) for each, with the script import slots the functions call through (0x922150...) pointed at the
// stand-in of 0x11D640, whose log keeps what is passed; hand cases for the note hash of the melee handler and the
// int compares with equal values.

DT_FN(001814C0) DT_FN(001816B0) DT_FN(001816C0) DT_FN(001816D0) DT_FN(001816F0) DT_FN(001819B0) DT_FN(00181B00)
DT_FN(00181C70) DT_FN(00181CE0) DT_FN(00182060) DT_FN(00182070) DT_FN(00182080) DT_FN(001820F0) DT_FN(00182480)
DT_FN(00182650) DT_FN(001827D0) DT_FN(00182800) DT_FN(001828A0) DT_FN(00182930) DT_FN(00182940) DT_FN(00183160)
DT_FN(00183280) DT_FN(00183490) DT_FN(001836A0) DT_FN(001836C0) DT_FN(001836F0) DT_FN(00183700) DT_FN(00183730)
DT_FN(00183740) DT_FN(00183780) DT_FN(001837E0) DT_FN(00183800) DT_FN(001838B0) DT_FN(001838E0) DT_FN(001838F0)
DT_FN(00183900) DT_FN(00183910) DT_FN(00183920) DT_FN(00183A70) DT_FN(00183AA0) DT_FN(00183BF0) DT_FN(00183C00)
DT_FN(00183C10) DT_FN(00183CD0) DT_FN(00183DA0) DT_FN(00183E90) DT_FN(00183F40) DT_FN(00184080) DT_FN(00184090)
DT_FN(00184220) DT_FN(00184450) DT_FN(00184460) DT_FN(00184470) DT_FN(00184480) DT_FN(00184490) DT_FN(00184B20)
DT_FN(00184B70) DT_FN(00184B80) DT_FN(00184C10) DT_FN(00184C20) DT_FN(00184C40) DT_FN(00184C50) DT_FN(0018B130)
DT_FN(0018B150) DT_FN(0018B170) DT_FN(0018B180) DT_FN(0018B1E0) DT_FN(0018B2C0) DT_FN(0018B2E0) DT_FN(0018B300)
DT_FN(0018B360) DT_FN(0018B380) DT_FN(0018B3E0) DT_FN(0018B440) DT_FN(0018B460) DT_FN(0018B590) DT_FN(0018B5F0)
DT_FN(0018B610) DT_FN(0018B630) DT_FN(0018B670) DT_FN(0018B6D0) DT_FN(0018B730) DT_FN(0018B750) DT_FN(0018B7B0)
DT_FN(0018B7D0) DT_FN(0018B8D0) DT_FN(0018B8F0) DT_FN(0018B910) DT_FN(0018B930) DT_FN(0018C090) DT_FN(0018C180)
DT_FN(0018D9A0) DT_FN(0018DA00) DT_FN(0018E050) DT_FN(0018E070) DT_FN(001A0D20) DT_FN(001A53C0) DT_FN(001BA580)
DT_FN(001C3B80) DT_FN(001CEDF0) DT_FN(001CEE10)

DT_SUITE(a2_r1) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    const uint32_t kSeq = 0x0011D640;
    const uint32_t imports[] = {0x00922E00, 0x009222DC, 0x00922540, 0x0092230C, 0x00922308, 0x009225D8, 0x009221A4,
                                0x00922968, 0x00922AD0, 0x00922AC8, 0x00922960, 0x00922980, 0x00922B00, 0x00922B08,
                                0x009226A0};
    for (uint32_t s : imports) W32(s, kSeq);
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001814C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001816B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001816C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001816D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001816F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001819B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181B00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181C70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181CE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182060);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182070);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182080);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001820F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182480);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182650);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001827D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182800);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001828A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182930);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182940);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183160);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183280);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183490);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001836A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001836C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001836F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183700);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183730);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183740);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183780);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001837E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183800);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001838B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001838E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001838F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183900);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183910);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183920);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183A70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183AA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183BF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183C00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183C10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183CD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183DA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183E90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183F40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184080);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184090);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184220);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184450);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184460);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184470);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184480);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184490);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184B20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184B70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184B80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184C10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184C20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184C40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184C50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B130);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B150);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B170);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B180);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B1E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B2C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B2E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B300);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B360);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B380);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B3E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B440);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B460);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B590);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B5F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B610);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B630);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B670);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B6D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B730);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B750);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B7B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B7D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B8D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B8F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B910);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B930);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C090);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C180);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018D9A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018DA00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018E050);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018E070);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A0D20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A53C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BA580);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C3B80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001CEDF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001CEE10);
        // BroScr_MeleeNoteTrackHandler: the note the melee hash or not
        Soup(), SoupFrame(c, live), W32(c.esp + 8, Pick({0x06E33CC5u, 0x06E33CC5u, Rand()})),
            DT_CASE(c, base, 0018DA00);
        // BroScr_CompareIntEqual / NotEqual: the int at a equal to b or not
        for (int e = 0; e < 2; e++) {
            Soup(), SoupFrame(c, live);
            const uint32_t a = Buf(4);
            W32(c.esp + 4, Buf(4)), W32(c.esp + 8, a), W32(c.esp + 0xC, Pick({R32(a), R32(a), Rand()}));
            if (e == 0) DT_CASE(c, base, 0018E050);
            else DT_CASE(c, base, 0018E070);
        }
    }
}
