// Reference only, not compiled: the readable versions of functions of src/decomp/qcommon/zlib.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// zcalloc: (opaque, items, size): malloc of items * size
DECOMP_FUNC(0005AF00) {
    const uint32_t bytes = Arg(ctx, 1) * Arg(ctx, 2);
    decomp::CallAt(ctx.esp, decomp::kMalloc, {{&X86Context::eax, bytes}}, {bytes});
    decomp::ReturnCdecl(ctx);
}

// inflateInit_: (strm, version, stream_size): inflateInit2_ with a 15-bit window
DECOMP_FUNC(00058000) {
    const uint32_t strm = Arg(ctx, 0), version = Arg(ctx, 1), size = Arg(ctx, 2);
    decomp::CallAt(ctx.esp, decomp::kInflateInit2,
                   {{&X86Context::eax, size}, {&X86Context::ecx, version}, {&X86Context::edx, strm}},
                   {strm, 0x0F, version, size});
    decomp::ReturnCdecl(ctx);
}

// deflateInit_: (strm, level, version, stream_size): deflateInit2_ with deflate (8), a 15-bit window, memory level 8
// and the default strategy
DECOMP_FUNC(00059FE0) {
    const uint32_t strm = Arg(ctx, 0), level = Arg(ctx, 1), version = Arg(ctx, 2), size = Arg(ctx, 3);
    decomp::CallAt(ctx.esp, decomp::kDeflateInit2,
                   {{&X86Context::eax, strm}, {&X86Context::ecx, version}, {&X86Context::edx, level}},
                   {strm, level, 8, 0x0F, 8, 0, version, size});
    decomp::ReturnCdecl(ctx);
}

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

// zlib's putShortMSB: the 16-bit value b onto the pending output, high byte first. ecx: the new pending count, edx:
// the count after the first byte
Scratch putShortMSB(uint32_t s, uint32_t b) {
    put_byte(s, uint8_t(b >> 8));
    const uint32_t edx = at<uint32_t>(s, 0x14);
    put_byte(s, uint8_t(b));
    return {s, at<uint32_t>(s, 0x14), edx};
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

// the state in eax, the value in ecx
DECOMP_FUNC(000587E0) {
    SetScratch(ctx, decomp::putShortMSB(ctx.eax, ctx.ecx));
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

uint32_t ZAlloc(uint32_t z, uint32_t items, uint32_t size) { return Call(at<uint32_t>(z, 0x20), {at<uint32_t>(z, 0x28), items, size}); }

// huft_build(b, n, s, d, e, t, m, hp, hn, v)
int32_t HuftBuild(uint32_t b, uint32_t n, uint32_t s, uint32_t d, uint32_t e, uint32_t t, uint32_t m, uint32_t hp,
                  uint32_t hn, uint32_t v) {
    return int32_t(CallRegs(kHuftBuild, {{&X86Context::ecx, b}, {&X86Context::eax, m}}, {n, s, d, e, t, hp, hn, v}));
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

// a 16-bit value (low byte first) onto the pending output (deflate state: +0x08 pending_buf, +0x14 pending)
void PutShort(uint32_t s, uint32_t w) {
    put_byte(s, uint8_t(w));
    put_byte(s, uint8_t(w >> 8));
}

// zlib's send_bits as the game inlines it: value's bits into the bit buffer (+0x16B0, 16 bits; +0x16B4 bi_valid),
// a full buffer flushed. edx: the new bi_valid on a flush, else the shifted value
uint32_t SendBits(uint32_t s, uint32_t value, uint32_t length) {
    const uint32_t valid = at<uint32_t>(s, 0x16B4);
    const uint32_t shifted = value << (valid & 31);
    at<uint16_t>(s, 0x16B0) |= uint16_t(shifted);
    if (int32_t(valid) > int32_t(16 - length)) {
        PutShort(s, at<uint16_t>(s, 0x16B0));
        const uint32_t now = at<uint32_t>(s, 0x16B4);
        at<uint16_t>(s, 0x16B0) = uint16_t(uint16_t(value) >> (uint8_t(16 - now) & 31));
        at<uint32_t>(s, 0x16B4) = now + length - 16;
        return now + length - 16;
    }
    at<uint32_t>(s, 0x16B4) = valid + length;
    return shifted;
}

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

// zlib's inflate_blocks_free(s, z): the code length work area (BTREE, DTREE) or codes state (CODES) freed and the
// state reset as inflate_blocks_reset does (its check value started again into the stream's adler), then the window,
// the huft area and the state itself freed. Returns 0. The blocks state: +0x00 mode, +0x04 codes, +0x0C blens,
// +0x1C bitk, +0x20 bitb, +0x24 hufts, +0x28 window, +0x30 read, +0x34 write, +0x38 checkfn, +0x3C check
uint32_t inflate_blocks_free(uint32_t s, uint32_t z, uint32_t e) {
    const uint32_t mode = at<uint32_t>(s, 0);
    if (mode == 4 || mode == 5) {
        const uint32_t blens = at<uint32_t>(s, 0x0C);
        ZFreeAt(e - 8, z, blens, {{kEax, blens}, {kEcx, at<uint32_t>(z, 0x28)}});
    }
    if (at<uint32_t>(s, 0) == 6) CallS(e - 8, kCodesFree, {at<uint32_t>(s, 0x04), z}, {{kEdx, at<uint32_t>(s, 0x04)}});
    const uint32_t window = at<uint32_t>(s, 0x28);
    at<uint32_t>(s, 0x34) = window;
    at<uint32_t>(s, 0x30) = window;
    at<uint32_t>(s, 0x00) = 0;
    at<uint32_t>(s, 0x1C) = 0;
    at<uint32_t>(s, 0x20) = 0;
    if (const uint32_t checkfn = at<uint32_t>(s, 0x38); checkfn != 0) {
        const uint32_t check = CallS(e - 8, checkfn, {0, 0, 0}, {{kEcx, 0}});
        at<uint32_t>(s, 0x3C) = check;
        at<uint32_t>(z, 0x30) = check;
    }
    ZFreeAt(e - 8, z, at<uint32_t>(s, 0x28));
    ZFreeAt(e - 0x10, z, at<uint32_t>(s, 0x24), {{kEdx, at<uint32_t>(s, 0x24)}, {kEax, at<uint32_t>(z, 0x28)}});
    ZFreeAt(e - 0x18, z, s, {{kEcx, at<uint32_t>(z, 0x28)}});
    return 0;
}

// zlib's inflate_blocks_new(z, c, w): a blocks state (0x40 bytes), its huft area (8 x 0x5a0) and a window of w bytes
// from the stream's allocator, the check function c kept, then reset. 0 when any allocation fails (the others freed)
uint32_t inflate_blocks_new(uint32_t z, uint32_t c, uint32_t w, uint32_t e) {
    const uint32_t s = ZAllocAt(e - 8, z, 1, 0x40);
    if (!s) return 0;
    const uint32_t hufts = ZAllocAt(e - 8, z, 8, 0x5A0);
    at<uint32_t>(s, 0x24) = hufts;
    if (!hufts) {
        ZFreeAt(e - 8, z, s, {{kEdx, at<uint32_t>(z, 0x28)}});
        return 0;
    }
    const uint32_t window = ZAllocAt(e - 0xC, z, 1, w);
    at<uint32_t>(s, 0x28) = window;
    if (!window) {
        ZFreeAt(e - 0xC, z, at<uint32_t>(s, 0x24), {{kEcx, at<uint32_t>(s, 0x24)}, {kEdx, at<uint32_t>(z, 0x28)}});
        ZFreeAt(e - 0x14, z, s, {{kEax, at<uint32_t>(z, 0x28)}});
        return 0;
    }
    at<uint32_t>(s, 0x2C) = window + w;  // end
    at<uint32_t>(s, 0x38) = c;
    at<uint32_t>(s, 0x00) = 0;
    CallS(e - 0xC, kBlocksReset, {s, z, 0}, {{kEcx, c}, {kEax, window + w}});
    return s;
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

// zlib's _tr_align: an empty static block (its 3-bit header and the end-of-block code, 7 zero bits) sent and the bit
// buffer flushed, a second one when the decoder could not otherwise see a full lookahead of 9 bits from the last
// block's end-of-block code (last_eob_len +0x16AC, then 7). eax: the state; ecx and edx as the last flush leaves them
Scratch _tr_align(uint32_t s) {
    SendBits(s, 2, 3);
    Scratch r = bi_flush(s, SendBits(s, 0, 7));
    const uint32_t valid = at<uint32_t>(s, 0x16B4);
    const uint32_t lookahead = at<uint32_t>(s, 0x16AC) - valid + 11;
    if (int32_t(lookahead) < 9) {
        SendBits(s, 2, 3);
        r = bi_flush(s, SendBits(s, 0, 7));
    } else {
        r = {s, valid, lookahead};
    }
    at<uint32_t>(s, 0x16AC) = 7;
    return r;
}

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

// a string of 3 bytes at str put into the hash chains (INSERT_STRING): the hash updated with the third byte, the
// chain's old head returned and kept in prev, str the new head
uint32_t InsertString(uint32_t s, uint32_t str) {
    const uint32_t h = ((at<uint32_t>(s, 0x40) << (at<uint32_t>(s, 0x50) & 31)) ^
                        at<uint8_t>(at<uint32_t>(s, 0x30), str + 2)) & at<uint32_t>(s, 0x4C);
    at<uint32_t>(s, 0x40) = h;
    const uint32_t head = at<uint16_t>(at<uint32_t>(s, 0x3C), h * 2);
    at<uint16_t>(at<uint32_t>(s, 0x38), (at<uint32_t>(s, 0x2C) & str) * 2) = uint16_t(head);
    at<uint16_t>(at<uint32_t>(s, 0x3C), at<uint32_t>(s, 0x40) * 2) = uint16_t(at<uint32_t>(s, 0x64));
    return head;
}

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
            FlushBlockOnly(s, 0, e - 0x14);
            FlushPendingInline(at<uint32_t>(s, 0x00));
            hash_head = kernel::R32(e - 4);
            if (at<uint32_t>(at<uint32_t>(s, 0x00), 0x10) == 0) return 0;
        }
    }
    FlushBlockOnly(s, flush == 4 ? 1 : 0, e - 0x14);
    CallS(e - 0x14, kFlushPending, {}, {{&X86Context::eax, at<uint32_t>(s, 0x00)}});
    if (at<uint32_t>(at<uint32_t>(s, 0x00), 0x10) == 0) return flush == 4 ? 2 : 0;
    return flush == 4 ? 3 : 1;
}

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

// deflate_fast(s, flush): eax the block state (called only through the configuration table)
DECOMP_FUNC(00059390) {
    ctx.eax = decomp::deflate_fast(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

uint16_t& Freq(uint32_t tree, uint32_t n) { return at<uint16_t>(tree, n * 4); }

uint16_t& Len(uint32_t tree, uint32_t n) { return at<uint16_t>(tree, n * 4 + 2); }

uint32_t& Heap(uint32_t s, uint32_t i) { return at<uint32_t>(s, 0xB54 + i * 4); }

// zlib's gen_bitlen(s, desc): the bit lengths of the tree from the heap built by build_tree, capped at max_length
// (the overflowing codes moved down to lengths still free, then the lengths given out again by frequency); bl_count
// counted and opt_len and static_len (with the static tree) added up. eax: the state (the game's callers read no other
// register it leaves)
void gen_bitlen(uint32_t s, uint32_t desc) {
    const uint32_t tree = at<uint32_t>(desc, 0x00);
    const int32_t max_code = at<int32_t>(desc, 0x04);
    const uint32_t stat = at<uint32_t>(desc, 0x08);
    const uint32_t stree = at<uint32_t>(stat, 0x00), extra = at<uint32_t>(stat, 0x04);
    const int32_t base = at<int32_t>(stat, 0x08), max_length = at<int32_t>(stat, 0x10);
    for (uint32_t i = 0; i < 16; i++) at<uint16_t>(s, 0xB34 + i * 2) = 0;
    Len(tree, Heap(s, at<uint32_t>(s, 0x144C))) = 0;
    int32_t overflow = 0;
    int32_t h = at<int32_t>(s, 0x144C) + 1;
    for (; h < 0x23D; h++) {
        const uint32_t n = Heap(s, uint32_t(h));
        int32_t bits = int32_t(Len(tree, Len(tree, n))) + 1;
        if (bits > max_length) bits = max_length, overflow++;
        Len(tree, n) = uint16_t(bits);
        if (int32_t(n) > max_code) continue;
        at<uint16_t>(s, 0xB34 + uint32_t(bits) * 2) += 1;
        uint32_t xbits = 0;
        if (int32_t(n) >= base) xbits = title_global<uint32_t>(extra + (n - uint32_t(base)) * 4);
        const uint32_t f = Freq(tree, n);
        at<uint32_t>(s, 0x16A0) += (uint32_t(bits) + xbits) * f;
        if (stree) at<uint32_t>(s, 0x16A4) += (Len(stree, n) + xbits) * f;
    }
    if (overflow == 0) return;
    do {
        uint32_t bits = uint32_t(max_length) - 1;
        while (at<uint16_t>(s, 0xB34 + bits * 2) == 0) bits--;
        at<uint16_t>(s, 0xB34 + bits * 2) -= 1;
        at<uint16_t>(s, 0xB36 + bits * 2) += 2;
        at<uint16_t>(s, 0xB34 + uint32_t(max_length) * 2) -= 1;
        overflow -= 2;
    } while (overflow > 0);
    for (uint32_t bits = uint32_t(max_length); bits != 0; bits--) {
        uint32_t n = at<uint16_t>(s, 0xB34 + bits * 2);
        while (n != 0) {
            const uint32_t m = Heap(s, uint32_t(--h));
            if (int32_t(m) > max_code) continue;
            if (Len(tree, m) != bits) {
                at<uint32_t>(s, 0x16A0) += (bits - Len(tree, m)) * Freq(tree, m);
                Len(tree, m) = uint16_t(bits);
            }
            n--;
        }
    }
}

// zlib's build_tree(s, desc): the Huffman tree for the descriptor's frequencies: the used symbols put on the heap
// (at least two, forced with frequency 1), then the two least frequent nodes joined until one is left; the bit lengths
// and codes made from it (gen_bitlen, gen_codes) and max_code set. `e` the game's esp at entry; eax, ecx and edx as
// gen_codes leaves them
void build_tree(uint32_t s, uint32_t desc, uint32_t e) {
    const uint32_t tree = at<uint32_t>(desc, 0x00);
    const uint32_t stat = at<uint32_t>(desc, 0x08);
    const int32_t elems = at<int32_t>(stat, 0x0C);
    const uint32_t stree = at<uint32_t>(stat, 0x00);
    int32_t max_code = -1;
    at<uint32_t>(s, 0x1448) = 0;
    at<uint32_t>(s, 0x144C) = 0x23D;
    for (int32_t n = 0; n < elems; n++) {
        if (Freq(tree, uint32_t(n)) != 0) {
            const uint32_t len = at<uint32_t>(s, 0x1448) + 1;
            at<uint32_t>(s, 0x1448) = len;
            Heap(s, len) = uint32_t(n);
            max_code = n;
            Depth(s, uint32_t(n)) = 0;
        } else {
            Len(tree, uint32_t(n)) = 0;
        }
    }
    while (at<int32_t>(s, 0x1448) < 2) {
        const uint32_t node = max_code < 2 ? uint32_t(++max_code) : 0;
        const uint32_t len = at<uint32_t>(s, 0x1448) + 1;
        at<uint32_t>(s, 0x1448) = len;
        Heap(s, len) = node;
        Freq(tree, node) = 1;
        Depth(s, node) = 0;
        at<uint32_t>(s, 0x16A0) -= 1;
        if (stree) at<uint32_t>(s, 0x16A4) -= Len(stree, node);
    }
    at<int32_t>(desc, 0x04) = max_code;
    const RegArg down[2] = {{&X86Context::eax, s}, {&X86Context::edi, tree}};
    for (int32_t n = at<int32_t>(s, 0x1448) / 2; n >= 1; n--) CallS(e - 0x14, kPqDownHeap, {uint32_t(n)}, {down[0], down[1]});
    uint32_t node = uint32_t(elems);
    do {
        const uint32_t len = at<uint32_t>(s, 0x1448);
        const uint32_t n = Heap(s, 1);
        at<uint32_t>(s, 0x1448) = len - 1;
        Heap(s, 1) = Heap(s, len);
        CallS(e - 0x14, kPqDownHeap, {1}, {down[0], down[1]});
        const uint32_t m = Heap(s, 1);
        at<uint32_t>(s, 0x144C) -= 1;
        Heap(s, at<uint32_t>(s, 0x144C)) = n;
        at<uint32_t>(s, 0x144C) -= 1;
        Heap(s, at<uint32_t>(s, 0x144C)) = m;
        Freq(tree, node) = uint16_t(Freq(tree, m) + Freq(tree, n));
        const uint8_t dn = Depth(s, n), dm = Depth(s, m);
        Depth(s, node) = uint8_t((dn >= dm ? dn : dm) + 1);
        Len(tree, m) = uint16_t(node);
        Len(tree, n) = uint16_t(node);
        Heap(s, 1) = node;
        node++;
        CallS(e - 0x14, kPqDownHeap, {1}, {down[0], down[1]});
    } while (at<int32_t>(s, 0x1448) >= 2);
    at<uint32_t>(s, 0x144C) -= 1;
    Heap(s, at<uint32_t>(s, 0x144C)) = Heap(s, 1);
    CallS(e - 0x14, kGenBitlen, {}, {{&X86Context::eax, s}, {&X86Context::ecx, desc}});
    CallS(e - 0x14, kGenCodes, {}, {{&X86Context::edi, tree}, {&X86Context::ebx, uint32_t(max_code)}, {&X86Context::edx, s + 0xB34}});
}

// zlib's send_all_trees(s, lcodes, dcodes, blcodes): the dynamic block's header: the code counts (5, 5 and 4 bits),
// the bit length codes' lengths in bl_order (3 bits each), then both trees sent in bit length codes (send_tree
// 0x5b3a0). The game spills dcodes into blcodes' argument slot (e+0xC) whenever one of the counts fills the bit buffer
void send_all_trees(uint32_t s, uint32_t lcodes, uint32_t dcodes, uint32_t blcodes, uint32_t e) {
    const auto count = [&](uint32_t value, uint32_t length) {
        if (int32_t(at<uint32_t>(s, 0x16B4)) > int32_t(16 - length)) kernel::W32(e + 0xC, dcodes);
        SendBits(s, value, length);
    };
    count(lcodes - 257, 5);
    count(dcodes - 1, 5);
    count(blcodes - 4, 4);
    for (int32_t rank = 0; rank < int32_t(blcodes); rank++)
        SendBits(s, at<uint16_t>(s, 0xA76 + uint32_t(title_global<uint8_t>(kBlOrder + uint32_t(rank))) * 4), 3);
    CallS(e - 0x10, kSendTree, {lcodes - 1}, {{&X86Context::eax, s}, {&X86Context::ecx, s + 0x8C}});
    CallS(e - 0x10, kSendTree, {dcodes - 1}, {{&X86Context::eax, s}, {&X86Context::ecx, s + 0x980}});
}

// zlib's compress_block(s, ltree, dtree): the block's symbols from the literal and distance buffers sent with the
// trees (a literal as its code; a match as its length code and extra bits, then its distance code and extra bits),
// then the end-of-block code, whose length is kept as last_eob_len. eax: the state; ecx and edx as the end-of-block
// code's send leaves them
Scratch compress_block(uint32_t s, uint32_t ltree, uint32_t dtree) {
    uint32_t lx = 0;
    if (at<uint32_t>(s, 0x1698) != 0) {
        do {
            uint32_t dist = at<uint16_t>(at<uint32_t>(s, 0x169C), lx * 2);
            uint32_t lc = at<uint8_t>(at<uint32_t>(s, 0x1690), lx);
            lx++;
            if (dist == 0) {
                SendBits(s, Freq(ltree, lc), Len(ltree, lc));
                continue;
            }
            uint32_t code = title_global<uint8_t>(kLengthCode + lc);
            SendBits(s, Freq(ltree, code + 257), Len(ltree, code + 257));
            if (const uint32_t extra = title_global<uint32_t>(kExtraLbits + code * 4); extra != 0)
                SendBits(s, lc - title_global<uint32_t>(kBaseLength + code * 4), extra);
            dist--;
            code = dist < 0x100 ? title_global<uint8_t>(kDistCode + dist) : title_global<uint8_t>(kDistCode + 0x100 + (dist >> 7));
            SendBits(s, Freq(dtree, code), Len(dtree, code));
            if (const uint32_t extra = title_global<uint32_t>(kExtraDbits + code * 4); extra != 0)
                SendBits(s, dist - title_global<uint32_t>(kBaseDist + code * 4), extra);
        } while (lx < at<uint32_t>(s, 0x1698));
    }
    const uint32_t valid = at<uint32_t>(s, 0x16B4), len = Len(ltree, 256), code = Freq(ltree, 256);
    SendBits(s, code, len);
    at<uint32_t>(s, 0x16AC) = len;
    if (int32_t(valid) > int32_t(16 - len)) return {s, valid + len - 16, len};
    return {s, len, ((16 - len) & 0xFFFF0000u) | uint16_t(code << (valid & 31))};
}

// zlib's _tr_flush_block(s, buf, stored_len, eof): the block sent in its cheapest form: stored (when it fits and the
// data is still in the window), with the static trees, or with dynamic trees built for it (levels above 0 only), then
// the block state started again and, at the end, the bit buffer flushed. The game spills the bit length tree's index
// into eof's argument slot (e+0x10) on the dynamic path when the 3 header bits fill the bit buffer. eax, ecx and edx
// as init_block or bi_windup leave them
void _tr_flush_block(uint32_t s, uint32_t buf, uint32_t stored_len, uint32_t eof, uint32_t e) {
    uint32_t max_blindex = 0;
    uint32_t opt_lenb, static_lenb;
    if (at<int32_t>(s, 0x7C) > 0) {
        if (at<uint8_t>(s, 0x1C) == 2) CallS(e - 0x10, kSetDataType, {}, {{&X86Context::ecx, s}});
        CallS(e - 0x10, kBuildTree, {s + 0xB10}, {{&X86Context::esi, s}});
        CallS(e - 0x10, kBuildTree, {s + 0xB1C}, {{&X86Context::esi, s}});
        max_blindex = CallS(e - 0x10, kBuildBlTree, {}, {{&X86Context::eax, s}});
        opt_lenb = (at<uint32_t>(s, 0x16A0) + 10) >> 3;
        static_lenb = (at<uint32_t>(s, 0x16A4) + 10) >> 3;
        if (static_lenb <= opt_lenb) opt_lenb = static_lenb;
    } else {
        opt_lenb = static_lenb = stored_len + 5;
    }
    if (stored_len + 4 <= opt_lenb && buf != 0) {
        CallS(e - 0x10, kTrStoredBlock, {s, buf, stored_len, eof});
    } else if (static_lenb == opt_lenb) {
        SendBits(s, eof + 2, 3);
        CallS(e - 0x10, kCompressBlock, {kStaticLtree, kStaticDtree}, {{&X86Context::eax, s}});
    } else {
        if (int32_t(at<uint32_t>(s, 0x16B4)) > 13) kernel::W32(e + 0x10, max_blindex);
        SendBits(s, eof + 4, 3);
        CallS(e - 0x10, kSendAllTrees, {at<uint32_t>(s, 0xB14) + 1, at<uint32_t>(s, 0xB20) + 1, max_blindex + 1},
              {{&X86Context::eax, s}});
        CallS(e - 0x10, kCompressBlock, {s + 0x8C, s + 0x980}, {{&X86Context::eax, s}});
    }
    CallS(e - 0x10, kInitBlock, {}, {{&X86Context::edx, s}});
    if (eof != 0) CallS(e, kBiWindup, {}, {{&X86Context::eax, s}});
}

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

// gen_bitlen: the state in eax, the descriptor in ecx
DECOMP_FUNC(0005B080) {
    decomp::gen_bitlen(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// build_tree(desc): the state in esi, the descriptor on the stack
DECOMP_FUNC(0005C310) {
    decomp::build_tree(ctx.esi, decomp::Arg(ctx, 0), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// send_all_trees(lcodes, dcodes, blcodes): the state in eax, the counts on the stack
DECOMP_FUNC(0005B8B0) {
    using decomp::Arg;
    decomp::send_all_trees(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// compress_block(ltree, dtree): the state in eax (kept), the trees on the stack; ecx and edx as the game leaves them
DECOMP_FUNC(0005BBD0) {
    const decomp::Scratch r = decomp::compress_block(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.eax = r.eax, ctx.ecx = r.ecx, ctx.edx = r.edx;
    decomp::ReturnCdecl(ctx);
}

// _tr_flush_block(s, buf, stored_len, eof)
DECOMP_FUNC(0005C820) {
    using decomp::Arg;
    decomp::_tr_flush_block(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// deflate(strm, flush): eax the result
DECOMP_FUNC(00058880) {
    ctx.eax = decomp::deflate(decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// zcfree(opaque, ptr): the C library's free (0x1f0c69) of ptr; eax what it returns, ecx its argument slot popped
DECOMP_FUNC(0005AF20) {
    const uint32_t e = ctx.esp;
    ctx.eax = decomp::CallS(e, 0x001F0C69, {decomp::Arg(ctx, 1)});
    ctx.ecx = kernel::R32(e - 4);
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

// inflate_blocks_free(s, z): eax 0
DECOMP_FUNC(0005ACC0) {
    ctx.eax = decomp::inflate_blocks_free(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// inflate_blocks_new(z, c, w): eax the state or 0
DECOMP_FUNC(0005A090) {
    using decomp::Arg;
    ctx.eax = decomp::inflate_blocks_new(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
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

// deflateInit2_(strm, level, method, windowBits, memLevel, strategy, version, stream_size): eax the result
DECOMP_FUNC(00059DF0) {
    ctx.eax = decomp::deflateInit2_(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// _tr_align(s): the state on the stack; eax the state, ecx and edx as the game leaves them
DECOMP_FUNC(0005C620) {
    const decomp::Scratch r = decomp::_tr_align(decomp::Arg(ctx, 0));
    ctx.eax = r.eax, ctx.ecx = r.ecx, ctx.edx = r.edx;
    decomp::ReturnCdecl(ctx);
}
