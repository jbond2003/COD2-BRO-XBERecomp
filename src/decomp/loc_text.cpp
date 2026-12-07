// The localized text's character count, decompiled: the characters a string draws, a double-byte character of the
// Asian languages counted once and colour codes not at all; and the localization cvars made at start up.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

bool In(uint8_t v, uint8_t lo, uint8_t hi) { return v >= lo && v <= hi; }

// Loc_CountChars: the characters of a string (edx) drawn: with double-byte text on (0x93e750) and the language
// (0x93f7fc's +0x20) 8 to 11 (GB2312, Big5, Shift-JIS, KS X 1001), a lead and trail byte in that encoding's ranges
// count as one; "^" and a digit (a colour code) and line ends are not counted. ecx the last character (or the
// colour digit), edx the string's end
int32_t Loc_CountChars(uint32_t text) {
    X86Context& c = *t_ctx;
    int32_t count = 0;
    if (text == 0 || kernel::G<uint8_t>(text) == 0) return 0;
    const uint32_t language_cvar = title_global<uint32_t>(0x0093F7FC);
    const uint32_t double_byte = title_global<uint32_t>(0x0093E750);
    uint32_t p = text;
    uint32_t ch = c.ecx;
    do {
        const uint8_t a = kernel::G<uint8_t>(p);
        const uint8_t b = kernel::G<uint8_t>(p + 1);
        bool pair = false;
        if (double_byte != 0) {
            switch (at<uint32_t>(language_cvar, 0x20)) {
            case 8: pair = In(a, 0xB0, 0xC8) && b > 0xA0 && b < 0xFF; break;
            case 9: pair = (In(a, 0xA1, 0xC6) || In(a, 0xC9, 0xF9)) && (In(b, 0x40, 0x7E) || In(b, 0xA1, 0xFE)); break;
            case 10: pair = (In(a, 0x81, 0x9F) || In(a, 0xE0, 0xEF)) && (In(b, 0x40, 0x7E) || In(b, 0x80, 0xFC)); break;
            case 11: pair = In(a, 0xA1, 0xF7) && b > 0xA0 && b < 0xFF; break;
            default: break;
            }
        }
        if (pair) {
            ch = (uint32_t(a) << 8) + b;
            p += 2;
        } else {
            ch = a;
            p += 1;
        }
        if (ch == 0x5E) {
            const int8_t next = kernel::G<int8_t>(p);
            if (p != 0) ch = uint8_t(next);
            if (p != 0 && next != 0x5E && next >= 0x30 && next <= 0x39) {
                p++;
                continue;
            }
            count++;
        } else if (ch != 0x0A && ch != 0x0D) {
            count++;
        }
    } while (kernel::G<uint8_t>(p) != 0);
    c.ecx = ch;
    c.edx = p;
    return count;
}

}  // namespace

// Loc_InitCvars: the localization cvars (Cvar_Get 0x29c2d0 of a name, a value and flags; each call's arguments left
// on the stack below the one before, as the game pushes them): the language (0x83349c, kept at 0x93f7fc, and fetched
// once more at the end, its answer dropped) and four more (kept at 0x92efe8, 0x929b4c, 0x93f804, 0x927b2c). Double-byte
// text (0x93e750) is on for a language of 8 to 12. eax the language, ecx and edx as the last Cvar_Get leaves them
void Loc_InitCvars() {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    struct Get {
        uint32_t name, value, flags, out;
    };
    const Get gets[6] = {{0x0083349C, 0x0082E098, 0x21, 0x0093F7FC}, {0x00833484, 0x0082E098, 0, 0x0092EFE8},
                         {0x0083346C, 0x0082E058, 0x20, 0x00929B4C}, {0x00833458, 0x0082E098, 0, 0x0093F804},
                         {0x0083343C, 0x0082E098, 0, 0x00927B2C}, {0x0083349C, 0x0082E098, 0x21, 0}};
    for (uint32_t i = 0; i < 6; i++) {
        c.esp = entry - 0x0C * i;
        const uint32_t args[3] = {gets[i].name, gets[i].value, gets[i].flags};
        for (int k = 2; k >= 0; k--) {
            c.esp -= 4;
            kernel::W32(c.esp, args[k]);
        }
        c.esp -= 4;
        kernel::W32(c.esp, 0xFFFFFFF0u);
        const uint32_t saved[4] = {c.ebx, c.esi, c.edi, c.ebp};
        {
            X86GuestFp guest_fp(c);
            x86_icall(c, kernel::g_base, 0x0029C2D0);
        }
        c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3];
        if (gets[i].out) title_global<uint32_t>(gets[i].out) = c.eax;
    }
    c.esp = entry;
    c.eax = at<uint32_t>(title_global<uint32_t>(0x0093F7FC), 0x20);
    title_global<uint32_t>(0x0093E750) = (int32_t(c.eax) >= 8 && int32_t(c.eax) <= 12) ? 1 : 0;
}

}  // namespace decomp

// the string in edx
DECOMP_FUNC(002C0120) {
    ctx.eax = uint32_t(decomp::Loc_CountChars(ctx.edx));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C5BB0) {
    decomp::Loc_InitCvars();
    decomp::ReturnCdecl(ctx);
}
