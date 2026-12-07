// A pad's rumble state made: its two motors each given a random phase (rand mod 16384, as a float), a kind of 3, a
// scale of 1 and no strength.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and xmm0 as the game leaves them.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// a call into recompiled code from the game's esp: every register as the game has it and left as the callee leaves it
uint32_t Raw(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

constexpr uint32_t kRand = 0x001EFCC0;  // the C library's rand

}  // namespace

// PadRumble_Construct (ecx the state): motors at +0xc, 0x10 bytes each. Returns the state
void PadRumble_Construct(X86Context& c) {
    const uint32_t esp0 = c.esp, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.ebp = c.ecx;
    c.esi = c.ebp + 0xC;
    c.esp = esp0 - 0xC;
    for (c.edi = 2; c.edi != 0; c.edi--) {
        Raw(kRand);
        c.eax &= 0x80003FFFu;
        if (int32_t(c.eax) < 0) {
            c.eax = ((c.eax - 1) | 0xFFFFC000u) + 1;  // the sign kept, as the remainder of a signed division
        }
        c.xmm[0].f[0] = float(int32_t(c.eax));
        kernel::G<float>(c.esi) = c.xmm[0].f[0];
        c.xmm[0].u[0] = Bits(g(0x0083EB20));  // movss from memory: the upper lanes cleared
        c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
        kernel::G<float>(c.esi + 8) = c.xmm[0].f[0];
        c.xmm[0].u[0] = c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
        kernel::W32(c.esi + 4, 3);
        kernel::G<float>(c.esi + 0xC) = c.xmm[0].f[0];
        c.esi += 0x10;
    }
    c.eax = c.ebp;
    c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

}  // namespace decomp

// ecx the state
DECOMP_FUNC(0001ECC0) { decomp::PadRumble_Construct(ctx); }
