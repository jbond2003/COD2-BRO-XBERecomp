// autotest.h: branch-covering made-up cases, found by search (tools/decomp/autotest.py, METHOD.md "Branch-covering
// cases"). autotest.py writes a test file that includes this, an instrumented copy of each function's generated body
// (its "probe": the same code with a mark on each direction of each conditional branch and each switch case, and a
// log of compare operands, memory reads and indirect call targets) and a table of the functions (at::Reg).
//
// For each function the search runs the probe on made-up inputs, each run in a child process forked from the loaded
// snapshot (a fault, a hang or an indirect call to unknown code only ends that child), and keeps the inputs that
// take a direction no kept input took. New inputs come from the kept ones: a register, argument, xmm register,
// memory word the function read, or stand-in result (the slots of an input) is set to a compare operand seen at a
// branch not yet taken both ways, its neighbours (+-1, +-1 ulp), constants of the body, 0/-1/NaN and the like, or a
// pointer to a scratch buffer (a fault at an address near a slot's value turns that slot into a pointer). The kept
// inputs (and a few variants of them) are then run original against decomp through the checker (DTestCheck, as
// DT_CASE does), each in a child too, with the probe as the original, so the coverage reported is that of the
// compared runs. Hand-written suites run in the same program are measured the same way (dt::g_probe).
//
// Output lines (stderr): DCOVER ADDR hand H/N auto A/N cases C execs E secs S, DMISS ADDR hand|auto DIR (a
// direction not taken), DTEST ADDR auto ok .. bad .. (the compare), DAUTO ADDR case K: INPUT (a case that differed).
// Env: AT_EXECS (runs per function, 4000), AT_SECS (seconds per function, 40), AT_EXTRA (variants added to the
// kept inputs, 40), AT_ONLY=addr,addr (functions to search), AT_CORPUS=dir (write each function's cases there as
// ADDR.txt), AT_REPLAY=dir (run the cases saved there instead of searching), AT_RANDOM=1 (fresh random inputs
// only, no search: a baseline), AT_STRICT=1 (the stand-ins log every register and stack word and decompiled
// callees are stood in too, as for the hand-written suites: for register-exact decomps), AT_VERBOSE=1. By default a
// stand-in logs only the registers and arguments its callee reads (dt::g_loose) and decompiled callees run as they
// are, but for those decompiled in a file none of the tested functions is in (dt::StandD: a decomp may call a
// function of its own file directly, past a stand-in).
#pragma once
#include <signal.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include <algorithm>
#include <cmath>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include <fcntl.h>

#include "dtest.h"

namespace dispatch {
X86Func* Find(uint32_t guest);
}
extern "C" bool DTestStats(uint32_t id, uint32_t out[14]);
extern "C" uint32_t DTestFlatRanges(const uint32_t** out) __attribute__((weak));

namespace at {

constexpr int kMaxDirs = 8192, kMaxCmp = 4096, kMaxRd = 16384, kMaxRet = 640, kBufs = 16;
constexpr uint32_t kBufSize = 0x4000, kBufOff = 0x10000;  // buffers in the dt scratch block, past its first 64 KB

// what a child leaves for the parent (one shared mapping, made before any fork)
struct Cmp {
    int32_t dir;
    uint32_t a, b;
    double fa, fb;
    uint32_t hasf, nrd, call;
};
struct Read {
    uint32_t addr, size;
    uint64_t v;
    uint32_t call, idx;
};
struct Shared {
    uint8_t cov[kMaxDirs];
    uint32_t ncmp, nrd, ncall, fault, icall, icall_ret, done;
    uint32_t ret_eax[kMaxRet], ret_xmm0[kMaxRet], ret_fn[kMaxRet];
    uint32_t stats[14];
    Cmp cmp[kMaxCmp];
    Read rd[kMaxRd];
};
inline Shared* g_sh = nullptr;
inline uint8_t* g_cov = nullptr;  // where the running probe marks its directions
inline bool g_log = false;        // search runs: compare operands, reads and icall targets are logged
inline uint32_t g_esp0 = 0;       // esp at the probe's entry (its own frame and arguments are not memory slots)
inline double g_fa = 0, g_fb = 0;  // the last float compare's operands
inline uint32_t g_hasf = 0;
inline uint8_t g_seen[kMaxDirs];  // compare records per direction in this run (a child's own copy)

inline void SaveCalls();
// ---- called by the probes ----
inline uint32_t CallNow() { return (dt::R32(dt::g_scratch) - dt::g_scratch - 8) / 100; }
// a setcc's compare, for the branch on its result
inline bool g_cc = false;
inline uint32_t g_cca = 0, g_ccb = 0;
inline void Cc(uint32_t a, uint32_t b) { g_cc = true, g_cca = a, g_ccb = b; }
inline void Hit(int dir, uint32_t a, uint32_t b) {
    if (g_cov) g_cov[dir] = 1;
    if (!g_log || g_seen[dir] >= 4 || g_sh->ncmp >= uint32_t(kMaxCmp)) return;
    g_seen[dir]++;
    if (g_cc && a < 2 && g_sh->ncmp + 1 < uint32_t(kMaxCmp))
        g_sh->cmp[g_sh->ncmp++] = {dir, g_cca, g_ccb, g_fa, g_fb, g_hasf, g_sh->nrd, CallNow()};
    g_cc = false;
    g_sh->cmp[g_sh->ncmp++] = {dir, a, b, g_fa, g_fb, g_hasf, g_sh->nrd, CallNow()};
}
inline uint32_t g_nsw = 0;
inline void Sw(int first, uint32_t index) {
    if (!g_log || g_nsw >= 64 || g_sh->ncmp >= uint32_t(kMaxCmp)) return;
    g_nsw++;
    g_sh->cmp[g_sh->ncmp++] = {-1 - first, index, 0, 0, 0, 0, g_sh->nrd, CallNow()};
}
inline void FCmp(double a, double b) { g_fa = a, g_fb = b, g_hasf = 1; }
inline uint8_t* Rd(uint8_t* base, uint32_t a, uint32_t n) {
    // the last kMaxRd reads, a ring (a fault comes from a recent one); nrd counts them all
    if (g_log && !(a >= dt::g_scratch && a < dt::g_scratch + 0x10000)) {
        static uint32_t seen[8192][2];
        const uint32_t call = CallNow() + 1;
        uint32_t* q = seen[(a * 0x9E3779B1u) >> 19];
        if (q[0] != a || q[1] != call) {
            q[0] = a, q[1] = call;
            uint64_t v = 0;
            std::memcpy(&v, base + a, n);  // a fault here is the probe's own fault
            g_sh->rd[g_sh->nrd % kMaxRd] = Read{a, n, v, call - 1, g_sh->nrd};
            g_sh->nrd++;
        }
    }
    return base + a;
}
// the stand-in functions an indirect call may reach (autotest.py's list, by what they pop)
inline std::map<uint32_t, uint32_t>& Stubs() {
    static std::map<uint32_t, uint32_t> m;
    return m;
}
inline bool KnownCode(uint32_t t) { return Stubs().count(t) != 0; }
inline void ICall(X86Context& ctx, uint8_t* base, uint32_t t) {
    if (g_log && !KnownCode(t)) {
        g_sh->icall = t;
        g_sh->icall_ret = dt::R32(ctx.esp);
        SaveCalls();
        _exit(4);
    }
    x86_icall(ctx, base, t);
}

// ---- the functions of a run (autotest.py's table) ----
struct Fn {
    uint32_t addr;
    const char* name;
    decomp::GuestFn probe, orig, run;
    int ndirs;
    const int* pair;           // the other direction of the same branch; for a switch case -1 - its first case
    const uint32_t* sw;        // {case direction, table index} pairs, ending with 0xFFFFFFFF
    const uint32_t* consts;    // the body's constants
    int nconsts;
    uint32_t ret_stub;         // a function that only returns: a known target for an indirect call
    std::vector<uint8_t> hand;  // directions the hand-written cases took
    bool in_hand = false;
    const uint32_t* slots = nullptr;  // {interface slot, stand-in function} pairs, ending with 0
    const uint32_t* pops = nullptr;   // {return address, bytes popped} of indirect calls, ending with 0
};
inline std::vector<Fn>& Fns() {
    static std::vector<Fn> v;
    return v;
}
struct Reg {
    Reg(uint32_t addr, const char* name, decomp::GuestFn probe, decomp::GuestFn orig, decomp::GuestFn run, int ndirs,
        const int* pair, const uint32_t* sw, const uint32_t* consts, int nconsts, uint32_t ret_stub, const uint32_t* slots, const uint32_t* pops) {
        Fn f{addr, name, probe, orig, run, ndirs, pair, sw, consts, nconsts, ret_stub, {}};
        f.hand.assign(size_t(ndirs), 0);
        f.slots = slots, f.pops = pops;
        Fns().push_back(std::move(f));
    }
};
// the hand-written cases' DT_CASE runs the probe in place of the original (dt::g_probe)
inline decomp::GuestFn HandProbe(uint32_t addr) {
    for (Fn& f : Fns())
        if (f.addr == addr) {
            g_cov = f.hand.data();
            f.in_hand = true;
            return f.probe;
        }
    g_cov = nullptr;
    return nullptr;
}
struct HandHook {
    HandHook() { dt::g_probe = HandProbe; }
};
inline HandHook g_hand_hook;

// ---- inputs ----
struct Slot {
    uint8_t kind = 0;  // 0 a value, 1 a pointer: v = buffer << 16 | offset
    uint8_t size = 4;
    uint64_t v = 0;
};
struct Input {
    Slot reg[7];  // eax ecx edx ebx esi edi ebp
    Slot arg[8];
    uint32_t xmm[8] = {};
    uint64_t seed = 1;
    uint8_t fill[kBufs] = {};  // 0 random words, 1 zero, 2 small numbers, 3 pointers into the buffers, 4 a mix
    std::map<uint32_t, Slot> mem;
    std::map<uint32_t, uint32_t> reax, rxmm;  // stand-in results by call number
    std::map<std::pair<uint32_t, uint32_t>, Slot> poke;  // memory a stand-in call writes: (call, address) -> value
    std::map<uint32_t, uint64_t> cpu;  // 0..7 st(i), 8..15 mm(i), 16 the x87 control word, 17 the zero flag at entry, 18 the x87 status word
};
inline uint32_t BufAddr(uint32_t k) { return dt::g_scratch + kBufOff + (k % kBufs) * kBufSize; }
inline uint64_t Resolve(const Slot& s) { return s.kind ? BufAddr(uint32_t(s.v >> 16)) + (uint32_t(s.v) & 0xFFFF) : s.v; }
inline Slot Val(uint64_t v, uint8_t size = 4) { return Slot{0, size, v}; }
inline Slot Ptr(uint32_t buf, uint32_t off) { return Slot{1, 4, (uint64_t(buf % kBufs) << 16) | (off & 0xFFFC)}; }

inline uint64_t g_r = 0x2545F4914F6CDD1Dull;
inline uint32_t R() {
    g_r ^= g_r << 13, g_r ^= g_r >> 7, g_r ^= g_r << 17;
    return uint32_t(g_r >> 11);
}
inline uint32_t FB(float f) { return dt::Bits(f); }
inline float BF(uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

// one of the x87 stack, the MMX registers, the x87 control word and the zero flag at entry set to another value
inline void ChangeCpu(Input& in) {
    const uint32_t k = R() % 8;
    if (k < 3) {
        const double d = R() % 3 == 0 ? double(int(R() % 9) - 4) : R() % 2 ? double(dt::RandF(-1000, 1000)) : double(dt::OddFloat());
        uint64_t u;
        std::memcpy(&u, &d, 8);
        in.cpu[k == 0 ? 0 : R() % 4] = u;
    } else if (k < 5) in.cpu[8 + R() % 8] = R() % 2 ? (uint64_t(R()) << 32) | R() : 0x0001000100010001ull * (R() % 512);
    else if (k < 6) {
        static const uint32_t words[] = {0x27F, 0x37F, 0x7F, 0x23F, 0xC7F, 0x25F, 0x35F};
        in.cpu[16] = words[R() % 7];
        if (R() % 2) in.cpu[18] = R() & 0x47FF;
    } else in.cpu[17] = R() % 2;
}

inline void Fill(const Input& in) {
    uint64_t s = in.seed * 0x9E3779B97F4A7C15ull + 1;
    for (uint32_t k = 0; k < uint32_t(kBufs); k++) {
        const uint32_t b = BufAddr(k);
        for (uint32_t o = 0; o < kBufSize; o += 4) {
            s ^= s << 13, s ^= s >> 7, s ^= s << 17;
            const uint32_t r = uint32_t(s >> 17);
            uint32_t v = r;
            switch (in.fill[k] % 5) {
            case 1: v = 0; break;
            case 2: v = (r & 1) ? r % 5 : FB(float(r % 1000) / 1000.0f); break;
            case 3: v = BufAddr(r % kBufs) + ((r >> 8) & (kBufSize - 4)); break;
            case 4:  // a mix: pointers into the buffers, small numbers, floats
                v = (r & 3) < 2 ? BufAddr(r % kBufs) + ((r >> 8) & (kBufSize - 4)) : (r & 3) == 2 ? (r >> 4) % 5 : FB(float((r >> 4) % 2000) / 100.0f - 10.0f);
                break;
            }
            dt::W32(b + o, v);
        }
    }
}
inline const Fn* g_fn = nullptr;
inline uint32_t g_end_calls = std::getenv("AT_END") ? uint32_t(std::atoi(std::getenv("AT_END"))) : 500;  // the run ends at this stand-in call
inline void Apply(const Input& in, X86Context& c, const X86Context& live) {
    dt::Reset();
    dt::g_log_end = 0x10000;
    dt::g_end_after = g_end_calls;
    Fill(in);
    c = live;
    uint32_t* regs[7] = {&c.eax, &c.ecx, &c.edx, &c.ebx, &c.esi, &c.edi, &c.ebp};
    for (int i = 0; i < 7; i++) *regs[i] = uint32_t(Resolve(in.reg[i]));
    for (int i = 0; i < 8; i++) c.xmm[i].u[0] = in.xmm[i], c.xmm[i].u[1] = c.xmm[i].u[2] = c.xmm[i].u[3] = 0;
    for (const auto& [i, v] : in.cpu) {
        if (i < 8) std::memcpy(&c.st[(c.top + i) & 7], &v, 8);
        else if (i < 16) c.mm[i - 8] = v;
        else if (i == 16) c.fcw = uint16_t(v);
        else if (i == 17) c.zf = uint32_t(v & 1);
        else if (i == 18) c.fsw = uint16_t(v);
    }
    c.esp = (live.esp - 0x4000) & ~15u;
    for (int i = 7; i >= 0; i--) c.esp -= 4, dt::W32(c.esp, uint32_t(Resolve(in.arg[i])));
    c.esp -= 4, dt::W32(c.esp, 0x00C0FFEE);
    for (const auto& [a, s] : in.mem) {
        const uint64_t v = Resolve(s);
        std::memcpy(&kernel::G<uint8_t>(a), &v, s.size);
    }
    for (const uint32_t* p = g_fn ? g_fn->slots : nullptr; p && *p; p += 2) dt::W32(p[0], p[1]);
    std::memset(dt::g_set_eax, 0, sizeof dt::g_set_eax);
    std::memset(dt::g_set_xmm0, 0, sizeof dt::g_set_xmm0);
    for (const auto& [k, v] : in.reax)
        if (k < dt::kRets) dt::g_ret_eax[k] = v, dt::g_set_eax[k] = 1;
    for (const auto& [k, v] : in.rxmm)
        if (k < dt::kRets) dt::g_ret_xmm0[k] = v, dt::g_set_xmm0[k] = 1;
    dt::g_poke.clear();
    for (const auto& [k, x] : in.poke) dt::g_poke.push_back({k.first, k.second, x.size, Resolve(x)});
    dt::g_ret_seed = uint32_t(in.seed) | 1, dt::g_ret_bufs = BufAddr(0), dt::g_ret_span = kBufs * kBufSize - 0x1000;
    g_esp0 = c.esp;
    dt::g_stack_top = c.esp + 0x24;
}

// an input as one line of text (the corpus files), and back
inline std::string Text(const Input& in) {
    std::string s;
    char t[64];
    const auto slot = [&](const char* p, uint32_t i, const Slot& x) {
        std::snprintf(t, sizeof t, "%s%X=%u:%u:%llX ", p, i, x.kind, x.size, (unsigned long long)x.v);
        s += t;
    };
    for (int i = 0; i < 7; i++) slot("r", uint32_t(i), in.reg[i]);
    for (int i = 0; i < 8; i++) slot("a", uint32_t(i), in.arg[i]);
    for (int i = 0; i < 8; i++) std::snprintf(t, sizeof t, "x%X=%X ", i, in.xmm[i]), s += t;
    std::snprintf(t, sizeof t, "seed=%llX fill=", (unsigned long long)in.seed), s += t;
    for (int k = 0; k < kBufs; k++) s += char('0' + in.fill[k]);
    s += ' ';
    for (const auto& [a, x] : in.mem) slot("m", a, x);
    for (const auto& [k, x] : in.poke)
        std::snprintf(t, sizeof t, "p%X=%u:%u:%llX:%X ", k.second, x.kind, x.size, (unsigned long long)x.v, k.first), s += t;
    for (const auto& [k, v] : in.reax) std::snprintf(t, sizeof t, "e%X=%X ", k, v), s += t;
    for (const auto& [k, v] : in.rxmm) std::snprintf(t, sizeof t, "q%X=%X ", k, v), s += t;
    for (const auto& [k, v] : in.cpu) std::snprintf(t, sizeof t, "c%X=%llX ", k, (unsigned long long)v), s += t;
    return s;
}
inline bool Parse(const std::string& line, Input& in) {
    in = Input{};
    const char* p = line.c_str();
    while (*p) {
        while (*p == ' ' || *p == '\n' || *p == '\r') p++;
        if (!*p) break;
        char c = *p;
        unsigned long long i = 0, kind = 0, size = 0, v = 0;
        int n = 0;
        if (!std::strncmp(p, "seed=", 5)) {
            if (std::sscanf(p, "seed=%llX%n", &v, &n) < 1) return false;
            in.seed = v;
        } else if (!std::strncmp(p, "fill=", 5)) {
            p += 5;
            for (int k = 0; k < kBufs && *p >= '0' && *p <= '4'; k++) in.fill[k] = uint8_t(*p++ - '0');
        } else if (c == 'r' || c == 'a' || c == 'm') {
            if (std::sscanf(p + 1, "%llX=%llu:%llu:%llX%n", &i, &kind, &size, &v, &n) < 4) return false;
            n++;
            const Slot s{uint8_t(kind), uint8_t(size), v};
            if (c == 'r' && i < 7) in.reg[i] = s;
            else if (c == 'a' && i < 8) in.arg[i] = s;
            else if (c == 'm') in.mem[uint32_t(i)] = s;
        } else if (c == 'p') {
            unsigned call = 0;
            if (std::sscanf(p + 1, "%llX=%llu:%llu:%llX:%X%n", &i, &kind, &size, &v, &call, &n) < 5) return false;
            n++;
            in.poke[{call, uint32_t(i)}] = Slot{uint8_t(kind), uint8_t(size), v};
        } else if (c == 'x' || c == 'e' || c == 'q' || c == 'c') {
            if (std::sscanf(p + 1, "%llX=%llX%n", &i, &v, &n) < 2) return false;
            n++;
            if (c == 'x' && i < 8) in.xmm[i] = uint32_t(v);
            if (c == 'e') in.reax[uint32_t(i)] = uint32_t(v);
            if (c == 'q') in.rxmm[uint32_t(i)] = uint32_t(v);
            if (c == 'c') in.cpu[uint32_t(i)] = v;
        } else return false;
        p += n;
        while (*p && *p != ' ' && *p != '\n') p++;
    }
    return true;
}

// ---- running one input in a child ----
enum Status { kOk = 0, kFault = 3, kICall = 4, kOther = 5, kHang = 6 };
inline uint8_t* g_base = nullptr;
// the stand-in results the run has seen so far (eax and xmm0 by call number), for the search: also on a fault, so a
// fault on a made-up pointer a stand-in returned can make that result a pointer to a buffer
inline void SaveCalls() {
    const uint32_t n = std::min<uint32_t>((dt::R32(dt::g_scratch) - dt::g_scratch - 8) / 100, uint32_t(kMaxRet));
    g_sh->ncall = n;
    for (uint32_t k = 0; k < n; k++) g_sh->ret_eax[k] = dt::g_seen_eax[k], g_sh->ret_xmm0[k] = dt::g_seen_xmm0[k], g_sh->ret_fn[k] = dt::R32(dt::g_scratch + 8 + 100 * k);
}
inline void OnChildFault(int, siginfo_t* info, void*) {
    const uint8_t* a = static_cast<uint8_t*>(info->si_addr);
    g_sh->fault = (a >= g_base && a < g_base + 0x100000000ull) ? uint32_t(a - g_base) : 0xFFFFFFFFu;
    SaveCalls();
    _exit(kFault);
}
inline int Wait(pid_t pid) {
    int st = 0;
    while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
    if (WIFEXITED(st)) return WEXITSTATUS(st);
    return WIFSIGNALED(st) && WTERMSIG(st) == SIGALRM ? kHang : kOther;
}
inline void ClearShared(int ndirs, bool cov) {
    if (cov) std::memset(g_sh->cov, 0, size_t(ndirs));
    g_sh->ncmp = g_sh->nrd = g_sh->ncall = g_sh->fault = g_sh->icall = g_sh->done = 0;
}
// a search run of the probe: the directions it took in g_sh->cov, its logs in g_sh
inline int Exec(const Fn& f, const Input& in, const X86Context& live, uint8_t* base) {
    ClearShared(f.ndirs, true);
    const pid_t pid = fork();
    if (pid == 0) {
        struct sigaction sa {};
        sa.sa_sigaction = OnChildFault;
        sa.sa_flags = SA_SIGINFO;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGSEGV, &sa, nullptr);
        sigaction(SIGBUS, &sa, nullptr);
        signal(SIGALRM, SIG_DFL);
        { itimerval tv{}; tv.it_value.tv_usec = 700000; setitimer(ITIMER_REAL, &tv, nullptr); }
        X86Context c;
        Apply(in, c, live);
        g_cov = g_sh->cov;
        g_log = true;
        dt::g_stand = true;
        dt::g_testing = f.addr;
        // a stand-in that ends the run (dt::DTestNoReturn: STANDIN_NORET, dt::g_end_after) ends it here, as the
        // checker does
        try {
            f.probe(c, base);
        } catch (const X86Resume&) {
            throw;
        } catch (...) {
        }
        g_log = false;
        SaveCalls();
        g_sh->done = 1;
        _exit(kOk);
    }
    return pid < 0 ? kOther : Wait(pid);
}

// ---- the search ----
struct Entry {
    Input in;
    std::vector<uint8_t> cov;
    std::vector<Cmp> cmp;
    std::vector<Read> rd;
    bool partial = false;  // the run faulted: a start for the search, never a case to compare
    std::vector<uint32_t> reax, rxmm;
};
// a place an input value comes from
struct Ref {
    int kind;  // 0 reg, 1 arg, 2 xmm, 3 memory, 4 stand-in eax, 5 stand-in xmm0, 6 memory after a stand-in call
    uint32_t i, size, call = 0;
    uint32_t age = 0;  // how long before the compare it was read
};
inline bool MemSlot(uint32_t a) {
    if (a >= g_esp0 && a < g_esp0 + 0x24) return false;   // the arguments
    if (a >= g_esp0 - 0x8000 && a < g_esp0) return true;  // the frame: what a callee fills
    if (a >= dt::g_scratch && a < dt::g_scratch + 0x10000) return false;  // the stand-in log
    for (const uint32_t* p = g_fn ? g_fn->slots : nullptr; p && *p; p += 2) if (a >= p[0] - 3 && a < p[0] + 4) return false;
    return (a >= 0x00897240u && a < 0x0098FB80u) || (a >= 0x00991160u && a < 0x00991240u) || a >= 0x01000000u;
}
inline uint64_t RefValue(const Entry& e, const Ref& r) {
    switch (r.kind) {
    case 0: return Resolve(e.in.reg[r.i]);
    case 1: return Resolve(e.in.arg[r.i]);
    case 2: return e.in.xmm[r.i];
    case 3: for (const Read& d : e.rd) if (d.addr == r.i) return d.v; return 0;
    case 4: return r.i < e.reax.size() ? e.reax[r.i] : 0;
    default: return r.i < e.rxmm.size() ? e.rxmm[r.i] : 0;
    }
}
inline void Set(Input& in, const Ref& r, const Slot& s) {
    switch (r.kind) {
    case 0: in.reg[r.i] = s; break;
    case 1: in.arg[r.i] = s; break;
    case 2: in.xmm[r.i] = uint32_t(s.v); break;
    case 3: {
        Slot x = s;
        x.size = uint8_t(r.size);
        if (x.size != 4) x.kind = 0;
        in.mem[r.i] = x;
        break;
    }
    case 6: {
        Slot x = s;
        x.size = uint8_t(r.size);
        if (x.size != 4) x.kind = 0;
        in.poke[{r.call, r.i}] = x;
        break;
    }
    case 4: in.reax[r.i] = uint32_t(Resolve(s)); break;
    default: in.rxmm[r.i] = uint32_t(s.v); break;
    }
}
// every place in an entry holding the value v before the compare c, the latest read first
template <class Eq>
inline void AnyRefs(const Entry& e, const Cmp& c, Eq eq, std::vector<Ref>& out) {
    const size_t from = out.size();
    std::set<uint32_t> had;
    for (size_t k = e.rd.size(); k-- > 0;) {
        const Read& d = e.rd[k];
        if (d.idx >= c.nrd || !MemSlot(d.addr) || !eq(d.v, d.size) || !had.insert(d.addr).second) continue;
        const uint32_t age = c.nrd - d.idx;
        if (d.call) out.push_back({6, d.addr, d.size, d.call - 1, age * 2});
        if (!(d.addr >= g_esp0 - 0x8000 && d.addr < g_esp0)) out.push_back({3, d.addr, d.size, 0, age * 2 + (d.call ? 1 : 0)});
        if (had.size() > 40) break;
    }
    for (uint32_t k = std::min<uint32_t>(uint32_t(e.reax.size()), c.call); k-- > 0;)
        if (eq(e.reax[k], 4)) out.push_back({4, k, 4, 0, (c.call - k) * 3 - 2});
    for (uint32_t i = 0; i < 7; i++) if (eq(uint32_t(Resolve(e.in.reg[i])), 4)) out.push_back({0, i, 4, 0, 10});
    for (uint32_t i = 0; i < 8; i++) if (eq(uint32_t(Resolve(e.in.arg[i])), 4)) out.push_back({1, i, 4, 0, 8});
    std::stable_sort(out.begin() + long(from), out.end(), [](const Ref& a, const Ref& b) { return a.age < b.age; });
    if (out.size() > from + 40) out.resize(from + 40);
}
inline void IntRefs(const Entry& e, uint32_t v, std::vector<Ref>& out, const Cmp& c) {
    AnyRefs(e, c, [&](uint64_t x, uint32_t size) {
        if (size > 4) return false;
        const uint32_t mask = size == 4 ? 0xFFFFFFFFu : (1u << (8 * size)) - 1;
        return uint32_t(x) == v || (size < 4 && uint32_t(x) == (v & mask) && v <= mask) ||
               (size == 4 && v < 0x100 && (uint32_t(x) & 0xFF) == v && (uint32_t(x) & 0xFFFF0000u));
    }, out);
    for (uint32_t i = 0; i < 8; i++) if (e.in.xmm[i] == v) out.push_back({2, i, 4, 0, 10});
}
inline void IntRefs(const Entry& e, uint32_t v, std::vector<Ref>& out) { IntRefs(e, v, out, Cmp{0, 0, 0, 0, 0, 0, 0xFFFFFFFFu, 0xFFFFFFFFu}); }
inline void FloatRefs(const Entry& e, double v, std::vector<Ref>& out, const Cmp& c) {
    AnyRefs(e, c, [&](uint64_t x, uint32_t size) {
        double d;
        std::memcpy(&d, &x, 8);
        if (size == 4) d = double(BF(uint32_t(x)));
        else if (size != 8) return false;
        return d == v || (std::isnan(v) && std::isnan(d));
    }, out);
    for (uint32_t i = 0; i < 8; i++) if (double(BF(e.in.xmm[i])) == v) out.push_back({2, i, 4, 0, 10});
    for (uint32_t k = std::min<uint32_t>(uint32_t(e.rxmm.size()), c.call); k-- > 0;)
        if (double(BF(e.rxmm[k])) == v) out.push_back({5, k, 4, 0, (c.call - k) * 3 - 2});
}
inline uint64_t FloatAs(const Ref& r, double v) {
    if ((r.kind == 3 || r.kind == 6) && r.size == 8) {
        uint64_t u;
        std::memcpy(&u, &v, 8);
        return u;
    }
    return FB(float(v));
}
inline float Ulp(float f, int dir) { return std::nextafter(f, dir > 0 ? INFINITY : -INFINITY); }

inline void Flat(uint8_t* base, bool on) {
    if (!DTestFlatRanges) return;
    const uint32_t* r;
    for (uint32_t i = 0, n = DTestFlatRanges(&r); i < n; i++)
        mprotect(base + r[2 * i], r[2 * i + 1], on ? PROT_READ | PROT_WRITE : PROT_NONE);
}
struct Search {
    const Fn& f;
    const X86Context& live;
    uint8_t* base;
    std::vector<Entry> corpus;
    std::vector<uint8_t> seen;  // directions only faulting runs took so far
    bool whole = false;         // a run that ended is in the corpus
    uint32_t npartial = 0;
    std::vector<uint8_t> total;
    std::vector<uint32_t> dict, globals;
    std::map<std::pair<size_t, int>, int> tried;  // (entry, branch) directed rounds
    std::vector<Input> seeds;
    uint32_t execs = 0, faults = 0, hangs = 0, icalls = 0, others = 0, unfixed = 0;
    int hit = 0;
    double t0;
    // AT_DEEP=1: many fresh inputs mended a few times each, in place of a few mended 600 times: for a function that
    // loops over a count it is given (a large one faults past the end of its buffer whatever is mended)
    const bool deep = std::getenv("AT_DEEP") != nullptr;
    Search(const Fn& fn, const X86Context& l, uint8_t* b) : f(fn), live(l), base(b), total(size_t(fn.ndirs), 0) {
        seen.assign(size_t(fn.ndirs), 0);
        // the body's constants; addresses in the image apart, used rarely: a global's address in a register aliases the
        // global with a made-up object, which the game may never do (a decomp that reads the global once would differ)
        for (int i = 0; i < f.nconsts; i++)
            (f.consts[i] < 0x00011000u || f.consts[i] >= 0x009A1000u ? dict : globals).push_back(f.consts[i]);
        for (uint32_t v : {0u, 1u, 2u, 3u, 4u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFu, 0x100u, 0xFFFFu, 0x10000u}) dict.push_back(v);
        for (float x : {0.0f, -0.0f, 1.0f, -1.0f, 0.5f, -0.5f, 2.0f, 1e-6f, 1e6f, 1e30f, -1e30f, 1e-40f}) dict.push_back(FB(x));
        for (uint32_t v : {0x7FC00000u, 0xFFC00000u, 0x7FA12345u, 0x7F800000u, 0xFF800000u}) dict.push_back(v);
    }
    static double Now() {
        timespec t;
        clock_gettime(CLOCK_MONOTONIC, &t);
        return double(t.tv_sec) + t.tv_nsec * 1e-9;
    }
    uint32_t DictWord() { return !globals.empty() && R() % 16 == 0 ? globals[R() % globals.size()] : dict[R() % dict.size()]; }
    Slot RandomSlot() {
        switch (R() % 8) {
        case 0: case 1: return Ptr(R(), R() % 4 ? 0 : (R() % 0x100) * 4);
        case 2: case 3: return Val(DictWord());
        case 4: return Val(R() % 64);
        case 5: return Val(FB(dt::OddFloat()));
        default: return Val(R());
        }
    }
    Input Fresh() {
        Input in;
        for (auto& s : in.reg) s = RandomSlot();
        for (auto& s : in.arg) s = RandomSlot();
        for (auto& x : in.xmm) x = R() % 3 ? FB(dt::RandF(-1000, 1000)) : FB(dt::OddFloat());
        in.seed = (uint64_t(R()) << 32) | R();
        for (auto& m : in.fill) m = uint8_t(R() % 3 ? 4 : R() % 4);
        // AT_DEEP: the words above the eight arguments too, for a function that takes up to 16
        if (deep) for (uint32_t i = 8; i < 16; i++) in.mem[g_esp0 + 4 + 4 * i] = RandomSlot();
        for (uint32_t i = R() % 2 ? R() % 6 : 0; i; i--) ChangeCpu(in);
        return in;
    }
    // what a run left in g_sh, as an entry
    Entry Take(const Input& in) const {
        Entry e;
        e.in = in;
        e.cov.assign(g_sh->cov, g_sh->cov + f.ndirs);
        e.cmp.assign(g_sh->cmp, g_sh->cmp + g_sh->ncmp);
        for (uint32_t i = g_sh->nrd > uint32_t(kMaxRd) ? g_sh->nrd - kMaxRd : 0; i < g_sh->nrd; i++) e.rd.push_back(g_sh->rd[i % kMaxRd]);
        e.reax.assign(g_sh->ret_eax, g_sh->ret_eax + std::min<uint32_t>(g_sh->ncall, kMaxRet));
        e.rxmm.assign(g_sh->ret_xmm0, g_sh->ret_xmm0 + std::min<uint32_t>(g_sh->ncall, kMaxRet));
        return e;
    }
    // runs an input, mending a fault on a made-up pointer (the slot nearest below the address becomes a pointer to a
    // buffer) or an indirect call to unknown code (the slot holding the target becomes a function that only
    // returns) a few times; keeps it when it takes a new direction
    bool Try(Input in) {
        for (int fix = 0, loose = 0; fix < (!whole ? (deep ? 40 : 600) : 100); fix++) {
            if (Deadline()) return false;
            execs++;
            const int st = Exec(f, in, live, base);
            if (st == kOk && g_sh->done) return Keep(in);
            if (st == kHang) { hangs++; return false; }
            if (st != kFault && st != kICall) { others++; return false; }
            (st == kFault ? faults : icalls)++;
            Entry e = Take(in);
            if (npartial < 300) {
                bool fresh = false;
                for (int d = 0; d < f.ndirs; d++)
                    if (g_sh->cov[d] && !total[size_t(d)] && !seen[size_t(d)]) fresh = true, seen[size_t(d)] = 1;
                if (fresh) {
                    npartial++;
                    corpus.push_back(e);
                    corpus.back().partial = true;
                }
            }
            std::vector<Ref> refs;
            Ref best{-1, 0, 4};
            if (st == kICall) {
                IntRefs(e, g_sh->icall, refs);
                refs.erase(std::remove_if(refs.begin(), refs.end(), [](const Ref& r) { return r.kind == 6; }), refs.end());
                if (refs.empty())  // a slot anywhere (a vtable in the image)
                    for (size_t k = e.rd.size(); k-- > 0;)
                        if (e.rd[k].size == 4 && uint32_t(e.rd[k].v) == g_sh->icall) {
                            refs.push_back({3, e.rd[k].addr, 4});
                            break;
                        }
                uint32_t pop = 0, stub = 0;
                for (const uint32_t* p = f.pops; p && *p; p += 2) if (p[0] == g_sh->icall_ret) pop = p[1];
                for (uint32_t n = 0; const auto& [t, q] : Stubs()) if (q == pop && R() % ++n == 0) stub = t;
                if (std::getenv("AT_VERBOSE")) std::fprintf(stderr, "DAUTOV %08X icall %08X from %08X refs %zu stub %08X\n", f.addr, g_sh->icall, g_sh->icall_ret, refs.size(), stub);
                if (refs.empty() || !stub) {
                    unfixed++;
                    return false;
                }
                Set(in, refs[0], Val(stub));
                continue;
            }
            const uint32_t ea = g_sh->fault;
            // a null pointer may come from a lookup that did not match (a handle's place and count): one of the last
            // compares made to come out the other way, or one of the last words read made small
            // a word of 16 bits read just before is an index: made small
            if (!e.rd.empty() && R() % 2) {
                const Read& d = e.rd[e.rd.size() - 1 - R() % std::min<size_t>(e.rd.size(), 2)];
                if (d.size == 2 && uint32_t(d.v) > 8 && MemSlot(d.addr)) {
                    Set(in, d.call ? Ref{6, d.addr, d.size, d.call - 1} : Ref{3, d.addr, d.size}, Val(R() % 9));
                    continue;
                }
            }
            const bool lookup = ea < 0x4000 && !e.cmp.empty() && !e.rd.empty() && !e.cmp.back().hasf && e.cmp.back().a != e.cmp.back().b &&
                                (uint32_t(e.rd.back().v) == e.cmp.back().a || uint32_t(e.rd.back().v) == e.cmp.back().b);
            if (lookup && R() % 8) {
                const Read& d = e.rd.back();
                const Cmp& c = e.cmp.back();
                if (MemSlot(d.addr)) {
                    Set(in, d.call ? Ref{6, d.addr, d.size, d.call - 1} : Ref{3, d.addr, d.size}, Val(uint32_t(d.v) == c.b ? c.a : c.b));
                    continue;
                }
            }
            if (ea < 0x4000 && R() % 5 < 3) {
                if (!e.cmp.empty() && R() % 4) {
                    const Cmp& c = e.cmp[e.cmp.size() - 1 - (R() % 3 ? 0 : R() % std::min<size_t>(e.cmp.size(), 3))];
                    if (!c.hasf) {
                        bool side = R() % 2;
                        if (R() % 4 && !e.rd.empty()) side = uint32_t(e.rd.back().v) == c.b;  // the word read last
                        IntRefs(e, side ? c.b : c.a, refs, c);
                        if (!refs.empty()) {
                            Set(in, refs[R() % 2 ? 0 : R() % std::min<size_t>(refs.size(), 3)], Val((side ? c.a : c.b) + (R() % 3 ? 0 : R() % 3 - 1)));
                            continue;
                        }
                    }
                } else if (!e.rd.empty()) {
                    const Read& d = e.rd[e.rd.size() - 1 - R() % std::min<size_t>(e.rd.size(), 6)];
                    if (MemSlot(d.addr)) {
                        Set(in, d.call ? Ref{6, d.addr, d.size, d.call - 1} : Ref{3, d.addr, d.size}, Val(R() % 0x540));
                        continue;
                    }
                }
            }
            uint32_t bestd = 0xFFFFFFFFu;
            // a small address is near many values: there most often the last one read is the pointer (when is the call
            // number and the place among the reads), else the nearest below
            const bool recent = ea < 0x4000 || R() % 4 == 0;
            uint64_t bestw = 0;
            const auto consider = [&](const Ref& r, uint64_t v, uint64_t when = 0) {
                const uint32_t d = ea - uint32_t(v) + 0x100;  // from 0x100 below the value to 0x3F00 above it
                if (d >= 0x4000) return;
                if (recent) {
                    if (best.kind < 0 || when >= bestw || R() % 24 == 0) bestw = when, best = r;
                } else if (d < bestd) bestd = d, best = r;
            };
            for (uint32_t i = 0; i < 7; i++) consider({0, i, 4}, Resolve(in.reg[i]));
            for (uint32_t i = 0; i < 8; i++) consider({1, i, 4}, Resolve(in.arg[i]));
            for (size_t k = 0; k < e.rd.size(); k++) {
                const Read& d = e.rd[k];
                if (d.size == 4 && MemSlot(d.addr)) consider(d.call ? Ref{6, d.addr, 4, d.call - 1} : Ref{3, d.addr, 4}, d.v, uint64_t(d.call) * 100000 + k + 1);
            }
            for (uint32_t k = 0; k < e.reax.size(); k++) consider({4, k, 4}, e.reax[k], uint64_t(k + 1) * 100000);
            if (best.kind < 0 && loose < 200 && (!e.reax.empty() || !e.rd.empty())) {
                // an address made from an index (a result or a word times a size): one of the last results or words
                // read made small
                loose++;
                const uint32_t v = R() % 3 ? 0 : R() % 4;
                if (!e.reax.empty() && (e.rd.empty() || R() % 4)) {
                    uint32_t back = 0;
                    while (back + 1 < e.reax.size() && back < 6 && R() % 3 == 0) back++;
                    Set(in, {4, uint32_t(e.reax.size()) - 1 - back, 4}, Val(v));
                } else {
                    const Read& d = e.rd[e.rd.size() - 1 - R() % std::min<size_t>(e.rd.size(), 5)];
                    if (d.size == 4 && MemSlot(d.addr)) Set(in, d.call ? Ref{6, d.addr, 4, d.call - 1} : Ref{3, d.addr, 4}, Val(v));
                }
                continue;
            }
            if (best.kind < 0) {
                unfixed++;
                if (std::getenv("AT_VERBOSE")) {
                    std::fprintf(stderr, "DAUTOV %08X fault at %08X not mended: %u reads, last", f.addr, ea, g_sh->nrd);
                    for (uint32_t i = g_sh->nrd > 6 ? g_sh->nrd - 6 : 0; i < g_sh->nrd; i++)
                        std::fprintf(stderr, " [%08X]=%llX", g_sh->rd[i % kMaxRd].addr, (unsigned long long)g_sh->rd[i % kMaxRd].v);
                    std::fprintf(stderr, "\n");
                }
                return false;
            }
            if (std::getenv("AT_VERBOSE") && execs % 50 < 6) std::fprintf(stderr, "DAUTOV %08X fault at %08X: %d %X call %u, reads %u calls %zu last %08X\n", f.addr, ea, best.kind, best.i, best.call, g_sh->nrd, e.reax.size(), g_sh->nrd ? g_sh->rd[(g_sh->nrd - 1) % kMaxRd].addr : 0);
            if (best.kind == 4) Set(in, best, Val(BufAddr(R()) + 0x100));
            else Set(in, best, Ptr(R(), 0x100));
        }
        return false;
    }
    bool Keep(const Input& in) {
        bool fresh = !whole;
        whole = true;
        for (int d = 0; d < f.ndirs; d++)
            if (g_sh->cov[d] && !total[size_t(d)]) fresh = true, total[size_t(d)] = 1, hit++;
        if (!fresh) return false;
        corpus.push_back(Take(in));
        for (const Cmp& c : corpus.back().cmp) {
            if (dict.size() > 6000) break;
            dict.push_back(c.a), dict.push_back(c.b);
            if (c.hasf) dict.push_back(FB(float(c.fa))), dict.push_back(FB(float(c.fb)));
        }
        if (std::getenv("AT_VERBOSE")) std::fprintf(stderr, "DAUTOV %08X exec %u: %d/%d\n", f.addr, execs, hit, f.ndirs);
        return true;
    }
    int round_no = 0;
    uint32_t max_execs = 4000;
    double max_secs = 40;
    bool Deadline() const { return execs >= max_execs || Now() - t0 > max_secs || (whole && hit == f.ndirs); }

    // directed: make the not-taken direction of a branch an entry reached, from its compare operands
    void Directed(size_t ei, int br, int round) {
        const Entry e = corpus[ei];
        std::vector<std::pair<uint32_t, Input>> cand;
        const auto add = [&](const std::vector<Ref>& refs, const std::vector<uint64_t>& vals, bool fl) {
            for (uint32_t ri = 0; ri < refs.size(); ri++)
                for (uint32_t vi = 0; vi < vals.size(); vi++) {
                    const Ref& r = refs[ri];
                    const uint64_t v = vals[vi];
                    Input in = e.in;
                    Set(in, r, Val(fl ? FloatAs(r, BF(uint32_t(v))) : v, uint8_t(r.size)));
                    if (fl && r.kind == 3 && r.size == 8) {
                        Slot s = Val(FloatAs(r, double(BF(uint32_t(v)))), 8);
                        in.mem[r.i] = s;
                    }
                    cand.emplace_back(ri * 3 + vi + R() % 6 + (round ? R() % 60 : 0), std::move(in));
                }
        };
        int records = 0;
        for (const Cmp& c : e.cmp) {
            const bool sw = f.pair[br] < 0;
            if (sw ? c.dir != SwitchRecord(br) : c.dir != br && c.dir != f.pair[br]) continue;
            if (++records > 6) break;
            std::vector<Ref> ra, rb;
            IntRefs(e, c.a, ra, c);
            if (sw) {
                // the table indices of the case; the index is often the input less a constant (a dec, a sub)
                std::vector<uint64_t> idx;
                for (const uint32_t* p = f.sw; *p != 0xFFFFFFFFu; p += 2)
                    if (int(p[0]) == br) idx.push_back(p[1]);
                std::vector<int32_t> offs = {0, 1, -1, 2, -2, 3, -3, 4, -4, 8, -8};
                for (int i = 0; i < f.nconsts && offs.size() < 48; i++)
                    if (f.consts[i] > 8 && f.consts[i] < 0x10000) offs.push_back(int32_t(f.consts[i])), offs.push_back(-int32_t(f.consts[i]));
                for (int32_t d : offs) {
                    std::vector<Ref> rd;
                    IntRefs(e, c.a + uint32_t(d), rd, c);
                    std::vector<uint64_t> shifted;
                    for (uint64_t x : idx) shifted.push_back(uint32_t(x) + uint32_t(d));
                    add(rd, shifted, false);
                }
                continue;
            }
            IntRefs(e, c.b, rb, c);
            const uint32_t a = c.a, b = c.b;
            add(ra, {b, b + 1, b - 1, b + 2, b - 2, 0, 1, 0xFFFFFFFFu, 0x80000000u, a ^ b, a & ~b, a | b, a + 1, a - 1, ~a}, false);
            add(rb, {a, a + 1, a - 1, 0}, false);
            if (c.hasf) {
                std::vector<Ref> fa, fb;
                FloatRefs(e, c.fa, fa, c);
                FloatRefs(e, c.fb, fb, c);
                const float x = float(c.fa), y = float(c.fb);
                add(fa, {FB(y), FB(Ulp(y, 1)), FB(Ulp(y, -1)), FB(-x), FB(0.0f), FB(-0.0f), 0x7FC00000u, FB(y + 1), FB(y - 1),
                         FB(y * 2), FB(y * 0.5f), FB(-y)}, true);
                add(fb, {FB(x), FB(Ulp(x, 1)), FB(Ulp(x, -1)), FB(0.0f), 0x7FC00000u, FB(-x)}, true);
            }
        }
        std::stable_sort(cand.begin(), cand.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
        if (cand.size() > 64) cand.resize(64);
        for (auto& [rank, in] : cand) {
            if (Deadline()) return;
            Try(in);
            if (BranchDone(br)) return;
        }
    }
    // the places a compare's operands depend on, found by changing each a little and running again; then the change
    // that makes the operands meet is worked out: exact steps for words, one linear step for floats, and the bytes
    // of a word put together from byte reads
    void Influence(size_t ei, int br, int round) {
        const Entry e = corpus[ei];
        const auto mine = [&](int32_t d) { return d == br || (f.pair[br] >= 0 && d == f.pair[br]); };
        std::vector<size_t> recs;
        for (size_t i = 0; i < e.cmp.size(); i++) if (mine(e.cmp[i].dir)) recs.push_back(i);
        if (recs.empty() || f.pair[br] < 0) return;
        const size_t ord = size_t(round) % recs.size();
        const Cmp c = e.cmp[recs[ord]];
        std::vector<Ref> refs;
        AnyRefs(e, c, [](uint64_t, uint32_t size) { return size <= 4; }, refs);
        for (uint32_t i = 0; i < 8; i++) refs.push_back({2, i, 4});
        for (uint32_t k = std::min<uint32_t>(uint32_t(e.rxmm.size()), c.call), n = 0; k-- > 0 && n < 8; n++) refs.push_back({5, k, 4});
        const auto value = [&](const Ref& r) -> uint32_t {
            if (r.kind == 6) {  // the word as that call left it
                for (const Read& d : e.rd) if (d.addr == r.i && d.call == r.call + 1) return uint32_t(d.v);
                for (const Read& d : e.rd) if (d.addr == r.i && d.call > r.call) return uint32_t(d.v);
            }
            return uint32_t(RefValue(e, r));
        };
        struct Inf { Ref r; uint32_t v; uint32_t d; double slope; bool flt; };
        std::vector<Inf> inf;
        for (const Ref& r : refs) {
            if (Deadline() || BranchDone(br)) return;
            const uint32_t v = value(r);
            const float x = BF(v);
            const bool fl = r.size == 4 && (r.kind == 2 || r.kind == 5 || (std::fabs(x) > 1e-20f && std::fabs(x) < 1e20f) || (c.hasf && v == 0));
            for (int as = fl ? 1 : 0; as >= 0; as--) {
                if (as && !c.hasf) continue;
                if (!as && c.hasf && fl) continue;
                const float nx = x + (std::fabs(x) > 1e-3f ? x * 0.01f : 0.01f);
                const uint32_t nv = as ? FB(nx) : v + 1;
                Input in = e.in;
                Set(in, r, Val(nv, uint8_t(r.size)));
                execs++;
                if (Exec(f, in, live, base) != kOk || !g_sh->done) continue;
                size_t n = 0, at = g_sh->ncmp;
                for (size_t i = 0; i < g_sh->ncmp; i++) if (mine(g_sh->cmp[i].dir) && n++ == ord) { at = i; break; }
                if (at == g_sh->ncmp) { Keep(in); continue; }
                const Cmp& q = g_sh->cmp[at];
                if (c.hasf) {
                    const double d = (q.fa - q.fb) - (c.fa - c.fb);
                    if (d != 0 && std::isfinite(d)) inf.push_back({r, v, 0, d / (as ? double(nx) - double(x) : 1.0), as != 0});
                } else if (q.a - q.b != c.a - c.b) inf.push_back({r, v, (q.a - q.b) - (c.a - c.b), 0, false});
                Keep(in);
            }
        }
        const auto attempt = [&](Input in) { if (!Deadline() && !BranchDone(br)) Try(std::move(in)); };
        if (c.hasf) {
            const double gap = c.fa - c.fb;
            for (const Inf& i : inf)
                for (double k : {1.0, 1.001, 0.999, 1.1, 0.9, 2.0, 0.0}) {
                    Input in = e.in;
                    const double step = k == 0.0 ? (gap / i.slope > 0 ? -1e6 : 1e6) : -gap / i.slope * k;
                    Set(in, i.r, i.flt ? Val(FB(float(double(BF(i.v)) + step)), uint8_t(i.r.size)) : Val(uint32_t(int32_t(double(int32_t(i.v)) + step)), uint8_t(i.r.size)));
                    attempt(std::move(in));
                }
            return;
        }
        const uint32_t gap = c.b - c.a;
        for (const Inf& i : inf)
            for (int32_t t : {0, 1, -1}) {
                const int64_t want = int64_t(int32_t(gap)) + t, d = int32_t(i.d);
                if (d == 0 || want % d) continue;
                Input in = e.in;
                Set(in, i.r, Val(uint32_t(int64_t(i.v) + want / d), uint8_t(i.r.size)));
                attempt(std::move(in));
            }
        // a word put together from shifted parts: every part whose step is a power of two set to its share
        for (int32_t t : {0, 1, -1}) {
            Input in = e.in;
            const uint32_t w = c.b + uint32_t(t);
            std::set<uint32_t> had;
            for (const Inf& i : inf)
                if (i.d && !(i.d & (i.d - 1)) && had.insert(i.d).second) {
                    uint32_t next = 0;
                    for (const Inf& j : inf) if (j.d > i.d && !(j.d & (j.d - 1)) && (!next || j.d < next)) next = j.d;
                    Set(in, i.r, Val((w / i.d) & (next ? next / i.d - 1 : 0xFFFFFFFFu), uint8_t(i.r.size)));
                }
            if (had.size() > 1) attempt(std::move(in));
        }
    }
    struct Rng {
        using result_type = uint32_t;
        static constexpr uint32_t min() { return 0; }
        static constexpr uint32_t max() { return 0xFFFFFFFFu; }
        uint32_t operator()() { return R(); }
    };
    // a switch case's record: its switch's index value, logged under -1 - (the switch's first case direction)
    int SwitchRecord(int d) const { return f.pair[d] < 0 ? f.pair[d] : 0; }
    bool BranchDone(int br) const {
        return f.pair[br] >= 0 ? total[size_t(br)] && total[size_t(f.pair[br])] : total[size_t(br)] != 0;
    }

    void Havoc() {
        const size_t ei = corpus.size() > 1 && R() % 3 == 0 ? corpus.size() - 1 - R() % std::min<size_t>(corpus.size(), 4)
                                                            : R() % corpus.size();
        const Entry& e = corpus[ei];
        Input in = e.in;
        const int n = 1 + int(R() % 4);
        for (int k = 0; k < n; k++) {
            const uint32_t r = R() % 12;
            Slot v = RandomSlot();
            if (R() % 4 == 0) {  // nudge the current value
                Slot* s = R() % 2 ? &in.reg[R() % 7] : &in.arg[R() % 8];
                if (s->kind == 0) {
                    const uint32_t u = uint32_t(s->v);
                    switch (R() % 5) {
                    case 0: s->v = u + 1; break;
                    case 1: s->v = u - 1; break;
                    case 2: s->v = u ^ (1u << (R() % 32)); break;
                    case 3: s->v = FB(Ulp(BF(u), R() % 2 ? 1 : -1)); break;
                    default: s->v = uint32_t(-int32_t(u));
                    }
                }
                continue;
            }
            if (R() % 16 == 0) ChangeCpu(in);
            if (r < 3) in.reg[R() % 7] = v;
            else if (r < 5) in.arg[R() % 8] = v;
            else if (r < 6) {
                const uint32_t i = R() % 8;
                in.xmm[i] = R() % 2 ? FB(dt::OddFloat()) : R() % 2 ? FB(Ulp(BF(in.xmm[i]), R() % 2 ? 1 : -1)) : DictWord();
            } else if (r < 9 && !e.rd.empty()) {
                const Read& d = e.rd[R() % e.rd.size()];
                if (!MemSlot(d.addr)) continue;
                Ref ref{3, d.addr, d.size};
                if (d.size == 8) {
                    const double x = R() % 2 ? double(dt::OddFloat()) : double(BF(DictWord()));
                    uint64_t u;
                    std::memcpy(&u, &x, 8);
                    in.mem[d.addr] = Val(u, 8);
                } else if (R() % 4 == 0) {
                    const uint32_t u = uint32_t(d.v);
                    Set(in, ref, Val(R() % 2 ? u + (R() % 2 ? 1 : -1) : FB(Ulp(BF(u), R() % 2 ? 1 : -1))));
                } else if (d.call && R() % 2) Set(in, {6, d.addr, d.size, d.call - 1}, d.size == 4 ? v : Val(R() % 2 ? R() : DictWord()));
                else Set(in, ref, d.size == 4 ? v : Val(R() % 2 ? R() : DictWord()));
            } else if (r < 10 && !e.reax.empty()) {
                const uint32_t k = R() % e.reax.size();
                if (R() % 2) in.reax[k] = v.kind ? uint32_t(Resolve(v)) : uint32_t(v.v);
                else in.rxmm[k] = FB(dt::OddFloat());
            } else if (r < 11) {
                in.fill[R() % kBufs] = uint8_t(R() % 5);
                if (R() % 2) in.seed = (uint64_t(R()) << 32) | R();
            } else if (!in.mem.empty() && R() % 2) in.mem.erase(std::next(in.mem.begin(), long(R() % in.mem.size())));
            else if (!in.poke.empty()) in.poke.erase(std::next(in.poke.begin(), long(R() % in.poke.size())));
        }
        Try(in);
    }

    void Run() {
        Loop();
        corpus.erase(std::remove_if(corpus.begin(), corpus.end(), [](const Entry& e) { return e.partial; }), corpus.end());
    }
    void Loop() {
        t0 = Now();
        for (const Input& in : seeds) if (!Deadline()) Try(in);
        for (int i = 0; i < 24 && !Deadline(); i++) Try(Fresh());
        if (std::getenv("AT_RANDOM")) {  // the baseline: fresh random inputs only, no search
            while (!Deadline()) Try(Fresh());
            return;
        }
        while (!Deadline()) {
            if (!whole && (corpus.empty() || R() % 2)) {
                Try(Fresh());
                continue;
            }
            // a branch reached one way only, from an entry that reached it and was not tried on it yet
            bool directed = false;
            for (int d = 0; d < f.ndirs && !Deadline(); d++) {
                if (total[size_t(d)]) continue;
                const int other = f.pair[d];
                int br;
                if (other >= 0) {
                    if (!total[size_t(other)] && !seen[size_t(other)]) continue;
                    br = std::min(d, other);
                } else br = d;  // a switch case: entries that reached the switch
                for (size_t ei = 0; ei < corpus.size(); ei++) {
                    const Entry& e = corpus[ei];
                    const bool reached = other >= 0 ? e.cov[size_t(other)] != 0 : SwitchReached(e, d);
                    if (!reached || tried[{ei, br}] > round_no) continue;
                    const int nth = tried[{ei, br}]++;
                    if (nth % 2 == 0) Directed(ei, br, nth / 2);
                    else Influence(ei, br, nth / 2);
                    directed = true;
                    break;
                }
            }
            if (!directed) round_no++;
            if (!directed)
                for (int k = 0; k < 200 && !Deadline(); k++) {
                    if (R() % 4 == 0) Try(Fresh());  // new random inputs now and then, for paths far from the kept ones
                    else Havoc();
                }
        }
    }
    // the kept inputs cut down for a committed case file: a greedy cover of the taken directions, each input's memory
    // words, pokes and stand-in results dropped where its share of the directions does not need them
    std::vector<Input> Reduced(uint32_t budget) {
        std::vector<Input> out;
        std::vector<uint8_t> left = total;
        for (;;) {
            size_t best = 0, bn = 0;
            for (size_t i = 0; i < corpus.size(); i++) {
                size_t n = 0;
                for (size_t d = 0; d < left.size(); d++) n += left[d] && corpus[i].cov[d];
                if (n > bn) bn = n, best = i;
            }
            if (!bn) break;
            std::vector<uint32_t> need;
            for (size_t d = 0; d < left.size(); d++) if (left[d] && corpus[best].cov[d]) need.push_back(uint32_t(d)), left[d] = 0;
            Input in = corpus[best].in;
            const auto ok = [&](const Input& x) {
                if (Exec(f, x, live, base) != kOk || !g_sh->done) return false;
                for (uint32_t d : need) if (!g_sh->cov[d]) return false;
                return true;
            };
            uint32_t spent = 0;
            const size_t n0 = in.mem.size() + in.poke.size() + in.reax.size() + in.rxmm.size();
            for (size_t chunk = std::max<size_t>(n0, 1); chunk > 0; chunk /= 2)
                for (size_t at = 0; spent < budget;) {
                    const size_t n = in.mem.size() + in.poke.size() + in.reax.size() + in.rxmm.size();
                    if (at >= n) break;
                    Input x = in;
                    size_t k = 0;
                    const auto drop = [&](auto& m) {
                        for (auto it = m.begin(); it != m.end(); k++) it = k >= at && k < at + chunk ? m.erase(it) : std::next(it);
                    };
                    drop(x.mem), drop(x.poke), drop(x.reax), drop(x.rxmm);
                    spent++;
                    if (ok(x)) in = std::move(x);
                    else at += chunk;
                }
            out.push_back(in);
        }
        return out;
    }
    bool SwitchReached(const Entry& e, int d) const {
        for (const Cmp& c : e.cmp)
            if (c.dir == SwitchRecord(d)) return true;
        return false;
    }
};

// ---- the compare of the kept cases ----
inline void Privatize() {
    // physical memory is a shared mapping (both views of one memfd): give this process its own copy, so the children
    // it forks write their own (the two views stop mirroring each other: no function here relies on that)
    static bool done = false;
    if (done) return;
    done = true;
    uint8_t* p = mem::Base() + mem::kContiguousBase;
    uint8_t* w = mem::Base() + mem::kWriteCombineBase;
    std::vector<uint8_t> copy(p, p + mem::kPhysicalSize);
    mmap(p, mem::kPhysicalSize, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    mmap(w, mem::kPhysicalSize, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    std::memcpy(p, copy.data(), mem::kPhysicalSize);
    std::memcpy(w, copy.data(), mem::kPhysicalSize);
}

// a compare child: physical memory one shared copy again, seen through both views as in the game and the
// hand-written cases. Privatize gave each view its own private copy (so children never write the parent's memory),
// and then a write through one view is not seen through the other: an input written through one view, put back by the
// checker from the other, reached the second run changed. The child's copy is made from the contiguous view (both
// views are equal at the fork: only children write) and mapped shared at both views, so the checker's put-back of a
// page restores what either view reads, for both runs
struct Physical {
    int fd = -1;
    uint8_t* shared = nullptr;    // the copy, as the parent sees it
    uint8_t* touched = nullptr;   // a byte a page: the last child had it mapped; [pages]: 1 when the child got as far as saying so
};
constexpr size_t kPhysicalPages = mem::kPhysicalSize / mem::kPage;
inline Physical& Phys() {
    static Physical p;
    return p;
}
// before a compare child starts: the shared copy holds the parent's bytes. It is made once a function; after that the pages the last
// child touched are compared and put back, or every page when it ended early (a new copy of the 128 MB for each case took most
// of the time)
inline void FreshPhysical() {
    const uint8_t* p = mem::Base() + mem::kContiguousBase;
    Physical& m = Phys();
    if (m.fd < 0) {
        m.fd = memfd_create("at_physical", 0);
        if (m.fd < 0 || ftruncate(m.fd, mem::kPhysicalSize) != 0) {
            std::fprintf(stderr, "DAUTO physical memory not remirrored\n");
            _exit(kOther);
        }
        for (size_t o = 0; o < mem::kPhysicalSize;) {
            const ssize_t n = pwrite(m.fd, p + o, mem::kPhysicalSize - o, off_t(o));
            if (n <= 0) _exit(kOther);
            o += size_t(n);
        }
        void* a = mmap(nullptr, mem::kPhysicalSize, PROT_READ | PROT_WRITE, MAP_SHARED, m.fd, 0);
        void* b = mmap(nullptr, kPhysicalPages + 1, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
        if (a == MAP_FAILED || b == MAP_FAILED) _exit(kOther);
        m.shared = static_cast<uint8_t*>(a), m.touched = static_cast<uint8_t*>(b);
        return;
    }
    const bool all = !m.touched[kPhysicalPages];
    for (size_t i = 0, o = 0; i < kPhysicalPages; i++, o += mem::kPage)
        if ((all || m.touched[i]) && std::memcmp(m.shared + o, p + o, mem::kPage) != 0) std::memcpy(m.shared + o, p + o, mem::kPage);
    std::memset(m.touched, 0, kPhysicalPages + 1);
}
// after the last case: true when every page holds the parent's bytes once more, so no case saw what an earlier one left
inline bool PhysicalClean() {
    if (Phys().fd < 0) return true;
    FreshPhysical();
    return std::memcmp(Phys().shared, mem::Base() + mem::kContiguousBase, mem::kPhysicalSize) == 0;
}
inline void Remirror() {
    uint8_t* p = mem::Base() + mem::kContiguousBase;
    uint8_t* w = mem::Base() + mem::kWriteCombineBase;
    const int fd = Phys().fd;
    if (mmap(p, mem::kPhysicalSize, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 0) == MAP_FAILED ||
        mmap(w, mem::kPhysicalSize, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 0) == MAP_FAILED)
        _exit(kOther);
}
// at the end of a compare child: the pages of either view it had mapped (read or written) since Remirror; bits 63 and 62: present, or moved away
inline void Touched() {
    const int fd = open("/proc/self/pagemap", O_RDONLY | O_CLOEXEC);
    if (fd < 0) return;
    static uint64_t e[kPhysicalPages];
    for (uint32_t view : {mem::kContiguousBase, mem::kWriteCombineBase}) {
        const uint64_t at = uint64_t(uintptr_t(mem::Base() + view)) / 4096 * 8;
        size_t got = 0;
        while (got < sizeof e) {
            const ssize_t n = pread(fd, reinterpret_cast<uint8_t*>(e) + got, sizeof e - got, off_t(at + got));
            if (n <= 0) return;
            got += size_t(n);
        }
        for (size_t i = 0; i < kPhysicalPages; i++) if (e[i] >> 62) Phys().touched[i] = 1;
    }
    Phys().touched[kPhysicalPages] = 1;
}

// a fork copies the page table of anonymous memory, not that of a private file mapping no one wrote to: the big ones
// (guest memory, the host's own tables) made private mappings of memory files with the same bytes, so the thousands
// of children of a search start fast
inline void FilePages() {
    struct R { uintptr_t a, b; };
    static R v[4096];
    size_t n = 0;
    if (FILE* fp = std::fopen("/proc/self/maps", "r")) {
        char line[512];
        while (n < 4096 && std::fgets(line, sizeof line, fp)) {
            unsigned long a, b, off, ino;
            char pr[8], dev[16], name[256] = "";
            if (std::sscanf(line, "%lx-%lx %7s %lx %15s %lu %255s", &a, &b, pr, &off, dev, &ino, name) < 6) continue;
            if (std::strcmp(pr, "rw-p") || ino || name[0] || b - a < 0x200000 || b - a > 0x40000000) continue;
            v[n++] = {a, b};
        }
        std::fclose(fp);
    }
    std::vector<uint8_t> res(1 << 20);
    for (size_t i = 0; i < n; i++) {
        const size_t len = v[i].b - v[i].a;
        size_t used = 0;
        for (size_t o = 0; o < len; o += res.size() << 12) {
            const size_t k = std::min(len - o, res.size() << 12) >> 12;
            if (mincore(reinterpret_cast<void*>(v[i].a + o), k << 12, res.data()) == 0)
                for (size_t j = 0; j < k; j++) used += res[j] & 1;
        }
        const uintptr_t here = reinterpret_cast<uintptr_t>(res.data());
        if (used < 512 || (here >= v[i].a && here < v[i].b)) continue;
        const int fd = memfd_create("at_pages", 0);
        if (fd < 0 || ftruncate(fd, off_t(len)) != 0) { if (fd >= 0) close(fd); continue; }
        bool ok = true;
        for (size_t o = 0; ok && o < len;) {
            const ssize_t w = pwrite(fd, reinterpret_cast<void*>(v[i].a + o), len - o, off_t(o));
            if (w <= 0) ok = false;
            else o += size_t(w);
        }
        if (ok) mmap(reinterpret_cast<void*>(v[i].a), len, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_FIXED, fd, 0);
        close(fd);
    }
}

inline void Compare(const Fn& f, const std::vector<Input>& cases, const X86Context& live, uint8_t* base, uint32_t* st,
                    uint32_t& crashed) {
    std::memset(g_sh->cov, 0, size_t(f.ndirs));
    const uint32_t id = 0xE0000000u | f.addr;
    // AT_QUICK=N: no more cases once N differed or did not end: the function has not passed, and each such case can take
    // the whole time limit
    const char* quick = std::getenv("AT_QUICK");
    for (size_t k = 0; k < cases.size(); k++) {
        if (quick && st[1] + crashed >= uint32_t(std::atoi(quick))) break;
        ClearShared(f.ndirs, false);
        std::memset(g_sh->stats, 0, sizeof g_sh->stats);
        std::fflush(stderr);
        FreshPhysical();
        const pid_t pid = fork();
        if (pid == 0) {
            signal(SIGALRM, SIG_DFL);
            alarm(quick ? 4 : 10);  // (the search kept only cases that end within 0.7 s)
            Remirror();
            X86Context c;
            Apply(cases[k], c, live);
            g_cov = g_sh->cov;
            dt::g_stand = true;
            dt::g_testing = f.addr;
            uint32_t before[14] = {}, after[14] = {};
            DTestStats(id, before);  // the hand-written cases' counts, from the parent
            DTestCheck(c, base, id, f.probe, f.run);
            DTestStats(id, after);
            for (int i = 0; i < 14; i++) g_sh->stats[i] = after[i] - before[i];
            // the stand-in calls of the decomp's run (the log page as it left it), for the report of a bad case
            uint32_t n = 0;
            for (uint32_t p = dt::g_scratch + 8; p + 100 <= dt::R32(dt::g_scratch) && n < uint32_t(kMaxRet); p += 100)
                g_sh->ret_eax[n++] = dt::R32(p);
            g_sh->ncall = n;
            Touched();
            g_sh->done = 1;
            std::fflush(stderr);
            _exit(0);
        }
        const int s = pid < 0 ? kOther : Wait(pid);
        if (s != kOk || !g_sh->done) {
            crashed++;
            std::fprintf(stderr, "DAUTO %08X case %zu crashed (%d): %s\n", f.addr, k, s, Text(cases[k]).c_str());
            continue;
        }
        for (int i = 0; i < 14; i++) st[i] += g_sh->stats[i];
        if (g_sh->stats[1]) {
            std::string calls;
            char t[16];
            for (uint32_t i = 0; i < g_sh->ncall; i++) std::snprintf(t, sizeof t, " %08X", g_sh->ret_eax[i]), calls += t;
            std::fprintf(stderr, "DAUTO %08X case %zu: %s(stand-in calls of the decomp:%s)\n", f.addr, k,
                         Text(cases[k]).c_str(), calls.c_str());
        }
    }
    if (!PhysicalClean()) {
        crashed++;
        std::fprintf(stderr, "DAUTO %08X crashed: a case may have seen what an earlier one left in physical memory\n", f.addr);
    }
}

// AT_REAL: the decompiled callees that the original calls and the decomp does not reach through their address: a decomp in
// plain C++ calls their C++ directly. They are taken off the stand-ins, so that both runs run them. True when any is new.
inline bool RealCallees(const Fn& f, const std::vector<Input>& cases, const X86Context& live, uint8_t* base, std::string& names) {
    Fn mine = f;
    mine.probe = f.run;
    std::set<uint32_t> out;
    for (size_t k = 0; k < cases.size() && k < 60; k++) {
        std::map<uint32_t, int> n;
        Exec(f, cases[k], live, base);
        for (uint32_t i = 0; i < g_sh->ncall; i++) n[g_sh->ret_fn[i]]++;
        Exec(mine, cases[k], live, base);
        for (uint32_t i = 0; i < g_sh->ncall; i++) n[g_sh->ret_fn[i]]--;
        for (const auto& [fn, d] : n) if (d > 0 && dt::DStand().count(fn) && !Stubs().count(fn) && dt::g_stand_decomp) out.insert(fn);
    }
    for (uint32_t fn : out) {
        char t[16];
        std::snprintf(t, sizeof t, " %08X", fn);
        names += t;
        dt::DStand().erase(fn);
    }
    return !out.empty();
}

inline std::vector<uint32_t> List(const char* s) {
    std::vector<uint32_t> v;
    while (s && *s) {
        char* e;
        v.push_back(uint32_t(std::strtoul(s, &e, 16)));
        if (e == s) break;
        s = *e ? e + 1 : e;
    }
    return v;
}
inline uint32_t Count(const uint8_t* c, int n) {
    uint32_t k = 0;
    for (int i = 0; i < n; i++) k += c[i] != 0;
    return k;
}

inline void RunAll(X86Context& live, uint8_t* base) {
    g_base = base;
    Privatize();
    FilePages();
    dt::Reset();  // the scratch block's place
    dt::g_loose = !std::getenv("AT_STRICT");
    // AT_STAND_ALL: also with the loose log every callee is stood in (for a decomp that calls them all by address)
    dt::g_stand_decomp = !dt::g_loose || std::getenv("AT_STAND_ALL");
    // AT_REAL: every callee is stood in, but for the decompiled ones that a decomp in plain C++ calls directly, past their
    // stand-ins (RealCallees): both runs run those
    const bool find_real = std::getenv("AT_REAL") != nullptr;
    if (find_real) dt::g_stand_decomp = true;
    if (find_real && std::string(std::getenv("AT_REAL")) == "all") {
        dt::g_stand_decomp = false;
        dt::StandD().clear();
        for (const auto& [fn, k] : Stubs()) dt::StandD().insert(fn);
    }
    const std::vector<uint32_t> only = List(std::getenv("AT_ONLY"));
    const char* corpus_dir = std::getenv("AT_CORPUS");
    const char* replay_dir = std::getenv("AT_REPLAY");
    const uint32_t extra = std::getenv("AT_EXTRA") ? uint32_t(std::atoi(std::getenv("AT_EXTRA"))) : 40;
    int running = 0;
    for (const Fn& f : Fns()) {
        if (!only.empty() && std::find(only.begin(), only.end(), f.addr) == only.end()) continue;
        const int jobs = std::getenv("AT_JOBS") ? std::atoi(std::getenv("AT_JOBS")) : 2;
        while (running >= jobs) if (wait(nullptr) > 0) running--;
        std::fflush(stderr);
        if (fork() != 0) {
            running++;
            continue;
        }
        {
            void* p = mmap(nullptr, sizeof(Shared), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
            if (p == MAP_FAILED) _exit(1);
            g_sh = static_cast<Shared*>(p);
            char path[64];
            std::snprintf(path, sizeof path, "fn_%08X.out", f.addr);
            std::freopen(path, "w", stderr);
        }
        g_fn = &f;
        { X86Context c0; Input in0; Apply(in0, c0, live); }  // g_esp0
        g_r = 0x2545F4914F6CDD1Dull ^ f.addr ^ (std::getenv("AT_SEED") ? std::strtoull(std::getenv("AT_SEED"), nullptr, 0) * 0x9E3779B97F4A7C15ull : 0);
        dt::g_rng = 0x9E3779B97F4A7C15ull ^ (uint64_t(f.addr) << 20);
        std::vector<Input> cases;
        uint32_t execs = 0, kept = 0;
        char why[160] = "";
        double secs = 0;
        if (replay_dir) {
            char path[512];
            std::snprintf(path, sizeof path, "%s/%08X.txt", replay_dir, f.addr);
            if (FILE* fp = std::fopen(path, "r")) {
                static char line[1 << 20];
                Input in;
                while (std::fgets(line, sizeof line, fp))
                    if (line[0] != '#' && Parse(line, in)) cases.push_back(in);
                std::fclose(fp);
            }
            kept = uint32_t(cases.size());
        } else {
            std::string real;
            std::vector<Input> again;
            std::optional<Search> found;
            for (int round = 0; round < 6; round++) {
            Search& s = found.emplace(f, live, base);
            s.seeds = again;
            if (const char* sd = std::getenv("AT_SEEDS")) {  // earlier corpora to start from
                char path[512];
                std::snprintf(path, sizeof path, "%s/%08X.txt", sd, f.addr);
                if (FILE* fp = std::fopen(path, "r")) {
                    static char line[1 << 20];
                    Input in;
                    while (std::fgets(line, sizeof line, fp)) if (line[0] != '#' && Parse(line, in)) s.seeds.push_back(in);
                    std::fclose(fp);
                }
            }
            Flat(base, false);
            if (const char* e = std::getenv("AT_EXECS")) s.max_execs = uint32_t(std::atoi(e));
            if (const char* e = std::getenv("AT_SECS")) s.max_secs = std::atof(e);
            s.Run();
            if (!find_real) break;
            again.clear();
            for (const Entry& e : s.corpus) again.push_back(e.in);
            Flat(base, true);
            if (!RealCallees(f, again, live, base, real)) break;
            }
            if (!real.empty()) std::fprintf(stderr, "DREAL %08X%s\n", f.addr, real.c_str());
            Search& s = *found;
            Flat(base, false);
            for (const Entry& e : s.corpus) cases.push_back(e.in);
            kept = uint32_t(cases.size());
            // variants of the kept inputs for the values (not the paths): each changed a little, kept when it runs
            for (uint32_t k = 0, tries = 0; k < extra && !s.corpus.empty() && tries < extra * 4; tries++) {
                const Entry& from = s.corpus[R() % s.corpus.size()];
                Input in = from.in;
                const Slot v = s.RandomSlot();
                if (R() % 2) in.xmm[R() % 8] = R() % 2 ? FB(dt::RandF(-1000, 1000)) : FB(dt::OddFloat());
                else if (v.kind == 0 && R() % 2) in.reg[R() % 7] = v;
                else in.seed = (uint64_t(R()) << 32) | R();
                if (R() % 2) ChangeCpu(in), ChangeCpu(in), ChangeCpu(in);
                // half of them with other bytes in every buffer: one of zeros hides a word read from the wrong place
                if (tries % 2) {
                    in.seed = (uint64_t(R()) << 32) | R();
                    for (auto& m : in.fill) m = uint8_t(R() % 3 ? 4 : 0);
                    // and a register or argument that happened to point at readable memory (all zeros, or the same in
                    // every case) points into a buffer
                    const auto aim = [&](Slot& x) {
                        if (x.kind || x.v < 0x1000) return;
                        for (const Read& d : from.rd)
                            if (d.addr - uint32_t(x.v) < 0x1000) { x = Ptr(R(), 0x100); return; }
                    };
                    for (Slot& x : in.reg) aim(x);
                    for (Slot& x : in.arg) aim(x);
                }
                if (Exec(f, in, live, base) == kOk && g_sh->done) cases.push_back(in), k++;
            }
            execs = s.execs;
            std::snprintf(why, sizeof why, " faults %u (not mended %u) icalls %u hangs %u other %u", s.faults, s.unfixed,
                          s.icalls, s.hangs, s.others);
            for (int d = 0; d < f.ndirs; d++)
                if (s.seen[size_t(d)] && !s.total[size_t(d)]) std::fprintf(stderr, "DFAULT %08X auto %d\n", f.addr, d);
            secs = Search::Now() - s.t0;
            if (const char* md = std::getenv("AT_MIN")) {
                char path[512];
                std::snprintf(path, sizeof path, "%s/%08X.txt", md, f.addr);
                if (FILE* fp = std::fopen(path, "w")) {
                    for (const Input& in : s.Reduced(300)) std::fprintf(fp, "%s\n", Text(in).c_str()), cases.push_back(in);
                    std::fclose(fp);
                }
            }
            if (corpus_dir) {
                char path[512];
                std::snprintf(path, sizeof path, "%s/%08X.txt", corpus_dir, f.addr);
                if (FILE* fp = std::fopen(path, "w")) {
                    std::fprintf(fp, "# %08X %s: %u kept inputs then %zu variants (tools/decomp/autotest.h)\n", f.addr,
                                 f.name, kept, cases.size() - kept);
                    for (const Input& in : cases) std::fprintf(fp, "%s\n", Text(in).c_str());
                    std::fclose(fp);
                }
            }
        }
        uint32_t st[14] = {}, crashed = 0;
        Flat(base, true);
        Compare(f, cases, live, base, st, crashed);
        std::fprintf(stderr, "DTEST %08X auto ok %u bad %u eax %u xmm0 %u skipped %u crashed %u ecx %u edx %u xmm1 %u xmm2 %u xmm3 %u "
                     "xmm4 %u xmm5 %u xmm6 %u xmm7 %u\n", f.addr, st[0], st[1], st[2], st[3], st[4], crashed, st[5], st[6], st[7],
                     st[8], st[9], st[10], st[11], st[12], st[13]);
        std::fprintf(stderr, "DCOVER %08X %s hand %u/%d auto %u/%d cases %zu kept %u execs %u secs %.1f%s\n", f.addr,
                     f.in_hand ? "yes" : "no", Count(f.hand.data(), f.ndirs), f.ndirs, Count(g_sh->cov, f.ndirs),
                     f.ndirs, cases.size(), kept, execs, secs, why);
        for (int d = 0; d < f.ndirs; d++) {
            if (!g_sh->cov[d]) std::fprintf(stderr, "DMISS %08X auto %d\n", f.addr, d);
            if (f.in_hand && !f.hand[size_t(d)]) std::fprintf(stderr, "DMISS %08X hand %d\n", f.addr, d);
        }
        std::fflush(stderr);
        _exit(0);
    }
    while (running > 0) if (wait(nullptr) > 0) running--;
}

}  // namespace at
