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


// one run of the window copied out: n bytes from q (at most avail_out, z +0x10) to p; Z_BUF_ERROR (-5) becomes Z_OK
// once anything is copied; avail_out and total_out (+0x14) counted; the check (blocks +0x38 its function, +0x3c the
// value) run over them into the stream's adler (+0x30)
void FlushRun(uint32_t s, uint32_t z, uint32_t& p, uint32_t& q, uint32_t n, uint32_t r_slot) {
    const uint32_t avail = at<uint32_t>(z, 0x10);
    if (n > avail) n = avail;
    if (n != 0 && kernel::R32(r_slot) == 0xFFFFFFFBu) kernel::W32(r_slot, 0);
    at<uint32_t>(z, 0x10) = avail - n;
    at<uint32_t>(z, 0x14) += n;
    if (const uint32_t check = at<uint32_t>(s, 0x38); check != 0) {
        const uint32_t v = Call(check, {at<uint32_t>(s, 0x3C), q, n});
        at<uint32_t>(s, 0x3C) = v;
        at<uint32_t>(z, 0x30) = v;
    }
    p += n;
    q += n;
}
}  // namespace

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

// zlib's inflate_trees_fixed: the fixed literal and distance tables (9 and 5 bits, 0x008A0C80 and 0x008A1C80)
uint32_t inflate_trees_fixed(uint32_t bl, uint32_t bd, uint32_t tl, uint32_t td) {
    title_global<uint32_t>(bl) = title_global<uint32_t>(0x008A0C78);
    title_global<uint32_t>(bd) = title_global<uint32_t>(0x008A0C7C);
    title_global<uint32_t>(tl) = 0x008A0C80;
    title_global<uint32_t>(td) = 0x008A1C80;
    return 0;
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

// cdecl: bl, bd, tl, td
DECOMP_FUNC(0005D8C0) {
    ctx.eax = decomp::inflate_trees_fixed(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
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

}  // namespace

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


namespace {

constexpr uint32_t kFillWindow = 0x00058FF0, kLongestMatch = 0x00058E80, kTrFlushBlock = 0x0005C820;
constexpr uint32_t kFlushPending = 0x00058810;
constexpr uint32_t kLengthCode = 0x007BBC80;  // _length_code[256]
constexpr uint32_t kDistCode = 0x007BBA80;  // _dist_code[512]

}  // namespace

// zlib's deflate_fast(s, flush): levels 1 to 3, no lazy evaluation: each string hashed, the longest match taken at
// once (a match no longer than max_lazy_match with enough lookahead has its strings all hashed, else the hash is
// restarted after it), literals and matches tallied into the literal and distance buffers, a block flushed when
// they fill. Returns the block state as deflate_stored. The game keeps the hash head in its frame slot e-4
uint32_t deflate_fast(uint32_t s, uint32_t flush, uint32_t e) {
    uint32_t hash_head = 0;
    kernel::W32(e - 4, 0);
    for (;;) {
        if (at<uint32_t>(s, 0x6C) < 0x106) {
            CallS(e - 0x14, kFillWindow, {}, {{&X86Context::ebx, s}});
            if (at<uint32_t>(s, 0x6C) < 0x106 && flush == 0) return 0;
            if (at<uint32_t>(s, 0x6C) == 0) break;
        }
        if (at<uint32_t>(s, 0x6C) >= 3) {
            hash_head = InsertString(s, at<uint32_t>(s, 0x64));
            kernel::W32(e - 4, hash_head);
        }
        if (hash_head != 0 && at<uint32_t>(s, 0x64) - hash_head <= at<uint32_t>(s, 0x24) - 0x106 &&
            at<uint32_t>(s, 0x80) != 2)
            at<uint32_t>(s, 0x58) = CallS(e - 0x14, kLongestMatch, {}, {{&X86Context::eax, hash_head}, {&X86Context::esi, s}});
        bool bflush;
        const uint32_t match_length = at<uint32_t>(s, 0x58);
        if (match_length >= 3) {
            const uint8_t len = uint8_t(uint8_t(match_length) - 3);
            const uint16_t dist = uint16_t(at<uint16_t>(s, 0x64) - at<uint16_t>(s, 0x68));
            at<uint16_t>(at<uint32_t>(s, 0x169C), at<uint32_t>(s, 0x1698) * 2) = dist;
            at<uint8_t>(at<uint32_t>(s, 0x1690), at<uint32_t>(s, 0x1698)) = len;
            at<uint32_t>(s, 0x1698) += 1;
            at<uint16_t>(s, 0x490 + uint32_t(title_global<uint8_t>(kLengthCode + len)) * 4) += 1;
            const uint16_t d = uint16_t(dist - 1);
            const uint32_t code = d < 0x100 ? title_global<uint8_t>(kDistCode + d) : title_global<uint8_t>(kDistCode + 0x100 + (d >> 7));
            at<uint16_t>(s, 0x980 + code * 4) += 1;
            bflush = at<uint32_t>(s, 0x1698) == at<uint32_t>(s, 0x1694) - 1;
            at<uint32_t>(s, 0x6C) -= match_length;
            if (match_length <= at<uint32_t>(s, 0x78) && at<uint32_t>(s, 0x6C) >= 3) {
                at<uint32_t>(s, 0x58) = match_length - 1;
                do {
                    at<uint32_t>(s, 0x64) += 1;
                    hash_head = InsertString(s, at<uint32_t>(s, 0x64));
                    kernel::W32(e - 4, hash_head);
                    at<uint32_t>(s, 0x58) -= 1;
                } while (at<uint32_t>(s, 0x58) != 0);
                at<uint32_t>(s, 0x64) += 1;
            } else {
                const uint32_t strstart = at<uint32_t>(s, 0x64) + match_length;
                at<uint32_t>(s, 0x64) = strstart;
                at<uint32_t>(s, 0x58) = 0;
                const uint32_t str = at<uint32_t>(s, 0x30) + strstart;
                at<uint32_t>(s, 0x40) = ((uint32_t(at<uint8_t>(str, 0)) << (at<uint32_t>(s, 0x50) & 31)) ^
                                         at<uint8_t>(str, 1)) & at<uint32_t>(s, 0x4C);
            }
        } else {
            const uint8_t c = at<uint8_t>(at<uint32_t>(s, 0x30), at<uint32_t>(s, 0x64));
            at<uint16_t>(at<uint32_t>(s, 0x169C), at<uint32_t>(s, 0x1698) * 2) = 0;
            at<uint8_t>(at<uint32_t>(s, 0x1690), at<uint32_t>(s, 0x1698)) = c;
            at<uint32_t>(s, 0x1698) += 1;
            at<uint16_t>(s, 0x8C + uint32_t(c) * 4) += 1;
            bflush = at<uint32_t>(s, 0x1698) == at<uint32_t>(s, 0x1694) - 1;
            at<uint32_t>(s, 0x6C) -= 1;
            at<uint32_t>(s, 0x64) += 1;
        }
        if (bflush) {
            hash_head = kernel::R32(e - 4);
            if (at<uint32_t>(at<uint32_t>(s, 0x00), 0x10) == 0) return 0;
        }
    }
    CallS(e - 0x14, kFlushPending, {}, {{&X86Context::eax, at<uint32_t>(s, 0x00)}});
    if (at<uint32_t>(at<uint32_t>(s, 0x00), 0x10) == 0) return flush == 4 ? 2 : 0;
    return flush == 4 ? 3 : 1;
}
}  // namespace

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

}  // namespace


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
