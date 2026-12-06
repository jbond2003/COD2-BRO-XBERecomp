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
#include "decomp/decomp.h"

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
    CopyWordsThenBytes(p, q, n);
    p += n;
    q += n;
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

// zlib's copy_block: the bit buffer flushed, then len bytes of buf copied to the pending output, after the length
// and its complement when header is set. The game's loop keeps its count in the header's argument slot (slot)
void copy_block(uint32_t s, uint32_t buf, uint32_t len, uint32_t header, uint32_t slot) {
    bi_windup(s);
    at<uint32_t>(s, 0x16AC) = 8;  // last_eob_len
    if (header != 0) {
        put_byte(s, uint8_t(len));
        put_byte(s, uint8_t(len >> 8));
        put_byte(s, uint8_t(~len));
        put_byte(s, uint8_t(~len >> 8));
    }
    for (uint32_t n = len; n != 0; n--) {
        title_global<uint32_t>(slot) = n;
        put_byte(s, at<uint8_t>(buf, 0));
        buf++;
    }
}

// zlib's _tr_stored_block: a stored block's 3-bit header (eof in its low bit) into the bit buffer, then the data copied
// with its length. esp: the game's at entry (copy_block's argument slot is just below it)
void _tr_stored_block(uint32_t s, uint32_t buf, uint32_t stored_len, uint32_t eof, uint32_t esp) {
    const int32_t valid = at<int32_t>(s, 0x16B4);
    at<uint16_t>(s, 0x16B0) |= uint16_t(eof << (uint32_t(valid) & 31));
    if (valid > 16 - 3) {
        put_byte(s, at<uint8_t>(s, 0x16B0));
        put_byte(s, at<uint8_t>(s, 0x16B1));
        const uint32_t now = at<uint32_t>(s, 0x16B4);
        at<uint16_t>(s, 0x16B0) = uint16_t(uint32_t(uint16_t(eof)) >> (uint8_t(16 - now) & 31));
        at<uint32_t>(s, 0x16B4) = now - 13;
    } else {
        at<int32_t>(s, 0x16B4) = valid + 3;
    }
    title_global<uint32_t>(esp - 4) = 1;
    copy_block(s, buf, stored_len, 1, esp - 4);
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

// zlib's deflateReset: the stream's counts and message cleared, the pending output emptied, the state's status set
// (BUSY 0x71 without a header, INIT 0x2a with one) and the trees and match state started again. -2 (Z_STREAM_ERROR)
// without a stream, state, zalloc or zfree. The stream: +0x08 total_in, +0x14 total_out, +0x18 msg, +0x20 zalloc,
// +0x24 zfree, +0x2C data_type, +0x30 adler; the state: +0x04 status, +0x18 noheader, +0x20 last_flush
Scratch deflateReset(uint32_t strm, uint32_t edx_in) {
    if (strm == 0) return {0xFFFFFFFE, 0, edx_in};
    const uint32_t s = at<uint32_t>(strm, 0x1C);
    if (s == 0 || at<uint32_t>(strm, 0x20) == 0 || at<uint32_t>(strm, 0x24) == 0) return {0xFFFFFFFE, 0, edx_in};
    at<uint32_t>(strm, 0x14) = 0;
    at<uint32_t>(strm, 0x08) = 0;
    at<uint32_t>(strm, 0x18) = 0;
    at<uint32_t>(strm, 0x2C) = 2;  // Z_UNKNOWN
    at<uint32_t>(s, 0x10) = at<uint32_t>(s, 0x08);
    const bool negative = at<int32_t>(s, 0x18) < 0;
    at<uint32_t>(s, 0x14) = 0;
    if (negative) at<uint32_t>(s, 0x18) = 0;
    at<uint32_t>(s, 0x04) = at<uint32_t>(s, 0x18) != 0 ? 0x71 : 0x2A;
    at<uint32_t>(strm, 0x30) = 1;
    at<uint32_t>(s, 0x20) = 0;
    _tr_init(s);
    const Scratch r = lm_init(s);
    return {0, r.ecx, s};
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

// zlib's build_bl_tree: the bit length tree built from both trees' code lengths (l_desc.max_code +0xB14, d_desc's
// +0xB20, build_tree on bl_desc +0xB28), then the last bit length code sent found in bl_order (0x007bb574) and its
// header bits added to opt_len (+0x16A0). The answer: that index; ecx: opt_len, edx: the bits added
Scratch build_bl_tree(uint32_t s) {
    scan_tree(s + 0x8C, at<int32_t>(s, 0xB14), s);
    scan_tree(s + 0x980, at<int32_t>(s, 0xB20), s);
    CallReg(&X86Context::esi, s, 0x0005C310, {s + 0xB28});  // build_tree, the state in esi
    int32_t max_blindex = 18;
    for (; max_blindex >= 3; max_blindex--)
        if (at<uint16_t>(s, 0xA76 + title_global<uint8_t>(0x007BB574 + uint32_t(max_blindex)) * 4) != 0) break;
    const uint32_t bits = uint32_t(max_blindex) * 3 + 0x11;
    const uint32_t opt_len = at<uint32_t>(s, 0x16A0) + bits;
    at<uint32_t>(s, 0x16A0) = opt_len;
    return {uint32_t(max_blindex), opt_len, bits};
}


// zlib's inflate_flush: as much of the inflate window (blocks state s: +0x28 window, +0x2c end, +0x30 read, +0x34
// write) as fits copied out to the stream z (+0xc next_out): from read up to write, or to the end and then from the
// window's start (write back at the start too when it was at the end). The game keeps its read pointer in s's argument
// slot and the result in r's (slots from the entry esp); ecx and edx the output pointer as it leaves them (its local,
// popped into ecx)
uint32_t inflate_flush(uint32_t s, uint32_t z, uint32_t entry) {
    const uint32_t s_slot = entry + 4, r_slot = entry + 0xC;
    uint32_t p = at<uint32_t>(z, 0x0C);
    uint32_t q = at<uint32_t>(s, 0x30);
    kernel::W32(s_slot, q);
    const uint32_t write = at<uint32_t>(s, 0x34);
    FlushRun(s, z, p, q, (q <= write ? write : at<uint32_t>(s, 0x2C)) - q, r_slot);
    if (q == at<uint32_t>(s, 0x2C)) {
        q = at<uint32_t>(s, 0x28);
        if (at<uint32_t>(s, 0x34) == at<uint32_t>(s, 0x2C)) at<uint32_t>(s, 0x34) = q;
        FlushRun(s, z, p, q, at<uint32_t>(s, 0x34) - q, r_slot);
        kernel::W32(s_slot, q);
    }
    at<uint32_t>(z, 0x0C) = p;
    at<uint32_t>(s, 0x30) = q;
    t_ctx->ecx = p;
    t_ctx->edx = p;
    return kernel::R32(r_slot);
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
}  // namespace decomp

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

// the state in eax, len in ecx, buf in edx, header on the stack (its only caller then drops ecx and edx)
DECOMP_FUNC(0005C190) {
    decomp::copy_block(ctx.eax, ctx.edx, ctx.ecx, decomp::Arg(ctx, 0), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// cdecl: s, buf, stored_len, eof
DECOMP_FUNC(0005C580) {
    decomp::_tr_stored_block(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), ctx.esp);
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = 1;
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

// cdecl: strm
DECOMP_FUNC(00059AF0) {
    SetScratch(ctx, decomp::deflateReset(decomp::Arg(ctx, 0), ctx.edx));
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

// the state in eax
DECOMP_FUNC(0005C510) {
    SetScratch(ctx, decomp::build_bl_tree(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// inflate_flush(s, z, r): the result in eax
DECOMP_FUNC(0005D8F0) {
    ctx.eax = decomp::inflate_flush(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// adler32(adler, buf, len)
DECOMP_FUNC(0005ADA0) {
    ctx.eax = decomp::adler32(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// inflate's dynamic tables: the code lengths' tree and the literal/length and distance trees built by huft_build
// (0x5d190: ecx the lengths, eax the bits wanted, then n, s, d, e, t, hp, hn, v on the stack) in a work area from the
// stream's allocator (z: +0x20 zalloc, +0x24 zfree, +0x28 opaque, +0x18 msg).
namespace decomp {
namespace {

constexpr uint32_t kHuftBuild = 0x0005D190;

uint32_t ZAlloc(uint32_t z, uint32_t items, uint32_t size) { return Call(at<uint32_t>(z, 0x20), {at<uint32_t>(z, 0x28), items, size}); }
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

// huft_build(b, n, s, d, e, t, m, hp, hn, v)
int32_t HuftBuild(uint32_t b, uint32_t n, uint32_t s, uint32_t d, uint32_t e, uint32_t t, uint32_t m, uint32_t hp,
                  uint32_t hn, uint32_t v) {
    return int32_t(CallRegs(kHuftBuild, {{&X86Context::ecx, b}, {&X86Context::eax, m}}, {n, s, d, e, t, hp, hn, v}));
}

}  // namespace

// inflate_codes_free(c, z): the codes state freed through the stream's zfree (called with eax the stream). Returns
// what zfree leaves in eax
uint32_t inflate_codes_free(uint32_t c, uint32_t z) {
    return CallRegs(at<uint32_t>(z, 0x24), {{&X86Context::eax, z}}, {at<uint32_t>(z, 0x28), c});
}

// inflate_trees_bits(c, bb, tb, hp, z): the tree for the 19 code length codes (in c) built into hp, its root at *tb
// and its bits at *bb; an oversubscribed set ("oversubscribed dynamic bit lengths tree") or an incomplete one
// ("incomplete dynamic bit lengths tree", also when *bb is 0) is Z_DATA_ERROR. Z_MEM_ERROR without a work area.
// `e` is the game's stack pointer at entry: the count of huft entries used is the game's frame word at e-4 and the
// calls are made at the game's depths (huft_build leaves words of its uninitialised locals in the table entries)
int32_t inflate_trees_bits(uint32_t c, uint32_t bb, uint32_t tb, uint32_t hp, uint32_t z, uint32_t e) {
    const uint32_t hn = e - 4;
    uint32_t v;
    {
        StackAt depth(e - 12);
        v = ZAlloc(z, 0x13, 4);
    }
    at<uint32_t>(hn, 0) = 0;
    if (!v) return -4;
    StackAt depth(e - 20);
    int32_t r = HuftBuild(c, 0x13, 0x13, 0, 0, tb, bb, hp, hn, v);
    if (r == -3) {
        at<uint32_t>(z, 0x18) = 0x007BC0EC;
    } else if (r == -5 || at<uint32_t>(bb, 0) == 0) {
        at<uint32_t>(z, 0x18) = 0x007BC0C8;
        r = -3;
    }
    ZFree(z, v);
    return r;
}

// inflate_trees_dynamic(nl, nd, c, bl, bd, tl, td, hp, z): the literal/length tree from the first nl lengths (base
// and extra bits 0x007bbed8, 0x007bbf58) and the distance tree from the next nd (0x007bbfd8, 0x007bc050); each
// failure Z_DATA_ERROR with its message (the trees oversubscribed or incomplete, an empty distance tree with lengths),
// a lack of memory Z_MEM_ERROR. `e` the game's stack pointer at entry, as for inflate_trees_bits
int32_t inflate_trees_dynamic(uint32_t nl, uint32_t nd, uint32_t c, uint32_t bl, uint32_t bd, uint32_t tl, uint32_t td,
                              uint32_t hp, uint32_t z, uint32_t e) {
    const uint32_t hn = e - 4;
    uint32_t v;
    {
        StackAt depth(e - 12);
        v = ZAlloc(z, 0x120, 4);
    }
    at<uint32_t>(hn, 0) = 0;
    if (!v) return -4;
    StackAt depth(e - 20);
    int32_t r = HuftBuild(c, nl, 0x101, 0x007BBED8, 0x007BBF58, tl, bl, hp, hn, v);
    if (r != 0 || at<uint32_t>(bl, 0) == 0) {
        if (r == -3) {
            at<uint32_t>(z, 0x18) = 0x007BC134;
        } else if (r != -4) {
            at<uint32_t>(z, 0x18) = 0x007BC114;
            r = -3;
        }
        ZFree(z, v);
        return r;
    }
    r = HuftBuild(c + nl * 4, nd, 0, 0x007BBFD8, 0x007BC050, td, bd, hp, hn, v);
    if (r == 0) {
        if (at<uint32_t>(bd, 0) == 0 && nl > 0x101) {
            at<uint32_t>(z, 0x18) = 0x007BC158;
            r = -3;
        }
    } else if (r == -3) {
        at<uint32_t>(z, 0x18) = 0x007BC198;
    } else if (r == -5) {
        at<uint32_t>(z, 0x18) = 0x007BC17C;
        r = -3;
    } else if (r != -4) {
        at<uint32_t>(z, 0x18) = 0x007BC158;
        r = -3;
    }
    ZFree(z, v);
    return r;
}

}  // namespace decomp

// inflate_codes_free(c, z): eax what zfree returns
DECOMP_FUNC(0005D170) {
    ctx.eax = decomp::inflate_codes_free(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// inflate_trees_bits(c, bb, tb, hp, z): the result in eax
DECOMP_FUNC(0005D680) {
    using decomp::Arg;
    ctx.eax = uint32_t(decomp::inflate_trees_bits(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), ctx.esp));
    decomp::ReturnCdecl(ctx);
}

// inflate_trees_dynamic(nl, nd, c, bl, bd, tl, td, hp, z): the result in eax
DECOMP_FUNC(0005D730) {
    using decomp::Arg;
    ctx.eax = uint32_t(decomp::inflate_trees_dynamic(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4),
                                                     Arg(ctx, 5), Arg(ctx, 6), Arg(ctx, 7), Arg(ctx, 8), ctx.esp));
    decomp::ReturnCdecl(ctx);
}

// inflate's stream reset and end, its blocks state reset and a codes state made.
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

// inflate_codes_new(bl, bd, tl, td, z): a codes state (0x1c bytes from the stream's allocator) for the trees and
// their bits, in START. Returns it (0 without memory)
uint32_t inflate_codes_new(uint32_t bl, uint32_t bd, uint32_t tl, uint32_t td, uint32_t z) {
    const uint32_t c = ZAlloc(z, 1, 0x1C);
    if (!c) return 0;
    at<uint8_t>(c, 0x10) = uint8_t(bl);
    at<uint8_t>(c, 0x11) = uint8_t(bd);
    at<uint32_t>(c, 0) = 0;
    at<uint32_t>(c, 0x14) = tl;
    at<uint32_t>(c, 0x18) = td;
    return c;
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

}  // namespace decomp

// inflate_blocks_reset(s, z, c): eax as the game leaves it
DECOMP_FUNC(0005A010) {
    using decomp::Arg;
    ctx.eax = decomp::inflate_blocks_reset(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// inflate_codes_new(bl, bd, tl, td, z): eax the state; with one, ecx td and edx tl
DECOMP_FUNC(0005CA10) {
    using decomp::Arg;
    const uint32_t tl = Arg(ctx, 2), td = Arg(ctx, 3);
    ctx.eax = decomp::inflate_codes_new(Arg(ctx, 0), Arg(ctx, 1), tl, td, Arg(ctx, 4));
    if (ctx.eax) ctx.ecx = td, ctx.edx = tl;
    decomp::ReturnCdecl(ctx);
}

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
