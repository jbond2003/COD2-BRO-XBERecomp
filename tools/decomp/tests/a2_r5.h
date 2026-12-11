// made-up cases for a2 round 5 (src/decomp/script/g_script.cpp, "a2 round 5"): generated cases (dt::Soup) for each,
// with the script import slots the functions call through pointed at the stand-in of 0x11D640 (its log keeps what is
// passed, g_seq gives results); hand cases for the waits on a time that is positive, 0, negative or a NaN, the anim
// set flags (0x9233e4 and 0x922f00) and the handle tests with 0 and -1.

DT_FN(001814E0) DT_FN(00181560) DT_FN(00181670) DT_FN(00181960) DT_FN(00181A90) DT_FN(00181B70) DT_FN(00181C90)
DT_FN(00181DF0) DT_FN(00182490) DT_FN(00182700) DT_FN(001828D0) DT_FN(00183290) DT_FN(001832D0) DT_FN(00183790)
DT_FN(00183860) DT_FN(00183AD0) DT_FN(00183CE0) DT_FN(00183D10) DT_FN(00183D40) DT_FN(00183D70) DT_FN(00183EF0)
DT_FN(00184020) DT_FN(00184050) DT_FN(00184120) DT_FN(00184160) DT_FN(001841A0) DT_FN(001841E0) DT_FN(00184B30)
DT_FN(0018B1A0) DT_FN(0018B200) DT_FN(0018B240) DT_FN(0018B280) DT_FN(0018B320) DT_FN(0018B3A0) DT_FN(0018B400)
DT_FN(0018B480) DT_FN(0018B4C0) DT_FN(0018B500) DT_FN(0018B560) DT_FN(0018B5B0) DT_FN(0018B690) DT_FN(0018B6F0)
DT_FN(0018B770) DT_FN(0018B7F0) DT_FN(0018B830) DT_FN(0018B870) DT_FN(0018B8A0) DT_FN(0018B950) DT_FN(0018B990)
DT_FN(0018B9D0) DT_FN(0018C130) DT_FN(0018C650) DT_FN(0018CFE0) DT_FN(0018D930) DT_FN(0018DB30) DT_FN(0018DB80)
DT_FN(0018DEF0) DT_FN(0018E640) DT_FN(0018EBD0) DT_FN(0018F600) DT_FN(00198A40) DT_FN(00198AD0) DT_FN(00198B10)
DT_FN(00198B60) DT_FN(00198C40) DT_FN(00198C90) DT_FN(00198CE0) DT_FN(00198D30) DT_FN(00198D80) DT_FN(00198DC0)
DT_FN(00198E10) DT_FN(00198E60) DT_FN(00198EB0) DT_FN(00198F50) DT_FN(00198FA0) DT_FN(00198FF0) DT_FN(0019F090)
DT_FN(001A0E60) DT_FN(001A1240) DT_FN(001A14D0) DT_FN(001A2710) DT_FN(001A2740) DT_FN(001A2770) DT_FN(001A27A0)
DT_FN(001A2E30) DT_FN(001A6FE0) DT_FN(001A8840) DT_FN(001ACAC0) DT_FN(001B3960) DT_FN(001B6090) DT_FN(001B8C60)
DT_FN(001B8C80) DT_FN(001B8CA0) DT_FN(001B8CC0) DT_FN(001B8CE0) DT_FN(001B8D00) DT_FN(001B8D20) DT_FN(001B8D40)
DT_FN(001B8D60) DT_FN(001B8D80) DT_FN(001B8DA0) DT_FN(001B8DC0) DT_FN(001B8DE0) DT_FN(001B8E00) DT_FN(001B8E20)
DT_FN(001B8E40) DT_FN(001B8E60) DT_FN(001B8E80) DT_FN(001B8EA0) DT_FN(001C25F0) DT_FN(001C2610) DT_FN(001C2640)
DT_FN(001C2A40) DT_FN(001C2A70) DT_FN(001C3880) DT_FN(001C79E0) DT_FN(001C7A00) DT_FN(001C7A20) DT_FN(001C7A40)
DT_FN(001C7A70) DT_FN(001C7AA0) DT_FN(001C8660) DT_FN(001C86A0) DT_FN(001C9890) DT_FN(001CD050) DT_FN(001CDB10)
DT_FN(001CDB30) DT_FN(001D96D0) DT_FN(001D96F0) DT_FN(001D9710) DT_FN(001D9730) DT_FN(001DCC70) DT_FN(001DCCA0)
DT_FN(001DCCD0) DT_FN(001DCCF0) DT_FN(001DCD10) DT_FN(001DD850) DT_FN(001DD870) DT_FN(001DD890) DT_FN(001DD8B0)
DT_FN(001DE000) DT_FN(001DE040) DT_FN(001DE940) DT_FN(001DE960)

DT_SUITE(a2_r5) {
    using namespace dt;
    X86Context c;
    Keep slots(0x00922150, 0xE00);
    Keep flags(0x009233E4, 4);
    const uint32_t kSeq = 0x0011D640;
    const uint32_t imports[] = {
        0x00922188, 0x009221A4, 0x00922214, 0x00922224, 0x00922228, 0x009223A0, 0x00922528,
        0x00922540, 0x009225C8, 0x009225D8, 0x009225DC, 0x009225E4, 0x00922690, 0x00922748,
        0x00922758, 0x00922760, 0x0092278C, 0x00922960, 0x00922980, 0x00922990, 0x00922AB8,
        0x00922AC0, 0x00922AF0, 0x00922AF8, 0x00922B94, 0x00922D30, 0x00922DC0};
    for (uint32_t s : imports) W32(s, kSeq);
    const auto T = [] { return Pick({0u, Bits(1.5f), Bits(-2.0f), 0x7FC00000u, 0xFFC00000u, Bits(0.001f)}); };
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001814E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181560);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181670);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181960);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181A90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181B70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181C90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00181DF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182490);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00182700);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001828D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183290);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001832D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183790);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183860);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183AD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183CE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183D10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183D40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183D70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00183EF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184020);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184050);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184120);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184160);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001841A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001841E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00184B30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B1A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B200);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B240);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B280);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B320);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B3A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B400);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B480);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B4C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B500);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B560);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B5B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B690);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B6F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B7F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B830);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B870);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B8A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B950);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B990);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018B9D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C130);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018C650);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018CFE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018D930);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018DB30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018DB80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018DEF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018E640);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018EBD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018F600);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198A40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198AD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198B10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198B60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198C40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198C90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198CE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198D30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198D80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198DC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198E10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198E60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198EB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198F50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198FA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00198FF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0019F090);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A0E60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A1240);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A14D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A2710);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A2740);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A2770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A27A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A2E30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A6FE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001A8840);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001ACAC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B3960);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B6090);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8C60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8C80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8CA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8CC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8CE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8D00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8D20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8D40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8D60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8D80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8DA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8DC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8DE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8E00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8E20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8E40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8E60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8E80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001B8EA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C25F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C2610);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C2640);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C2A40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C2A70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C3880);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C79E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C7A00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C7A20);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C7A40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C7A70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C7AA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C8660);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C86A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001C9890);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001CD050);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001CDB10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001CDB30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001D96D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001D96F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001D9710);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001D9730);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DCC70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DCCA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DCCD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DCCF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DCD10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DD850);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DD870);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DD890);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DD8B0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DE000);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DE040);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DE940);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001DE960);
        // the waits: a time above 0, 0, below 0 or a NaN
        Soup(), SoupFrame(c, live), W32(c.esp + 8, T()), DT_CASE(c, base, 00181960);
        Soup(), SoupFrame(c, live), W32(c.esp + 8, T()), DT_CASE(c, base, 00182700);
        Soup(), SoupFrame(c, live), W32(c.esp + 8, T()), DT_CASE(c, base, 00183AD0);
        // the anim set builders: the flag the undefined byte, 0 or 1
        const auto Flag = [] { return uint8_t(Pick({kernel::G<uint8_t>(0x00922ED0), 0, 1, 2})); };
        W8(0x009233E4, Flag()), Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018CFE0);
        W8(0x00922F00, Flag()), Soup(), SoupFrame(c, live), DT_CASE(c, base, 0018D930);
        // the handle tests: the handle 0, -1 or a word; the test's result (the import or the stand-in of the node
        // test) 0, 1 or a word, or the field the undefined int, -1 or not
        const auto H = [&] {
            Soup(), SoupFrame(c, live), W32(c.esp + 8, Pick({0u, 0xFFFFFFFFu, Rand(), Rand()}));
            const uint32_t v = Buf(4);
            W32(v, Pick({R32(0x00922EC0), 0xFFFFFFFFu, Rand()}));
            g_seq = {Pick({0u, 1u, Rand(), R32(0x00922EC0), v})};
        };
        H(), DT_CASE(c, base, 0018B1A0), g_seq.clear();
        H(), DT_CASE(c, base, 0018B200), g_seq.clear();
        H(), DT_CASE(c, base, 0018B280), g_seq.clear();
        H(), DT_CASE(c, base, 0018B320), g_seq.clear();
        H(), DT_CASE(c, base, 0018B3A0), g_seq.clear();
        H(), DT_CASE(c, base, 0018B400), g_seq.clear();
        H(), DT_CASE(c, base, 0018B480), g_seq.clear();
        H(), DT_CASE(c, base, 0018B500), g_seq.clear();
        H(), DT_CASE(c, base, 0018B5B0), g_seq.clear();
        H(), DT_CASE(c, base, 0018B690), g_seq.clear();
        H(), DT_CASE(c, base, 0018B6F0), g_seq.clear();
        H(), DT_CASE(c, base, 0018B770), g_seq.clear();
        H(), DT_CASE(c, base, 0018B830), g_seq.clear();
        H(), DT_CASE(c, base, 0018B950), g_seq.clear();
        H(), DT_CASE(c, base, 0018B9D0), g_seq.clear();
        H(), DT_CASE(c, base, 00198A40), g_seq.clear();
        H(), DT_CASE(c, base, 00198AD0), g_seq.clear();
        H(), DT_CASE(c, base, 00198B60), g_seq.clear();
        H(), DT_CASE(c, base, 00198B10), g_seq.clear();
        H(), DT_CASE(c, base, 00198C40), g_seq.clear();
        H(), DT_CASE(c, base, 00198EB0), g_seq.clear();
        H(), DT_CASE(c, base, 00198C90), g_seq.clear();
        H(), DT_CASE(c, base, 00198CE0), g_seq.clear();
        H(), DT_CASE(c, base, 00198D30), g_seq.clear();
        H(), DT_CASE(c, base, 00198DC0), g_seq.clear();
        H(), DT_CASE(c, base, 00198E10), g_seq.clear();
        H(), DT_CASE(c, base, 00198E60), g_seq.clear();
        H(), DT_CASE(c, base, 00198F50), g_seq.clear();
        H(), DT_CASE(c, base, 00198FA0), g_seq.clear();
        H(), DT_CASE(c, base, 00198FF0), g_seq.clear();
        H(), DT_CASE(c, base, 00198D80), g_seq.clear();
    }
}
