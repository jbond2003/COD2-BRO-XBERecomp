// Decompiled game code: C++ that runs in place of a recompiled function, adapted from the C++ of SmokeDoggy044's
// CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0; THIRD_PARTY_NOTICES.md).
//
// His engine runs the game in a 32-bit process, so its C++ holds the game's pointers as real pointers. Here the game's
// memory is one block in a 64-bit process: a pointer stored in game memory is a 32-bit guest address, and these
// helpers reach memory through it. His names are kept so a function reads almost line for line like his:
//   title_global<T>(va)  a global of the game, by its address
//   g(va)                a float constant of the game
//   at<T>(addr, off)     a field of a structure in game memory
//   Call / CallEax       a function still recompiled (cdecl arguments; CallEax, CallReg, CallRegs set registers)
//   Arg / ArgF           a stack argument of the overridden function
//   GuestArray           a few values the game reads through a pointer, kept on the guest stack
#pragma once
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

#include "cpu/x86_context.h"
#include "cpu/x86_ops.h"
#include "kernel/kernel.h"

namespace decomp {

// the guest thread a decompiled function runs on, set by Entry for its calls into recompiled code
inline thread_local X86Context* t_ctx = nullptr;

struct Entry {
    X86Context* prev;
    explicit Entry(X86Context& ctx) : prev(t_ctx) { t_ctx = &ctx; }
    ~Entry() { t_ctx = prev; }
};

template <typename T>
inline T& title_global(uint32_t va) {
    return kernel::G<T>(va);
}

inline float g(uint32_t va) { return title_global<float>(va); }

template <typename T>
inline T& at(uint32_t addr, uint32_t offset) {
    return kernel::G<T>(addr + offset);
}

// integer arithmetic the way the game's code does it, wrapping at 32 bits: do it on uint32_t, then Wrap the result
inline int32_t Wrap(uint32_t v) { return int32_t(v); }

// an x87 result at the precision the game set (single or double), as the game's x87 code computes it
inline double X87(double v) { return x87_prec(*t_ctx, v); }

inline uint32_t Bits(float f) { return std::bit_cast<uint32_t>(f); }

inline uint32_t Call(uint32_t fn, std::initializer_list<uint32_t> args) {
    return kernel::CallGuest(*t_ctx, fn, args);
}

// Call, with the game's own return address `ret` (the instruction after the game's call) pushed in place of Call's
// 0xFFFFFFF0. For a callee the port's code knows by its caller (src/game reads R32(ctx.esp) in some overrides and
// hooks): from a decompiled caller it sees the same return address as from the game's. Nothing returns through it.
inline uint32_t CallRet(uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[8] = {c.eax, c.ecx, c.edx, c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    const uint32_t result = c.eax;
    c.eax = saved[0], c.ecx = saved[1], c.edx = saved[2], c.ebx = saved[3];
    c.esi = saved[4], c.edi = saved[5], c.ebp = saved[6], c.esp = saved[7];
    return result;
}

// a function taking arguments in registers (the game's register calls): each {register, value} is set for the call
// only, so the overridden function hands its caller back the registers it was given
struct RegArg {
    uint32_t X86Context::*reg;
    uint32_t value;
};
inline uint32_t CallRegs(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[7] = {c.eax, c.ecx, c.edx, c.ebx, c.esi, c.edi, c.ebp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    const uint32_t result = kernel::CallGuest(c, fn, args);
    c.eax = saved[0], c.ecx = saved[1], c.edx = saved[2], c.ebx = saved[3];
    c.esi = saved[4], c.edi = saved[5], c.ebp = saved[6];
    return result;
}

// a function taking its first argument in eax
inline uint32_t CallEax(uint32_t fn, uint32_t eax, std::initializer_list<uint32_t> args) {
    return CallRegs(fn, {{&X86Context::eax, eax}}, args);
}

// a function taking an argument in another register (ebx, esi, ...)
inline uint32_t CallReg(uint32_t X86Context::*reg, uint32_t value, uint32_t fn, std::initializer_list<uint32_t> args) {
    return CallRegs(fn, {{reg, value}}, args);
}

// the i-th stack argument of the function being overridden (cdecl: past the return address)
inline uint32_t Arg(const X86Context& ctx, uint32_t i) { return kernel::R32(ctx.esp + 4 + i * 4); }
inline float ArgF(const X86Context& ctx, uint32_t i) { return std::bit_cast<float>(Arg(ctx, i)); }

// N values on the guest stack below the caller's frame, for the life of the scope; addr() is what the game gets
template <typename T, uint32_t N>
class GuestArray {
public:
    explicit GuestArray(std::initializer_list<T> values) {
        saved_esp_ = t_ctx->esp;
        t_ctx->esp = (t_ctx->esp - sizeof(T) * N) & ~15u;
        addr_ = t_ctx->esp;
        uint32_t i = 0;
        for (const T& v : values) {
            if (i < N) kernel::G<T>(addr_ + i++ * sizeof(T)) = v;
        }
    }
    ~GuestArray() { t_ctx->esp = saved_esp_; }
    GuestArray(const GuestArray&) = delete;
    GuestArray& operator=(const GuestArray&) = delete;
    uint32_t addr() const { return addr_; }

private:
    uint32_t saved_esp_ = 0;
    uint32_t addr_ = 0;
};

// the end of an override of a cdecl function: its ret (the caller removes the arguments)
inline void ReturnCdecl(X86Context& ctx) { ctx.esp += 4; }

// DECOMP_OFF=1 in the environment runs the recompiled code instead of every decompiled function, to compare the two
inline bool Off() {
    static const bool off = std::getenv("DECOMP_OFF") != nullptr;
    return off;
}

// a checker of decompiled functions (tools/decomp/check.cpp, in harness builds only) sets this: it runs the function,
// usually by run, sometimes also the recompiled original beside it to compare the two
using GuestFn = void (*)(X86Context&, uint8_t*);
inline void (*g_check)(X86Context& ctx, uint8_t* base, uint32_t addr, GuestFn original, GuestFn run) = nullptr;

}  // namespace decomp

// A jump to a C++ catch continuation unwinds to the frame that holds the resume esp and goes on there, as the
// recompiled functions that set up an exception frame do (X86Resume): every decompiled function does the same, so a
// resume into its frame is not caught one caller too high. A frame that does not hold the resume esp passes it on.
// DECOMP_FUNC(0027BD90) { ... }: the decompiled function in place of the recompiled one at that address; the body
// gets the guest thread as ctx and ends with its return (ReturnCdecl)
#define DECOMP_FUNC_AS(name, addr)                                                                               \
    X86_EXTERN_FUNC(__imp__sub_##addr);                                                                 \
    static void decomp_##addr(X86Context& ctx);                                                         \
    static void decomp_run_##addr(X86Context& ctx, uint8_t* base) {                                     \
        decomp::Entry entry(ctx);                                                                       \
        const uint32_t x86_frame = ctx.esp;                                                             \
        try {                                                                                           \
            decomp_##addr(ctx);                                                                         \
        } catch (const X86Resume& r) {                                                                  \
            if (r.esp >= x86_frame) throw;                                                              \
            x86_resume(ctx, base, r);                                                                   \
        }                                                                                               \
    }                                                                                                   \
    X86_FUNC(name) {                                                                                    \
        if (decomp::Off()) return __imp__sub_##addr(ctx, base);                                         \
        if (decomp::g_check) return decomp::g_check(ctx, base, 0x##addr, __imp__sub_##addr, decomp_run_##addr); \
        decomp_run_##addr(ctx, base);                                                                   \
    }                                                                                                   \
    static void decomp_##addr(X86Context& ctx)
#define DECOMP_FUNC(addr) DECOMP_FUNC_AS(sub_##addr, addr)

// DECOMP_HOOKED_FUNC(000661C0) { ... }: the same for a function whose address one of the port's own functions sits on
// (src/game, X86_FUNC(sub_000661C0)): the decomp is decomp_sub_000661C0, which that function declares with
// X86_EXTERN_FUNC and calls where it called __imp__sub_000661C0
#define DECOMP_HOOKED_FUNC(addr) DECOMP_FUNC_AS(decomp_sub_##addr, addr)
