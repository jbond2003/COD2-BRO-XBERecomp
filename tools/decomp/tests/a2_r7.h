// made-up cases for a2 round 7 (src/decomp/script/g_script.cpp, "a2 round 7"): generated cases (dt::Soup) for each,
// with the script import slots the functions call through pointed at the stand-in of 0x11D640 (its log keeps what is
// passed, g_seq gives results); hand cases where the generated ones miss a branch on an import's result (the actor
// table at [0x922efc], the level object at [0x922ef8] and the per-team string compares).

DT_FN(0019E1A0) DT_FN(001AC2C0) DT_FN(001AC360) DT_FN(0019BAB0) DT_FN(001B6DC0) DT_FN(001B6E70) DT_FN(001A2450)
DT_FN(00180020) DT_FN(00180890) DT_FN(00180950) DT_FN(001810A0) DT_FN(0019B0D0) DT_FN(0019B6B0) DT_FN(001823A0)
DT_FN(001834A0) DT_FN(0019A500) DT_FN(00181E30) DT_FN(00182100) DT_FN(001AD330) DT_FN(001B6F20) DT_FN(0018C320)
DT_FN(00182DA0) DT_FN(00182E90) DT_FN(00182F80) DT_FN(00183070) DT_FN(001A6A40) DT_FN(00191860) DT_FN(001921A0)
DT_FN(00193940) DT_FN(00196540) DT_FN(001973B0) DT_FN(001D4970) DT_FN(00181F70) DT_FN(0018BAB0) DT_FN(0019BEC0)
DT_FN(001C1770) DT_FN(001A94C0) DT_FN(001C37A0) DT_FN(001DCD30) DT_FN(00199120) DT_FN(00199200) DT_FN(0019B760)
DT_FN(00181CF0) DT_FN(001A2840) DT_FN(001C3CA0) DT_FN(0018CC90) DT_FN(001C3B90) DT_FN(0018CB20) DT_FN(0018D370)
DT_FN(0018D4F0) DT_FN(001C0030) DT_FN(001BAC80) DT_FN(001DBB90) DT_FN(00182950) DT_FN(00182A60) DT_FN(00182B80)
DT_FN(00182C90) DT_FN(00184230) DT_FN(00183DB0) DT_FN(001A3C90) DT_FN(001DD750) DT_FN(0018C990) DT_FN(001B8B50)
DT_FN(001A1510) DT_FN(001B3360) DT_FN(0018C800) DT_FN(0018D050) DT_FN(0018D1E0) DT_FN(001C24E0) DT_FN(001BFD80)
DT_FN(001C28D0) DT_FN(001DBA80) DT_FN(0019B440) DT_FN(001A5830) DT_FN(001C7AD0) DT_FN(001AD910) DT_FN(001B7060)
DT_FN(0019A400) DT_FN(0019B830) DT_FN(001A19A0) DT_FN(001C30E0) DT_FN(001DE980) DT_FN(00199A20) DT_FN(001B7230)
DT_FN(001C98D0) DT_FN(0019C6C0) DT_FN(001C5F20) DT_FN(001DD3C0) DT_FN(0018C190) DT_FN(001AED40) DT_FN(001BFC50)
DT_FN(001C27A0) DT_FN(001AD1F0) DT_FN(0019BD80) DT_FN(001A07D0) DT_FN(001A2930) DT_FN(0019B540) DT_FN(0019AEF0)
DT_FN(001D5E30) DT_FN(001A2AF0) DT_FN(001C3D80) DT_FN(001C38C0) DT_FN(001C3A20) DT_FN(001DCA00) DT_FN(001C9210)
DT_FN(001CEFA0) DT_FN(001C8AD0) DT_FN(001C41B0) DT_FN(001C8C40) DT_FN(001D70F0) DT_FN(001A0B80) DT_FN(001B2ED0)
DT_FN(001C8F50) DT_FN(0019A200) DT_FN(0019D820) DT_FN(001BA590) DT_FN(001C76A0) DT_FN(001A2510) DT_FN(001B2C80)
DT_FN(0019CFC0) DT_FN(0019F390) DT_FN(0019F770) DT_FN(001A05F0) DT_FN(0019CA70) DT_FN(0019F550) DT_FN(001C8DB0)
DT_FN(001A2260) DT_FN(001C8920) DT_FN(001C4360) DT_FN(001D74B0) DT_FN(001C3200) DT_FN(0019B190) DT_FN(001B9770)
DT_FN(001B7C70) DT_FN(0019CC40) DT_FN(001AEE80) DT_FN(001BA730) DT_FN(001B2150)

DT_SUITE(a2_r7) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    Keep important(0x009236DC, 4);
    const uint32_t kSeq = 0x0011D640;
    const uint32_t imports[] = {
        0x0092216C, 0x00922188, 0x009221A4, 0x009221AC, 0x009221BC, 0x009221C0, 0x009221CC, 0x009221DC, 0x00922210,
        0x00922214, 0x00922220, 0x0092222C, 0x00922230, 0x00922268, 0x009222DC, 0x009222E4, 0x009222F0, 0x00922310,
        0x00922314, 0x009223A0, 0x009223C4, 0x009223D0, 0x009223D4, 0x00922408, 0x00922428, 0x00922438, 0x009224F4,
        0x009224FC, 0x00922524, 0x00922540, 0x00922548, 0x00922564, 0x00922574, 0x009225B8, 0x009225C8, 0x009225CC,
        0x009225D4, 0x009225D8, 0x009225DC, 0x009225E4, 0x009225F0, 0x009225F4, 0x00922600, 0x00922638, 0x0092263C,
        0x00922684, 0x00922688, 0x00922690, 0x009226B0, 0x009226B4, 0x009226B8, 0x009226BC, 0x009226CC, 0x009226E8,
        0x009226EC, 0x009226F0, 0x009226F4, 0x009226F8, 0x009226FC, 0x00922700, 0x00922704, 0x00922714, 0x00922724,
        0x00922728, 0x00922730, 0x00922738, 0x00922740, 0x00922744, 0x0092274C, 0x00922784, 0x009227B4, 0x009227BC,
        0x009227C0, 0x00922928, 0x00922A28, 0x00922AB8, 0x00922B20, 0x00922B24, 0x00922B30, 0x00922B54, 0x00922BA0,
        0x00922BA4, 0x00922CE8, 0x00922D0C, 0x00922D24, 0x00922D2C, 0x00922D30, 0x00922D34, 0x00922D38, 0x00922D80,
        0x00922D84, 0x00922D90, 0x00922DC0, 0x00922DC4, 0x00922DE0, 0x00922DE8, 0x00922DF0, 0x00922DF4, 0x00922E00};
    for (uint32_t s : imports) W32(s, kSeq);
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019E1A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001AC2C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001AC360);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019BAB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B6DC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B6E70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A2450);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00180020);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00180890);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00180950);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001810A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019B0D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019B6B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001823A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001834A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019A500);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181E30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182100);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001AD330);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B6F20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C320);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182DA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182E90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182F80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183070);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A6A40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00191860);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001921A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00193940);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00196540);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001973B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001D4970);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181F70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018BAB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019BEC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C1770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A94C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C37A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DCD30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00199120);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00199200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019B760);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181CF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A2840);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C3CA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018CC90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C3B90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018CB20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018D370);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018D4F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C0030);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BAC80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DBB90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182950);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182A60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182B80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182C90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184230);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183DB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A3C90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DD750);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8B50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A1510);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B3360);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C800);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018D050);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018D1E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C24E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BFD80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C28D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DBA80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019B440);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A5830);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C7AD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001AD910);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B7060);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019A400);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019B830);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A19A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C30E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DE980);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00199A20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B7230);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C98D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019C6C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C5F20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DD3C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C190);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001AED40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BFC50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C27A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001AD1F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019BD80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A07D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A2930);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019B540);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019AEF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001D5E30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A2AF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C3D80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C38C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C3A20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DCA00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C9210);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001CEFA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C8AD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C41B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C8C40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001D70F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A0B80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B2ED0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C8F50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019A200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019D820);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BA590);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C76A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A2510);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B2C80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019CFC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019F390);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019F770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A05F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019CA70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019F550);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C8DB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A2260);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C8920);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C4360);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001D74B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C3200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019B190);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B9770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B7C70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019CC40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001AEE80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001BA730);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B2150);
    }
}
