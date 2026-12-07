// An animation name record: the case-folded hash of the name (+0) and the name itself, lower case, at most 27
// characters (+4, 28 bytes); the record is cleared first.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// a call into recompiled code from the game's esp: every register as the game has it and left as the callee leaves
// it; the arguments pushed are taken off again
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

constexpr uint32_t kIsAlpha = 0x001EEF49;  // the C library's isalpha
constexpr uint32_t kToLower = 0x001EED48;  // the C library's tolower
constexpr uint32_t kStrncpy = 0x001EED80;
constexpr uint32_t kStrlwr = 0x001FA3B2;

}  // namespace

// AnimName_Set (ecx the record; name): h = rotl(h, 5) ^ c over the name, letters through tolower; then the name copied
// (strncpy of 27, the last byte left 0 by the clearing) and lowered. Returns the record
void AnimName_Set(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.ebx = 0;
    c.esi = c.ecx;
    c.ebp = c.esi + 4;
    c.edi = kernel::R32(esp0 + 4);
    for (uint32_t i = 0; i < 8; i++) kernel::W32(c.esi + i * 4, 0);
    c.esp = esp0 - 0x10;
    if (kernel::G<uint8_t>(c.edi) != 0) {
        do {
            c.eax = uint32_t(int32_t(kernel::G<int8_t>(c.edi)));
            Raw(kIsAlpha, {c.eax});
            if (c.eax != 0) {
                c.ecx = uint32_t(int32_t(kernel::G<int8_t>(c.edi)));
                Raw(kToLower, {c.ecx});
            } else {
                c.eax = uint32_t(int32_t(kernel::G<int8_t>(c.edi)));
            }
            c.ecx = kernel::R32(c.esi);
            c.edx = (c.ecx >> 27) | (c.ecx << 5);
            c.edx ^= c.eax;
            c.edi++;
            kernel::W32(c.esi, c.edx);
        } while (kernel::G<uint8_t>(c.edi) != 0);
        c.edi = kernel::R32(esp0 + 4);
    }
    Raw(kStrncpy, {c.ebp, c.edi, 0x1B});
    c.esp = esp0 - 0x1C;  // strncpy's arguments are taken off with the next call's
    Raw(kStrlwr, {c.ebp});
    c.eax = c.esi;
    c.ebx = ebx0, c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 8;
}

}  // namespace decomp

// ecx the record, the name on the stack (ret 4)
DECOMP_FUNC(00011060) { decomp::AnimName_Set(ctx); }
