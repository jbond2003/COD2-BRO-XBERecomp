// Decompiled game code: C++ that runs in place of a recompiled function, adapted from the C++ of SmokeDoggy044's
// CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0; THIRD_PARTY_NOTICES.md).
//
// His engine runs the game in a 32-bit process, so its C++ holds the game's pointers as real pointers. Here the game's
// memory is one block in a 64-bit process: a pointer stored in game memory is a 32-bit guest address, and these
// helpers reach memory through it. His names are kept so a function reads almost line for line like his:
//   title_global<T>(va)  a global of the game, by its address
//   g(va)                a float constant of the game
//   at<T>(addr, off)     a field of a structure in game memory
//   Call / CallEax       a function still recompiled (cdecl arguments; CallEax also sets eax, CallReg another register)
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

inline uint32_t Bits(float f) { return std::bit_cast<uint32_t>(f); }

inline uint32_t Call(uint32_t fn, std::initializer_list<uint32_t> args) {
    return kernel::CallGuest(*t_ctx, fn, args);
}

// a function taking its first argument in eax (the game's register calls)
inline uint32_t CallEax(uint32_t fn, uint32_t eax, std::initializer_list<uint32_t> args) {
    uint32_t saved = t_ctx->eax;
    t_ctx->eax = eax;
    uint32_t r = kernel::CallGuest(*t_ctx, fn, args);
    t_ctx->eax = saved;
    return r;
}

// a function taking an argument in another register (the game's register calls: ebx, esi, ...)
inline uint32_t CallReg(uint32_t X86Context::*reg, uint32_t value, uint32_t fn, std::initializer_list<uint32_t> args) {
    t_ctx->*reg = value;  // CallGuest puts every register back after the call
    return kernel::CallGuest(*t_ctx, fn, args);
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

}  // namespace decomp

// DECOMP_FUNC(0027BD90) { ... }: the decompiled function in place of the recompiled one at that address; the body
// gets the guest thread as ctx and ends with its return (ReturnCdecl)
#define DECOMP_FUNC(addr)                                       \
    X86_EXTERN_FUNC(__imp__sub_##addr);                         \
    static void decomp_##addr(X86Context& ctx);                 \
    X86_FUNC(sub_##addr) {                                      \
        if (decomp::Off()) return __imp__sub_##addr(ctx, base); \
        decomp::Entry entry(ctx);                               \
        decomp_##addr(ctx);                                     \
    }                                                           \
    static void decomp_##addr(X86Context& ctx)
