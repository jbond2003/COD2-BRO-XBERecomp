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

// a text appended to a rep (ecx): copied after its text ("(null)", 0x82350c, for none) and the given length added to
// its length. eax as the code leaves it (the old length with its low byte cleared)
uint32_t ScriptStringRep_Append(uint32_t self, uint32_t text, uint32_t length) {
    if (text == 0) text = 0x0082350C;
    const uint32_t old = at<uint16_t>(self, 2);
    const uint32_t out = old + self + 6;
    for (uint32_t i = 0;; i++) {
        const uint8_t c = B(text + i);
        at<uint8_t>(out + i, 0) = c;
        if (c == 0) break;
    }
    at<uint16_t>(self, 2) = uint16_t(at<uint16_t>(self, 2) + uint16_t(length));
    return old & ~0xFFu;
}

// the first index from `start` of a character in a string (ecx), or -1
uint32_t ScriptString_FindChar(uint32_t self, uint32_t start, uint32_t c) {
    const uint32_t rep = at<uint32_t>(self, 0);
    for (uint32_t i = start; rep != 0 && i < at<uint16_t>(rep, 2); i++)
        if (B(rep + i + 6) == uint8_t(c)) return i;
    return 0xFFFFFFFFu;
}

// whether a key table (ecx: count +0, pairs at +8) holds a key. eax: the index reached, its low byte the answer
uint32_t ScriptKeyTable_Has(uint32_t table, uint32_t key) {
    const uint32_t n = at<uint32_t>(table, 0);
    uint32_t i = 0;
    if (n != 0) {
        const uint32_t e = at<uint32_t>(table, 8);
        for (; i < n; i++)
            if (at<uint32_t>(e + i * 8, 0) == key) return (i & ~0xFFu) | 1;
    }
    return i & ~0xFFu;
}

// a key's value in a key table (ecx): the value's address, or 0
uint32_t ScriptKeyTable_Find(uint32_t table, uint32_t key) {
    const uint32_t n = at<uint32_t>(table, 0);
    if (n == 0) return 0;
    const uint32_t e = at<uint32_t>(table, 8);
    for (uint32_t i = 0; i < n; i++)
        if (at<uint32_t>(e + i * 8, 0) == key) return e + i * 8 + 4;
    return 0;
}

// a text's first place in a string (ecx) from `start` (strstr, 0x1efb10), as an index, or -1 (also for a start past
// the end)
uint32_t ScriptString_Find(uint32_t self, uint32_t text, uint32_t start) {
    StackDepth pushes(4);  // esi
    const uint32_t rep = at<uint32_t>(self, 0);
    const uint32_t len = rep != 0 ? at<uint16_t>(rep, 2) : 0;
    if (start > len) return 0xFFFFFFFFu;
    const uint32_t base = rep != 0 ? rep + 6 : 0;
    const uint32_t found = Call(0x001EFB10, {base + start, text});
    if (found == 0) return 0xFFFFFFFFu;
    const uint32_t rep2 = at<uint32_t>(self, 0);
    return found - (rep2 != 0 ? rep2 + 6 : 0);
}

// a text's last place in a string (ecx), as an index, or -1
uint32_t ScriptString_FindLast(uint32_t self, uint32_t text) {
    uint32_t count = 0;
    while (B(text + count) != 0) count++;
    const uint32_t rep = at<uint32_t>(self, 0);
    const uint32_t len = rep != 0 ? at<uint16_t>(rep, 2) : 0;
    int32_t at_ = int32_t(len - count);
    if (at_ < 0) return 0xFFFFFFFFu;
    for (;;) {
        int32_t i = 0;
        while (i < int32_t(count)) {
            const uint32_t base = rep != 0 ? rep + 6 : 0;
            if (B(base + i + at_) != B(text + i)) break;
            i++;
        }
        if (i == int32_t(count)) return uint32_t(at_);
        if (--at_ < 0) return 0xFFFFFFFFu;
    }
}

// whether a string (cdecl: the string's address) holds the same text as a C string (none: false). eax as the code
// leaves it, its low byte the answer
uint32_t ScriptString_Equals(uint32_t self, uint32_t text) {
    if (text == 0) return t_ctx->eax & ~0xFFu;
    uint32_t n = 0;
    while (B(text + n) != 0) n++;
    const uint32_t rep = at<uint32_t>(self, 0);
    const uint32_t len = rep != 0 ? at<uint16_t>(rep, 2) : 0;
    if (len != n || rep == 0) return n & ~0xFFu;
    uint32_t p = rep + 6;
    const uint32_t d = text - p;
    uint8_t c = B(p);
    while (c != 0) {
        if (c != B(d + p)) return p & ~0xFFu;
        c = B(p + 1);
        p++;
    }
    return (p & ~0xFFu) | 1;
}

// whether two strings (cdecl: their addresses) are the same text: the same length, both with a rep, compared to the
// end of the first. eax as the code leaves it, its low byte the answer
uint32_t ScriptString_EqualsString(uint32_t a, uint32_t b) {
    const uint32_t ra = at<uint32_t>(a, 0);
    const uint32_t la = ra != 0 ? at<uint16_t>(ra, 2) : 0;
    const uint32_t rb = at<uint32_t>(b, 0);
    const uint32_t lb = rb != 0 ? at<uint16_t>(rb, 2) : 0;
    if (la != lb || ra == 0) return lb & ~0xFFu;
    uint32_t p = ra + 6;
    if (rb == 0) return p & ~0xFFu;
    const uint32_t d = (rb + 6) - p;
    uint8_t c = B(p);
    while (c != 0) {
        if (c != B(d + p)) return p & ~0xFFu;
        c = B(p + 1);
        p++;
    }
    return (p & ~0xFFu) | 1;
}

// a script interface function looked up by name through the host's lookup (0x922e70: the name and four out slots,
// cdecl), the one of the four slots `slot` asked for (a local cleared first), or the given stand-in when there is no
// lookup or it finds nothing
uint32_t ScriptInterface_Lookup(uint32_t name, uint32_t slot, uint32_t fallback) {
    const uint32_t lookup = title_global<uint32_t>(0x00922E70);
    if (lookup == 0) return fallback;
    StackDepth local(4);  // push ecx: the out slot
    const uint32_t out = t_ctx->esp;
    at<uint32_t>(out, 0) = 0;
    uint32_t args[5] = {name, 0, 0, 0, 0};
    args[1 + slot] = out;
    Call(lookup, {args[0], args[1], args[2], args[3], args[4]});
    const uint32_t f = at<uint32_t>(out, 0);
    return f != 0 ? f : fallback;
}

// a rep's storage from script memory (0x2fb3d0, 4-aligned): the size plus the header and the terminator rounded to
// 32 bytes; the block and the room for text (that size less 6) kept in `out`; returns out
uint32_t ScriptStringRep_AllocBuffer(uint32_t out, uint32_t size) {
    StackDepth pushes(4);  // esi
    const uint32_t bytes = (size + 0x26) & ~0x1Fu;
    const uint32_t block = Call(0x002FB3D0, {bytes, 4});
    at<uint32_t>(out, 0) = block;
    at<uint32_t>(out, 4) = bytes - 6;
    return out;
}

// a rep made from a text of `length` with room for `capacity` (or the length when 0): script memory rounded as
// above, set up by ScriptStringRep_Init with the room as its short; 0 when memory runs out
uint32_t ScriptStringRep_Create(uint32_t text, uint32_t length, uint32_t capacity) {
    StackDepth push_edi(4);
    const uint32_t room = capacity != 0 ? capacity + 1 : length + 1;
    uint32_t bytes;
    uint32_t block;
    {
        StackDepth push_esi(4);
        bytes = (room + 0x26) & ~0x1Fu;
        block = Call(0x002FB3D0, {bytes, 4});
    }
    if (block == 0) return 0;
    return CallReg(&X86Context::ecx, block, 0x0011D540, {bytes - 6, length, text});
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

// thiscall: the rep in ecx, the text and the length (ret 8)
DECOMP_FUNC(0011D580) {
    ctx.eax = decomp::ScriptStringRep_Append(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// thiscall: the string in ecx, the start and the character (ret 8)
DECOMP_FUNC(0011D700) {
    ctx.eax = decomp::ScriptString_FindChar(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// thiscall: the table in ecx, the key (ret 4)
DECOMP_FUNC(0011DB40) {
    ctx.eax = decomp::ScriptKeyTable_Has(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the table in ecx, the key (ret 4)
DECOMP_FUNC(0011DB70) {
    ctx.eax = decomp::ScriptKeyTable_Find(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the string in ecx, the text and the start (ret 8)
DECOMP_FUNC(0011D6A0) {
    ctx.eax = decomp::ScriptString_Find(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// thiscall: the string in ecx, the text (ret 4)
DECOMP_FUNC(0011D730) {
    ctx.eax = decomp::ScriptString_FindLast(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// cdecl: the string and the text
DECOMP_FUNC(0011D7C0) {
    ctx.eax = decomp::ScriptString_Equals(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the two strings
DECOMP_FUNC(0011D820) {
    ctx.eax = decomp::ScriptString_EqualsString(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the name on the stack; cdecl
DECOMP_FUNC(0011DBA0) {
    ctx.eax = decomp::ScriptInterface_Lookup(decomp::Arg(ctx, 0), 0, 0x0011DAE0);
    decomp::ReturnCdecl(ctx);
}

// the name on the stack; cdecl
DECOMP_FUNC(0011DBE0) {
    ctx.eax = decomp::ScriptInterface_Lookup(decomp::Arg(ctx, 0), 1, 0x0011DAF0);
    decomp::ReturnCdecl(ctx);
}

// the name on the stack; cdecl
DECOMP_FUNC(0011DC20) {
    ctx.eax = decomp::ScriptInterface_Lookup(decomp::Arg(ctx, 0), 2, 0x0011DB10);
    decomp::ReturnCdecl(ctx);
}

// the name on the stack; cdecl
DECOMP_FUNC(0011DC60) {
    ctx.eax = decomp::ScriptInterface_Lookup(decomp::Arg(ctx, 0), 3, 0x0011DB00);
    decomp::ReturnCdecl(ctx);
}

// cdecl: the out pair and the size
DECOMP_FUNC(0011DCA0) {
    ctx.eax = decomp::ScriptStringRep_AllocBuffer(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the text, its length and the room
DECOMP_FUNC(0011DCD0) {
    ctx.eax = decomp::ScriptStringRep_Create(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}
