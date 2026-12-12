// made-up cases for a2 round 13: generated cases (dt::Soup) for each function, the script interface slots they call
// through pointed at the stand-in of 0x11D640 (its log keeps what is passed), each case cut off at a random stand-in
// call (dt::g_end_after), so a loop that ends only when its script thread is killed ends there.

 DT_FN(00093B90) DT_FN(0011F240) DT_FN(0011FDF0) DT_FN(0011FEB0) DT_FN(00120030) DT_FN(001205B0) DT_FN(00120860)
DT_FN(00120E70) DT_FN(00121630) DT_FN(001218A0) DT_FN(00121A00) DT_FN(00122240) DT_FN(00122540) DT_FN(001227D0)
DT_FN(00122EB0) DT_FN(00123250) DT_FN(001235F0) DT_FN(00123670) DT_FN(00123900) DT_FN(001266F0) DT_FN(00127E30)
DT_FN(00127E90) DT_FN(001281C0) DT_FN(001283D0) DT_FN(001287E0) DT_FN(00128F30) DT_FN(00128F90) DT_FN(0012F8B0)
DT_FN(001315B0) DT_FN(00131720) DT_FN(00131C30) DT_FN(00131D70) DT_FN(00132280) DT_FN(001336E0) DT_FN(00134150)
DT_FN(00134540) DT_FN(001349D0) DT_FN(00134A30) DT_FN(00134A90) DT_FN(00134CB0) DT_FN(001356F0) DT_FN(00135E10)
DT_FN(00137C50) DT_FN(0013A250) DT_FN(0013A680) DT_FN(0013A830) DT_FN(0013A8F0) DT_FN(0013AAA0) DT_FN(0013B400)
DT_FN(0013CF40) DT_FN(0013D270) DT_FN(0013D580) DT_FN(0013D9A0) DT_FN(0013EB00) DT_FN(0013F820) DT_FN(00143B40)
DT_FN(00145080) DT_FN(00147CF0) DT_FN(0014A910) DT_FN(0014A9C0) DT_FN(0014BAC0) DT_FN(0014BDF0) DT_FN(0014CE80)
DT_FN(00150180) DT_FN(001508D0) DT_FN(00151CD0) DT_FN(00153210) DT_FN(00156AC0) DT_FN(0015B990) DT_FN(0015BD20)
DT_FN(0015BDE0) DT_FN(0015CEE0) DT_FN(0015E4C0) DT_FN(0015FF60)

DT_SUITE(a2_r13) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    const uint32_t imports[] = {
        0x0092216C, 0x00922188, 0x0092219C, 0x009221A0, 0x009221A4, 0x009221C4, 0x009221CC, 0x009221DC, 0x009221E0,
        0x009221FC, 0x00922210, 0x00922214, 0x00922220, 0x0092222C, 0x00922230, 0x00922234, 0x00922244, 0x00922260,
        0x00922268, 0x00922280, 0x00922284, 0x00922290, 0x009222A4, 0x009222C0, 0x009222D0, 0x009222F0, 0x009223A0,
        0x009223C4, 0x009223C8, 0x009223D4, 0x009223D8, 0x00922428, 0x00922444, 0x00922454, 0x0092248C, 0x009224C0,
        0x009224C8, 0x009224D8, 0x0092250C, 0x00922540, 0x00922548, 0x00922558, 0x00922564, 0x00922568, 0x00922580,
        0x00922584, 0x00922590, 0x009225D8, 0x009225F0, 0x0092261C, 0x00922620, 0x00922748, 0x009227A8, 0x009227AC,
        0x009227FC, 0x00922800, 0x00922844, 0x00922890, 0x00922894, 0x009228A8, 0x009228D4, 0x009228EC, 0x0092291C,
        0x00922928, 0x00922A48, 0x00922A50, 0x00922A58, 0x00922A60, 0x00922A78, 0x00922B20, 0x00922B24, 0x00922B38,
        0x00922B88, 0x00922B8C, 0x00922B90, 0x00922B94, 0x00922BA0};
    for (uint32_t s : imports) W32(s, 0x0011D640);
    // a case: the soup, a frame on it, the stand-in call that ends the run (a quarter the 38th, the last
    // the log counts: every loop of stand-in calls ends)
    const auto Setup = [&](X86Context& c) {
        Soup();
        SoupFrame(c, live);
        g_end_after = Rand() % 4 ? 1 + Rand() % 38 : 38;
    };
    for (int k = 0; k < 60; k++) {
        Setup(c), DT_CASE(c, base, 00093B90);
        Setup(c), DT_CASE(c, base, 0011F240);
        Setup(c), DT_CASE(c, base, 0011FDF0);
        Setup(c), DT_CASE(c, base, 0011FEB0);
        Setup(c), DT_CASE(c, base, 00120030);
        Setup(c), DT_CASE(c, base, 001205B0);
        Setup(c), DT_CASE(c, base, 00120860);
        Setup(c), DT_CASE(c, base, 00120E70);
        Setup(c), DT_CASE(c, base, 00121630);
        Setup(c), DT_CASE(c, base, 001218A0);
        Setup(c), DT_CASE(c, base, 00121A00);
        Setup(c), DT_CASE(c, base, 00122240);
        Setup(c), DT_CASE(c, base, 00122540);
        Setup(c), DT_CASE(c, base, 001227D0);
        Setup(c), DT_CASE(c, base, 00122EB0);
        Setup(c), DT_CASE(c, base, 00123250);
        Setup(c), DT_CASE(c, base, 001235F0);
        Setup(c), DT_CASE(c, base, 00123670);
        Setup(c), DT_CASE(c, base, 00123900);
        Setup(c), DT_CASE(c, base, 001266F0);
        Setup(c), DT_CASE(c, base, 00127E30);
        Setup(c), DT_CASE(c, base, 00127E90);
        Setup(c), DT_CASE(c, base, 001281C0);
        Setup(c), DT_CASE(c, base, 001283D0);
        Setup(c), DT_CASE(c, base, 001287E0);
        Setup(c), DT_CASE(c, base, 00128F30);
        Setup(c), DT_CASE(c, base, 00128F90);
        Setup(c), DT_CASE(c, base, 0012F8B0);
        Setup(c), DT_CASE(c, base, 001315B0);
        Setup(c), DT_CASE(c, base, 00131720);
        Setup(c), DT_CASE(c, base, 00131C30);
        Setup(c), DT_CASE(c, base, 00131D70);
        Setup(c), DT_CASE(c, base, 00132280);
        Setup(c), DT_CASE(c, base, 001336E0);
        Setup(c), DT_CASE(c, base, 00134150);
        Setup(c), DT_CASE(c, base, 00134540);
        Setup(c), DT_CASE(c, base, 001349D0);
        Setup(c), DT_CASE(c, base, 00134A30);
        Setup(c), DT_CASE(c, base, 00134A90);
        Setup(c), DT_CASE(c, base, 00134CB0);
        Setup(c), DT_CASE(c, base, 001356F0);
        Setup(c), DT_CASE(c, base, 00135E10);
        Setup(c), DT_CASE(c, base, 00137C50);
        Setup(c), DT_CASE(c, base, 0013A250);
        Setup(c), DT_CASE(c, base, 0013A680);
        Setup(c), DT_CASE(c, base, 0013A830);
        Setup(c), DT_CASE(c, base, 0013A8F0);
        Setup(c), DT_CASE(c, base, 0013AAA0);
        Setup(c), DT_CASE(c, base, 0013B400);
        Setup(c), DT_CASE(c, base, 0013CF40);
        Setup(c), DT_CASE(c, base, 0013D270);
        Setup(c), DT_CASE(c, base, 0013D580);
        Setup(c), DT_CASE(c, base, 0013D9A0);
        Setup(c), DT_CASE(c, base, 0013EB00);
        Setup(c), DT_CASE(c, base, 0013F820);
        Setup(c), DT_CASE(c, base, 00143B40);
        Setup(c), DT_CASE(c, base, 00145080);
        Setup(c), DT_CASE(c, base, 00147CF0);
        Setup(c), DT_CASE(c, base, 0014A910);
        Setup(c), DT_CASE(c, base, 0014A9C0);
        Setup(c), DT_CASE(c, base, 0014BAC0);
        Setup(c), DT_CASE(c, base, 0014BDF0);
        Setup(c), DT_CASE(c, base, 0014CE80);
        Setup(c), DT_CASE(c, base, 00150180);
        Setup(c), DT_CASE(c, base, 001508D0);
        Setup(c), DT_CASE(c, base, 00151CD0);
        Setup(c), DT_CASE(c, base, 00153210);
        Setup(c), DT_CASE(c, base, 00156AC0);
        Setup(c), DT_CASE(c, base, 0015B990);
        Setup(c), DT_CASE(c, base, 0015BD20);
        Setup(c), DT_CASE(c, base, 0015BDE0);
        Setup(c), DT_CASE(c, base, 0015CEE0);
        Setup(c), DT_CASE(c, base, 0015E4C0);
        Setup(c), DT_CASE(c, base, 0015FF60);
    }
}
