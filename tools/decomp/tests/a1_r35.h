// made-up cases for the functions of agent 1, round 35 (src/decomp/renderer/ngl_a1_r35.cpp): the resource managers'
// loads and releases on a made-up manager (Obj35, a copy of round 17's Obj17; its vtable all one stand-in): loads with
// the file read failing or working, the parse or fixup failing or working, the file block read back from the stack
// (Fill35); releases forced or not, with counts above and at 1 and small lists of sections, skins, materials, clips
// and palettes; the busy flags of the IfBusy variants.

DT_FN(0001CDF0) DT_FN(00025310) DT_FN(00025320) DT_FN(000253B0) DT_FN(000253C0) DT_FN(000254E0) DT_FN(000254F0)
DT_FN(00025520) DT_FN(00025530) DT_FN(00025650) DT_FN(00025660) DT_FN(000256A0) DT_FN(000256B0) DT_FN(000256C0)
DT_FN(000256F0) DT_FN(00025700) DT_FN(00025830) DT_FN(00025840) DT_FN(00063B60) DT_FN(00063B70)

namespace {
// an object (ecx) over a soup: +0 a vtable whose every slot is one stand-in, the members +8, +0x10, +0x3C (objects
// with that vtable) and +4 (a pointer to one), the rest made up; stack arguments scratch blocks, soup words or floats
inline void Obj35(X86Context& c, const X86Context& live) {
    using namespace dt;
    Soup();
    const uint32_t st = Pick({0x0011D640u, 0x003E7EF0u, 0x003E8BF0u, 0x003E8B30u, 0x003EBE50u});
    const uint32_t vt = Buf(0x200), o = Buf(0x200);
    for (uint32_t i = 0; i < 0x200; i += 4) W32(vt + i, st);
    W32(o, vt);
    for (uint32_t off : {0x8u, 0x10u, 0x3Cu}) {
        const uint32_t sub = Buf(0x100);
        W32(sub, vt), W32(o + off, sub);
    }
    const uint32_t hold = Buf(0x10), sub4 = Buf(0x100);
    W32(sub4, vt), W32(hold, sub4), W32(o + 4, hold);
    W32(o + 0x24, Rand() % 0x20);
    SoupFrame(c, live);
    for (uint32_t i = 1; i <= 6; i++)
        W32(c.esp + 4 * i, Pick({Buf(0x40), Buf(0x40), SoupArg(), Bits(RandF(-100.0f, 100.0f)), Rand() % 4}));
    c.ecx = o;
}
// the stack below the frame (the callee's locals, which nglReadFile's stand-in leaves as they are) filled with a
// value: the file block a load reads back from its local
inline void Fill35(const X86Context& c, uint32_t v) {
    for (uint32_t i = 4; i <= 0x400; i += 4) dt::W32(c.esp - i, v);
}
// a managed object: +0 the vtable of the stand-ins (the manager's own), the rest zero; n bytes
inline uint32_t Res35(const X86Context& c, uint32_t n) {
    const uint32_t r = dt::Buf(n, true);
    dt::W32(r, dt::R32(c.ecx));
    return r;
}
}  // namespace


DT_SUITE(a1_r35) {
    using namespace dt;
    g_rng = 0xA1350035ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {
        for (uint32_t a : {0x0001CDF0u, 0x000253B0u, 0x00025650u, 0x00025660u, 0x000256A0u, 0x000256B0u}) {
            Obj35(c, live);
            if (a == 0x0001CDF0u) DT_CASE(c, base, 0001CDF0);
            if (a == 0x000253B0u) { W32(c.ecx + 4, R32(c.ecx + 8)); DT_CASE(c, base, 000253B0); }
            if (a == 0x00025650u) DT_CASE(c, base, 00025650);
            if (a == 0x00025660u) DT_CASE(c, base, 00025660);
            if (a == 0x000256A0u) DT_CASE(c, base, 000256A0);
            if (a == 0x000256B0u) DT_CASE(c, base, 000256B0);
        }
        {  // the skeleton load: read failing or working; the type's vtable found through the anim system
            Obj35(c, live);
            const uint32_t fb = Res35(c, 0x80), y = Buf(0x40), x = Buf(0x40);
            W32(y + 0x2C, R32(c.ecx)), W32(x + 0x20, y);
            Fill35(c, fb);
            W32(c.esp + 4, Buf(0x20));
            g_seq = {0u, Pick({0u, 1u, 1u}), x};
            DT_CASE(c, base, 00025310);
        }
        for (int which = 0; which < 3; which++) {  // the anim, grouped anim and palette loads
            Obj35(c, live);
            const uint32_t fb = Res35(c, 0x80);
            Fill35(c, fb);
            W32(c.esp + 4, Buf(0x20));
            if (which == 0) g_seq = {0u, Pick({0u, 1u, 1u}), Pick({0u, 1u})}, DT_CASE(c, base, 00025830);
            if (which == 1) g_seq = {0u, Pick({0u, 1u, 1u}), Pick({0u, 1u})}, DT_CASE(c, base, 000256F0);
            if (which == 2) g_seq = {0u, Buf(0x140), Pick({0u, 1u, 1u}), Pick({0u, 1u})}, DT_CASE(c, base, 00063B60);
        }
        {  // the mesh load
            Obj35(c, live);
            W32(c.esp + 4, Buf(0x20));
            g_seq = {0u, Buf(0x148), Pick({0u, 1u, 1u}), Pick({0u, 1u})};
            DT_CASE(c, base, 00025520);
        }
        {  // the skeleton release
            Obj35(c, live);
            const uint32_t r = Res35(c, 0x60);
            W32(r + 0x48, Rand() % 3), W32(r + 0x50, Pick({0u, Buf(0x10)}));
            W32(c.esp + 4, Pick({0u, r, r})), W32(c.esp + 8, Pick({0u, 1u}));
            DT_CASE(c, base, 00025320);
        }
        for (int which = 0; which < 2; which++) {  // the grouped anim release (and its busy variant)
            Obj35(c, live);
            const uint32_t r = Res35(c, 0x60);
            W32(r + 0x4C, Rand() % 3), W8(r + 4, uint8_t(Pick({0u, 4u})));
            W32(c.esp + 4, Pick({0u, r, r})), W32(c.esp + 8, Pick({0u, 1u}));
            W8(c.ecx + 8, uint8_t(Pick({0u, 1u}))), W8(c.ecx + 0xA, uint8_t(Pick({0u, 1u})));
            if (which == 0) DT_CASE(c, base, 00025700);
            else DT_CASE(c, base, 000256C0);
        }
        {  // the anim release: a clip list of 0 to 2, the clip manager kept
            Keep cm(0x00909830, 4);
            Obj35(c, live);
            W32(0x00909830, c.ecx);
            const uint32_t r = Res35(c, 0x60);
            W32(r + 0x44, Rand() % 3), W8(r + 4, uint8_t(Pick({0u, 4u, 8u, 0xCu})));
            uint32_t next = 0;
            for (uint32_t i = Rand() % 3; i; i--) {
                const uint32_t clip = Res35(c, 0x10);
                W32(clip + 4, next), next = clip;
            }
            W32(r + 0x34, next);
            W32(c.esp + 4, Pick({0u, r, r})), W32(c.esp + 8, Pick({0u, 1u}));
            DT_CASE(c, base, 00025840);
        }
        for (int which = 0; which < 2; which++) {  // the texture release (and its busy variant)
            Obj35(c, live);
            const uint32_t r = Res35(c, 0x60);
            W32(r, Rand() % 3), W32(r + 4, Pick({0xFu, 3u})), W32(r + 0x28, Pick({0u, 2u}));
            W8(r + 0x58, uint8_t(Pick({0u, 1u})));
            W32(c.esp + 4, Pick({0u, r, r})), W32(c.esp + 8, Pick({0u, 1u, 2u})), W32(c.esp + 12, Pick({0u, 1u}));
            W8(c.ecx + 8, uint8_t(Pick({0u, 1u}))), W8(c.ecx + 0xA, uint8_t(Pick({0u, 1u})));
            if (which == 0) DT_CASE(c, base, 000254E0);
            else DT_CASE(c, base, 000253C0);
        }
        for (int which = 0; which < 2; which++) {  // the mesh release (and its busy variant): sections, skins, materials
            Keep g(0x00902A80, 0x10), fr(0x009028E0, 4), vs(0x00903C88, 0xC);
            Obj35(c, live);
            W32(0x00902A80, c.ecx), W32(0x00902A88, c.ecx);
            W32(0x009028E0, 10);
            const uint32_t m = Res35(c, 0x150);
            W32(m + 0x120, Rand() % 3), W32(m + 0x144, Pick({5u, 9u, 12u})), W8(m + 4, uint8_t(Pick({0u, 1u})));
            W8(m + 0x130, uint8_t(Pick({0u, 1u})));
            uint32_t next = 0;
            for (uint32_t i = Rand() % 3; i; i--) {
                const uint32_t sec = Buf(0x40, true), n = Rand() % 3, arr = Buf(0x20);
                W32(sec + 8, n), W32(sec + 0xC, arr), W32(sec + 0x38, next), next = sec;
            }
            W32(m + 0x138, next), next = 0;
            for (uint32_t i = Rand() % 3; i; i--) {
                const uint32_t sk = Buf(0x10, true);
                W32(sk + 4, Pick({0u, c.ecx})), W32(sk + 0xC, next), next = sk;
            }
            W32(m + 0x13C, next), next = 0;
            for (uint32_t i = Rand() % 3; i; i--) {
                const uint32_t mt = Buf(0x20, true);
                W32(mt + 0x10, next), next = mt;
            }
            W32(m + 0x140, next);
            W32(c.esp + 4, Pick({0u, m, m})), W32(c.esp + 8, Pick({0u, 1u})), W32(c.esp + 12, 0);
            W8(c.ecx + 8, uint8_t(Pick({0u, 1u}))), W8(c.ecx + 0xA, uint8_t(Pick({0u, 1u})));
            if (which == 0) DT_CASE(c, base, 00025530);
            else DT_CASE(c, base, 000254F0);
        }
        {  // the palette release: 0 to 3 device palettes
            Obj35(c, live);
            const uint32_t p = Res35(c, 0x140), hdr = Buf(0x10, true);
            W32(p + 0x124, Rand() % 3), W8(p + 4, uint8_t(Pick({0u, 1u}))), W8(p + 0x120, uint8_t(Pick({0u, 1u})));
            W16(hdr + 8, uint16_t(Rand() % 4)), W32(p + 0x134, hdr), W32(p + 0x13C, Buf(0x10));
            W32(c.esp + 4, Pick({0u, p, p})), W32(c.esp + 8, Pick({0u, 1u}));
            DT_CASE(c, base, 00063B70);
        }
    }
}
