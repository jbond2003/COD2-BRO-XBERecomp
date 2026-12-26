// The decomp checker, for harness builds on Linux only (sdk/harness/build.sh ... -e tools/decomp/check.cpp).
//
// With DECOMP_CHECK=1 every decompiled function is checked while the game plays: on a sample of its calls the
// recompiled original runs first, then the guest state is put back and the decompiled version runs from the same
// state, and the two results are compared. Guest memory is write-protected during both runs, so only the pages each
// version wrote are saved, put back and compared; the guest stack below the caller's esp (each version's own
// locals) is left out. Registers compared: ebx, esi, edi, ebp, esp and the x87 stack; eax and xmm0 are counted
// apart, since a function that returns nothing in them leaves them as scratch (one that returns a value in eax or
// xmm0 must show 0 there). Two not-a-number floats count as equal (the recompiled code does not
// keep their sign either).
//
// Output lines on stderr, all starting "DCHECK ":
//   DCHECK 0027BD90 ok 10 bad 0 eax 0 xmm0 0 skipped 0 (waited 0, full 0)     after 1, 10, 50, 100, 200 and 300 checks, and at every bad one
//   DCHECK 0027BD90 BAD call 3: mem 00972BF0 orig 3F800000 decomp 00000000   (first 8 differences of a bad check)
// Other guest threads that write memory during a check wait for it to end (a check is "skipped" when one waits
// over 2 s). Env: DECOMP_CHECK=1 turns it on, DECOMP_CHECK_SKIP=addr,addr runs those functions unchecked,
// DECOMP_CHECK_ONLY=addr,addr checks only those.
// Made-up test cases (tools/decomp/dtest.h) and snapshots for the runner: see the end of this file and METHOD.md.
#ifndef _WIN32
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>
#include <execinfo.h>

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <mutex>
#include <set>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include "common/console.h"
#include "core/fiber.h"
#include "decomp/decomp.h"
#include "kernel/memory.h"

namespace {

constexpr uint32_t kPages = 0x100000;  // 4 GB of 4 KB pages
constexpr uint32_t kMaxDirty = 8192;   // pages saved per check (32 MB)

struct Dirty {
    uint32_t page;  // guest address, the contiguous view for physical memory
    bool by_original, by_decomp;
    uint8_t before[mem::kPage], after_original[mem::kPage];
};

uint8_t* g_base = nullptr;
std::vector<Dirty> g_dirty;            // preallocated: the fault handler must not allocate
std::vector<int32_t> g_index;          // page -> g_dirty slot, -1
std::vector<uint8_t> g_protected;      // page -> 1 while write-protected
std::vector<std::pair<uint32_t, uint32_t>> g_ranges;  // protected ranges this check
uint32_t g_used = 0;
std::atomic<int> g_phase{0};           // 0 idle, 1 original runs, 2 decomp runs
std::atomic<uint32_t> g_checking{0};   // the function being checked (for a fault message)
std::atomic<pthread_t> g_owner{};
std::atomic<bool> g_disturbed{false}, g_overflow{false};
std::mutex g_check_lock;               // one check at a time
struct sigaction g_previous;
thread_local int t_retries = 0;

bool Physical(uint32_t page) {
    return (page >= mem::kContiguousBase && page < mem::kContiguousBase + mem::kPhysicalSize) ||
           (page >= mem::kWriteCombineBase && page < mem::kWriteCombineBase + mem::kPhysicalSize);
}
uint32_t Canonical(uint32_t page) {
    if (page >= mem::kWriteCombineBase && page < mem::kWriteCombineBase + mem::kPhysicalSize)
        return page - mem::kWriteCombineBase + mem::kContiguousBase;
    return page;
}

// a page and its other view; the protected mark is set before a page is protected and cleared after it is
// unprotected, so a fault on a protected page always finds its mark
void SetPage(uint32_t page, bool writable) {
    const int prot = writable ? PROT_READ | PROT_WRITE : PROT_READ;
    page = Canonical(page);
    const bool physical = Physical(page);
    const uint32_t other = page - mem::kContiguousBase + mem::kWriteCombineBase;
    if (!writable) {
        g_protected[page >> 12] = 1;
        if (physical) g_protected[other >> 12] = 1;
    }
    mprotect(g_base + page, mem::kPage, prot);
    if (physical) mprotect(g_base + other, mem::kPage, prot);
    if (writable) {
        g_protected[page >> 12] = 0;
        if (physical) g_protected[other >> 12] = 0;
    }
}

void ProtectAll() {
    for (auto& r : g_ranges) {
        std::memset(&g_protected[r.first >> 12], 1, (r.second - r.first) >> 12);
        mprotect(g_base + r.first, size_t(r.second - r.first), PROT_READ);
    }
}

void UnprotectAll() {
    for (auto& r : g_ranges) {
        mprotect(g_base + r.first, size_t(r.second - r.first), PROT_READ | PROT_WRITE);
        std::memset(&g_protected[r.first >> 12], 0, (r.second - r.first) >> 12);
    }
}

// the committed guest memory, as ranges
void FindRanges() {
    g_ranges.clear();
    g_ranges.push_back({mem::kContiguousBase, mem::kContiguousBase + mem::kPhysicalSize});
    g_ranges.push_back({mem::kWriteCombineBase, mem::kWriteCombineBase + mem::kPhysicalSize});
    uint32_t start = 0;
    bool in = false;
    for (uint64_t p = 0; p < 0x100000000ull; p += mem::kPage) {
        const uint32_t page = uint32_t(p);
        const bool c = !Physical(page) && mem::IsCommitted(page);
        if (c && !in) start = page, in = true;
        if (!c && in) g_ranges.push_back({start, page}), in = false;
    }
    if (in) g_ranges.push_back({start, 0xFFFFF000u});
}

void OnFault(int sig, siginfo_t* info, void* uc) {
    uint8_t* a = static_cast<uint8_t*>(info->si_addr);
    if (g_base && a >= g_base && a < g_base + 0x100000000ull) {
        const uint32_t page = uint32_t(a - g_base) & ~(mem::kPage - 1);
        if (g_protected[page >> 12]) {
            t_retries = 0;
            if (!pthread_equal(pthread_self(), g_owner.load())) {
                // another guest thread: wait for the check to end
                timespec t{0, 200000};
                for (int i = 0; i < 10000 && g_protected[page >> 12]; i++) nanosleep(&t, nullptr);
                if (g_protected[page >> 12]) {
                    if (g_phase.load() != 0) g_disturbed = true;
                    SetPage(page, true);
                }
                return;
            }
            const uint32_t key = Canonical(page);
            int32_t slot = g_index[key >> 12];
            if (slot < 0) {
                if (g_used == kMaxDirty) {
                    g_overflow = true;
                    SetPage(page, true);
                    return;
                }
                slot = int32_t(g_used++);
                g_index[key >> 12] = slot;
                Dirty& d = g_dirty[size_t(slot)];
                d.page = key;
                d.by_original = d.by_decomp = false;
                std::memcpy(d.before, g_base + key, mem::kPage);
            }
            (g_phase.load() == 1 ? g_dirty[size_t(slot)].by_original : g_dirty[size_t(slot)].by_decomp) = true;
            SetPage(page, true);
            return;
        }
    }
    // a guest page just being protected or unprotected by the check: try again for a while
    if (g_base && a >= g_base && a < g_base + 0x100000000ull && t_retries < 200) {
        t_retries++;
        timespec t{0, 500000};
        nanosleep(&t, nullptr);
        return;
    }
    // not ours
    {
        char m[160];
        const int len = std::snprintf(m, sizeof m, "DCHECK fault at %p (guest %08lX) phase %d checking %08X\n",
                                      info->si_addr, (unsigned long)(a - g_base), g_phase.load(), g_checking.load());
        (void)!write(2, m, size_t(len));
        void* frames[32];
        backtrace_symbols_fd(frames, backtrace(frames, 32), 2);
    }
    if (g_previous.sa_flags & SA_SIGINFO && g_previous.sa_sigaction) return g_previous.sa_sigaction(sig, info, uc);
    if (g_previous.sa_handler != SIG_DFL && g_previous.sa_handler != SIG_IGN) return g_previous.sa_handler(sig);
    signal(sig, SIG_DFL);
    raise(sig);
}

struct Stats {
    uint32_t calls = 0, ok = 0, bad = 0, eax = 0, xmm0 = 0, skipped = 0, waited = 0, overflow = 0;
    uint32_t scratch[9] = {};  // calls that left another ecx, edx, xmm1 .. xmm7 (low lane)
};
std::mutex g_stats_lock;
std::unordered_map<uint32_t, Stats> g_stats;
std::set<uint32_t> g_skip, g_only;
// DECOMP_CHECK_ORIG: functions that run their original instead of the decomp (to find which of a batch breaks play)
std::set<uint32_t> g_orig;
// DECOMP_CHECK_SELF: functions whose original is run against itself (what differs then is the test's doing)
std::set<uint32_t> g_self;
thread_local bool t_in_check = false;
// DECOMP_CHECK_WAIT: nothing is checked until a file "check" is in the run's folder (check_missions.py: the menus at full
// speed). Lines for the game's console are taken from a file "con" there.
std::atomic<bool> g_waiting{false};

void WatchFiles() {
    std::thread([] {
        for (;;) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            if (g_waiting && access("check", F_OK) == 0) g_waiting = false;
            std::ifstream f("con");
            if (!f) continue;
            for (std::string l; std::getline(f, l);) app::console::Submit(l);
            f.close();
            std::remove("con");
        }
    }).detach();
}

// Words the host's sound thread and clock change while the two runs happen, never the decomp's doing: the sound
// clock (ms) and its copy, which advance a millisecond or two between the runs, and the DirectSound packet status
// words (0, E_PENDING 0x8000000A, E_ABORT 0x80004004) in the sound system's block.
bool HostNoise(uint32_t va, uint32_t a, uint32_t b) {
    if (va == 0x0092082Cu || va == 0x0090A8ACu) return a - b + 2u <= 4u;
    // a D3D texture's header (type 0x000C) with another reference count: the device keeps which texture is bound on the
    // host's side, so the second run finds it bound already and takes no reference
    if (va >= 0xB0000000u && a >> 16 == 0xCu && b >> 16 == 0xCu) return true;
    auto status = [](uint32_t v) { return v == 0 || v == 0x8000000Au || v == 0x80004004u; };
    return va >= 0x0090A800u && va < 0x0090B000u && status(a) && status(b);
}

// The strict made-up cases (AT_STRICT) compare every word as it is: a word that looks like a NaN may be an integer, and -1
// and -2 are not the same. Two NaNs that differ only in which operand of a * b the host compiler put first are then a
// difference too, reported with the note "both read as NaN" to be looked at.
bool Exact() {
    static const bool exact = std::getenv("AT_STRICT") != nullptr;
    return exact;
}
bool BothNan(uint32_t a, uint32_t b) { return (a << 1) > 0xFF000000u && (b << 1) > 0xFF000000u; }

bool SameWord(uint32_t a, uint32_t b) {
    if (a == b) return true;
    if (Exact()) return false;
    const bool na = (a & 0x7F800000) == 0x7F800000 && (a & 0x7FFFFF);
    const bool nb = (b & 0x7F800000) == 0x7F800000 && (b & 0x7FFFFF);
    return na && nb;
}

// A made-up case may hold its floats at any address, where a float no longer sits in one word: the same rule (two NaNs
// are the same whatever their payload, since the order of a * b is the compiler's) for a differing word of a page whose
// every differing byte lies in a float that is a NaN in both
bool SameUnaligned(const uint8_t* want, const uint8_t* got, uint32_t o) {
    if (Exact()) return false;
    uint32_t covered = 0;
    for (int k = -3; k <= 3; k++) {
        const int64_t at = int64_t(o) + k;
        if (k == 0 || at < 0 || at + 4 > int64_t(mem::kPage)) continue;
        uint32_t a, b;
        std::memcpy(&a, want + at, 4);
        std::memcpy(&b, got + at, 4);
        const bool na = (a & 0x7F800000) == 0x7F800000 && (a & 0x7FFFFF);
        const bool nb = (b & 0x7F800000) == 0x7F800000 && (b & 0x7FFFFF);
        if (!na || !nb) continue;
        for (int i = 0; i < 4; i++)
            if (k + i >= 0 && k + i < 4) covered |= 1u << (k + i);
    }
    for (uint32_t i = 0; i < 4; i++)
        if (want[o + i] != got[o + i] && !(covered >> i & 1)) return false;
    return true;
}

bool SameDouble(double a, double b) { return std::memcmp(&a, &b, 8) == 0 || (!Exact() && std::isnan(a) && std::isnan(b)); }

void Report(uint32_t addr, const Stats& s) {
    std::fprintf(stderr, "DCHECK %08X ok %u bad %u eax %u xmm0 %u skipped %u (waited %u, full %u)\n", addr, s.ok, s.bad,
                 s.eax, s.xmm0, s.skipped, s.waited, s.overflow);
}

// a made-up case's stand-in for a callee that never returns (STANDIN_NORET in tools/decomp/dtest.h) ends the run there:
// both runs are compared as they stand at that call
struct DTestEnd {};
// the registers at that call: the end is thrown through the decomp, whose C++ puts esp and others back on the way out
// (StackDepth, Pushed), which the original's plain code does not
X86Context g_end_state;
bool g_end_known = false;
extern "C" void DTestEndState(const X86Context& ctx) { g_end_state = ctx, g_end_known = true; }

// The time stamp counter (rdtsc) during a check. The original's run records each value it reads and the decomp's run is
// given the same values in the same order, so a function that reads the clock can be compared. A decomp that reads the
// clock more or fewer times than the original is reported as a difference. Made-up cases may supply the values
// (DTestClock, dt::g_clock in dtest.h). Outside a check, and on other threads, the clock is the real one.
// link: -Wl,--wrap=_Z9x86_rdtscv
std::vector<uint64_t> g_clock;
size_t g_clock_reads = 0;

extern "C" [[noreturn]] void DTestNoReturn() { throw DTestEnd{}; }

// The check now running, for a switch of host fibers in the middle of it: a script thread that waits, or one that is run
// on until its next wait. Neither can be run a second time, and the check used to stay open from there on, with nothing
// checked for the rest of the run. The check is given up at the switch instead: the original's run becomes the only one.
struct Running {
    uint32_t addr;
    std::unique_lock<std::mutex>* one;
    bool cut = false;
};
Running* g_running = nullptr;

void GiveUp() {
    Running* const r = g_running;
    if (!t_in_check || !r) return;
    const bool by_decomp = g_phase.load() == 2;
    UnprotectAll();
    g_phase = 0;
    for (uint32_t i = 0; i < g_used; i++) g_index[g_dirty[i].page >> 12] = -1;
    {
        std::lock_guard<std::mutex> lock(g_stats_lock);
        Stats& s = g_stats[r->addr];
        by_decomp ? s.bad++ : s.skipped++;
        if (by_decomp) std::fprintf(stderr, "DCHECK %08X BAD: waits where the original does not\n", r->addr);
        if (by_decomp || s.skipped == 1) Report(r->addr, s);
    }
    r->cut = true;
    g_running = nullptr;
    t_in_check = false;
    r->one->unlock();
}

void Check(X86Context& ctx, uint8_t* base, uint32_t addr, decomp::GuestFn original, decomp::GuestFn run) {
    if (t_in_check || g_skip.count(addr) || (!g_only.empty() && !g_only.count(addr) && addr < 0xE0000000u)) return run(ctx, base);
    // (ids from 0xE0000000 up are an agent's made-up test cases: DECOMP_CHECK_ONLY never filters them out)
    uint32_t n;
    {
        std::lock_guard<std::mutex> lock(g_stats_lock);
        n = ++g_stats[addr].calls;
    }
    const bool sample = n <= 20 || (n % 50 == 0 && n <= 14000);
    if (!sample) return run(ctx, base);
    std::unique_lock<std::mutex> one(g_check_lock);
    Running running{addr, &one};
    g_running = &running;
    t_in_check = true;
    g_checking = addr;
    FindRanges();
    g_used = 0;
    g_disturbed = false;
    g_overflow = false;
    g_owner = pthread_self();
    const X86Context before = ctx;

    g_clock.clear();
    g_clock_reads = 0;
    g_phase = 1;
    ProtectAll();
    try {
        original(ctx, base);
    } catch (const DTestEnd&) {
        if (g_end_known) ctx = g_end_state;
    }
    g_end_known = false;
    if (running.cut) return;
    const X86Context after_original = ctx;
    for (uint32_t i = 0; i < g_used; i++) {
        Dirty& d = g_dirty[i];
        if (!d.by_original) continue;
        std::memcpy(d.after_original, g_base + d.page, mem::kPage);
        std::memcpy(g_base + d.page, d.before, mem::kPage);
        // the second view of physical memory too: a test child has its own copy of each view (Privatize), so putting
        // back one view would leave the other with the original's writes
        if (Physical(d.page))
            std::memcpy(g_base + d.page - mem::kContiguousBase + mem::kWriteCombineBase, d.before, mem::kPage);
        SetPage(d.page, false);
    }
    ctx = before;
    g_phase = 2;
    try {
        run(ctx, base);
    } catch (const DTestEnd&) {
        if (g_end_known) ctx = g_end_state;
    }
    g_end_known = false;
    if (running.cut) return;
    g_running = nullptr;

    // compare (other threads are still held)
    char lines[8][160];
    int nlines = 0;
    const auto note = [&](const char* fmt, auto... v) {
        if (nlines < 8) std::snprintf(lines[nlines], sizeof lines[0], fmt, v...);
        nlines++;
    };
    const auto reg = [&](const char* name, uint32_t a, uint32_t b) {
        if (a != b) note("reg %s orig %08X decomp %08X", name, a, b);
    };
    reg("ebx", after_original.ebx, ctx.ebx);
    reg("esi", after_original.esi, ctx.esi);
    reg("edi", after_original.edi, ctx.edi);
    reg("ebp", after_original.ebp, ctx.ebp);
    reg("esp", after_original.esp, ctx.esp);
    reg("x87 top", after_original.top, ctx.top);
    if (g_clock_reads != g_clock.size()) note("clock reads orig %zu decomp %zu", g_clock.size(), g_clock_reads);
    if (after_original.top == ctx.top && ctx.top != before.top) {
        for (uint32_t i = ctx.top; i != before.top; i = (i + 1) & 7)
            if (!SameDouble(after_original.st[i], ctx.st[i])) note("x87 st%u orig %a decomp %a", (i - ctx.top) & 7, after_original.st[i], ctx.st[i]);
    }
    // the made-up cases of the strict way: the MMX registers, the x87 control word and the caller's own values on the x87
    // stack too (three of them, those not popped)
    if (Exact() && addr >= 0xE0000000u) {
        for (uint32_t i = 0; i < 8; i++)
            if (after_original.mm[i] != ctx.mm[i]) note("mm%u orig %016llX decomp %016llX", i, (unsigned long long)after_original.mm[i], (unsigned long long)ctx.mm[i]);
        reg("fcw", after_original.fcw, ctx.fcw);
        if (after_original.top == ctx.top) {
            const uint32_t popped = (ctx.top - before.top) & 7;
            for (uint32_t i = popped <= 3 ? popped : 0; i < 3; i++) {
                const uint32_t k = (before.top + i) & 7;
                if (!SameDouble(after_original.st[k], ctx.st[k])) note("x87 slot +%u orig %a decomp %a", i, after_original.st[k], ctx.st[k]);
            }
        }
    }
    // G_RunPlayerVehicleThinks, CG_CalcViewValues, SV_BoxSightClipToEntity: written in plain C++, so the functions they
    // call sit elsewhere on the stack; the vectors of three those keep are copied as four words, the fourth whatever
    // the stack held there (922 differences in 12 missions, every one a fourth word)
    const bool fourth_unused = addr == 0x0024BB70 || addr == 0x002880A0 || addr == 0x002E78B0;
    const uint32_t stack_low = before.esp - 0x100000, stack_high = before.esp;
    for (uint32_t i = 0; i < g_used; i++) {
        const Dirty& d = g_dirty[i];
        const uint8_t* want = d.by_original ? d.after_original : d.before;
        const uint8_t* got = g_base + d.page;
        for (uint32_t o = 0; o < mem::kPage; o += 4) {
            const uint32_t va = d.page + o;
            if (va >= stack_low && va < stack_high) continue;
            uint32_t a, b;
            std::memcpy(&a, want + o, 4);
            std::memcpy(&b, got + o, 4);
            if (!SameWord(a, b) && !HostNoise(va, a, b) && !(fourth_unused && (va & 15) == 12) && !(addr >= 0xE0000000u && SameUnaligned(want, got, o)))
                note("mem %08X orig %08X decomp %08X%s", va, a, b, BothNan(a, b) ? " (both read as NaN)" : "");
        }
    }
    // compared before other threads may write again
    UnprotectAll();
    g_phase = 0;
    for (uint32_t i = 0; i < g_used; i++) g_index[g_dirty[i].page >> 12] = -1;
    const bool xmm0 = !SameWord(after_original.xmm[0].u[0], ctx.xmm[0].u[0]);
    const bool eax = after_original.eax != ctx.eax;
    bool scratch[9] = {after_original.ecx != ctx.ecx, after_original.edx != ctx.edx};
    for (int i = 1; i < 8; i++) scratch[1 + i] = !SameWord(after_original.xmm[i].u[0], ctx.xmm[i].u[0]);
    t_in_check = false;

    std::lock_guard<std::mutex> lock(g_stats_lock);
    Stats& s = g_stats[addr];
    const bool skipped = g_disturbed || g_overflow;
    if (skipped) {
        s.skipped++;
        s.waited += g_disturbed;
        s.overflow += g_overflow;
    }
    else if (nlines)
        s.bad++;
    else
        s.ok++;
    if (!skipped && xmm0) s.xmm0++;
    if (!skipped && eax) s.eax++;
    for (int i = 0; i < 9; i++) if (!skipped && scratch[i]) s.scratch[i]++;
    const uint32_t done = s.ok + s.bad + s.skipped;
    if (!skipped && nlines) {
        for (int i = 0; i < nlines && i < 8; i++) std::fprintf(stderr, "DCHECK %08X BAD call %u: %s\n", addr, n, lines[i]);
        if (nlines > 8) std::fprintf(stderr, "DCHECK %08X BAD call %u: ... %d differences in all\n", addr, n, nlines);
    }
    if ((!skipped && nlines) || done == 1 || done == 10 || done == 50 || done == 100 || done == 200 || done == 300) Report(addr, s);
}

std::set<uint32_t> ParseList(const char* s) {
    std::set<uint32_t> out;
    while (s && *s) {
        char* end;
        const unsigned long v = std::strtoul(s, &end, 16);
        if (end == s) break;
        out.insert(uint32_t(v));
        s = *end ? end + 1 : end;
    }
    return out;
}

bool DTestHook(X86Context& ctx, uint8_t* base, uint32_t addr);

struct Install {
    Install() {
        if (!std::getenv("DECOMP_CHECK")) return;
        g_skip = ParseList(std::getenv("DECOMP_CHECK_SKIP"));
        g_only = ParseList(std::getenv("DECOMP_CHECK_ONLY"));
        g_orig = ParseList(std::getenv("DECOMP_CHECK_ORIG"));
        g_self = ParseList(std::getenv("DECOMP_CHECK_SELF"));
        if (std::getenv("DECOMP_CHECK_WAIT")) g_waiting = true, WatchFiles();
        g_dirty.resize(kMaxDirty);
        g_index.assign(kPages, -1);
        g_protected.assign(kPages, 0);
        struct sigaction sa {};
        sa.sa_sigaction = OnFault;
        sa.sa_flags = SA_SIGINFO | SA_NODEFER;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGSEGV, &sa, &g_previous);
        decomp::g_check = [](X86Context& ctx, uint8_t* base, uint32_t addr, decomp::GuestFn original,
                             decomp::GuestFn run) {
            if (!g_base) g_base = mem::Base();
            if (DTestHook(ctx, base, addr)) return;
            if (g_orig.count(addr)) return original(ctx, base);
            if (g_waiting) return run(ctx, base);
            Check(ctx, base, addr, original, g_self.count(addr) ? original : run);
        };
        std::fprintf(stderr, "DCHECK on\n");
    }
} g_install;

}  // namespace
// ---- made-up test cases (tools/decomp/dtest.h) and snapshots ----
// A test file built in (-e) defines DTestRun. In a play run it runs once, from the host function DTEST_HOST (default
// CG_ProcessSnapshots 0x28B220, each frame of play) after DTEST_AFTER (default 300) calls of it. DTEST_SNAP=file writes a
// snapshot of guest memory and the game thread's registers at that moment instead (and ends the run): the runner
// (dtest_main.cpp) loads it and runs the test file's cases without booting the game.
extern "C" void DTestRun(X86Context& ctx, uint8_t* base) __attribute__((weak));
// a stand-in for a callee that is itself decompiled (its sub_ cannot be replaced): true when it ran
extern "C" bool DTestStandIn(X86Context& ctx, uint32_t addr) __attribute__((weak));
namespace {
std::atomic<uint32_t> g_dtest_calls{0};
bool g_dtest_done = false;

// the snapshot: "DSNAP1\0\0", the X86Context, then {va, size, bytes} runs (the physical memory first), {0, 0} last
bool WriteSnapshot(const char* path, const X86Context& ctx) {
    FILE* f = std::fopen(path, "wb");
    if (!f) return false;
    std::fwrite("DSNAP1\0\0", 1, 8, f);
    std::fwrite(&ctx, sizeof ctx, 1, f);
    const auto put = [&](uint32_t va, uint32_t size) {
        std::fwrite(&va, 4, 1, f);
        std::fwrite(&size, 4, 1, f);
        std::fwrite(g_base + va, 1, size, f);
    };
    put(mem::kContiguousBase, mem::kPhysicalSize);
    uint32_t start = 0;
    bool in = false;
    for (uint64_t p = 0; p <= 0x100000000ull; p += mem::kPage) {
        const uint32_t page = uint32_t(p);
        const bool c = p < 0x100000000ull && !Physical(page) && mem::IsCommitted(page);
        if (c && !in) start = page, in = true;
        if (!c && in) put(start, uint32_t(p - start)), in = false;
    }
    const uint32_t end[2] = {0, 0};
    std::fwrite(end, 4, 2, f);
    return std::fclose(f) == 0;
}

bool DTestHook(X86Context& ctx, uint8_t* base, uint32_t addr) {
    if (DTestStandIn && DTestStandIn(ctx, addr)) return true;
    static const char* snap = std::getenv("DTEST_SNAP");
    if ((!DTestRun && !snap) || g_dtest_done || t_in_check) return false;
    static const uint32_t host = std::getenv("DTEST_HOST") ? std::strtoul(std::getenv("DTEST_HOST"), nullptr, 16) : 0x0028B220u;
    static const uint32_t after = std::getenv("DTEST_AFTER") ? std::strtoul(std::getenv("DTEST_AFTER"), nullptr, 10) : 300u;
    if (addr != host || ++g_dtest_calls < after) return false;
    g_dtest_done = true;
    if (snap) {
        std::lock_guard<std::mutex> one(g_check_lock);
        const bool ok = WriteSnapshot(snap, ctx);
        std::fprintf(stderr, ok ? "DTEST snapshot %s\n" : "DTEST snapshot failed: %s\n", snap);
        std::fflush(stderr);
        _exit(0);
    }
    const X86Context saved = ctx;
    std::fprintf(stderr, "DTEST start\n");
    DTestRun(ctx, base);
    ctx = saved;
    std::fprintf(stderr, "DTEST end\n");
    return false;
}
}  // namespace

// a made-up case's value for the original's n-th clock read (dtest.h); absent in a play harness
extern "C" bool DTestClock(size_t n, uint64_t& t) __attribute__((weak));
uint64_t __real__Z9x86_rdtscv() __asm__("__real__Z9x86_rdtscv");
// link: -Wl,--wrap=_ZN5fiber6SwitchEPNS_5FiberE
void RealSwitch(fiber::Fiber* to) __asm__("__real__ZN5fiber6SwitchEPNS_5FiberE");
void WrapSwitch(fiber::Fiber* to) __asm__("__wrap__ZN5fiber6SwitchEPNS_5FiberE");
void WrapSwitch(fiber::Fiber* to) {
    GiveUp();
    RealSwitch(to);
}

// A file read hands its buffer to the operating system, which fails the read on a page the check holds protected instead
// of raising the fault OnFault answers: the game then took the disc for damaged and the mission never started. The bytes
// are read aside and copied in, so the copy faults as any write does.
// link: -Wl,--wrap=fread
extern "C" size_t __real_fread(void* out, size_t size, size_t count, FILE* f);
extern "C" size_t __wrap_fread(void* out, size_t size, size_t count, FILE* f) {
    uint8_t* o = static_cast<uint8_t*>(out);
    if (!g_base || o < g_base || o >= g_base + 0x100000000ull) return __real_fread(out, size, count, f);
    std::vector<uint8_t> aside(size * count);
    const size_t n = __real_fread(aside.data(), size, count, f);
    if (n) std::memcpy(out, aside.data(), n * size);
    return n;
}

uint64_t WrapRdtsc() __asm__("__wrap__Z9x86_rdtscv");
uint64_t WrapRdtsc() {
    uint64_t t;
    if (!t_in_check || g_phase == 0) return __real__Z9x86_rdtscv();
    if (g_phase == 1) {
        if (!DTestClock || !DTestClock(g_clock.size(), t)) t = __real__Z9x86_rdtscv();
        g_clock.push_back(t);
        return t;
    }
    const size_t n = g_clock_reads++;
    return n < g_clock.size() ? g_clock[n] : __real__Z9x86_rdtscv();
}

// one made-up case: the original and the decomp run from the same state and are compared (always sampled)
extern "C" void DTestCheck(X86Context& ctx, uint8_t* base, uint32_t id, decomp::GuestFn original, decomp::GuestFn run) {
    if (!g_base) g_base = mem::Base();
    {
        std::lock_guard<std::mutex> lock(g_stats_lock);
        g_stats[id].calls = 0;
    }
    Check(ctx, base, id, original, run);
}

// an id's counts so far: ok, bad, eax, xmm0, skipped, then ecx, edx, xmm1 .. xmm7 (autotest.h reads them in the child that ran a case)
extern "C" bool DTestStats(uint32_t id, uint32_t out[14]) {
    std::lock_guard<std::mutex> lock(g_stats_lock);
    const auto it = g_stats.find(id);
    if (it == g_stats.end()) return false;
    const Stats& s = it->second;
    out[0] = s.ok, out[1] = s.bad, out[2] = s.eax, out[3] = s.xmm0, out[4] = s.skipped;
    for (int i = 0; i < 9; i++) out[5 + i] = s.scratch[i];
    return true;
}

// the final count of an id, and its eax/xmm0 differences
extern "C" void DTestReport(uint32_t id, const char* name) {
    std::lock_guard<std::mutex> lock(g_stats_lock);
    const Stats& s = g_stats[id];
    std::fprintf(stderr, "DTEST %08X %s ok %u bad %u eax %u xmm0 %u skipped %u ecx %u edx %u xmm1 %u xmm2 %u xmm3 %u xmm4 %u xmm5 %u xmm6 %u xmm7 %u\n",
                 id, name, s.ok, s.bad, s.eax, s.xmm0, s.skipped, s.scratch[0], s.scratch[1], s.scratch[2], s.scratch[3], s.scratch[4],
                 s.scratch[5], s.scratch[6], s.scratch[7], s.scratch[8]);
}
#endif
