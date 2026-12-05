// The game's script strings: a string is a pointer to a shared, counted text (+0 a short the game keeps, +2 its
// length, +4 its count of owners, the text from +6), freed through script memory (0x2f5e10) when its last owner
// lets go; and the tables of script keys (a count +0 and pairs of key and value at +8).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

// the game's stack depth for the life of the scope (its pushes, or a call's return address)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

constexpr uint32_t kScrFree = 0x002F5E10;  // script memory freed (cdecl, the block)

// a rep's count of owners dropped (the count is a dword, tested as a short); freed at 0 or below. eax as the code
// leaves it: the free's result, or `eax`
uint32_t RepRelease(uint32_t rep, uint32_t eax) {
    at<uint32_t>(rep, 4) = at<uint32_t>(rep, 4) - 1;
    if (int16_t(at<uint16_t>(rep, 4)) > 0) return eax;
    return Call(kScrFree, {rep});
}

uint8_t B(uint32_t addr) { return at<uint8_t>(addr, 0); }

}  // namespace

// a character in lower case (A-Z only, compared as a signed byte); cdecl
uint32_t Scr_ToLower(uint32_t arg) {
    uint32_t eax = arg & 0xFF;
    const int8_t c = int8_t(eax);
    if (c >= 0x41 && c <= 0x5A) eax += 0x20;
    return eax;
}

// a C string's length, 0 for none; cdecl
uint32_t Scr_StrLen(uint32_t s) {
    uint32_t n = 0;
    if (s == 0 || B(s) == 0) return 0;
    while (B(s + 1) != 0) s++, n++;
    return n + 1;
}

// a rep let go (ecx). eax as the code leaves it
uint32_t ScriptStringRep_Release(uint32_t rep) { return RepRelease(rep, t_ctx->eax); }

// a string (ecx) given a rep, no count taken; returns the string
uint32_t ScriptString_FromRep(uint32_t self, uint32_t rep) {
    at<uint32_t>(self, 0) = rep;
    return self;
}

// a string (ecx) made a copy of another: cleared first, then the other's rep shared; returns the string
uint32_t ScriptString_Copy(uint32_t self, uint32_t other) {
    at<uint32_t>(self, 0) = 0;
    const uint32_t rep = at<uint32_t>(other, 0);
    if (rep != 0) {
        at<uint32_t>(self, 0) = rep;
        at<uint32_t>(rep, 4) = at<uint32_t>(rep, 4) + 1;
    }
    return self;
}

// a string (ecx) assigned another: the other's rep shared, then the old one let go; returns the string
uint32_t ScriptString_Assign(uint32_t self, uint32_t other) {
    StackDepth pushes(4);  // esi
    const uint32_t rep = at<uint32_t>(other, 0);
    const uint32_t old = at<uint32_t>(self, 0);
    at<uint32_t>(self, 0) = rep;
    if (rep != 0) at<uint32_t>(rep, 4) = at<uint32_t>(rep, 4) + 1;
    if (old != 0) RepRelease(old, 0);
    return self;
}

// a string (ecx) let go of its rep (the string itself kept). eax as the code leaves it
uint32_t ScriptString_Release(uint32_t self) {
    const uint32_t rep = at<uint32_t>(self, 0);
    if (rep == 0) return 0;
    return RepRelease(rep, rep);
}

// a string (ecx) emptied: a shared rep let go (the string left without one), one of its own cut to no text. eax as the
// code leaves it
uint32_t ScriptString_Clear(uint32_t self) {
    StackDepth pushes(4);  // esi
    const uint32_t rep = at<uint32_t>(self, 0);
    if (rep == 0) return 0;
    if (int16_t(at<uint16_t>(rep, 4)) > 1) {
        const uint32_t eax = RepRelease(rep, rep);
        at<uint32_t>(self, 0) = 0;
        return eax;
    }
    at<uint8_t>(rep, 6) = 0;
    at<uint16_t>(rep, 2) = 0;
    return rep;
}

// a character of a string (ecx) set when the index is inside its text. eax: the rep
uint32_t ScriptString_SetChar(uint32_t self, uint32_t index, uint32_t c) {
    const uint32_t rep = at<uint32_t>(self, 0);
    if (rep != 0 && index < at<uint16_t>(rep, 2)) at<uint8_t>(rep + index, 6) = uint8_t(c);
    return rep;
}

// a rep (ecx) set up: the short (+0), the length (+2), one owner and a copy of the text (or no text); returns the rep
uint32_t ScriptStringRep_Init(uint32_t self, uint32_t first, uint32_t length, uint32_t text) {
    at<uint16_t>(self, 0) = uint16_t(first);
    at<uint16_t>(self, 4) = 1;
    at<uint16_t>(self, 2) = uint16_t(length);
    if (text == 0) {
        at<uint8_t>(self, 6) = 0;
        return self;
    }
    for (uint32_t i = 0;; i++) {
        const uint8_t c = B(text + i);
        at<uint8_t>(self + 6 + i, 0) = c;
        if (c == 0) break;
    }
    return self;
}

}  // namespace decomp

// the character on the stack; cdecl
DECOMP_FUNC(0011D500) {
    ctx.eax = decomp::Scr_ToLower(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the string on the stack; cdecl
DECOMP_FUNC(0011D520) {
    ctx.eax = decomp::Scr_StrLen(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// thiscall: the rep in ecx
DECOMP_FUNC(0011D5B0) {
    ctx.eax = decomp::ScriptStringRep_Release(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the string in ecx, the rep (ret 4)
DECOMP_FUNC(0011D5D0) {
    ctx.eax = decomp::ScriptString_FromRep(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the string in ecx, the other (ret 4)
DECOMP_FUNC(0011D5E0) {
    ctx.eax = decomp::ScriptString_Copy(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the string in ecx, the other (ret 4)
DECOMP_FUNC(0011D600) {
    ctx.eax = decomp::ScriptString_Assign(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the string in ecx
DECOMP_FUNC(0011D640) {
    ctx.eax = decomp::ScriptString_Release(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the string in ecx
DECOMP_FUNC(0011D660) {
    ctx.eax = decomp::ScriptString_Clear(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the string in ecx, the index and the character (ret 8)
DECOMP_FUNC(0011D7A0) {
    ctx.eax = decomp::ScriptString_SetChar(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// thiscall: the rep in ecx, the short, the length and the text (ret 12)
DECOMP_FUNC(0011D540) {
    ctx.eax = decomp::ScriptStringRep_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 12;
}
