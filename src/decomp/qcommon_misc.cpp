// The common engine's odds and ends: a block copy that touches its source first, a path built from the game folder,
// a base folder and a name, the command tokenizer, an info string's key set, a localized string's text, items taken
// out of an array, the floats' byte order helpers, the heap's summary taken and dropped, and a stream chunk that
// needs no loading, and a save header checked against the game's magic and version; also a big info string's key set.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <bit>

namespace decomp {
namespace {

constexpr uint32_t kComError = 0x002938F0;  // Com_Error(level, format, ...)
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

// the game's esp for calls made below a frame of the game's own size
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

constexpr uint32_t kStrchr = 0x001EF5E0;       // the C library's strchr
constexpr uint32_t kInfoRemoveKey = 0x002A9240;  // Info_RemoveKey(eax info, ebx key)
constexpr uint32_t kComSprintf = 0x002A9460;     // Com_sprintf(edi buffer, esi size; format, ...)
constexpr uint32_t kCmdArgc = 0x00934248;
constexpr uint32_t kCmdArgv = 0x0092DF90;        // 0x200 token pointers
constexpr uint32_t kCmdTokenized = 0x0092E9E8;   // the tokens' text

constexpr uint32_t kEmptyString = 0x0093FC30;

uint32_t StrLen(uint32_t s) {
    uint32_t n = 0;
    while (at<uint8_t>(s + n, 0)) n++;
    return n;
}

void CopyBytes(uint32_t dst, uint32_t src, uint32_t n) {
    for (uint32_t i = 0; i < n; i++) at<uint8_t>(dst + i, 0) = at<uint8_t>(src + i, 0);
}

}  // namespace

// Com_MemcpyPrefetch: n bytes from src to dst: the source's first 4 KiB touched a cache line at a time, then the
// 32-byte blocks copied from the last one down, then the rest (16, 8, 4, 2 and 1 bytes) forward, as the game's
// copy does it (so overlapping blocks come out as the game's do). eax, ecx and edx as the copy leaves them
void Com_MemcpyPrefetch(uint32_t dst, uint32_t src, int32_t n) {
    X86Context& ctx = *t_ctx;
    ctx.ecx = uint32_t(n);
    if (n == 0) return;
    uint32_t d = dst, s = src;
    uint32_t left = uint32_t(n);
    if (n >= 0x20) {
        for (int32_t off = int32_t((uint32_t(n) & ~31u) - 0x20); off >= 0; off -= 0x20) {
            for (uint32_t i = 0; i < 0x20; i += 8) {
                const uint32_t a = at<uint32_t>(s + uint32_t(off), i);
                const uint32_t b = at<uint32_t>(s + uint32_t(off), i + 4);
                at<uint32_t>(d + uint32_t(off), i) = a;
                at<uint32_t>(d + uint32_t(off), i + 4) = b;
                ctx.eax = a;
            }
        }
        s += uint32_t(n) & ~31u;
        d += uint32_t(n) & ~31u;
        left = uint32_t(n) & 31u;
        ctx.ecx = left;
        ctx.edx = d;
        if (!left) return;
    }
    ctx.edx = d;
    int32_t c = int32_t(left);
    if (c >= 0x10) {
        for (uint32_t i = 0; i < 0x10; i += 4) {
            ctx.eax = at<uint32_t>(s, i);
            at<uint32_t>(d, i) = ctx.eax;
        }
        c -= 0x10, s += 0x10, d += 0x10;
    }
    if (c >= 8) {
        ctx.eax = at<uint32_t>(s, 0);
        at<uint32_t>(d, 0) = ctx.eax;
        ctx.eax = at<uint32_t>(s, 4);
        c -= 8;
        at<uint32_t>(d, 4) = ctx.eax;
        s += 8, d += 8;
    }
    if (c >= 4) {
        ctx.eax = at<uint32_t>(s, 0);
        s += 4, c -= 4;
        at<uint32_t>(d, 0) = ctx.eax;
        d += 4;
    }
    if (c >= 2) {
        ctx.eax = (ctx.eax & 0xFFFF0000u) | at<uint16_t>(s, 0);
        at<uint16_t>(d, 0) = uint16_t(ctx.eax);
        if (c >= 3) {
            ctx.eax = (ctx.eax & ~0xFFu) | at<uint8_t>(s, 2);
            at<uint8_t>(d, 2) = uint8_t(ctx.eax);
        }
    } else if (c >= 1) {
        ctx.eax = (ctx.eax & ~0xFFu) | at<uint8_t>(s, 0);
        at<uint8_t>(d, 0) = uint8_t(ctx.eax);
    }
    ctx.ecx = uint32_t(c);
    ctx.edx = d;
}

// FS_BuildOSPath: game, base and qpath joined into out as "game/base/qpath" (a missing or empty base read as "", and
// then left out with its slash), every slash after game turned into a backslash. A path of 0x80 characters or more
// is an error (Com_Error 0, 0x008380a8), or with quiet an empty out. ecx comes back as qpath's length (the game keeps
// it in the slot it saved ecx in); eax and edx as the game leaves them
void FS_BuildOSPath(uint32_t base, uint32_t game, uint32_t qpath, uint32_t out, uint32_t quiet) {
    X86Context& ctx = *t_ctx;
    if (!base || !at<uint8_t>(base, 0)) base = kEmptyString;
    const uint32_t game_len = StrLen(game);
    const uint32_t base_len = StrLen(base);
    const uint32_t qpath_len = StrLen(qpath);
    if (int32_t(qpath_len + base_len + game_len + 2) >= 0x80) {
        if (quiet) {
            at<uint8_t>(out, 0) = 0;
            ctx.eax = base_len, ctx.ecx = qpath_len, ctx.edx = out;
            return;
        }
        Call(kComError, {0, 0x008380A8});
    }
    CopyBytes(out, game, game_len);
    const uint32_t slash = out + game_len;
    at<uint8_t>(slash, 0) = '/';
    CopyBytes(slash + 1, base, base_len);
    uint32_t len = base_len;
    if (base_len) {
        at<uint8_t>(out + base_len + game_len, 1) = '/';
    } else {
        len = 0xFFFFFFFFu;
    }
    CopyBytes(out + len + game_len + 2, qpath, qpath_len + 1);
    uint32_t p = slash;
    if (at<uint8_t>(p, 0)) {
        for (;;) {
            const uint8_t c = at<uint8_t>(p, 0);
            if (c == '/' || c == '\\') at<uint8_t>(p, 0) = '\\';
            const uint8_t next = at<uint8_t>(p, 1);
            p++;
            if (!next) break;
        }
    }
    ctx.eax = p, ctx.ecx = qpath_len, ctx.edx = slash;
}


// Cmd_TokenizeString: text split into the command's tokens (Q3's Cmd_TokenizeString2): the count at 0x00934248, the
// pointers at 0x0092df90 into the token text at 0x0092e9e8; at most limit - 1 tokens, the last one taking the rest
// of the line; white space is any character up to 0x20 as a signed char (so bytes from 0x80 too), "//" ends the
// text, "/* */" is skipped, a quoted token runs to the closing quote; at most 0x200 tokens. eax is left at the text
// where it stopped; ecx and edx keep their upper bytes and get the last character read, as the game's byte reads do
void Cmd_TokenizeString(uint32_t text, uint32_t limit) {
    X86Context& ctx = *t_ctx;
    uint32_t argc = 0;
    title_global<uint32_t>(kCmdArgc) = 0;
    uint8_t cl = uint8_t(ctx.ecx), dl = uint8_t(ctx.edx);
    struct Done {
        X86Context& c;
        uint32_t& t;
        uint8_t& cl;
        uint8_t& dl;
        ~Done() {
            c.eax = t;
            c.ecx = (c.ecx & ~0xFFu) | cl;
            c.edx = (c.edx & ~0xFFu) | dl;
        }
    } done{ctx, text, cl, dl};
    if (!text) return;
    uint32_t out = kCmdTokenized;
    auto ch = [&](uint32_t off) { return at<uint8_t>(text + off, 0); };
    auto space = [](uint8_t c) { return int8_t(c) <= 0x20; };
    auto add_token = [&]() {
        title_global<uint32_t>(kCmdArgv + argc * 4) = out;
        argc++;
        title_global<uint32_t>(kCmdArgc) = argc;
    };
    for (;;) {
        if (--limit == 0) {
            // the rest of the line as the last token
            if (!ch(0)) return;
            add_token();
            cl = ch(0);
            while (cl) {
                at<uint8_t>(out++, 0) = cl;
                cl = ch(1);
                text++;
            }
            at<uint8_t>(out, 0) = 0;
            return;
        }
        // white space and comments
        for (;;) {
            cl = ch(0);
            if (!cl) return;
            while (space(cl)) {
                cl = ch(1);
                text++;
                if (!cl) return;
            }
            cl = ch(0);
            if (cl == '/') {
                dl = ch(1);
                if (dl == '/') return;
                if (dl == '*') {
                    for (;;) {
                        if (cl == '*' && ch(1) == '/') break;
                        cl = ch(1);
                        text++;
                        if (!cl) return;
                    }
                    text += 2;
                    continue;
                }
            }
            break;
        }
        add_token();
        if (cl == '"') {
            cl = ch(1);
            text++;
            while (cl && cl != '"') {
                at<uint8_t>(out++, 0) = cl;
                cl = ch(1);
                text++;
            }
            at<uint8_t>(out, 0) = 0;
            cl = ch(0);
            out++;
            if (!cl) return;
            text++;
        } else {
            cl = ch(0);
            if (!space(cl)) {
                for (;;) {
                    if (cl == '"') break;
                    if (cl == '/') {
                        dl = ch(1);
                        if (dl == '/' || dl == '*') break;
                    }
                    at<uint8_t>(out++, 0) = cl;
                    cl = ch(1);
                    text++;
                    if (space(cl)) break;
                }
            }
            at<uint8_t>(out, 0) = 0;
            out++;
        }
        cl = ch(0);
        if (!cl) return;
        if (space(cl)) text++;
        if (argc == 0x200) return;
    }
}

// Info_SetValueForKey: key set to value in an info string: the value copied without backslashes, semicolons and
// quotes (from at most its first 0x3ff characters) into the game's frame, an error (Com_Error 1) for a key with one of
// them, the key's old pair removed (Info_RemoveKey), and with a value left "\\key\\value" (0x00833714) made by
// Com_sprintf in the frame and appended, with no check of the info string's room. eax, ecx and edx as the game
// leaves them; the frame's two buffers at the game's places from the entry esp
void Info_SetValueForKey(uint32_t value, uint32_t key, uint32_t info, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t clean = entry - 0x800, pair = entry - 0x400;
    GameEsp esp(entry - 0x810);
    const uint32_t keep_edi = ctx.edi;
    uint32_t n = 0;
    for (uint32_t i = 0; i < 0x3FF; i++) {
        const uint8_t c = at<uint8_t>(value + i, 0);
        if (!c) break;
        if (c == '\\' || c == ';' || c == '"') continue;
        at<uint8_t>(clean + n++, 0) = c;
    }
    at<uint8_t>(clean + n, 0) = 0;
    const RegArg game_regs[] = {{&X86Context::ebx, key}, {&X86Context::ebp, info}, {&X86Context::esi, value},
                                {&X86Context::edi, keep_edi}};
    auto strchr_ = [&](uint32_t c) {
        return CallScratch(kStrchr, {game_regs[0], game_regs[1], game_regs[2], game_regs[3]}, {key, c});
    };
    if (strchr_('\\')) CallScratch(kComError, {game_regs[0], game_regs[1], game_regs[2]}, {1, 0x00833784, key, value});
    if (strchr_(';')) CallScratch(kComError, {game_regs[0], game_regs[1], game_regs[2]}, {1, 0x0083374C, key, value});
    if (strchr_('"')) CallScratch(kComError, {game_regs[0], game_regs[1], game_regs[2]}, {1, 0x0083371C, key, value});
    CallScratch(kInfoRemoveKey, {{&X86Context::eax, info}, game_regs[0], game_regs[1], game_regs[2]}, {});
    const uint8_t first = at<uint8_t>(clean, 0);
    ctx.eax = (ctx.eax & ~0xFFu) | first;
    if (!first) return;
    CallScratch(kComSprintf, {{&X86Context::esi, 0x400}, {&X86Context::edi, pair}, game_regs[0], game_regs[1]},
                {0x00833714, key, clean});
    const uint32_t size = StrLen(pair) + 1;
    const uint32_t end = info + StrLen(info);
    CopyBytes(end, pair, size);
    ctx.eax = size, ctx.ecx = 0, ctx.edx = pair;
}

// DynArray_Erase12: the 12-byte items [first, last) taken out of an array (data +0, count +8): the items after them
// moved down and the count lowered by one for each item between the moved end and the old end. eax, ecx and edx as
// the game leaves them
void DynArray_Erase12(uint32_t first, uint32_t array, uint32_t last) {
    X86Context& ctx = *t_ctx;
    const uint32_t data = at<uint32_t>(array, 0);
    const uint32_t end = data + at<uint32_t>(array, 8) * 12;
    if (first == end) {
        ctx.eax = first, ctx.ecx = at<uint32_t>(array, 8) * 3, ctx.edx = data;
        return;
    }
    uint32_t dst = first;
    for (uint32_t src = last; src != end; src += 12, dst += 12)
        for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(dst, i) = at<uint32_t>(src, i);
    ctx.eax = dst, ctx.ecx = end, ctx.edx = end;
    if (dst == end) return;
    uint32_t count = at<uint32_t>(array, 8);
    do {
        dst += 12;
        count--;
    } while (dst != end);
    at<uint32_t>(array, 8) = count;
    ctx.eax = dst, ctx.edx = count;
}

// Loc_TranslateString: a localized string's text copied into out: with the translate cvar (0x00929b4c, its integer
// +0x20) set and a name of two characters or more, the string table's text (0x0029d5f0, the name in esi), else the
// name itself; with no text found, a warning (Com_Error 7, 0x008333d4) when the two missing-string cvars (0x0093f804,
// 0x00927b2c) are set and mode is not 1, and the name marked (va 0x00835264) or as it is (va "%s"); mode 1 then
// answers 0 without copying. 1 when copied. ecx and edx as the game leaves them
uint32_t Loc_TranslateString(uint32_t name, uint32_t mode, uint32_t out, uint32_t what) {
    X86Context& ctx = *t_ctx;
    uint32_t text = name;
    const uint32_t cvar = title_global<uint32_t>(0x00929B4C);
    if (cvar) {
        ctx.ecx = at<uint32_t>(cvar, 0x20);
        if (ctx.ecx && at<uint8_t>(name, 0) && at<uint8_t>(name, 1))
            text = CallScratch(0x0029D5F0, {{&X86Context::eax, (cvar & ~0xFFu) | at<uint8_t>(name, 1)},
                                            {&X86Context::esi, name}, {&X86Context::edi, mode}},
                               {});
    }
    if (!text) {
        const uint32_t missing = title_global<uint32_t>(0x0093F804);
        uint32_t format = 0x0082DDD4;  // "%s"
        if (missing && (ctx.ecx = at<uint32_t>(missing, 0x20)) != 0) {
            const uint32_t warn = title_global<uint32_t>(0x00927B2C);
            if (warn && (ctx.ecx = at<uint32_t>(warn, 0x20)) != 0 && mode != 1)
                CallScratch(kComError, {{&X86Context::esi, name}, {&X86Context::edi, mode}}, {7, 0x008333D4, what, name});
            format = 0x00835264;
        }
        text = CallScratch(0x002A93D0, {{&X86Context::esi, name}, {&X86Context::edi, mode}}, {format, name});
        if (mode == 1) return 0;
    }
    ctx.edx = out - text;
    uint8_t c;
    do {
        c = at<uint8_t>(text, 0);
        at<uint8_t>(text + ctx.edx, 0) = c;
        text++;
    } while (c);
    ctx.ecx &= ~0xFFu;
    return 1;
}

// Save_CheckVersion: whether a save's header (edi) is this game's: its first 0x19 characters against the magic
// (0x0082ab00 when 0x0095e7f8 is set, else 0x0082aaf8; the C library's strncmp, called with the game's registers),
// then its version (+0x3c0) against the game's (0x000d0c80); al 1 when both match. eax, ecx and edx as the game's
// compares leave them
uint32_t Save_CheckVersion(uint32_t header) {
    X86Context& ctx = *t_ctx;
    const uint32_t magic = title_global<uint8_t>(0x0095E7F8) ? 0x0082AB00 : 0x0082AAF8;
    const RegArg regs[] = {{&X86Context::edi, header}};
    if (CallScratch(0x001EEAF0, {regs[0]}, {header, magic, 0x19})) return ctx.eax & ~0xFFu;
    const uint32_t version = CallScratch(0x000D0C80, {regs[0]}, {});
    uint32_t p = header + 0x3C0, q = version;
    uint32_t result = 0;
    for (;;) {
        uint8_t a = at<uint8_t>(p, 0), b = at<uint8_t>(q, 0);
        ctx.edx = (ctx.edx & ~0xFFu) | a;
        ctx.ecx = p;
        if (a != b) {
            result = a < b ? 0xFFFFFFFFu : 1u;
            break;
        }
        if (!a) break;
        a = at<uint8_t>(p, 1), b = at<uint8_t>(q, 1);
        ctx.edx = (ctx.edx & ~0xFFu) | a;
        if (a != b) {
            result = a < b ? 0xFFFFFFFFu : 1u;
            break;
        }
        p += 2, q += 2;
        ctx.ecx = p;
        if (!a) break;
    }
    return result ? (result & ~0xFFu) : 1u;
}

// FloatSwap: the float on the stack with its bytes reversed, loaded on the x87 stack; the game writes the reversed
// bytes over the argument and leaves the float's bits in eax and ecx and the float in xmm0
float FloatSwap(uint32_t arg_addr) {
    X86Context& ctx = *t_ctx;
    const uint32_t v = at<uint32_t>(arg_addr, 0);
    const uint32_t swapped = __builtin_bswap32(v);
    at<uint32_t>(arg_addr, 0) = swapped;
    ctx.eax = v, ctx.ecx = v;
    ctx.xmm[0].u[0] = v, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    return std::bit_cast<float>(swapped);
}


// Info_SetValueForKey_Big: the same for a big info string (0x400 bytes): an error (Com_Error 1, 0x008336e8) for an
// info string already that long, the old pair removed by Info_RemoveKey_Big (0x2a9140, the string in ecx), and an
// error (0x008336a0) when the new pair would not fit; the pair appended all the same. eax, ecx and edx as the game
// leaves them; the frame's two buffers at the game's places from the entry esp
void Info_SetValueForKey_Big(uint32_t key, uint32_t info, uint32_t value, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t clean = entry - 0x800, pair = entry - 0x400;
    GameEsp esp(entry - 0x80C);
    const RegArg game_regs[] = {{&X86Context::ebx, key}, {&X86Context::ebp, info}, {&X86Context::esi, value}};
    if (StrLen(info) >= 0x400) CallScratch(kComError, {game_regs[0], game_regs[1]}, {1, 0x008336E8});
    uint32_t n = 0;
    for (uint32_t i = 0; i < 0x3FF; i++) {
        const uint8_t c = at<uint8_t>(value + i, 0);
        if (!c) break;
        if (c == '\\' || c == ';' || c == '"') continue;
        at<uint8_t>(clean + n++, 0) = c;
    }
    at<uint8_t>(clean + n, 0) = 0;
    auto strchr_ = [&](uint32_t c) { return CallScratch(kStrchr, {game_regs[0], game_regs[1], game_regs[2]}, {key, c}); };
    if (strchr_('\\')) CallScratch(kComError, {game_regs[0], game_regs[1], game_regs[2]}, {1, 0x00833784, key, value});
    if (strchr_(';')) CallScratch(kComError, {game_regs[0], game_regs[1], game_regs[2]}, {1, 0x0083374C, key, value});
    if (strchr_('"')) CallScratch(kComError, {game_regs[0], game_regs[1], game_regs[2]}, {1, 0x0083371C, key, value});
    CallScratch(0x002A9140, {{&X86Context::ecx, info}, game_regs[0], game_regs[1], game_regs[2]}, {});
    const uint8_t first = at<uint8_t>(clean, 0);
    ctx.eax = (ctx.eax & ~0xFFu) | first;
    if (!first) return;
    const uint32_t keep_edi = ctx.edi;
    at<uint32_t>(entry, -0x810) = keep_edi;
    t_ctx->esp = entry - 0x810;
    CallScratch(kComSprintf, {{&X86Context::esi, 0x400}, {&X86Context::edi, pair}, game_regs[0], game_regs[1]},
                {0x00833714, key, clean});
    ctx.eax = StrLen(pair) + StrLen(info);
    if (ctx.eax > 0x400)
        CallScratch(kComError, {{&X86Context::esi, info + 1}, {&X86Context::edi, pair}, game_regs[0], game_regs[1]},
                    {1, 0x008336A0, key, value, info});
    const uint32_t size = StrLen(pair) + 1;
    const uint32_t end = info + StrLen(info);
    CopyBytes(end, pair, size);
    ctx.eax = size, ctx.ecx = 0, ctx.edx = pair;
}

}  // namespace decomp

// the header in edi; the answer in al
DECOMP_FUNC(0030C240) {
    ctx.eax = decomp::Save_CheckVersion(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// Heap_MallInfo: the heap's allocation summary taken (Heap_GetMallInfo 0x00043020) into the game's frame and dropped;
// eax, ecx and edx as that call leaves them
DECOMP_FUNC(00043150) {
    const uint32_t info = ctx.esp - 0x28;
    const uint32_t entry = ctx.esp;
    {
        decomp::GameEsp esp(info);
        decomp::CallScratch(0x00043020, {{&X86Context::eax, info}}, {info});
    }
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadSpace: a zone's space chunk needs no loading: it does nothing
DECOMP_FUNC(0028BEA0) {
    decomp::ReturnCdecl(ctx);
}

// dst, src and the count on the stack
DECOMP_FUNC(00293AB0) {
    decomp::Com_MemcpyPrefetch(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), int32_t(decomp::Arg(ctx, 2)));
    decomp::ReturnCdecl(ctx);
}

// base in eax, game in ecx; qpath, out and the quiet flag on the stack
DECOMP_FUNC(00297EF0) {
    using decomp::Arg;
    decomp::FS_BuildOSPath(ctx.eax, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the text in eax, the token limit on the stack
DECOMP_FUNC(002AA8B0) {
    decomp::Cmd_TokenizeString(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the value in eax, the key in ecx, the info string on the stack
DECOMP_FUNC(002AFF40) {
    decomp::Info_SetValueForKey(ctx.eax, ctx.ecx, decomp::Arg(ctx, 0), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// FloatNoSwap: the float on the stack, as it is, loaded on the x87 stack
DECOMP_FUNC(002A96B0) {
    x87_push(ctx, double(decomp::ArgF(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// the float on the stack; the answer on the x87 stack
DECOMP_FUNC(002A96C0) {
    x87_push(ctx, double(decomp::FloatSwap(ctx.esp + 4)));
    decomp::ReturnCdecl(ctx);
}

// first in eax; the array and last on the stack, removed on return
DECOMP_FUNC(0001EFD0) {
    decomp::DynArray_Erase12(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// the name in eax, the mode in edi; out and the warning's subject on the stack; the answer in eax
DECOMP_FUNC(002CA7E0) {
    ctx.eax = decomp::Loc_TranslateString(ctx.eax, ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the key in eax; the info string and the value on the stack
DECOMP_FUNC(002AFDB0) {
    decomp::Info_SetValueForKey_Big(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}
