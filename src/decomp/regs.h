// Register-exact helpers for decompiled functions written instruction for instruction (the small wrappers and
// helpers, and the drafts of tools/decomp/draft.py): the guest stack pushed and popped where the game's code does,
// calls made with the game's own return addresses, jumps into other functions that return to the caller, and SSE
// loads as the game's movss leaves the register. A file using them says `using namespace decomp::regs;` in its
// anonymous namespace.
#pragma once
#include "decomp/decomp.h"
#include "decomp/fpu.h"

namespace decomp::regs {

inline uint32_t R32(uint32_t a) { return kernel::R32(a); }
inline void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
inline uint16_t R16(uint32_t a) { return kernel::G<uint16_t>(a); }
inline void W16(uint32_t a, uint16_t v) { kernel::G<uint16_t>(a) = v; }
inline uint8_t R8(uint32_t a) { return kernel::G<uint8_t>(a); }
inline void W8(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }
inline float F(uint32_t a) { return kernel::G<float>(a); }

// push / pop of a word on the guest stack
inline void Push(X86Context& c, uint32_t v) {
    c.esp -= 4;
    W32(c.esp, v);
}
inline uint32_t Pop(X86Context& c) {
    const uint32_t v = R32(c.esp);
    c.esp += 4;
    return v;
}

// the game's call: its return address (the instruction after the call) pushed, the callee popping it, and its own
// arguments too when it ends with ret N
inline void CallAt(X86Context& c, uint32_t fn, uint32_t ret) {
    Push(c, ret);
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}

// the game's jmp into another function: it returns to this function's caller
inline void Jump(X86Context& c, uint32_t fn) {
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}

// ret N
inline void Ret(X86Context& c, uint32_t n = 0) { c.esp += 4 + n; }

// movss xmm, [mem]: the low lane loaded, the others zero
inline void LoadSS(X86Context& c, uint32_t i, uint32_t bits) {
    c.xmm[i].u[0] = bits;
    c.xmm[i].u[1] = c.xmm[i].u[2] = c.xmm[i].u[3] = 0;
}

// a byte or word register written, the rest of the register kept (al, ax)
inline void SetLow8(uint32_t& r, uint32_t v) { r = (r & 0xFFFFFF00u) | (v & 0xFF); }
inline void SetHigh8(uint32_t& r, uint32_t v) { r = (r & 0xFFFF00FFu) | ((v & 0xFF) << 8); }
inline void SetLow16(uint32_t& r, uint32_t v) { r = (r & 0xFFFF0000u) | (v & 0xFFFF); }

}  // namespace decomp::regs
