// made-up cases for a2 round 17 (NGL palette and morph lists, dump writers, scene helpers; NAL helpers):
// - a2_r17_ngl: every function of the round on a hand-built set of globals: the palette, morph and mesh lists
//   ([0x903d10], [0x903d40], [0x902a88]) are objects whose vtables point at stand-ins (finds answer a block or 0
//   through dt::g_seq), a current scene ([0x90259c]) with a parent, fog textures, the frame buffers and counters,
//   the NAL shutdown's objects; arguments per function: keys, palettes and meshes with their tables, mesh files
//   with mesh nodes (keys equal or one word off), groups of meshes, NAL codecs with a channel mask, a track and a
//   data stream of small length words.

DT_FN(00072AD0) DT_FN(00072AF0) DT_FN(00072B70) DT_FN(00072CC0) DT_FN(00072CF0) DT_FN(00073A90) DT_FN(00073AB0)
DT_FN(000744C0) DT_FN(00077850) DT_FN(00077880) DT_FN(00077AE0) DT_FN(00077B00) DT_FN(000792C0) DT_FN(000792D0)
DT_FN(000792E0) DT_FN(00079310) DT_FN(000793B0) DT_FN(00079400) DT_FN(00079410) DT_FN(00079430) DT_FN(00079450)
DT_FN(00079480) DT_FN(000794B0) DT_FN(000794C0) DT_FN(000797D0) DT_FN(00079880) DT_FN(0007A510) DT_FN(0007A520)
DT_FN(0007A530) DT_FN(0007A540) DT_FN(0007A6B0) DT_FN(0007A6E0) DT_FN(0007A700) DT_FN(0007A730) DT_FN(0007A750)
DT_FN(0007A780) DT_FN(0007A7A0) DT_FN(0007A7C0) DT_FN(0007A7E0) DT_FN(0007A800) DT_FN(0007A810) DT_FN(0007A970)
DT_FN(0007A9B0) DT_FN(0007AB20) DT_FN(0007AD60) DT_FN(0007AEC0) DT_FN(0007AF00) DT_FN(0007AF60) DT_FN(0007B1C0)
DT_FN(0007B200) DT_FN(0007B210) DT_FN(0007B7A0) DT_FN(0007B880) DT_FN(0007B900) DT_FN(0007B910) DT_FN(0007B950)
DT_FN(0007B980) DT_FN(0007B9A0) DT_FN(0007B9B0) DT_FN(0007B9D0) DT_FN(0007B9E0) DT_FN(0007B9F0) DT_FN(0007BA00)
DT_FN(0007BA10) DT_FN(0007BA20) DT_FN(0007BA30) DT_FN(0007BC40) DT_FN(0007BC50) DT_FN(0007BC60) DT_FN(0007BC70)
DT_FN(0007BC90) DT_FN(0007BCA0) DT_FN(0007BCE0) DT_FN(0007BD00) DT_FN(0007BD90) DT_FN(0007BDC0) DT_FN(0007BDE0)
DT_FN(0007BE00) DT_FN(0007BE20) DT_FN(0007BE50) DT_FN(0007BEA0) DT_FN(0007BEB0) DT_FN(0007C110) DT_FN(0007C130)
DT_FN(0007C1D0)

// the functions above by address, to run one picked at random
struct A2R17Fn {
    uint32_t a;
    void (*orig)(X86Context&, uint8_t*);
    void (*run)(X86Context&, uint8_t*);
};
static const A2R17Fn a2_r17_fns[] = {
    {0x00072AD0, __imp__sub_00072AD0, dt_run_00072AD0},
    {0x00072AF0, __imp__sub_00072AF0, dt_run_00072AF0},
    {0x00072B70, __imp__sub_00072B70, dt_run_00072B70},
    {0x00072CC0, __imp__sub_00072CC0, dt_run_00072CC0},
    {0x00072CF0, __imp__sub_00072CF0, dt_run_00072CF0},
    {0x00073A90, __imp__sub_00073A90, dt_run_00073A90},
    {0x00073AB0, __imp__sub_00073AB0, dt_run_00073AB0},
    {0x000744C0, __imp__sub_000744C0, dt_run_000744C0},
    {0x00077850, __imp__sub_00077850, dt_run_00077850},
    {0x00077880, __imp__sub_00077880, dt_run_00077880},
    {0x00077AE0, __imp__sub_00077AE0, dt_run_00077AE0},
    {0x00077B00, __imp__sub_00077B00, dt_run_00077B00},
    {0x000792C0, __imp__sub_000792C0, dt_run_000792C0},
    {0x000792D0, __imp__sub_000792D0, dt_run_000792D0},
    {0x000792E0, __imp__sub_000792E0, dt_run_000792E0},
    {0x00079310, __imp__sub_00079310, dt_run_00079310},
    {0x000793B0, __imp__sub_000793B0, dt_run_000793B0},
    {0x00079400, __imp__sub_00079400, dt_run_00079400},
    {0x00079410, __imp__sub_00079410, dt_run_00079410},
    {0x00079430, __imp__sub_00079430, dt_run_00079430},
    {0x00079450, __imp__sub_00079450, dt_run_00079450},
    {0x00079480, __imp__sub_00079480, dt_run_00079480},
    {0x000794B0, __imp__sub_000794B0, dt_run_000794B0},
    {0x000794C0, __imp__sub_000794C0, dt_run_000794C0},
    {0x000797D0, __imp__sub_000797D0, dt_run_000797D0},
    {0x00079880, __imp__sub_00079880, dt_run_00079880},
    {0x0007A510, __imp__sub_0007A510, dt_run_0007A510},
    {0x0007A520, __imp__sub_0007A520, dt_run_0007A520},
    {0x0007A530, __imp__sub_0007A530, dt_run_0007A530},
    {0x0007A540, __imp__sub_0007A540, dt_run_0007A540},
    {0x0007A6B0, __imp__sub_0007A6B0, dt_run_0007A6B0},
    {0x0007A6E0, __imp__sub_0007A6E0, dt_run_0007A6E0},
    {0x0007A700, __imp__sub_0007A700, dt_run_0007A700},
    {0x0007A730, __imp__sub_0007A730, dt_run_0007A730},
    {0x0007A750, __imp__sub_0007A750, dt_run_0007A750},
    {0x0007A780, __imp__sub_0007A780, dt_run_0007A780},
    {0x0007A7A0, __imp__sub_0007A7A0, dt_run_0007A7A0},
    {0x0007A7C0, __imp__sub_0007A7C0, dt_run_0007A7C0},
    {0x0007A7E0, __imp__sub_0007A7E0, dt_run_0007A7E0},
    {0x0007A800, __imp__sub_0007A800, dt_run_0007A800},
    {0x0007A810, __imp__sub_0007A810, dt_run_0007A810},
    {0x0007A970, __imp__sub_0007A970, dt_run_0007A970},
    {0x0007A9B0, __imp__sub_0007A9B0, dt_run_0007A9B0},
    {0x0007AB20, __imp__sub_0007AB20, dt_run_0007AB20},
    {0x0007AD60, __imp__sub_0007AD60, dt_run_0007AD60},
    {0x0007AEC0, __imp__sub_0007AEC0, dt_run_0007AEC0},
    {0x0007AF00, __imp__sub_0007AF00, dt_run_0007AF00},
    {0x0007AF60, __imp__sub_0007AF60, dt_run_0007AF60},
    {0x0007B1C0, __imp__sub_0007B1C0, dt_run_0007B1C0},
    {0x0007B200, __imp__sub_0007B200, dt_run_0007B200},
    {0x0007B210, __imp__sub_0007B210, dt_run_0007B210},
    {0x0007B7A0, __imp__sub_0007B7A0, dt_run_0007B7A0},
    {0x0007B880, __imp__sub_0007B880, dt_run_0007B880},
    {0x0007B900, __imp__sub_0007B900, dt_run_0007B900},
    {0x0007B910, __imp__sub_0007B910, dt_run_0007B910},
    {0x0007B950, __imp__sub_0007B950, dt_run_0007B950},
    {0x0007B980, __imp__sub_0007B980, dt_run_0007B980},
    {0x0007B9A0, __imp__sub_0007B9A0, dt_run_0007B9A0},
    {0x0007B9B0, __imp__sub_0007B9B0, dt_run_0007B9B0},
    {0x0007B9D0, __imp__sub_0007B9D0, dt_run_0007B9D0},
    {0x0007B9E0, __imp__sub_0007B9E0, dt_run_0007B9E0},
    {0x0007B9F0, __imp__sub_0007B9F0, dt_run_0007B9F0},
    {0x0007BA00, __imp__sub_0007BA00, dt_run_0007BA00},
    {0x0007BA10, __imp__sub_0007BA10, dt_run_0007BA10},
    {0x0007BA20, __imp__sub_0007BA20, dt_run_0007BA20},
    {0x0007BA30, __imp__sub_0007BA30, dt_run_0007BA30},
    {0x0007BC40, __imp__sub_0007BC40, dt_run_0007BC40},
    {0x0007BC50, __imp__sub_0007BC50, dt_run_0007BC50},
    {0x0007BC60, __imp__sub_0007BC60, dt_run_0007BC60},
    {0x0007BC70, __imp__sub_0007BC70, dt_run_0007BC70},
    {0x0007BC90, __imp__sub_0007BC90, dt_run_0007BC90},
    {0x0007BCA0, __imp__sub_0007BCA0, dt_run_0007BCA0},
    {0x0007BCE0, __imp__sub_0007BCE0, dt_run_0007BCE0},
    {0x0007BD00, __imp__sub_0007BD00, dt_run_0007BD00},
    {0x0007BD90, __imp__sub_0007BD90, dt_run_0007BD90},
    {0x0007BDC0, __imp__sub_0007BDC0, dt_run_0007BDC0},
    {0x0007BDE0, __imp__sub_0007BDE0, dt_run_0007BDE0},
    {0x0007BE00, __imp__sub_0007BE00, dt_run_0007BE00},
    {0x0007BE20, __imp__sub_0007BE20, dt_run_0007BE20},
    {0x0007BE50, __imp__sub_0007BE50, dt_run_0007BE50},
    {0x0007BEA0, __imp__sub_0007BEA0, dt_run_0007BEA0},
    {0x0007BEB0, __imp__sub_0007BEB0, dt_run_0007BEB0},
    {0x0007C110, __imp__sub_0007C110, dt_run_0007C110},
    {0x0007C130, __imp__sub_0007C130, dt_run_0007C130},
    {0x0007C1D0, __imp__sub_0007C1D0, dt_run_0007C1D0},
};

namespace a2_r17_t {
using namespace dt;
constexpr uint32_t kS4 = 0x001E7B0B, kS12 = 0x003E8B30;  // stand-ins popping 4 and 12 bytes
// an object whose vtable's slots are stand-ins (the slots the lists and handlers use)
inline uint32_t FakeObj() {
    const uint32_t o = Buf(0x10), vt = Buf(0x40);
    W32(o, vt);
    W32(vt + 0, kS4), W32(vt + 8, kS4), W32(vt + 0xC, kS4), W32(vt + 0x1C, kS4);
    W32(vt + 0x10, kS12), W32(vt + 0x18, kS12), W32(vt + 0x20, kS12);
    return o;
}
inline uint32_t MaybeBlock(uint32_t n) { return Rand() % 3 ? Buf(n) : 0u; }
// a NUL-terminated string of up to 20 letters
inline uint32_t Str() {
    const uint32_t s = Buf(0x20), n = Rand() % 21;
    for (uint32_t i = 0; i < n; i++) W8(s + i, uint8_t('a' + Rand() % 26));
    W8(s + n, 0);
    return s;
}
inline uint32_t Floats(uint32_t n) {
    const uint32_t p = Buf(4 * n);
    for (uint32_t i = 0; i < n; i++) WF(p + 4 * i, RandF(-100, 100));
    return p;
}
// a NAL codec: +0 the object with the channel mask (+0x54), +4 the track (first channel +0x24, count +0x28), +0xc a
// count
inline uint32_t Codec() {
    const uint32_t cd = Buf(0x10), obj = Buf(0x60), mask = Buf(0x10), tr = Buf(0x30);
    W32(obj + 0x54, mask), W32(tr + 0x24, Rand() % 40), W32(tr + 0x28, Rand() % 7);
    W32(cd, obj), W32(cd + 4, tr), W32(cd + 0xC, Buf(4));
    return cd;
}
inline void CaseAt(X86Context& c, uint8_t* base, uint32_t f) {
    for (const A2R17Fn& e : a2_r17_fns)
        if (e.a == f) return dt::Case(c, base, 0xE0000000u | f, e.orig, e.run);
}
}  // namespace a2_r17_t

DT_SUITE(a2_r17_ngl) {
    using namespace dt;
    using namespace a2_r17_t;
    X86Context c;
    Keep k1(0x0090259C, 4), k2(0x00903D10, 4), k3(0x00903D40, 4), k4(0x00902A88, 4), k5(0x00903D5C, 4);
    Keep k6(0x00902E64, 0x10), k7(0x00903C20, 0x24), k8(0x008A34D0, 8), k9(0x0090295C, 4), k10(0x00902970, 4);
    Keep k11(0x009025A8, 4), k12(0x009028E0, 4), k13(0x00903E80, 0x100), k14(0x00903D80, 0x100);
    Keep k15(0x008BB120, 4), k16(0x00909828, 0x14), k17(0x009098C8, 0xC);
    const uint32_t all[] = {
    0x00072AD0, 0x00072AF0, 0x00072B70, 0x00072CC0, 0x00072CF0, 0x00073A90, 0x00073AB0, 0x000744C0,
    0x00077850, 0x00077880, 0x00077AE0, 0x00077B00, 0x000792C0, 0x000792D0, 0x000792E0, 0x00079310,
    0x000793B0, 0x00079400, 0x00079410, 0x00079430, 0x00079450, 0x00079480, 0x000794B0, 0x000794C0,
    0x000797D0, 0x00079880, 0x0007A510, 0x0007A520, 0x0007A530, 0x0007A540, 0x0007A6B0, 0x0007A6E0,
    0x0007A700, 0x0007A730, 0x0007A750, 0x0007A780, 0x0007A7A0, 0x0007A7C0, 0x0007A7E0, 0x0007A800,
    0x0007A810, 0x0007A970, 0x0007A9B0, 0x0007AB20, 0x0007AD60, 0x0007AEC0, 0x0007AF00, 0x0007AF60,
    0x0007B1C0, 0x0007B200, 0x0007B210, 0x0007B7A0, 0x0007B880, 0x0007B900, 0x0007B910, 0x0007B950,
    0x0007B980, 0x0007B9A0, 0x0007B9B0, 0x0007B9D0, 0x0007B9E0, 0x0007B9F0, 0x0007BA00, 0x0007BA10,
    0x0007BA20, 0x0007BA30, 0x0007BC40, 0x0007BC50, 0x0007BC60, 0x0007BC70, 0x0007BC90, 0x0007BCA0,
    0x0007BCE0, 0x0007BD00, 0x0007BD90, 0x0007BDC0, 0x0007BDE0, 0x0007BE00, 0x0007BE20, 0x0007BE50,
    0x0007BEA0, 0x0007BEB0, 0x0007C110, 0x0007C130, 0x0007C1D0
    };
    for (int k = 0; k < 4000; k++) {
        const uint32_t f = k < 85 * 20 ? all[k % 85] : all[Rand() % 85];
        Reset();
        g_force = false;
        // the globals
        W32(0x00903D10, FakeObj()), W32(0x00903D40, FakeObj()), W32(0x00902A88, FakeObj());
        const uint32_t scene = Buf(0x320);
        W32(scene + 0x2D0, Buf(0x320));
        W32(0x0090259C, scene), W32(0x00903D5C, Rand());
        for (uint32_t i = 0; i < 0x10; i += 4) W32(0x00902E64 + i, Buf(0x40));
        for (uint32_t i = 0; i < 0x24; i += 4) W32(0x00903C20 + i, Rand());
        W32(0x0090295C, Rand() % 0x10000), W32(0x00902970, Rand());
        W32(0x009025A8, Buf(0x40) + Rand() % 16), W32(0x009028E0, Rand() % 3 ? Rand() % 100 : Rand());
        for (uint32_t i = 0; i < 0x14; i += 4) W32(0x00909828 + i, Rand() % 3 ? FakeObj() : 0u);
        W32(0x009098C8, Rand() % 3), W32(0x009098D0, Rand());
        // stand-in answers: blocks or 0 (the allocation in nglCreatePaletteFromDDS is never 0)
        for (int i = 0; i < 6; i++) g_seq.push_back(MaybeBlock(0x160));
        if (f == 0x00079310) g_seq[0] = Buf(0x160);
        std::vector<uint32_t> a = {Rand(), Rand(), Rand(), Rand(), Rand(), Rand(), Rand()};
        uint32_t ecx = Rand();
        switch (f) {
        case 0x00072AD0: case 0x00072AF0: a[0] = Buf(0x60); break;
        case 0x000744C0: a[0] = Buf(0x320), W32(a[0] + 0x2D0, Buf(0x320)); break;
        case 0x00077850: case 0x00077880: a[0] = Buf(4), a[1] = Buf(4); break;
        case 0x00077B00: a[0] = Rand() % 0x1000, a[1] = 1u << (Rand() % 8); break;
        case 0x000792E0: case 0x00079450: case 0x0007A6B0: case 0x0007A700: case 0x0007A750: case 0x0007A7A0:
        case 0x0007A7E0: case 0x00079310: case 0x000793B0: case 0x0007A540: a[0] = Buf(0x20); break;
        case 0x00079400: a[0] = Buf(0x140), W32(a[0] + 0x134, Buf(0x10)); break;
        case 0x00079410: a[0] = Buf(0x140), W32(a[0] + 0x13C, Buf(0x40)), a[1] = Rand() % 16; break;
        case 0x00079430: case 0x0007A730: case 0x0007A6E0: a[0] = Buf(0x150); break;
        case 0x000794C0: a[0] = Floats(0x20), W32(a[0] + 0x60, MaybeBlock(0x80)); break;
        case 0x000797D0: a[1] = Floats(4), a[2] = Floats(4); break;
        case 0x00079880: a[1] = Floats(4), a[2] = Bits(RandF(0, 100)), a[3] = Bits(RandF(0, 100)), a[4] = Floats(4); break;
        case 0x0007A7C0: case 0x0007A800: a[0] = MaybeBlock(0x150); break;
        case 0x0007A810: {
            // a file whose mesh nodes hold the key, one word off it, or another
            const uint32_t key = Buf(0x20), file = Buf(0x150), n = Rand() % 4;
            uint32_t next = 0;
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t node = Buf(0x14), mesh = Buf(0x20), r = Rand() % 3;
                if (r) {
                    for (uint32_t j = 0; j < 0x20; j += 4) W32(mesh + j, R32(key + j));
                    if (r == 2) W32(mesh + 4 * (Rand() % 8), Rand());
                }
                W32(node, mesh), W32(node + 0x10, next), next = node;
            }
            W32(file + 0x140, next);
            a[0] = key, a[1] = file;
            break;
        }
        case 0x0007A970: case 0x0007A9B0: {
            const uint32_t t = Buf(0x10);
            W32(t + 8, Buf(0x88 * 4)), ecx = Buf(8), W32(ecx + 4, t);
            a[0] = Buf(0x60), W32(a[0] + 0x5C, Rand() % 3 ? FakeObj() : 0u), a[1] = Rand() % 4;
            break;
        }
        case 0x0007AB20: {
            const uint32_t list = Buf(0xC), ng = Rand() % 4, groups = Buf(0xC * ng + 4);
            for (uint32_t g = 0; g < ng; g++) {
                const uint32_t nm = Rand() % 4, meshes = Buf(0x88 * nm + 4);
                for (uint32_t m = 0; m < nm; m++) W32(meshes + 0x88 * m + 4, Rand() % 3 ? Rand() : 0u);
                W32(groups + 0xC * g + 4, nm), W32(groups + 0xC * g + 8, meshes);
            }
            W32(list + 4, ng), W32(list + 8, groups);
            a[1] = list;
            break;
        }
        case 0x0007AD60: case 0x0007AF00: case 0x0007B950: case 0x0007BDE0: ecx = Buf(8), a[0] = Rand() % 4; break;
        case 0x0007AEC0: ecx = Buf(0x10), W32(ecx + 0xC, MaybeBlock(8)); break;
        case 0x0007B1C0: ecx = Buf(4), W32(ecx, Buf(0x40)), a[0] = Rand() % 16; break;
        case 0x0007B200: case 0x0007B210: a[0] = Buf(0x40); break;
        case 0x0007B880: a[0] = Str(); break;
        case 0x0007B910: a[0] = MaybeBlock(4); break;
        case 0x0007BC40: case 0x0007BC90: case 0x0007BCA0: ecx = Buf(0x100); break;
        case 0x0007BC50: ecx = Buf(0x100), W32(ecx + 0x64, Buf(20 * 8)), a[0] = Rand() % 8; break;
        case 0x0007BCE0: a[0] = Buf(0x10), a[1] = Buf(0x10); break;
        case 0x0007BD90: ecx = Buf(0x10), W32(ecx + 4, Rand() % 0x400), W32(ecx + 8, Rand() % 0x400), a[0] = Rand() % 0x200; break;
        case 0x0007BDC0: ecx = Buf(0x10); break;
        case 0x0007C110: a[0] = Buf(0x30), W32(a[0] + 0x28, Rand() % 4 ? Rand() % 6 : Rand()), a[1] = Buf(4); break;
        case 0x0007C130: case 0x0007C1D0: {
            // a data stream of small length words, an out pointer (or none) and a counter
            const uint32_t data = Buf(0x400);
            for (uint32_t i = 0; i < 0x400; i += 4) W32(data + i, Rand() % 16);
            const uint32_t cur = Buf(4), out = Buf(4);
            a[0] = Codec();
            if (f == 0x0007C130) {
                W32(cur, data + Rand() % 4), W32(out, Rand() % 4 ? Buf(0x40) + Rand() % 4 : 0u);
                a[1] = out, a[2] = cur;
            } else {
                W32(cur, Buf(4)), W32(out, Buf(0x40) + Rand() % 4);
                a[1] = cur, a[2] = out;
            }
            break;
        }
        default: break;
        }
        Frame(c, live, {a[0], a[1], a[2], a[3], a[4], a[5], a[6]});
        c.ecx = ecx;
        CaseAt(c, base, f);
    }
}
