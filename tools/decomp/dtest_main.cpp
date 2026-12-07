// dtest_main.cpp: the made-up test runner. Loads a snapshot of the game (written by a play run with DTEST_SNAP, see
// check.cpp and dtest_snap.sh) into guest memory without booting the game, then runs the test file's DTestRun on it:
// each case compares the original and the decomp through the checker. Built by dtest_run.sh in place of the
// harness's main; run as <exe> <snapshot> with DECOMP_CHECK=1 (and DECOMP_CHECK_ONLY=00000001, so the decomp
// functions the cases reach are not checked on their own).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#include <sys/mman.h>
#include <unistd.h>

#include "core/log.h"
#include "cpu/x86_context.h"
#include "cpu/x86_ops.h"
#include "kernel/kernel.h"
#include "kernel/memory.h"

namespace dispatch {
void Init();
}

extern "C" void DTestRun(X86Context& live, uint8_t* base);

namespace {
uint32_t g_scratch_base = 0;
std::vector<uint32_t> g_flat;
}

// the scratch block for the cases: 1 MB in the system region past every snapshot range
extern "C" uint32_t DTestScratchBase() { return g_scratch_base; }
// the ranges committed only to make the guest space flat, {start, size} pairs (autotest.h makes them fault again in
// its search runs, where a fault on a made-up pointer is what it learns from)
extern "C" uint32_t DTestFlatRanges(const uint32_t** out) {
    *out = g_flat.data();
    return uint32_t(g_flat.size() / 2);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "usage: %s <snapshot>\n", argv[0]);
        return 2;
    }
    logx::Init("logs", "dtest");
    if (!mem::Init()) return 1;
    kernel::g_base = mem::Base();
    dispatch::Init();

    FILE* f = std::fopen(argv[1], "rb");
    char magic[8];
    X86Context live{};
    if (!f || std::fread(magic, 1, 8, f) != 8 || std::memcmp(magic, "DSNAP1\0\0", 8) || std::fread(&live, sizeof live, 1, f) != 1) {
        std::fprintf(stderr, "dtest: %s is not a snapshot\n", argv[1]);
        return 1;
    }
    uint32_t ranges = 0, top = mem::kSystemBase;
    uint64_t bytes = 0;
    for (;;) {
        uint32_t h[2];
        if (std::fread(h, 4, 2, f) != 2) {
            std::fprintf(stderr, "dtest: %s is cut short\n", argv[1]);
            return 1;
        }
        if (!h[0] && !h[1]) break;
        mem::Commit(h[0], h[1]);
        if (std::fread(mem::Base() + h[0], 1, h[1], f) != h[1]) {
            std::fprintf(stderr, "dtest: %s is cut short\n", argv[1]);
            return 1;
        }
        if (h[0] >= mem::kSystemBase && h[0] < mem::kSystemBase + mem::kSystemSize && h[0] + h[1] > top) top = h[0] + h[1];
        ranges++, bytes += h[1];
    }
    std::fclose(f);
    g_scratch_base = (top + 0x10000) & ~0xFFFFu;
    mem::Commit(g_scratch_base, 0x100000);
    std::fprintf(stderr, "DTEST snapshot %s: %u ranges, %llu MB, scratch at %08X\n", argv[1], ranges,
                 (unsigned long long)(bytes >> 20), g_scratch_base);
    // the rest of the guest space committed (zero, untouched pages cost nothing), so a generated case that follows
    // a made-up pointer reads zeros instead of faulting, and its writes there are compared like any other
    // (DTEST_FLAT=0 leaves it out)
    const char* flat = std::getenv("DTEST_FLAT");
    if (!flat || std::strcmp(flat, "0")) {
        uint64_t start = 0;
        bool gap = false;
        for (uint64_t p = 0; p <= 0x100000000ull; p += mem::kPage) {
            const bool free = p < 0x100000000ull && !mem::IsCommitted(uint32_t(p));
            if (free && !gap) start = p, gap = true;
            if (!free && gap) {
                mem::Commit(uint32_t(start), uint32_t(p - start)), gap = false;
                g_flat.push_back(uint32_t(start)), g_flat.push_back(uint32_t(p - start));
            }
        }
        // a read across the top of the guest space (a made-up pointer of FFFFFFFF) lands in one page past it
        mmap(mem::Base() + 0x100000000ull, mem::kPage, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE,
             -1, 0);
    }

    live.thread_handle = 0;
    live.host = nullptr;
    std::fprintf(stderr, "DTEST start\n");
    {
        X86GuestFp guest_fp(live);
        DTestRun(live, mem::Base());
    }
    std::fprintf(stderr, "DTEST end\n");
    logx::Flush();
    std::fflush(stderr);
    _exit(0);
}
