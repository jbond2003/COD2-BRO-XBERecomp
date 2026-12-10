// cases for src/decomp/a3_r8.cpp: generated ones (dt::Soup: METHOD.md, "Generated cases"); the branch search
// (autotest.py) adds the rest
DT_FN(00224970) DT_FN(00226420) DT_FN(00234450) DT_FN(0023BD90) DT_FN(0024AF10) DT_FN(0024C5E0) DT_FN(0024D3C0)
DT_FN(0025AEC0) DT_FN(00279800) DT_FN(002942F0)

DT_SUITE(a3_r8) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00224970);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00226420);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00234450);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0023BD90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0024AF10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0024C5E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0024D3C0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 0025AEC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00279800);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 002942F0);
    }
}

// CG_LerpEntityAngles with a frame fraction (0x972530) other than the saved state's, and angle pairs that wrap
DT_SUITE(a3_r8_hand) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 300; k++) {
        Keep k1(0x00972530, 4);
        WF(0x00972530, RandF(0.0f, 1.0f));
        Soup(), SoupFrame(c, live);
        c.eax = Buf(0x80);
        for (uint32_t i = 0; i < 6; i++) WF(c.eax + 0x44 + i * 4, RandF(-360.0f, 360.0f));
        DT_CASE(c, base, 00279800);
    }
}
