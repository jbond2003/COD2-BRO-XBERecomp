// A server configstring set and sent to the client.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kConfigstrings = 0x00964CE0;  // sv.configstrings (string objects, the text at +6)
constexpr uint32_t kSvState = 0x00964CD4;        // sv.state (2: the game)
constexpr uint32_t kClient = 0x00927E8C;         // the client (its state +0: 1 connected)
constexpr uint32_t kSendServerCommand = 0x002BFD10;  // SV_SendServerCommand(esi client, format, ...)

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it; the arguments it pushes are taken off again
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

uint8_t B(uint32_t a) { return kernel::G<uint8_t>(a); }
void Low(uint32_t& r, uint8_t v) { r = (r & 0xFFFFFF00u) | v; }

}  // namespace

// SV_SetConfigstring (index, text): an index outside 0..1023 an error; a null text is "" (written back to the
// argument); unchanged when equal to the configstring (the compiler's inline strcmp through cl, bl and dl); else
// the configstring set, and while the game runs with the client connected it is sent: "cs %i \"%s\"" whole, or
// for 0xe8 characters and more in 0xe7-character pieces "bcs0"/"bcs1"/"bcs2" ("%s %i \"%s\"").
void SV_SetConfigstring(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    const uint32_t index = kernel::R32(esp0 + 4);
    const uint32_t buf = esp0 - 0x100;
    c.eax = index;
    c.esp = buf;
    if (int32_t(c.eax) < 0 || int32_t(c.eax) >= 0x400) Raw(0x002938F0, {1, 0x00832DB0, c.eax});
    c.esp = esp0 - 0x110;
    c.edi = kernel::R32(esp0 + 8);
    if (c.edi == 0) {
        kernel::W32(esp0 + 8, 0x0082DFEB);
        c.edi = kernel::R32(esp0 + 8);
    }
    c.ebp = c.eax * 4 + kConfigstrings;
    c.eax = kernel::R32(c.ebp);
    c.esi = c.eax != 0 ? c.eax + 6 : 0;
    // the compiler's inline strcmp of the text against the configstring
    c.eax = c.edi;
    bool same = false;
    for (;;) {
        Low(c.ecx, B(c.eax));
        Low(c.ebx, B(c.esi));
        Low(c.edx, uint8_t(c.ecx));
        if (uint8_t(c.ecx) != uint8_t(c.ebx)) {
            c.eax = uint8_t(c.ecx) < uint8_t(c.ebx) ? 0xFFFFFFFFu : 1u;
            break;
        }
        if (uint8_t(c.edx) == 0) {
            same = true;
            break;
        }
        Low(c.ecx, B(c.eax + 1));
        Low(c.ebx, B(c.esi + 1));
        Low(c.edx, uint8_t(c.ecx));
        if (uint8_t(c.ecx) != uint8_t(c.ebx)) {
            c.eax = uint8_t(c.ecx) < uint8_t(c.ebx) ? 0xFFFFFFFFu : 1u;
            break;
        }
        c.eax += 2;
        c.esi += 2;
        if (uint8_t(c.edx) == 0) {
            same = true;
            break;
        }
    }
    if (same) c.eax = 0;
    if (!same) {
        c.ecx = c.ebp;
        Raw(0x0011DD20, {c.edi});  // the configstring's string set (ecx the string, pops its argument)
        if (kernel::R32(kSvState) == 2) {
            c.ebx = kernel::R32(kClient);
            if (kernel::R32(c.ebx) == 1) {
                c.eax = c.edi;
                c.edx = c.eax + 1;
                do {
                    Low(c.ecx, B(c.eax));
                    c.eax++;
                } while (uint8_t(c.ecx) != 0);
                c.eax -= c.edx;
                if (int32_t(c.eax) < 0xE8) {
                    c.ecx = index;
                    c.esi = c.ebx;
                    Raw(kSendServerCommand, {0x00832D80, c.ecx, c.edi});  // "cs %i \"%s\""
                } else {
                    // in pieces: bcs0 first, bcs1 between, bcs2 last
                    c.edi = 0;
                    c.ebp = c.eax;
                    while (int32_t(c.ebp) > 0) {
                        if (c.edi == 0) c.esi = 0x00832DA8;
                        else c.esi = int32_t(c.ebp) < 0xE8 ? 0x00832DA0 : 0x00832D98;
                        c.edx = kernel::R32(esp0 + 8);
                        c.eax = c.edi + c.edx;
                        c.ecx = buf;
                        Raw(0x001EED80, {c.ecx, c.eax, 0xE7});  // strncpy
                        c.esp -= 0xC;  // strncpy's arguments stay until after the send
                        c.eax = index;
                        c.edx = buf;
                        kernel::G<uint8_t>(buf + 0xE7) = 0;
                        const uint32_t prefix = c.esi;
                        c.esi = c.ebx;
                        Raw(kSendServerCommand, {0x00832D8C, prefix, c.eax, c.edx});  // "%s %i \"%s\""
                        c.esp += 0xC;
                        c.ebp -= 0xE7;
                        c.edi += 0xE7;
                    }
                }
            }
        }
    }
    c.ebx = ebx0, c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

}  // namespace decomp

// index and text on the stack
DECOMP_FUNC(002BFD80) { decomp::SV_SetConfigstring(ctx); }
