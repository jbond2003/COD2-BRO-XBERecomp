// generated cases for src/decomp/qcom_small6.cpp (dt::Soup: METHOD.md, "Generated cases")
DT_FN(0028C2D0) DT_FN(0028C430) DT_FN(0028C530) DT_FN(0028C590) DT_FN(0028D020) DT_FN(0028D030) DT_FN(0028D050)
DT_FN(0028D060) DT_FN(0028D070) DT_FN(0028D7C0) DT_FN(0028D8D0) DT_FN(0028E010) DT_FN(0028E5E0) DT_FN(0028F480)
DT_FN(0028FC80) DT_FN(00290DE0) DT_FN(00291240) DT_FN(00291940) DT_FN(00291F40) DT_FN(00292ED0) DT_FN(00292FC0)
DT_FN(00292FD0) DT_FN(002930C0) DT_FN(00293560) DT_FN(00293590) DT_FN(00293680) DT_FN(002936F0) DT_FN(00293700)
DT_FN(00293860) DT_FN(00293890) DT_FN(00293C80) DT_FN(00293E60) DT_FN(00295C10) DT_FN(00295DF0) DT_FN(00296020)
DT_FN(00296650) DT_FN(00296660) DT_FN(002966C0) DT_FN(002966D0) DT_FN(00296710) DT_FN(00296730) DT_FN(00296CE0)
DT_FN(00296DE0) DT_FN(00296DF0) DT_FN(00296FB0) DT_FN(00297070) DT_FN(00297250) DT_FN(00297270) DT_FN(00297890)
DT_FN(002978E0) DT_FN(00297D70) DT_FN(00298050) DT_FN(00298DA0) DT_FN(00298DF0) DT_FN(00299760) DT_FN(00299770)
DT_FN(0029A680) DT_FN(0029AD00) DT_FN(0029AD60) DT_FN(0029ADB0) DT_FN(0029AF80) DT_FN(0029B190) DT_FN(0029E120)
DT_FN(0029E630) DT_FN(0029E680) DT_FN(0029E6C0) DT_FN(0029E6D0) DT_FN(0029E8A0) DT_FN(0029ECD0) DT_FN(0029ECF0)

DT_SUITE(qcom_small6) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028C2D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028C430);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028C530);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028C590);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028D020);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028D030);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028D050);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028D060);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028D070);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028D7C0);
        {
            // Stream_MoveZoneToHeap: a zone of up to 0x100 bytes (its size at +0x10) copied into the new block
            Keep f(0x0095F610, 1);
            Soup();
            const uint32_t zone = Buf(0x120);
            W32(zone + 0x10, Rand() % 0x101);
            g_force = true, g_force_eax = Buf(0x120);
            SoupFrame(c, live);
            c.ebx = Buf(0x100);
            W32(c.ebx + 0x7C, zone);
            DT_CASE(c, base, 0028D8D0);
            g_force = false;
        }
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028E010);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028E5E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028F480);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0028FC80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00290DE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00291240);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00291940);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00291F40);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00292ED0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00292FC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00292FD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002930C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00293560);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00293590);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00293680);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002936F0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00293700);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00293860);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00293890);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00293C80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00293E60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00295C10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00295DF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00296020);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00296650);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00296660);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002966C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002966D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00296710);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00296730);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00296CE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00296DE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00296DF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00296FB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00297070);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00297250);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00297270);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00297890);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002978E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00297D70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00298050);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00298DA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00298DF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00299760);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00299770);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029A680);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029AD00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029AD60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029ADB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029AF80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029B190);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029E120);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029E630);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029E680);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029E6C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029E6D0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029E8A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029ECD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0029ECF0);
    }
}

// Math_ClampedSqrt (0x2978E0): its callee (0x1F0FF4, the runtime's own) runs as itself, so arguments it maps into
// the range checked (above 0x83ED00, below 0x83ED48, between, not-a-number) are picked here
DT_SUITE(qcom_small6_clamp) {
    using namespace dt;
    X86Context c;
    const float edge[] = {-1.0f, 1.0f, 0.0f, -0.0f, 0.5f, -0.5f, 0.999f, -0.999f, 2.0f, -3.0f};
    for (int k = 0; k < 400; k++) {
        const float v = k < 10 ? edge[k] : k % 7 == 0 ? OddFloat() : RandF(-1.0f, 1.0f);
        Frame(c, live, {Bits(v)}), DT_CASE(c, base, 002978E0);
    }
}
