// cases for agent 3 round 19: the loading-state setters 0x2C00B0 and 0x2CFBA0 on a made-up front end (0x95F8FC): an
// object whose vtable is all one stand-in that pops 4 (0x3E7EF0), its +4 member with a +0x18 block, and a scratch
// byte at 0x95F4E0. The autotest search cannot reach them because the snapshot's front end pointers are not set.
DT_FN(002C00B0) DT_FN(002CFBA0)

namespace a3_n19 {
using namespace dt;

// the front end object, its member and the loading flag byte, all made up
inline void FrontEnd() {
    const uint32_t vt = Buf(0x40), fe = Buf(0x20), m = Buf(0x20);
    for (uint32_t i = 0; i < 0x40; i += 4) W32(vt + i, 0x003E7EF0u);
    W32(fe, vt), W32(fe + 4, m), W32(m + 0x18, Buf(0x80));
    W32(0x95F8FCu, fe), W32(0x95F4E0u, Buf(8));
}
}  // namespace a3_n19

DT_SUITE(a3_n19) {
    using namespace dt;
    using namespace a3_n19;
    X86Context c;

    for (int k = 0; k < 100; k++) {
        // SV_SetLoadingState
        Reset();
        FrontEnd();
        Frame(c, live, {});
        DT_CASE(c, base, 002C00B0);
    }
    for (int k = 0; k < 100; k++) {
        // Com_ErrorToFrontEnd
        Reset();
        FrontEnd();
        Frame(c, live, {});
        DT_CASE(c, base, 002CFBA0);
    }
}
