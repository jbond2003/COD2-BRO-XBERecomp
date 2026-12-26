// dtest.h: made-up test cases for decompiled functions (METHOD.md, "Made-up test cases").
// A test file includes this and defines its cases in DT_SUITE(name) { ... } blocks (tools/decomp/tests/). Built into the
// runner (tools/decomp/dtest_run.sh) it runs on a snapshot of the game without booting it; built into a play harness
// (-e) it runs once during play. Each case runs the original and the decomp from the same state through the checker
// (tools/decomp/check.cpp) and compares them.
#pragma once
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <limits>
#include <set>
#include <unordered_map>
#include <vector>

#include "decomp/decomp.h"
#include "kernel/memory.h"

extern "C" void DTestCheck(X86Context& ctx, uint8_t* base, uint32_t id, decomp::GuestFn original, decomp::GuestFn run);
extern "C" void DTestReport(uint32_t id, const char* name);
// the runner gives the scratch block a place no snapshot range uses (a play run takes it from the system pool)
extern "C" uint32_t DTestScratchBase() __attribute__((weak));

namespace dt {

inline uint64_t g_rng = 0x9E3779B97F4A7C15ull;
inline uint32_t Rand() {
    g_rng ^= g_rng << 13, g_rng ^= g_rng >> 7, g_rng ^= g_rng << 17;
    return uint32_t(g_rng >> 16);
}
inline uint32_t Pick(std::initializer_list<uint32_t> v) { return v.begin()[Rand() % v.size()]; }
inline float RandF(float lo, float hi) { return lo + (hi - lo) * float(Rand() & 0xFFFFFF) / float(0x1000000); }
inline uint32_t Bits(float f) { uint32_t u; std::memcpy(&u, &f, 4); return u; }

inline float F32(uint32_t u) { float f; std::memcpy(&f, &u, 4); return f; }
inline uint32_t R32(uint32_t a) { return kernel::R32(a); }
inline void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
inline void W8(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }
inline void W16(uint32_t a, uint16_t v) { kernel::G<uint16_t>(a) = v; }
inline void WF(uint32_t a, float v) { W32(a, Bits(v)); }

// eax results of the case's stand-in calls in turn (the n-th call of either run gets g_seq[n]; after the list,
// g_force or made-up), for a function that tests one callee's result and then another's. Cleared by Reset.
inline std::vector<uint32_t> g_seq;
// time stamp counter values of the case: the original's n-th rdtsc gets g_clock[n] (after the list, the real clock),
// and the decomp's run is always given what the original's read (check.cpp). Cleared by Reset.
inline std::vector<uint64_t> g_clock;
// scratch guest memory, made once (1 MB), handed out in blocks; Reset at the start of each case
inline uint32_t g_scratch = 0, g_next = 0;
constexpr uint32_t kScratch = 0x100000;
inline uint32_t g_soup = 0;
// when not 0, the stand-in call with this number (counted from 1) ends the run (as STANDIN_NORET does): a loop that
// ends only when its thread is killed (a script thread waiting in a loop) is cut off there. Cleared by Reset; keep it
// under 39, where the log wraps round.
inline uint32_t g_end_after = 0;
inline void Reset() {
    if (!g_scratch) g_scratch = DTestScratchBase ? DTestScratchBase() : mem::AllocSystem(kScratch, 0x1000);
    g_next = g_scratch + 0x1000;  // the first page is the stand-in log
    W32(g_scratch, g_scratch + 8);
    g_seq.clear();
    g_clock.clear();
    g_soup = 0;
    g_end_after = 0;
}
// a block of n bytes, filled with random words (or zero)
inline uint32_t Buf(uint32_t n, bool zero = false) {
    const uint32_t a = g_next;
    g_next += (n + 15) & ~15u;
    for (uint32_t i = 0; i < n; i += 4) W32(a + i, zero ? 0 : Rand());
    return a;
}

// stand-ins: a callee replaced while g_stand is set, logging what it was given into the log page and leaving
// eax, ecx, edx and xmm0 with made-up values (both runs see the same)
inline bool g_stand = false;
// a stand-in eax result set by the test (when g_force)
inline bool g_force = false;
inline uint32_t g_force_eax = 0;
// results of the case's first 32 stand-in calls, by call number, when the bit of the mask is set (autotest.h), and
// those each call returned
constexpr uint32_t kRets = 640;
inline uint8_t g_set_eax[kRets], g_set_xmm0[kRets];
inline uint32_t g_ret_eax[kRets], g_ret_xmm0[kRets], g_seen_eax[kRets], g_seen_xmm0[kRets];
// the end of the log area in the scratch block (autotest.h: 64 KB, no wrap before 655 calls)
inline uint32_t g_log_end = 0x1000;
// autotest.h: made-up results of a run differ by its seed, and point into its buffers
inline uint32_t g_ret_seed = 0, g_ret_bufs = 0, g_ret_span = 0;
// memory a stand-in call writes (what its callee may have changed): value put at addr after the call-th call
struct Poke { uint32_t call, addr, size; uint64_t v; int arg = -2; uint32_t off = 0; };
inline std::vector<Poke> g_poke;
// the loose log (autotest.h, for decomps not written register for register): of each callee only the registers it
// reads (bits 0-6 eax ecx edx ebx esi edi ebp, 8-15 xmm0-7) and its stack arguments, no return address or esp, and
// any of them pointing into the stack (below g_stack_top: the function's own frame, whose layout a decomp may change)
// logged as 0x57AC0000; a callee returning on the x87 stack (x87) gets a made-up st0 pushed
struct CalleeInfo {
    uint32_t regs, args, x87;
    uint32_t keeps = 0;  // of eax, ecx, edx (bits 0-2) those it and its callees never write: its caller may count on them
};
inline std::unordered_map<uint32_t, CalleeInfo>& Callees() {
    static std::unordered_map<uint32_t, CalleeInfo> m;
    return m;
}
inline bool g_loose = false;
// STANDIN_D stand-ins on for every decompiled callee, or (false: autotest.h) only for those in StandD(): a decomp may
// call a decompiled callee of its own file directly, past its stand-in, so both runs run those as they are
inline bool g_stand_decomp = true;
inline std::set<uint32_t>& StandD() {
    static std::set<uint32_t> s;
    return s;
}
inline uint32_t g_stack_top = 0;
extern "C" [[noreturn]] void DTestNoReturn();
extern "C" void DTestEndState(const X86Context& ctx);
// the run ends here, at a stand-in call
[[noreturn]] inline void Cut(X86Context& c) {
    if (g_loose) {  // cut in the middle: what a decomp's registers hold there is its own affair
        c.eax = c.ecx = c.edx = c.ebx = c.esi = c.edi = c.ebp = 0, c.esp = g_stack_top;
        for (auto& x : c.xmm) x.u[0] = x.u[1] = x.u[2] = x.u[3] = 0;
    }
    DTestEndState(c);
    DTestNoReturn();
}
inline void Log(X86Context& c, uint32_t fn) {
    uint32_t p = R32(g_scratch);
    if (p + 0x80 > g_scratch + g_log_end) p = g_scratch + 8;  // full: wrap round (both runs wrap at the same call)
    // stand-in calls so far, from the log position (in guest memory: the checker puts it back for the second run)
    const uint32_t n = (p - g_scratch - 8) / 100;
    uint32_t v[] = {fn, c.eax, c.ecx, c.edx, c.ebx, c.esi, c.edi, c.ebp, c.esp,
                    R32(c.esp), R32(c.esp + 4), R32(c.esp + 8), R32(c.esp + 12), R32(c.esp + 16), R32(c.esp + 20),
                    R32(c.esp + 24), c.xmm[0].u[0], c.xmm[1].u[0], c.xmm[2].u[0], c.xmm[3].u[0], c.xmm[4].u[0],
                    c.xmm[5].u[0], c.xmm[6].u[0], c.xmm[7].u[0], c.top};
    // stack arguments 7-16 (the entry has room for 6), folded into the esp word: a caller passing a wrong deep
    // argument changes the log
    // (a NaN's payload is left out: the checker takes any two NaNs as the same, and could not in a fold)
    const auto plain = [](uint32_t x) { return (x & 0x7FFFFFFF) > 0x7F800000 ? 0x7FC00000u : x; };
    for (uint32_t i = 6; i < 16; i++) v[8] = (v[8] ^ plain(R32(c.esp + 4 + 4 * i))) * 0x9E3779B1u + i;
    uint32_t x87 = 0;
    if (g_loose) {
        const auto it = Callees().find(fn);
        const CalleeInfo ci = it != Callees().end() ? it->second : CalleeInfo{0xFF7F, 6, 0};
        const auto stack = [&](uint32_t& x) {
            if (x >= c.esp - 0x10000 && x < g_stack_top) x = 0x57AC0000;
        };
        for (uint32_t i = 0; i < 7; i++) {
            if (!(ci.regs >> i & 1)) v[1 + i] = 0;
            stack(v[1 + i]);
        }
        v[8] = v[9] = 0;
        for (uint32_t i = 0; i < 6; i++) {
            if (i >= ci.args) v[10 + i] = 0;
            stack(v[10 + i]);
        }
        // stack arguments 7-16 (of those the callee reads), folded into the esp word
        for (uint32_t i = 6; i < 16 && i < ci.args; i++) {
            uint32_t x = R32(c.esp + 4 + 4 * i);
            stack(x);
            v[8] = (v[8] ^ plain(x)) * 0x9E3779B1u + i;
        }
        for (uint32_t i = 0; i < 8; i++)
            if (!(ci.regs >> (8 + i) & 1)) v[16 + i] = 0;
        x87 = ci.x87;
    }
    for (uint32_t x : v) W32(p, x), p += 4;
    W32(g_scratch, p);
    uint32_t arg_in[9] = {0, 0, 0, 0, 0, 0, c.eax, c.ecx, c.edx};  // the arguments, before the results are set
    for (uint32_t i = 0; i < 6; i++) arg_in[i] = R32(c.esp + 4 + 4 * i);
    const uint32_t kept[3] = {c.eax, c.ecx, c.edx};
    const uint32_t r = p * 2654435761u;
    c.eax = r, c.ecx = r ^ 0x1111, c.edx = r ^ 0x2222;
    // in a generated case, an eax the caller may follow: into the soup, zero or small (from the log position, so
    // both runs see the same)
    if (g_soup) {
        const uint32_t h = r ^ (r >> 15);
        const uint32_t k = h % 10;
        c.eax = k < 6 ? g_soup + ((h >> 8) % 0x4000 & ~3u) : k < 8 ? 0 : k < 9 ? (h >> 28) : r;
    }
    c.xmm[0].u[0] = r ^ 0x3F800000;
    if (g_ret_seed) {
        const uint32_t h = (r ^ g_ret_seed) * 0x9E3779B1u, k = (h >> 5) % 16, x = h ^ (h >> 13);
        if (k < 10) c.eax = g_ret_bufs + ((x * 7919u >> 4) % g_ret_span & ~3u);
        else if (k < 12) c.eax = 0;
        else if (k < 14) c.eax = 1 + (x >> 7) % 3;
        const uint32_t m = (x >> 9) % 8;
        const float f = m == 0 ? 0.0f : m == 1 ? 1.0f : m < 5 ? float(int32_t(x % 20001) - 10000) / 100.0f : float(x % 1000) / 1000.0f;
        c.xmm[0].u[0] = Bits(f);
    }
    if (!g_loose) {
        const auto it = Callees().find(fn);
        if (it != Callees().end()) x87 = it->second.x87;
    }
    if (g_force) c.eax = g_force_eax;
    if (n < g_seq.size()) c.eax = g_seq[n];
    if (n < kRets) {
        if (g_set_eax[n]) c.eax = g_ret_eax[n];
        if (g_set_xmm0[n]) c.xmm[0].u[0] = g_ret_xmm0[n];
        g_seen_eax[n] = c.eax, g_seen_xmm0[n] = c.xmm[0].u[0];
    }
    if (const auto it = Callees().find(fn); it != Callees().end()) {
        if (it->second.keeps & 1) c.eax = kept[0];
        if (it->second.keeps & 2) c.ecx = kept[1];
        if (it->second.keeps & 4) c.edx = kept[2];
    }
    for (Poke& k : g_poke) {
        if (k.call != n) continue;
        // a decomp not written register for register (the loose log) keeps its locals elsewhere: a place in the
        // original's frame is found again as an offset from the argument that points at it, and one that no argument
        // points at is left alone (no callee could write it)
        if (g_loose && k.arg == -2) {  // the first run, the original
            k.arg = k.addr >= c.esp - 0x10000 && k.addr < g_stack_top ? -3 : -1;
            const auto it = Callees().find(fn);
            for (int i = 0; i < 9 && k.arg != -1; i++) {
                if (it != Callees().end() && (i < 6 ? uint32_t(i) >= it->second.args : !(it->second.regs >> (i - 6) & 1))) continue;
                const uint32_t x = arg_in[i];
                if (x >= c.esp - 0x10000 && x < g_stack_top && k.addr >= x && k.addr - x < 0x100 && (k.arg < 0 || k.addr - x < k.off))
                    k.arg = i, k.off = k.addr - x;
            }
        }
        if (k.arg == -3) continue;
        const uint32_t to = k.arg >= 0 ? arg_in[k.arg] + k.off : k.addr;
        std::memcpy(&kernel::G<uint8_t>(to), &k.v, k.size);
    }
    if (x87) c.top = (c.top - 1) & 7, c.st[c.top] = g_ret_seed ? double(F32(c.xmm[0].u[0])) : double(int32_t(r)) / 65536.0;
    if (g_end_after && n + 1 >= g_end_after) Cut(c);
}
// STANDIN(00203DE0, 0): the callee, popping its return address and `pop` more bytes (ret N)
#define STANDIN(addr, pop)                                                         \
    X86_EXTERN_FUNC(__imp__sub_##addr);                                            \
    X86_FUNC(sub_##addr) {                                                         \
        if (!dt::g_stand || dt::g_testing == 0x##addr) return __imp__sub_##addr(ctx, base); \
        dt::Log(ctx, 0x##addr);                                                    \
        ctx.esp += 4 + (pop);                                                      \
    }

// STANDIN_NORET(addr): a callee that never returns (a script thread's loop, a throw): its call is logged, then the run
// ends there (tools/decomp/check.cpp catches the end, DTestNoReturn), so the int3 after such a call is never reached
#define STANDIN_NORET(addr)                                                        \
    X86_EXTERN_FUNC(__imp__sub_##addr);                                            \
    X86_FUNC(sub_##addr) {                                                         \
        if (!dt::g_stand || dt::g_testing == 0x##addr) return __imp__sub_##addr(ctx, base); \
        dt::Log(ctx, 0x##addr);                                                    \
        dt::Cut(ctx);                                                              \
    }

// STANDIN_D(addr, pop): the same for a callee that is already decompiled (caught in the checker's hook)
inline std::unordered_map<uint32_t, uint32_t>& DStand() {
    static std::unordered_map<uint32_t, uint32_t> m;
    return m;
}
struct DStandReg {
    DStandReg(uint32_t a, uint32_t pop) { DStand()[a] = pop; }
};
#define STANDIN_D(addr, pop) static dt::DStandReg dstand_##addr(0x##addr, pop);
// STANDIN_NORET_D(addr): STANDIN_NORET for a callee that is already decompiled: its call is logged, then the run ends
constexpr uint32_t kNoReturn = 0xFFFFFFFFu;
#define STANDIN_NORET_D(addr) static dt::DStandReg dstand_##addr(0x##addr, dt::kNoReturn);

// the function a case tests (a stand-in of it does not stand in for it), and every case's id, for the report
inline uint32_t g_testing = 0;
inline std::set<uint32_t>& Ids() {
    static std::set<uint32_t> s;
    return s;
}

// an instrumented copy of a function's original to run in its place, when there is one (autotest.h measures which
// branches the cases take this way)
inline decomp::GuestFn (*g_probe)(uint32_t addr) = nullptr;

// one case: ctx as the setup left it (registers, esp with the arguments and a return address pushed)
inline void Case(X86Context& ctx, uint8_t* base, uint32_t id, decomp::GuestFn orig, decomp::GuestFn run) {
    // the first case of each function named on stderr, so a crash or a hang shows whose cases were running
    if (Ids().insert(id).second) std::fprintf(stderr, "dcase %08X\n", id & 0x0FFFFFFFu), std::fflush(stderr);
    g_testing = id & 0x0FFFFFFFu;
    if (g_probe)
        if (const decomp::GuestFn p = g_probe(g_testing)) orig = p;
    DTestCheck(ctx, base, id, orig, run);
    g_testing = 0;
}

// suites: DT_SUITE(name) { ... } in a test file, all run by DTestRun (DTEST_SUITES=a,b runs only those)
struct Suite {
    const char* name;
    void (*run)(X86Context& live, uint8_t* base);
};
inline std::vector<Suite>& Suites() {
    static std::vector<Suite> v;
    return v;
}
struct SuiteReg {
    SuiteReg(const char* name, void (*run)(X86Context&, uint8_t*)) { Suites().push_back({name, run}); }
};

// the frame of a case: registers random, esp below the live frame with the arguments and a return address
inline void Frame(X86Context& c, const X86Context& live, std::initializer_list<uint32_t> args) {
    c = live;
    c.eax = Rand(), c.ecx = Rand(), c.edx = Rand(), c.ebx = Rand(), c.esi = Rand(), c.edi = Rand(), c.ebp = Rand();
    for (auto& x : c.xmm) x.u[0] = Rand(), x.u[1] = Rand(), x.u[2] = Rand(), x.u[3] = Rand();
    c.esp = (live.esp - 0x4000) & ~15u;
    for (const uint32_t* p = args.end(); p != args.begin();) c.esp -= 4, W32(c.esp, *--p);
    c.esp -= 4, W32(c.esp, 0x00C0FFEE);
}

}  // namespace dt

extern "C" bool DTestClock(size_t n, uint64_t& t) {
    if (n >= dt::g_clock.size()) return false;
    t = dt::g_clock[n];
    return true;
}
extern "C" bool DTestStandIn(X86Context& ctx, uint32_t addr) {
    if (!dt::g_stand || addr == dt::g_testing || (!dt::g_stand_decomp && !dt::StandD().count(addr))) return false;
    auto it = dt::DStand().find(addr);
    if (it == dt::DStand().end()) return false;
    dt::Log(ctx, addr);
    if (it->second == dt::kNoReturn) dt::Cut(ctx);
    ctx.esp += 4 + it->second;
    return true;
}

// a test file's helpers
namespace dt {
// guest bytes kept and put back at the end of a scope (for live globals a case writes)
struct Keep {
    uint32_t a;
    std::vector<uint8_t> v;
    Keep(uint32_t addr, uint32_t n) : a(addr), v(n) { std::memcpy(v.data(), &kernel::G<uint8_t>(a), n); }
    ~Keep() { std::memcpy(&kernel::G<uint8_t>(a), v.data(), v.size()); }
};
// generated cases, for a function whose inputs no one has described: a "soup" of 64 KB whose words are pointers
// further into it (so a chain of them ends), zeros, small numbers, floats and random words; the registers and
// stack arguments are pointers into its start, zeros, small numbers or random words. With the runner's flat guest
// space (dtest_main.cpp) a made-up pointer anywhere reads zeros instead of faulting. A function that loops over
// what it reads or calls through it needs cases of its own.
constexpr uint32_t kSoup = 0x10000;
inline uint32_t SoupWord(uint32_t at) {
    switch (Rand() % 10) {
    case 0: case 1: case 2: case 3: {
        const uint32_t lo = at + 4 - g_soup;
        if (lo >= kSoup) return 0;
        const uint32_t span = std::min<uint32_t>(kSoup - lo, 0x2000);
        return g_soup + ((lo + Rand() % span) & ~3u);
    }
    case 4: case 5: return 0;
    case 6: return Rand() % 8;
    case 7: return Bits(RandF(-1000.0f, 1000.0f));
    case 8: return 0xFFFFFFFFu;
    default: return Rand();
    }
}
// a new soup (the scratch block reset first)
inline void Soup() {
    Reset();
    g_soup = g_next;
    g_next += kSoup;
    for (uint32_t i = 0; i < kSoup; i += 4) W32(g_soup + i, SoupWord(g_soup + i));
}
inline uint32_t SoupArg() {
    switch (Rand() % 20) {
    case 0: case 1: case 2: return 0;
    case 3: case 4: case 5: return Rand() % 16;
    case 6: return Rand();
    case 7: return Bits(RandF(-1000.0f, 1000.0f));
    default: return g_soup + ((Rand() % 0x4000) & ~3u);
    }
}
// the frame of a generated case: every register and nargs stack arguments from SoupArg, the SSE registers floats
inline void SoupFrame(X86Context& c, const X86Context& live, int nargs = 8) {
    c = live;
    c.eax = SoupArg(), c.ecx = SoupArg(), c.edx = SoupArg(), c.ebx = SoupArg(), c.esi = SoupArg(), c.edi = SoupArg();
    c.ebp = SoupArg();
    for (auto& x : c.xmm)
        for (auto& u : x.u) u = Rand() % 8 ? Bits(RandF(-1000.0f, 1000.0f)) : Rand() % 2 ? 0 : Rand();
    c.esp = (live.esp - 0x4000) & ~15u;
    for (int i = 0; i < nargs; i++) c.esp -= 4, W32(c.esp, SoupArg());
    c.esp -= 4, W32(c.esp, 0x00C0FFEE);
}

// a random word, or 0 a third of the time
inline uint32_t MaybeZero(uint32_t v) { return Rand() % 3 == 0 ? 0 : v; }
// a float with the edge values often: 0, -0, a NaN, infinity, else from -1e5 to 1e5
inline float OddFloat() {
    switch (Rand() % 6) {
    case 0: return 0.0f;
    case 1: return -0.0f;
    case 2: return std::numeric_limits<float>::quiet_NaN();
    case 3: return std::numeric_limits<float>::infinity();
    default: return RandF(-1e5f, 1e5f);
    }
}
// an entity handle (index in the low 12 bits, the slot serial above) to a live slot, its serial matching or not,
// or out of range
inline uint32_t Handle() {
    const uint32_t i = Rand() % 0x560;
    const uint32_t serial = i < 0x540 ? R32(0x0097A96C + i * 8) : Rand();
    return i | ((Rand() % 4 ? serial : Rand()) << 12);
}
}  // namespace dt

// DT_FN(addr): declares the original and a run function (the decomp, reached through sub_ inside the check)
#define DT_FN(addr)                                                                \
    X86_EXTERN_FUNC(__imp__sub_##addr);                                            \
    X86_EXTERN_FUNC(sub_##addr);                                                   \
    static void dt_run_##addr(X86Context& c, uint8_t* b) { sub_##addr(c, b); }
// a decompiled function whose address the runtime's own host version keeps (sdk/runtime): the decompiled one is run
#define DT_FN_HOOKED(addr)              \
    X86_EXTERN_FUNC(__imp__sub_##addr); \
    X86_EXTERN_FUNC(decomp_sub_##addr); \
    static void dt_run_##addr(X86Context& c, uint8_t* b) { decomp_sub_##addr(c, b); }
#define DT_CASE(ctx, base, addr) dt::Case(ctx, base, 0xE0000000u | 0x##addr, __imp__sub_##addr, dt_run_##addr)
#define DT_REPORT(addr, name) DTestReport(0xE0000000u | 0x##addr, name)
#define DT_SUITE(name)                                                             \
    static void dt_suite_##name(X86Context& live, uint8_t* base);                  \
    static dt::SuiteReg dt_suite_reg_##name(#name, dt_suite_##name);               \
    static void dt_suite_##name(X86Context& live, uint8_t* base)

// whether a comma-separated list names a suite (the whole name: g_small4 is not eng_small4)
inline bool DTestNamed(const char* list, const char* name) {
    const size_t n = std::strlen(name);
    for (const char* p = list; *p;) {
        const char* e = std::strchr(p, ',');
        const size_t k = e ? size_t(e - p) : std::strlen(p);
        if (k == n && std::strncmp(p, name, n) == 0) return true;
        if (!e) break;
        p = e + 1;
    }
    return false;
}
// every suite (or those named in DTEST_SUITES), stand-ins on, then one DTEST line per function tested. The autotest
// suite (only in autotest.py's test file, which asks for it) runs whatever DTEST_SUITES says, so a filter on the
// hand-written suites never hides its results.
extern "C" void DTestRun(X86Context& live, uint8_t* base) {
    const char* only = std::getenv("DTEST_SUITES");
    for (const dt::Suite& s : dt::Suites()) {
        if (only && *only && !DTestNamed(only, s.name) && std::strcmp(s.name, "autotest") != 0) continue;
        std::fprintf(stderr, "DTEST suite %s\n", s.name);
        dt::g_stand = true;
        s.run(live, base);
        dt::g_stand = false;
        dt::g_force = false;
    }
    for (const uint32_t id : dt::Ids()) {
        char name[16];
        std::snprintf(name, sizeof name, "%08X", id & 0x0FFFFFFFu);
        DTestReport(id, name);
    }
}
