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
