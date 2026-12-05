// The common engine's small helpers: the command line's arguments, bit arrays, string compares and copies, lower
// case, the parser's white space, file names' paths and extensions, and the file and cvar name hashes.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kArgc = 0x00934248;       // cmd_argc
constexpr uint32_t kArgv = 0x0092DF90;       // cmd_argv: the arguments' pointers
constexpr uint32_t kEmptyString = 0x0082DFEB;  // ""
constexpr uint32_t kToLower = 0x001EED48;    // the C library's tolower

int32_t ToLower(int8_t c) { return int32_t(Call(kToLower, {uint32_t(int32_t(c))})); }

}  // namespace

// Cmd_Argc: the number of arguments of the command being run
uint32_t Cmd_Argc() { return title_global<uint32_t>(kArgc); }

// Cmd_Argv: an argument of the command being run, "" past the last
uint32_t Cmd_Argv(uint32_t arg) {
    if (arg >= title_global<uint32_t>(kArgc)) return kEmptyString;
    return title_global<uint32_t>(kArgv + arg * 4);
}

// Com_BitCheck: whether bit is set in an array of words (bit / 32 by an arithmetic shift); ecx the array and edx the
// word's index, as the game leaves them
uint32_t Com_BitCheck(uint32_t array, int32_t bit) {
    X86Context& c = *t_ctx;
    c.ecx = array;
    c.edx = uint32_t(bit >> 5);
    return (at<uint32_t>(array, c.edx * 4) & (1u << (uint32_t(bit) & 0x1F))) != 0 ? 1 : 0;
}

// Q_stricmpn: two strings compared without case (A-Z, signed characters) for at most n characters: 0 when they match,
// else the difference of the first two characters that differ (made lower case). ecx the last character of s2 read
// and edx the place reached in s1, as the game leaves them
int32_t Q_stricmpn(uint32_t s1, uint32_t s2, int32_t n) {
    X86Context& c = *t_ctx;
    for (;;) {
        int32_t c1 = at<int8_t>(s1, 0), c2 = at<int8_t>(s2, 0);
        s1++, s2++;
        c.ecx = uint32_t(c2);
        c.edx = s1;
        if (n-- == 0) return 0;
        if (c1 != c2) {
            if (c1 >= 0x41 && c1 <= 0x5A) c1 += 0x20;
            if (c2 >= 0x41 && c2 <= 0x5A) c2 += 0x20;
            c.ecx = uint32_t(c2);
            if (c1 != c2) return c1 - c2;
        }
        if (c1 == 0) return 0;
    }
}

// Q_stricmp: Q_stricmpn over all of both strings (99999 characters); -1 when either is missing
int32_t Q_stricmp(uint32_t s1, uint32_t s2) {
    if (s1 == 0 || s2 == 0) return -1;
    return Q_stricmpn(s1, s2, 99999);
}

// Q_strlwr: a string made lower case in place (the C library's tolower); returns it
uint32_t Q_strlwr(uint32_t s) {
    for (uint32_t p = s; at<uint8_t>(p, 0) != 0; p++) at<uint8_t>(p, 0) = uint8_t(ToLower(at<int8_t>(p, 0)));
    return s;
}

// SkipWhitespace: past the white space (characters up to 0x20, signed) at data, counting the new lines into the parse
// session (0x008d4ca0, +0x80) and setting *hasNewLines; 0 at the end of the text. ecx the last character read and edx
// the session, as the game leaves them
uint32_t SkipWhitespace(uint32_t data, uint32_t hasNewLines) {
    X86Context& c = *t_ctx;
    int32_t ch = at<int8_t>(data, 0);
    c.ecx = uint32_t(ch);
    if (ch > 0x20) return data;
    c.edx = title_global<uint32_t>(0x008D4CA0);
    while (ch <= 0x20) {
        if (ch == 0) return 0;
        if (ch == 0x0A) {
            at<uint32_t>(c.edx, 0x80) += 1;
            at<uint32_t>(hasNewLines, 0) = 1;
        }
        ch = at<int8_t>(data, 1);
        c.ecx = uint32_t(ch);
        data++;
    }
    return data;
}

// COM_SkipPath: a path's last part (after its last / or \) copied into a static buffer (0x0098b1a0) and returned;
// ecx's low byte (0) and edx as the game leaves them
uint32_t COM_SkipPath(uint32_t path) {
    X86Context& c = *t_ctx;
    constexpr uint32_t kBuffer = 0x0098B1A0;
    uint32_t last = path;
    for (uint32_t p = path; at<uint8_t>(p, 0) != 0; p++) {
        const uint8_t ch = at<uint8_t>(p, 0);
        if (ch == 0x2F || ch == 0x5C) last = p + 1;
    }
    c.edx = kBuffer - last;
    uint32_t i = 0;
    do {
        at<uint8_t>(kBuffer, i) = at<uint8_t>(last, i);
    } while (at<uint8_t>(last, i++) != 0);
    c.ecx &= ~0xFFu;
    return kBuffer;
}

// COM_GetExtension: what follows a name's last dot, "" when there is none or a / or \ comes after it; ecx's low byte
// (0) and edx (the name's end) as the game leaves them
uint32_t COM_GetExtension(uint32_t name) {
    X86Context& c = *t_ctx;
    uint32_t ext = kEmptyString;
    uint8_t ch = at<uint8_t>(name, 0);
    c.ecx = (c.ecx & ~0xFFu) | ch;
    if (ch == 0) return ext;
    for (;;) {
        if (ch == 0x2E) ext = name + 1;
        else if (ch == 0x2F || ch == 0x5C) ext = kEmptyString;
        ch = at<uint8_t>(name, 1);
        name++;
        if (ch == 0) break;
    }
    c.ecx &= ~0xFFu;
    c.edx = name;
    return ext;
}

// Q_strncpyLen: src copied into dest, at most max characters, dest ended with 0 and the count written to *length.
// Returns length, or dest when src is missing or empty; ecx the count and edx as the game leaves them
uint32_t Q_strncpyLen(uint32_t dest, uint32_t length, int32_t max, uint32_t src) {
    X86Context& c = *t_ctx;
    c.ecx = 0;
    if (src == 0 || at<uint8_t>(src, 0) == 0) {
        c.edx = length;
        at<uint8_t>(dest, 0) = 0;
        at<uint32_t>(length, 0) = 0;
        return dest;
    }
    uint32_t p = dest;
    while (int32_t(c.ecx) < max) {
        const uint8_t ch = at<uint8_t>(src, 0);
        at<uint8_t>(p, 0) = ch;
        const uint8_t next = at<uint8_t>(src, 1);
        c.edx = (c.edx & ~0xFFu) | next;
        p++, src++, c.ecx++;
        if (next == 0) break;
    }
    at<uint8_t>(p, 0) = 0;
    at<uint32_t>(length, 0) = c.ecx;
    return length;
}

// FS_HashFileName: a file name's hash for a table of size entries (a power of two): each character made lower case
// (\ as /) times 0x77 plus its place, summed up to the end or a dot, folded by two arithmetic shifts of 10
uint32_t FS_HashFileName(uint32_t name, uint32_t size) {
    X86Context& c = *t_ctx;
    uint32_t hash = 0;
    for (uint32_t i = 0; at<uint8_t>(name, i) != 0; i++) {
        int32_t letter = ToLower(at<int8_t>(name, i));
        if (letter == 0x2E) break;
        if (letter == 0x5C) letter = 0x2F;
        c.ecx = (0x77 + i) * uint32_t(letter);
        hash += c.ecx;
    }
    c.edx = size - 1;
    const int32_t h = int32_t(hash);
    return uint32_t(((h >> 10) ^ h) >> 10 ^ h) & c.edx;
}

// generateHashValue: a cvar name's hash: each character made lower case times 0x77 plus its place, summed, the low 8
// bits (an error, Com_Error 0x002938f0, for no name)
uint32_t generateHashValue(uint32_t name) {
    if (name == 0) Call(0x002938F0, {1, 0x00837B5C});
    uint32_t hash = 0;
    for (uint32_t i = 0; at<uint8_t>(name, i) != 0; i++) hash += uint32_t(ToLower(at<int8_t>(name, i))) * (0x77 + i);
    return hash & 0xFF;
}

}  // namespace decomp

DECOMP_FUNC(002AAAC0) {
    ctx.eax = decomp::Cmd_Argc();
    decomp::ReturnCdecl(ctx);
}

// the argument's number on the stack
DECOMP_FUNC(002AAAA0) {
    ctx.eax = decomp::Cmd_Argv(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the array on the stack, the bit in edx
DECOMP_FUNC(002A9890) {
    ctx.eax = decomp::Com_BitCheck(decomp::Arg(ctx, 0), int32_t(ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// s1, s2 and n on the stack
DECOMP_FUNC(000441C0) {
    using decomp::Arg;
    ctx.eax = uint32_t(decomp::Q_stricmpn(Arg(ctx, 0), Arg(ctx, 1), int32_t(Arg(ctx, 2))));
    decomp::ReturnCdecl(ctx);
}

// s1 in ecx, s2 in eax
DECOMP_FUNC(002B00F0) {
    ctx.eax = uint32_t(decomp::Q_stricmp(ctx.ecx, ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the string in edi
DECOMP_FUNC(002A9540) {
    ctx.eax = decomp::Q_strlwr(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the text in eax, hasNewLines in esi
DECOMP_FUNC(002A9B30) {
    ctx.eax = decomp::SkipWhitespace(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the path in edx
DECOMP_FUNC(002A8A40) {
    ctx.eax = decomp::COM_SkipPath(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the name in edx
DECOMP_FUNC(00295E00) {
    ctx.eax = decomp::COM_GetExtension(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// dest, length, max and src on the stack
DECOMP_FUNC(000442E0) {
    using decomp::Arg;
    ctx.eax = decomp::Q_strncpyLen(Arg(ctx, 0), Arg(ctx, 1), int32_t(Arg(ctx, 2)), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the table's size on the stack
DECOMP_FUNC(00295F90) {
    ctx.eax = decomp::FS_HashFileName(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the name in eax
DECOMP_FUNC(00296F60) {
    ctx.eax = decomp::generateHashValue(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
