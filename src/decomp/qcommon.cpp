// The common engine's small helpers: the command line's arguments, bit arrays, string compares and copies, lower
// case, the parser's white space, file names' paths and extensions, and the file and cvar name hashes; also the byte
// order setup, comma-separated tokens and the text tokenizer (COM_ParseExt), an info string's value for a key and the
// loopback packets; a vmCvar's update, a cvar set from a vmCvar's handle or to a number, a key taken out of an info
// string and the console's filter match; console and server commands added and removed, and the seta and sets commands;
// a file name added to a list.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <string>

#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kArgc = 0x00934248;       // cmd_argc
constexpr uint32_t kArgv = 0x0092DF90;       // cmd_argv: the arguments' pointers
constexpr uint32_t kEmptyString = 0x0082DFEB;  // ""
constexpr uint32_t kToLower = 0x001EED48;    // the C library's tolower

constexpr uint32_t kStrncpy = 0x001EED80;   // the C library's strncpy
constexpr uint32_t kComError = 0x002938F0;  // Com_Error

int32_t ToLower(int8_t c) { return int32_t(Call(kToLower, {uint32_t(int32_t(c))})); }

// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi, ebp and esp kept)
uint32_t CallScratch(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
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
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// the length of a string the way the game's inline strlen counts it; the low byte of ecx (0) as it leaves it
uint32_t StrLen(uint32_t s) {
    uint32_t n = 0;
    while (at<uint8_t>(s, n) != 0) n++;
    t_ctx->ecx &= ~0xFFu;
    return n;
}

// the C library's __CIsqrt (0x0033acf4) of a float, its argument and result on the x87 stack, the result stored back
// to a float as the game's fstp does; eax, ecx and edx as it leaves them
float CrtSqrt(float x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(x));
    CallScratch(0x0033ACF4, {}, {});
    const float result = float(X87_ST(0));
    x87_pop(ctx);
    return result;
}

// ah set as lahf leaves it after an x87 compare of a with b (fucomip): 0x47 unordered, 0x42 equal, 0x03 less,
// 0x02 greater
void LahfCompare(float a, float b) {
    X86Context& c = *t_ctx;
    const uint32_t ah = (a != a || b != b) ? 0x47 : a == b ? 0x42 : a < b ? 0x03 : 0x02;
    c.eax = (c.eax & ~0xFF00u) | (ah << 8);
}

// xmm0 set to a float with its other lanes cleared (a movss load)
void SetXmm0(float v) {
    X86Context& c = *t_ctx;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    c.xmm[0].f[0] = v;
}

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

// Q_stricmpn2: two strings compared without case (a-z made upper case, signed characters) for at most n characters:
// 0 when they match, -1 when they differ. ecx the last character of s1 read (made upper case) and edx the place
// reached in s2, as the game leaves them
int32_t Q_stricmpn2(int32_t n, uint32_t s1, uint32_t s2) {
    X86Context& c = *t_ctx;
    for (;;) {
        int32_t c2 = at<int8_t>(s2, 0), c1 = at<int8_t>(s1, 0);
        s2++, s1++;
        c.ecx = uint32_t(c1);
        c.edx = s2;
        if (n-- == 0) return 0;
        if (c2 != c1) {
            if (c2 >= 0x61 && c2 <= 0x7A) c2 -= 0x20;
            if (c1 >= 0x61 && c1 <= 0x7A) c1 -= 0x20;
            c.ecx = uint32_t(c1);
            if (c2 != c1) return -1;
        }
        if (c2 == 0) return 0;
    }
}

// Q_strcat: src added to the end of dest (a buffer of size bytes) with strncpy, the buffer's last byte 0 (an error,
// Com_Error, when dest already fills it); eax, ecx and edx as strncpy leaves them
void Q_strcat(uint32_t dest, int32_t size, uint32_t src) {
    const int32_t len = int32_t(StrLen(dest));
    if (len >= size) Call(kComError, {0, 0x0083385C});  // "Q_strcat: already overflowed"
    const uint32_t left = uint32_t(size - len);
    CallScratch(kStrncpy, {}, {dest + uint32_t(len), src, left - 1});
    at<uint8_t>(dest + uint32_t(len), left - 1) = 0;
}

// COM_DefaultExtension: extension added to path (a buffer of maxSize bytes) unless its last part has a dot: path
// copied (0x7f characters) into a buffer in the game's frame, then Com_sprintf "%s%s" back into path. ecx's low byte
// and edx as the game leaves them when it adds nothing, else eax, ecx and edx as Com_sprintf leaves them
void COM_DefaultExtension(uint32_t path, uint32_t maxSize, uint32_t extension) {
    X86Context& c = *t_ctx;
    const uint32_t len = StrLen(path);
    c.edx = path + 1;
    uint32_t p = path + len - 1;
    uint8_t ch = at<uint8_t>(p, 0);
    c.ecx = (c.ecx & ~0xFFu) | ch;
    c.eax = p;
    if (ch != 0x2F) {
        for (;;) {
            if (p == path) break;
            if (ch == 0x2E) return;
            ch = at<uint8_t>(p, uint32_t(-1));
            p--;
            c.ecx = (c.ecx & ~0xFFu) | ch;
            c.eax = p;
            if (ch == 0x2F) break;
        }
    }
    const uint32_t esp0 = c.esp;
    const uint32_t buffer = esp0 - 0x80;
    c.esp = esp0 - 0x88;
    CallScratch(kStrncpy, {}, {buffer, path, 0x7F});
    c.esp = esp0 - 0x94;
    at<uint8_t>(buffer, 0x7F) = 0;
    CallScratch(0x002A9460, {{&X86Context::edi, path}, {&X86Context::esi, maxSize}, {&X86Context::ecx, extension},
                             {&X86Context::edx, buffer}},
                {0x0082D800, buffer, extension});
    c.esp = esp0;
}

// Cmd_ArgsFrom: the command's arguments from arg on, joined by spaces into a static buffer (0x00927b30) and returned;
// ecx (0) and edx (the last argument) as the game leaves them
uint32_t Cmd_ArgsFrom(int32_t arg) {
    X86Context& c = *t_ctx;
    constexpr uint32_t kBuffer = 0x00927B30;
    const int32_t last = int32_t(title_global<uint32_t>(kArgc)) - 1;
    title_global<uint8_t>(kBuffer) = 0;
    if (arg >= last + 1) return kBuffer;
    do {
        const uint32_t s = title_global<uint32_t>(kArgv + uint32_t(arg) * 4);
        c.edx = s;
        uint32_t n = 1;
        while (at<uint8_t>(s, n - 1) != 0) n++;
        uint32_t end = kBuffer;
        while (at<uint8_t>(end, 0) != 0) end++;
        for (uint32_t i = 0; i < n; i++) at<uint8_t>(end, i) = at<uint8_t>(s, i);
        c.ecx = 0;
        if (arg != last) {
            end = kBuffer;
            while (at<uint8_t>(end, 0) != 0) end++;
            at<uint16_t>(end, 0) = title_global<uint16_t>(0x0082D6E4);  // " "
        }
        arg++;
    } while (arg < int32_t(title_global<uint32_t>(kArgc)));
    return kBuffer;
}

// Com_Memset32: count words at dest set to value, eight at a time from the top, then 4, 2 and 1; returns value, ecx
// and edx as the game leaves them
uint32_t Com_Memset32(uint32_t dest, uint32_t value, uint32_t count) {
    X86Context& c = *t_ctx;
    c.edx = dest;
    uint32_t i = count & ~7u;
    if (i != 0) {
        i -= 8;
        do {
            for (uint32_t k = 0; k < 8; k++) at<uint32_t>(dest + i * 4, k * 4) = value;
            i -= 8;
        } while (int32_t(i) >= 0);
    }
    int32_t left = int32_t(count & 7);
    c.ecx = uint32_t(left);
    if (left == 0) return value;
    uint32_t p = dest + (count & ~7u) * 4;
    if (left >= 4) {
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(p, k * 4) = value;
        p += 16, left -= 4;
    }
    if (left >= 2) {
        at<uint32_t>(p, 0) = value;
        at<uint32_t>(p, 4) = value;
        p += 8, left -= 2;
    }
    if (left >= 1) at<uint32_t>(p, 0) = value;
    c.ecx = uint32_t(left);
    c.edx = p;
    return value;
}

// Com_Memset: count bytes at dest set to value's low byte: under 8 bytes by a word, half word and byte; else by
// Com_Memset32 with value spread over a word (value << 8 | value, then that | itself << 16, from the whole word
// passed), then the last 1 to 3 bytes. Returns, with ecx and edx, what the game leaves
uint32_t Com_Memset(uint32_t dest, uint32_t value, uint32_t count) {
    X86Context& c = *t_ctx;
    if (count < 8) {
        const uint32_t low = (value & 0xFFu) * 0x0101u;
        const uint32_t word = (low << 16) + low;
        int32_t left = int32_t(count);
        uint32_t p = dest;
        if (left >= 4) at<uint32_t>(p, 0) = word, p += 4, left -= 4;
        if (left >= 2) at<uint16_t>(p, 0) = uint16_t(word), p += 2, left -= 2;
        if (left != 0) at<uint8_t>(p, 0) = uint8_t(word);
        c.ecx = uint32_t(left);
        c.edx = p;
        return word;
    }
    uint32_t word = (value << 8) | value;
    word |= word << 16;
    Com_Memset32(dest, word, count >> 2);
    const uint32_t left = count & 3;
    c.ecx = left;
    if (left == 0) return count;
    const uint32_t p = dest + (count & ~3u);
    if (left >= 2) {
        at<uint16_t>(p, 0) = uint16_t(word);
        if (left != 2) at<uint8_t>(p, 2) = uint8_t(word);
    } else {
        at<uint8_t>(p, 0) = uint8_t(word);
    }
    return word;
}

// MSG_ReadLong: four bytes read from a message (its data +4, cursize +0xc, readcount +0x10), low byte first; -1 when
// that reads past cursize. ecx the four bytes (the game's stack word they were read into) and edx the old readcount
// + 3, as the game leaves them
uint32_t MSG_ReadLong(uint32_t msg) {
    X86Context& c = *t_ctx;
    const uint32_t data = at<uint32_t>(msg, 4);
    uint32_t read = at<uint32_t>(msg, 0x10);
    uint32_t value = 0;
    for (uint32_t k = 0; k < 4; k++) {
        value |= uint32_t(at<uint8_t>(data, read)) << (k * 8);
        read++;
        at<uint32_t>(msg, 0x10) = read;
    }
    c.ecx = value;
    c.edx = read - 1;
    if (int32_t(read) > int32_t(at<uint32_t>(msg, 0x0C))) return 0xFFFFFFFFu;
    return value;
}

// MSG_WriteLong: four bytes written to a message (its data +4 at cursize +0xc), low byte first. ecx the place of the
// last byte and edx the value's high half, as the game leaves them
void MSG_WriteLong(uint32_t msg, uint32_t value) {
    X86Context& c = *t_ctx;
    for (uint32_t k = 0; k < 4; k++) {
        const uint32_t size = at<uint32_t>(msg, 0x0C);
        at<uint8_t>(at<uint32_t>(msg, 4), size) = uint8_t(value >> (k * 8));
        at<uint32_t>(msg, 0x0C) = size + 1;
        if (k == 3) c.ecx = size;
    }
    c.edx = value >> 16;
}

// NET_CompareAdr: two network addresses compared: their types' difference, then 0 for loopback (2), for IP (4) and
// IPX (5) their ports' difference then their 4 (IP, +4) or 10 (IPX, +8) address bytes as memcmp does (-1, 0 or 1);
// 0 for any other type. ecx and edx as the game leaves them
int32_t NET_CompareAdr(uint32_t a, uint32_t b) {
    X86Context& c = *t_ctx;
    const uint32_t typeA = at<uint32_t>(a, 0), typeB = at<uint32_t>(b, 0);
    c.ecx = typeB;
    if (typeA != typeB) return int32_t(typeA - typeB);
    if (typeA == 2) return 0;
    uint32_t off, n;
    if (typeA == 4) off = 4, n = 4;
    else if (typeA == 5) off = 8, n = 10;
    else return 0;
    const uint16_t portA = at<uint16_t>(a, 0x12), portB = at<uint16_t>(b, 0x12);
    c.ecx = (typeB & 0xFFFF0000u) | portB;
    if (portA != portB) {
        if (typeA == 4) c.ecx = portB;
        else c.edx = portB;
        return int32_t(portA) - int32_t(portB);
    }
    c.ecx = n;
    for (uint32_t i = 0; i < n; i++) {
        c.ecx--;
        const uint8_t x = at<uint8_t>(a, off + i), y = at<uint8_t>(b, off + i);
        if (x != y) return x < y ? -1 : 1;
    }
    return 0;
}

// FS_ReturnPath: a file name's folder part (up to its last / or \) copied into path, and the number of folders in it
// written to *depth (one less when the name ends in a slash). Returns the place of the last slash; ecx and edx as the
// game leaves them
uint32_t FS_ReturnPath(uint32_t name, uint32_t path, uint32_t depth) {
    X86Context& c = *t_ctx;
    int32_t folders = 0;
    at<uint8_t>(path, 0) = 0;
    uint32_t last = 0, len = 0;
    for (; at<uint8_t>(name, len) != 0; len++) {
        const uint8_t ch = at<uint8_t>(name, len);
        if (ch == 0x2F || ch == 0x5C) last = len, folders++;
    }
    uint32_t i = 0;
    do {
        at<uint8_t>(path, i) = at<uint8_t>(name, i);
    } while (at<uint8_t>(name, i++) != 0);
    at<uint8_t>(path, last) = 0;
    c.edx &= ~0xFFu;
    if (last + 1 == len) {
        c.ecx = last + 1;
        c.edx = depth;
        folders--;
    } else {
        c.ecx = depth;
    }
    at<int32_t>(depth, 0) = folders;
    return last;
}

// FS_HandleForFile: the first free file handle (fsh, 0x120 bytes each from 0x009477a0, free when its first word is 0):
// of handles 1 and 2 for a normal file; none for the other kind (eax not 0), an error (Com_Error) and -1 when there is
// none free. ecx the handles looked at and edx their count, as the game leaves them
int32_t FS_HandleForFile(uint32_t other) {
    X86Context& c = *t_ctx;
    const int32_t first = other != 0 ? 3 : 1;
    const int32_t count = other != 0 ? 0 : 2;
    c.edx = uint32_t(count);
    int32_t i = 0;
    c.ecx = 0;
    for (; i < count; i++) {
        if (title_global<uint32_t>(0x009477A0 + uint32_t(first + i) * 0x120) == 0) {
            c.ecx = uint32_t(i);
            return i + first;
        }
    }
    c.ecx = uint32_t(i);
    Call(kComError, {1, 0x008380D4});  // "FS_HandleForFile: none free"
    return -1;
}

// FS_FilenameCompare: two file names compared without case (a-z made upper case), \ and : counting as /: 0 when they
// match, else -1. ecx the last character of s1 read and edx the place reached in s2, as the game leaves them
int32_t FS_FilenameCompare(uint32_t s1, uint32_t s2) {
    X86Context& c = *t_ctx;
    auto fold = [](int32_t ch) {
        if (ch >= 0x61 && ch <= 0x7A) ch -= 0x20;
        if (ch == 0x5C || ch == 0x3A) ch = 0x2F;
        return ch;
    };
    for (;;) {
        const int32_t c2 = fold(at<int8_t>(s2, 0)), c1 = fold(at<int8_t>(s1, 0));
        s2++, s1++;
        c.ecx = uint32_t(c1);
        c.edx = s2;
        if (c2 != c1) return -1;
        if (c2 == 0) return 0;
    }
}

// Cvar_FindVar: the cvar of a name, by its hash's chain (0x009472f8, each cvar's next in the chain at +0x28), names
// compared by Q_stricmpn without case; 0 when there is none. ecx and edx as the last call leaves them
uint32_t Cvar_FindVar(uint32_t name) {
    const uint32_t hash = CallScratch(0x00296F60, {{&X86Context::eax, name}}, {});  // generateHashValue
    for (uint32_t var = title_global<uint32_t>(0x009472F8 + hash * 4); var != 0; var = at<uint32_t>(var, 0x28)) {
        const uint32_t varName = at<uint32_t>(var, 0);
        if (name == 0 || varName == 0) continue;
        if (CallScratch(0x000441C0, {}, {name, varName, 99999}) == 0) return var;  // Q_stricmpn
    }
    return 0;
}

// Cbuf_InsertText: text put in front of the command buffer (data 0x00935328, maxsize 0x0093532c, cursize
// 0x00935330), followed by a new line; nothing when it does not fit. Returns, with ecx and edx, what the game leaves
uint32_t Cbuf_InsertText(uint32_t text) {
    X86Context& c = *t_ctx;
    const uint32_t len = StrLen(text);
    c.edx = text + 1;
    c.ecx = title_global<uint32_t>(0x0093532C);
    const uint32_t size = title_global<uint32_t>(0x00935330);
    const uint32_t total = size + len + 1;
    if (int32_t(total) > int32_t(c.ecx)) return size;
    const uint32_t data = title_global<uint32_t>(0x00935328);
    int32_t i = int32_t(size) - 1;
    if (i >= 0) {
        uint8_t ch;
        do {
            i--;
            ch = at<uint8_t>(data + uint32_t(i), 1);
            at<uint8_t>(data + len + 1 + uint32_t(i), 1) = ch;
        } while (i >= 0);
    }
    for (uint32_t k = 0; k < len; k++) at<uint8_t>(data, k) = at<uint8_t>(text, k);
    at<uint8_t>(data, len) = 0x0A;
    title_global<uint32_t>(0x00935330) = total;
    c.ecx = 0;
    c.edx = data;
    return len;
}

// Long64Swap: a 64-bit value's bytes reversed (low word on the stack first); the result's low word in eax, high in
// edx, ecx the low word's high half as the game leaves it
uint32_t Long64Swap(uint32_t low, uint32_t high) {
    X86Context& c = *t_ctx;
    c.ecx = low >> 16;
    c.edx = __builtin_bswap32(low);
    return __builtin_bswap32(high);
}

// LongSwap: a word's bytes reversed; ecx its top byte and edx its third, as the game leaves them
uint32_t LongSwap(uint32_t l) {
    X86Context& c = *t_ctx;
    c.ecx = l >> 24;
    c.edx = (l >> 16) & 0xFF;
    return (((((l >> 8) & 0xFF) + ((l & 0xFF) << 8)) << 8) + c.edx) << 8 | c.ecx;
}

// ShortSwap: a half word's two bytes swapped; ecx the low byte shifted up as the game leaves it
uint32_t ShortSwap(uint32_t l) {
    X86Context& c = *t_ctx;
    c.ecx = (l & 0xFF) << 8;
    return ((l >> 8) & 0xFF) + c.ecx;
}

// Q_strncmp: two strings compared for at most n characters (signed): 0 when they match, else -1 or 1 by the first
// two that differ. ecx the last character of s1 read and edx (the place reached in s2, or the result) as the game
// leaves them
int32_t Q_strncmp(int32_t n, uint32_t s1, uint32_t s2) {
    X86Context& c = *t_ctx;
    for (;;) {
        const int32_t c2 = at<int8_t>(s2, 0), c1 = at<int8_t>(s1, 0);
        s2++, s1++;
        c.ecx = uint32_t(c1);
        c.edx = s2;
        if (n-- == 0) return 0;
        if (c2 != c1) {
            c.edx = c2 >= c1 ? 1u : 0xFFFFFFFFu;
            return int32_t(c.edx);
        }
        if (c2 == 0) return 0;
    }
}

// Com_DirName: a path copied into a static buffer (0x0098b2a0) and cut at its last \ or / (the later of the two, by
// the C library's strrchr), and returned; ecx and edx as the second strrchr leaves them
uint32_t Com_DirName(uint32_t path) {
    X86Context& c = *t_ctx;
    constexpr uint32_t kBuffer = 0x0098B2A0;
    constexpr uint32_t kStrrchr = 0x001EFD40;
    c.edx = kBuffer - path;
    uint32_t i = 0;
    do {
        at<uint8_t>(kBuffer, i) = at<uint8_t>(path, i);
    } while (at<uint8_t>(path, i++) != 0);
    c.ecx &= ~0xFFu;
    c.eax = path + i;
    const uint32_t back = CallScratch(kStrrchr, {}, {kBuffer, 0x5C});
    uint32_t cut = CallScratch(kStrrchr, {}, {kBuffer, 0x2F});
    if (back > cut) cut = back;
    if (cut != 0) at<uint8_t>(cut, 0) = 0;
    return kBuffer;
}

// AxisCopy: a 3x3 axis copied; ecx the last float and edx the one before it, as the game leaves them
void AxisCopy(uint32_t in, uint32_t out) {
    X86Context& c = *t_ctx;
    for (uint32_t i = 0; i < 8; i++) {
        c.edx = at<uint32_t>(in, i * 4);
        at<uint32_t>(out, i * 4) = c.edx;
    }
    c.ecx = at<uint32_t>(in, 0x20);
    at<uint32_t>(out, 0x20) = c.ecx;
}

// MatrixTranspose: a 3x3 matrix transposed into out (copied in the game's order); ecx the last float and edx the one
// before it, as the game leaves them
void MatrixTranspose(uint32_t in, uint32_t out) {
    X86Context& c = *t_ctx;
    static constexpr uint32_t kFrom[8] = {0, 3, 6, 1, 4, 7, 2, 5};
    for (uint32_t i = 0; i < 8; i++) {
        c.edx = at<uint32_t>(in, kFrom[i] * 4);
        at<uint32_t>(out, i * 4) = c.edx;
    }
    c.ecx = at<uint32_t>(in, 0x20);
    at<uint32_t>(out, 0x20) = c.ecx;
}

// FS_IsCfgMenuOrDatFile: whether a file extension (past a leading dot) is "cfg" (by the C library's compare at
// 0x001f1443), "menu" or "dat" (Q_stricmpn, without case). ecx and edx as the last call leaves them
uint32_t FS_IsCfgMenuOrDatFile(uint32_t name) {
    if (at<uint8_t>(name, 0) == 0x2E) name++;
    if (CallScratch(0x001F1443, {}, {name, 0x00837FC0}) == 0) return 1;
    if (name == 0) return 0;
    if (CallScratch(0x000441C0, {}, {name, 0x00837FB8, 99999}) == 0) return 1;
    return CallScratch(0x000441C0, {}, {name, 0x00837FB4, 99999}) == 0 ? 1 : 0;
}

// vtos: a vector printed as three whole numbers (truncated) into the next of eight static buffers of 0x20 bytes
// (0x0098ba68, the next one's index at 0x0098bb68) and returned; ecx and edx as Com_sprintf leaves them
uint32_t vtos(uint32_t v) {
    const uint32_t index = title_global<uint32_t>(0x0098BB68);
    const int32_t y = sse_cvtt(at<float>(v, 4));
    const uint32_t buffer = 0x0098BA68 + index * 0x20;
    title_global<uint32_t>(0x0098BB68) = (index + 1) & 7;
    const int32_t z = sse_cvtt(at<float>(v, 8));
    const int32_t x = sse_cvtt(at<float>(v, 0));
    X86Context& c = *t_ctx;
    c.esp -= 8;  // the game's frame (esi and edi saved)
    CallScratch(0x002A9460, {{&X86Context::eax, uint32_t(x)}, {&X86Context::ecx, uint32_t(z)}, {&X86Context::edx, uint32_t(y)},
                             {&X86Context::edi, buffer}, {&X86Context::esi, 0x20}},
                {0x00832864, uint32_t(x), uint32_t(y), uint32_t(z)});  // "(%i %i %i)"
    c.esp += 8;
    return buffer;
}

// AnglesToAxisLeft: angles made into an axis by AngleVectors (forward, right into the game's frame, up), the axis's
// second row the right vector negated (0 - each); xmm0 and xmm1 hold the last two negations as the game leaves them,
// eax, ecx and edx as AngleVectors leaves them
void AnglesToAxisLeft(uint32_t angles, uint32_t axis) {
    X86Context& c = *t_ctx;
    const uint32_t esp0 = c.esp;
    const uint32_t right = esp0 - 0x0C;
    c.esp = esp0 - 0x18;
    CallScratch(0x002A2AF0, {{&X86Context::ebx, axis}, {&X86Context::esi, axis + 0x18}, {&X86Context::edi, right}},
                {angles, axis});
    c.esp = esp0;
    const float zero = 0.0f;
    at<float>(axis, 0x0C) = zero - at<float>(right, 0);
    const float y = zero - at<float>(right, 4);
    const float z = zero - at<float>(right, 8);
    at<float>(axis, 0x10) = y;
    at<float>(axis, 0x14) = z;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0, c.xmm[1].u[i] = 0;
    c.xmm[0].f[0] = z;
    c.xmm[1].f[0] = y;
}

// Cvar_Set: Cvar_Set2 (0x0029c030) forced
uint32_t Cvar_Set(uint32_t name, uint32_t value) { return Call(0x0029C030, {name, value, 1}); }

// Cmd_ArgsBuffer: the command's arguments from the first on (Cmd_ArgsFrom) copied into buffer, at most size - 1
// characters and a 0; eax, ecx and edx as strncpy leaves them
void Cmd_ArgsBuffer(uint32_t buffer, uint32_t size) {
    const uint32_t args = Cmd_ArgsFrom(1);
    CallScratch(kStrncpy, {}, {buffer, args, size - 1});
    at<uint8_t>(buffer, size - 1) = 0;
}

// FS_FreeFile: a file's buffer from FS_ReadFile given back (Z_Free) and the count of loaded files (0x00940a0c) taken
// down; an error (Com_Error) for a null buffer
void FS_FreeFile(uint32_t buffer) {
    if (buffer == 0) Call(kComError, {0, 0x00837F10});  // "FS_FreeFile( NULL )"
    title_global<uint32_t>(0x00940A0C) -= 1;
    CallScratch(0x000428D0, {}, {buffer});
}

// MSG_ReadFloat: the next 4 bytes of a message as a float in xmm0, or -1 (0x0083eb34) when that reads past its size;
// ecx the 4 bytes (popped from the slot they were gathered in) and edx the last one's place, as the game leaves them
void MSG_ReadFloat(uint32_t msg) {
    X86Context& c = *t_ctx;
    const uint32_t data = at<uint32_t>(msg, 4);
    const uint32_t read = at<uint32_t>(msg, 0x10);
    uint32_t bits = 0;
    for (uint32_t i = 0; i < 4; i++) {
        bits |= uint32_t(at<uint8_t>(data, read + i)) << (i * 8);
        at<uint32_t>(msg, 0x10) = read + i + 1;
    }
    c.ecx = bits;  // popped from the slot the bytes were gathered in
    c.edx = read + 3;
    SetXmm0(int32_t(read + 4) > int32_t(at<uint32_t>(msg, 0x0C)) ? g(0x0083EB34) : std::bit_cast<float>(bits));
}

// MSG_ReadString: the message's next string copied into a static buffer (0x0098b4c8) and returned, the read count
// moved past it; an empty string (nothing read) when it is 0x100 characters or more or reaches the message's size.
// ecx and edx as the game leaves them
uint32_t MSG_ReadString(uint32_t msg) {
    X86Context& c = *t_ctx;
    constexpr uint32_t kBuffer = 0x0098B4C8;
    const uint32_t s = at<uint32_t>(msg, 4) + at<uint32_t>(msg, 0x10);
    uint32_t len = 0;
    while (at<uint8_t>(s, len) != 0) len++;
    if (int32_t(len) >= 0x100 || int32_t(at<uint32_t>(msg, 0x10) + len) >= int32_t(at<uint32_t>(msg, 0x0C))) {
        c.ecx = s;
        c.edx &= ~0xFFu;
        title_global<uint8_t>(kBuffer) = 0;
        return kBuffer;
    }
    uint32_t i = 0;
    do {
        at<uint8_t>(kBuffer, i) = at<uint8_t>(s, i);
    } while (at<uint8_t>(s, i++) != 0);
    uint32_t copied = 0;
    while (at<uint8_t>(kBuffer, copied) != 0) copied++;
    c.ecx = at<uint32_t>(msg, 0x10) + copied + 1;
    at<uint32_t>(msg, 0x10) = c.ecx;
    c.edx = kBuffer + 1;
    return kBuffer;
}

// AngleNormalize180Quantized: an angle (xmm0) cut to a short (360 / 65536 steps, 0x0083ebd8 and 0x0083ebd4) and put in
// (-180, 180]; eax the short, as the game leaves it
void AngleNormalize180Quantized() {
    X86Context& c = *t_ctx;
    float a = c.xmm[0].f[0] * g(0x0083EBD8);
    c.eax = uint32_t(sse_cvtt(a)) & 0xFFFF;
    a = float(int32_t(c.eax));
    a = a * g(0x0083EBD4);
    if (a > g(0x0083EB60)) a = a - g(0x0083EBCC);
    c.xmm[0].f[0] = a;
}

// AngleDeltaQuantized: xmm0 minus the angle on the stack, quantized and normalized as above
void AngleDeltaQuantized(float b) {
    X86Context& c = *t_ctx;
    c.xmm[0].f[0] = c.xmm[0].f[0] - b;
    AngleNormalize180Quantized();
}

// Rand_StepSeed: the game's random seed (0x008d5a70) stepped (times 0x343fd plus 0x269ec3) and its bits 17 to 31 used
// for a value between xmm1 and xmm0: xmm1 + (xmm0 - xmm1) * r / 32768 (0x0083ebc8); eax r, ecx r as a float
void Rand_StepSeed() {
    X86Context& c = *t_ctx;
    uint32_t& seed = title_global<uint32_t>(0x008D5A70);
    seed = seed * 0x343FDu + 0x269EC3u;
    c.eax = seed >> 17;
    const float r = float(int32_t(c.eax));
    c.ecx = Bits(r);  // popped from the slot r was stored in
    float v = c.xmm[0].f[0] - c.xmm[1].f[0];
    v = v * r;
    v = v / g(0x0083EBC8);
    c.xmm[0].f[0] = v + c.xmm[1].f[0];
}

// the length of a vector for the normalizers: the sum of the squares (x*x + y*y, then + z*z), its square root
float NormLength(uint32_t v, int n) {
    const float x = at<float>(v, 0), y = at<float>(v, 4);
    float sum = x * x;
    const float yy = y * y;
    sum = sum + yy;
    if (n == 3) {
        const float z = at<float>(v, 8);
        const float zz = z * z;
        sum = sum + zz;
    }
    return CrtSqrt(sum);
}

// VectorNormalize: v (esi) scaled to length 1 (1 / length, 0x0083eb20) unless its length is 0 (0x0083eafc); the
// length in xmm0, eax as the game leaves it (ah from its compare)
void VectorNormalize(uint32_t v) {
    const float len = NormLength(v, 3);
    SetXmm0(len);
    LahfCompare(len, g(0x0083EAFC));
    t_ctx->ecx = Bits(len);  // popped from the slot the length was stored in
    if (len == g(0x0083EAFC)) return;
    const float inv = g(0x0083EB20) / len;
    at<float>(v, 0) = at<float>(v, 0) * inv;
    const float y = inv * at<float>(v, 4);
    const float z = inv * at<float>(v, 8);
    at<float>(v, 4) = y;
    at<float>(v, 8) = z;
}

// VectorNormalize2: v (esi) scaled to length 1 into out (edi), out 0 when its length is 0; the length in xmm0
void VectorNormalize2(uint32_t v, uint32_t out) {
    const float len = NormLength(v, 3);
    SetXmm0(len);
    LahfCompare(len, g(0x0083EAFC));
    t_ctx->ecx = Bits(len);  // popped from the slot the length was stored in
    if (len == g(0x0083EAFC)) {
        at<float>(out, 8) = 0.0f;
        at<float>(out, 4) = 0.0f;
        at<float>(out, 0) = 0.0f;
        return;
    }
    const float inv = g(0x0083EB20) / len;
    at<float>(out, 0) = at<float>(v, 0) * inv;
    at<float>(out, 4) = inv * at<float>(v, 4);
    at<float>(out, 8) = inv * at<float>(v, 8);
}

// Vec2Normalize: a 2D vector (esi) scaled to length 1 unless its length is 0; the length in xmm0
void Vec2Normalize(uint32_t v) {
    const float len = NormLength(v, 2);
    SetXmm0(len);
    LahfCompare(len, g(0x0083EAFC));
    t_ctx->ecx = Bits(len);  // popped from the slot the length was stored in
    if (len == g(0x0083EAFC)) return;
    const float inv = g(0x0083EB20) / len;
    const float x = at<float>(v, 0) * inv;
    const float y = inv * at<float>(v, 4);
    at<float>(v, 0) = x;
    at<float>(v, 4) = y;
}

// ByteToDir: one of the 162 normals of the direction table (0x008d52d8) copied to out, 0 0 0 for a byte out of range
// (xmm0 cleared); eax and edx as the game leaves them
void ByteToDir(int32_t b, uint32_t out) {
    X86Context& c = *t_ctx;
    if (b < 0 || b >= 0xA2) {
        for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
        at<float>(out, 0) = 0.0f;
        at<float>(out, 4) = 0.0f;
        at<float>(out, 8) = 0.0f;
        return;
    }
    const uint32_t e = 0x008D52D8 + uint32_t(b) * 12;
    at<uint32_t>(out, 0) = title_global<uint32_t>(e);
    c.edx = title_global<uint32_t>(e + 4);
    at<uint32_t>(out, 4) = c.edx;
    c.eax = title_global<uint32_t>(e + 8);
    at<uint32_t>(out, 8) = c.eax;
}

// Cvar_InfoString: the cvars (list at 0x0093fcec, linked through +0x24) with any of bit in their flags (+0x10) put
// into an info string (Info_SetValueForKey 0x002aff40: the buffer on the stack, the name +0 in ecx, the value +4 in
// eax), a static buffer at 0x0093f818 emptied first and returned
uint32_t Cvar_InfoString(uint32_t bit) {
    constexpr uint32_t kInfo = 0x0093F818;
    title_global<uint8_t>(kInfo) = 0;
    for (uint32_t var = title_global<uint32_t>(0x0093FCEC); var; var = at<uint32_t>(var, 0x24)) {
        if (at<uint32_t>(var, 0x10) & bit)
            CallRegs(0x002AFF40, {{&X86Context::eax, at<uint32_t>(var, 4)}, {&X86Context::ecx, at<uint32_t>(var, 0)}},
                     {kInfo});
    }
    return kInfo;
}

// Cvar_InfoString_Big: the same into the big info string at 0x0093fd78 (Info_SetValueForKey_Big 0x002afdb0: the
// name in eax, the buffer and the value on the stack)
uint32_t Cvar_InfoString_Big(uint32_t bit) {
    constexpr uint32_t kInfo = 0x0093FD78;
    title_global<uint8_t>(kInfo) = 0;
    for (uint32_t var = title_global<uint32_t>(0x0093FCEC); var; var = at<uint32_t>(var, 0x24)) {
        if (at<uint32_t>(var, 0x10) & bit) CallEax(0x002AFDB0, at<uint32_t>(var, 0), {kInfo, at<uint32_t>(var, 4)});
    }
    return kInfo;
}


// Com_ModifyMsec: a frame's msec made from the real one: com_fixedtime's value (0x0093fcc0) when set, else scaled by
// com_timescale's (0x0093fce4, a float at +0x1c; unchanged at 0.0) and truncated; at least 1 while the scale is not
// 0.0, at most 100; 0 while the cvar at 0x0093fcd8 is set. ecx the msec, edx that cvar, xmm0 zero and xmm1 the last
// float worked on, as the game leaves them
uint32_t Com_ModifyMsec(int32_t msec) {
    X86Context& c = *t_ctx;
    const int32_t fixed = at<int32_t>(title_global<uint32_t>(0x0093FCC0), 0x20);
    const uint32_t scale = title_global<uint32_t>(0x0093FCE4);
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    auto load = [&]() {
        for (int i = 0; i < 4; i++) c.xmm[1].u[i] = 0;
        c.xmm[1].f[0] = at<float>(scale, 0x1C);
        return c.xmm[1].f[0];
    };
    if (fixed) {
        msec = fixed;
    } else if (const float s = load(); !(s == 0.0f)) {
        c.xmm[1].f[0] = float(msec);
        c.xmm[1].f[0] = c.xmm[1].f[0] * at<float>(scale, 0x1C);
        msec = sse_cvtt(c.xmm[1].f[0]);
    }
    if (msec < 1 && !(load() == 0.0f)) msec = 1;
    if (msec > 100) msec = 100;
    c.ecx = uint32_t(msec);
    c.edx = title_global<uint32_t>(0x0093FCD8);
    return at<uint32_t>(c.edx, 0x20) ? 0 : uint32_t(msec);
}

// Com_BeginParseSession: the next of 16 parse sessions (0x11c bytes from 0x008d3ae0, the depth at 0x00927f54; an
// error, Com_Error, past the last) made current (0x008d4ca0): its line counts (+0x80, +0x88) 1, +0x84 and +0x8c 0,
// and its name (+0x9c) copied from name (0x7f characters, then a 0). Returns, with ecx and edx, what strncpy leaves
uint32_t Com_BeginParseSession(uint32_t name) {
    uint32_t depth = title_global<uint32_t>(0x00927F54);
    if (depth == 0x0F) depth = CallScratch(kComError, {}, {0, 0x008338F0});
    depth++;
    title_global<uint32_t>(0x00927F54) = depth;
    const uint32_t session = depth * 0x11C + 0x008D3AE0;
    title_global<uint32_t>(0x008D4CA0) = session;
    at<uint32_t>(session, 0x80) = 1;
    at<uint32_t>(session, 0x84) = 0;
    at<uint32_t>(session, 0x88) = 1;
    at<uint32_t>(session, 0x8C) = 0;
    const uint32_t r = CallScratch(kStrncpy, {}, {session + 0x9C, name, 0x7F});
    at<uint8_t>(session, 0x9C + 0x7F) = 0;
    return r;
}

// Cmd_Wait_f: "wait [frames]": the command buffer paused for the given frames, one without an argument
void Cmd_Wait_f(X86Context& ctx) {
    if (title_global<int32_t>(0x00934248) == 2) {  // Cmd_Argc
        ctx.eax = CallScratch(0x001EEB81, {}, {title_global<uint32_t>(0x0092DF94)});  // atoi(Cmd_Argv(1))
        title_global<uint32_t>(0x00929BFC) = ctx.eax;
    } else {
        title_global<uint32_t>(0x00929BFC) = 1;
    }
}

// Swap_Init: the byte order helpers chosen: the game tests the order on a pushed slot (bytes 1, 0), which on the
// Xbox is always little-endian, and sets the no-swap ones (short, long, 64-bit and float, little and big). The slot
// is popped back into ecx (its low word 1)
void Swap_Init(X86Context& ctx, uint32_t esp0) {
    ctx.eax = 1;
    ctx.ecx = (ctx.ecx & 0xFFFF0000u) | 1u;
    at<uint32_t>(esp0, -4) = ctx.ecx;
    title_global<uint32_t>(0x0092F138) = 0x002A97C0;
    title_global<uint32_t>(0x0092F134) = 0x002A97B0;
    title_global<uint32_t>(0x00933E38) = 0x002A9780;
    title_global<uint32_t>(0x00927DE0) = 0x002A9770;
    title_global<uint32_t>(0x00929B10) = 0x002A9710;
    title_global<uint32_t>(0x00929C24) = 0x002A9700;
    title_global<uint32_t>(0x00934A58) = 0x002A96C0;
    title_global<uint32_t>(0x00929B20) = 0x002A96B0;
}

// Com_ParseCommaToken: the next comma-separated token of *data_p into the parser's token (0x008d4ca0's buffer, at
// most 0x7f characters): carriage returns dropped, double-quoted parts copied without their quotes ("" for one quote),
// the token ending at a comma (passed over) or a line break (left in place); with no line breaks allowed (edx 0) a
// line break at the start gives an empty token. The parse's last and current places (0x0092efec, 0x009355d4) kept;
// *data_p is 0 at the end of the text. Returns the token; ecx its length and edx as the game leaves them
uint32_t Com_ParseCommaToken(X86Context& ctx, uint32_t data_p, uint32_t allow_breaks, uint32_t esp0) {
    const uint32_t token = title_global<uint32_t>(0x008D4CA0);
    auto setdl = [&](uint8_t c) { ctx.edx = (ctx.edx & ~0xFFu) | c; };
    uint32_t n = 0;
    at<uint32_t>(esp0, -4) = ctx.esi;
    uint32_t p = at<uint32_t>(data_p, 0);
    at<uint8_t>(token, 0) = 0;
    ctx.ecx = 0;
    if (allow_breaks == 0) {
        const uint8_t c = at<uint8_t>(p, 0);
        setdl(c);
        if (c == 0x0D || c == 0x0A) return token;
    } else {
        for (;;) {
            const uint8_t c = at<uint8_t>(p, 0);
            setdl(c);
            if (c != 0x0D && c != 0x0A) break;
            p++;
        }
    }
    ctx.edx = title_global<uint32_t>(0x009355D4);
    title_global<uint32_t>(0x0092EFEC) = ctx.edx;
    uint8_t c = at<uint8_t>(p, 0);
    setdl(c);
    at<uint32_t>(esp0, -8) = ctx.ebx;
    title_global<uint32_t>(0x009355D4) = p;
    auto put = [&](uint8_t ch) {
        if (int32_t(n) < 0x7F) at<uint8_t>(token, n++) = ch;
    };
    while (c != 0) {
        if (c == 0x2C || c == 0x0A) {
            if (c != 0x0A) p++;
            at<uint32_t>(data_p, 0) = p;
            at<uint8_t>(token, n) = 0;
            ctx.ecx = n;
            return token;
        }
        if (c != 0x0D) {
            if (c == 0x22) {
                // a quoted part: to its closing quote, "" giving one quote
                p++;
                for (;;) {
                    c = at<uint8_t>(p, 0);
                    setdl(c);
                    if (c == 0x22) {
                        if (at<uint8_t>(p, 1) != 0x22) break;
                        put(0x22);
                        p += 2;
                        continue;
                    }
                    put(c);
                    p++;
                }
            } else {
                put(c);
            }
        }
        c = at<uint8_t>(p, 1);
        setdl(c);
        p++;
    }
    at<uint32_t>(data_p, 0) = 0;
    at<uint8_t>(token, n) = 0;
    ctx.ecx = n;
    return token;
}

// COM_ParseExt: the next token of the text at *data_p into the parse session's token (0x008d4ca0: the token's 0x80
// bytes, the line count at +0x80), at most 0x7f characters. White space and // and /* */ comments are passed over,
// counting their new lines; with line breaks not allowed, a new line before the token gives an empty token. A token is
// a double-quoted string (\" for a quote; the new lines in it counted), with +0x88 set anything up to white space, a
// number (digits and points, an exponent; with +0x90 set a leading minus), a name (letters, digits, _ / \ : and .), or
// else the first of the punctuation table's strings (0x008d3aa0) the text starts with, or else one character.
// With +0x8c set the token is a comma-separated one (Com_ParseCommaToken). The line count and the text are kept at
// +0x94 and +0x98, the parse's last and current places at 0x0092efec and 0x009355d4; *data_p is 0 at the end of the
// text. A null data_p is an error (Com_Error, ERR_FATAL). Returns the token; ecx hasNewLines and edx as the game leaves
// them. esp0 is the game's esp at the call (hasNewLines lives in its frame, below it)
uint32_t COM_ParseExt(X86Context& ctx, uint32_t data_p, uint32_t allowLineBreaks, uint32_t esp0) {
    constexpr uint32_t kTokenPtr = 0x008D4CA0, kPunctuation = 0x008D3AA0;
    auto setdl = [&](uint8_t c) { ctx.edx = (ctx.edx & ~0xFFu) | c; };
    const uint32_t hasNewLines = esp0 - 4;
    at<uint32_t>(hasNewLines, 0) = 0;
    if (data_p == 0) {
        ctx.esp = esp0 - 0x10;
        CallScratch(kComError, {}, {0, 0x0083387C});
        ctx.esp = esp0;
    }
    uint32_t data = at<uint32_t>(data_p, 0);
    const uint32_t token = title_global<uint32_t>(kTokenPtr);
    auto done = [&](uint32_t result) {
        ctx.ecx = at<uint32_t>(hasNewLines, 0);
        return result;
    };
    at<uint8_t>(token, 0) = 0;
    if (data == 0) {
        at<uint32_t>(data_p, 0) = 0;
        return done(token);
    }
    at<uint32_t>(token, 0x94) = at<uint32_t>(token, 0x80);
    at<uint32_t>(token, 0x98) = data;
    if (at<uint32_t>(token, 0x8C) != 0) {
        at<uint32_t>(esp0, -0x14) = 0x002B02B0;  // the call's return address
        ctx.edx = allowLineBreaks;
        return done(Com_ParseCommaToken(ctx, data_p, allowLineBreaks, esp0 - 0x14));
    }

    // white space and comments
    uint8_t c;
    for (;;) {
        at<uint32_t>(esp0, -0x18) = 0x002B02BF;  // the call's return address
        data = SkipWhitespace(data, hasNewLines);
        if (data == 0) {
            at<uint32_t>(data_p, 0) = 0;
            return done(token);
        }
        if (at<uint32_t>(hasNewLines, 0) != 0 && allowLineBreaks == 0) {
            at<uint32_t>(data_p, 0) = data;
            return done(token);
        }
        c = at<uint8_t>(data, 0);
        if (c != '/') break;
        const uint8_t next = at<uint8_t>(data, 1);
        setdl(next);
        if (next == '/') {
            while (c != '\n') {
                c = at<uint8_t>(data, 1);
                data++;
                if (c == 0) break;
            }
        } else if (next == '*') {
            for (;;) {
                if (c == '*' && at<uint8_t>(data, 1) == '/') {
                    if (at<uint8_t>(data, 0) != 0) data += 2;
                    break;
                }
                if (c == '\n') at<uint32_t>(token, 0x80) += 1;
                c = at<uint8_t>(data, 1);
                data++;
                if (c == 0) break;
            }
        } else {
            break;
        }
    }

    ctx.edx = title_global<uint32_t>(0x009355D4);
    title_global<uint32_t>(0x0092EFEC) = ctx.edx;
    title_global<uint32_t>(0x009355D4) = data;
    int32_t len = 0;
    auto put = [&](uint8_t ch) {
        if (len < 0x7F) at<uint8_t>(token, uint32_t(len++)) = ch;
    };
    auto next = [&] {
        c = at<uint8_t>(data, 1);
        data++;
    };
    auto digit = [](uint8_t ch) { return int8_t(ch) >= '0' && int8_t(ch) <= '9'; };
    auto end = [&] {
        if (len == 0x80) len = 0;
        at<uint8_t>(token, uint32_t(len)) = 0;
        at<uint32_t>(data_p, 0) = data;
        return done(token);
    };

    // a quoted string
    if (c == '"') {
        data++;
        for (;;) {
            c = at<uint8_t>(data, 0);
            data++;
            if (c == '\\' && at<uint8_t>(data, 0) == '"') {
                c = '"';
                data++;
            } else {
                if (c != '\\' && (c == '"' || c == 0)) {
                    at<uint8_t>(token, uint32_t(len)) = 0;
                    at<uint32_t>(data_p, 0) = data;
                    return done(token);
                }
                if (at<uint8_t>(data, 0) == '\n') at<uint32_t>(token, 0x80) += 1;
            }
            put(c);
        }
    }

    // anything up to white space
    ctx.edx = at<uint32_t>(token, 0x88);
    if (ctx.edx != 0) {
        do {
            put(c);
            next();
        } while (int8_t(c) > 0x20);
        return end();
    }

    bool number = digit(c);
    if (!number) {
        ctx.edx = at<uint32_t>(token, 0x90);
        bool punct;
        if (ctx.edx != 0 && c == '-') {
            setdl(at<uint8_t>(data, 1));
            number = digit(at<uint8_t>(data, 1));
            punct = !number;
        } else if (c == '.') {
            setdl(at<uint8_t>(data, 1));
            number = digit(at<uint8_t>(data, 1));
            punct = !number;
        } else {
            const int8_t s = int8_t(c);
            const bool name = (s >= 'a' && s <= 'z') || (s >= 'A' && s <= 'Z') || c == '_' || c == '/' || c == '\\';
            punct = !name;
            if (name) {
                // a name
                for (;;) {
                    put(c);
                    next();
                    const int8_t n = int8_t(c);
                    if ((n >= 'a' && n <= 'z') || (n >= 'A' && n <= 'Z') || c == '_' || digit(c) || c == '/' || c == '\\' ||
                        c == ':' || c == '.')
                        continue;
                    break;
                }
                return end();
            }
        }
        if (punct) {
            // the first punctuation string the text starts with
            for (uint32_t entry = kPunctuation; at<uint32_t>(entry, 0) != 0; entry += 4) {
                const uint32_t p = at<uint32_t>(entry, 0);
                int32_t plen = 0;
                while (at<uint8_t>(p, uint32_t(plen)) != 0) plen++;
                setdl(0);
                int32_t i = 0;
                if (plen > 0) {
                    do {
                        const uint8_t d = at<uint8_t>(data, uint32_t(i));
                        setdl(d);
                        if (d != at<uint8_t>(p, uint32_t(i))) break;
                        i++;
                    } while (i < plen);
                }
                if (i == plen) {
                    for (int32_t k = 0; k < plen; k++) at<uint8_t>(token, uint32_t(k)) = at<uint8_t>(p, uint32_t(k));
                    ctx.edx = uint32_t(plen);
                    at<uint8_t>(token, uint32_t(plen)) = 0;
                    at<uint32_t>(data_p, 0) = data + uint32_t(plen);
                    return done(token);
                }
            }
            // one character
            at<uint8_t>(token, 0) = at<uint8_t>(data, 0);
            at<uint8_t>(token, 1) = 0;
            at<uint32_t>(data_p, 0) = data + 1;
            return done(token);
        }
    }

    // a number
    do {
        put(c);
        next();
    } while (digit(c) || c == '.');
    if (c == 'e' || c == 'E') {
        put(c);
        next();
        if (c == '-' || c == '+') {
            put(c);
            next();
        }
        do {
            put(c);
            next();
        } while (digit(c));
    }
    return end();
}

// Info_ValueForKey: the value of key in an info string ("\\key\\value\\key\\value", keys compared by the
// game's Q_stricmpn) copied into the next of two static buffers (0x00927320, 0x400 bytes each, the one in use at
// 0x0098ad28), or "" when there is no such key; a string of 0x400 bytes or more is an error (Com_Error, ERR_DROP).
// The key is copied into its 0x2000-byte frame below the stack probe; ecx and edx as the game leaves them
uint32_t Info_ValueForKey(X86Context& ctx, uint32_t s, uint32_t key, uint32_t esp0) {
    constexpr uint32_t kEmpty = 0x0082DFEB, kValues = 0x00927320, kValueIndex = 0x0098AD28;
    // the stack probe (_chkstk of 0x2000 bytes): its saved ecx and return address, as it leaves them
    at<uint32_t>(esp0, -4) = 0x002B8F5A;
    at<uint32_t>(esp0, -8) = ctx.ecx;
    at<uint32_t>(esp0, -0x2004) = ctx.esi;
    const uint32_t frame = esp0 - 0x2004;  // esp after its push of esi
    const uint32_t keybuf = frame + 4;
    ctx.eax = 0x002B8F5A;
    if (s == 0 || key == 0) return kEmpty;
    uint32_t len = 0;
    while (at<uint8_t>(s, len) != 0) len++;
    ctx.edx = s + 1;
    if (len >= 0x400) {
        const uint32_t esp = ctx.esp;
        ctx.esp = frame;
        CallScratch(0x002938F0, {{&X86Context::esi, s}}, {1, 0x00833808});
        ctx.esp = esp;
    }
    uint32_t index = title_global<uint32_t>(kValueIndex) ^ 1;
    title_global<uint32_t>(kValueIndex) = index;
    uint32_t p = s;
    if (at<uint8_t>(p, 0) == 0x5C) p++;
    for (;;) {
        uint8_t c = at<uint8_t>(p, 0);
        ctx.edx = keybuf;
        while (c != 0x5C) {
            if (c == 0) {
                ctx.ecx = index;
                return kEmpty;
            }
            at<uint8_t>(ctx.edx, 0) = c;
            ctx.edx++;
            c = at<uint8_t>(p, 1);
            p++;
        }
        c = at<uint8_t>(p, 1);
        p++;
        uint32_t out = (index << 10) + kValues;
        at<uint8_t>(ctx.edx, 0) = 0;
        while (c != 0x5C && c != 0) {
            at<uint8_t>(out, 0) = c;
            c = at<uint8_t>(p, 1);
            out++;
            p++;
        }
        at<uint8_t>(out, 0) = 0;
        const uint32_t esp = ctx.esp;
        ctx.esp = frame;
        const uint32_t differ = CallScratch(0x000441C0, {{&X86Context::esi, p}}, {key, keybuf, 0x1869F});
        ctx.esp = esp;
        kernel::W32(frame - 0x10, 0x002B8FF6);
        if (differ == 0) return (title_global<uint32_t>(kValueIndex) << 10) + kValues;
        if (at<uint8_t>(p, 0) == 0) return kEmpty;
        index = title_global<uint32_t>(kValueIndex);
        p++;
    }
}

// NET_GetLoopPacket: the loopback queue of a socket (0x00928590, 0x93c bytes each: one message's data +0, its length
// +0x930, the read and sent counts +0x934, +0x938) read: the read count brought to at most one behind the sent one,
// and when a message is waiting its data copied into msg (data +4, size +0xc) and from set to a loopback address
// (type 2, the rest cleared). ecx and edx as the game leaves them
uint32_t NET_GetLoopPacket(X86Context& ctx, uint32_t sock, uint32_t msg, uint32_t esp0) {
    const uint32_t q = sock * 0x93C + 0x00928590;
    const int32_t send = at<int32_t>(q, 0x938);
    const uint32_t from = at<uint32_t>(esp0, 4);
    at<uint32_t>(esp0, -4) = ctx.ebp;
    at<uint32_t>(esp0, -8) = ctx.edi;
    if (Wrap(uint32_t(send) - at<uint32_t>(q, 0x934)) > 1) at<int32_t>(q, 0x934) = send - 1;
    const int32_t get = at<int32_t>(q, 0x934);
    if (!(get < send)) {
        ctx.ecx = uint32_t(send);
        ctx.edx = uint32_t(get);
        return 0;
    }
    at<int32_t>(q, 0x934) = get + 1;
    at<uint32_t>(esp0, -12) = ctx.esi;
    const uint32_t len = at<uint32_t>(q, 0x930);
    const uint32_t data = at<uint32_t>(msg, 4);
    for (uint32_t i = 0; i < (len >> 2); i++) at<uint32_t>(data, i * 4) = at<uint32_t>(q, i * 4);
    for (uint32_t i = len & ~3u; i < len; i++) at<uint8_t>(data, i) = at<uint8_t>(q, i);
    at<uint32_t>(msg, 0x0C) = at<uint32_t>(q, 0x930);
    for (uint32_t i = 0; i < 5; i++) at<uint32_t>(from, i * 4) = 0;
    at<uint32_t>(from, 0) = 2;
    ctx.ecx = 0;
    ctx.edx = from;
    return 1;
}

// Cvar_Update: a vmCvar (its handle +0, modification count +4, value text +0x10, the float and int values +8 and +0xc)
// brought up to date from its cvar (the 44-byte records at 0x00940a10): nothing when the count matches or the cvar
// has no string; an error for a handle past 0x009476f8 and for a value of more than 127 characters (Com_Error
// 0x002938f0), then the value copied (Q_strncpyz 0x001eed80, 127 at most, the last byte cleared) with the cvar's
// float and int values. eax, ecx and edx as the game leaves them
void Cvar_Update(X86Context& c, uint32_t vm) {
    c.eax = at<uint32_t>(vm, 0);
    if (c.eax >= title_global<uint32_t>(0x009476F8)) CallScratch(0x002938F0, {}, {1, 0x00837AD8});
    c.ecx = at<uint32_t>(vm, 4);
    const uint32_t cv = at<uint32_t>(vm, 0) * 0x2C + 0x00940A10;
    c.eax = at<uint32_t>(cv, 0x18);
    if (c.eax == c.ecx) return;
    c.ecx = at<uint32_t>(cv, 4);
    if (c.ecx == 0) return;
    at<uint32_t>(vm, 4) = c.eax;
    c.ecx = at<uint32_t>(cv, 4);
    uint32_t len = 0;
    while (at<uint8_t>(c.ecx, len) != 0) len++;
    if (len + 1 > 0x80) CallScratch(0x002938F0, {}, {1, 0x00837A98, c.ecx, len, 0x80});
    CallScratch(0x001EED80, {}, {vm + 0x10, at<uint32_t>(cv, 4), 0x7F});
    at<uint8_t>(vm, 0x8F) = 0;
    c.edx = at<uint32_t>(cv, 0x1C);
    at<uint32_t>(vm, 8) = c.edx;
    c.eax = at<uint32_t>(cv, 0x20);
    at<uint32_t>(vm, 0xC) = c.eax;
}

// Cvar_SetByVmIndex: the vmCvar's cvar set to value (Cvar_Set2 0x0029c030, forced) and the vmCvar updated
void Cvar_SetByVmIndex(X86Context& c, uint32_t vm, uint32_t value) {
    const uint32_t cv = at<uint32_t>(vm, 0) * 0x2C;
    c.ecx = cv;
    c.edx = at<uint32_t>(cv + 0x00940A10, 0);
    CallScratch(0x0029C030, {}, {c.edx, value, 1});
    Cvar_Update(c, vm);
}

// Cvar_SetValue: a cvar set (Cvar_Set2 0x0029c030, forced) to a number's text: "%i" (0x0082ded4) of its truncation
// when that is the same number, else "%f" (0x008325b4) of it as a double, through Com_sprintf into a 32-byte frame
// buffer; xmm0 the value and xmm1 its truncation, as the game leaves them for the calls
void Cvar_SetValue(X86Context& c, uint32_t name, float value) {
    GuestArray<uint32_t, 8> buf({});
    const int32_t i = sse_cvtt(value);
    for (int k = 0; k < 4; k++) c.xmm[0].u[k] = 0;
    c.xmm[0].f[0] = value;
    c.xmm[1].f[0] = float(i);
    if (float(i) == value) {
        CallScratch(0x002A9460,
                    {{&X86Context::edi, buf.addr()}, {&X86Context::esi, 0x20}, {&X86Context::ecx, uint32_t(i)}},
                    {0x0082DED4, uint32_t(i)});
    } else {
        const uint64_t d = std::bit_cast<uint64_t>(double(value));
        CallScratch(0x002A9460,
                    {{&X86Context::edi, buf.addr()}, {&X86Context::esi, 0x20}, {&X86Context::ecx, uint32_t(i)}},
                    {0x008325B4, uint32_t(d), uint32_t(d >> 32)});
    }
    CallScratch(0x0029C030, {}, {name, buf.addr(), 1});
}

// Info_RemoveKey and Info_RemoveKey_Big: the key and its value taken out of an info string ("\key\value..."; the rest
// moved down over them): an error (Com_Error, the format err) for a string of 1024 or more characters; nothing for a
// key holding a backslash, or a key not found. The keys are compared as the game's inline strcmp does
void Info_RemoveKey(uint32_t s, uint32_t key, uint32_t err) {
    if (StrLen(s) >= 0x400) CallScratch(0x002938F0, {}, {1, err});
    if (CallScratch(0x001EF5E0, {}, {key, 0x5C}) != 0) return;
    std::string pkey;
    for (;;) {
        const uint32_t start = s;
        if (at<uint8_t>(s, 0) == '\\') s++;
        pkey.clear();
        for (uint8_t ch = at<uint8_t>(s, 0); ch != '\\'; ch = at<uint8_t>(++s, 0)) {
            if (ch == 0) return;
            pkey += char(ch);
        }
        s++;
        while (at<uint8_t>(s, 0) != '\\' && at<uint8_t>(s, 0) != 0) s++;
        uint32_t i = 0;
        while (at<uint8_t>(key, i) == uint8_t(pkey.c_str()[i]) && at<uint8_t>(key, i) != 0) i++;
        if (at<uint8_t>(key, i) == uint8_t(pkey.c_str()[i])) {
            uint8_t ch;
            uint32_t d = start;
            do {
                ch = at<uint8_t>(s++, 0);
                at<uint8_t>(d++, 0) = ch;
            } while (ch != 0);
            return;
        }
        if (at<uint8_t>(s, 0) == 0) return;
    }
}

// Com_Filter: whether name matches the filter: "*" a run of anything up to the next literal part (found with
// Com_FilterFind 0x00293d20), "?" any one character, "[...]" one of a set of characters and ranges ("[[" a literal
// "["), others themselves; without casesensitive the characters are compared by the C library's toupper
// (0x001efd6d). The literal part after "*" is copied to a frame buffer as the game does
uint32_t Com_Filter(uint32_t filter, uint32_t name, uint32_t casesensitive) {
    auto upper = [](uint8_t ch) { return Wrap(CallScratch(0x001EFD6D, {}, {uint32_t(int32_t(int8_t(ch)))})); };
    auto same = [&](uint8_t a, uint8_t b) { return casesensitive ? a == b : upper(a) == upper(b); };
    while (at<uint8_t>(filter, 0) != 0) {
        const uint8_t f = at<uint8_t>(filter, 0);
        if (f == '*') {
            filter++;
            GuestArray<uint32_t, 0x40> buf({});
            uint32_t n = 0;
            for (uint8_t ch = at<uint8_t>(filter, 0); ch != 0 && ch != '*' && ch != '?'; ch = at<uint8_t>(++filter, 0))
                at<uint8_t>(buf.addr(), n++) = ch;
            at<uint8_t>(buf.addr(), n) = 0;
            if (n == 0) continue;
            const uint32_t found = CallScratch(0x00293D20, {}, {name, buf.addr(), casesensitive});
            if (found == 0) return 0;
            name = found + n;
            continue;
        }
        if (f == '?') {
            filter++, name++;
            continue;
        }
        if (f == '[') {
            filter++;
            if (at<uint8_t>(filter, 0) == '[') continue;
            bool found = false;
            while (!found) {
                const uint8_t ch = at<uint8_t>(filter, 0);
                if (ch == 0) return 0;
                if (ch == ']' && at<uint8_t>(filter, 1) != ']') return 0;
                const uint8_t hi = at<uint8_t>(filter, 2);
                if (at<uint8_t>(filter, 1) == '-' && hi != 0 && (hi != ']' || at<uint8_t>(filter, 3) == ']')) {
                    const uint8_t c = at<uint8_t>(name, 0);
                    if (casesensitive) {
                        found = int8_t(c) >= int8_t(ch) && int8_t(c) <= int8_t(hi);
                    } else {
                        const int32_t lo_u = upper(ch), c_u = upper(c);
                        if (c_u >= lo_u) {
                            const int32_t hi_u = upper(hi), c_u2 = upper(c);
                            found = c_u2 <= hi_u;
                        }
                    }
                    filter += 3;
                } else {
                    found = same(ch, at<uint8_t>(name, 0));
                    filter++;
                }
            }
            for (uint8_t ch = at<uint8_t>(filter, 0); ch != 0; ch = at<uint8_t>(++filter, 0))
                if (ch == ']' && at<uint8_t>(filter, 1) != ']') break;
            filter++, name++;
            continue;
        }
        if (!same(f, at<uint8_t>(name, 0))) return 0;
        filter++, name++;
    }
    return 1;
}


// ---- the command lists: commands added and removed, and the cvar commands' sets with a flag ----
namespace {

constexpr uint32_t kCmdFunctions = 0x00929B04;      // cmd_functions: the commands' list (next +0, name +4, function +8)
constexpr uint32_t kServerCommands = 0x009284E4;    // the server commands' list, the same records
constexpr uint32_t kZMalloc = 0x00042C10;
constexpr uint32_t kZFree = 0x000428D0;
constexpr uint32_t kServerCmdStub = 0x002AAAE0;     // the function a server command's console entry runs
constexpr uint32_t kCvarSetF = 0x0029E3D0;          // Cvar_Set_f
constexpr uint32_t kCvarFindVarDecomp = 0x00299710; // Cvar_FindVar(name)

// the game's inline strcmp, for equality only: 0 when equal, else -1 or 1 (the sbb pair)
uint32_t StrCmp(uint32_t a, uint32_t b) {
    for (;; a++, b++) {
        const uint8_t x = at<uint8_t>(a, 0), y = at<uint8_t>(b, 0);
        if (x != y) return x < y ? 0xFFFFFFFFu : 1u;
        if (x == 0) return 0;
    }
}

// a copy of a string in memory from the zone heaps (cleared first), CopyString's code as the game inlines it
uint32_t CopyString(uint32_t s) {
    const uint32_t size = StrLen(s) + 1;
    const uint32_t copy = CallScratch(kZMalloc, {}, {size});
    Com_Memset(copy, 0, size);
    for (uint32_t i = 0;; i++) {
        const uint8_t b = at<uint8_t>(s, i);
        at<uint8_t>(copy, i) = b;
        if (b == 0) break;
    }
    t_ctx->ecx = copy - s;
    return copy;
}

// a command record added at the head of a list (12 bytes, cleared) with a copy of its name and its function; unless
// a command of that name is in the list already (0 back then, else the function)
uint32_t Cmd_AddToList(uint32_t list, uint32_t name, uint32_t function) {
    for (uint32_t cmd = title_global<uint32_t>(list); cmd != 0; cmd = at<uint32_t>(cmd, 0)) {
        if (StrCmp(name, at<uint32_t>(cmd, 4)) == 0) return 0;
    }
    const uint32_t cmd = CallScratch(kZMalloc, {}, {12});
    Com_Memset(cmd, 0, 12);
    const uint32_t copy = CopyString(name);
    at<uint32_t>(cmd, 4) = copy;
    at<uint32_t>(cmd, 8) = function;
    at<uint32_t>(cmd, 0) = title_global<uint32_t>(list);
    title_global<uint32_t>(list) = cmd;
    return function;
}

// Cmd_AddCommand: a console command added to cmd_functions
uint32_t Cmd_AddCommand(uint32_t name, uint32_t function) { return Cmd_AddToList(kCmdFunctions, name, function); }

// Cmd_AddServerCommand: a server command: a console command of that name (which forwards it) and the server's own
uint32_t Cmd_AddServerCommand(uint32_t name, uint32_t function) {
    Cmd_AddCommand(name, kServerCmdStub);
    return Cmd_AddToList(kServerCommands, name, function);
}

// Cmd_RemoveCommand: the console command of a name taken out of cmd_functions and freed with its name
uint32_t Cmd_RemoveCommand(uint32_t name, uint32_t eax) {
    uint32_t back = kCmdFunctions;
    for (uint32_t cmd = title_global<uint32_t>(kCmdFunctions); cmd != 0; back = cmd, cmd = at<uint32_t>(cmd, 0)) {
        eax = StrCmp(name, at<uint32_t>(cmd, 4));
        if (eax != 0) continue;
        at<uint32_t>(back, 0) = at<uint32_t>(cmd, 0);
        eax = at<uint32_t>(cmd, 4);
        t_ctx->eax = eax;
        if (eax != 0) eax = CallScratch(kZFree, {}, {eax});
        t_ctx->eax = eax;
        return CallScratch(kZFree, {}, {cmd});
    }
    return eax;
}

// Cvar_SetA_f and Cvar_SetS_f: "seta/sets <name> <value>": Cvar_Set_f, then the cvar given a flag (archive 1, server
// info 4)
void Cvar_SetFlagged_f(uint32_t flag) {
    if (title_global<uint32_t>(kArgc) != 3) return;
    CallScratch(kCvarSetF, {}, {});
    t_ctx->eax = title_global<uint32_t>(kArgc) > 1 ? title_global<uint32_t>(kArgv + 4) : kEmptyString;
    t_ctx->eax = CallScratch(kCvarFindVarDecomp, {}, {t_ctx->eax});
    if (t_ctx->eax != 0) at<uint32_t>(t_ctx->eax, 0x10) |= flag;
}

}  // namespace

// FS_AddFileToList: a file name (esi) added to a list of up to 0xfff names unless one already matches it (Q_stricmpn
// 0x441c0, 99999 characters): a zeroed copy made with Z_Malloc (0x42c10) and memset (0x2971a0), the count plus one
// returned; the count as it was when full or found. ecx and edx as the game leaves them
uint32_t FS_AddFileToList(uint32_t name, uint32_t list, uint32_t count, uint32_t entry) {
    X86Context& c = *t_ctx;
    if (count == 0xFFF) return count;
    const uint32_t esp = c.esp;
    c.esp = entry - 8;
    for (int32_t i = 0; i < int32_t(count); i++) {
        const uint32_t other = at<uint32_t>(list, uint32_t(i) * 4);
        if (!name || !other) continue;
        if (!CallScratch(0x000441C0, {}, {name, other, 0x1869F})) {
            c.esp = esp;
            return count;
        }
    }
    uint32_t len = 0;
    while (at<uint8_t>(name, len)) len++;
    c.ecx &= ~0xFFu;  // the inline strlen's last byte
    c.edx = name + 1;
    c.esp = entry - 0xC;
    const uint32_t copy = CallScratch(0x00042C10, {}, {len + 1});
    c.esp = entry - 0x10;
    CallScratch(0x002971A0, {{&X86Context::ebx, copy}}, {copy, 0, len + 1});
    c.esp = esp;
    for (uint32_t i = 0; i <= len; i++) at<uint8_t>(copy, i) = at<uint8_t>(name, i);
    at<uint32_t>(list, count * 4) = copy;
    c.ecx = list;
    return count + 1;
}

}  // namespace decomp

// the name and the function on the stack
DECOMP_FUNC(002BA5C0) {
    ctx.eax = decomp::Cmd_AddCommand(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the name and the function on the stack
DECOMP_FUNC(002BA680) {
    ctx.eax = decomp::Cmd_AddServerCommand(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the name on the stack
DECOMP_FUNC(002B1DC0) {
    ctx.eax = decomp::Cmd_RemoveCommand(decomp::Arg(ctx, 0), ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0029FCE0) {
    decomp::Cvar_SetFlagged_f(1);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0029FD20) {
    decomp::Cvar_SetFlagged_f(4);
    decomp::ReturnCdecl(ctx);
}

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

// n in eax, s1 in ecx, s2 in edx
DECOMP_FUNC(002B0050) {
    ctx.eax = uint32_t(decomp::Q_stricmpn2(int32_t(ctx.eax), ctx.ecx, ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// size in eax, dest in edx, src on the stack
DECOMP_FUNC(002B00A0) {
    decomp::Q_strcat(ctx.edx, int32_t(ctx.eax), decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// path in eax, maxSize and extension on the stack
DECOMP_FUNC(002A98B0) {
    decomp::COM_DefaultExtension(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the first argument's number in eax
DECOMP_FUNC(002AAA10) {
    ctx.eax = decomp::Cmd_ArgsFrom(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// dest, value and count on the stack
DECOMP_FUNC(00293BE0) {
    using decomp::Arg;
    ctx.eax = decomp::Com_Memset32(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// dest, value and count on the stack
DECOMP_FUNC(002971A0) {
    using decomp::Arg;
    ctx.eax = decomp::Com_Memset(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the message in eax
DECOMP_FUNC(002AA5B0) {
    ctx.eax = decomp::MSG_ReadLong(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the message in eax, the value on the stack
DECOMP_FUNC(002AA6E0) {
    decomp::MSG_WriteLong(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// a in eax, b in edx
DECOMP_FUNC(002AA260) {
    ctx.eax = uint32_t(decomp::NET_CompareAdr(ctx.eax, ctx.edx));
    decomp::ReturnCdecl(ctx);
}
// the name in ecx, path and depth on the stack
DECOMP_FUNC(00295D90) {
    ctx.eax = decomp::FS_ReturnPath(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the kind of file in eax
DECOMP_FUNC(00295F30) {
    ctx.eax = uint32_t(decomp::FS_HandleForFile(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// s1 in eax, s2 in edx
DECOMP_FUNC(00297D10) {
    ctx.eax = uint32_t(decomp::FS_FilenameCompare(ctx.eax, ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// the name on the stack
DECOMP_FUNC(00299710) {
    ctx.eax = decomp::Cvar_FindVar(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the text in eax
DECOMP_FUNC(002AAB40) {
    ctx.eax = decomp::Cbuf_InsertText(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the value's low and high words on the stack
DECOMP_FUNC(002A9710) {
    ctx.eax = decomp::Long64Swap(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the value on the stack
DECOMP_FUNC(002A9780) {
    ctx.eax = decomp::LongSwap(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the value on the stack
DECOMP_FUNC(002A97C0) {
    ctx.eax = decomp::ShortSwap(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// n in eax, s1 in ecx, s2 in edx
DECOMP_FUNC(002A9570) {
    ctx.eax = uint32_t(decomp::Q_strncmp(int32_t(ctx.eax), ctx.ecx, ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// the path in eax
DECOMP_FUNC(002A8AE0) {
    ctx.eax = decomp::Com_DirName(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// out in eax, in in ecx
DECOMP_FUNC(00294190) {
    decomp::AxisCopy(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// out in eax, in in ecx
DECOMP_FUNC(00295020) {
    decomp::MatrixTranspose(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the name in eax
DECOMP_FUNC(0029AB20) {
    ctx.eax = decomp::FS_IsCfgMenuOrDatFile(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the vector in eax
DECOMP_FUNC(002B78B0) {
    ctx.eax = decomp::vtos(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the angles in eax, the axis on the stack (AnglesToAxisLeft2, the same code twice)
DECOMP_FUNC(002A45B0) {
    decomp::AnglesToAxisLeft(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the angles in eax, the axis on the stack
DECOMP_FUNC(002A4610) {
    decomp::AnglesToAxisLeft(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}


// the name and the value on the stack
DECOMP_FUNC(0029E6E0) {
    ctx.eax = decomp::Cvar_Set(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the buffer in edi, its size in esi
DECOMP_FUNC(002B1E50) {
    decomp::Cmd_ArgsBuffer(ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the buffer on the stack
DECOMP_FUNC(00297A30) {
    decomp::FS_FreeFile(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the message in eax
DECOMP_FUNC(002AA560) {
    decomp::MSG_ReadFloat(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the message in edi
DECOMP_FUNC(002AA4F0) {
    ctx.eax = decomp::MSG_ReadString(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the angle in xmm0
DECOMP_FUNC(00297470) {
    decomp::AngleNormalize180Quantized();
    decomp::ReturnCdecl(ctx);
}

// a in xmm0, b on the stack
DECOMP_FUNC(0029A020) {
    decomp::AngleDeltaQuantized(decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the range in xmm0 and xmm1
DECOMP_FUNC(00293E10) {
    decomp::Rand_StepSeed();
    decomp::ReturnCdecl(ctx);
}

// the vector in esi
DECOMP_FUNC(00297770) {
    decomp::VectorNormalize(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the vector in esi, out in edi
DECOMP_FUNC(002975C0) {
    decomp::VectorNormalize2(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the vector in esi
DECOMP_FUNC(00297700) {
    decomp::Vec2Normalize(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the byte in eax, out in ecx
DECOMP_FUNC(00295B40) {
    decomp::ByteToDir(int32_t(ctx.eax), ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the flag in edi
DECOMP_FUNC(00299630) {
    ctx.eax = decomp::Cvar_InfoString(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the flag in edi
DECOMP_FUNC(002995F0) {
    ctx.eax = decomp::Cvar_InfoString_Big(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the msec in ecx
DECOMP_FUNC(002937A0) {
    ctx.eax = decomp::Com_ModifyMsec(int32_t(ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

// the name on the stack
DECOMP_FUNC(002A9CF0) {
    ctx.eax = decomp::Com_BeginParseSession(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// Com_sprintf: vsnprintf (0x001efce2) of the format on the stack and the arguments after it into the buffer in edi of
// the size in esi, then the buffer's last byte made 0; returns what vsnprintf returns, ecx and edx as it leaves them.
// The call goes at the game's own esp: vsnprintf gets the address of the arguments in this function's frame
DECOMP_FUNC(002A9460) {
    const uint32_t r = decomp::CallScratch(0x001EFCE2, {}, {ctx.edi, ctx.esi, decomp::Arg(ctx, 0), ctx.esp + 8});
    decomp::at<uint8_t>(ctx.edi + ctx.esi, uint32_t(-1)) = 0;
    ctx.eax = r;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AAC40) {
    decomp::Cmd_Wait_f(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B0140) {
    decomp::Swap_Init(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}
// data_p in edi, whether line breaks are allowed in edx
DECOMP_FUNC(002A9A60) {
    ctx.eax = decomp::Com_ParseCommaToken(ctx, ctx.edi, ctx.edx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// data_p and allowLineBreaks on the stack
DECOMP_FUNC(002B0250) {
    using decomp::Arg;
    ctx.eax = decomp::COM_ParseExt(ctx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the string in ecx, the key in edi
DECOMP_FUNC(002B8F50) {
    ctx.eax = decomp::Info_ValueForKey(ctx, ctx.ecx, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}
// the socket in eax, msg in ebx, from on the stack
DECOMP_FUNC(002AA1C0) {
    ctx.eax = decomp::NET_GetLoopPacket(ctx, ctx.eax, ctx.ebx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// Cvar_Update: the vmCvar in ebx
DECOMP_FUNC(00296EC0) {
    decomp::Cvar_Update(ctx, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// Cvar_SetByVmIndex: the value text in eax, the vmCvar on the stack
DECOMP_FUNC(0029FE40) {
    decomp::Cvar_SetByVmIndex(ctx, decomp::Arg(ctx, 0), ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Cvar_SetValue: the name and the value on the stack
DECOMP_FUNC(0029FDD0) {
    decomp::Cvar_SetValue(ctx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// Info_RemoveKey: the string in eax, the key in ebx
DECOMP_FUNC(002A9240) {
    decomp::Info_RemoveKey(ctx.eax, ctx.ebx, 0x008337E0);
    decomp::ReturnCdecl(ctx);
}

// Info_RemoveKey_Big: the string in ecx, the key in ebx
DECOMP_FUNC(002A9140) {
    decomp::Info_RemoveKey(ctx.ecx, ctx.ebx, 0x008337B4);
    decomp::ReturnCdecl(ctx);
}

// Com_Filter: the filter in eax, the name and casesensitive on the stack
DECOMP_FUNC(00297280) {
    ctx.eax = decomp::Com_Filter(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the name in esi; the list and its count on the stack; the new count in eax
DECOMP_FUNC(0029A810) {
    ctx.eax = decomp::FS_AddFileToList(ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}
