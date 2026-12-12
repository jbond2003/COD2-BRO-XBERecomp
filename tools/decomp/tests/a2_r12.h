// made-up cases for a2 round 12: generated cases (dt::Soup) for each function, the script interface slots they call
// through pointed at the stand-in of 0x11D640 (its log keeps what is passed), each case cut off at a random stand-in
// call (dt::g_end_after), so a loop that ends only when its script thread is killed ends there.

DT_FN(000728D0) DT_FN(00075ED0) DT_FN(00076120) DT_FN(00076220) DT_FN(00078500) DT_FN(00079020) DT_FN(00079950)
DT_FN(0007B810) DT_FN(0007EFA0) DT_FN(00083C60) DT_FN(00083CA0) DT_FN(000A1D20) DT_FN(000A3D80) DT_FN(000A3F00)
DT_FN(000A41C0) DT_FN(000A4460) DT_FN(000AD770) DT_FN(000ADA90) DT_FN(000B16B0) DT_FN(000B7F10) DT_FN(0011B570)
DT_FN(0011BE10) DT_FN(00121AC0) DT_FN(0013EAC0) DT_FN(0013EE80) DT_FN(0013EF90) DT_FN(0014A2F0) DT_FN(0014A380)
DT_FN(00149AB0) DT_FN(0014BFD0) DT_FN(0014EBC0) DT_FN(001525A0) DT_FN(00157B40) DT_FN(0015BEE0) DT_FN(001640C0)
DT_FN(00169650) DT_FN(00171F00) DT_FN(00171F80) DT_FN(00173040) DT_FN(001731C0) DT_FN(0017BD20) DT_FN(0017BFB0)
DT_FN(0017EEC0) DT_FN(0017F0D0) DT_FN(0019A150) DT_FN(001A46C0) DT_FN(001A4890) DT_FN(001A48D0) DT_FN(001A7A00)
DT_FN(001B31A0) DT_FN(001B6350) DT_FN(001CBA70)

DT_SUITE(a2_r12) {
    using namespace dt;
    X86Context c;
    // a case: the soup, a frame on it, the stand-in call that ends the run (a quarter the 38th, the last
    // the log counts: every loop of stand-in calls ends)
    const auto Setup = [&](X86Context& c) {
        Soup();
        SoupFrame(c, live);
        g_end_after = Rand() % 4 ? 1 + Rand() % 38 : 38;
    };
    // a particle action's frame: (first particle, end, system), the end a whole number of strides ([system+0x88]) on,
    // since the loops run until the pointer equals the end
    // a dynamic array's frame: (ecx array {data, capacity, size}, n), the sizes small so the element loops end
    const auto Array = [&](X86Context& c) {
        Setup(c);
        const uint32_t arr = g_soup + 0x200u, cap = Rand() % 32u;
        W32(arr, g_soup + 0x800u), W32(arr + 0x4u, cap), W32(arr + 0x8u, Rand() % (cap + 1u));
        c.ecx = arr, W32(c.esp + 0x4u, Rand() % 40u);
    };
    const auto Particles = [&](X86Context& c) {
        Setup(c);
        const uint32_t sys = g_soup + 0x100u, stride = 4u * (1u + Rand() % 16u);
        const uint32_t first = g_soup + 0x1000u + 4u * (Rand() % 64u);
        W32(sys + 0x88u, stride);
        W32(c.esp + 0x4u, first), W32(c.esp + 0x8u, first + stride * (Rand() % 12u)), W32(c.esp + 0xCu, sys);
    };
    for (int k = 0; k < 60; k++) {
        Setup(c), DT_CASE(c, base, 000728D0);
        Setup(c), DT_CASE(c, base, 00075ED0);
        Setup(c), DT_CASE(c, base, 00076120);
        Setup(c), DT_CASE(c, base, 00076220);
        Setup(c), DT_CASE(c, base, 00078500);
        Setup(c), DT_CASE(c, base, 00079020);
        Setup(c), DT_CASE(c, base, 00079950);
        Setup(c), DT_CASE(c, base, 0007B810);
        // the block's count (arg 3) and the output stride (arg 4) kept small, so the stores stay in the soup
        Setup(c), W32(c.esp + 0xCu, Rand() % 24), W32(c.esp + 0x10u, 2 * (Rand() % 8)), DT_CASE(c, base, 0007EFA0);
        Setup(c), DT_CASE(c, base, 00083C60);
        Setup(c), DT_CASE(c, base, 00083CA0);
        Particles(c), DT_CASE(c, base, 000A1D20);
        Particles(c), DT_CASE(c, base, 000A3D80);
        Particles(c), DT_CASE(c, base, 000A3F00);
        Particles(c), DT_CASE(c, base, 000A41C0);
        Particles(c), DT_CASE(c, base, 000A4460);
        Setup(c), DT_CASE(c, base, 000AD770);
        Setup(c), DT_CASE(c, base, 000ADA90);
        Setup(c), DT_CASE(c, base, 000B16B0);
        Setup(c), DT_CASE(c, base, 000B7F10);
        Setup(c), DT_CASE(c, base, 0011B570);
        Setup(c), DT_CASE(c, base, 0011BE10);
        Setup(c), DT_CASE(c, base, 00121AC0);
        Setup(c), DT_CASE(c, base, 0013EAC0);
        Setup(c), DT_CASE(c, base, 0013EE80);
        Setup(c), DT_CASE(c, base, 0013EF90);
        Setup(c), DT_CASE(c, base, 0014A2F0);
        Setup(c), DT_CASE(c, base, 0014A380);
        Setup(c), DT_CASE(c, base, 00149AB0);
        Setup(c), DT_CASE(c, base, 0014BFD0);
        Setup(c), DT_CASE(c, base, 0014EBC0);
        Setup(c), DT_CASE(c, base, 001525A0);
        Setup(c), DT_CASE(c, base, 00157B40);
        Setup(c), DT_CASE(c, base, 0015BEE0);
        Setup(c), DT_CASE(c, base, 001640C0);
        Setup(c), DT_CASE(c, base, 00169650);
        Setup(c), DT_CASE(c, base, 00171F00);
        Setup(c), DT_CASE(c, base, 00171F80);
        Setup(c), DT_CASE(c, base, 00173040);
        Setup(c), DT_CASE(c, base, 001731C0);
        Array(c), DT_CASE(c, base, 0017BD20);
        Array(c), DT_CASE(c, base, 0017BFB0);
        Array(c), DT_CASE(c, base, 0017EEC0);
        Array(c), DT_CASE(c, base, 0017F0D0);
        Setup(c), DT_CASE(c, base, 0019A150);
        Setup(c), DT_CASE(c, base, 001A46C0);
        Setup(c), DT_CASE(c, base, 001A4890);
        Setup(c), DT_CASE(c, base, 001A48D0);
        Setup(c), DT_CASE(c, base, 001A7A00);
        Setup(c), DT_CASE(c, base, 001B31A0);
        Setup(c), DT_CASE(c, base, 001B6350);
        Setup(c), DT_CASE(c, base, 001CBA70);
    }
}
