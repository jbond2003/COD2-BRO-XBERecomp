// made-up cases for the functions of agent 1, round 86: functions dropped earlier because they read the time stamp
// counter, call the host or never return. The counter's values come from the case (dt::g_clock), chosen so that the
// branches on the time passed go both ways, with the low 32 bits wrapping round in some. Every callee is stood in, also
// those the port or the runtime provides (R86_STAND below); objects have made-up vtables whose slots are stood-in
// functions of the right pop count, every other slot another one, so a call through a wrong slot shows in the log.

// a stand-in for a callee that src/game or the runtime defines (or for a decompiled one that needs an effect), put in
// by the linker (the "// link:" line of all.cpp); on only while a case of this file sets g_on. The call's number is kept
// in guest memory, so both runs count the same.
namespace r86 {
inline bool g_on = false;
// R86_STAND_ALL=1: on for every case (autotest's search too)
inline bool On() {
    static const bool all = std::getenv("R86_STAND_ALL") != nullptr;
    return (g_on || all) && dt::g_stand;
}
inline void (*g_effect)(X86Context& c, uint32_t fn, uint32_t n) = nullptr;
inline uint32_t Counter() { return dt::g_scratch + 0xFF8; }  // past the last log entry
inline void Stand(X86Context& c, uint32_t fn, uint32_t pop) {
    const uint32_t n = dt::R32(Counter());
    dt::W32(Counter(), n + 1);
    const uint32_t eax = c.eax;
    dt::Log(c, fn);
    if (g_effect) {
        const uint32_t r = c.eax;
        c.eax = eax;
        g_effect(c, fn, n);
        c.eax = r;
    }
    c.esp += 4 + pop;
}
}  // namespace r86
#define R86_STAND(addr, pop)                                                                                  \
    extern "C" __attribute__((weak)) void __real_sub_##addr(X86Context& __restrict ctx, uint8_t* base);        \
    extern "C" void __wrap_sub_##addr(X86Context& __restrict ctx, uint8_t* base) {                            \
        if (!r86::On() || dt::g_testing == 0x##addr) return __real_sub_##addr(ctx, base);      \
        r86::Stand(ctx, 0x##addr, pop);                                                                       \
    }
R86_STAND(001E6D5C, 8)  // XLaunchNewImageA (path, launch data)
// (D3DDevice_PersistDisplay, 003E6720, is stood in by STANDIN_HOST in standins.h)
R86_STAND(002984F0, 4)  // Zone_FindByHash (eax the table)
R86_STAND(002FC540, 0)  // Scr_DestroyThreadContents (edi the thread)
R86_STAND(002FE100, 0)  // Scr_ResumeThread (eax the thread)
R86_STAND(002A70C0, 0)  // Com_Frame
R86_STAND(00201E90, 4)  // the actor's goal radius (xmm0), which may give up the goal
R86_STAND(002CD450, 0)  // CL_CreateNewCommands, which may end the connection
// The client's screen update (0x2F1E60), called from the same object file as its own weak definition, which the linker
// does not redirect: the port's version (src/game/fov.cpp) runs, with the game's own inside it stood in and the port's
// once a frame host work (menus, prompts, hints, settings, commands), which cannot be put back, left out. Its field of
// view part does nothing with cg_fov's value (0x94C3E8) at 0, which the cases set.
extern "C" __attribute__((weak)) void __real___imp__sub_002F1E60(X86Context& __restrict ctx, uint8_t* base);
extern "C" void __wrap___imp__sub_002F1E60(X86Context& __restrict ctx, uint8_t* base) {
    if (!r86::On()) return __real___imp__sub_002F1E60(ctx, base);
    r86::Stand(ctx, 0x002F1E60, 0);
}
#define R86_HOST(name)                                                       \
    extern "C" __attribute__((weak)) void __real_##name(void* a);            \
    extern "C" void __wrap_##name(void* a) {                                 \
        if (!r86::On()) __real_##name(a);                                    \
    }
R86_HOST(_ZN4game13WideNextFrameEv)
R86_HOST(_ZN4game13UpdatePromptsEv)
R86_HOST(_ZN4game11UpdateHintsER10X86Context)
R86_HOST(_ZN4game16UpdatePcSettingsER10X86Context)
R86_HOST(_ZN4game17UpdateGameOptionsER10X86Context)
R86_HOST(_ZN4game11RunCommandsER10X86Context)

namespace r86 {
using namespace dt;
constexpr uint32_t kPop0 = 0x0005E730, kPop4 = 0x002C8C20, kPop8 = 0x00012320, kOther = 0x00064560;
constexpr uint64_t kMs = 733333;  // counter ticks in a millisecond

// globals set for a case and put back after it, the last set first
struct Globals {
    std::vector<std::pair<uint32_t, std::vector<uint8_t>>> k;
    void keep(uint32_t a, uint32_t n) {
        std::vector<uint8_t> v(n);
        std::memcpy(v.data(), &kernel::G<uint8_t>(a), n);
        k.emplace_back(a, std::move(v));
    }
    void w(uint32_t a, uint32_t v) { keep(a, 4), W32(a, v); }
    void f(uint32_t a, float v) { w(a, Bits(v)); }
    void b(uint32_t a, uint8_t v) { keep(a, 1), W8(a, v); }
    ~Globals() {
        for (size_t i = k.size(); i--;) std::memcpy(&kernel::G<uint8_t>(k[i].first), k[i].second.data(), k[i].second.size());
    }
};
// an object of n random bytes whose vtable has fn at each given slot offset and another stood-in function elsewhere
inline uint32_t Object(uint32_t n, std::initializer_list<std::pair<uint32_t, uint32_t>> slots) {
    const uint32_t vt = Buf(0x100), o = Buf(n);
    for (uint32_t i = 0; i < 0x100; i += 4) W32(vt + i, kOther);
    for (auto [at, fn] : slots) W32(vt + at, fn);
    W32(o, vt);
    return o;
}
// a cvar whose integer (+0x20) and float (+0x1C) are v, behind the pointer at a
inline void Cvar(Globals& g, uint32_t a, int32_t v) {
    const uint32_t c = Buf(0x40);
    W32(c + 0x20, uint32_t(v)), WF(c + 0x1C, float(v));
    g.w(a, c);
}
inline void Start() {
    Reset(), W32(Counter(), 0), g_effect = nullptr, g_force = false, g_ret_mask_eax = g_ret_mask_xmm0 = 0;
}
inline uint64_t Stamp() {  // a counter value, its low half near the wrap a third of the time
    const uint64_t hi = uint64_t(Rand() & 0xFFFF) << 32;
    return hi | (Rand() % 3 ? Rand() : 0xFFFFFFFFu - Rand() % 0x10000);
}

// Scr_RunThreads: what the stood-in Scr_ResumeThread does to the lists (the plan is in guest memory)
constexpr uint32_t kPlan = 4;  // words a call: the word to write and its value, then the thread flags to add and 0
inline uint32_t g_plan = 0, g_plan_n = 0;
inline void ThreadEffect(X86Context& c, uint32_t fn, uint32_t n) {
    if (fn != 0x002FE100 || n >= g_plan_n) return;
    const uint32_t p = g_plan + n * kPlan * 4;
    if (R32(p)) W32(R32(p), R32(p + 4));
    if (R32(p + 8)) W32(c.eax + 0x10, R32(c.eax + 0x10) | R32(p + 8));
}
// a callee that writes a word: the call g_poke_fn sets the word at g_poke_at to g_poke
inline uint32_t g_poke_fn = 0, g_poke_at = 0, g_poke = 0;
inline void PokeEffect(X86Context&, uint32_t fn, uint32_t) {
    if (fn == g_poke_fn) W32(g_poke_at, g_poke);
}
// Sys_Main: the run ends at the main loop's g_frames-th Com_Frame
inline uint32_t g_frames = 1;
inline void FrameEffect(X86Context&, uint32_t fn, uint32_t n) {
    if (fn == 0x002A70C0 && n + 1 >= g_frames) DTestNoReturn();
}
// whether the linker put the stand-ins in: without the flags (autotest.py's link) __real_ names stay undefined, and the
// cases of the functions that need them are left out
inline bool Linked() { return &__real_sub_002FE100 != nullptr; }
}  // namespace r86

DT_FN(0005E690) DT_FN(00064330) DT_FN(00064370) DT_FN(000643E0) DT_FN(00064580) DT_FN(00064690) DT_FN(0020D160)
DT_FN(002960A0) DT_FN(00298170) DT_FN(0030B9E0) DT_FN(0032D890) DT_FN(0032EAC0) DT_FN(00331FB0) DT_FN(00224B60)
DT_FN(002F2630) DT_FN(00314510) DT_FN(0031B1B0) DT_FN(00334A20) DT_FN(0033A640) DT_FN(0033AC80) DT_FN(00335410)

// the frame clock
DT_SUITE(a1_r86_ngl) {
    using namespace r86;
    g_rng = 0xA1860001ull, g_on = true;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        auto globals = [&](Globals& g) {
            const uint32_t count = Pick({0u, 1u, 0xFFFFFFFFu, Rand()}), interval = Pick({0u, 1u, 2u, 5u, 0x80000000u});
            g.w(0x902884, Pick({Rand(), 0u, 0x7FFFFFFFu, 0x80000000u})), g.w(0x902888, Rand());
            g.w(0x8A2CB0, interval), g.w(0x902878, Rand() % 3), g.w(0x9028E4, count);
            g.w(0x902880, count - Pick({0u, 1u, 2u, 3u, 6u, 0xFFFFFFFFu, interval, interval - 1, interval + 1}));
            g.w(0x90288C, (Rand() & ~0xFFu) | Rand() % 2), g.w(0x902BA0, Rand()), g.w(0x902BA4, Rand());
            g_clock = {Stamp(), Stamp()};
        };
        { Globals g; Start(), globals(g); g_seq = {Pick({0u, 1u, 0x100u, Rand()})}; Frame(c, live, {}); DT_CASE(c, base, 0005E690); }
        { Globals g; Start(), globals(g); Frame(c, live, {}); DT_CASE(c, base, 00064330); }
        { Globals g; Start(), globals(g); Frame(c, live, {}); DT_CASE(c, base, 00064370); }
        { Globals g; Start(), globals(g); Frame(c, live, {}); DT_CASE(c, base, 000643E0); }
        { Globals g; Start(), globals(g); Frame(c, live, {}); DT_CASE(c, base, 00064580); }
        {
            Globals g;
            Start(), globals(g);
            for (uint32_t a : {0x9028E8u, 0x902BA8u, 0x902BACu, 0x9025A4u, 0x9025A8u, 0x903C30u, 0x903C34u, 0x902E40u, 0x902B60u,
                               0x902B64u, 0x902B68u, 0x902B6Cu, 0x902B70u, 0x902B74u, 0x902BF8u, 0x902BFCu, 0x902C00u,
                               0x902C04u, 0x90259Cu})
                g.w(a, Rand());
            g.w(0x902C08, Rand() & 0x01010101 & (Rand() | 0xFF)), g.w(0x902C0C, Rand());
            Frame(c, live, {});
            DT_CASE(c, base, 00064690);
        }
    }
    g_on = false;
}

// the route to the goal node: the search's time against 0.4 ms
DT_SUITE(a1_r86_route) {
    using namespace r86;
    g_rng = 0xA1860002ull, g_on = true;
    X86Context c;
    for (int k = 0; k < 120; k++) {
        Globals g;
        Start();
        const uint32_t s = Buf(0x800), ent = Buf(0x200), info = Buf(0x80), table = Buf(0x210), chunk = Buf(0x20), goal = Buf(0x40);
        const uint32_t group = Rand() % 0x7F, handle = ((group + 1) << 9) | (Rand() & 0x1FF);
        const uint32_t list = Pick({0u, Rand() & 0xFFFFFF80u, Rand() & 0xFFFFFF80u});
        W32(s, ent), W32(s + 4, info), W32(info + 0x58, (Rand() << 16) | Pick({handle, handle, handle, handle, 0u, 0xFFFFu}));
        W32(table + 8 + group * 4, Rand() % 6 ? chunk : 0);
        // the entity the handle names is the chunk's base + index * 0x80: 0 for one case in a while
        W32(chunk + 0x10, Rand() % 8 ? list : 0u - ((handle & 0x1FF) << 7));
        g.w(0x95F4F4, table);
        W16(s + 0x742, uint16_t(Rand() % 33));
        float p[3];
        const float far = Rand() % 2 ? 4.0f : 300.0f;
        for (int i = 0; i < 3; i++) p[i] = RandF(-2000.0f, 2000.0f), WF(ent + 0x140 + i * 4, p[i]);
        for (int i = 0; i < 3; i++) WF(goal + i * 4, p[i] + RandF(-far, far));
        if (k % 20 == 7) WF(goal + (Rand() % 3) * 4, std::numeric_limits<float>::quiet_NaN());
        if (k % 20 == 9) WF(goal, p[0]), WF(goal + 4, p[1]), WF(goal + 8, p[2] + 80.0f);  // the height limit itself
        // calls in turn: the radius (xmm0), the failed routes' list, the search, the list's add, the goal cleared
        g_ret_mask_xmm0 = 1, g_ret_xmm0[0] = Bits(Pick({0u, 1u, 1u}) ? RandF(0.0f, 120.0f) : 0.0f);
        g_seq = {Rand(), Pick({0u, 0u, 0u, 1u}), Pick({0u, 0u, 1u, Rand()}), Rand(), Rand()};
        if (k % 4 == 1) {  // the goal given up while its radius is asked for: the handle or its slot cleared
            g_effect = PokeEffect, g_poke_fn = 0x00201E90;
            if (Rand() % 3) g_poke_at = info + 0x58, g_poke = Pick({0u, 0xFFFFu});
            else g_poke_at = table + 8 + group * 4, g_poke = 0;
        }
        const uint64_t t = Stamp();
        // 0.4 ms is 293333 ticks
        g_clock = {t, t + Pick({0u, 1000u, 293330u, 293332u, 293333u, 293334u, 293335u, 293340u, 5000000u, 0x7FFFFFFFu, 0x80000001u, 0xFFFFFFF0u})};
        Frame(c, live, {s}), c.eax = goal;
        DT_CASE(c, base, 0020D160);
    }
    g_on = false;
}

// the loading icon: 0 to some 20 icon frames passed, the first call, the counter's low half wrapping round
DT_SUITE(a1_r86_icon) {
    using namespace r86;
    g_rng = 0xA1860003ull, g_on = true;
    X86Context c;
    auto clocks = [](Globals& g, uint32_t flag, uint32_t last, uint32_t sum) {
        const uint64_t t = Stamp();
        const uint64_t d = kMs * Pick({0u, 1u, 16u, 149u, 150u, 151u, 300u, 700u, 3000u}) + Rand() % 1000;
        const bool first = Rand() % 4 == 0;
        g.w(flag, (Rand() & ~1u) | !first);
        // a first call reads the counter for the last time too, and its made-up last time is not used
        g.w(last, first ? Rand() : uint32_t(t)), g.w(last + 4, first ? Rand() : uint32_t(t >> 32));
        if (first) g_clock = {t, t + d};
        else g_clock = {t + d};
        g.w(sum, Pick({0u, Bits(RandF(0.0f, 0.15f)), Bits(0.15f), Bits(0.1499f), Rand() % 4 ? 0u : 0x7FC00000u}));
        g.w(0x95F604, Rand() % 5 ? Rand() % 8 : Rand());
    };
    for (int k = 0; k < 80; k++) {
        { Globals g; Start(), clocks(g, 0x98B6E0, 0x98B6D8, 0x98AD40); Frame(c, live, {(Rand() & ~0xFFu) | Pick({0u, 1u, 0x80u})}); DT_CASE(c, base, 002960A0); }
        { Globals g; Start(), clocks(g, 0x98BA60, 0x98BA58, 0x98AD3C); Frame(c, live, {}); c.ebx = (c.ebx & ~0xFFu) | Pick({0u, 1u, 0x80u}); DT_CASE(c, base, 00298170); }
    }
    g_on = false;
}

// the script threads: up to 6 in each list, the resumed ones starting others (chains past the 64 kept) and ending
DT_SUITE(a1_r86_threads) {
    using namespace r86;
    g_rng = 0xA1860004ull, g_on = true;
    X86Context c;
    for (int k = 0; k < 160; k++) {
        Globals g;
        Start();
        const uint32_t L = Buf(0x860);
        W32(L + 0x854, 0), W32(L + 0x858, Rand() % 2 ? 0 : Rand());
        auto thread = [&](uint32_t flags) { const uint32_t t = Buf(0x30); W32(t + 0x10, flags); return t; };
        auto flags = [] { return (Rand() & ~0x888u) | (Rand() % 3 ? 0 : 8) | (Rand() % 3 ? 0 : 0x800); };
        std::vector<uint32_t> all;
        // a list's head is the word at `at` (the first thread), its end the node at +4, the last thread at +8
        auto list = [&](uint32_t at, uint32_t n) {
            uint32_t prev = at;
            W32(at + 4, 0);
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t t = thread(flags());
                all.push_back(t), W32(prev, t), W32(t + 4, prev), prev = t;
            }
            W32(prev, at + 4), W32(at + 8, prev);
        };
        const uint32_t n1 = Rand() % 6, n2 = Rand() % 6;
        W32(L, n1), list(L + 4, n1), W32(L + 0x10, n2), list(L + 0x14, n2);
        if (k % 20 == 11) W32(L + 4, 0);  // no list at all
        // the plan: a resumed thread ends, or starts another (linked in a list of its own, so its removal shows)
        const bool deep = k % 20 == 3;
        g_plan_n = deep ? 90 : 24, g_plan = Buf(g_plan_n * kPlan * 4, true);
        for (uint32_t i = 0; i < g_plan_n; i++) {
            const uint32_t p = g_plan + i * kPlan * 4;
            if (deep || Rand() % 3 == 0) {
                const uint32_t t = thread(flags()), a = Buf(0x10), b = Buf(0x10);
                W32(t, a), W32(t + 4, b);
                W32(p, L + 0x858), W32(p + 4, t);
                if (Rand() % 4 == 0) W32(L + 0x854, t);  // also the thread remembered at +0x854
            }
            if (!deep && Rand() % 3 == 0) W32(p + 8, 8);
        }
        if (deep) for (uint32_t i = 0; i < g_plan_n; i++) { const uint32_t t = R32(g_plan + i * 16 + 4); W32(t + 0x10, R32(t + 0x10) & ~8u); }
        g_effect = ThreadEffect;
        const uint32_t iface = Buf(0x900);
        W32(iface + 0x88C, kPop0);
        g.w(0x95F49C, Rand() % 3 ? iface : 0), g.w(0x95F508, (Rand() % 2) | (Rand() % 2) << 8);
        g.w(0x95F488, Rand()), g.w(0x929C00, Rand());
        Cvar(g, 0x93FCF0, Rand() % 2);
        g.keep(0x927318, 8), g.keep(0x9270C8, 8);
        g_clock = {Stamp(), Stamp()};
        Frame(c, live, {k % 8 ? Bits(RandF(0.001f, 0.1f)) : Pick({0u, 0x80000000u, 0x7FC00000u})}), c.esi = L;
        if (Linked()) DT_CASE(c, base, 0030B9E0);
    }
    g_on = false;
}

// the fade out and the "two years" card (their loops are bounded: a few steps, the last clock value past the end)
DT_SUITE(a1_r86_fade) {
    using namespace r86;
    g_rng = 0xA1860005ull, g_on = true;
    X86Context c;
    for (int k = 0; k < 80; k++) {
        Globals g;
        Start();
        g.f(0x8D2090, k % 8 == 0 ? -1.0f : k % 8 == 1 ? 0.0f : k % 16 == 2 ? std::numeric_limits<float>::quiet_NaN() : 0.05f);
        g.f(0x8D208C, Rand() % 3 ? 0.06f : 0.03f), g.w(0x8D2088, Rand()), g.w(0x95F4C4, Rand());
        const uint32_t i = Pick({Rand() % 0x200, Rand() % 0x200, 0x1FFu, 0x200u, 0xFFFu}), serial = Rand() & 0xFFFFF;
        const uint32_t voice = Buf(0x40);
        if (Rand() % 4 == 0) W32(voice, 0xFFFFFFFFu);
        WF(voice + 0x1C, RandF(0.0f, 1.0f));
        g.w(0x9600F4, serial << 12 | i);
        if (i < 0x200) g.w(0x962860 + i * 8, Rand() % 5 ? voice : 0), g.w(0x962864 + i * 8, Rand() % 5 ? serial : Rand());
        g_clock = {Stamp()};
        Frame(c, live, {});
        DT_CASE(c, base, 0032D890);
    }
    for (int k = 0; k < 80; k++) {
        Globals g;
        Start();
        g.w(0x95F5D8, Rand());
        // the text object's methods: +0xD0 its width, +0x7C its place, +0x88 its alpha, +0x3C its draw
        const uint32_t text = Object(0x60, {{0xD0, kPop0}, {0x7C, kPop8}, {0x88, kPop4}, {0x3C, kPop0}});
        const uint32_t entry = Buf(0x10), room = Rand() % 6 ? Buf(0x60) : 0;
        W32(entry + 8, Rand() % 3 ? Buf(0x20) : 0);
        // calls 0-3 the quad, 4 the string's hash, 5 its lookup, 6 the memory, 7 the text object
        g_seq = {Rand(), Rand(), Rand(), Rand(), Rand(), Rand() % 4 ? entry : 0, room, text, Rand(), Rand() % 0x280};
        if (!room) {  // no memory: the game goes on with a null object, whose vtable is then read at 0
            g.w(0, R32(text));
            g_seq[7] = Rand() % 0x280;
        }
        // seconds gone by at each reading: 0 to 2 fades in, to 3 full, to 5 fades out
        uint64_t t = Stamp();
        g_clock = {t};
        float s = 0.0f;
        for (int i = 0; s < 5.05f && i < 12; i++) {
            const float d = Rand() % 3 ? RandF(0.8f, 2.7f) : RandF(0.0f, 0.5f);
            s += d, t += uint64_t(double(d) * 733333312.5), g_clock.push_back(t);
        }
        for (int i = 0; i < 4; i++) t += 2000000000u, g_clock.push_back(t);
        Frame(c, live, {});
        if (Linked()) DT_CASE(c, base, 0032EAC0);
    }
    g_on = false;
}

// the loading pump, the loading screen's progress and the dashboard's memory screen
DT_SUITE(a1_r86_load) {
    using namespace r86;
    g_rng = 0xA1860006ull, g_on = true;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        {
            Globals g;
            Start();
            const uint64_t t = Stamp();
            g.b(0x95F916, Rand() % 4 == 0), g.w(0x95F454, Rand() % 5 ? Rand() : 0), g.w(0x95F468, uint32_t(t)), g.f(0x95F45C, RandF(0.0f, 50000.0f));
            g_clock = {t + Pick({0u, 1u, 733333u, Rand(), 0x7FFFFFFFu, 0x80000000u})};
            Frame(c, live, {});
            DT_CASE(c, base, 00331FB0);
        }
        {
            Globals g;
            Start();
            const uint32_t mgr = Buf(0x20), screens = Buf(0x20);
            W32(mgr + 4, screens), g.w(0x95F8FC, mgr);
            g.w(0x8DCE48, k < 17 ? uint32_t(k - 3) : Pick({Rand(), 0x80000000u, 0x7FFFFFFFu}));
            Frame(c, live, {Bits(RandF(0.0f, 2.0f))});
            DT_CASE(c, base, 0033AC80);
        }
        { Start(); Frame(c, live, {}); if (Linked()) DT_CASE(c, base, 00335410); }
    }
    g_on = false;
}

// the client's frame
DT_SUITE(a1_r86_clframe) {
    using namespace r86;
    g_rng = 0xA1860007ull, g_on = true;
    X86Context c;
    for (int k = 0; k < 200; k++) {
        Globals g;
        Start();
        Cvar(g, 0x947704, k % 20 ? 1 : 0), Cvar(g, 0x93FCF0, Rand() % 2), Cvar(g, 0x93FCD8, Rand() % 3), Cvar(g, 0x929BF4, Rand() % 2);
        Cvar(g, 0x9284E0, int32_t(Pick({0u, 0u, 25u, 30u, 0xFFFFFFE2u, 5000u, 1u}))), Cvar(g, 0x93FCE4, int32_t(Rand() % 3));
        g.w(0x92BDF8, Rand() % 3 ? 0 : 1), g.w(0x92BDF0, Pick({0u, 0u, 1u, 2u, 2u, 2u, 3u, 4u})), g.w(0x92BDF4, Rand() % 4);
        g.w(0x95F4C4, Rand()), g.w(0x95F4C0, Rand()), g.w(0x95F638, Rand()), g.w(0x95F4CC, Rand()), g.w(0x95F5B4, Rand());
        g.w(0x94C3E8, 0), g.w(0x95F5C4, Rand()), g.w(0x95F4F8, Rand()), g.w(0x95F640, Rand()), g.w(0x92BE98, Rand()), g.w(0x92BE90, Rand());
        g.w(0x92BE9C, Rand()), g.w(0x92BE8C, Rand()), g.w(0x960160, Rand() % 2), g.w(0x92F094, Rand()), g.w(0x9606B0, Rand());
        g.w(0x9606B4, Rand()), g.w(0x95E608, Rand() % 2 ? Rand() : 0);
        const uint32_t view = Buf(0x10), player = Buf(0x200);
        W32(view + 4, player), g.w(0x95F534, view);
        if (Rand() % 3 == 0) g_effect = PokeEffect, g_poke_fn = 0x002CD450, g_poke_at = 0x92BDF0, g_poke = Rand() % 5;
        Frame(c, live, {}), c.eax = Pick({0u, 1u, 16u, 33u, Rand() % 1000, Rand()});
        if (Linked()) DT_CASE(c, base, 002F2630);
    }
    g_on = false;
}

// the menus
DT_SUITE(a1_r86_menu) {
    using namespace r86;
    g_rng = 0xA1860008ull, g_on = true;
    X86Context c;
    for (int k = 0; k < 160; k++) {
        const float now = RandF(0.0f, 1000.0f);
        auto menu = [&](Globals& g) {  // the profile menu, its text element (+0x40) and dialog (+0x58)
            const uint32_t m = Object(0x100, {{0x40, kPop0}});
            W32(m + 0x3C, Rand() % 3 ? Buf(0x20) : 0);
            W32(m + 0x40, Rand() % 5 ? Object(0x20, {{0x3C, kPop0}, {0x6C, kPop4}}) : 0);
            W32(m + 0x48, Pick({0u, 1u, 1u, 2u, 3u})), W32(m + 0x4C, Pick({0u, 0u, 0u, 1u, 2u, 3u}));
            W32(m + 0x58, Object(0x20, {{0x44, kPop0}}));
            const uint32_t line = Rand() % 4;
            W16(m + 0x22, uint16_t(line)), W8(m + 0x37, Rand() % 3 == 0);
            // the lines' first bytes (+0x6C, 12 a line): 0, 1 or another
            for (uint32_t i = 0; i < 3; i++) W8(m + 0x6C + i * 12, uint8_t(Pick({0u, 1u, 7u})));
            for (uint32_t i = 0x95; i < 0x98; i++) W8(m + i, Rand() % 2);
            WF(m + 0x98, now - Pick({0u, 1u, 2u}) * 0.5f + (Rand() % 2 ? RandF(-0.3f, 0.3f) : 0.0f));
            if (k % 16 == 5) WF(m + 0x98, std::numeric_limits<float>::quiet_NaN());
            g.f(0x8DDAA8, now), g.b(0x95F91E, Rand() % 3 == 0), g.b(0x95F916, Rand() % 3 == 0);
            return m;
        };
        // a dialog manager: its chosen dialog's index (+0xC, below 0 with none open) and its dialogs (+4)
        auto dialogs = [&](Globals& g, uint32_t open) {
            const uint32_t d = Buf(0x20), l = Buf(0x10);
            W32(d + 4, l), W32(d + 0xC, open);
            for (int i = 0; i < 4; i++) W32(l + i * 4, Buf(0x80));
            g.w(0x95F900, d);
            return d;
        };
        {
            Globals g;
            Start();
            const uint32_t m = Buf(0x100), l = Buf(0x20);
            for (int i = 0; i < 8; i++) W32(l + i * 4, Object(0x10, {{0x28, kPop0}}));
            W32(m + 4, l), W32(m + 0xC, Pick({0xFFFFFFFFu, 0x80000000u, 0u, 1u, 7u})), W32(m + 0x1C, Object(0x10, {{0x3C, kPop0}}));
            W8(m + 0xF4, Rand() % 2), g.w(0x95F47C, Rand() % 2 ? Buf(0x20) : 0);
            Frame(c, live, {}), c.ecx = m;
            DT_CASE(c, base, 00314510);
        }
        {
            Globals g;
            Start();
            const uint32_t m = menu(g);
            if (R32(m + 0x40) == 0 && Rand() % 2) W32(m + 0x48, 1);
            g.w(0x95F454, Rand() % 3 ? Object(0x40, {{0x08, kPop0}}) : 0), g.w(0x95F458, Buf(0x80));
            dialogs(g, Pick({0xFFFFFFFFu, 0x80000000u, 0u, 3u}));
            if (Rand() % 4 == 0) W32(0x95F900, 0);
            Frame(c, live, {}), c.ecx = m;
            DT_CASE(c, base, 0031B1B0);
        }
        {
            Globals g;
            Start();
            const uint32_t m = menu(g);
            const uint32_t d = dialogs(g, Pick({0xFFFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0u, 2u}));
            (void)d;
            Frame(c, live, {Rand()}), c.ecx = m;
            DT_CASE(c, base, 00334A20);
        }
        {
            Globals g;
            Start();
            const uint32_t m = menu(g);
            if (R32(m + 0x40) == 0) W32(m + 0x40, Object(0x20, {{0x6C, kPop4}}));  // the update always uses it
            Frame(c, live, {Bits(0.033f)}), c.ecx = m;
            DT_CASE(c, base, 0033A640);
        }
    }
    g_on = false;
}

// the main function up to the main loop's first to third Com_Frame
DT_SUITE(a1_r86_main) {
    using namespace r86;
    g_rng = 0xA1860009ull, g_on = true;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Globals g;
        Start();
        g_effect = FrameEffect, g_frames = 1 + Rand() % 3;
        g.b(0x902899, Rand() % 2), g.w(0x8DD128, Rand() % 4), g.w(0x8DD124, Rand()), g.b(0x8DD120, Rand() % 2), g.w(0x8DD12C, Rand());
        g.b(0x8DD1CD, uint8_t(Rand())), g.w(0x8DCF18, Rand()), g.w(0x902874, Rand()), g.b(0x95F538, Rand() % 2);
        const uint32_t mgr = Buf(0x4480);
        g.w(0x95F6FC, mgr);
        // the memory calls answer a block or 0 (calls 25, 26 or so, by the path): every answer one or the other
        const uint32_t block = Buf(0x4A0);
        for (int i = 0; i < 39; i++) g_seq.push_back(Rand() % 3 ? block : 0);
        g_seq[0] = Rand();
        Frame(c, live, {});
        if (Linked()) DT_CASE(c, base, 00224B60);
    }
    g_on = false;
}
