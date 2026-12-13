// made-up cases for the functions of agent 1, round 19 (src/decomp/renderer/shaders_a1_r19.cpp): the shader modules'
// small functions on a made-up object (Obj19, a copy of round 17's Obj17), with the reference factories given a block
// from the allocation, the placement constructors memory or 0, the callback a stand-in at +8, the vertex list's clone
// a block or 0 and the culling tests each answer of nglSphereInFrustum.

DT_FN(00047F00) DT_FN(00048660) DT_FN(00049250) DT_FN(0004A9C0) DT_FN(0004B140) DT_FN(0004B900) DT_FN(0004C040)
DT_FN(0004C7B0) DT_FN(0004D140) DT_FN(0004D940) DT_FN(0004E030) DT_FN(0004E790) DT_FN(0004EBE0) DT_FN(00050DB0)
DT_FN(000515D0) DT_FN(00052830) DT_FN(00052F00) DT_FN(00054080) DT_FN(00047990) DT_FN(000481A0) DT_FN(00049B50)
DT_FN(0004AC60) DT_FN(0004B3E0) DT_FN(0004D480) DT_FN(0004DBE0) DT_FN(0004E2D0) DT_FN(00052AD0) DT_FN(00048580)
DT_FN(0004C680) DT_FN(0004CBB0) DT_FN(000508A0) DT_FN(000514B0) DT_FN(00052E40) DT_FN(00044ED0) DT_FN(0004EF80)
DT_FN(00045740) DT_FN(00047630) DT_FN(00047690) DT_FN(00052810) DT_FN(00047DB0) DT_FN(000491E0) DT_FN(0004EEB0)
DT_FN(0004E7F0) DT_FN(00051050) DT_FN(0004E930) DT_FN(0004F240) DT_FN(0004F250) DT_FN(0004F260) DT_FN(0004F280)
DT_FN(0004F290) DT_FN(00050D50) DT_FN(00051950) DT_FN(00053280)

namespace {
// an object (ecx) over a soup: +0 a vtable whose every slot is one stand-in, the members +8, +0x10, +0x3C (objects
// with that vtable) and +4 (a pointer to one), the rest made up; stack arguments scratch blocks, soup words or floats
inline void Obj19(X86Context& c, const X86Context& live) {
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
}  // namespace

DT_SUITE(a1_r19) {
    using namespace dt;
    g_rng = 0xA1190019ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {
        Obj19(c, live), DT_CASE(c, base, 00047990);
        Obj19(c, live), DT_CASE(c, base, 000481A0);
        Obj19(c, live), DT_CASE(c, base, 00049B50);
        Obj19(c, live), DT_CASE(c, base, 0004AC60);
        Obj19(c, live), DT_CASE(c, base, 0004B3E0);
        Obj19(c, live), DT_CASE(c, base, 0004D480);
        Obj19(c, live), DT_CASE(c, base, 0004DBE0);
        Obj19(c, live), DT_CASE(c, base, 0004E2D0);
        Obj19(c, live), DT_CASE(c, base, 00052AD0);
        Obj19(c, live), DT_CASE(c, base, 00044ED0);
        Obj19(c, live), DT_CASE(c, base, 0004EF80);
        Obj19(c, live), DT_CASE(c, base, 00045740);
        Obj19(c, live), DT_CASE(c, base, 00047630);
        Obj19(c, live), DT_CASE(c, base, 00047690);
        Obj19(c, live), DT_CASE(c, base, 00052810);
        Obj19(c, live), DT_CASE(c, base, 000491E0);
        Obj19(c, live), DT_CASE(c, base, 0004EEB0);
        Obj19(c, live), DT_CASE(c, base, 0004E7F0);
        Obj19(c, live), DT_CASE(c, base, 00051050);
        Obj19(c, live), DT_CASE(c, base, 0004E930);
        Obj19(c, live), DT_CASE(c, base, 0004F240);
        Obj19(c, live), DT_CASE(c, base, 0004F250);
        Obj19(c, live), DT_CASE(c, base, 0004F260);
        Obj19(c, live), DT_CASE(c, base, 0004F280);
        Obj19(c, live), DT_CASE(c, base, 0004F290);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 00047F00);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 00048660);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 00049250);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 0004A9C0);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 0004B140);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 0004B900);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 0004C040);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 0004C7B0);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 0004D140);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 0004D940);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 0004E030);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 0004E790);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 0004EBE0);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 00050DB0);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 000515D0);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 00052830);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 00052F00);
        Obj19(c, live), g_seq = {Buf(8)}, DT_CASE(c, base, 00054080);
        Obj19(c, live), W32(c.esp + 4, Pick({0u, Buf(8)})), DT_CASE(c, base, 00048580);
        Obj19(c, live), W32(c.esp + 4, Pick({0u, Buf(8)})), DT_CASE(c, base, 0004C680);
        Obj19(c, live), W32(c.esp + 4, Pick({0u, Buf(8)})), DT_CASE(c, base, 0004CBB0);
        Obj19(c, live), W32(c.esp + 4, Pick({0u, Buf(8)})), DT_CASE(c, base, 000508A0);
        Obj19(c, live), W32(c.esp + 4, Pick({0u, Buf(8)})), DT_CASE(c, base, 000514B0);
        Obj19(c, live), W32(c.esp + 4, Pick({0u, Buf(8)})), DT_CASE(c, base, 00052E40);
        Obj19(c, live), W32(c.ecx + 8, Pick({0x0011D640u, 0x003E7EF0u})), DT_CASE(c, base, 00047DB0);
        Obj19(c, live), g_seq = {Pick({0u, Buf(0x10)})}, DT_CASE(c, base, 00050D50);
        Obj19(c, live), g_seq = {Pick({0u, 1u, 0x100u, 0xFFFFFF00u})}, DT_CASE(c, base, 00051950);
        Obj19(c, live), g_seq = {Pick({0u, 1u, 0x100u, 0xFFFFFF00u})}, DT_CASE(c, base, 00053280);
    }
}
