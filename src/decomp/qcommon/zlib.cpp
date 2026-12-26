// qcommon / zlib: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"

// ---- from qcommon_glue.cpp ----
// Small engine-core functions that hand their work on: three of the stream's zone loaders (anim trees, dcg, the
// world's collision tree), an allocation from a zone's memory context or the
// heap, a memory context scope entered, the stream memory's slots checked and its table freed, printf into the
// game's fixed strings, a block prefetched, the search path's pack list freed, the skill's cvars from a profile, and
// zlib's init wrappers and its allocator.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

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

// CallScratch with its arguments pushed from esp, the game's own stack position at that call
uint32_t CallAt(uint32_t esp, uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    c.esp = esp;
    const uint32_t r = CallScratch(fn, regs, args);
    c.esp = saved;
    return r;
}
constexpr uint32_t kMalloc = 0x001F0D14;              // the C library's malloc
constexpr uint32_t kInflateInit2 = 0x00057F00;        // inflateInit2_(strm, windowBits, version, stream_size)
constexpr uint32_t kDeflateInit2 = 0x00059DF0;        // deflateInit2_(strm, level, method, windowBits, memLevel, ...)
}  // namespace
}  // namespace

using decomp::Arg;

// inflateInit_: (strm, version, stream_size): inflateInit2_ with a 15-bit window
DECOMP_FUNC(00058000) {
    const uint32_t strm = Arg(ctx, 0), version = Arg(ctx, 1), size = Arg(ctx, 2);
    decomp::CallAt(ctx.esp, decomp::kInflateInit2,
                   {{&X86Context::eax, size}, {&X86Context::ecx, version}, {&X86Context::edx, strm}},
                   {strm, 0x0F, version, size});
    decomp::ReturnCdecl(ctx);
}

// ---- from zlib.cpp ----
// The game's copy of zlib (deflate's bit output and block helpers, inflate's fixed tables, the CRC), decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The deflate helpers here take their arguments in registers (the game's link-time code generation) and their callers
// keep using eax (the deflate state) and sometimes ecx and edx after the call, so each one hands back those registers
// as the game's code leaves them.
//
// The deflate state (zlib's deflate_state): +0x08 pending_buf, +0x14 pending, +0x1C data_type (a byte),
// +0x8C dyn_ltree, +0x980 dyn_dtree, +0xA74 bl_tree (4-byte entries, the frequency or code in the first word),
// +0x1698 last_lit, +0x16A0 opt_len, +0x16A4 static_len, +0x16A8 matches, +0x16AC last_eob_len,
// +0x16B0 bi_buf (16 bits), +0x16B4 bi_valid.
namespace decomp {
namespace {

constexpr uint32_t kCrcTable = 0x007BAE58;  // crc_table[256]

// a byte onto the pending output: pending_buf[pending++] = c
void put_byte(uint32_t s, uint8_t c) {
    const uint32_t pending = at<uint32_t>(s, 0x14);
    at<uint8_t>(at<uint32_t>(s, 0x08), pending) = c;
    at<uint32_t>(s, 0x14) += 1;
}

// the registers a register-argument helper leaves for its caller
struct Scratch {
    uint32_t eax, ecx, edx;
};


// a copy the way the game's rep movsd then rep movsb does it: n / 4 words, then n % 4 bytes, forwards
void CopyWordsThenBytes(uint32_t dst, uint32_t src, uint32_t n) {
    uint32_t i = 0;
    for (; i + 4 <= (n & ~3u); i += 4) at<uint32_t>(dst, i) = at<uint32_t>(src, i);
    for (; i < n; i++) at<uint8_t>(dst, i) = at<uint8_t>(src, i);
}

}  // namespace

// zlib's putShortMSB: the 16-bit value b onto the pending output, high byte first. ecx: the new pending count, edx:
// the count after the first byte
Scratch putShortMSB(uint32_t s, uint32_t b) {
    put_byte(s, uint8_t(b >> 8));
    const uint32_t edx = at<uint32_t>(s, 0x14);
    put_byte(s, uint8_t(b));
    return {s, at<uint32_t>(s, 0x14), edx};
}

// zlib's bi_flush: whole bytes of the bit buffer onto the pending output (two at 16 bits, one at 8 or more)
Scratch bi_flush(uint32_t s, uint32_t edx_in) {
    const int32_t valid = at<int32_t>(s, 0x16B4);
    if (valid == 16) {
        put_byte(s, at<uint8_t>(s, 0x16B0));
        put_byte(s, at<uint8_t>(s, 0x16B1));
        at<uint16_t>(s, 0x16B0) = 0;
        at<int32_t>(s, 0x16B4) = 0;
        return {s, 0, at<uint32_t>(s, 0x08)};
    }
    if (valid >= 8) {
        put_byte(s, at<uint8_t>(s, 0x16B0));
        at<uint16_t>(s, 0x16B0) = at<uint8_t>(s, 0x16B1);
        const uint32_t left = uint32_t(at<int32_t>(s, 0x16B4)) - 8;
        at<uint32_t>(s, 0x16B4) = left;
        return {s, left, at<uint32_t>(s, 0x14)};
    }
    return {s, uint32_t(valid), edx_in};
}

// zlib's bi_windup: every bit left in the bit buffer onto the pending output (a partial byte padded), the buffer emptied
Scratch bi_windup(uint32_t s) {
    const int32_t valid = at<int32_t>(s, 0x16B4);
    uint32_t edx = uint32_t(valid);
    if (valid > 8) {
        put_byte(s, at<uint8_t>(s, 0x16B0));
        put_byte(s, at<uint8_t>(s, 0x16B1));
        edx = at<uint32_t>(s, 0x08);
    } else if (valid > 0) {
        put_byte(s, at<uint8_t>(s, 0x16B0));
        edx = at<uint32_t>(s, 0x08);
    }
    at<uint16_t>(s, 0x16B0) = 0;
    at<int32_t>(s, 0x16B4) = 0;
    return {s, 0, edx};
}

// zlib's init_block: the dynamic trees' frequencies cleared (the end-of-block code's set to 1) and the block's counts
// zeroed. eax: the end of the bit length tree's frequencies
Scratch init_block(uint32_t s) {
    for (uint32_t n = 0; n < 0x11E; n++) at<uint16_t>(s, 0x8C + n * 4) = 0;  // dyn_ltree
    for (uint32_t n = 0; n < 0x1E; n++) at<uint16_t>(s, 0x980 + n * 4) = 0;  // dyn_dtree
    for (uint32_t n = 0; n < 0x13; n++) at<uint16_t>(s, 0xA74 + n * 4) = 0;  // bl_tree
    at<uint32_t>(s, 0x16A4) = 0;
    at<uint32_t>(s, 0x16A0) = 0;
    at<uint32_t>(s, 0x16A8) = 0;
    at<uint32_t>(s, 0x1698) = 0;
    at<uint16_t>(s, 0x48C) = 1;  // dyn_ltree[END_BLOCK].Freq
    return {s + 0xA74 + 0x13 * 4, 0, s};
}

// zlib's _tr_init: the tree descriptors pointed at the dynamic trees and the static descriptors (0x008A0C3C, ...50,
// ...64), the bit buffer emptied, then the first block started
uint32_t _tr_init(uint32_t s) {
    at<uint32_t>(s, 0xB10) = s + 0x8C;  // l_desc.dyn_tree
    at<uint32_t>(s, 0xB28) = s + 0xA74;  // bl_desc.dyn_tree
    at<uint32_t>(s, 0xB18) = 0x008A0C3C;
    at<uint32_t>(s, 0xB1C) = s + 0x980;  // d_desc.dyn_tree
    at<uint32_t>(s, 0xB24) = 0x008A0C50;
    at<uint32_t>(s, 0xB30) = 0x008A0C64;
    at<uint16_t>(s, 0x16B0) = 0;
    at<uint32_t>(s, 0x16B4) = 0;
    at<uint32_t>(s, 0x16AC) = 8;  // last_eob_len
    return init_block(s).eax;
}

// zlib's set_data_type: binary when the control and high bytes (0..6, 128..255) outnumber a quarter of the text bytes
// (7..127), text otherwise. eax: the high bytes' sum with the answer in its low byte; edx: past the last frequency read
Scratch set_data_type(uint32_t s) {
    uint32_t bin = 0;
    for (uint32_t n = 0; n < 7; n++) bin += at<uint16_t>(s, 0x8C + n * 4);
    uint32_t ascii = 0;
    for (uint32_t n = 7; n < 128; n++) ascii += at<uint16_t>(s, 0x8C + n * 4);
    for (uint32_t n = 128; n < 256; n++) bin += at<uint16_t>(s, 0x8C + n * 4);
    const uint8_t type = (ascii >> 2) < bin ? 0 : 1;  // Z_BINARY : Z_ASCII
    at<uint8_t>(s, 0x1C) = type;
    return {(bin & ~0xFFu) | type, s, s + 0x8C + 256 * 4};
}

// zlib's gen_codes: each code of the tree (tree[n].Len its length) from the counts of each length. The next codes
// (16 words) are kept where the game keeps them, in its own frame below the return address (esp, at entry)
Scratch gen_codes(uint32_t tree, int32_t max_code, uint32_t bl_count, uint32_t esp) {
    const uint32_t next_code = esp - 0x20;
    uint32_t code = 0;
    for (uint32_t bits = 1; bits <= 15; bits++) {
        code = uint32_t(uint16_t(at<uint16_t>(bl_count, (bits - 1) * 2) + uint16_t(code))) << 1;
        at<uint16_t>(next_code, bits * 2) = uint16_t(code);
    }
    Scratch r = {16, code, bl_count - (esp - 0x1E)};
    if (max_code < 0) return r;
    for (int32_t n = 0; n <= max_code; n++) {
        const uint32_t len = at<uint16_t>(tree, uint32_t(n) * 4 + 2);
        r.edx = len;
        if (len == 0) continue;
        uint32_t c = at<uint16_t>(next_code, len * 2);
        at<uint16_t>(next_code, len * 2) = uint16_t(c + 1);
        uint32_t res = 0;  // bi_reverse(c, len)
        for (uint32_t i = len; i > 0; i--) {
            res |= c & 1;
            c >>= 1;
            res <<= 1;
        }
        res >>= 1;
        at<uint16_t>(tree, uint32_t(n) * 4) = uint16_t(res);
        r.eax = res, r.ecx = c, r.edx = 0;
    }
    return r;
}

// zlib's crc32: the CRC-32 of len bytes at buf continued from crc; 0 without a buffer
uint32_t crc32(uint32_t crc, uint32_t buf, uint32_t len) {
    if (buf == 0) return 0;
    crc = ~crc;
    for (; len != 0; len--, buf++)
        crc = title_global<uint32_t>(kCrcTable + ((at<uint8_t>(buf, 0) ^ crc) & 0xFF) * 4) ^ (crc >> 8);
    return ~crc;
}

// zlib's inflate_trees_fixed: the fixed literal and distance tables (9 and 5 bits, 0x008A0C80 and 0x008A1C80)
uint32_t inflate_trees_fixed(uint32_t bl, uint32_t bd, uint32_t tl, uint32_t td) {
    title_global<uint32_t>(bl) = title_global<uint32_t>(0x008A0C78);
    title_global<uint32_t>(bd) = title_global<uint32_t>(0x008A0C7C);
    title_global<uint32_t>(tl) = 0x008A0C80;
    title_global<uint32_t>(td) = 0x008A1C80;
    return 0;
}

// zlib's flush_pending: as much of the pending output as fits copied to next_out (the game's rep movsd, then the
// odd bytes), the stream's counts moved on; pending_out back to the buffer's start once all is out. eax: the deflate
// state (the stream without anything to copy), ecx: the pending count left (or the buffer's start once empty, or
// avail_out), edx: the bytes copied. The stream (z_stream): +0x0C next_out, +0x10 avail_out, +0x14 total_out, +0x1C
// state; the state: +0x10 pending_out
Scratch flush_pending(uint32_t strm) {
    const uint32_t avail = at<uint32_t>(strm, 0x10);
    uint32_t len = at<uint32_t>(at<uint32_t>(strm, 0x1C), 0x14);
    if (len > avail) len = avail;
    if (len == 0) return {strm, avail, 0};
    const uint32_t src = at<uint32_t>(at<uint32_t>(strm, 0x1C), 0x10);
    const uint32_t dst = at<uint32_t>(strm, 0x0C);
    for (uint32_t i = 0; i < (len >> 2); i++) at<uint32_t>(dst, i * 4) = at<uint32_t>(src, i * 4);
    for (uint32_t i = len & ~3u; i < len; i++) at<uint8_t>(dst, i) = at<uint8_t>(src, i);
    const uint32_t next_out = at<uint32_t>(strm, 0x0C);
    const uint32_t state0 = at<uint32_t>(strm, 0x1C);
    at<uint32_t>(strm, 0x0C) = next_out + len;
    at<uint32_t>(state0, 0x10) += len;
    const uint32_t total = at<uint32_t>(strm, 0x14);
    const uint32_t out = at<uint32_t>(strm, 0x10);
    const uint32_t state = at<uint32_t>(strm, 0x1C);
    at<uint32_t>(strm, 0x14) = total + len;
    at<uint32_t>(strm, 0x10) = out - len;
    at<uint32_t>(state, 0x14) -= len;
    const uint32_t s = at<uint32_t>(strm, 0x1C);
    uint32_t ecx = at<uint32_t>(s, 0x14);
    if (ecx == 0) {
        ecx = at<uint32_t>(s, 0x08);
        at<uint32_t>(s, 0x10) = ecx;  // pending_out = pending_buf
    }
    return {s, ecx, len};
}

// zlib's lm_init: the window size set, the hash heads cleared, the match parameters taken from the configuration
// table for the level (0x007bb290, 12 bytes each: good_length, max_lazy, nice_length, max_chain) and the match state
// reset. The state: +0x24 w_size, +0x34 window_size, +0x3C head, +0x40 ins_h, +0x44 hash_size, +0x54 block_start,
// +0x58 match_length, +0x60 match_available, +0x64 strstart, +0x6C lookahead, +0x70 prev_length, +0x74 max_chain,
// +0x78 max_lazy, +0x7C level, +0x84 good_match, +0x88 nice_match. ecx: nice_length
Scratch lm_init(uint32_t s) {
    at<uint32_t>(s, 0x34) = at<uint32_t>(s, 0x24) << 1;
    at<uint16_t>(at<uint32_t>(s, 0x3C), at<uint32_t>(s, 0x44) * 2 - 2) = 0;  // head[hash_size - 1]
    const uint32_t bytes = at<uint32_t>(s, 0x44) * 2 - 2;
    const uint32_t head = at<uint32_t>(s, 0x3C);
    for (uint32_t i = 0; i < (bytes >> 2); i++) at<uint32_t>(head, i * 4) = 0;
    for (uint32_t i = bytes & ~3u; i < bytes; i++) at<uint8_t>(head, i) = 0;
    const uint32_t config = 0x007BB290 + at<uint32_t>(s, 0x7C) * 12;
    at<uint32_t>(s, 0x78) = title_global<uint16_t>(config + 2);
    at<uint32_t>(s, 0x84) = title_global<uint16_t>(config + 0);
    const uint32_t nice = title_global<uint16_t>(config + 4);
    at<uint32_t>(s, 0x88) = nice;
    at<uint32_t>(s, 0x74) = title_global<uint16_t>(config + 6);
    at<uint32_t>(s, 0x64) = 0;
    at<uint32_t>(s, 0x54) = 0;
    at<uint32_t>(s, 0x6C) = 0;
    at<uint32_t>(s, 0x60) = 0;
    at<uint32_t>(s, 0x40) = 0;
    at<uint32_t>(s, 0x70) = 2;
    at<uint32_t>(s, 0x58) = 2;
    return {2, nice, s};
}

// zlib's pqdownheap: the heap (+0xB54, heap_len at +0x1448) put back in order from node k down, a node's sons
// compared by frequency, then depth (+0x1450, bytes). The game keeps k in its argument slot (slot) as it goes
void pqdownheap(uint32_t s, uint32_t tree, uint32_t slot) {
    const auto heap = [s](uint32_t i) -> uint32_t& { return at<uint32_t>(s, 0xB54 + i * 4); };
    const auto freq = [tree](uint32_t n) { return at<uint16_t>(tree, n * 4); };
    const auto depth = [s](uint32_t n) { return at<uint8_t>(s, 0x1450 + n); };
    const uint32_t k0 = title_global<uint32_t>(slot);
    const uint32_t v = heap(k0);
    uint32_t j = k0 * 2;
    if (int32_t(j) > at<int32_t>(s, 0x1448)) {
        heap(k0) = v;
        return;
    }
    for (;;) {
        if (int32_t(j) < at<int32_t>(s, 0x1448)) {
            const uint32_t right = heap(j + 1), left = heap(j);
            const uint16_t fr = freq(right), fl = freq(left);
            if (fr < fl || (fr == fl && depth(right) <= depth(left))) j++;
        }
        const uint32_t son = heap(j);
        const uint16_t fv = freq(v), fs = freq(son);
        if (fv < fs || (fv == fs && depth(v) <= depth(son))) break;
        heap(title_global<uint32_t>(slot)) = son;
        title_global<uint32_t>(slot) = j;
        j <<= 1;
        if (int32_t(j) > at<int32_t>(s, 0x1448)) break;
    }
    heap(title_global<uint32_t>(slot)) = v;
}

// zlib's scan_tree: the bit length tree's frequencies (bl_tree, +0xA74) counted from the runs of code lengths in tree
// (codes 16, 17 and 18 for repeats, +0xAB4, +0xAB8, +0xABC), a guard length 0xffff put after max_code. eax and ecx:
// past the last length read (the game's pointer, kept in the slot of the ecx it pushed), or the tree and max_code
// without a code; edx: the run's minimum as the loop leaves it
Scratch scan_tree(uint32_t tree, int32_t max_code, uint32_t s) {
    int32_t prevlen = -1;
    uint32_t nextlen = at<uint16_t>(tree, 2);
    int32_t count = 0;
    int32_t max_count = 7, min_count = 4;
    if (nextlen == 0) max_count = 138, min_count = 3;
    at<uint16_t>(tree, uint32_t(max_code) * 4 + 6) = 0xFFFF;
    if (max_code < 0) return {tree, uint32_t(max_code), uint32_t(min_count)};
    for (int32_t n = 0; n <= max_code; n++) {
        const uint32_t curlen = nextlen;
        nextlen = at<uint16_t>(tree, uint32_t(n) * 4 + 6);
        if (++count < max_count && curlen == nextlen) continue;
        if (count < min_count) {
            at<uint16_t>(s, 0xA74 + curlen * 4) += uint16_t(count);
        } else if (curlen != 0) {
            if (int32_t(curlen) != prevlen) at<uint16_t>(s, 0xA74 + curlen * 4) += 1;
            at<uint16_t>(s, 0xAB4) += 1;  // REP_3_6
        } else if (count <= 10) {
            at<uint16_t>(s, 0xAB8) += 1;  // REPZ_3_10
        } else {
            at<uint16_t>(s, 0xABC) += 1;  // REPZ_11_138
        }
        count = 0;
        prevlen = int32_t(curlen);
        if (nextlen == 0) max_count = 138, min_count = 3;
        else if (curlen == nextlen) max_count = 6, min_count = 3;
        else max_count = 7, min_count = 4;
    }
    const uint32_t end = tree + 6 + (uint32_t(max_code) + 1) * 4;
    return {end, end, uint32_t(min_count)};
}

// zlib's adler32: the Adler-32 checksum adler carried over len bytes of buf (1 without a buffer), in runs of at most
// 5552 bytes (0x15b0) between the modulo 65521 steps. ecx the low sum and edx the last remainder as the game leaves them
uint32_t adler32(uint32_t adler, uint32_t buf, uint32_t len) {
    X86Context& c = *t_ctx;
    uint32_t s1 = adler & 0xFFFF, s2 = adler >> 16;
    c.ecx = s1;
    if (buf == 0) return 1;
    while (len > 0) {
        const uint32_t k = len < 0x15B0 ? len : 0x15B0;
        len -= k;
        for (uint32_t i = 0; i < k; i++) {
            s1 += at<uint8_t>(buf, i);
            s2 += s1;
        }
        buf += k;
        s1 %= 0xFFF1;
        s2 %= 0xFFF1;
        c.ecx = s1;
        c.edx = s2;
    }
    return (s2 << 16) | s1;
}
}  // namespace
namespace {
void SetScratch(X86Context& ctx, const decomp::Scratch& r) { ctx.eax = r.eax, ctx.ecx = r.ecx, ctx.edx = r.edx; }
}  // namespace

// the state in eax, the value in ecx
DECOMP_FUNC(000587E0) {
    SetScratch(ctx, decomp::putShortMSB(ctx.eax, ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

// the state in eax
DECOMP_FUNC(0005C0A0) {
    SetScratch(ctx, decomp::bi_flush(ctx.eax, ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// the state in eax
DECOMP_FUNC(0005C120) {
    SetScratch(ctx, decomp::bi_windup(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the state in edx
DECOMP_FUNC(0005AF40) {
    SetScratch(ctx, decomp::init_block(ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the state (ecx 0 and edx the state after, as init_block leaves them)
DECOMP_FUNC(0005C220) {
    ctx.eax = decomp::_tr_init(decomp::Arg(ctx, 0));
    ctx.ecx = 0, ctx.edx = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// the state in ecx
DECOMP_FUNC(0005BFF0) {
    SetScratch(ctx, decomp::set_data_type(ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

// the tree in edi, max_code in ebx, bl_count in edx
DECOMP_FUNC(0005C290) {
    SetScratch(ctx, decomp::gen_codes(ctx.edi, int32_t(ctx.ebx), ctx.edx, ctx.esp));
    decomp::ReturnCdecl(ctx);
}

// cdecl: crc, buf, len
DECOMP_FUNC(000585C0) {
    ctx.eax = decomp::crc32(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// cdecl: bl, bd, tl, td
DECOMP_FUNC(0005D8C0) {
    ctx.eax = decomp::inflate_trees_fixed(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the stream in eax
DECOMP_FUNC(00058810) {
    SetScratch(ctx, decomp::flush_pending(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the state in edx
DECOMP_FUNC(00058DF0) {
    SetScratch(ctx, decomp::lm_init(ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// the state in eax, the tree in edi, k on the stack (kept there as it goes)
DECOMP_FUNC(0005AFB0) {
    decomp::pqdownheap(ctx.eax, ctx.edi, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the tree in eax, max_code in ecx, the state on the stack
DECOMP_FUNC(0005B2C0) {
    SetScratch(ctx, decomp::scan_tree(ctx.eax, int32_t(ctx.ecx), decomp::Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// adler32(adler, buf, len)
DECOMP_FUNC(0005ADA0) {
    ctx.eax = decomp::adler32(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}
namespace decomp {
namespace {

constexpr uint32_t kHuftBuild = 0x0005D190;

uint32_t ZFree(uint32_t z, uint32_t p) { return Call(at<uint32_t>(z, 0x24), {at<uint32_t>(z, 0x28), p}); }

// the game's stack pointer set to `esp` for the calls made in a scope (the game's frame depth, so that a callee's
// locals land on the words the game's own call would leave there), then put back
struct StackAt {
    uint32_t saved;
    explicit StackAt(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~StackAt() { t_ctx->esp = saved; }
    StackAt(const StackAt&) = delete;
    StackAt& operator=(const StackAt&) = delete;
};

}  // namespace

// inflate_codes_free(c, z): the codes state freed through the stream's zfree (called with eax the stream). Returns
// what zfree leaves in eax
uint32_t inflate_codes_free(uint32_t c, uint32_t z) {
    return CallRegs(at<uint32_t>(z, 0x24), {{&X86Context::eax, z}}, {at<uint32_t>(z, 0x28), c});
}

}  // namespace

namespace decomp {

// inflate_blocks_reset(s, z, c): the blocks state back to its start: the check value handed out (c), the code length
// work area (BTREE and DTREE) or the codes state (CODES) freed, the window emptied, TYPE with no bits held, and the
// check value started again through its function (+0x38) into the stream's adler too. Returns what the game leaves
// in eax (the new check value, or the absent function's 0)
uint32_t inflate_blocks_reset(uint32_t s, uint32_t z, uint32_t c) {
    if (c) at<uint32_t>(c, 0) = at<uint32_t>(s, 0x3C);
    const uint32_t mode = at<uint32_t>(s, 0);
    if (mode == 4 || mode == 5) ZFree(z, at<uint32_t>(s, 0xC));
    if (at<uint32_t>(s, 0) == 6) inflate_codes_free(at<uint32_t>(s, 4), z);
    const uint32_t window = at<uint32_t>(s, 0x28);
    at<uint32_t>(s, 0x34) = window;
    at<uint32_t>(s, 0x30) = window;
    const uint32_t checkfn = at<uint32_t>(s, 0x38);
    at<uint32_t>(s, 0) = 0;
    at<uint32_t>(s, 0x1C) = 0;
    at<uint32_t>(s, 0x20) = 0;
    if (!checkfn) return 0;
    const uint32_t check = Call(checkfn, {0, 0, 0});
    at<uint32_t>(s, 0x3C) = check;
    at<uint32_t>(z, 0x30) = check;
    return check;
}

// inflateReset(z): the stream's counts and message cleared, the state back to METHOD (BLOCKS without a zlib header),
// its blocks reset. Z_STREAM_ERROR without a stream or state
int32_t inflateReset(uint32_t z) {
    if (!z || !at<uint32_t>(z, 0x1C)) return -2;
    const uint32_t state = at<uint32_t>(z, 0x1C);
    at<uint32_t>(z, 0x14) = 0;
    at<uint32_t>(z, 8) = 0;
    at<uint32_t>(z, 0x18) = 0;
    at<uint32_t>(state, 0) = at<uint32_t>(state, 0xC) ? 7 : 0;
    inflate_blocks_reset(at<uint32_t>(at<uint32_t>(z, 0x1C), 0x14), z, 0);
    return 0;
}

// inflateEnd(z): the blocks state freed (inflate_blocks_free 0x5acc0), then the state, and the stream left without
// one. Z_STREAM_ERROR without a stream, state or zfree
int32_t inflateEnd(uint32_t z) {
    if (!z || !at<uint32_t>(z, 0x1C) || !at<uint32_t>(z, 0x24)) return -2;
    const uint32_t blocks = at<uint32_t>(at<uint32_t>(z, 0x1C), 0x14);
    if (blocks) Call(0x0005ACC0, {blocks, z});
    ZFree(z, at<uint32_t>(z, 0x1C));
    at<uint32_t>(z, 0x1C) = 0;
    return 0;
}
}  // namespace

// inflateReset(z): eax the result, edx 0
DECOMP_FUNC(00057E60) {
    ctx.eax = uint32_t(decomp::inflateReset(decomp::Arg(ctx, 0)));
    ctx.edx = 0;
    decomp::ReturnCdecl(ctx);
}

// inflateEnd(z): eax the result
DECOMP_FUNC(00057EB0) {
    ctx.eax = uint32_t(decomp::inflateEnd(decomp::Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}
namespace decomp {
namespace {

// a call made at the game's stack depth `esp` (before its pushes), the registers given set for it, leaving eax, ecx
// and edx as the callee leaves them (ebx, esi, edi, ebp and esp put back)
uint32_t CallS(uint32_t esp, uint32_t fn, std::initializer_list<uint32_t> args, std::initializer_list<RegArg> regs = {}) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    c.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// the stream's allocator and free (z_stream: +0x20 zalloc, +0x24 zfree, +0x28 opaque)
uint32_t ZAllocAt(uint32_t esp, uint32_t z, uint32_t items, uint32_t size, std::initializer_list<RegArg> regs = {}) {
    return CallS(esp, at<uint32_t>(z, 0x20), {at<uint32_t>(z, 0x28), items, size}, regs);
}
void ZFreeAt(uint32_t esp, uint32_t z, uint32_t p, std::initializer_list<RegArg> regs = {}) {
    CallS(esp, at<uint32_t>(z, 0x24), {at<uint32_t>(z, 0x28), p}, regs);
}
constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;

constexpr uint32_t kZcalloc = 0x0005AF00, kZcfree = 0x0005AF20;
constexpr uint32_t kAdler32 = 0x0005ADA0;
constexpr uint32_t kInflateInit = 0x00058000, kInflate = 0x00058020, kInflateEnd = 0x00057EB0;
constexpr uint32_t kDeflateInit = 0x00059FE0, kDeflate = 0x00058880, kDeflateEnd = 0x00058B10;
constexpr uint32_t kDeflateReset = 0x00059AF0, kInflateReset = 0x00057E60, kBlocksReset = 0x0005A010;
constexpr uint32_t kBlocksNew = 0x0005A090, kCodesFree = 0x0005D170;
constexpr uint32_t kVersion = 0x007BADDC;  // "1.1.4"
constexpr uint32_t kMyVersion = 0x008A0C10;  // deflate's pointer to its version string
constexpr uint32_t kErrMsgMem = 0x008A0C2C;  // z_errmsg's "insufficient memory"

}  // namespace

// zlib's uncompress(dest, destLen, source, sourceLen): the source inflated in one go through a stream kept on the
// game's stack (at e-0x38, e the stack pointer at entry); Z_BUF_ERROR when the output ran out before the end
uint32_t uncompress(uint32_t dest, uint32_t dest_len, uint32_t source, uint32_t source_len, uint32_t e) {
    const uint32_t z = e - 0x38;
    at<uint32_t>(z, 0x04) = source_len;  // avail_in
    at<uint32_t>(z, 0x00) = source;  // next_in
    at<uint32_t>(z, 0x0C) = dest;  // next_out
    at<uint32_t>(z, 0x10) = at<uint32_t>(dest_len, 0);  // avail_out
    at<uint32_t>(z, 0x20) = 0;  // zalloc
    at<uint32_t>(z, 0x24) = 0;  // zfree
    const uint32_t err = CallS(e - 0x3C, kInflateInit, {z, kVersion, 0x38},
                               {{&X86Context::eax, at<uint32_t>(dest_len, 0)}, {&X86Context::ecx, z}, {&X86Context::edx, dest}});
    if (err != 0) return err;
    const uint32_t r = CallS(e - 0x40, kInflate, {z, 4}, {{&X86Context::edx, z}});
    if (r != 1) {
        CallS(e - 0x40, kInflateEnd, {z}, {{&X86Context::eax, z}});
        return r == 0 ? 0xFFFFFFFBu : r;
    }
    const uint32_t total = at<uint32_t>(z, 0x14);  // total_out
    at<uint32_t>(dest_len, 0) = total;
    return CallS(e - 0x40, kInflateEnd, {z}, {{&X86Context::ecx, total}, {&X86Context::edx, z}});
}

// zlib's compress2(dest, destLen, source, sourceLen, level): the source deflated in one go at the level, the stream on
// the game's stack (e-0x38) as for uncompress
uint32_t compress2(uint32_t dest, uint32_t dest_len, uint32_t source, uint32_t source_len, uint32_t level, uint32_t e) {
    const uint32_t z = e - 0x38;
    at<uint32_t>(z, 0x04) = source_len;
    at<uint32_t>(z, 0x0C) = dest;
    at<uint32_t>(z, 0x00) = source;
    at<uint32_t>(z, 0x10) = at<uint32_t>(dest_len, 0);
    at<uint32_t>(z, 0x20) = 0;
    at<uint32_t>(z, 0x24) = 0;
    at<uint32_t>(z, 0x28) = 0;  // opaque
    const uint32_t err = CallS(e - 0x3C, kDeflateInit, {z, level, kVersion, 0x38},
                               {{&X86Context::eax, at<uint32_t>(dest_len, 0)}, {&X86Context::ecx, level}, {&X86Context::edx, z}});
    if (err != 0) return err;
    const uint32_t r = CallS(e - 0x40, kDeflate, {z, 4}, {{&X86Context::eax, z}});
    if (r != 1) {
        CallS(e - 0x40, kDeflateEnd, {z}, {{&X86Context::ecx, z}});
        return r == 0 ? 0xFFFFFFFBu : r;
    }
    const uint32_t total = at<uint32_t>(z, 0x14);
    at<uint32_t>(dest_len, 0) = total;
    return CallS(e - 0x40, kDeflateEnd, {z}, {{&X86Context::eax, z}, {&X86Context::edx, total}});
}

// zlib's deflateEnd(strm): the pending buffer, hash heads, prev links, window and the state freed (each when there),
// the stream left without a state. Z_STREAM_ERROR without a stream or state or in a status other than INIT (0x2a),
// BUSY (0x71) or FINISH (0x29a); Z_DATA_ERROR when it ended BUSY, else Z_OK. The deflate state: +0x04 status,
// +0x08 pending_buf, +0x30 window, +0x38 prev, +0x3C head
uint32_t deflateEnd(uint32_t strm, uint32_t e) {
    if (!strm || !at<uint32_t>(strm, 0x1C)) return 0xFFFFFFFEu;
    const uint32_t status = at<uint32_t>(at<uint32_t>(strm, 0x1C), 0x04);
    if (status != 0x2A && status != 0x71 && status != 0x29A) return 0xFFFFFFFEu;
    const uint32_t offsets[4] = {0x08, 0x3C, 0x38, 0x30};
    for (const uint32_t off : offsets) {
        if (const uint32_t p = at<uint32_t>(at<uint32_t>(strm, 0x1C), off); p != 0) ZFreeAt(e - 8, strm, p);
    }
    ZFreeAt(e - 8, strm, at<uint32_t>(strm, 0x1C), {{kEcx, at<uint32_t>(strm, 0x1C)}, {kEdx, at<uint32_t>(strm, 0x28)}});
    at<uint32_t>(strm, 0x1C) = 0;
    return status == 0x71 ? 0xFFFFFFFDu : 0;
}

// zlib's inflateInit2_(z, w, version, stream_size): the default allocator (zcalloc, zcfree) when the stream has none,
// a state (0x18 bytes: +0x0C nowrap, +0x10 wbits, +0x14 blocks) with a blocks state for a window of 1 << w (a
// negative w: no zlib header or adler check), then reset. Z_VERSION_ERROR for another version or stream size,
// Z_STREAM_ERROR without a stream or for w outside 8..15, Z_MEM_ERROR without memory
uint32_t inflateInit2_(uint32_t z, int32_t w, uint32_t version, uint32_t stream_size, uint32_t e) {
    if (version == 0 || title_global<uint8_t>(version) != '1' || stream_size != 0x38) return 0xFFFFFFFAu;
    if (z == 0) return 0xFFFFFFFEu;
    at<uint32_t>(z, 0x18) = 0;
    if (at<uint32_t>(z, 0x20) == 0) {
        at<uint32_t>(z, 0x20) = kZcalloc;
        at<uint32_t>(z, 0x28) = 0;
    }
    if (at<uint32_t>(z, 0x24) == 0) at<uint32_t>(z, 0x24) = kZcfree;
    const uint32_t state = ZAllocAt(e - 8, z, 1, 0x18);
    at<uint32_t>(z, 0x1C) = state;
    if (state == 0) return 0xFFFFFFFCu;
    at<uint32_t>(state, 0x14) = 0;
    at<uint32_t>(at<uint32_t>(z, 0x1C), 0x0C) = 0;
    if (w < 0) {
        w = -w;
        t_ctx->edx = at<uint32_t>(z, 0x1C);
        at<uint32_t>(at<uint32_t>(z, 0x1C), 0x0C) = 1;
    }
    if (w < 8 || w > 15) {
        CallS(e - 8, kInflateEnd, {z}, {{kEax, state}, {kEcx, uint32_t(w)}});
        return 0xFFFFFFFEu;
    }
    at<uint32_t>(at<uint32_t>(z, 0x1C), 0x10) = uint32_t(w);
    const uint32_t check = at<uint32_t>(at<uint32_t>(z, 0x1C), 0x0C) != 0 ? 0 : kAdler32;
    const uint32_t blocks = CallS(e - 8, kBlocksNew, {z, check, 1u << w},
                                  {{kEax, at<uint32_t>(z, 0x1C)}, {kEcx, check}, {kEdx, 1u << w}});
    at<uint32_t>(at<uint32_t>(z, 0x1C), 0x14) = blocks;
    const uint32_t st = at<uint32_t>(z, 0x1C);
    if (at<uint32_t>(st, 0x14) == 0) {
        CallS(e - 8, kInflateEnd, {z}, {{kEax, st}, {kEcx, 0}, {kEdx, st}});
        return 0xFFFFFFFCu;
    }
    CallS(e - 8, kInflateReset, {z}, {{kEax, st}, {kEcx, at<uint32_t>(st, 0x14)}, {kEdx, st}});
    return 0;
}

namespace {

constexpr uint32_t kFillWindow = 0x00058FF0, kLongestMatch = 0x00058E80, kTrFlushBlock = 0x0005C820;
constexpr uint32_t kFlushPending = 0x00058810;
constexpr uint32_t kLengthCode = 0x007BBC80;  // _length_code[256]
constexpr uint32_t kDistCode = 0x007BBA80;  // _dist_code[512]

// one block flushed as deflate's FLUSH_BLOCK_ONLY does: _tr_flush_block over the window from block_start (none when
// block_start is negative), block_start moved up to strstart, the pending output copied out (flush_pending, inlined
// in the game except at the end, where it calls it). `esp` the game's depth for the call
void FlushBlockOnly(uint32_t s, uint32_t eof, uint32_t esp) {
    const int32_t block_start = at<int32_t>(s, 0x54);
    const uint32_t buf = block_start >= 0 ? at<uint32_t>(s, 0x30) + uint32_t(block_start) : 0;
    CallS(esp, kTrFlushBlock, {s, buf, at<uint32_t>(s, 0x64) - uint32_t(block_start), eof});
    at<uint32_t>(s, 0x54) = at<uint32_t>(s, 0x64);
}

// the pending output copied out as the game inlines flush_pending (the same as flush_pending at 0x58810)
void FlushPendingInline(uint32_t strm) { flush_pending(strm); }

}  // namespace

// zlib's longest_match(s, cur_match): the longest match for the string at strstart along the hash chain from
// cur_match, no further back than MAX_DIST, at most max_chain_length links (a quarter once prev_length reaches
// good_match), stopping at nice_match (at most lookahead); match_start set for a better match. The answer: the length,
// at most lookahead. ecx: the scan start; edx: the last link's masked index, or the length on a nice match
Scratch longest_match(uint32_t s, uint32_t cur_match) {
    uint32_t chain_length = at<uint32_t>(s, 0x74);
    const uint32_t strstart = at<uint32_t>(s, 0x64);
    int32_t best_len = at<int32_t>(s, 0x70);
    uint32_t nice_match = at<uint32_t>(s, 0x88);
    const uint32_t w_size = at<uint32_t>(s, 0x24);
    const uint32_t scan = at<uint32_t>(s, 0x30) + strstart;
    const uint32_t limit = strstart > w_size - 0x106 ? strstart - w_size + 0x106 : 0;
    uint8_t scan_end1 = at<uint8_t>(scan, uint32_t(best_len) - 1);
    uint8_t scan_end = at<uint8_t>(scan, uint32_t(best_len));
    const uint32_t strend = scan + 0x102;
    if (uint32_t(best_len) >= at<uint32_t>(s, 0x84)) chain_length >>= 2;
    const uint32_t lookahead = at<uint32_t>(s, 0x6C);
    if (nice_match > lookahead) nice_match = lookahead;
    uint32_t edx = 0;
    for (;;) {
        const uint32_t match = at<uint32_t>(s, 0x30) + cur_match;
        if (at<uint8_t>(match, uint32_t(best_len)) == scan_end && at<uint8_t>(match, uint32_t(best_len) - 1) == scan_end1 &&
            at<uint8_t>(match, 0) == at<uint8_t>(scan, 0) && at<uint8_t>(match, 1) == at<uint8_t>(scan, 1)) {
            uint32_t sp = scan + 2, mp = match + 2;
            for (;;) {
                bool stop = false;
                for (int i = 0; i < 8; i++) {
                    sp++, mp++;
                    if (at<uint8_t>(sp, 0) != at<uint8_t>(mp, 0)) {
                        stop = true;
                        break;
                    }
                }
                if (stop || sp >= strend) break;
            }
            const int32_t len = int32_t(sp - strend + 0x102);
            if (len > best_len) {
                at<uint32_t>(s, 0x68) = cur_match;
                best_len = len;
                if (len >= int32_t(nice_match)) {
                    edx = uint32_t(len);
                    break;
                }
                scan_end1 = at<uint8_t>(scan, uint32_t(best_len) - 1);
                scan_end = at<uint8_t>(scan, uint32_t(best_len));
            }
        }
        edx = at<uint32_t>(s, 0x2C) & cur_match;
        cur_match = at<uint16_t>(at<uint32_t>(s, 0x38), edx * 2);
        if (cur_match <= limit || --chain_length == 0) break;
    }
    const uint32_t r = uint32_t(best_len) <= lookahead ? uint32_t(best_len) : lookahead;
    return {r, scan, edx};
}

// zlib's fill_window(s): the window filled from the input while the lookahead is short (and there is input), the
// upper half slid down first when strstart is past w_size + MAX_DIST (match_start, strstart, block_start moved back,
// the hash heads and prev links rebased, 0 once out of the window); the input read with its adler32 kept up (unless
// there is no zlib header) and the hash started on the first two bytes. eax: w_size; ecx and edx as the game's last
// steps leave them
Scratch fill_window(uint32_t s, uint32_t esp_entry) {
    const uint32_t wsize = at<uint32_t>(s, 0x24);
    Scratch r = {wsize, 0, 0};
    for (;;) {
        const uint32_t strstart = at<uint32_t>(s, 0x64), lookahead = at<uint32_t>(s, 0x6C);
        uint32_t more = at<uint32_t>(s, 0x34) - strstart - lookahead;
        if (more == 0 && strstart == 0 && lookahead == 0) {
            more = wsize;
        } else if (more == 0xFFFFFFFFu) {
            more = 0xFFFFFFFEu;
        } else if (strstart >= wsize + at<uint32_t>(s, 0x24) - 0x106) {
            CopyWordsThenBytes(at<uint32_t>(s, 0x30), at<uint32_t>(s, 0x30) + wsize, wsize);
            at<uint32_t>(s, 0x68) -= wsize;
            at<uint32_t>(s, 0x54) -= wsize;
            at<uint32_t>(s, 0x64) = strstart - wsize;
            for (uint32_t n = at<uint32_t>(s, 0x44), p = at<uint32_t>(s, 0x3C) + n * 2; n != 0; n--) {
                p -= 2;
                const uint32_t m = at<uint16_t>(p, 0);
                at<uint16_t>(p, 0) = uint16_t(m >= wsize ? m - wsize : 0);
            }
            for (uint32_t n = wsize, p = at<uint32_t>(s, 0x38) + n * 2; n != 0; n--) {
                p -= 2;
                const uint32_t m = at<uint16_t>(p, 0);
                at<uint16_t>(p, 0) = uint16_t(m >= wsize ? m - wsize : 0);
            }
            more += wsize;
        }
        const uint32_t strm = at<uint32_t>(s, 0x00);
        if (at<uint32_t>(strm, 0x04) == 0) {
            r.ecx = 0, r.edx = more;
            return r;
        }
        const uint32_t buf = at<uint32_t>(s, 0x30) + at<uint32_t>(s, 0x64) + at<uint32_t>(s, 0x6C);
        uint32_t n = at<uint32_t>(strm, 0x04);
        if (n > more) n = more;
        if (n != 0) {
            at<uint32_t>(strm, 0x04) -= n;
            if (at<uint32_t>(at<uint32_t>(strm, 0x1C), 0x18) == 0)
                at<uint32_t>(strm, 0x30) = CallS(esp_entry - 0x14, kAdler32, {at<uint32_t>(strm, 0x30), at<uint32_t>(strm, 0x00), n});
            CopyWordsThenBytes(buf, at<uint32_t>(strm, 0x00), n);
            at<uint32_t>(strm, 0x00) += n;
            at<uint32_t>(strm, 0x08) += n;
        }
        const uint32_t now = at<uint32_t>(s, 0x6C) + n;
        at<uint32_t>(s, 0x6C) = now;
        r.ecx = n, r.edx = now;
        if (now >= 3) {
            const uint32_t str = at<uint32_t>(s, 0x30) + at<uint32_t>(s, 0x64);
            const uint32_t b1 = at<uint8_t>(str, 1);
            const uint32_t h = ((uint32_t(at<uint8_t>(str, 0)) << (at<uint32_t>(s, 0x50) & 31)) ^ b1) & at<uint32_t>(s, 0x4C);
            at<uint32_t>(s, 0x40) = h;
            r.ecx = b1, r.edx = h;
        }
        if (now >= 0x106) return r;
        if (at<uint32_t>(at<uint32_t>(s, 0x00), 0x04) == 0) {
            r.ecx = 0, r.edx = at<uint32_t>(s, 0x00);
            return r;
        }
    }
}

// zlib's deflate_stored(s, flush): level 0, the input copied as stored blocks of at most 0xffff bytes (less when the
// pending buffer is smaller), a block flushed at that size or at MAX_DIST so the window can slide. Returns need_more
// (0), block_done (1), finish_started (2) or finish_done (3). `e` the game's esp at entry
uint32_t deflate_stored(uint32_t s, uint32_t flush, uint32_t e) {
    uint32_t max_block_size = 0xFFFF;
    if (at<uint32_t>(s, 0x0C) - 5 < 0xFFFF) max_block_size = at<uint32_t>(s, 0x0C) - 5;
    kernel::W32(e - 4, max_block_size);
    for (;;) {
        if (at<uint32_t>(s, 0x6C) <= 1) {
            CallS(e - 0x14, kFillWindow, {}, {{&X86Context::ebx, s}});
            if (at<uint32_t>(s, 0x6C) == 0) break;
        }
        at<uint32_t>(s, 0x64) += at<uint32_t>(s, 0x6C);
        at<uint32_t>(s, 0x6C) = 0;
        const uint32_t max_start = at<uint32_t>(s, 0x54) + max_block_size;
        const uint32_t strstart = at<uint32_t>(s, 0x64);
        if (strstart == 0 || strstart >= max_start) {
            at<uint32_t>(s, 0x6C) = strstart - max_start;
            at<uint32_t>(s, 0x64) = max_start;
            FlushBlockOnly(s, 0, e - 0x14);
            FlushPendingInline(at<uint32_t>(s, 0x00));
            if (at<uint32_t>(at<uint32_t>(s, 0x00), 0x10) == 0) return 0;
        }
        if (at<uint32_t>(s, 0x64) - at<uint32_t>(s, 0x54) >= at<uint32_t>(s, 0x24) - 0x106) {
            FlushBlockOnly(s, 0, e - 0x14);
            FlushPendingInline(at<uint32_t>(s, 0x00));
            if (at<uint32_t>(at<uint32_t>(s, 0x00), 0x10) == 0) return 0;
        }
    }
    if (flush == 0) return 0;
    FlushBlockOnly(s, flush == 4 ? 1 : 0, e - 0x14);
    CallS(e - 0x14, kFlushPending, {}, {{&X86Context::eax, at<uint32_t>(s, 0x00)}});
    if (at<uint32_t>(at<uint32_t>(s, 0x00), 0x10) == 0) return flush == 4 ? 2 : 0;
    return flush == 4 ? 3 : 1;
}

}  // namespace

// longest_match: the state in esi, cur_match in eax; the length in eax, ecx and edx as the game leaves them
DECOMP_FUNC(00058E80) {
    const decomp::Scratch r = decomp::longest_match(ctx.esi, ctx.eax);
    ctx.eax = r.eax, ctx.ecx = r.ecx, ctx.edx = r.edx;
    decomp::ReturnCdecl(ctx);
}

// fill_window: the state in ebx; eax w_size, ecx and edx as the game leaves them
DECOMP_FUNC(00058FF0) {
    const decomp::Scratch r = decomp::fill_window(ctx.ebx, ctx.esp);
    ctx.eax = r.eax, ctx.ecx = r.ecx, ctx.edx = r.edx;
    decomp::ReturnCdecl(ctx);
}

// deflate_stored(s, flush): eax the block state (called only through the configuration table)
DECOMP_FUNC(00059180) {
    ctx.eax = decomp::deflate_stored(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

namespace decomp {
namespace {

constexpr uint32_t kPqDownHeap = 0x0005AFB0, kGenBitlen = 0x0005B080, kGenCodes = 0x0005C290;
constexpr uint32_t kBuildTree = 0x0005C310, kBuildBlTree = 0x0005C510, kSetDataType = 0x0005BFF0;
constexpr uint32_t kSendTree = 0x0005B3A0, kSendAllTrees = 0x0005B8B0, kCompressBlock = 0x0005BBD0;
constexpr uint32_t kTrStoredBlock = 0x0005C580, kInitBlock = 0x0005AF40, kBiWindup = 0x0005C120;
constexpr uint32_t kPutShortMSB = 0x000587E0, kTrAlign = 0x0005C620;
constexpr uint32_t kStaticLtree = 0x007BB588, kStaticDtree = 0x007BBA08;
constexpr uint32_t kBlOrder = 0x007BB574;  // bl_order[19]
constexpr uint32_t kExtraLbits = 0x007BB438, kExtraDbits = 0x007BB4B0;  // int[29], int[30]
constexpr uint32_t kBaseLength = 0x007BBD80, kBaseDist = 0x007BBDF8;  // int[29], int[30]
constexpr uint32_t kConfigTable = 0x007BB290;  // configuration_table[10]: 4 shorts and the compress function
constexpr uint32_t kErrMsgStream = 0x008A0C24, kErrMsgBuf = 0x008A0C30;  // z_errmsg: "stream error", "buffer error"

uint8_t& Depth(uint32_t s, uint32_t n) { return at<uint8_t>(s, 0x1450 + n); }
}  // namespace

// zlib's deflate(strm, flush): as much input compressed and output written as the buffers allow: the zlib header
// first (window size, level and dictionary flags, a multiple of 31), any pending output flushed, the level's compress
// function run (block_done followed by a sync, full or partial flush's empty block), and on Z_FINISH the adler32
// trailer. Z_STREAM_ERROR or Z_BUF_ERROR (with their messages) for a bad call. The game keeps the old flush in strm's
// argument slot (e+4)
uint32_t deflate(uint32_t strm, int32_t flush, uint32_t e) {
    if (strm == 0 || at<uint32_t>(strm, 0x1C) == 0 || flush > 4 || flush < 0) return 0xFFFFFFFEu;
    const uint32_t s = at<uint32_t>(strm, 0x1C);
    if (at<uint32_t>(strm, 0x0C) == 0 || (at<uint32_t>(strm, 0x00) == 0 && at<uint32_t>(strm, 0x04) != 0) ||
        (at<uint32_t>(s, 0x04) == 0x29A && flush != 4)) {
        at<uint32_t>(strm, 0x18) = title_global<uint32_t>(kErrMsgStream);
        return 0xFFFFFFFEu;
    }
    if (at<uint32_t>(strm, 0x10) == 0) {
        t_ctx->ecx = 0;
        at<uint32_t>(strm, 0x18) = title_global<uint32_t>(kErrMsgBuf);
        return 0xFFFFFFFBu;
    }
    const RegArg on_s = {&X86Context::eax, s}, on_strm = {&X86Context::eax, strm};
    at<uint32_t>(s, 0x00) = strm;
    const int32_t old_flush = at<int32_t>(s, 0x20);
    kernel::W32(e + 4, uint32_t(old_flush));
    t_ctx->ecx = uint32_t(old_flush);
    at<int32_t>(s, 0x20) = flush;
    if (at<uint32_t>(s, 0x04) == 0x2A) {
        uint32_t header = ((at<uint32_t>(s, 0x28) - 8) << 12) + 0x800;
        uint32_t level_flags = uint32_t(int32_t(at<uint32_t>(s, 0x7C) - 1) >> 1);
        if (level_flags > 3) level_flags = 3;
        header |= level_flags << 6;
        if (at<uint32_t>(s, 0x64) != 0) header |= 0x20;
        header = header - header % 31 + 31;
        at<uint32_t>(s, 0x04) = 0x71;
        CallS(e - 0x10, kPutShortMSB, {}, {on_s, {&X86Context::ecx, header}});
        if (at<uint32_t>(s, 0x64) != 0) {
            CallS(e - 0x10, kPutShortMSB, {}, {on_s, {&X86Context::ecx, at<uint16_t>(strm, 0x32)}});
            CallS(e - 0x10, kPutShortMSB, {}, {on_s, {&X86Context::ecx, at<uint32_t>(strm, 0x30) & 0xFFFF}});
        }
        at<uint32_t>(strm, 0x30) = 1;
    }
    if (at<uint32_t>(s, 0x14) != 0) {
        CallS(e - 0x10, kFlushPending, {}, {on_strm});
        if (at<uint32_t>(strm, 0x10) == 0) {
            at<int32_t>(s, 0x20) = -1;
            return 0;
        }
    } else if (at<uint32_t>(strm, 0x04) == 0 && flush <= old_flush && flush != 4) {
        t_ctx->edx = title_global<uint32_t>(kErrMsgBuf);
        at<uint32_t>(strm, 0x18) = t_ctx->edx;
        return 0xFFFFFFFBu;
    }
    t_ctx->ecx = at<uint32_t>(strm, 0x04);
    if (at<uint32_t>(s, 0x04) == 0x29A && at<uint32_t>(strm, 0x04) != 0) {
        at<uint32_t>(strm, 0x18) = title_global<uint32_t>(kErrMsgBuf);
        return 0xFFFFFFFBu;
    }
    if (at<uint32_t>(strm, 0x04) != 0 || at<uint32_t>(s, 0x6C) != 0 || (flush != 0 && at<uint32_t>(s, 0x04) != 0x29A)) {
        const uint32_t func = title_global<uint32_t>(kConfigTable + at<uint32_t>(s, 0x7C) * 12 + 8);
        const uint32_t bstate = CallS(e - 0x10, func, {s, uint32_t(flush)});
        if (bstate == 2 || bstate == 3) at<uint32_t>(s, 0x04) = 0x29A;
        if (bstate == 0 || bstate == 2) {
            if (at<uint32_t>(strm, 0x10) == 0) at<int32_t>(s, 0x20) = -1;
            return 0;
        }
        if (bstate == 1) {
            if (flush == 1) {
                CallS(e - 0x10, kTrAlign, {s});
            } else {
                CallS(e - 0x10, kTrStoredBlock, {s, 0, 0, 0});
                if (flush == 3) {
                    const uint32_t head = at<uint32_t>(s, 0x3C);
                    at<uint16_t>(head, at<uint32_t>(s, 0x44) * 2 - 2) = 0;
                    const uint32_t bytes = at<uint32_t>(s, 0x44) * 2 - 2;
                    for (uint32_t i = 0; i < (bytes >> 2); i++) at<uint32_t>(head, i * 4) = 0;
                    for (uint32_t i = bytes & ~3u; i < bytes; i++) at<uint8_t>(head, i) = 0;
                }
            }
            CallS(e - 0x10, kFlushPending, {}, {on_strm});
            if (at<uint32_t>(strm, 0x10) == 0) {
                at<int32_t>(s, 0x20) = -1;
                return 0;
            }
        }
    }
    if (flush != 4) return 0;
    if (at<uint32_t>(s, 0x18) != 0) return 1;
    CallS(e - 0x10, kPutShortMSB, {}, {on_s, {&X86Context::ecx, at<uint16_t>(strm, 0x32)}});
    CallS(e - 0x10, kPutShortMSB, {}, {on_s, {&X86Context::ecx, at<uint32_t>(strm, 0x30) & 0xFFFF}});
    CallS(e - 0x10, kFlushPending, {}, {on_strm});
    at<int32_t>(s, 0x18) = -1;
    t_ctx->ecx = at<uint32_t>(s, 0x14);
    return at<uint32_t>(s, 0x14) == 0 ? 1 : 0;
}
}  // namespace

// deflate(strm, flush): eax the result
DECOMP_FUNC(00058880) {
    ctx.eax = decomp::deflate(decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// uncompress(dest, destLen, source, sourceLen): eax the result
DECOMP_FUNC(00057CF0) {
    using decomp::Arg;
    ctx.eax = decomp::uncompress(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// compress2(dest, destLen, source, sourceLen, level): eax the result
DECOMP_FUNC(00057D90) {
    using decomp::Arg;
    ctx.eax = decomp::compress2(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// deflateEnd(strm): eax the result
DECOMP_FUNC(00058B10) {
    ctx.eax = decomp::deflateEnd(decomp::Arg(ctx, 0), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// inflateInit2_(z, w, version, stream_size): eax the result
DECOMP_FUNC(00057F00) {
    using decomp::Arg;
    ctx.eax = decomp::inflateInit2_(Arg(ctx, 0), int32_t(Arg(ctx, 1)), Arg(ctx, 2), Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// ---- a3 round 12 ----
// Agent 3, round 12: ngl, stream, unzip and zlib helpers (0x54300 to 0x5E570).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n12.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Zlib_Version (000585B0): zlibVersion: the version string
void Zlib_Version(X86Context& c) {
    c.eax = 0x7BAE58u;  // 000585B0 mov eax, 0x7BAE58
    return Ret(c);  // 000585B5 ret
}

// Zlib_GetCrcTable (0005AED0): get_crc_table: the CRC-32 table
void Zlib_GetCrcTable(X86Context& c) {
    c.eax = 0x7BADDCu;  // 0005AED0 mov eax, 0x7BADDC
    return Ret(c);  // 0005AED5 ret
}

// Zlib_Error (0005AEE0): zError: the message for an error code
void Zlib_Error(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0005AEE0 mov eax, [esp+0x04]
    c.ecx = c.eax * 4;  // 0005AEE4 lea ecx, [eax*4]
    c.edx = 0x8A0C1Cu;  // 0005AEEB mov edx, 0x8A0C1C
    c.edx = c.edx - c.ecx;  // 0005AEF0 sub edx, ecx
    c.eax = R32(c.edx);  // 0005AEF2 mov eax, [edx]
    return Ret(c);  // 0005AEF4 ret
}

// Zlib_NoOp (0005AF30): does nothing
void Zlib_NoOp(X86Context& c) {
    return Ret(c);  // 0005AF30 ret
}

// Zlib_TrTally (0005BB20): _tr_tally: a literal or match recorded in the deflate buffers and its frequency counted; true when the buffer is full
void Zlib_TrTally(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0005BB20 mov eax, [esp+0x04]
    c.edx = R32(c.eax + 0x1698u);  // 0005BB24 mov edx, [eax+0x1698]
    c.ecx = R32(c.esp + 0x8u);  // 0005BB2A mov ecx, [esp+0x08]
    Push(c, c.esi);  // 0005BB2E push esi
    c.esi = R32(c.eax + 0x169Cu);  // 0005BB2F mov esi, [eax+0x169C]
    W16(c.esi + c.edx * 2, uint16_t((c.ecx & 0xFFFF)));  // 0005BB35 mov word ptr [esi+edx*2], cx
    c.esi = R32(c.eax + 0x1690u);  // 0005BB39 mov esi, [eax+0x1690]
    c.edx = R32(c.esp + 0x10u);  // 0005BB3F mov edx, [esp+0x10]
    Push(c, c.edi);  // 0005BB43 push edi
    c.edi = R32(c.eax + 0x1698u);  // 0005BB44 mov edi, [eax+0x1698]
    W8(c.esi + c.edi * 1, uint8_t((c.edx & 0xFF)));  // 0005BB4A mov byte ptr [esi+edi*1], dl
    c.edi = R32(c.eax + 0x1698u);  // 0005BB4D mov edi, [eax+0x1698]
    c.edi = c.edi + 1u;  // 0005BB53 inc edi
    ua = c.ecx;
    W32(c.eax + 0x1698u, c.edi);  // 0005BB56 mov [eax+0x1698], edi
    if (ua == 0) {  // 0005BB5C jnz 0x0005BB68
        W16(c.eax + c.edx * 4 + 0x8Cu, uint16_t(uint32_t(R16(c.eax + c.edx * 4 + 0x8Cu)) + 1u));  // 0005BB5E inc word ptr [eax+edx*4+0x8C]
        goto loc_0005BBA8;  // 0005BB66 jmp 0x0005BBA8
    }
    W32(c.eax + 0x16A8u, R32(c.eax + 0x16A8u) + 1u);  // 0005BB68 inc [eax+0x16A8]
    c.edx = uint32_t(R8(c.edx + 0x7BBC80u));  // 0005BB6E movzx edx, byte ptr [edx+0x7BBC80]
    c.ecx = c.ecx - 1u;  // 0005BB75 dec ecx
    W16(c.eax + c.edx * 4 + 0x490u, uint16_t(uint32_t(R16(c.eax + c.edx * 4 + 0x490u)) + 1u));  // 0005BB76 inc word ptr [eax+edx*4+0x490]
    ua = c.ecx; ub = 0x100u;
    c.edx = c.eax + c.edx * 4 + 0x490u;  // 0005BB84 lea edx, [eax+edx*4+0x490]
    if (ua < ub) {  // 0005BB8B jnb 0x0005BB96
        c.ecx = uint32_t(R8(c.ecx + 0x7BBA80u));  // 0005BB8D movzx ecx, byte ptr [ecx+0x7BBA80]
        goto loc_0005BBA0;  // 0005BB94 jmp 0x0005BBA0
    }
    c.ecx = c.ecx >> 7u;  // 0005BB96 shr ecx, 0x07
    c.ecx = uint32_t(R8(c.ecx + 0x7BBB80u));  // 0005BB99 movzx ecx, byte ptr [ecx+0x7BBB80]
loc_0005BBA0:
    W16(c.eax + c.ecx * 4 + 0x980u, uint16_t(uint32_t(R16(c.eax + c.ecx * 4 + 0x980u)) + 1u));  // 0005BBA0 inc word ptr [eax+ecx*4+0x980]
loc_0005BBA8:
    c.ecx = R32(c.eax + 0x1694u);  // 0005BBA8 mov ecx, [eax+0x1694]
    c.esi = R32(c.eax + 0x1698u);  // 0005BBAE mov esi, [eax+0x1698]
    c.edx = 0u;  // 0005BBB4 xor edx, edx
    c.ecx = c.ecx - 1u;  // 0005BBB6 dec ecx
    SetLow8(c.edx, (c.esi == c.ecx) ? 1u : 0u);  // 0005BBB9 setz dl
    c.edi = Pop(c);  // 0005BBBC pop edi
    c.esi = Pop(c);  // 0005BBBD pop esi
    c.eax = c.edx;  // 0005BBBE mov eax, edx
    return Ret(c);  // 0005BBC0 ret
}
}  // namespace decomp

DECOMP_FUNC(000585B0) { decomp::Zlib_Version(ctx); }
DECOMP_FUNC(0005AED0) { decomp::Zlib_GetCrcTable(ctx); }
DECOMP_FUNC(0005AEE0) { decomp::Zlib_Error(ctx); }
DECOMP_FUNC(0005AF30) { decomp::Zlib_NoOp(ctx); }
DECOMP_FUNC(0005BB20) { decomp::Zlib_TrTally(ctx); }
