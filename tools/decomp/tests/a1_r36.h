// made-up cases for the functions of agent 1, round 36 (src/decomp/renderer/ngl_a1_r36.cpp): the texture manager's
// load through each of its four file kinds (each read failing or working, the list loader busy or not, the parses
// failing or working) and the font manager's release (forced or not, counts above and at 1, the keep flag).

DT_FN(000254D0) DT_FN(000666C0)

namespace {
inline void Obj36(X86Context& c, const X86Context& live) {
    using namespace dt;
    Soup();
    const uint32_t st = Pick({0x0011D640u, 0x003E7EF0u, 0x003E8BF0u, 0x003E8B30u, 0x003EBE50u});
    const uint32_t vt = Buf(0x200), o = Buf(0x200);
    for (uint32_t i = 0; i < 0x200; i += 4) W32(vt + i, st);
    W32(o, vt);
    SoupFrame(c, live);
    c.ecx = o;
}
}  // namespace

DT_SUITE(a1_r36) {
    using namespace dt;
    g_rng = 0xA1360036ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {
        {  // the texture load: the name, the list loader busy flag and each callee's answer
            Keep busy(0x00902704, 4);
            Obj36(c, live);
            W8(0x00902704, uint8_t(Pick({0u, 0u, 1u})));
            const uint32_t rec = Buf(0x20, true);
            for (uint32_t i = 0, n = 1 + Rand() % 8; i < n; i++) W8(rec + 4 + i, uint8_t('a' + Rand() % 26));
            W32(c.esp + 4, rec);
            g_seq = {Buf(0x80)};
            for (int i = 0; i < 12; i++) g_seq.push_back(Pick({0u, 1u}));
            DT_CASE(c, base, 000254D0);
        }
        {  // the font release
            Obj36(c, live);
            const uint32_t f = Buf(0x60, true);
            W32(f, R32(c.ecx));
            W8(f + 0x50, uint8_t(Pick({0u, 1u}))), W32(f + 0x20, Rand() % 3), W8(f + 4, uint8_t(Pick({0u, 1u})));
            W32(c.esp + 4, Pick({0u, f, f})), W32(c.esp + 8, Pick({0u, 1u})), W32(c.esp + 12, Pick({0u, 1u}));
            DT_CASE(c, base, 000666C0);
        }
    }
}
