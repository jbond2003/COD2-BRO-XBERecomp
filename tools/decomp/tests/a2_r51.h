// made-up cases for the functions of agent 2, round 51 (src/decomp/*/*_a2_r51.cpp): host sound, device, file and memory
// calls all stood in, so no host call runs, least of all twice. Every case is a soup frame with the function's own
// objects built by hand; calls through a vtable go to stood-in functions that pop as many bytes as the real slot does
// (kPop4 .. kPop10), what a real callee would fill in on the stack is there beforehand (Below), and XFileCreateMediaObjectAsync
// (0x3C7A83) hands out dt::g_out. The host's DirectSound and D3D functions are stood in by STANDIN_HOST, which needs the linker
// flags of all.cpp's "// link:" line: without them the suites that call them fail at once. A stand-in only test: it proves the code against made-up results of its callees.

DT_FN(000642C0) DT_FN(00064300) DT_FN(00064470) DT_FN(000778B0) DT_FN(0007AF70) DT_FN(0007B2A0) DT_FN(0009D5B0)
DT_FN(00093950) DT_FN(000939B0) DT_FN(000C1D60) DT_FN(000C3850) DT_FN(000C3D00) DT_FN(000C6790) DT_FN(000C7020)
DT_FN(000C7300) DT_FN(000C7490) DT_FN(000C7540) DT_FN(000C8FA0) DT_FN(000CBCE0) DT_FN(000CBE80) DT_FN(000CE070)
DT_FN(001FA400)

namespace dt_a2_r51 {
using namespace dt;
// stood-in functions by the bytes they pop, for made-up vtables and function pointers
constexpr uint32_t kPop0 = 0x0044ED20, kPop4 = 0x001E7CAC, kPop8 = 0x003C77EF, kPopC = 0x003C955D, kPop10 = 0x001E763A;
// globals set for a case and put back after it, last first
struct Globals {
    std::vector<Keep*> v;
    ~Globals() {
        while (!v.empty()) delete v.back(), v.pop_back();
        g_out = 0;
    }
    void Save(uint32_t a, uint32_t n) { v.push_back(new Keep(a, n)); }
    void Set(uint32_t a, uint32_t x) { Save(a, 4), W32(a, x); }
    void Set8(uint32_t a, uint32_t x) { Save(a, 1), W8(a, uint8_t(x)); }
};
inline uint32_t P() { return g_soup + (Rand() % 0x3F00 & ~3u); }  // a pointer into the soup
// n bytes below the frame set to small numbers (or random words): what the function finds in its locals
inline void Below(const X86Context& c, uint32_t n, uint32_t top = 0) {
    for (uint32_t i = 4; i <= n; i += 4) W32(c.esp - i, top ? Rand() % top : Rand());
}
inline void SetArg(const X86Context& c, uint32_t i, uint32_t v) { W32(c.esp + 4 * i, v); }  // stack argument i, from 1
inline void Seq(int n) {
    for (int i = 0; i < n; i++) g_seq.push_back(P());
}
// a list of 0 to 2 nodes of n random-float bytes linked at +0
template <typename Init>
uint32_t List(uint32_t n, Init init) {
    uint32_t head = 0;
    for (uint32_t k = Rand() % 3; k; k--) {
        const uint32_t a = Buf(n);
        for (uint32_t i = 0; i < n; i += 4) WF(a + i, RandF(-10.0f, 10.0f));
        init(a);
        W32(a, head), head = a;
    }
    return head;
}
inline uint32_t Floats(uint32_t n) {
    const uint32_t a = Buf(n);
    for (uint32_t i = 0; i < n; i += 4) WF(a + i, RandF(-10.0f, 10.0f));
    return a;
}
// false, with a BAD line, when this program was linked without the --wrap flags: a case would reach the host's sound or device
inline bool Ready() {
    if (HostStoodIn()) return true;
    std::fprintf(stderr, "DCHECK E003C955D BAD linked without STANDIN_HOST's --wrap flags (all.cpp), cases not run\n");
    return false;
}
}  // namespace dt_a2_r51

DT_SUITE(a2_r51_ngl) {
    using namespace dt_a2_r51;
    if (!Ready()) return;
    g_rng = 0xA2510001ull;  // the same cases whatever suites ran before
    X86Context c;
    for (int k = 0; k < 40; k++) {  // nglCheckResult
        Soup(), SoupFrame(c, live), SetArg(c, 1, Pick({0u, 0x88760827u, Rand()}));
        DT_CASE(c, base, 000642C0);
    }
    for (int k = 0; k < 40; k++) {  // nglResetDevice, nglSetBackBufferFormat
        Soup(), SoupFrame(c, live), Below(c, 0x80);
        Globals g;
        g.Set(0x902D84, P());
        for (uint32_t a : {0x902D60u, 0x902D64u, 0x902DD8u, 0x902DDCu, 0x902758u}) g.Set(a, Rand());
        g.Set(0x902874, Pick({0u, 1u, P()}));
        if (k & 1) DT_CASE(c, base, 00064300);
        else DT_CASE(c, base, 00064470);
    }
    for (int k = 0; k < 400; k++) {  // nglSetFrameMemorySize
        Soup(), SoupFrame(c, live);
        SetArg(c, 1, Rand() % 7), SetArg(c, 2, Pick({0u, 16u, 32u, 5u, 6u, Rand()})), SetArg(c, 3, Pick({0u, 1u, 0x100u}));
        Globals g;
        g.Set(0x902874, Pick({0u, 1u}));
        for (uint32_t a : {0x903C88u, 0x903C8Cu, 0x903C90u, 0x903C18u, 0x903C30u, 0x903C40u, 0x903C28u, 0x903C48u, 0x903C4Cu,
                           0x903C50u, 0x903C54u, 0x9025A4u})
            g.Set(a, Rand());
        // sizes from a few values, so that a new total often equals the one there already, or is 0
        const uint32_t few = Rand() % 3 ? 16u : 0u;
        for (uint32_t a : {0x9025ACu, 0x903C44u, 0x903C14u, 0x903C1Cu, 0x903C2Cu}) g.Set(a, Pick({0u, few, few}));
        g.Set(0x903C3C, Pick({0u, 16u, 32u, 48u, 64u, 80u}));
        g.Set(0x903C24, Pick({0u, 16u, 32u, 48u, 64u, 80u}));
        g.Set(0x903C38, MaybeZero(P())), g.Set(0x903C20, MaybeZero(P()));
        DT_CASE(c, base, 000778B0);
    }
    for (int k = 0; k < 120; k++) {  // nglCreatePalette
        Soup(), SoupFrame(c, live), Seq(6);
        SetArg(c, 2, Pick({0x20u, 0x40u, 0x80u, 0x100u, 0x10u, 0x30u, 0x200u, Rand()})), SetArg(c, 3, MaybeZero(P()));
        DT_CASE(c, base, 0007AF70);
    }
    for (int k = 0; k < 120; k++) {  // nglSwizzleTextureLevels
        Soup(), SoupFrame(c, live), Below(c, 0x40, 0x60), Seq(24);
        const uint32_t d = Buf(0x40), texels = Buf(4);
        W32(d + 8, Pick({0xCu, 0xEu, 0xFu, 6u, 7u, 0x12u, 0u}));
        W32(d + 4, Pick({0u, 0x10000000u, Rand()})), W32(d + 0x18, Rand() % 4), W32(d + 0x30, P());
        W32(texels, P());
        SetArg(c, 1, d), SetArg(c, 2, texels);
        DT_CASE(c, base, 0007B2A0);
    }
    for (int k = 0; k < 400; k++) {  // nglQuadBatch_SetMaterial
        Soup(), SoupFrame(c, live);
        const uint32_t ref = Pick({0u, 0x80u, Rand()}), byte = Rand() & 0xFF;
        SetArg(c, 2, Pick({0u, 1u, 2u, 3u, 4u, Rand()})), SetArg(c, 3, byte | (Rand() << 8)), SetArg(c, 4, ref);
        Globals g;
        for (uint32_t a : {0x3F8320u, 0x3F5C68u, 0x3F5C6Cu, 0x3F8498u, 0x902FF0u, 0x902FF4u, 0x902FF8u}) g.Set(a, Rand());
        g.Set(0x909F50, Pick({0u, 0u, 1u, Rand()}));
        g.Set8(0x902F64, Rand() % 3), g.Set8(0x902F58, Rand() % 3), g.Set8(0x902F93, Pick({byte, Rand()}));
        g.Set(0x902F5C, Pick({0x204u, 0x203u, Rand()})), g.Set(0x902F60, Pick({ref, Rand()})), g.Set(0x902FAC, Rand() % 2);
        g.Set(0x902F78, Pick({0x8006u, 0x800Bu, Rand()})), g.Set(0x902F68, Pick({0x302u, 1u, Rand()}));
        g.Set(0x902F6C, Pick({0x303u, 1u, Rand()}));
        DT_CASE(c, base, 0009D5B0);
    }
}

DT_SUITE(a2_r51_mem) {
    using namespace dt_a2_r51;
    g_rng = 0xA2510002ull;
    X86Context c;
    for (int k = 0; k < 120; k++) {  // Mem_AlignedAlloc, with and without a hook
        Soup(), SoupFrame(c, live), SetArg(c, 3, Pick({0u, 0x10000u, 0x20000u, 0x30000u, 0x40000u, Rand()}));
        Globals g;
        g.Set(0x9098C4, Rand() % 4 ? Rand() : 0xFFFFFFFFu), g.Set(0x9098E8, Pick({0u, 0u, 0u, kPop0}));
        DT_CASE(c, base, 00093950);
    }
    for (int k = 0; k < 120; k++) {  // Mem_AlignedFree: nothing, a heap block at any alignment, a physical one, a hook
        Soup(), SoupFrame(c, live), SetArg(c, 1, Pick({0u, 0x909904u + Rand() % 0x40, 0x90A8E0u, 0x80000000u | Rand(), 0xF0000000u}));  // (heap: a word of .data before it)
        Globals g;
        g.Set(0x9098C4, Rand() % 4 ? Rand() : 0u), g.Set(0x9098EC, Pick({0u, 0u, 0u, kPop0}));
        DT_CASE(c, base, 000939B0);
    }
}

DT_SUITE(a2_r51_phys) {
    using namespace dt_a2_r51;
    g_rng = 0xA2510003ull;
    X86Context c;
    for (int k = 0; k < 400; k++) {  // PhysIsland_Step: every list 0 to 2 long
        Soup(), SoupFrame(c, live);
        // the x87 stack a stood-in float callee leaves: one value whichever slot is read
        const double st = double(RandF(-10.0f, 10.0f));
        for (double& x : c.st) x = st;
        const uint32_t step = Floats(0x20), island = Buf(0x300);
        const uint32_t now = Rand() % 2, bodies_asleep = Rand() % 2;
        W32(step, now), W32(step + 4, Rand());
        if (k % 8 == 0) WF(step + 0x18, OddFloat());
        // a kept impulse {time, value}: of this step or an older one
        const auto kept = [&](uint32_t a) {
            const uint32_t p = Floats(0x10);
            W32(p, Rand() % 2), W32(a, p);
        };
        const auto row = [&](uint32_t a) {  // limits often crossed, sometimes odd
            WF(a + 0x60, k % 5 ? RandF(-20.0f, 5.0f) : OddFloat()), WF(a + 0x64, k % 5 ? RandF(-5.0f, 20.0f) : OddFloat());
        };
        W32(island + 0x2C0, List(0x40, [&](uint32_t a) {
                const uint32_t b = Floats(0x180);
                W32(b + 0x144, bodies_asleep || Rand() % 2 ? Rand() | 4 : Rand() & ~4u), W32(a + 0x34, b);
            }));
        W32(island + 0x2CC, List(0xA0, [&](uint32_t a) {
                W32(a + 0x8C, Rand()), W32(a + 0x90, Floats(0x70)), kept(a + 0x9C), row(a);
            }));
        W32(island + 0x2D8, List(0x10, [&](uint32_t) {}));
        W32(island + 0x2E4, List(0xA0, [&](uint32_t a) {
                const uint32_t x = Floats(0x40), y = Floats(0x40);
                W32(x + 0x34, Floats(0xF0)), W32(y + 0x34, Floats(0xF0));
                W32(a + 0x8C, x), W32(a + 0x90, Pick({0u, y})), kept(a + 0x94), row(a);
            }));
        W32(island + 0x2F0, List(0xC0, [&](uint32_t a) {
                const uint32_t x = Floats(0xA0), y = Floats(0xA0);
                kept(a + 0xAC), kept(x + 0x9C), kept(y + 0x9C), W32(a + 0xB0, MaybeZero(x)), W32(a + 0xB4, MaybeZero(y));
            }));
        c.ecx = island, SetArg(c, 1, step);
        Globals g;
        g.Set(0x90A85C, Pick({0u, 0u, 1u}));
        for (uint32_t a : {0x90A860u, 0x90A858u, 0x90A864u, 0x90A86Cu, 0x90A868u, 0x90A870u}) g.Set(a, Rand());
        DT_CASE(c, base, 000C1D60);
    }
}

DT_SUITE(a2_r51_snd) {
    using namespace dt_a2_r51;
    if (!Ready()) return;
    g_rng = 0xA2510004ull;
    X86Context c;
    constexpr uint32_t kPending = 0x8000000A;
    // a COM object: its vtable's slots given by the bytes they pop
    const auto object = [&](std::initializer_list<uint32_t> slots) {
        const uint32_t o = Buf(0x10), v = Buf(0x30);
        uint32_t i = 0;
        for (uint32_t s : slots) W32(v + 4 * i++, s);
        W32(o, v);
        return o;
    };
    // AddRef, Release, GetInfo, GetStatus, Process, Discontinuity, Flush, Seek, GetLength, DoWork
    const auto media = [&] { return object({kPop4, kPop4, kPop8, kPop8, kPopC, kPop4, kPop4, kPop10, kPop8, kPop4}); };
    for (int k = 0; k < 60; k++) {  // SndSys_Init
        Soup(), SoupFrame(c, live), Seq(8);
        g_seq[0] = Pick({0u, 5u, 0x8007000Eu});
        Globals g;
        g.Set(0x90A890, Pick({0u, 0u, 0u, P()}));
        for (uint32_t a : {0x90A894u, 0x90A898u, 0x90A8DCu, 0x90A90Cu, 0x8BD654u, 0x8BD658u}) g.Set(a, Rand());
        g.Set(0x90A89C, P()), g.Set(0x90A8A0, P());
        DT_CASE(c, base, 000C3850);
    }
    for (int k = 0; k < 400; k++) {  // SndVoice_Create
        Soup(), SoupFrame(c, live);
        const uint32_t e = Buf(0x30);
        kernel::G<uint16_t>(e + 0x20) = uint16_t(Pick({0u, 22050u, 48000u, Rand()}));
        W8(e + 5, uint8_t(Rand())), W32(e + 0x14, MaybeZero(P()));
        const uint32_t pool = Rand() % 6 ? Buf(0x400) : 0, index = pool ? Rand() % 4 : 0;
        g_seq = {Rand() % 8 ? e : 0u, Rand(), Rand() % 8 ? index : 0xFFFFFFFFu, Pick({0xFFFFu, 0x1FFFFu, Rand()}),
                 Pick({0xFFFFu, 0x1FFFFu, Rand()}), Rand()};
        SetArg(c, 2, Pick({0u, 1u}));
        Globals g;
        g.Set(0x90A8E0, pool);
        DT_CASE(c, base, 000C3D00);
    }
    for (int k = 0; k < 200; k++) {  // SndVoice_SetMixBins: 1, 2, 6 and other channel counts, stream and buffer
        Soup(), SoupFrame(c, live);
        const uint32_t v = Buf(0x70), info = Buf(0xD0);
        W8(info + 0xC4, uint8_t(Pick({0u, 1u, 0x80u, 3u, 0x24u, 0x3Fu, 0xFCu, 7u, 0xFFu, Rand()})));
        W32(v + 0x68, info), c.esi = v, c.ecx = Pick({0u, 1u, Rand()});
        DT_CASE(c, base, 000C6790);
    }
    // a sound's description: +4 the codec (1 and 2 PCM, 5 ADPCM), +6 its channel bits
    const auto sound = [&](uint32_t codec) {
        const uint32_t s = Buf(0x30);
        W8(s + 4, uint8_t(codec)), W8(s + 6, uint8_t(Pick({0u, 1u, 3u, 0x3Fu, 7u, Rand()})));
        W32(s + 0x24, P());
        return s;
    };
    for (int k = 0; k < 400; k++) {  // SndStream_SetFormat
        Soup(), SoupFrame(c, live), Below(c, 0x40), Seq(16);
        const uint32_t s = Buf(0x70), info = Buf(0xD0), codec = Pick({1u, 2u, 5u, 5u, 0u, 3u});
        const bool old = Rand() % 2;
        W32(s + 0x2C, old ? media() : 0u), g_out = media();
        const uint32_t channels = Pick({1u, 2u, 6u, 3u, 0u});
        W16(c.esp - 0x12, uint16_t(channels));  // the format's channel count, made by the stood-in XAudioCreate..Format
        const bool known = codec == 1 || codec == 2 || codec == 5, bins = channels == 1 || channels == 2 || channels == 6;
        g_seq[old + 2 * known + 1 + bins + 1] = Pick({0u, 0u, 1u, 0x80004005u});  // XFileCreateMediaObjectAsync's result
        c.ecx = s, SetArg(c, 1, info), SetArg(c, 2, sound(codec));
        DT_CASE(c, base, 000C7020);
        g_out = 0;
    }
    for (int k = 0; k < 400; k++) {  // SndVoice_SetupBuffer
        Soup(), SoupFrame(c, live);
        const uint32_t v = Buf(0x70), info = Buf(0xD0);
        W8(info + 0xC3, uint8_t(Rand() % 4 ? Rand() & ~2u : Rand()));
        c.ecx = v, c.edi = sound(Pick({0u, 1u, 2u, 5u, 5u, 3u, 0x80u, Rand()})), SetArg(c, 1, info);
        if (k % 20 == 0) c.edi = 0;  // no sound: the fields are read from address 0 on, zeros here
        DT_CASE(c, base, 000C7300);
    }
    for (int k = 0; k < 20; k++) {  // SndSys_InitDirectSound
        Soup(), SoupFrame(c, live);
        Globals g;
        g.Set(0x911540, P()), g.Set(0x8BFD68, Rand()), g.Set(0x3E45F4, Rand());
        DT_CASE(c, base, 000C7490);
    }
    for (int k = 0; k < 800; k++) {  // SndStream_Update: cut off at the 30th call where no read ever stays pending
        Soup(), SoupFrame(c, live), Below(c, 0x60);
        const uint32_t s = Buf(0x70), info = Buf(0xD0);
        W32(c.esp - 0x20, Rand() % 6 ? Rand() | 2 : Rand() & ~2u);  // the media object's status
        W32(c.esp - 0x1C, Rand() % 3 ? Rand() & ~0x10000u : Rand() | 0x10000u);  // the DirectSound stream's
        W32(s + 0x2C, media()), W32(s + 0x30, media()), W32(s + 0x68, info);
        for (uint32_t p : {0u, 0xCu}) W32(s + 0x38 + p, Pick({kPending, 0u, 0u})), W32(s + 0x3C + p, Rand() % 3 ? 0u : 1u);
        W32(s + 0x5C, Pick({0xFFFFFFFFu, 0u, 1u})), W32(s + 0x58, Pick({0u, Rand()}));
        W8(info + 0xC0, uint8_t(Pick({2u, 4u, 4u, 4u, 3u, 6u})));
        for (int i = 0; i < 32; i++) g_seq.push_back(Rand() % 6 ? Rand() >> 1 : 0x80004005u);
        g_end_after = 30;
        c.ecx = s;
        DT_CASE(c, base, 000C7540);
    }
    for (int k = 0; k < 800; k++) {  // SndBank_PollLoad
        Soup(), SoupFrame(c, live);
        const uint32_t l = Buf(0x30), h = Buf(0x20);
        std::memcpy(&kernel::G<uint8_t>(h), &kernel::G<uint8_t>(0x7CE6BC), 6);  // the header's mark, then its version
        W8(h + 6, '1'), W8(h + 7, '1');
        if (Rand() % 4 == 0) W8(h + Rand() % 8, uint8_t(Rand()));
        W32(h + 0x14, Pick({0u, 1u, 0x1000u, Rand()}));
        W32(l, Pick({0x100u, 0u, 1u, 2u, 3u, 3u, 3u, 4u, 5u, 7u, 8u, 0xBu, 0xFFFFFFFFu})), W32(l + 8, Pick({0xFFFFFFFFu, Rand()}));
        W32(l + 0x18, h), W32(l + 0x20, MaybeZero(P())), W32(l + 0x24, MaybeZero(Rand()));
        for (int i = 0; i < 16; i++) g_seq.push_back(Pick({0xFFFFFFFFu, 0xFFFFFFFFu, 0u, P()}));
        SetArg(c, 1, l);
        DT_CASE(c, base, 000C8FA0);
    }
}

DT_SUITE(a2_r51_movie) {
    using namespace dt_a2_r51;
    if (!Ready()) return;
    g_rng = 0xA2510005ull;
    X86Context c;
    for (int k = 0; k < 200; k++) {  // Movie_ReadHeader
        Soup(), SoupFrame(c, live);
        const uint32_t m = Buf(0x120), v = Buf(0x20), h = Buf(0x400);
        W32(m, v), W32(v + 0xC, kPop0);
        W32(h + 4, Pick({0u, 0x1000u, 0xFFFFFu, 0x100000u, Rand() >> 1}));  // never below 0, where the game's loop has no end
        W8(h + 0xE, uint8_t(Pick({1u, 3u, 7u, 0u, 2u, Rand()})));
        g_seq = {h, Rand() % 6 ? 0x400u : Rand(), Rand()};
        SetArg(c, 2, Rand() % 2), c.ecx = m;
        DT_CASE(c, base, 000CBCE0);
    }
    for (int k = 0; k < 200; k++) {  // Movie_StartAudio
        Soup(), SoupFrame(c, live), Below(c, 0x20);
        const uint32_t m = Buf(0x150);
        W8(m + 0x148, uint8_t(Rand() % 5)), c.ecx = m;
        const double st = k % 4 == 0 ? double(OddFloat()) : double(RandF(-0.2f, 1.5f));
        for (double& x : c.st) x = st;  // the master volume, whichever slot is read
        Globals g;
        g.Set(0x920850, P()), g.Set(0x92084C, Rand());
        DT_CASE(c, base, 000CBE80);
    }
    for (int k = 0; k < 60; k++) {  // SndSys_InitDevice
        Soup(), SoupFrame(c, live), Below(c, 0x60);
        g_seq = {Pick({0u, 0u, 1u, 0x80004005u}), Pick({0u, 0u, 1u, 0x8007000Eu}), Buf(0x12000), Rand(), Rand(), Rand(), Pick({1u, 3u}), Rand()};
        Globals g;
        g.Set(0x920850, P()), g.Set(0x920848, Rand());
        DT_CASE(c, base, 000CE070);
    }
}

DT_SUITE(a2_r51_thread) {
    using namespace dt_a2_r51;
    g_rng = 0xA2510006ull;
    X86Context c;
    for (int k = 0; k < 20; k++) {  // Scr_ThreadEntry: a thread that ends, and one killed while it waits
        Soup(), SoupFrame(c, live);
        const uint32_t t = Buf(0x10), v = Buf(0x10);
        W32(t, v), W32(v + 4, kPop0), c.ecx = t;
        Globals g;
        g.Save(live.fs_base, 4);
        g_end_after = k & 1;
        DT_CASE(c, base, 001FA400);
    }
}

// ---- wrapped: two functions whose address the port's own code sits on (src/game), calling the original in its middle:
// nglListAddText (0x661C0, src/game/menu_mouse.cpp) and nglGetBackBufferTexture (0x6AAE0, src/game/movies.cpp). A
// DECOMP_FUNC would define their symbol twice, so the decompiled bodies are here only, given to the checker directly.
#include "decomp/regs.h"
X86_EXTERN_FUNC(__imp__sub_000661C0);
X86_EXTERN_FUNC(__imp__sub_0006AAE0);

namespace decomp::a2_r51 {
using namespace decomp::regs;

// nglListAddText (000661C0): (font, text, x, y, z, colour, scale x, scale y) a text node (vtable 0x7BD0CC) put in the scene arena (0x9025A8) with a copy of the text (nglAllocSceneMemory) and added to the translucent list (nglListAddTranslucent, sorted by z); nothing without text, font or font texture (+0x24)
inline void nglListAddText(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x90259Cu);  // 000661C0 mov eax, [0x0090259C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x3B8u)));  // 000661C5 mov cl, byte ptr [eax+0x3B8]
    if ((c.ecx & 0xFF) != 0) {  // 000661CD jz 0x000661D9
        Push(c, 0x0u);  // 000661CF push 0x00
        CallAt(c, 0x0005FC90, 0x000661D6);  // 000661D1 call 0x0005FC90
        c.esp = c.esp + 0x4u;  // 000661D6 add esp, 0x04
    }
    Push(c, c.edi);  // 000661D9 push edi
    c.edi = R32(c.esp + 0xCu);  // 000661DA mov edi, [esp+0x0C]
    if (c.edi == 0) goto loc_000662B2;  // 000661E0 jz 0x000662B2
    if (uint32_t(R8(c.edi)) == 0x0u) goto loc_000662B2;  // 000661E9 jz 0x000662B2
    Push(c, c.ebp);  // 000661EF push ebp
    c.ebp = R32(c.esp + 0xCu);  // 000661F0 mov ebp, [esp+0x0C]
    if (c.ebp == 0) goto loc_000662B1;  // 000661F6 jz 0x000662B1
    c.eax = R32(c.ebp + 0x24u);  // 000661FC mov eax, [ebp+0x24]
    if (c.eax == 0) goto loc_000662B1;  // 00066201 jz 0x000662B1
    Push(c, c.ebx);  // 00066207 push ebx
    c.ebx = R32(0x9025A8u);  // 00066208 mov ebx, [0x009025A8]
    c.ebx = c.ebx + 0xFu;  // 0006620E add ebx, 0x0F
    c.ebx = c.ebx & 0xFFFFFFF0u;  // 00066211 and ebx, 0xFFFFFFF0
    ua = c.ebx;
    c.ecx = c.ebx + 0x2Cu;  // 00066214 lea ecx, [ebx+0x2C]
    W32(0x9025A8u, c.ecx);  // 00066217 mov [0x009025A8], ecx
    if (ua == 0) goto loc_000662B0;  // 0006621D jz 0x000662B0
    c.eax = c.edi;  // 00066223 mov eax, edi
    W32(c.ebx, 0x7BD0CCu);  // 00066225 mov dword ptr [ebx], 0x7BD0CC
    W32(c.ebx, 0x7BD0CCu);  // 0006622B mov dword ptr [ebx], 0x7BD0CC
    c.edx = c.eax + 0x1u;  // 00066231 lea edx, [eax+0x01]
loc_00066234:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00066234 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00066236 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00066234;  // 00066239 jnz 0x00066234
    Push(c, c.esi);  // 0006623B push esi
    c.eax = c.eax - c.edx;  // 0006623C sub eax, edx
    c.esi = c.eax + 0x1u;  // 0006623E lea esi, [eax+0x01]
    Push(c, 0x10u);  // 00066241 push 0x10
    Push(c, c.esi);  // 00066243 push esi
    CallAt(c, 0x0001B930, 0x00066249);  // 00066244 call 0x0001B930
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00066249 movss xmm0, dword ptr [esp+0x24]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0006624F movss xmm1, dword ptr [esp+0x34]
    c.ecx = c.esi;  // 00066255 mov ecx, esi
    c.edx = c.ecx;  // 00066257 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 00066259 shr ecx, 0x02
    c.esi = c.edi;  // 0006625C mov esi, edi
    W32(c.ebx + 0xCu, c.eax);  // 0006625E mov [ebx+0x0C], eax
    c.edi = c.eax;  // 00066261 mov edi, eax
    c.eax = R32(c.esp + 0x30u);  // 00066263 mov eax, [esp+0x30]
    x86_rep_movs(c, kernel::g_base, 4);  // 00066267 rep movsd
    c.ecx = c.edx;  // 00066269 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0006626B and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0006626E rep movsb
    W32(c.ebx + 0x14u, c.xmm[0].u[0]);  // 00066270 movss [ebx+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00066275 movss xmm0, dword ptr [esp+0x28]
    W32(c.ebx + 0x18u, c.xmm[0].u[0]);  // 0006627B movss [ebx+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00066280 movss xmm0, dword ptr [esp+0x2C]
    W32(c.ebx + 0x20u, c.xmm[1].u[0]);  // 00066286 movss [ebx+0x20], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0006628B movss xmm1, dword ptr [esp+0x38]
    Push(c, c.ebx);  // 00066291 push ebx
    W32(c.ebx + 0x10u, c.ebp);  // 00066292 mov [ebx+0x10], ebp
    W32(c.ebx + 0x28u, c.eax);  // 00066295 mov [ebx+0x28], eax
    W32(c.ebx + 0x1Cu, c.xmm[0].u[0]);  // 00066298 movss [ebx+0x1C], xmm0
    W32(c.ebx + 0x24u, c.xmm[1].u[0]);  // 0006629D movss [ebx+0x24], xmm1
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 000662A2 movss [ebx+0x08], xmm0
    CallAt(c, 0x00046CA0, 0x000662AC);  // 000662A7 call 0x00046CA0
    c.esp = c.esp + 0xCu;  // 000662AC add esp, 0x0C
    c.esi = Pop(c);  // 000662AF pop esi
loc_000662B0:
    c.ebx = Pop(c);  // 000662B0 pop ebx
loc_000662B1:
    c.ebp = Pop(c);  // 000662B1 pop ebp
loc_000662B2:
    c.edi = Pop(c);  // 000662B2 pop edi
    return Ret(c);  // 000662B3 ret
}

// nglGetBackBufferTexture (0006AAE0): the back buffer texture record (0x902D50) with its surface (0x902D84) let go (D3DResource_Release) and taken again (D3DDevice_GetBackBuffer2 of buffer 0)
inline void nglGetBackBufferTexture(X86Context& c) {
    c.eax = R32(0x902D84u);  // 0006AAE0 mov eax, [0x00902D84]
    c.ecx = R32(c.eax);  // 0006AAE5 mov ecx, [eax]
    Push(c, c.esi);  // 0006AAE7 push esi
    Push(c, c.ecx);  // 0006AAE8 push ecx
    CallAt(c, 0x003E7EF0, 0x0006AAEE);  // 0006AAE9 call 0x003E7EF0
    c.esi = R32(0x902D84u);  // 0006AAEE mov esi, [0x00902D84]
    Push(c, 0x0u);  // 0006AAF4 push 0x00
    CallAt(c, 0x003E5720, 0x0006AAFB);  // 0006AAF6 call 0x003E5720
    W32(c.esi, c.eax);  // 0006AAFB mov [esi], eax
    c.eax = 0x902D50u;  // 0006AAFD mov eax, 0x902D50
    c.esi = Pop(c);  // 0006AB02 pop esi
    return Ret(c);  // 0006AB03 ret
}

inline void Run_000661C0(X86Context& ctx, uint8_t*) {
    Entry entry(ctx);
    nglListAddText(ctx);
}
inline void Run_0006AAE0(X86Context& ctx, uint8_t*) {
    Entry entry(ctx);
    nglGetBackBufferTexture(ctx);
}
}  // namespace decomp::a2_r51

DT_SUITE(a2_r51_wrapped) {
    using namespace dt_a2_r51;
    if (!Ready()) return;
    g_rng = 0xA2510007ull;
    X86Context c;
    for (int k = 0; k < 400; k++) {  // nglListAddText
        Soup(), SoupFrame(c, live), Seq(4);
        const uint32_t scene = Buf(0x3C0), font = Buf(0x30), text = Buf(0x80);
        W8(scene + 0x3B8, uint8_t(Rand() % 2)), W32(font + 0x24, Rand() % 6 ? P() : 0u);
        const uint32_t n = Rand() % 0x40;
        for (uint32_t i = 0; i < n; i++) W8(text + i, uint8_t(0x20 + Rand() % 0x5F));
        W8(text + n, 0);
        SetArg(c, 1, Rand() % 8 ? font : 0u), SetArg(c, 2, Rand() % 8 ? text : 0u);
        for (uint32_t i = 3; i <= 8; i++)
            if (i != 6) SetArg(c, i, Bits(RandF(-1000.0f, 1000.0f)));
        Globals g;
        g.Set(0x90259C, scene), g.Set(0x9025A8, Rand() % 8 ? P() + Rand() % 4 : 0u);
        dt::Case(c, base, 0xE00661C0u, __imp__sub_000661C0, decomp::a2_r51::Run_000661C0);
    }
    for (int k = 0; k < 20; k++) {  // nglGetBackBufferTexture
        Soup(), SoupFrame(c, live);
        Globals g;
        g.Set(0x902D84, P());
        dt::Case(c, base, 0xE006AAE0u, __imp__sub_0006AAE0, decomp::a2_r51::Run_0006AAE0);
    }
}
